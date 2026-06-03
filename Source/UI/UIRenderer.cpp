#include "UIRenderer.h"

#include <cassert>
#include <cstring>
#include <stdexcept>
#include <vector>

#include "UI/GraphCanvas.h"
#include "UI/MainWindow.h"
#include "UI/SubWindow.h"

namespace {

#define ARRAY_SIZE(a) ((int)(sizeof(a) / sizeof(a[0])))

void CheckVulkanResult(VkResult err) {
  if (err == VK_SUCCESS)
    return;
  fprintf(stderr, "[vulkan] Error: VkResult = %d\n", err);
  if (err < 0)
    abort();
}

bool IsExtensionAvailable(const std::vector<VkExtensionProperties> &properties,
                          const char *extension) {
  for (const VkExtensionProperties &p : properties)
    if (strcmp(p.extensionName, extension) == 0)
      return true;
  return false;
}

#ifdef _DEBUG
VKAPI_ATTR VkBool32 VKAPI_CALL
DebugReport(VkDebugReportFlagsEXT flags, VkDebugReportObjectTypeEXT objectType,
            uint64_t object, size_t location, int32_t messageCode,
            const char *pLayerPrefix, const char *pMessage, void *pUserData) {
  // Unused arguments
  (void)flags;
  (void)object;
  (void)location;
  (void)messageCode;
  (void)pUserData;
  (void)pLayerPrefix;

  fprintf(stderr, "[vulkan] Debug report from ObjectType: %i\nMessage: %s\n\n",
          objectType, pMessage);
  return VK_FALSE;
}
#endif // _DEBUG

} // namespace

namespace gtic {

void ui::UIRenderer::Init(GLFWwindow *glfwWindow,
                          std::vector<const char *> instanceExtensions,
                          float mainScale) {
  m_glfwWindow = glfwWindow;
  SetupVulkan(std::move(instanceExtensions));
  SetupVulkanPresentEngine();
  SetupImgui(mainScale);
}

void ui::UIRenderer::Loop() {
  // Resize swap chain
  int fb_width, fb_height;
  glfwGetFramebufferSize(m_glfwWindow, &fb_width, &fb_height);
  if (fb_width > 0 && fb_height > 0 &&
      (m_swapChainRebuild || m_mainWindowData.Width != fb_width ||
       m_mainWindowData.Height != fb_height)) {
    ImGui_ImplVulkan_SetMinImageCount(m_minImageCount);
    ImGui_ImplVulkanH_CreateOrResizeWindow(
        m_vulkanInstance, m_physicalDevice, m_device, &m_mainWindowData,
        m_queueFamily, nullptr, fb_width, fb_height, m_minImageCount, 0);
    m_mainWindowData.FrameIndex = 0;
    m_swapChainRebuild = false;
  }
  if (glfwGetWindowAttrib(m_glfwWindow, GLFW_ICONIFIED) != 0) {
    ImGui_ImplGlfw_Sleep(10);
    return;
  }

  // Start the Dear ImGui frame
  ImGui_ImplVulkan_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();

  DrawUI(); // Draw Imgui UI

  // Rendering
  ImGui::Render();
  ImDrawData *draw_data = ImGui::GetDrawData();
  const bool is_minimized =
      (draw_data->DisplaySize.x <= 0.0f || draw_data->DisplaySize.y <= 0.0f);
  if (!is_minimized) {
    memset(&m_mainWindowData.ClearValue.color, 0, 4 * sizeof(float)); // black
    FrameRender();
    FramePresent();
  }
}

void ui::UIRenderer::Exit() {
  VkResult err = vkDeviceWaitIdle(m_device);
  CheckVulkanResult(err);

  // clean up imgui
  ImGui_ImplVulkan_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
  ImGui_ImplVulkanH_DestroyWindow(m_vulkanInstance, m_device, &m_mainWindowData,
                                  nullptr);

  // clean up vulkan
  vkDestroySurfaceKHR(m_vulkanInstance, m_mainWindowData.Surface, nullptr);
  vkDestroyDescriptorPool(m_device, m_descriptorPool, nullptr);
#ifdef _DEBUG
  // Remove the debug report callback
  auto f_vkDestroyDebugReportCallbackEXT =
      (PFN_vkDestroyDebugReportCallbackEXT)vkGetInstanceProcAddr(
          m_vulkanInstance, "vkDestroyDebugReportCallbackEXT");
  f_vkDestroyDebugReportCallbackEXT(m_vulkanInstance, m_debugReport, nullptr);
#endif // _DEBUG
  vkDestroyDevice(m_device, nullptr);
  vkDestroyInstance(m_vulkanInstance, nullptr);
}

void ui::UIRenderer::SetupVulkan(std::vector<const char *> instanceExtensions) {
  VkResult err;

  // Create Vulkan Instance
  {
    VkInstanceCreateInfo create_info = {};
    create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;

    // Enumerate available extensions
    uint32_t properties_count;
    std::vector<VkExtensionProperties> properties;
    vkEnumerateInstanceExtensionProperties(nullptr, &properties_count, nullptr);
    properties.resize(properties_count);
    err = vkEnumerateInstanceExtensionProperties(nullptr, &properties_count,
                                                 properties.data());
    CheckVulkanResult(err);

    // Enable required extensions
    if (IsExtensionAvailable(
            properties, VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME))
      instanceExtensions.push_back(
          VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME);
#ifdef VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME
    if (IsExtensionAvailable(properties,
                             VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME)) {
      instanceExtensions.push_back(
          VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
      create_info.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
    }
#endif

    // Enabling validation layers
#ifdef _DEBUG
    const char *layers[] = {"VK_LAYER_KHRONOS_validation"};
    create_info.enabledLayerCount = ARRAY_SIZE(layers);
    create_info.ppEnabledLayerNames = layers;
    instanceExtensions.push_back("VK_EXT_debug_report");
#endif

    // Create Vulkan Instance
    create_info.enabledExtensionCount = (uint32_t)instanceExtensions.size();
    create_info.ppEnabledExtensionNames = instanceExtensions.data();
    err = vkCreateInstance(&create_info, nullptr, &m_vulkanInstance);
    CheckVulkanResult(err);

    // Setup the debug report callback
#ifdef _DEBUG
    auto f_vkCreateDebugReportCallbackEXT =
        (PFN_vkCreateDebugReportCallbackEXT)vkGetInstanceProcAddr(
            m_vulkanInstance, "vkCreateDebugReportCallbackEXT");
    assert(f_vkCreateDebugReportCallbackEXT != nullptr);
    VkDebugReportCallbackCreateInfoEXT debug_report_ci = {};
    debug_report_ci.sType =
        VK_STRUCTURE_TYPE_DEBUG_REPORT_CALLBACK_CREATE_INFO_EXT;
    debug_report_ci.flags = VK_DEBUG_REPORT_ERROR_BIT_EXT |
                            VK_DEBUG_REPORT_WARNING_BIT_EXT |
                            VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT;
    debug_report_ci.pfnCallback = DebugReport;
    debug_report_ci.pUserData = nullptr;
    err = f_vkCreateDebugReportCallbackEXT(m_vulkanInstance, &debug_report_ci,
                                           nullptr, &m_debugReport);
    CheckVulkanResult(err);
#endif
  }

  // Select Physical Device (GPU)
  m_physicalDevice = ImGui_ImplVulkanH_SelectPhysicalDevice(m_vulkanInstance);
  assert(m_physicalDevice != VK_NULL_HANDLE);

  // Select graphics queue family
  m_queueFamily = ImGui_ImplVulkanH_SelectQueueFamilyIndex(m_physicalDevice);
  assert(m_queueFamily != (uint32_t)-1);

  // Create Logical Device (with 1 queue)
  {
    std::vector<const char *> device_extensions;
    device_extensions.push_back("VK_KHR_swapchain");

    // Enumerate physical device extension
    uint32_t properties_count;
    std::vector<VkExtensionProperties> properties;
    vkEnumerateDeviceExtensionProperties(m_physicalDevice, nullptr,
                                         &properties_count, nullptr);
    properties.resize(properties_count);
    vkEnumerateDeviceExtensionProperties(m_physicalDevice, nullptr,
                                         &properties_count, properties.data());
#ifdef VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME
    if (IsExtensionAvailable(properties,
                             VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME))
      device_extensions.push_back(VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME);
#endif

    const float queue_priority[] = {1.0f};
    VkDeviceQueueCreateInfo queue_info[1] = {};
    queue_info[0].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queue_info[0].queueFamilyIndex = m_queueFamily;
    queue_info[0].queueCount = ARRAY_SIZE(queue_priority);
    queue_info[0].pQueuePriorities = queue_priority;
    VkDeviceCreateInfo create_info = {};
    create_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    create_info.queueCreateInfoCount = ARRAY_SIZE(queue_info);
    create_info.pQueueCreateInfos = queue_info;
    create_info.enabledExtensionCount = (uint32_t)device_extensions.size();
    create_info.ppEnabledExtensionNames = device_extensions.data();
    err = vkCreateDevice(m_physicalDevice, &create_info, nullptr, &m_device);
    CheckVulkanResult(err);
    vkGetDeviceQueue(m_device, m_queueFamily, 0, &m_queue);
  }

  // Create Descriptor Pool
  // If you wish to load e.g. additional textures you may need to alter pools
  // sizes and maxSets.
  {
    VkDescriptorPoolSize pool_sizes[] = {
        {VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
         IMGUI_IMPL_VULKAN_MINIMUM_SAMPLED_IMAGE_POOL_SIZE},
        {VK_DESCRIPTOR_TYPE_SAMPLER,
         IMGUI_IMPL_VULKAN_MINIMUM_SAMPLER_POOL_SIZE},
    };
    VkDescriptorPoolCreateInfo pool_info = {};
    pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool_info.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
    pool_info.maxSets = 0;
    for (VkDescriptorPoolSize &pool_size : pool_sizes)
      pool_info.maxSets += pool_size.descriptorCount;
    pool_info.poolSizeCount = (uint32_t)ARRAY_SIZE(pool_sizes);
    pool_info.pPoolSizes = pool_sizes;
    err = vkCreateDescriptorPool(m_device, &pool_info, nullptr,
                                 &m_descriptorPool);
    CheckVulkanResult(err);
  }
}

void ui::UIRenderer::SetupVulkanPresentEngine() {
  // Create Window Surface
  VkSurfaceKHR surface;
  VkResult err = glfwCreateWindowSurface(m_vulkanInstance, m_glfwWindow,
                                         nullptr, &surface);
  CheckVulkanResult(err);

  // Check for WSI support
  VkBool32 res;
  vkGetPhysicalDeviceSurfaceSupportKHR(m_physicalDevice, m_queueFamily, surface,
                                       &res);
  if (res != VK_TRUE) {
    throw std::runtime_error("ui::UIRenderer::SetupVulkanPresentEngine(): "
                             "Error no WSI support on physical device 0");
  }

  // Select Surface Format
  const VkFormat requestSurfaceImageFormat[] = {
      VK_FORMAT_B8G8R8A8_UNORM, VK_FORMAT_R8G8B8A8_UNORM,
      VK_FORMAT_B8G8R8_UNORM, VK_FORMAT_R8G8B8_UNORM};
  const VkColorSpaceKHR requestSurfaceColorSpace =
      VK_COLORSPACE_SRGB_NONLINEAR_KHR;
  m_mainWindowData.Surface = surface;
  m_mainWindowData.SurfaceFormat = ImGui_ImplVulkanH_SelectSurfaceFormat(
      m_physicalDevice, m_mainWindowData.Surface, requestSurfaceImageFormat,
      (size_t)ARRAY_SIZE(requestSurfaceImageFormat), requestSurfaceColorSpace);

  // Select Present Mode
#ifdef APP_USE_UNLIMITED_FRAME_RATE
  VkPresentModeKHR present_modes[] = {VK_PRESENT_MODE_MAILBOX_KHR,
                                      VK_PRESENT_MODE_IMMEDIATE_KHR,
                                      VK_PRESENT_MODE_FIFO_KHR};
#else
  VkPresentModeKHR present_modes[] = {VK_PRESENT_MODE_FIFO_KHR};
#endif
  m_mainWindowData.PresentMode = ImGui_ImplVulkanH_SelectPresentMode(
      m_physicalDevice, m_mainWindowData.Surface, &present_modes[0],
      ARRAY_SIZE(present_modes));

  // Create SwapChain, RenderPass, Framebuffer, etc.
  int width, height;
  glfwGetFramebufferSize(m_glfwWindow, &width, &height);
  assert(m_minImageCount >= 2);
  ImGui_ImplVulkanH_CreateOrResizeWindow(
      m_vulkanInstance, m_physicalDevice, m_device, &m_mainWindowData,
      m_queueFamily, nullptr, width, height, m_minImageCount, 0);
}

void ui::UIRenderer::SetupImgui(float mainScale) {
  // Setup Dear ImGui context
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  (void)io;
  io.ConfigFlags |=
      ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls
  io.ConfigFlags |=
      ImGuiConfigFlags_NavEnableGamepad; // Enable Gamepad Controls
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

  // Setup Dear ImGui style
  ImGui::StyleColorsDark();
  // ImGui::StyleColorsLight();

  // Setup scaling
  ImGuiStyle &style = ImGui::GetStyle();
  style.ScaleAllSizes(mainScale);
  // Bake a fixed style scale. (until we have a solution for
  // dynamic style scaling, changing this requires resetting
  // Style + calling this again)
  style.FontScaleDpi = mainScale;
  // Set initial font scale. (in docking branch: using
  // io.ConfigDpiScaleFonts=true automatically overrides this
  // for every window depending on the current monitor)

  // Setup Platform/Renderer backends
  ImGui_ImplGlfw_InitForVulkan(m_glfwWindow, true);
  ImGui_ImplVulkan_InitInfo init_info = {};
  init_info.ApiVersion = VK_API_VERSION_1_4;
  init_info.Instance = m_vulkanInstance;
  init_info.PhysicalDevice = m_physicalDevice;
  init_info.Device = m_device;
  init_info.QueueFamily = m_queueFamily;
  init_info.Queue = m_queue;
  init_info.PipelineCache = m_pipelineCache;
  init_info.DescriptorPool = m_descriptorPool;
  init_info.MinImageCount = m_minImageCount;
  init_info.ImageCount = m_mainWindowData.ImageCount;
  init_info.Allocator = nullptr;
  init_info.PipelineInfoMain.RenderPass = m_mainWindowData.RenderPass;
  init_info.PipelineInfoMain.Subpass = 0;
  init_info.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
  init_info.CheckVkResultFn = CheckVulkanResult;
  ImGui_ImplVulkan_Init(&init_info);

  // Load Fonts
  style.FontSizeBase = 20.0f;
  if (!io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\segoeui.ttf", 20.0f))
    io.Fonts->AddFontDefault();
}

void ui::UIRenderer::DrawUI() {
  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 3.0f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 3.0f);

  // Main Window
  ui::MainWindow::DrawUI();

  // Sub Windows
  if (ui::g_showDemoWindow)
    ImGui::ShowDemoWindow(&ui::g_showDemoWindow);
  if (ui::g_showDebugPanel)
    ui::DebugPanel::DrawUI();

  ImGui::PopStyleVar(2);
}

void ui::UIRenderer::FrameRender() {
  ImGui_ImplVulkanH_Window *wd = &m_mainWindowData;

  VkSemaphore image_acquired_semaphore =
      wd->FrameSemaphores[wd->SemaphoreIndex].ImageAcquiredSemaphore;
  VkSemaphore render_complete_semaphore =
      wd->FrameSemaphores[wd->SemaphoreIndex].RenderCompleteSemaphore;
  VkResult err = vkAcquireNextImageKHR(m_device, wd->Swapchain, UINT64_MAX,
                                       image_acquired_semaphore, VK_NULL_HANDLE,
                                       &wd->FrameIndex);
  if (err == VK_ERROR_OUT_OF_DATE_KHR || err == VK_SUBOPTIMAL_KHR)
    m_swapChainRebuild = true;
  if (err == VK_ERROR_OUT_OF_DATE_KHR)
    return;
  if (err != VK_SUBOPTIMAL_KHR)
    CheckVulkanResult(err);

  ImGui_ImplVulkanH_Frame *fd = &wd->Frames[wd->FrameIndex];
  {
    err = vkWaitForFences(m_device, 1, &fd->Fence, VK_TRUE, UINT64_MAX);
    // wait indefinitely instead of periodically checking
    CheckVulkanResult(err);

    err = vkResetFences(m_device, 1, &fd->Fence);
    CheckVulkanResult(err);
  }
  {
    err = vkResetCommandPool(m_device, fd->CommandPool, 0);
    CheckVulkanResult(err);
    VkCommandBufferBeginInfo info = {};
    info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    info.flags |= VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    err = vkBeginCommandBuffer(fd->CommandBuffer, &info);
    CheckVulkanResult(err);
  }
  {
    VkRenderPassBeginInfo info = {};
    info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    info.renderPass = wd->RenderPass;
    info.framebuffer = fd->Framebuffer;
    info.renderArea.extent.width = wd->Width;
    info.renderArea.extent.height = wd->Height;
    info.clearValueCount = 1;
    info.pClearValues = &wd->ClearValue;
    vkCmdBeginRenderPass(fd->CommandBuffer, &info, VK_SUBPASS_CONTENTS_INLINE);
  }

  // Record dear imgui primitives into command buffer
  ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), fd->CommandBuffer);

  // Submit command buffer
  vkCmdEndRenderPass(fd->CommandBuffer);
  {
    VkPipelineStageFlags wait_stage =
        VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    VkSubmitInfo info = {};
    info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    info.waitSemaphoreCount = 1;
    info.pWaitSemaphores = &image_acquired_semaphore;
    info.pWaitDstStageMask = &wait_stage;
    info.commandBufferCount = 1;
    info.pCommandBuffers = &fd->CommandBuffer;
    info.signalSemaphoreCount = 1;
    info.pSignalSemaphores = &render_complete_semaphore;

    err = vkEndCommandBuffer(fd->CommandBuffer);
    CheckVulkanResult(err);
    err = vkQueueSubmit(m_queue, 1, &info, fd->Fence);
    CheckVulkanResult(err);
  }
}

void ui::UIRenderer::FramePresent() {
  ImGui_ImplVulkanH_Window *wd = &m_mainWindowData;

  if (m_swapChainRebuild)
    return;
  VkSemaphore render_complete_semaphore =
      wd->FrameSemaphores[wd->SemaphoreIndex].RenderCompleteSemaphore;
  VkPresentInfoKHR info = {};
  info.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
  info.waitSemaphoreCount = 1;
  info.pWaitSemaphores = &render_complete_semaphore;
  info.swapchainCount = 1;
  info.pSwapchains = &wd->Swapchain;
  info.pImageIndices = &wd->FrameIndex;
  VkResult err = vkQueuePresentKHR(m_queue, &info);
  if (err == VK_ERROR_OUT_OF_DATE_KHR || err == VK_SUBOPTIMAL_KHR)
    m_swapChainRebuild = true;
  if (err == VK_ERROR_OUT_OF_DATE_KHR)
    return;
  if (err != VK_SUBOPTIMAL_KHR)
    CheckVulkanResult(err);
  wd->SemaphoreIndex =
      (wd->SemaphoreIndex + 1) %
      wd->SemaphoreCount; // Now we can use the next set of semaphores
}

} // namespace gtic
