#pragma once

#include "imgui.h"

namespace ui {

struct Palette {
    ImVec4 bgDeep;
    ImVec4 bgPanel;
    ImVec4 bgCard;
    ImVec4 accentCoral;
    ImVec4 accentTeal;
    ImVec4 accentViolet;
    ImVec4 accentGold;
    ImVec4 accentRose;
    ImVec4 textBright;
    ImVec4 textSoft;
};

const Palette& palette();
void applyHotelTheme();
void setupFontsAndScale();

}  // namespace ui
