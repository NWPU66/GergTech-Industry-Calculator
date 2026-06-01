#pragma once

#include <memory>
#include <vector>

#include "Broadcast.h"

namespace gtic {

namespace core {

// forward declaration
class GraphEdge;

class RecipeNode : public IBroadcastable {
public:
  virtual void Broadcast(std::weak_ptr<const IBroadcastable> receiver,
                         Item newItem) const override;

private:
  Recipe m_baseRecipe = {};
  Recipe m_actualRecipe = {};
  float m_actualRecipeMultiplier = 0.0f;  // ratio = m_actualRecipe / m_baseRecipe
  std::vector<std::weak_ptr<const GraphEdge>> m_inEdges = {};
  std::vector<std::weak_ptr<const GraphEdge>> m_outEdges = {};

  void UpdateActualRecipe();
};

} // namespace core

} // namespace gtic