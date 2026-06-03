#pragma once

#include <memory>
#include <vector>

#include "Broadcast.h"

namespace gtic {

namespace ui {

class RecipeNode;

}

namespace core {

// forward declaration
class GraphEdge;

class RecipeNode : public IBroadcastable {
public:
  RecipeNode(Recipe baseRecipe);

  virtual void Broadcast(std::weak_ptr<const IBroadcastable> receiver,
                         Item newItem) const override;

  const Recipe &GetBaseRecipe() const { return m_baseRecipe; }
  const Recipe &GetActualRecipe() const { return m_actualRecipe; }

private:
  Recipe m_baseRecipe = {};
  Recipe m_actualRecipe = {};
  float m_actualRecipeMultiplier = 1.0f; // m_actualRecipe / m_baseRecipe
  std::vector<std::weak_ptr<const GraphEdge>> m_inEdges = {};
  std::vector<std::weak_ptr<const GraphEdge>> m_outEdges = {};

  void UpdateActualRecipe();
};

} // namespace core

} // namespace gtic