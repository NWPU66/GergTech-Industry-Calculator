#include "Recipe.h"

namespace gtic {

std::string core::Item::GetUnit() const {
  switch (m_category) {
  case ItemCategory::Solid:
    return "units";
  case ItemCategory::Fluid:
    return "mB";
  default:
    return "None Unit";
  }
}

core::Item core::Item::CreateDefaultItem(std::string itemName) {
  return core::Item{
      .m_name = itemName,
      .m_amount = 64.0f,
      .m_category = ItemCategory::Solid,
  };
}

core::Recipe core::Recipe::CreateDefaultRecipe() {
  core::Recipe recipe = {};
  recipe.m_name = "Default Recipe";
  recipe.m_time = 45.0f;
  recipe.m_eut = 2048.0f;
  recipe.m_inputs = {core::Item::CreateDefaultItem("IN_0"),
                     core::Item::CreateDefaultItem("IN_1"),
                     core::Item::CreateDefaultItem("IN_2")};
  recipe.m_outputs = {core::Item::CreateDefaultItem("OUT_0"),
                      core::Item::CreateDefaultItem("OUT_1")};
  recipe.m_catalysts = {core::Item::CreateDefaultItem("CAT_0")};
  recipe.m_extraConditions.push_back("Default Condition");
  return recipe;
}

} // namespace gtic
