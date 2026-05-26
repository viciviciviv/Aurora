#pragma once

#include "imgui.h"

namespace ui {

void drawAmbientBackground();
void drawHeaderGradientBar(float height);
void drawHeroBanner(const char* title, const char* subtitle, const char* icon = nullptr);
void drawSectionTitle(const char* title, const char* subtitle = nullptr);
void drawStatCard(const char* id, const char* title, const char* value, const char* icon, ImVec4 accent,
                  float width);
bool drawNavButton(const char* label, const char* icon, bool selected, float width = -1.0f);
bool drawPrimaryButton(const char* label, const ImVec2& size = ImVec2(0, 0));
bool drawSecondaryButton(const char* label, const ImVec2& size = ImVec2(0, 0));
void drawInfoPanel(const char* title, const char* body, ImVec4 borderColor);
ImVec4 roomTypeColor(const char* type);
const char* roomTypeLabel(const char* type);

}  // namespace ui
