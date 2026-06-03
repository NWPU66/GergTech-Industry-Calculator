#pragma once

#include <memory>

#define GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include "Core/Recipe.h"
#include "Core/Utility.h"
#include "UI/IWidget.h"
#include "UI/RecipeNode.h"


#define USE_VULKAN

namespace gtic {

// Singleton
class Application {
  CONFIG_SINGLETON(Application);

public:
  void Init();
  void Loop();
  void Exit();

  std::weak_ptr<ui::RecipeNode> AddNode(ui::WidgetCreateInfo createInfo,
                                        core::Recipe recipe);

  std::weak_ptr<ui::RecipeNode> GetSelectedNode() { return m_selectedNode; }

private:
  GLFWwindow *m_glfwWindow = nullptr; // special deconstruction in Exit()

  std::weak_ptr<ui::RecipeNode> m_selectedNode = {};

  void LoadDefaultGraph();
};

} // namespace gtic
