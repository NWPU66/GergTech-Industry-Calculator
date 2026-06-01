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
  static void InitDefaultGraph();

private:
  std::vector<std::shared_ptr<RecipeNode>> m_nodes;
  std::vector<std::shared_ptr<GraphEdge>> m_edges;
};

} // namespace core

} // namespace gtic