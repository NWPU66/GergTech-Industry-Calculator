#pragma once

namespace gtic {

namespace ui {

class MainWindow {
public:
  static void DrawUI();

private:
  // Default Window styles
  static constexpr float kPanelSplitRatio = 0.7f;
};

} // namespace ui

} // namespace gtic