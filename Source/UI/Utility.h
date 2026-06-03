#pragma once

#include "imgui.h"

// vector operation
inline ImVec2 operator+(const ImVec2 &lhs, const ImVec2 &rhs) {
  return {lhs.x + rhs.x, lhs.y + rhs.y};
}
inline ImVec2 operator+(const ImVec2 &lhs, float rhs) {
  return {lhs.x + rhs, lhs.y + rhs};
}
