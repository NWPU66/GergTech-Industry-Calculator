#include "UI/Renderer.h"
#include "UI/MainWindow.h"
#include "App/Application.h"

#include "imgui.h"

#ifdef _DEBUG

void initTestingGraph(){
    auto& app = gtic::Application::Instance();
    auto* n1 = const_cast<gtic::RecipeNode*>(app.AddNode("Iron Furnace", "SingleBlockMachine"));
    if (n1) {
        n1->position     = {60, 80};
        n1->color        = IM_COL32(0x68, 0x55, 0x4A, 0xFF);
        n1->inputLabels  = {"Ore", "Fuel"};
        n1->outputLabels = {"Ingot", "Slag"};
    }
    auto* n2 = const_cast<gtic::RecipeNode*>(app.AddNode("Macerator", "SingleBlockMachine"));
    if (n2) {
        n2->position     = {320, 80};
        n2->color        = IM_COL32(0x58, 0x68, 0x4A, 0xFF);
        n2->inputLabels  = {"Ingot", "Power"};
        n2->outputLabels = {"Dust", "Byproduct"};
    }
    auto* n3 = const_cast<gtic::RecipeNode*>(app.AddNode("Compressor", "SingleBlockMachine"));
    if (n3) {
        n3->position     = {580, 80};
        n3->color        = IM_COL32(0x68, 0x4A, 0x58, 0xFF);
        n3->inputLabels  = {"Dust", "Casing"};
        n3->outputLabels = {"Plate", "Scrap"};
    }
}

#endif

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

#ifdef _DEBUG
    initTestingGraph();
#endif

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        if (renderer.BeginFrame()) {
            gtic::DrawMainWindow();
            renderer.EndFrame();
        }
    }

    renderer.Shutdown();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
