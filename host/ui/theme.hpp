// How the menus look: dark, rounded panels, one accent colour, and text that is read from a sofa. Everything is given for a window 1080 pixels high.
#pragma once

#include <imgui.h>

#include <filesystem>

namespace gt::ui {

struct Theme {
    float scale = 1.0f;  // pixels for each pixel of a 1080p window
    float text = 26.0f, small = 19.0f, heading = 32.0f;
    float corner = 12.0f, margin = 24.0f, row = 52.0f;
    ImFont *regular = nullptr, *strong = nullptr;

    [[nodiscard]] static Theme for_window(ImVec2 size);
};

namespace colour {
inline constexpr ImU32 kPanel = IM_COL32(15, 17, 23, 235), kLine = IM_COL32(255, 255, 255, 24), kText = IM_COL32(238, 241, 246, 255),
                       kQuiet = IM_COL32(160, 168, 182, 255), kAccent = IM_COL32(54, 132, 255, 255), kSelected = IM_COL32(54, 132, 255, 62),
                       kHovered = IM_COL32(255, 255, 255, 16), kOff = IM_COL32(74, 80, 94, 255), kGreen = IM_COL32(38, 168, 104, 255),
                       kAmber = IM_COL32(214, 142, 32, 255), kRed = IM_COL32(214, 66, 66, 255);
}  // namespace colour

// The fonts for the context that is current. Without `folder`'s files the library's own font stays, and it answers false.
bool load_fonts(const std::filesystem::path &folder);

}  // namespace gt::ui
