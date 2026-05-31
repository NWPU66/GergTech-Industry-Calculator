#include "UI/NodeEditorPanel.h"
#include "App/Application.h"
#include "Core/RecipeNode.h"

#include "imgui.h"

namespace gtic {
   
// anonymous namespace
namespace {

// ---- design tokens ----
constexpr ImU32 HEADER_BG = IM_COL32(40, 42, 54, 255);

bool ColorEdit4U32(const char* label, uint32_t* rgba) {
    // IM_COL32 format: (A<<24)|(B<<16)|(G<<8)|(R<<0)
    float col[4] = {
        ((*rgba >>  0) & 0xFF) / 255.0f, // R
        ((*rgba >>  8) & 0xFF) / 255.0f, // G
        ((*rgba >> 16) & 0xFF) / 255.0f, // B
        ((*rgba >> 24) & 0xFF) / 255.0f, // A
    };
    if (ImGui::ColorEdit4(label, col, ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_DisplayHex)) {
        *rgba = IM_COL32(
            (int)(col[0] * 255),
            (int)(col[1] * 255),
            (int)(col[2] * 255),
            (int)(col[3] * 255));
        return true;
    }
    return false;
}

const char* kMachineTypes[] = {
    "SingleBlockMachine", "Furnace", "Presser", "Extractor",
    "Assembler", "ChemicalReactor", "Distillery", "Centrifuge"
};
const int kMachineTypeCount = IM_ARRAYSIZE(kMachineTypes);

} // anonymous namespace

void DrawNodeEditorPanel() {
    auto& app  = Application::Instance();
    auto* node = app.GetSelectedNode();

    ImGui::BeginChild("PropertyContent", ImVec2(0, 0), ImGuiChildFlags_Borders);

    if (!node) {
        ImGui::SetCursorPosY(ImGui::GetContentRegionAvail().y * 0.4f);
        ImGui::TextDisabled("  Select a node to edit its properties.");
        ImGui::EndChild();
        return;
    }

    // ---- header ----
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 cursor  = ImGui::GetCursorScreenPos();
    ImVec2 avail   = ImGui::GetContentRegionAvail();
    dl->AddRectFilled(cursor, {cursor.x + avail.x, cursor.y + 32}, HEADER_BG, 4.0f);
    dl->AddText({cursor.x + 12, cursor.y + 7}, IM_COL32(200, 200, 210, 255), node->name.c_str());
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 40);

    // ---- name ----
    ImGui::SetNextItemWidth(-1);
    char nameBuf[256];
    strncpy(nameBuf, node->name.c_str(), sizeof(nameBuf) - 1);
    nameBuf[sizeof(nameBuf) - 1] = '\0';
    ImGui::Text("Name");
    if (ImGui::InputText("##NodeName", nameBuf, sizeof(nameBuf))) {
        node->name = nameBuf;
    }
    ImGui::Spacing();

    // ---- type ----
    ImGui::Text("Type");
    int typeIdx = 0;
    for (int i = 0; i < kMachineTypeCount; i++) {
        if (node->type == kMachineTypes[i]) { typeIdx = i; break; }
    }
    if (ImGui::Combo("##NodeType", &typeIdx, kMachineTypes, kMachineTypeCount)) {
        node->type = kMachineTypes[typeIdx];
    }
    ImGui::Spacing();

    // ---- color ----
    ImGui::Text("Color");
    uint32_t color = node->color;
    if (ColorEdit4U32("##NodeColor", &color)) {
        node->color = color;
    }
    ImGui::Spacing();

    // ---- position info ----
    ImGui::Separator();
    ImGui::Text("Position: (%.0f, %.0f)", node->position.x, node->position.y);

    // ---- port labels ----
    ImGui::Separator();
    ImGui::Text("Input Ports");
    for (int i = 0; i < (int)node->inputLabels.size(); i++) {
        char buf[64], lbl[32];
        snprintf(lbl, sizeof(lbl), "##InPort%d", i);
        snprintf(buf, sizeof(buf), "%s", node->inputLabels[i].c_str());
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputText(lbl, buf, sizeof(buf))) {
            node->inputLabels[i] = buf;
        }
    }

    ImGui::Spacing();
    ImGui::Text("Output Ports");
    for (int i = 0; i < (int)node->outputLabels.size(); i++) {
        char buf[64], lbl[32];
        snprintf(lbl, sizeof(lbl), "##OutPort%d", i);
        snprintf(buf, sizeof(buf), "%s", node->outputLabels[i].c_str());
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputText(lbl, buf, sizeof(buf))) {
            node->outputLabels[i] = buf;
        }
    }

    // ---- connections ----
    ImGui::Separator();
    ImGui::Text("Connections");
    const auto& conns = app.GetGraph().GetConnections();
    bool hasConn = false;
    for (const auto& c : conns) {
        if (c.fromNodeId == node->id || c.toNodeId == node->id) {
            hasConn = true;
            const auto* fn = app.GetGraph().GetNode(c.fromNodeId);
            const auto* tn = app.GetGraph().GetNode(c.toNodeId);
            if (fn && tn) {
                ImGui::BulletText("%s :%d  -->  %s :%d",
                    fn->name.c_str(), c.fromPortIndex,
                    tn->name.c_str(), c.toPortIndex);
            }
        }
    }
    if (!hasConn) {
        ImGui::TextDisabled("  No connections.");
    }

    // ---- delete button ----
    ImGui::Separator();
    ImGui::Spacing();
    if (ImGui::Button("Delete Node", ImVec2(-1, 0))) {
        app.RemoveSelectedNode();
    }

    ImGui::EndChild();
}

} // namespace gtic
