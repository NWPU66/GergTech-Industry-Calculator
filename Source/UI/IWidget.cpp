#include "IWidget.h"

#include <random>
#include <utility>

#include "imgui.h"

namespace gtic {

ui::IWidget::IWidget(ui::WidgetCreateInfo createInfo)
    : m_name(std::move(createInfo.m_name)), //
      m_position(createInfo.m_position),    //
      m_size(createInfo.m_size),            //
      m_visible(createInfo.m_visible),      //
      m_tintColor(createInfo.m_tintColor) {}

std::pair<bool, ui::IWidget *> ui::IWidget::IsMouseOver() const {
  ImVec2 mouse = ImGui::GetMousePos();
  ImVec2 tl = ToScreen(GetWidgetAnchor(WidgetAnchorType::TopLeft));
  ImVec2 br = ToScreen(GetWidgetAnchor(WidgetAnchorType::BottomRight));

  if (ImGui::IsMouseHoveringRect(tl, br, false /* no clip */))
    return {true, const_cast<IWidget *>(this)};

  return {false, nullptr};
}

void ui::IWidget::DrawUI() {
  if (m_isDirty) {
    this->UpdateWidget();
    m_isDirty = false;
  }
}

#ifdef _DEBUG

void ui::IWidget::DrawDebugUI() {
  ImDrawList *dl = ImGui::GetWindowDrawList();

  // m_position is canvas-space; convert to screen-space for ImDrawList
  ImVec2 tl = ToScreen(GetWidgetAnchor(WidgetAnchorType::TopLeft));
  ImVec2 br = ToScreen(GetWidgetAnchor(WidgetAnchorType::BottomRight));
  ImVec2 cc = ToScreen(GetWidgetAnchor(WidgetAnchorType::Center));
  const auto lineColor = IM_COL32(255, 30, 30, 200);

  // bright red outline (screen-space)
  dl->AddRect(tl, br, lineColor, 0.0f, 0, 1.2f);
  // crosshair: vertical line through center
  dl->AddLine({cc.x, tl.y}, {cc.x, br.y}, lineColor, 0.8f);
  // crosshair: horizontal line through center
  dl->AddLine({tl.x, cc.y}, {br.x, cc.y}, lineColor, 0.8f);
}

#endif

ImVec2 ui::IWidget::GetWidgetAnchor(WidgetAnchorType anchorType) const {
  const ImVec2 &pos = m_position;
  const ImVec2 &sz = m_size;

  switch (anchorType) {
  case WidgetAnchorType::TopLeft:
    return pos;
  case WidgetAnchorType::TopRight:
    return {pos.x + sz.x, pos.y};
  case WidgetAnchorType::BottomLeft:
    return {pos.x, pos.y + sz.y};
  case WidgetAnchorType::BottomRight:
    return {pos.x + sz.x, pos.y + sz.y};
  case WidgetAnchorType::Top:
    return {pos.x + sz.x * 0.5f, pos.y};
  case WidgetAnchorType::Bottom:
    return {pos.x + sz.x * 0.5f, pos.y + sz.y};
  case WidgetAnchorType::Left:
    return {pos.x, pos.y + sz.y * 0.5f};
  case WidgetAnchorType::Right:
    return {pos.x + sz.x, pos.y + sz.y * 0.5f};
  case WidgetAnchorType::Center:
    return {pos.x + sz.x * 0.5f, pos.y + sz.y * 0.5f};
  default:
    return pos;
  }
}

ui::WidgetCreateInfo ui::IWidget::CreateRandomWidget() {
  static std::mt19937 gen(std::random_device{}());
  static std::uniform_real_distribution<float> posDist(0.0f, 500.0f);
  static std::uniform_real_distribution<float> sizeDist(50.0f, 100.0f);

  return ui::WidgetCreateInfo{
      .m_name = "Random Widget",                        //
      .m_position = ImVec2(posDist(gen), posDist(gen)), //
      .m_size = ImVec2(sizeDist(gen), sizeDist(gen))    //
  };
}

} // namespace gtic
