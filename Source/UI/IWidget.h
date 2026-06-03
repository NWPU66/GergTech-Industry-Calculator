#pragma once

#include <string>
#include <utility>

#include "imgui.h"

#include "UI/Utility.h"

namespace gtic {

namespace ui {

class RecipeNode;
class DebugPanel;

// convert canvas-space coordinate to screen-space for ImDrawList drawing.
// IWidget::m_position always stores canvas-space (relative to GraphCanvas
// origin).
inline ImVec2 ToScreen(ImVec2 canvasPos) {
  return ImGui::GetWindowPos() + ImGui::GetWindowContentRegionMin() + canvasPos;
}

struct WidgetCreateInfo {
  std::string m_name = {};
  ImVec2 m_position = {};
  ImVec2 m_size = {};
  bool m_visible = true;
  ImColor m_tintColor = ImColor(255, 255, 255, 255);
};

enum class WidgetAnchorType {
  TopLeft,
  TopRight,
  BottomLeft,
  BottomRight,
  Top,
  Bottom,
  Left,
  Right,
  Center
};

// =============================================================================
// IWidget — base class for all canvas widgets (RecipeNode, GraphEdge, etc.)
//
// Lifecycle Overview
// ------------------
// A widget goes through these phases from creation to each frame's render:
//
//   1. CONSTRUCTION (once)
//      Constructor initialises only essential members (type, parent pointer, …).
//      It does NOT compute size or create children — that is deferred.
//      m_isDirty starts as `true` so the first DrawUI triggers layout.
//
//   2. PROPERTY SETUP (once, after construction)
//      The parent widget (or factory code) sets m_name, m_position, m_size,
//      m_visible, m_tintColor directly on the public fields.
//      Then it calls UpdateWidget() manually to compute the widget's own size
//      and create/position any child widgets.
//
//   3. DIRTY MARKING (on data change)
//      When a PollEvent() handler changes state that affects layout
//      (e.g. collapse toggle), it calls m_parent->SetDirty().
//      SetDirty() sets m_isDirty = true, signalling that this widget and
//      its subtree need re-layout on the next DrawUI.
//
//   4. LAZY RE-LAYOUT (every frame, if needed)
//      IWidget::DrawUI() — the base implementation — checks m_isDirty:
//        if (m_isDirty) {
//            UpdateWidget();   // virtual — subclass computes size + repositions children
//            m_isDirty = false;
//        }
//      Every derived DrawUI() MUST call IWidget::DrawUI() first.
//
//   5. RENDER (every frame)
//      After the dirty check, DrawUI() draws the widget's visual
//      representation using ImDrawList (via ToScreen() for coordinate
//      conversion from canvas-space to screen-space).
//
//   6. EVENT DISPATCH (every frame, before DrawUI)
//      GraphCanvas::PollEvents() walks the widget tree via IsMouseOver(),
//      finds the top-most widget under the cursor, and calls its PollEvent().
//      Widgets with children should delegate IsMouseOver() to children first
//      (front-to-back), then fall back to their own bounding box.
//
// Coordinate System
// -----------------
// m_position is ALWAYS canvas-space (relative to the GraphCanvas window's
// content-region origin).  ToScreen(canvasPos) converts to screen-space by
// adding ImGui::GetWindowPos() + ImGui::GetWindowContentRegionMin().
// GetWidgetAnchor() returns canvas-space anchor points; callers must apply
// ToScreen() themselves before passing coordinates to ImDrawList.
//
// Ownership
// ---------
// IWidget does NOT own its children through the base class.  Each concrete
// widget (RecipeNode, NodeTitle, …) stores children as value members or
// unique_ptr members and is responsible for their lifetimes.
// =============================================================================
class IWidget {
public:
  IWidget() = default;
  IWidget(WidgetCreateInfo createInfo);

  virtual ~IWidget() = default;

  virtual void PollEvent() = 0;
  virtual void DrawUI();
#ifdef _DEBUG
  virtual void DrawDebugUI();
#endif

  virtual void UpdateWidget() = 0;
  virtual std::pair<bool, IWidget *> IsMouseOver() const;
  ImVec2 GetWidgetAnchor(WidgetAnchorType anchorType) const;
  void SetDirty() { m_isDirty = true; }

  static WidgetCreateInfo CreateRandomWidget();

  // public properties — set directly, then call UpdateWidget() manually
  std::string m_name = {};
  ImVec2 m_position = {};
  ImVec2 m_size = {};
  bool m_visible = true;
  ImColor m_tintColor = ImColor(255, 255, 255, 255);
  bool m_isDirty = true;
};

} // namespace ui

} // namespace gtic
