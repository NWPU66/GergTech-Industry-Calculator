#include "MainWindow.h"

#include <iostream>

#include "imgui.h"

#include "UI/GraphCanvas.h"
#include "UI/NodeEditor.h"
#include "UI/SubWindow.h"

namespace gtic {

void ui::MainWindow::DrawUI() {
  ImVec2 vpSize = ImGui::GetMainViewport()->WorkSize;
  ImVec2 vpPos = ImGui::GetMainViewport()->WorkPos;
  float leftW = vpSize.x * kPanelSplitRatio;
  float rightW = vpSize.x - leftW;

  // ---- menu bar ----
  if (ImGui::BeginMainMenuBar()) {
    if (ImGui::BeginMenu("Graph")) {
      if (ImGui::MenuItem("Add Node")) {
        // TODO - Application::AddNode();
        std::cout << "ui::MainWindow::DrawUI(): Add Node" << std::endl;
      }
      // ImGui::Separator();

      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("View")) {
      ImGui::MenuItem("Demo Window", nullptr, &ui::g_showDemoWindow);
      ImGui::MenuItem("Debug Info", nullptr, &ui::g_showDebugPanel);
      ImGui::EndMenu();
    }
    ImGui::EndMainMenuBar();
  }

  // ---- left panel ----
  ImGui::SetNextWindowPos({vpPos.x, vpPos.y});
  ImGui::SetNextWindowSize({leftW, vpSize.y});
  ui::GraphCanvas::GetInstance().DrawUI();

  // ---- right panel ----
  ImGui::SetNextWindowPos({vpPos.x + leftW, vpPos.y});
  ImGui::SetNextWindowSize({rightW, vpSize.y});
  ui::NodeEditor::DrawUI();
}

} // namespace gtic
