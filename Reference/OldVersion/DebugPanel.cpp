#include "UI/DebugPanel.h"
#include "App/Application.h"
#include "Core/ProductionGraph.h"
#include "Core/RecipeNode.h"
#include "Core/Connection.h"

#include "imgui.h"

namespace gtic {

void DrawDebugPanel() {
    ImGui::SetNextWindowSize({340, 420}, ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Debug Info", nullptr)) {
        ImGui::End();
        return;
    }

    auto& app   = Application::Instance();
    auto& graph = app.GetGraph();

    // ---- mouse ----
    ImVec2 mouseScreen = ImGui::GetMousePos();
    ImGui::Text("Mouse");
    ImGui::BulletText("Screen:  (%.0f, %.0f)", mouseScreen.x, mouseScreen.y);
    ImGui::BulletText("Down L:  %s", ImGui::IsMouseDown(ImGuiMouseButton_Left)   ? "Y" : "N");
    ImGui::BulletText("Down R:  %s", ImGui::IsMouseDown(ImGuiMouseButton_Right)  ? "Y" : "N");
    ImGui::BulletText("Clicked L: %s", ImGui::IsMouseClicked(ImGuiMouseButton_Left)  ? "Y" : "N");
    ImGui::BulletText("Clicked R: %s", ImGui::IsMouseClicked(ImGuiMouseButton_Right) ? "Y" : "N");

    ImGui::Separator();

    // ---- graph ----
    ImGui::Text("ProductionGraph");
    ImGui::BulletText("Nodes:       %d", (int)graph.GetNodes().size());
    ImGui::BulletText("Connections: %d", (int)graph.GetConnections().size());

    // List nodes
    ImGui::Spacing();
    ImGui::Text("Nodes:");
    for (const auto& [id, node] : graph.GetNodes()) {
        bool isSel = (app.GetSelectedNodeId() == id);
        if (isSel)
            ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 200, 80, 255));

        ImGui::BulletText("%s (%s) @ %.0f,%.0f %s",
            node.name.c_str(), node.type.c_str(),
            node.position.x, node.position.y,
            isSel ? "<-" : "");

        if (isSel)
            ImGui::PopStyleColor();
    }

    ImGui::Separator();

    // ---- selected node ----
    auto* selNode = app.GetSelectedNode();
    if (selNode) {
        ImGui::Text("Selected: %s", selNode->name.c_str());
        ImGui::BulletText("ID:    %s", selNode->id.c_str());
        ImGui::BulletText("Type:  %s", selNode->type.c_str());
        ImGui::BulletText("Color: 0x%08X", selNode->color);
        ImGui::BulletText("Pos:   (%.0f, %.0f)", selNode->position.x, selNode->position.y);
        ImGui::BulletText("Inputs:  %d", (int)selNode->inputLabels.size());
        ImGui::BulletText("Outputs: %d", (int)selNode->outputLabels.size());
    } else {
        ImGui::TextDisabled("Selected: (none)");
    }

    // ---- pending connection ----
    ImGui::Separator();
    ImGui::Text("Pending Connection");
    auto& pending = app.GetPendingConnection();
    if (pending.active) {
        ImGui::BulletText("From: %s  port %d", pending.fromNodeId.c_str(), pending.fromPortIndex);
    } else {
        ImGui::TextDisabled("  (none)");
    }

    // ---- connections list ----
    ImGui::Separator();
    ImGui::Text("Connections:");
    for (const auto& c : graph.GetConnections()) {
        const auto* fn = graph.GetNode(c.fromNodeId);
        const auto* tn = graph.GetNode(c.toNodeId);
        if (fn && tn) {
            ImGui::BulletText("%s:%d -> %s:%d",
                fn->name.c_str(), c.fromPortIndex,
                tn->name.c_str(), c.toPortIndex);
        }
    }

    ImGui::End();
}

} // namespace gtic
