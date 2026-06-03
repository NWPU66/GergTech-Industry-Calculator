#include "Application.h"

#include <stdexcept>
#include <utility>
#include <vector>

#include "imgui_impl_glfw.h"

#include "Core/ProductionGraph.h"
#include "Core/Recipe.h"
#include "UI/GraphCanvas.h"
#include "UI/IWidget.h"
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
}

void Application::Loop() {
  while (!glfwWindowShouldClose(m_glfwWindow)) {
    // load Default Nodes
    SKIP_AT_FIRST_TIME(INVOKE_ONCE(LoadDefaultGraph()));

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

std::weak_ptr<ui::RecipeNode>
Application::AddNode(ui::WidgetCreateInfo createInfo, core::Recipe recipe) {
  auto &coreGraph = core::ProductionGraph::GetInstance();
  auto &uiGraph = ui::GraphCanvas::GetInstance();

  auto coreNode = coreGraph.AddNode(std::move(recipe));
  auto uiNode = uiGraph.AddNode({std::move(createInfo), coreNode});
  return uiNode;
}

void Application::LoadDefaultGraph() {
#define RECIPE core::Recipe::CreateDefaultRecipe()
#define WIDGET_INFO ui::IWidget::CreateRandomWidget()

  const int repeat = 3;
  for (int i = 0; i < repeat; ++i) {
    AddNode(WIDGET_INFO, RECIPE);
  }

#undef WIDGET_INFO
#undef RECIPE
}

} // namespace gtic
