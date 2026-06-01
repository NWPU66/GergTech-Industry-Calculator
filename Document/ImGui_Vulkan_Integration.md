# ImGui + GLFW + Vulkan 集成流程

> 基于 Dear ImGui 官方示例 (`Reference/imgui/imgui_example_glfw_vulkan.cpp`) 整理，说明在 GLFW 窗口中借助 Vulkan 渲染 ImGui 的完整初始化与主循环流程。

## 1. 依赖关系

```
ImGui (UI 绘制)
  ├── ImGui_Impl_Glfw (平台后端: 输入事件、窗口管理)
  └── ImGui_Impl_Vulkan (渲染后端: 将 ImGui DrawData 提交到 Vulkan)
        └── Vulkan (GPU 渲染)
              └── GLFW (窗口表面 VkSurfaceKHR)
```

## 2. 整体流程概览

```
GLFW 初始化
  → Vulkan Instance 创建
  → 物理设备选择 + 逻辑设备创建
  → Descriptor Pool 创建
  → GLFW 窗口创建 + Vulkan Surface
  → SwapChain + RenderPass + Framebuffer
  → ImGui Context 创建
  → ImGui_Impl_Glfw_InitForVulkan(window)
  → ImGui_Impl_Vulkan_Init(init_info)
  → 主循环 {
        glfwPollEvents()
        ImGui_ImplVulkan_NewFrame()
        ImGui_ImplGlfw_NewFrame()
        ImGui::NewFrame()

        // 你的 UI 代码
        ImGui::Begin("...")
        // widgets...
        ImGui::End()

        ImGui::Render()
        FrameRender()   // Vulkan 录制命令 → 提交
        FramePresent()  // VkQueuePresentKHR
    }
  → 清理 (ImGui Shutdown → Vulkan Cleanup → GLFW Terminate)
```

## 3. 关键步骤详解

### 3.1 GLFW 初始化

```cpp
glfwSetErrorCallback(error_callback);
glfwInit();

// 关键：告诉 GLFW 不创建 OpenGL context
glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

// 获取监视器缩放
float scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
GLFWwindow* window = glfwCreateWindow(
    (int)(1280 * scale), (int)(800 * scale),
    "GTIC", nullptr, nullptr
);

// 验证 Vulkan 支持
if (!glfwVulkanSupported()) { /* error */ }
```

### 3.2 Vulkan Instance 创建

```cpp
// 从 GLFW 获取所需的 Instance Extension
uint32_t ext_count;
const char** glfw_exts = glfwGetRequiredInstanceExtensions(&ext_count);

// 构建 VkInstanceCreateInfo
VkInstanceCreateInfo info = {};
info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
info.enabledExtensionCount = ext_count;
info.ppEnabledExtensionNames = glfw_exts;

// 可选: 调试层
#ifdef _DEBUG
const char* layers[] = { "VK_LAYER_KHRONOS_validation" };
info.enabledLayerCount = 1;
info.ppEnabledLayerNames = layers;
// 还需添加 VK_EXT_debug_report extension
#endif

vkCreateInstance(&info, nullptr, &g_Instance);
```

### 3.3 物理设备与逻辑设备

```cpp
// 选择 GPU（ImGui 提供辅助函数）
g_PhysicalDevice = ImGui_ImplVulkanH_SelectPhysicalDevice(g_Instance);

// 选择图形队列族
g_QueueFamily = ImGui_ImplVulkanH_SelectQueueFamilyIndex(g_PhysicalDevice);

// 创建设备（需要 VK_KHR_swapchain extension）
VkDeviceCreateInfo info = {};
info.queueCreateInfoCount = 1;
info.pQueueCreateInfos = &queue_info;  // 1 个 Queue
info.enabledExtensionCount = 1;
info.ppEnabledExtensionNames = { "VK_KHR_swapchain" };
vkCreateDevice(g_PhysicalDevice, &info, nullptr, &g_Device);

// 获取队列句柄
vkGetDeviceQueue(g_Device, g_QueueFamily, 0, &g_Queue);
```

### 3.4 Descriptor Pool

ImGui 需要 Descriptor Pool 来分配纹理/字体等描述符：

```cpp
VkDescriptorPoolSize pool_sizes[] = {
    { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1 },
};
VkDescriptorPoolCreateInfo info = {};
info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
info.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
info.maxSets = 1;
info.poolSizeCount = 1;
info.pPoolSizes = pool_sizes;
vkCreateDescriptorPool(g_Device, &info, nullptr, &g_DescriptorPool);
```

### 3.5 Vulkan Surface + SwapChain

```cpp
// 从 GLFW 窗口创建 Surface
VkSurfaceKHR surface;
glfwCreateWindowSurface(g_Instance, window, nullptr, &surface);

// 选 Surface 格式和 Present Mode
wd->SurfaceFormat = ImGui_ImplVulkanH_SelectSurfaceFormat(
    g_PhysicalDevice, surface,
    { VK_FORMAT_B8G8R8A8_UNORM }, 1,
    VK_COLORSPACE_SRGB_NONLINEAR_KHR
);
wd->PresentMode = VK_PRESENT_MODE_FIFO_KHR;  // VSync

// 创建 SwapChain + RenderPass + Framebuffer（ImGui 辅助函数）
ImGui_ImplVulkanH_CreateOrResizeWindow(
    g_Instance, g_PhysicalDevice, g_Device,
    wd, g_QueueFamily, nullptr,
    width, height, g_MinImageCount, 0
);
```

### 3.6 ImGui 初始化

```cpp
IMGUI_CHECKVERSION();
ImGui::CreateContext();
ImGuiIO& io = ImGui::GetIO();
io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;   // 启用 Docking

// 样式
ImGui::StyleColorsDark();

// HiDPI 缩放
ImGuiStyle& style = ImGui::GetStyle();
style.ScaleAllSizes(scale);

// 平台后端（GLFW）
ImGui_ImplGlfw_InitForVulkan(window, true);

// 渲染后端（Vulkan）
ImGui_ImplVulkan_InitInfo init_info = {};
init_info.Instance = g_Instance;
init_info.PhysicalDevice = g_PhysicalDevice;
init_info.Device = g_Device;
init_info.QueueFamily = g_QueueFamily;
init_info.Queue = g_Queue;
init_info.PipelineCache = g_PipelineCache;
init_info.DescriptorPool = g_DescriptorPool;
init_info.MinImageCount = g_MinImageCount;
init_info.ImageCount = wd->ImageCount;
init_info.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
init_info.CheckVkResultFn = check_vk_result;
ImGui_ImplVulkan_Init(&init_info);
```

### 3.7 主循环

```cpp
while (!glfwWindowShouldClose(window)) {
    // --- 事件处理 ---
    glfwPollEvents();

    // --- 窗口最小化检测 ---
    if (glfwGetWindowAttrib(window, GLFW_ICONIFIED)) {
        ImGui_ImplGlfw_Sleep(10);  // 节省 CPU
        continue;
    }

    // --- SwapChain 重建（窗口大小变化）---
    int fb_w, fb_h;
    glfwGetFramebufferSize(window, &fb_w, &fb_h);
    if (fb_w > 0 && fb_h > 0 &&
        (g_SwapChainRebuild || wd->Width != fb_w || wd->Height != fb_h)) {
        ImGui_ImplVulkanH_CreateOrResizeWindow(
            g_Instance, g_PhysicalDevice, g_Device,
            wd, g_QueueFamily, nullptr, fb_w, fb_h,
            g_MinImageCount, 0
        );
        g_SwapChainRebuild = false;
    }

    // --- ImGui 帧开始 ---
    ImGui_ImplVulkan_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // --- 你的 UI 代码 ---
    // ImGui::Begin(...); ImGui::End(); ...

    // --- 渲染 ---
    ImGui::Render();
    ImDrawData* draw_data = ImGui::GetDrawData();
    if (draw_data->DisplaySize.x > 0 && draw_data->DisplaySize.y > 0) {
        FrameRender(wd, draw_data);   // 录制 Vulkan 命令 → vkQueueSubmit
        FramePresent(wd);             // vkQueuePresentKHR
    }
}
```

### 3.8 清理

```cpp
vkDeviceWaitIdle(g_Device);

ImGui_ImplVulkan_Shutdown();
ImGui_ImplGlfw_Shutdown();
ImGui::DestroyContext();

// 销毁 SwapChain / RenderPass / Framebuffer
ImGui_ImplVulkanH_DestroyWindow(g_Instance, g_Device, wd, nullptr);
vkDestroySurfaceKHR(g_Instance, wd->Surface, nullptr);

vkDestroyDescriptorPool(g_Device, g_DescriptorPool, nullptr);
vkDestroyDevice(g_Device, nullptr);
vkDestroyInstance(g_Instance, nullptr);

glfwDestroyWindow(window);
glfwTerminate();
```

## 4. 帧渲染细节

每帧的 Vulkan 渲染分四个步骤：

### 4.1 获取下一张 SwapChain Image

```cpp
vkAcquireNextImageKHR(g_Device, wd->Swapchain, UINT64_MAX,
    image_acquired_semaphore, VK_NULL_HANDLE, &wd->FrameIndex);
```

### 4.2 等待前一帧完成 + 重置 CommandBuffer

```cpp
vkWaitForFences(g_Device, 1, &fd->Fence, VK_TRUE, UINT64_MAX);
vkResetFences(g_Device, 1, &fd->Fence);
vkResetCommandPool(g_Device, fd->CommandPool, 0);
```

### 4.3 录制渲染命令

```cpp
vkBeginCommandBuffer(fd->CommandBuffer, &begin_info);

// 开始 RenderPass
VkRenderPassBeginInfo rp_info = {};
rp_info.renderPass = wd->RenderPass;
rp_info.framebuffer = fd->Framebuffer;
// ... extent, clear values ...
vkCmdBeginRenderPass(fd->CommandBuffer, &rp_info, VK_SUBPASS_CONTENTS_INLINE);

// 核心：ImGui 将 UI 绘制命令录制到 CommandBuffer
ImGui_ImplVulkan_RenderDrawData(draw_data, fd->CommandBuffer);

vkCmdEndRenderPass(fd->CommandBuffer);
vkEndCommandBuffer(fd->CommandBuffer);
```

### 4.4 提交

```cpp
VkSubmitInfo submit = {};
submit.waitSemaphoreCount = 1;
submit.pWaitSemaphores = &image_acquired_semaphore;
submit.pWaitDstStageMask = &wait_stage;
submit.commandBufferCount = 1;
submit.pCommandBuffers = &fd->CommandBuffer;
submit.signalSemaphoreCount = 1;
submit.pSignalSemaphores = &render_complete_semaphore;

vkQueueSubmit(g_Queue, 1, &submit, fd->Fence);
```

## 5. 在 GTIC 中的封装方案

将上述流程封装到 `UI/UIRenderer.cpp` 中：

```cpp
class UIRenderer {
public:
    bool Init(GLFWwindow* window);
    void BeginFrame();
    void EndFrame();
    void Shutdown();

private:
    VkInstance m_Instance;
    VkPhysicalDevice m_PhysicalDevice;
    VkDevice m_Device;
    VkQueue m_Queue;
    VkDescriptorPool m_DescriptorPool;
    ImGui_ImplVulkanH_Window m_WindowData;  // SwapChain 等
    // ...
};
```

简化 main.cpp 的调用：

```cpp
int main() {
    // GLFW
    glfwInit();
    GLFWwindow* window = glfwCreateWindow(...);

    // UIRenderer (Vulkan + ImGui 一体化)
    UIRenderer renderer;
    renderer.Init(window);

    // Main loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        renderer.BeginFrame();

        // --- App UI ---
        // MainWindow::Draw();

        renderer.EndFrame();
    }

    renderer.Shutdown();
    glfwDestroyWindow(window);
    glfwTerminate();
}
```

## 6. 关键注意事项

1. **最小 SwapChain Image 数量** ≥ 2，使用 FIFO present mode (VSync)
2. **Descriptor Pool** 大小要足够，初始用 ImGui 推荐的最小值即可，动态纹理多了再扩容
3. **窗口 resize 时** SwapChain 需要重建（检测到 VK_ERROR_OUT_OF_DATE_KHR）
4. **最小化时** 跳过渲染，用 `ImGui_ImplGlfw_Sleep(10)` 节省 CPU
5. **多帧飞行**：示例使用 Semaphore + Fence 同步，支持 2 帧飞行
6. **验证层**：Debug 构建开启 `VK_LAYER_KHRONOS_validation`
7. **Volk**：可选使用 Volk 加载 Vulkan 扩展，简化跨平台 Vulkan 加载
