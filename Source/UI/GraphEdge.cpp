#include "GraphEdge.h"

#include "imgui.h"

#include "UI/IWidget.h"

namespace gtic {

ui::GraphEdge::GraphEdge(std::weak_ptr<core::GraphEdge> coreEdge)
    : m_coreEdge(coreEdge) {}

void ui::GraphEdge::UpdateWidget() {
  // edges have no intrinsic size; they are drawn as lines between nodes.
  // m_position and m_size are set by the parent (GraphCanvas) when connecting.
  if (m_size.x <= 0.0f)
    m_size = {1.0f, 1.0f};
}

void ui::GraphEdge::PollEvent() {
  // TODO - handle edge click for selection/deletion
}

std::pair<bool, ui::IWidget *> ui::GraphEdge::IsMouseOver() const {
  // TODO - hit-test against the bezier curve / line
  return {false, nullptr};
}

void ui::GraphEdge::DrawUI() {
  // TODO -
}

} // namespace gtic
