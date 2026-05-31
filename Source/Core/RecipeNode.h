#pragma once

#include "Material.h"
#include <string>
#include <vector>
#include <cstdint>

namespace gtic {

struct RecipeNode {
    std::string id;
    std::string name;
    std::string type;
    Vec2     position;
    uint32_t color     = 0xFF5A3A4A; // IM_COL32 format (A<<24|B<<16|G<<8|R)
    uint32_t textColor = 0xFFFFFFFF;

    std::vector<std::string> inputLabels  = { "In1", "In2" };
    std::vector<std::string> outputLabels = { "Out1", "Out2" };
};

} // namespace gtic
