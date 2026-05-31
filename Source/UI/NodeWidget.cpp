#include "UI/NodeWidget.h"
#include "imgui.h"
#include "imgui_internal.h"
#include <algorithm>

namespace gtic {

// ===================================================================
// NodeWidget
// ===================================================================

NodeWidget::NodeWidget(RecipeNode& node) : m_node(node) {}

Box NodeWidget::GetBox() const {
    return { m_node.position, {m_node.position.x + kWidth, m_node.position.y + kTitleH + 8.0f + 2.0f * kPortRowH} };
}

Box NodeWidget::GetTitleBox() const {
    return { m_node.position, {m_node.position.x + kWidth, m_node.position.y + kTitleH} };
}

Vec2 NodeWidget::InputPortCenter(int idx) const {
    float y = m_node.position.y + kTitleH + 8.0f + idx * kPortRowH + kPortR;
    return { m_node.position.x + kPortR + 2.0f, y };
}

Vec2 NodeWidget::OutputPortCenter(int idx) const {
    float y = m_node.position.y + kTitleH + 8.0f + idx * kPortRowH + kPortR;
    return { m_node.position.x + kWidth - kPortR - 2.0f, y };
}

// ---- hit-tests (title > port > body priority enforced by caller ordering) ----

bool NodeWidget::HitTitle(Vec2 p) const {
    return GetTitleBox().Contains(p);
}

bool NodeWidget::HitBody(Vec2 p) const {
    if (!GetBox().Contains(p))   return false;
    if (HitTitle(p))             return false;
    int dummy;
    if (HitInputPort(p, dummy))  return false;
    if (HitOutputPort(p, dummy)) return false;
    return true;
}

bool NodeWidget::HitInputPort(Vec2 screenPoint, int& outIndex) const {
    for (int i = 0; i < (int)m_node.inputLabels.size(); i++) {
        Vec2 c = InputPortCenter(i);
        float dx = screenPoint.x - c.x, dy = screenPoint.y - c.y;
        if (dx * dx + dy * dy <= (kPortR + 4) * (kPortR + 4)) {
            outIndex = i;
            return true;
        }
    }
    return false;
}

bool NodeWidget::HitOutputPort(Vec2 screenPoint, int& outIndex) const {
    for (int i = 0; i < (int)m_node.outputLabels.size(); i++) {
        Vec2 c = OutputPortCenter(i);
        float dx = screenPoint.x - c.x, dy = screenPoint.y - c.y;
        if (dx * dx + dy * dy <= (kPortR + 4) * (kPortR + 4)) {
            outIndex = i;
            return true;
        }
    }
    return false;
}

HitResult NodeWidget::HitTest(Vec2 screenPoint) const {
    if (HitTitle(screenPoint)) return HitResult::Title;
    int dummy;
    if (HitInputPort(screenPoint, dummy) || HitOutputPort(screenPoint, dummy))
        return HitResult::Port;
    if (GetBox().Contains(screenPoint)) return HitResult::Body;
    return HitResult::None;
}

// ===================================================================
// Drawing helpers
// ===================================================================

void DrawConnectionCurve(Vec2 from, Vec2 to, uint32_t color, float thickness) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    float cp = std::abs(to.x - from.x) * 0.5f;
    if (cp < 60.0f) cp = 60.0f;
    dl->AddBezierCubic(
        {from.x, from.y},
        {from.x + cp, from.y},
        {to.x - cp, to.y},
        {to.x, to.y},
        color, thickness);
}

static void DrawPortCircle(ImVec2 center, uint32_t fill, uint32_t border) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddCircleFilled(center, NodeWidget::kPortR, fill);
    dl->AddCircle(center, NodeWidget::kPortR, border, 0, 2.0f);
}

void DrawNodeWidget(const NodeWidget& nw, bool selected) {
    const RecipeNode& node = nw.GetNode();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 pos(node.position.x, node.position.y);

    ImVec2 bodyEnd(pos.x + NodeWidget::kWidth, pos.y + nw.GetBox().max.y - nw.GetBox().min.y);
    ImVec2 titleEnd(pos.x + NodeWidget::kWidth, pos.y + NodeWidget::kTitleH);

    // Shadow
    dl->AddRectFilled({pos.x + 3, pos.y + 3}, {bodyEnd.x + 3, bodyEnd.y + 3},
                      IM_COL32(0, 0, 0, 80), 6.0f);

    // Body
    dl->AddRectFilled(pos, bodyEnd, node.color, 6.0f);

    // Selection
    if (selected)
        dl->AddRect(pos, bodyEnd, IM_COL32(255, 200, 80, 255), 6.0f, 0, 3.0f);

    // Title bar (darker)
    int r = std::max(0, (int)((node.color >>  0) & 0xFF) - 20);
    int g = std::max(0, (int)((node.color >>  8) & 0xFF) - 20);
    int b = std::max(0, (int)((node.color >> 16) & 0xFF) - 20);
    int a = (node.color >> 24) & 0xFF;
    dl->AddRectFilled(pos, titleEnd, IM_COL32(r, g, b, a), 6.0f, ImDrawFlags_RoundCornersTop);

    // Divider
    dl->AddLine({pos.x, titleEnd.y}, {titleEnd.x, titleEnd.y}, IM_COL32(255, 255, 255, 40), 1.0f);

    // Title text
    dl->AddText({pos.x + 8, pos.y + 5}, node.textColor, node.name.c_str());

    // Ports
    int maxPorts = std::max((int)node.inputLabels.size(), (int)node.outputLabels.size());
    for (int i = 0; i < maxPorts; i++) {
        float rowY = pos.y + NodeWidget::kTitleH + 10.0f + i * NodeWidget::kPortRowH;

        if (i < (int)node.inputLabels.size()) {
            ImVec2 p = {pos.x + NodeWidget::kPortR + 4, rowY};
            DrawPortCircle(p, IM_COL32(80, 200, 120, 255), IM_COL32(40, 140, 80, 255));
            dl->AddText({p.x + NodeWidget::kPortR + 4, rowY - 7}, node.textColor,
                        node.inputLabels[i].c_str());
        }
        if (i < (int)node.outputLabels.size()) {
            ImVec2 p = {pos.x + NodeWidget::kWidth - NodeWidget::kPortR - 4, rowY};
            DrawPortCircle(p, IM_COL32(240, 180, 80, 255), IM_COL32(180, 120, 40, 255));
            ImVec2 sz = ImGui::CalcTextSize(node.outputLabels[i].c_str());
            dl->AddText({p.x - NodeWidget::kPortR - 4 - sz.x, rowY - 7}, node.textColor,
                        node.outputLabels[i].c_str());
        }
    }
}

} // namespace gtic
