#pragma once

#include <memory>
#include <vector>

#include "Core/Recipe.h"
#include "Core/Utility.h"
#include "GraphEdge.h"
#include "RecipeNode.h"

namespace gtic {

namespace core {

// Singleton
class ProductionGraph {
  CONFIG_SINGLETON(ProductionGraph);

public:
  std::weak_ptr<core::RecipeNode> AddNode(core::Recipe baseRecipe);

  const auto &GetNodes() const { return m_nodes; }
  const auto &GetEdges()  const { return m_edges; }

private:
  std::vector<std::shared_ptr<core::RecipeNode>> m_nodes;
  std::vector<std::shared_ptr<core::GraphEdge>> m_edges;
};

} // namespace core

} // namespace gtic