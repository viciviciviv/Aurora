#include "ui_theme.h"

#include "icons/IconsFontAwesome6.h"

#include <filesystem>
#include <vector>

namespace ui {

namespace {

Palette gPalette;

constexpr float kUiFontSize = 19.0f;

const ImWchar kCyrillicGlyphRanges[] = {
    0x0020, 0x00FF,
    0x0400, 0x04FF,
    0x2013, 0x2014,
    0x20BD, 0x20BD,
    0x2116, 0x2116,
    0,
};

const ImWchar kIconGlyphRanges[] = {ICON_MIN_FA, ICON_MAX_FA, 0};

std::vector<const char*> textFontPaths() {
    std::vector<const char*> paths;

#ifdef HOTEL_FONT_PATH
    paths.push_back(HOTEL_FONT_PATH);
#endif

#if defined(__APPLE__)
    paths.push_back("/System/Library/Fonts/Supplemental/Arial.ttf");
    paths.push_back("/System/Library/Fonts/Supplemental/Arial Unicode.ttf");
    paths.push_back("/Library/Fonts/Arial Unicode.ttf");
#elif defined(_WIN32)
    paths.push_back("C:\\Windows\\Fonts\\segoeui.ttf");
    paths.push_back("C:\\Windows\\Fonts\\arial.ttf");
#else
    paths.push_back("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
    paths.push_back("/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf");
    paths.push_back("/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf");
    paths.push_back("/usr/share/fonts/opentype/noto/NotoSans-Regular.ttf");
#endif

    return paths;
}

std::vector<const char*> iconFontPaths() {
    std::vector<const char*> paths;

#ifdef HOTEL_ICON_FONT_PATH
    paths.push_back(HOTEL_ICON_FONT_PATH);
#endif

    paths.push_back("assets/fonts/fa-solid-900.ttf");

    return paths;
}

bool isValidFontFile(const char* path) {
    if (path == nullptr) {
        return false;
    }
    std::error_code ec;
    if (!std::filesystem::exists(path)) {
        return false;
    }
    return std::filesystem::file_size(path, ec) >= 10000;
}

bool loadTextFont(ImGuiIO& io) {
    ImFontConfig config;
    config.OversampleH = 2;
    config.OversampleV = 2;
    config.PixelSnapH = true;

    for (const char* path : textFontPaths()) {
        if (!isValidFontFile(path)) {
            continue;
        }
        if (io.Fonts->AddFontFromFileTTF(path, kUiFontSize, &config, kCyrillicGlyphRanges)) {
            return true;
        }
    }

    io.Fonts->AddFontDefault();
    return false;
}

bool mergeIconFont(ImGuiIO& io) {
    ImFontConfig config;
    config.MergeMode = true;
    config.PixelSnapH = true;
    config.GlyphMinAdvanceX = kUiFontSize;
    const float iconSize = kUiFontSize * 0.92f;

    for (const char* path : iconFontPaths()) {
        if (!isValidFontFile(path)) {
            continue;
        }
        if (io.Fonts->AddFontFromFileTTF(path, iconSize, &config, kIconGlyphRanges)) {
            return true;
        }
    }
    return false;
}

}  // namespace

const Palette& palette() {
    return gPalette;
}

void setupFontsAndScale() {
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();
    loadTextFont(io);
    mergeIconFont(io);
    io.FontGlobalScale = 1.0f;
}

void applyHotelTheme() {
    gPalette = Palette{
        ImVec4(0.10f, 0.06f, 0.18f, 1.0f),
        ImVec4(0.16f, 0.10f, 0.28f, 1.0f),
        ImVec4(0.22f, 0.14f, 0.36f, 1.0f),
        ImVec4(1.00f, 0.42f, 0.42f, 1.0f),
        ImVec4(0.20f, 0.90f, 0.82f, 1.0f),
        ImVec4(0.62f, 0.45f, 1.00f, 1.0f),
        ImVec4(1.00f, 0.82f, 0.35f, 1.0f),
        ImVec4(1.00f, 0.55f, 0.75f, 1.0f),
        ImVec4(0.98f, 0.96f, 1.00f, 1.0f),
        ImVec4(0.78f, 0.72f, 0.90f, 1.0f),
    };

    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* c = style.Colors;

    c[ImGuiCol_Text] = gPalette.textBright;
    c[ImGuiCol_TextDisabled] = gPalette.textSoft;
    c[ImGuiCol_WindowBg] = gPalette.bgDeep;
    c[ImGuiCol_ChildBg] = ImVec4(gPalette.bgPanel.x, gPalette.bgPanel.y, gPalette.bgPanel.z, 0.92f);
    c[ImGuiCol_PopupBg] = gPalette.bgCard;
    c[ImGuiCol_Border] = ImVec4(gPalette.accentViolet.x, gPalette.accentViolet.y, gPalette.accentViolet.z, 0.45f);
    c[ImGuiCol_FrameBg] = ImVec4(0.28f, 0.18f, 0.44f, 1.0f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.36f, 0.22f, 0.54f, 1.0f);
    c[ImGuiCol_FrameBgActive] = ImVec4(0.44f, 0.28f, 0.62f, 1.0f);
    c[ImGuiCol_Button] = ImVec4(gPalette.accentCoral.x, gPalette.accentCoral.y, gPalette.accentCoral.z, 0.85f);
    c[ImGuiCol_ButtonHovered] = gPalette.accentCoral;
    c[ImGuiCol_ButtonActive] = ImVec4(0.90f, 0.32f, 0.38f, 1.0f);
    c[ImGuiCol_Header] = ImVec4(gPalette.accentTeal.x, gPalette.accentTeal.y, gPalette.accentTeal.z, 0.35f);
    c[ImGuiCol_HeaderHovered] = ImVec4(gPalette.accentTeal.x, gPalette.accentTeal.y, gPalette.accentTeal.z, 0.55f);
    c[ImGuiCol_HeaderActive] = gPalette.accentTeal;
    c[ImGuiCol_CheckMark] = gPalette.accentGold;
    c[ImGuiCol_SliderGrab] = gPalette.accentRose;
    c[ImGuiCol_SliderGrabActive] = gPalette.accentViolet;
    c[ImGuiCol_Separator] = ImVec4(gPalette.accentViolet.x, gPalette.accentViolet.y, gPalette.accentViolet.z, 0.35f);
    c[ImGuiCol_TableHeaderBg] = ImVec4(0.32f, 0.18f, 0.50f, 1.0f);
    c[ImGuiCol_TableRowBgAlt] = ImVec4(1.0f, 1.0f, 1.0f, 0.04f);
    c[ImGuiCol_ScrollbarGrab] = gPalette.accentViolet;
    c[ImGuiCol_ScrollbarGrabHovered] = gPalette.accentRose;
    c[ImGuiCol_ScrollbarGrabActive] = gPalette.accentCoral;

    style.WindowRounding = 12.0f;
    style.ChildRounding = 12.0f;
    style.FrameRounding = 10.0f;
    style.PopupRounding = 12.0f;
    style.ScrollbarRounding = 10.0f;
    style.GrabRounding = 10.0f;
    style.WindowPadding = ImVec2(16.0f, 16.0f);
    style.FramePadding = ImVec2(12.0f, 8.0f);
    style.ItemSpacing = ImVec2(12.0f, 10.0f);
    style.CellPadding = ImVec2(10.0f, 8.0f);
}

}  // namespace ui
