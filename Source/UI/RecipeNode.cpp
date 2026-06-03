#include "RecipeNode.h"

#include <algorithm>
#include <memory>
#include <stdexcept>
#include <string>

#include "imgui.h"

#include "UI/Utility.h"

#ifdef _DEBUG
#include "SubWindow.h"
#define DRAW_DEBUG_UI                                                          \
  if (g_showDebugOverlay) {                                                    \
    DrawDebugUI();                                                             \
  }
#else
#define DRAW_DEBUG_UI
#endif

namespace gtic {

namespace {

// visual constants
constexpr float kNodeWidth = 200.0f;
constexpr float kTitleHeight = 28.0f;
constexpr float kPortRadius = 5.0f;
constexpr float kRowHeight = 22.0f;
constexpr float kPadding = 10.0f;
constexpr float kShadowExpasion = 3.0f;
constexpr float kSectionGap = 6.0f;
constexpr float kBulletRadius = 3.0f;

// collapse triangle
constexpr float kTriangleLeft = 7.0f;
constexpr float kTriangleSize = 10.0f;
constexpr float kTitleTextLeft =
    kTriangleLeft + kTriangleSize + 6.0f; // kTriangleLeft + kTriangleSize + gap

ImColor Darker(ImColor c, int amount) {
  return ImColor((int)std::max(0.0f, c.Value.x * 255 - amount),
                 (int)std::max(0.0f, c.Value.y * 255 - amount),
                 (int)std::max(0.0f, c.Value.z * 255 - amount),
                 (int)c.Value.w * 255);
}

} // namespace

// ===================================================================
// CollapseTriangleButton
// ===================================================================

ui::CollapseTriangleButton::CollapseTriangleButton(IWidget *parentRecipeNode)
    : m_parentRecipeNode(parentRecipeNode) {}

void ui::CollapseTriangleButton::UpdateWidget() {
  m_size = {kTriangleSize, kTriangleSize};
}

void ui::CollapseTriangleButton::PollEvent() {
  if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
    m_collapseState =
        static_cast<CollapseState>((static_cast<int>(m_collapseState) + 1) % 3);

    if (m_parentRecipeNode)
      m_parentRecipeNode->SetDirty();
    else
      throw std::runtime_error("CollapseTriangleButton has no parent");
  }
}

void ui::CollapseTriangleButton::DrawUI() {
  if (!m_visible)
    return;

  IWidget::DrawUI(); // dirty check

  ImDrawList *dl = ImGui::GetWindowDrawList();
  ImVec2 triC = ToScreen(GetWidgetAnchor(WidgetAnchorType::Center));
  float half = kTriangleSize * 0.5f;

  switch (m_collapseState) {
  case CollapseState::FullyExpanded:
    // ▼ down-pointing
    dl->AddTriangleFilled(
        {triC.x, triC.y + half}, {triC.x - half, triC.y - half},
        {triC.x + half, triC.y - half}, IM_COL32(200, 200, 210, 255));
    break;
  case CollapseState::IOOnly:
    // ▶ right-pointing (partial)
    dl->AddTriangleFilled(
        {triC.x + half, triC.y}, {triC.x - half, triC.y - half},
        {triC.x - half, triC.y + half}, IM_COL32(200, 200, 210, 255));
    break;
  case CollapseState::FullyCollapsed:
    // ▶ right-pointing (dimmed)
    dl->AddTriangleFilled(
        {triC.x + half, triC.y}, {triC.x - half, triC.y - half},
        {triC.x - half, triC.y + half}, IM_COL32(140, 140, 160, 255));
    break;
  }

  DRAW_DEBUG_UI;
}

// ===================================================================
// NodeTitle
// ===================================================================

ui::NodeTitle::NodeTitle(IWidget *parentRecipeNode)
    : m_parentRecipeNode(parentRecipeNode),
      m_collapseTriangleButton(parentRecipeNode) {
  // minimal init — UpdateWidget() handles child creation on first DrawUI
}

void ui::NodeTitle::UpdateWidget() {
  // Title size is determined by the parent RecipeNode's width.
  if (m_size.x <= 0.0f || m_size.y <= 0.0f)
    m_size = {200.0f, kTitleHeight};

  // position collapse triangle button at the left side of the title
  m_collapseTriangleButton.m_name = "CollapseBtn";
  m_collapseTriangleButton.m_position = {m_position.x + kTriangleLeft,
                                         m_position.y +
                                             (m_size.y - kTriangleSize) * 0.5f};
  m_collapseTriangleButton.m_size = {kTriangleSize, kTriangleSize};
  m_collapseTriangleButton.m_visible = true;
  m_collapseTriangleButton.UpdateWidget();
  m_collapseTriangleButton.SetParentRecipeNode(m_parentRecipeNode);
}

void ui::NodeTitle::PollEvent() {
  // TODO -
}

std::pair<bool, ui::IWidget *> ui::NodeTitle::IsMouseOver() const {
  // delegate to child first (collapse triangle button)
  auto [hit, ptr] = m_collapseTriangleButton.IsMouseOver();
  if (hit)
    return {hit, ptr};

  return IWidget::IsMouseOver();
}

void ui::NodeTitle::DrawUI() {
  if (!m_visible)
    return;

  IWidget::DrawUI(); // dirty check

  ImVec2 screenPos = ToScreen(m_position);
  ImDrawList *dl = ImGui::GetWindowDrawList();

  // ---- background rectangle ----
  auto collapseState = m_collapseTriangleButton.GetCollapseState();
  ImDrawFlags cornerFlags = (collapseState == CollapseState::FullyCollapsed)
                                ? ImDrawFlags_RoundCornersAll
                                : ImDrawFlags_RoundCornersTop;
  dl->AddRectFilled(screenPos, {screenPos.x + m_size.x, screenPos.y + m_size.y},
                    m_tintColor, 5.0f, cornerFlags);

  // ---- collapse triangle button ----
  m_collapseTriangleButton.DrawUI();

  // ---- title text (shifted right to make room for triangle) ----
  dl->AddText({screenPos.x + kTitleTextLeft, screenPos.y + 5},
              IM_COL32(240, 240, 245, 255), m_name.c_str());

  DRAW_DEBUG_UI;
}

// ===================================================================
// ItemSlot
// ===================================================================

ui::ItemSlot::ItemSlot(SlotType type, int slotIndex)
    : m_slotIndex(slotIndex), m_type(type) {}

void ui::ItemSlot::UpdateWidget() {
  // height is always one row; width is set by parent via createInfo
  if (m_size.y <= 0.0f)
    m_size.y = kRowHeight;
}

std::pair<bool, ui::IWidget *> ui::ItemSlot::IsMouseOver() const {
  return ui::IWidget::IsMouseOver();
}

void ui::ItemSlot::PollEvent() {
  // TODO - handle port click/drag
}

void ui::ItemSlot::DrawUI() {
  if (!m_visible)
    return;

  IWidget::DrawUI();

  // m_position is canvas-space; convert to screen-space for drawing
  ImVec2 screenPos = ToScreen(m_position);
  ImDrawList *dl = ImGui::GetWindowDrawList();

  // ---- vertical centering ----
  // rowCenterY = middle of the slot rect (screen-space)
  // ImFont::FontSize = total line height (ascent + descent), used by AddText as
  // stride subtracting 0.5*FontSize from rowCenterY gives the text top position
  // for vertical centering
  float rowCenterY = screenPos.y + m_size.y * 0.5f;
  float fontSize = ImGui::GetFontSize();
  float textY = rowCenterY - fontSize * 0.5f;

  if (m_type == SlotType::Input) {
    // ---- input port circle (left edge) ----
    // port circle center aligns vertically with text, horizontally at slot left
    // edge
    ImVec2 portC = {screenPos.x, rowCenterY};
    dl->AddCircleFilled(portC, kPortRadius, IM_COL32(80, 200, 120, 255));
    dl->AddCircle(portC, kPortRadius, IM_COL32(40, 140, 80, 255), 0, 1.5f);

    // ---- label, left-aligned after the port circle ----
    // textX = slot left + port circle diameter + small gap + port border
    dl->AddText({screenPos.x + kPortRadius + 4, textY},
                IM_COL32(220, 220, 230, 255), m_name.c_str());

  } else if (m_type == SlotType::Output) {
    // ---- output port circle (right edge) ----
    // port circle center at the right boundary of the slot
    ImVec2 portC = {screenPos.x + m_size.x, rowCenterY};
    dl->AddCircleFilled(portC, kPortRadius, IM_COL32(240, 180, 80, 255));
    dl->AddCircle(portC, kPortRadius, IM_COL32(180, 120, 40, 255), 0, 1.5f);

    // ---- label, right-aligned before the port circle ----
    // textSize.x = pixel width of the label string
    // textX = port left edge - gap - text width, so text ends just before the
    // port
    ImVec2 textSz = ImGui::CalcTextSize(m_name.c_str());
    dl->AddText({portC.x - kPortRadius - 4 - textSz.x, textY},
                IM_COL32(220, 220, 230, 255), m_name.c_str());
  }

  DRAW_DEBUG_UI;
}

// ===================================================================
// RecipeNode
// ===================================================================

ui::RecipeNode::RecipeNode(ui::RecipeNodeCreateInfo createInfo)
    : m_coreNode(createInfo.coreNode), m_title(this) {
  // init base properties from createInfo
  m_name = std::move(createInfo.widgetCreateInfo.m_name);
  m_position = createInfo.widgetCreateInfo.m_position;
  m_size = createInfo.widgetCreateInfo.m_size;
  m_visible = createInfo.widgetCreateInfo.m_visible;
  m_tintColor = ImColor(0x36, 0x3B, 0x4A, 0xFF);

  auto coreNode = m_coreNode.lock();
  if (!coreNode)
    return;

  // create child widgets (minimal init — sizes will be fixed by UpdateWidget)
  const auto &inputs = coreNode->GetActualRecipe().m_inputs;
  const auto &outputs = coreNode->GetActualRecipe().m_outputs;
  for (int i = 0; i < (int)inputs.size(); i++) {
    m_itemSlots.emplace_back(ItemSlot::SlotType::Input, i);
  }
  for (int i = 0; i < (int)outputs.size(); i++) {
    m_itemSlots.emplace_back(ItemSlot::SlotType::Output, i);
  }
}

void ui::RecipeNode::UpdateWidget() {
  // Font is guaranteed available (LoadDefaultGraph runs after NewFrame).
  // All m_position values use canvas-space coordinates.
  // ToScreen() converts to screen-space at draw time.

  auto coreNode = m_coreNode.lock();
  if (!coreNode)
    return;

  // ---- measure text sizes ----
  const auto &inputs = coreNode->GetActualRecipe().m_inputs;
  const auto &outputs = coreNode->GetActualRecipe().m_outputs;
  const auto &catalysts = coreNode->GetActualRecipe().m_catalysts;
  const auto &extraConditions = coreNode->GetActualRecipe().m_extraConditions;
  int maxSlots = std::max((int)inputs.size(), (int)outputs.size());
  auto collapse = m_title.GetCollapseState();

  // title text width includes room for collapse triangle on the left
  float titleW =
      ImGui::CalcTextSize(coreNode->GetActualRecipe().m_name.c_str()).x +
      kTitleTextLeft;

  // measure I/O slot widths — first update names from recipe, then measure
  float maxInputW = 0.0f;
  float maxOutputW = 0.0f;
  for (int i = 0; i < (int)inputs.size(); i++) {
    std::string label = inputs[i].m_name + " (" +
                        std::to_string((int)inputs[i].m_amount) + " " +
                        inputs[i].GetUnit() + ")";
    maxInputW = std::max(maxInputW, ImGui::CalcTextSize(label.c_str()).x);
  }
  for (int i = 0; i < (int)outputs.size(); i++) {
    std::string label = outputs[i].m_name + " (" +
                        std::to_string((int)outputs[i].m_amount) + " " +
                        outputs[i].GetUnit() + ")";
    maxOutputW = std::max(maxOutputW, ImGui::CalcTextSize(label.c_str()).x);
  }

  // measure catalysts
  float maxCatalystW = 0.0f;
  for (const auto &cat : catalysts) {
    auto label = cat.m_name + " (" + std::to_string((int)cat.m_amount) + " " +
                 cat.GetUnit() + ")";
    maxCatalystW = std::max(maxCatalystW, ImGui::CalcTextSize(label.c_str()).x);
  }

  // measure extra conditions
  float maxExtraW = 0.0f;
  for (const auto &cond : extraConditions)
    maxExtraW = std::max(maxExtraW, ImGui::CalcTextSize(cond.c_str()).x);

  // measure section headers
  float catalystHeaderW =
      catalysts.empty() ? 0.0f : ImGui::CalcTextSize("Catalysts:").x;
  float extraHeaderW = extraConditions.empty()
                           ? 0.0f
                           : ImGui::CalcTextSize("Extra Conditions:").x;

  // ---- compute width ----
  const float portAndGap = kPortRadius * 2.0f + 4.0f;
  const float portAndGapAndPadding =
      (kPortRadius * 2 + 4.0f + kPadding) * 2.0f + kPadding;
  float w = std::max({
      titleW + kPadding,
      maxInputW + maxOutputW + portAndGapAndPadding,
      maxCatalystW + portAndGap + kPadding * 2.0f,
      maxExtraW + portAndGap + kPadding * 2.0f,
      catalystHeaderW + kPadding * 2.0f,
      extraHeaderW + kPadding * 2.0f,
      kNodeWidth,
  });

  // ---- compute height ----
  float bodyH = 0.0f;
  if (collapse != CollapseState::FullyCollapsed) {
    bodyH = kPadding;
    bodyH += std::max(maxSlots, 1) * kRowHeight;
    bodyH += kPadding;

    if (collapse == CollapseState::FullyExpanded) {
      if (!catalysts.empty()) {
        bodyH += kSectionGap + kRowHeight;
        bodyH += (int)catalysts.size() * kRowHeight;
      }
      if (!extraConditions.empty()) {
        bodyH += kSectionGap + kRowHeight;
        bodyH += (int)extraConditions.size() * kRowHeight;
      }
      bodyH += kPadding;
    }
  }
  
  m_size = {w, kTitleHeight + bodyH};

  // ---- cache section Y offsets (canvas-space, relative to m_position.y) ----
  float sectionY = kTitleHeight;
  if (collapse != CollapseState::FullyCollapsed) {
    sectionY += kPadding + maxSlots * kRowHeight + kPadding;
    if (collapse == CollapseState::FullyExpanded) {
      m_catalystSectionYOffset =
          catalysts.empty() ? sectionY : sectionY + kSectionGap;
      if (!catalysts.empty())
        sectionY = m_catalystSectionYOffset + kRowHeight +
                   (int)catalysts.size() * kRowHeight;
      m_extraSectionYOffset =
          extraConditions.empty() ? sectionY : sectionY + kSectionGap;
    } else {
      m_catalystSectionYOffset = sectionY;
      m_extraSectionYOffset = sectionY;
    }
  } else {
    m_catalystSectionYOffset = sectionY;
    m_extraSectionYOffset = sectionY;
  }

  // ---- update title (canvas-space) ----
  m_title.m_name = coreNode->GetActualRecipe().m_name;
  m_title.m_position = m_position;
  m_title.m_size = {m_size.x, kTitleHeight};
  m_title.m_visible = true;
  m_title.m_tintColor = Darker(m_tintColor, 25);
  m_title.UpdateWidget();

  // ---- update slots (canvas-space) ----
  const float bodyTop = m_position.y + kTitleHeight + kPadding;
  for (int i = 0; i < inputs.size(); i++) {
    auto &slot = m_itemSlots[i];
    slot.m_name = inputs[i].m_name + " (" +
                  std::to_string((int)inputs[i].m_amount) + " " +
                  inputs[i].GetUnit() + ")";
    slot.m_position = {m_position.x + kPadding,
                       bodyTop + slot.GetSlotIndex() * kRowHeight};
    slot.m_size = {m_size.x - kPadding * 2, kRowHeight};
    slot.m_visible = true;
    slot.UpdateWidget();
  }
  for (int i = 0; i < outputs.size(); i++) {
    auto &slot = m_itemSlots[i + inputs.size()];
    slot.m_name = outputs[i].m_name + " (" +
                  std::to_string((int)outputs[i].m_amount) + " " +
                  outputs[i].GetUnit() + ")";
    slot.m_position = {m_position.x + kPadding,
                       bodyTop + slot.GetSlotIndex() * kRowHeight};
    slot.m_size = {m_size.x - kPadding * 2, kRowHeight};
    slot.m_visible = true;
    slot.UpdateWidget();
  }
}

void ui::RecipeNode::PollEvent() {
  // TODO -
}

std::pair<bool, ui::IWidget *> ui::RecipeNode::IsMouseOver() const {
  // check children first (slots are on top of title)
  for (const auto &slot : m_itemSlots) {
    auto [hit, ptr] = slot.IsMouseOver();
    if (hit)
      return {hit, ptr};
  }
  // check title (includes collapse triangle button)
  auto [hit, ptr] = m_title.IsMouseOver();
  if (hit)
    return {hit, ptr};

  return IWidget::IsMouseOver();
}

void ui::RecipeNode::DrawUI() {
  auto coreNode = m_coreNode.lock();
  if (!coreNode)
    return;

  IWidget::DrawUI(); // dirty check — may trigger UpdateWidget

  auto collapse = m_title.GetCollapseState();

  // m_position is canvas-space; convert to screen-space for drawing
  ImVec2 screenPos = ToScreen(GetWidgetAnchor(WidgetAnchorType::TopLeft));
  ImDrawList *dl = ImGui::GetWindowDrawList();

  // ---- shadow (screen-space) ----
  dl->AddRectFilled(
      {screenPos.x + kShadowExpasion, screenPos.y + kShadowExpasion},
      {screenPos.x + m_size.x + kShadowExpasion,
       screenPos.y + m_size.y + kShadowExpasion},
      IM_COL32(0, 0, 0, 80), 6.0f);

  // ---- body background (screen-space) ----
  dl->AddRectFilled(screenPos, {screenPos.x + m_size.x, screenPos.y + m_size.y},
                    m_tintColor, 6.0f);

  // ---- title ----
  m_title.DrawUI();

  // FullyCollapsed: title is the whole node, nothing more to draw
  if (collapse == CollapseState::FullyCollapsed) {
    DRAW_DEBUG_UI;
    return;
  }

  // divider line under title (screen-space)
  dl->AddLine({screenPos.x, screenPos.y + kTitleHeight},
              {screenPos.x + m_size.x, screenPos.y + kTitleHeight},
              IM_COL32(255, 255, 255, 40), 1.0f);

  // ---- slots ----
  int maxSlots = std::max((int)coreNode->GetActualRecipe().m_inputs.size(),
                          (int)coreNode->GetActualRecipe().m_outputs.size());

  // Draw input and output slots row-by-row
  for (int i = 0; i < maxSlots; i++) {
    for (auto &slot : m_itemSlots) {
      if (slot.GetType() == ItemSlot::SlotType::Input &&
          slot.GetSlotIndex() == i) {
        slot.DrawUI();
        break;
      }
    }
    for (auto &slot : m_itemSlots) {
      if (slot.GetType() == ItemSlot::SlotType::Output &&
          slot.GetSlotIndex() == i) {
        slot.DrawUI();
        break;
      }
    }
  }

  // IOOnly: hide catalysts and extra conditions
  if (collapse == CollapseState::IOOnly) {
    DRAW_DEBUG_UI;
    return;
  }

  // ---- catalysts section ----
  const auto &catalysts = coreNode->GetActualRecipe().m_catalysts;
  if (!catalysts.empty()) {
    float catY = screenPos.y + m_catalystSectionYOffset;

    // separator line
    dl->AddLine({screenPos.x + kPadding, catY - kSectionGap * 0.5f},
                {screenPos.x + m_size.x - kPadding, catY - kSectionGap * 0.5f},
                IM_COL32(255, 255, 255, 35), 1.0f);

    // "Catalysts:" header (teal-tinted)
    dl->AddText({screenPos.x + kPadding, catY + 3},
                IM_COL32(100, 180, 200, 255), "Catalysts:");
    catY += kRowHeight;

    for (const auto &cat : catalysts) {
      auto label = cat.m_name + " (" + std::to_string((int)cat.m_amount) + " " +
                   cat.GetUnit() + ")";
      float rowCenterY = catY + kRowHeight * 0.5f;
      float textY = rowCenterY - ImGui::GetFontSize() * 0.5f;

      // catalyst port circle (teal, left-aligned)
      ImVec2 portC = {screenPos.x + kPadding + kPortRadius, rowCenterY};
      dl->AddCircleFilled(portC, kPortRadius, IM_COL32(60, 190, 210, 255));
      dl->AddCircle(portC, kPortRadius, IM_COL32(30, 130, 150, 255), 0, 1.5f);

      dl->AddText({portC.x + kPortRadius + 4, textY},
                  IM_COL32(220, 220, 230, 255), label.c_str());
      catY += kRowHeight;
    }
  }

  // ---- extra conditions section ----
  const auto &extraConditions = coreNode->GetActualRecipe().m_extraConditions;
  if (!extraConditions.empty()) {
    float extraY = screenPos.y + m_extraSectionYOffset;

    // separator line
    dl->AddLine(
        {screenPos.x + kPadding, extraY - kSectionGap * 0.5f},
        {screenPos.x + m_size.x - kPadding, extraY - kSectionGap * 0.5f},
        IM_COL32(255, 255, 255, 35), 1.0f);

    // "Extra Conditions:" header
    dl->AddText({screenPos.x + kPadding, extraY + 3},
                IM_COL32(160, 160, 180, 255), "Extra Conditions:");
    extraY += kRowHeight;

    for (const auto &cond : extraConditions) {
      float rowCenterY = extraY + kRowHeight * 0.5f;
      float textY = rowCenterY - ImGui::GetFontSize() * 0.5f;

      // small bullet dot
      float bulletX = screenPos.x + kPadding + kPortRadius;
      dl->AddCircleFilled({bulletX, rowCenterY}, kBulletRadius,
                          IM_COL32(180, 180, 200, 255));

      dl->AddText({bulletX + kBulletRadius + 4.0f, textY},
                  IM_COL32(200, 200, 210, 255), cond.c_str());
      extraY += kRowHeight;
    }
  }

  DRAW_DEBUG_UI;
}

} // namespace gtic
