#pragma once

#include <string>

#include "imgui.h"

namespace gtic {

namespace ui {

// All canvas items (RecipeNode and GraphEdge) inherit IWidget
class IWidget {
public:
  virtual ~IWidget() = default;

  virtual void PollEvent() = 0;
  virtual void DrawUI() = 0;

  bool IsMouseOver() const;

protected:
  std::string m_name = {};
  ImVec2 m_position = {};
  ImVec2 m_size = {};
  bool m_visible = true;
};

} // namespace ui

} // namespace gtic
