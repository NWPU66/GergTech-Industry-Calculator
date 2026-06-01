#pragma once

#include <string>
#include <vector>

namespace gtic {

namespace core {

struct Item {
  enum class ItemCategory { None, Solid, Fluid };

  std::string m_name = {};
  float m_amount = 0.0f;
  ItemCategory m_category = ItemCategory::None;

  std::string GetUnit() const;
};

class Recipe {
public:
private:
  std::string m_name = {};
  float m_time = 0.0f;
  float m_eut = 0.0f;
  std::vector<Item> m_inputs = {};
  std::vector<Item> m_outputs = {};

  // extra conditions
  std::vector<Item> m_catalysts = {};
  std::vector<std::string> m_extraConditions = {};
};

} // namespace core

} // namespace gtic