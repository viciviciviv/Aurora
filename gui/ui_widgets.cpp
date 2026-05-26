#include "ui_widgets.h"

#include "ui_theme.h"

#include <cstdio>
#include <cmath>
#include <cstring>

namespace ui {

void drawAmbientBackground() {
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    const ImU32 glowTeal = ImGui::ColorConvertFloat4ToU32(ImVec4(0.15f, 0.75f, 0.70f, 0.22f));
    const ImU32 glowRose = ImGui::ColorConvertFloat4ToU32(ImVec4(0.95f, 0.30f, 0.55f, 0.18f));
    const ImU32 glowGold = ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 0.75f, 0.25f, 0.12f));

    draw->AddCircleFilled(ImVec2(display.x * 0.12f, display.y * 0.18f), 220.0f, glowTeal);
    draw->AddCircleFilled(ImVec2(display.x * 0.88f, display.y * 0.22f), 260.0f, glowRose);
    draw->AddCircleFilled(ImVec2(display.x * 0.72f, display.y * 0.82f), 200.0f, glowGold);
    draw->AddCircleFilled(ImVec2(display.x * 0.20f, display.y * 0.78f), 180.0f, glowTeal);
}

void drawHeaderGradientBar(float height) {
    ImDrawList* draw = ImGui::GetWindowDrawList();
    const ImVec2 pos = ImGui::GetWindowPos();
    const float w = ImGui::GetWindowWidth();
    const ImU32 left = ImGui::ColorConvertFloat4ToU32(palette().accentCoral);
    const ImU32 right = ImGui::ColorConvertFloat4ToU32(palette().accentTeal);
    draw->AddRectFilledMultiColor(pos, ImVec2(pos.x + w, pos.y + height), left, right, right, left);
}

void drawHeroBanner(const char* title, const char* subtitle, const char* icon) {
    const Palette& p = palette();
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(p.bgCard.x + 0.06f, p.bgCard.y, p.bgCard.z + 0.08f, 0.95f));
    ImGui::BeginChild("hero", ImVec2(0.0f, 148.0f), true, ImGuiWindowFlags_NoScrollbar);

    ImDrawList* draw = ImGui::GetWindowDrawList();
    const ImVec2 wpos = ImGui::GetWindowPos();
    const float ww = ImGui::GetWindowWidth();
    const ImU32 stripe = ImGui::ColorConvertFloat4ToU32(p.accentTeal);
    draw->AddRectFilled(wpos, ImVec2(wpos.x + 8.0f, wpos.y + 148.0f), stripe, 8.0f);

    ImGui::SetCursorPos(ImVec2(24.0f, 18.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, p.accentGold);
    if (icon != nullptr && icon[0] != '\0') {
        ImGui::Text("%s", icon);
        ImGui::SameLine();
    }
    ImGui::PopStyleColor();
    ImGui::SetCursorPosY(20.0f);
    ImGui::PushStyleColor(ImGuiCol_Text, p.textBright);
    ImGui::Text("%s", title);
    ImGui::PopStyleColor();

    ImGui::SetCursorPos(ImVec2(24.0f, 58.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, p.textSoft);
    ImGui::TextWrapped("%s", subtitle);
    ImGui::PopStyleColor();

    const float t = static_cast<float>(ImGui::GetTime());
    const float pulse = 0.55f + 0.45f * std::sin(t * 2.2f);
    const ImU32 dot = ImGui::ColorConvertFloat4ToU32(
        ImVec4(p.accentRose.x, p.accentRose.y, p.accentRose.z, pulse));
    draw->AddCircleFilled(ImVec2(wpos.x + ww - 42.0f, wpos.y + 42.0f), 14.0f, dot);
    draw->AddCircleFilled(ImVec2(wpos.x + ww - 72.0f, wpos.y + 78.0f), 8.0f,
                          ImGui::ColorConvertFloat4ToU32(p.accentGold));

    ImGui::EndChild();
    ImGui::PopStyleColor();
}

void drawSectionTitle(const char* title, const char* subtitle) {
    const Palette& p = palette();
    ImGui::PushStyleColor(ImGuiCol_Text, p.accentGold);
    ImGui::Text("%s", title);
    ImGui::PopStyleColor();
    if (subtitle != nullptr && subtitle[0] != '\0') {
        ImGui::PushStyleColor(ImGuiCol_Text, p.textSoft);
        ImGui::TextWrapped("%s", subtitle);
        ImGui::PopStyleColor();
    }
    ImGui::Spacing();
}

void drawStatCard(const char* id, const char* title, const char* value, const char* icon, ImVec4 accent,
                  float width) {
    const Palette& p = palette();
    ImGui::PushID(id);
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(p.bgCard.x, p.bgCard.y, p.bgCard.z, 0.98f));
    ImGui::BeginChild(id, ImVec2(width, 118.0f), true);

    ImDrawList* draw = ImGui::GetWindowDrawList();
    const ImVec2 wpos = ImGui::GetWindowPos();
    const ImU32 bar = ImGui::ColorConvertFloat4ToU32(accent);
    draw->AddRectFilled(wpos, ImVec2(wpos.x + width, wpos.y + 6.0f), bar, 6.0f);

    ImGui::SetCursorPos(ImVec2(14.0f, 16.0f));
    if (icon != nullptr && icon[0] != '\0') {
        ImGui::PushStyleColor(ImGuiCol_Text, accent);
        ImGui::Text("%s", icon);
        ImGui::PopStyleColor();
        ImGui::SameLine();
    }
    ImGui::SetCursorPosY(18.0f);
    ImGui::PushStyleColor(ImGuiCol_Text, p.textSoft);
    ImGui::Text("%s", title);
    ImGui::PopStyleColor();

    ImGui::SetCursorPos(ImVec2(14.0f, 52.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, accent);
    ImGui::Text("%s", value);
    ImGui::PopStyleColor();

    ImGui::EndChild();
    ImGui::PopStyleColor();
    ImGui::PopID();
}

bool drawNavButton(const char* label, const char* icon, bool selected, float width) {
    const Palette& p = palette();
    if (selected) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(p.accentCoral.x, p.accentCoral.y, p.accentCoral.z, 0.95f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, p.accentCoral);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, p.accentRose);
        ImGui::PushStyleColor(ImGuiCol_Text, p.textBright);
    } else {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.24f, 0.14f, 0.38f, 0.75f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.36f, 0.20f, 0.52f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(p.accentViolet.x, p.accentViolet.y, p.accentViolet.z, 0.9f));
    }

    char fullLabel[128];
    if (icon != nullptr && icon[0] != '\0') {
        std::snprintf(fullLabel, sizeof(fullLabel), "%s  %s", icon, label);
    } else {
        std::snprintf(fullLabel, sizeof(fullLabel), "%s", label);
    }
    const bool clicked = ImGui::Button(fullLabel, ImVec2(width, 42.0f));
    ImGui::PopStyleColor(selected ? 4 : 3);
    return clicked;
}

bool drawPrimaryButton(const char* label, const ImVec2& size) {
    const Palette& p = palette();
    ImGui::PushStyleColor(ImGuiCol_Button, p.accentCoral);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.52f, 0.48f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, p.accentRose);
    const bool clicked = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return clicked;
}

bool drawSecondaryButton(const char* label, const ImVec2& size) {
    const Palette& p = palette();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(p.accentTeal.x, p.accentTeal.y, p.accentTeal.z, 0.75f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, p.accentTeal);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, p.accentViolet);
    const bool clicked = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return clicked;
}

void drawInfoPanel(const char* title, const char* body, ImVec4 borderColor) {
    const Palette& p = palette();
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(p.bgCard.x * 0.9f, p.bgCard.y, p.bgCard.z, 0.9f));
    ImGui::BeginChild(title, ImVec2(-1.0f, 88.0f), true);

    ImDrawList* draw = ImGui::GetWindowDrawList();
    const ImVec2 wpos = ImGui::GetWindowPos();
    draw->AddRectFilled(wpos, ImVec2(wpos.x + 6.0f, wpos.y + ImGui::GetWindowHeight()),
                        ImGui::ColorConvertFloat4ToU32(borderColor), 4.0f);

    ImGui::Indent(12.0f);
    ImGui::PushStyleColor(ImGuiCol_Text, borderColor);
    ImGui::Text("%s", title);
    ImGui::PopStyleColor();
    ImGui::PushStyleColor(ImGuiCol_Text, p.textSoft);
    ImGui::TextWrapped("%s", body);
    ImGui::PopStyleColor();
    ImGui::Unindent(12.0f);
    ImGui::EndChild();
    ImGui::PopStyleColor();
}

ImVec4 roomTypeColor(const char* type) {
    if (std::strcmp(type, "SUITE") == 0) {
        return palette().accentGold;
    }
    if (std::strcmp(type, "DOUBLE") == 0) {
        return palette().accentRose;
    }
    return palette().accentTeal;
}

const char* roomTypeLabel(const char* type) {
    if (std::strcmp(type, "SUITE") == 0) {
        return "Люкс";
    }
    if (std::strcmp(type, "DOUBLE") == 0) {
        return "Двухместный";
    }
    if (std::strcmp(type, "SINGLE") == 0) {
        return "Одноместный";
    }
    return type;
}

}  // namespace ui
