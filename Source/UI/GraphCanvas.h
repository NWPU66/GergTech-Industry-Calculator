#pragma once

#include "Core/Utility.h"
#include <memory>
#include <vector>

#include "UI/GraphEdge.h"
#include "UI/RecipeNode.h"

namespace gtic {

namespace ui {

class GraphCanvas {
  CONFIG_SINGLETON(GraphCanvas);

public:
  void DrawUI();

private:
  std::vector<std::shared_ptr<ui::RecipeNode>> m_uiNodes = {};
  std::vector<std::shared_ptr<ui::GraphEdge>> m_uiEdges = {};
  std::vector<std::weak_ptr<ui::RecipeNode>> m_sortedUINodes = {};

  void PollEvents();
};

} // namespace ui

} // namespace gtic