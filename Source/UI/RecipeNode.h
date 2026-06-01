#pragma once

#include <memory>

#include "imgui.h"

#include "Core/RecipeNode.h"
#include "UI/IWidget.h"

namespace gtic {

namespace ui {

class RecipeNode : public IWidget {
public:
  std::weak_ptr<core::RecipeNode> GetCoreNode() { return m_coreNode; }

  // IWidget
  virtual void PollEvent() override;
  virtual void DrawUI() override;

private:
  std::weak_ptr<core::RecipeNode> m_coreNode = {};
};

} // namespace ui

} // namespace gtic
