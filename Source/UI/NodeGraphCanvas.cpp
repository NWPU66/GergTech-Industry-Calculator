#include "UI/NodeGraphCanvas.h"
#include "UI/NodeWidget.h"
#include "App/Application.h"
#include "Core/ProductionGraph.h"
#include "Core/RecipeNode.h"
#include "Core/Connection.h"

#include "imgui.h"
#include "imgui_internal.h"

namespace gtic {
namespace {

// ---- drag state ----
struct DragState {
    enum Kind { None, MoveNode, DrawWire };
    Kind        kind   = None;
    std::string nodeId;
    Vec2        offset;
    int         portIndex = -1;

    void Reset() { *this = {}; }
};
static DragState s_drag;

// ---- connection curve ----
void DrawConnections(ImDrawList* dl) {
    auto& graph = Application::Instance().GetGraph();
    for (const auto& conn : graph.GetConnections()) {
        const auto* f = graph.GetNode(conn.fromNodeId);
        const auto* t = graph.GetNode(conn.toNodeId);
        if (!f || !t || f == t) continue;
        NodeWidget nf(*const_cast<RecipeNode*>(f));
        NodeWidget nt(*const_cast<RecipeNode*>(t));
        DrawConnectionCurve(nf.OutputPortCenter(conn.fromPortIndex),
                            nt.InputPortCenter(conn.toPortIndex),
                            IM_COL32(100, 200, 150, 255), 2.5f);
    }

    auto& pending = Application::Instance().GetPendingConnection();
    if (pending.active) {
        const auto* node = graph.GetNode(pending.fromNodeId);
        if (node) {
            NodeWidget nw(*const_cast<RecipeNode*>(node));
            DrawConnectionCurve(nw.OutputPortCenter(pending.fromPortIndex),
                                Vec2{ImGui::GetMousePos().x, ImGui::GetMousePos().y},
                                IM_COL32(255, 200, 80, 220), 2.0f);
        }
    }
}

// ---- interaction ----
void HandleCanvasRightClick() {
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
        s_drag.Reset();
        Application::Instance().GetPendingConnection().active = false;
        Application::Instance().SetSelectedNode("");
    }
}

void HandleNodeInteraction(RecipeNode& node) {
    auto& app     = Application::Instance();
    auto& pending = app.GetPendingConnection();
    NodeWidget nw(node);

    ImVec2 mp = ImGui::GetMousePos();
    Vec2   mouse   = {mp.x, mp.y};

    // ---- priority: Title > Port > Body ----

    // 1. Title — left-drag moves, right-click menu
    if (nw.HitTitle(mouse)) {
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            s_drag.kind     = DragState::MoveNode;
            s_drag.nodeId   = node.id;
            s_drag.offset   = {mouse.x - node.position.x, mouse.y - node.position.y};
            app.SetSelectedNode(node.id);
            pending.active = false;
        }

        // Right-click context menu on title
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
            app.SetSelectedNode(node.id);
            ImGui::OpenPopup("NodeContextMenu");
        }
    }

    // 2. Port — left-click starts/completes connection
    else {
        int idx;
        if (nw.HitOutputPort(mouse, idx) && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            pending.active        = true;
            pending.fromNodeId    = node.id;
            pending.fromPortIndex = idx;
        }
        if (nw.HitInputPort(mouse, idx) && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            if (pending.active && pending.fromNodeId != node.id)
                app.AddConnection(pending.fromNodeId, pending.fromPortIndex, node.id, idx);
            pending.active = false;
        }
    }

    // 3. Body — select node
    if (nw.HitBody(mouse) && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        app.SetSelectedNode(node.id);
        pending.active = false;
    }
}

void ApplyMoveDrag(RecipeNode& node) {
    if (s_drag.kind != DragState::MoveNode || s_drag.nodeId != node.id) return;
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Left)) { s_drag.Reset(); return; }
    ImVec2 mp = ImGui::GetMousePos();
    node.position.x = mp.x - s_drag.offset.x;
    node.position.y = mp.y - s_drag.offset.y;
}

// ---- context menu ----
void DrawContextMenu() {
    if (ImGui::BeginPopup("NodeContextMenu")) {
        if (ImGui::MenuItem("Delete Node")) {
            Application::Instance().RemoveSelectedNode();
        }
        ImGui::EndPopup();
    }
    // Secondary: canvas-level right-click for adding nodes
    if (ImGui::BeginPopupContextWindow("CanvasContextMenu",
            ImGuiPopupFlags_MouseButtonRight | ImGuiPopupFlags_NoOpenOverItems)) {
        if (ImGui::MenuItem("Add Node")) {
            auto& app  = Application::Instance();
            int   n    = (int)app.GetGraph().GetNodes().size();
            float col  = 30.0f + n * 220.0f;
            auto* node = const_cast<RecipeNode*>(app.AddNode("Node " + std::to_string(n + 1), "SingleBlockMachine"));
            if (node) {
                node->position = {col, 80.0f};
                if (n % 2 == 1) node->position.y += 140.0f;
            }
        }
        ImGui::EndPopup();
    }
}

} // anonymous namespace

void DrawNodeGraphCanvas() {
    auto& app   = Application::Instance();
    auto& graph = app.GetGraph();

    ImGui::BeginChild("CanvasArea", ImVec2(0, 0), ImGuiChildFlags_Borders,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

    ImDrawList* dl = ImGui::GetWindowDrawList();

    DrawConnections(dl);

    // Draw nodes
    for (auto& [id, node] : graph.GetNodes()) {
        NodeWidget nw(node);
        bool selected = (app.GetSelectedNodeId() == id);
        DrawNodeWidget(nw, selected);
        HandleNodeInteraction(node);
        ApplyMoveDrag(node);
    }

    HandleCanvasRightClick();
    DrawContextMenu();

    ImGui::EndChild();
}

} // namespace gtic
