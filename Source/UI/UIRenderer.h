#pragma once

#include <vector>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_vulkan.h"
#define GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include "Core/Utility.h"

namespace gtic {

namespace ui {

class UIRenderer {
  CONFIG_SINGLETON(UIRenderer);

public:
  void Init(GLFWwindow *glfwWindow,
            std::vector<const char *> instanceExtensions, float mainScale);
  void Loop();
  void Exit();

private:
  GLFWwindow *m_glfwWindow = nullptr;

  // Vulkan
  VkInstance m_vulkanInstance = VK_NULL_HANDLE;
  VkPhysicalDevice m_physicalDevice = VK_NULL_HANDLE;
  VkDevice m_device = VK_NULL_HANDLE;
  uint32_t m_queueFamily = (uint32_t)-1;
  VkQueue m_queue = VK_NULL_HANDLE;
  VkPipelineCache m_pipelineCache = VK_NULL_HANDLE;
  VkDescriptorPool m_descriptorPool = VK_NULL_HANDLE;
  bool m_swapChainRebuild = false;
  const uint32_t m_minImageCount = 2;

#ifdef _DEBUG
  VkDebugReportCallbackEXT m_debugReport = VK_NULL_HANDLE;
#endif

  // Imgui
  ImGui_ImplVulkanH_Window m_mainWindowData = {};

  void SetupVulkan(std::vector<const char *> instanceExtensions);
  void SetupVulkanPresentEngine();
  void SetupImgui(float mainScale);

  void DrawUI();
  void FrameRender();
  void FramePresent();
};

} // namespace ui

} // namespace gtic