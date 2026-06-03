#pragma once

#include <memory>
#include <vector>

#include "Core/Utility.h"
#include "UI/GraphEdge.h"
#include "UI/RecipeNode.h"

namespace gtic {

namespace ui {

class GraphCanvas {
  CONFIG_SINGLETON(GraphCanvas);

public:
  void DrawUI();

  std::weak_ptr<ui::RecipeNode> AddNode(RecipeNodeCreateInfo createInfo);

private:
  std::vector<std::shared_ptr<ui::RecipeNode>> m_uiNodes = {};
  std::vector<std::shared_ptr<ui::GraphEdge>> m_uiEdges = {};

  // end() means the top of IWidget
  // every time you deal with PollEvents, you should search from end to begin
  std::vector<std::weak_ptr<ui::RecipeNode>> m_sortedUINodes = {};

  void PollEvents();
  void DrawGridUI(float gridStep);
};

} // namespace ui

} // namespace gtic