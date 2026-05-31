#pragma once

#include <string>
#include <cstdint>

namespace gtic {

struct Material {
    std::string name;
    std::string unit;
    enum class Category { 
        Item, 
        Fluid 
    } category = Category::Item;
};

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

} // namespace gtic
