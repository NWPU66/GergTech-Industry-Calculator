#pragma once

#include <memory>
#include <vector>

#include "imgui.h"

#include "Core/RecipeNode.h"
#include "UI/IWidget.h"

namespace gtic {

namespace ui {

struct RecipeNodeCreateInfo {
  ui::WidgetCreateInfo widgetCreateInfo = {};
  std::weak_ptr<core::RecipeNode> coreNode = {};
};

enum class CollapseState {
  FullyExpanded, // show I/O + catalysts + extra conditions
  IOOnly,        // show only I/O rows
  FullyCollapsed // show only title bar
};

class CollapseTriangleButton : public IWidget {
public:
  CollapseTriangleButton(IWidget *parentRecipeNode);

  // IWidget
  virtual void PollEvent() override;
  virtual void DrawUI() override;
  virtual void UpdateWidget() override;

  CollapseState GetCollapseState() const { return m_collapseState; }
  void SetParentRecipeNode(IWidget *parentRecipeNode) {
    m_parentRecipeNode = parentRecipeNode;
  }

private:
  IWidget *m_parentRecipeNode = nullptr;
  CollapseState m_collapseState = CollapseState::FullyExpanded;
};

class NodeTitle : public IWidget {
  // this widget need:
  // a text
  // a rectangle present as title background
  // a collapse-triangle button on the left

public:
  NodeTitle(IWidget *parentRecipeNode);

  // IWidget
  virtual void PollEvent() override;
  virtual void DrawUI() override;
  virtual std::pair<bool, IWidget *> IsMouseOver() const override;
  virtual void UpdateWidget() override;

  CollapseState GetCollapseState() const {
    return m_collapseTriangleButton.GetCollapseState();
  }
  void SetParentRecipeNode(IWidget *parentRecipeNode) {
    m_parentRecipeNode = parentRecipeNode;
  }

private:
  IWidget *m_parentRecipeNode = nullptr;
  CollapseTriangleButton m_collapseTriangleButton;
};

class ItemSlot : public IWidget {
  // this widget need:
  // a text shows name and item amount
  // a circle present as port

public:
  enum class SlotType { None, Input, Output };

  ItemSlot(SlotType type, int slotIndex);

  // IWidget
  virtual void PollEvent() override;
  virtual void DrawUI() override;
  virtual std::pair<bool, IWidget *> IsMouseOver() const override;
  virtual void UpdateWidget() override;

  SlotType GetType() const { return m_type; }
  int GetSlotIndex() const { return m_slotIndex; }

private:
  // get item info directly from parent
  SlotType m_type = SlotType::None;
  int m_slotIndex = -1;
};

class RecipeNode : public IWidget {
public:
  RecipeNode(ui::RecipeNodeCreateInfo createInfo);

  // IWidget
  virtual void PollEvent() override;
  virtual void DrawUI() override;
  virtual std::pair<bool, IWidget *> IsMouseOver() const override;
  virtual void UpdateWidget() override;

private:
  std::weak_ptr<core::RecipeNode> m_coreNode = {};

  // node conponents:
  NodeTitle m_title;
  std::vector<ItemSlot> m_itemSlots = {};

  // section layout cache (canvas-space Y offsets, relative to node
  // m_position.y)
  float m_catalystSectionYOffset = 0.0f;
  float m_extraSectionYOffset = 0.0f;

  friend class ui::DebugPanel;
};

} // namespace ui

} // namespace gtic
