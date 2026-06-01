#include "GraphCanvas.h"

#include "imgui.h"

namespace gtic {

void ui::GraphCanvas::PollEvents() {
  // if L mouse dragged, drag has higher priority
  // search witch widget is under the mouse, for example "A".
  // invoke "A::OnDrag(L mouse or R mouse)".
  //......

  // if R mouse dragged
  //......

  // if L mouse clicked
  //......

  // if R mouse clicked
  //......

  // if L mouse released
  //......

  // if R mouse released
  //......
}

void ui::GraphCanvas::DrawUI() {
  // deal with mouse input first
  PollEvents();

  ImGui::Begin("Graph Canvas", nullptr,
               ImGuiWindowFlags_NoMove |                    //
                   ImGuiWindowFlags_NoResize |              //
                   ImGuiWindowFlags_NoCollapse |            //
                   ImGuiWindowFlags_NoBringToFrontOnFocus); //

  // TODO -
  // DrawNodeGraphCanvas();

  ImGui::End();
}

} // namespace gtic
