#include "NodeEditor.h"

#include "imgui.h"

#include "Application/Application.h"

namespace gtic {

void ui::NodeEditor::DrawUI() {
  auto &app = gtic::Application::GetInstance();

  ImGui::Begin("Node Editor", nullptr,
               ImGuiWindowFlags_NoMove |                    //
                   ImGuiWindowFlags_NoResize |              //
                   ImGuiWindowFlags_NoCollapse |            //
                   ImGuiWindowFlags_NoBringToFrontOnFocus); //

  ImGui::BeginChild("Node Property", ImVec2(0, 0), ImGuiWindowFlags_None);

  auto selectedNode = app.GetSelectedNode().lock();
  if (selectedNode == nullptr) {
    ImGui::SetCursorPosY(ImGui::GetContentRegionAvail().y * 0.4f);
    ImGui::TextDisabled("  Select a node to edit its properties.");
    ImGui::EndChild();
    ImGui::End();
    return;
  }

  ImGui::EndChild();
  ImGui::End();
}

} // namespace gtic