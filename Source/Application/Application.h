#pragma once

#define GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include "Core/Utility.h"

#define USE_VULKAN

namespace gtic {

// Singleton
class Application {
  CONFIG_SINGLETON(Application);

public:
  void Init();
  void Loop();
  void Exit();

private:
  GLFWwindow *m_glfwWindow = nullptr; // special deconstruction in Exit()
};

} // namespace gtic
