#pragma once

#include <memory>

#include "Recipe.h"

namespace gtic {

namespace core {

// only "RecipeNode" and "GraphEdge" can be broadcastable
class IBroadcastable {
public:
  virtual ~IBroadcastable() = default;
  
  virtual void Broadcast(std::weak_ptr<const IBroadcastable> receiver,
                         Item newItem) const = 0;

protected:
private:
};

} // namespace core

} // namespace gtic