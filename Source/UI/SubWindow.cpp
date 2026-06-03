#include "SubWindow.h"

#include "imgui.h"

#include "Application/Application.h"
#include "Core/ProductionGraph.h"
#include "Core/Recipe.h"
#include "Core/RecipeNode.h"

namespace gtic {

void ui::DebugPanel::DrawUI() {
  ImGui::SetNextWindowSize({360, 480}, ImGuiCond_FirstUseEver);
  if (!ImGui::Begin("Debug Info", nullptr)) {
    ImGui::End();
    return;
  }

  auto &app = gtic::Application::GetInstance();
  auto &graph = core::ProductionGraph::GetInstance();

  // ---- mouse ----
  ImVec2 mouseScreen = ImGui::GetMousePos();
  ImGui::Text("Mouse");
  ImGui::BulletText("Screen:     (%.0f, %.0f)", mouseScreen.x, mouseScreen.y);
  ImGui::BulletText("Down  L:    %s",
                    ImGui::IsMouseDown(ImGuiMouseButton_Left) ? "Y" : "N");
  ImGui::BulletText("Down  R:    %s",
                    ImGui::IsMouseDown(ImGuiMouseButton_Right) ? "Y" : "N");
  ImGui::BulletText("Click L:    %s",
                    ImGui::IsMouseClicked(ImGuiMouseButton_Left) ? "Y" : "N");
  ImGui::BulletText("Click R:    %s",
                    ImGui::IsMouseClicked(ImGuiMouseButton_Right) ? "Y" : "N");

  ImGui::Separator();

  // ---- graph ----
  ImGui::Text("ProductionGraph");
  ImGui::BulletText("Nodes:       %d", (int)graph.GetNodes().size());
  ImGui::BulletText("Edges:       %d", (int)graph.GetEdges().size());

  ImGui::Spacing();
  ImGui::Text("Nodes:");
  for (const auto &nodePtr : graph.GetNodes()) {
    if (!nodePtr)
      continue;
    const auto &recipe = nodePtr->GetActualRecipe();
    bool isSel = (app.GetSelectedNode().lock() != nullptr);
    if (isSel)
      ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 200, 80, 255));

    ImGui::BulletText("%s  (in:%d out:%d) %s", recipe.m_name.c_str(),
                      (int)recipe.m_inputs.size(), (int)recipe.m_outputs.size(),
                      isSel ? "<-" : "");

    if (isSel)
      ImGui::PopStyleColor();
  }

  ImGui::Separator();

  // ---- selected node ----
  auto selNode = app.GetSelectedNode().lock();
  if (selNode) {
    ImGui::Text("Selected Node:");
    ImGui::BulletText("Name:   %s", selNode->m_name.c_str());
    auto sz = selNode->m_size;
    ImGui::BulletText("Size:   (%.0f, %.0f)", sz.x, sz.y);
    ImGui::BulletText("Slots:  %d", (int)selNode->m_itemSlots.size());
  } else {
    ImGui::TextDisabled("Selected Node: (none)");
  }

  ImGui::Separator();

  // ---- debug overlay toggle ----
#ifdef _DEBUG
  ImGui::Checkbox("Show Debug Overlay", &g_showDebugOverlay);
  if (g_showDebugOverlay)
    ImGui::TextColored({1.0f, 0.3f, 0.3f, 1.0f},
                       "Overlay ON — bright red wireframes visible");
#endif

  ImGui::End();
}

} // namespace gtic
