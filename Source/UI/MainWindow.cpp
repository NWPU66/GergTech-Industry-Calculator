#include "UI/MainWindow.h"
#include "UI/NodeGraphCanvas.h"
#include "UI/NodeEditorPanel.h"
#include "UI/DebugPanel.h"
#include "App/Application.h"

#include "imgui.h"

namespace gtic {

static constexpr float PANEL_SPLIT = 0.65f;
static bool s_showDemoWindow  = false;

#ifdef _DEBUG
static bool s_showDebugWindow = true;
#else
static bool s_showDebugWindow = false;
#endif

void DrawMainWindow() {
    ImVec2 vpSize = ImGui::GetMainViewport()->WorkSize;
    ImVec2 vpPos  = ImGui::GetMainViewport()->WorkPos;

    float leftW  = vpSize.x * PANEL_SPLIT;
    float rightW = vpSize.x - leftW;
    float menuH  = ImGui::GetFrameHeight();

    // ---- menu bar ----
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("Graph")) {
            if (ImGui::MenuItem("Add Node")) {
                auto& app  = Application::Instance();
                int   n    = (int)app.GetGraph().GetNodes().size();
                float col  = 30.0f + n * 220.0f;
                auto* node = const_cast<RecipeNode*>(app.AddNode("Node " + std::to_string(n + 1), "SingleBlockMachine"));
                if (node) {
                    node->position = {col, 80.0f};
                    if (n % 2 == 1) node->position.y += 140.0f;
                }
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Delete Selected", nullptr, false,
                                !Application::Instance().GetSelectedNodeId().empty())) {
                Application::Instance().RemoveSelectedNode();
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("View")) {
            ImGui::MenuItem("Demo Window", nullptr, &s_showDemoWindow);
            ImGui::MenuItem("Debug Info",   nullptr, &s_showDebugWindow);
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }

    // ---- left panel: node graph canvas ----
    ImGui::SetNextWindowPos({vpPos.x, vpPos.y + menuH});
    ImGui::SetNextWindowSize({leftW, vpSize.y - menuH});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

    ImGui::Begin("##LeftPanel", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove |
                 ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                 ImGuiWindowFlags_NoBringToFrontOnFocus);

    DrawNodeGraphCanvas();

    ImGui::End();

    // ---- right panel: property editor ----
    ImGui::SetNextWindowPos({vpPos.x + leftW, vpPos.y + menuH});
    ImGui::SetNextWindowSize({rightW, vpSize.y - menuH});

    ImGui::Begin("##RightPanel", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove |
                 ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                 ImGuiWindowFlags_NoBringToFrontOnFocus);

    // Title header for the right panel
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 cursor   = ImGui::GetCursorScreenPos();
    ImVec2 avail    = ImGui::GetContentRegionAvail();
    dl->AddRectFilled(cursor, {cursor.x + avail.x, cursor.y + 28}, IM_COL32(40, 42, 54, 255));
    dl->AddText({cursor.x + 10, cursor.y + 5}, IM_COL32(180, 182, 194, 255), "Properties");
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 34);

    DrawNodeEditorPanel();

    ImGui::End();

    ImGui::PopStyleVar(2);

    if (s_showDemoWindow)  ImGui::ShowDemoWindow(&s_showDemoWindow);
    if (s_showDebugWindow) DrawDebugPanel();
}

} // namespace gtic
