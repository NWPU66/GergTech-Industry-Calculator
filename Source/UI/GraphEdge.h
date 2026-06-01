#pragma once

#include <memory>

#include "Core/GraphEdge.h"
#include "UI/IWidget.h"

namespace gtic {

namespace ui {

class GraphEdge : public IWidget {
public:
  std::weak_ptr<core::GraphEdge> GetCoreEdge() { return m_coreEdge; }

  // IWidget
  virtual void PollEvent() override;
  virtual void DrawUI() override;

private:
  std::weak_ptr<core::GraphEdge> m_coreEdge = {};
};

} // namespace ui

} // namespace gtic
