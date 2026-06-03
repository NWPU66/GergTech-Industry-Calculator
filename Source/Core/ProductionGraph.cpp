#include "ProductionGraph.h"

#include <memory>
#include <utility>

#include "Core/RecipeNode.h"

namespace gtic {

std::weak_ptr<core::RecipeNode>
core::ProductionGraph::AddNode(core::Recipe baseRecipe) {
  auto rn = std::make_shared<core::RecipeNode>(std::move(baseRecipe));
  m_nodes.push_back(rn);
  return rn;
}

} // namespace gtic
