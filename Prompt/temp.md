我再次修改了IWidget的结构：

1. 原先的UpdateWidget替换为IWidget &operator=(WidgetCreateInfo createInfo)。而UpdateWidget替换ComputeSize函数
2. 我的想法是，所有IWidget构造时只初始化必要的成员，而不做任何事情（包括更新IWidget的大小和Children），例如：

ui::ItemSlot::ItemSlot(RecipeNode* parent, SlotType type, int slotIndex)
    : m_parent(parent), m_slotIndex(slotIndex), m_type(type) {}

3. 而在DrawUI前，首先检查isDirty标记，如果为true，则调用UpdateWidget函数，递归更新自己和children，并设置isDirty为false

void ui::ItemSlot::DrawUI() {
  if (!m_visible)
    return;

  IWidget::DrawUI(); //包含isDirty检测

  // draw self
  // 。。。。。。
}

4. 在PollEvent函数中，如果数据发生了任何更改，将parent设置为dirty，例如：

void ui::CollapseTriangleButton::PollEvent() {
  if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
    m_collapseState =
        static_cast<CollapseState>((static_cast<int>(m_collapseState) + 1) % 3);
    m_parent->SetDirty();   // 设置parent为dirty
  }
}

请根据我的想法修改代码
