#pragma once

#include <memory>

#include "Broadcast.h"

namespace gtic {

namespace core {

// forward declaration
class RecipeNode;

class GraphEdge : public IBroadcastable {
public:
  virtual void Broadcast(std::weak_ptr<const IBroadcastable> receiver,
                         Item newItem) const override;

private:
  const RecipeNode *m_fromNode = nullptr;
  const RecipeNode *m_toNode = nullptr;
};

} // namespace core

} // namespace gtic