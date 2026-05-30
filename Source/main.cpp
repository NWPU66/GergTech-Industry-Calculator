#include "UI/Renderer.h"

int main(int, const char**) {
    glfwInit();

    float scale = Renderer::GetMonitorScale();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    GLFWwindow* window = glfwCreateWindow(
        (int)(1280 * scale), (int)(800 * scale),
        "GergTech Industry Calculator", nullptr, nullptr);

    if (!window) {
        glfwTerminate();
        return 1;
    }

    Renderer renderer;
    if (!renderer.Init(window)) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        if (renderer.BeginFrame()) {
            ImGui::ShowDemoWindow();
            renderer.EndFrame();
        }
    }

    renderer.Shutdown();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
