#pragma once

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_vulkan.h"

#define GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

class Renderer {
public:
    bool Init(GLFWwindow* window);
    bool BeginFrame();
    void EndFrame();
    void Shutdown();

    static float GetMonitorScale();

private:
    VkInstance               m_Instance = VK_NULL_HANDLE;
    VkPhysicalDevice         m_PhysicalDevice = VK_NULL_HANDLE;
    VkDevice                 m_Device = VK_NULL_HANDLE;
    uint32_t                 m_QueueFamily = (uint32_t)-1;
    VkQueue                  m_Queue = VK_NULL_HANDLE;
    VkPipelineCache          m_PipelineCache = VK_NULL_HANDLE;
    VkDescriptorPool         m_DescriptorPool = VK_NULL_HANDLE;

    ImGui_ImplVulkanH_Window m_MainWindowData{};
    uint32_t                 m_MinImageCount = 2;
    bool                     m_SwapChainRebuild = false;

    GLFWwindow*              m_Window = nullptr;

#ifdef _DEBUG
    VkDebugReportCallbackEXT m_DebugReport = VK_NULL_HANDLE;
#endif

    void SetupVulkan(const ImVector<const char*>& instance_extensions);
    void SetupVulkanWindow(VkSurfaceKHR surface, int width, int height);
    void CleanupVulkan();
    void CleanupVulkanWindow();
    void FrameRender(ImDrawData* draw_data);
    void FramePresent();

    static void CheckVkResult(VkResult err);
};
