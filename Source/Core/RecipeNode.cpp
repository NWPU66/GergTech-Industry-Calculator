#include "RecipeNode.h"

#include <utility>

namespace gtic {

core::RecipeNode::RecipeNode(Recipe baseRecipe)
    : m_baseRecipe(std::move(baseRecipe)) {
  m_actualRecipe = m_baseRecipe; // copy
  m_actualRecipeMultiplier = 1.0f;
}

void core::RecipeNode::Broadcast(std::weak_ptr<const IBroadcastable> receiver,
                                 Item newItem) const {
  // TODO -
}

} // namespace gtic
