#pragma once

#include "Core/RecipeNode.h"
#include <vector>
#include <string>
#include <functional>

namespace gtic {

// ---- lightweight geometry holder ----
struct Box {
    Vec2 min;
    Vec2 max;
    bool Contains(Vec2 p) const {
        return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y;
    }
};

// ---- port descriptor ----
struct PortInfo {
    std::string label;
    bool        isInput = true;   // true = left edge, false = right edge
    int         index   = 0;
};

enum class HitResult {
    None,
    Title,
    Body,
    Port
};

// ---- NodeWidget — owns composition of title / body / ports for a RecipeNode ----
class NodeWidget {
public:
    static constexpr float kWidth     = 200.0f;
    static constexpr float kTitleH    = 26.0f;
    static constexpr float kPortR     = 6.0f;
    static constexpr float kPortRowH  = 20.0f;

    explicit NodeWidget(RecipeNode& node);

    void Draw(bool selected);
    HitResult HitTest(Vec2 screenPoint) const;

    // Sub-region tests (all in screen space)
    bool HitTitle(Vec2 screenPoint) const;
    bool HitBody(Vec2 screenPoint) const;
    int  HitPort(Vec2 screenPoint) const; // returns port index, or -1. positive=output, encoded as: input -> -idx-1, output -> idx+1... simplifying: separate methods.

    bool HitInputPort(Vec2 screenPoint, int& outIndex) const;
    bool HitOutputPort(Vec2 screenPoint, int& outIndex) const;

    // Port screen position
    Vec2 InputPortCenter(int idx) const;
    Vec2 OutputPortCenter(int idx) const;

    // Whole-node geometry
    Box GetBox() const;
    Box GetTitleBox() const;

    RecipeNode& GetNode() { return m_node; }
    const RecipeNode& GetNode() const { return m_node; }

private:
    RecipeNode& m_node;
};

// ---- drawing helpers (stateless) ----
void DrawNodeWidget(const NodeWidget& nw, bool selected);
void DrawConnectionCurve(Vec2 from, Vec2 to, uint32_t color, float thickness);

} // namespace gtic
