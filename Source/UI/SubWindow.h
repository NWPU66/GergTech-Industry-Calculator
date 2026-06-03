#pragma once

namespace gtic {

namespace ui {

inline bool g_showDemoWindow = false;
inline bool g_showDebugPanel = false;
#ifdef _DEBUG
inline bool g_showDebugOverlay = false;
#endif

class DebugPanel {
public:
  static void DrawUI();

private:
};

} // namespace ui

} // namespace gtic
