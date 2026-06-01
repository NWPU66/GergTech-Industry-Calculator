#include "Recipe.h"

namespace gtic {

std::string core::Item::GetUnit() const {
  switch (m_category) {
  case ItemCategory::Solid:
    return "units";
  case ItemCategory::Fluid:
    return "mB";
  default:
    return "NoneUnit";
  }
}

} // namespace gtic
