#include "GraphCanvas.h"

#include <algorithm>
#include <memory>
#include <utility>

#include "imgui.h"

namespace gtic {

namespace {

constexpr float kGridStep = 12.0f;

}

void ui::GraphCanvas::DrawUI() {
  // create canvas
  ImGui::Begin("Graph Canvas", nullptr,
               ImGuiWindowFlags_NoMove |                    //
                   ImGuiWindowFlags_NoResize |              //
                   ImGuiWindowFlags_NoCollapse |            //
                   ImGuiWindowFlags_NoBringToFrontOnFocus); //

  // deal with mouse input first
  PollEvents();

  // ---- grid background ----
  DrawGridUI(kGridStep);

  // TODO -
  // Draw hight lighted

  // Draw Graph edges
  for (const auto &edge : m_uiEdges)
    edge->DrawUI();
  // Draw nodes
  for (const auto &node : m_uiNodes)
    node->DrawUI();

  // TODO -
  // others, like context menu after right click

  ImGui::End();
}

std::weak_ptr<ui::RecipeNode>
ui::GraphCanvas::AddNode(ui::RecipeNodeCreateInfo createInfo) {
  auto uiNode = std::make_shared<ui::RecipeNode>(std::move(createInfo));
  m_uiNodes.push_back(uiNode);

  m_sortedUINodes.push_back(uiNode);
  // TODO - focus on the new node
  // place it on the top of m_sortedUINodes
  // set focus

  return uiNode;
}

void ui::GraphCanvas::PollEvents() {
  // search nodes for the widget under the mouse (front-to-back in z-order)
  IWidget *widgetHitted = nullptr;
  for (auto it = m_uiNodes.rbegin(); it != m_uiNodes.rend(); ++it) {
    auto [hit, ptr] = (*it)->IsMouseOver();
    if (hit) {
      widgetHitted = ptr;
      break;
    }
  }
  // search edges (drawn behind nodes)
  if (!widgetHitted) {
    for (auto it = m_uiEdges.rbegin(); it != m_uiEdges.rend(); ++it) {
      auto [hit, ptr] = (*it)->IsMouseOver();
      if (hit) {
        widgetHitted = ptr;
        break;
      }
    }
  }

  // invoke corresponding event
  if (widgetHitted) {
    widgetHitted->PollEvent();
  }
  // TODO -
  // else: no widget hit — future: canvas-level interaction (pan, context menu)
}

void ui::GraphCanvas::DrawGridUI(float gridStep) {
  ImDrawList *dl = ImGui::GetWindowDrawList();
  ImVec2 canvasOrigin =
      ImGui::GetWindowPos() + ImGui::GetWindowContentRegionMin();
  ImVec2 canvasSize = ImGui::GetContentRegionAvail();
  const ImU32 gridColor = IM_COL32(255, 255, 255, 12);

  float startX = canvasOrigin.x - fmodf(canvasOrigin.x, gridStep);
  float startY = canvasOrigin.y - fmodf(canvasOrigin.y, gridStep);
  for (float x = startX; x < canvasOrigin.x + canvasSize.x; x += gridStep)
    dl->AddLine({x, canvasOrigin.y}, {x, canvasOrigin.y + canvasSize.y},
                gridColor, 1.0f);
  for (float y = startY; y < canvasOrigin.y + canvasSize.y; y += gridStep)
    dl->AddLine({canvasOrigin.x, y}, {canvasOrigin.x + canvasSize.x, y},
                gridColor, 1.0f);
}

} // namespace gtic
