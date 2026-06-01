#pragma once

#include <memory>
#include <vector>

#include "Core/Utility.h"
#include "GraphEdge.h"
#include "RecipeNode.h"

namespace gtic {

namespace core {

// Singleton
class ProductionGraph {
  CONFIG_SINGLETON(ProductionGraph);

public:
private:
  std::vector<std::shared_ptr<core::RecipeNode>> m_nodes;
  std::vector<std::shared_ptr<core::GraphEdge>> m_edges;
};

} // namespace core

} // namespace gtic