#include "Application.h"

#include <GLFW/glfw3.h>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

#include "UI/RecipeNode.h"
#include "imgui_impl_glfw.h"

#include "Core/ProductionGraph.h"
#include "UI/UIRenderer.h"

namespace {

void glfw_error_callback(int error, const char *description) {
  fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

} // namespace

namespace gtic {

void Application::Init() {
  // init core::graph
  //......

  // init glfw
  glfwSetErrorCallback(glfw_error_callback);
  if (!glfwInit()) {
    throw std::runtime_error("Application::Init(): Failed to initialize GLFW");
  }

// Create window with Vulkan context
#ifdef USE_VULKAN
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
#endif
  float main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(
      glfwGetPrimaryMonitor()); // Valid on GLFW 3.3+ only
  m_glfwWindow =
      glfwCreateWindow((int)(1280 * main_scale), (int)(800 * main_scale),
                       "GregTech Industry Calculator", nullptr, nullptr);
  if (!glfwVulkanSupported()) {
    throw std::runtime_error("Application::Init(): GLFW: Vulkan not supported");
  }

  // collect glfw extensions
  std::vector<const char *> extensions = {};
  uint32_t extensions_count = 0;
  const char **glfw_extensions =
      glfwGetRequiredInstanceExtensions(&extensions_count);
  for (uint32_t i = 0; i < extensions_count; i++) {
    extensions.push_back(glfw_extensions[i]);
  }

  // init ui::renderer
  ui::UIRenderer::GetInstance().Init(m_glfwWindow, std::move(extensions),
                                     main_scale);

  // load Default Nodes
  LoadDefaultGraph();
}

void Application::Loop() {
  while (!glfwWindowShouldClose(m_glfwWindow)) {

    // Poll and handle events (inputs, window resize, etc.)
    // You can read the io.WantCaptureMouse, io.WantCaptureKeyboard flags to
    // tell if dear imgui wants to use your inputs.
    // - When io.WantCaptureMouse is true, do not dispatch mouse input data to
    // your main application, or clear/overwrite your copy of the mouse data.
    // - When io.WantCaptureKeyboard is true, do not dispatch keyboard input
    // data to your main application, or clear/overwrite your copy of the
    // keyboard data. Generally you may always pass all inputs to dear imgui,
    // and hide them from your application based on those two flags.
    glfwPollEvents();

    ui::UIRenderer::GetInstance().Loop();
  }
}

void Application::Exit() {
  ui::UIRenderer::GetInstance().Exit();

  glfwDestroyWindow(m_glfwWindow);
  glfwTerminate();
}

void Application::AddNode() {
  // auto& coreNode = core::ProductionGraph::AddNode();
  // auto& uiNode = ui::GraphCanvas::AddNode(coreNode);
  //......
}

void Application::LoadDefaultGraph() {
  // AddNode();
  // AddNode();
  // AddNode();
  //......
}

} // namespace gtic
