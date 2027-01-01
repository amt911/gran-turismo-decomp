// Draws a page of the menus with Dear ImGui, between NewFrame and Render. Nothing of Vulkan nor of the window.
#pragma once

#include <imgui.h>

#include "ui/screen.hpp"
#include "ui/theme.hpp"

namespace gt::ui {

// What the player does with the mouse goes to `between`. The pad and the keyboard do not pass through here: the cursor is the model's.
void paint(const Screen &screen, Exchange &between, ImVec2 size);

// Its pieces, for the other pages of the program (host/ui/home.hpp).
// `text` from `at`, no wider than `width`: what does not fit ends in an ellipsis.
void write(ImFont *font, float size, ImVec2 at, float width, ImU32 colour, const std::string &text);
[[nodiscard]] float width_of(ImFont *font, float size, const std::string &text);
// A list that scrolls, `height` high (negative: down to there from the end of the window). `page` is another number for another list.
void paint_rows(const Theme &theme, const std::vector<Row> &rows, int selected, int page, float height, Exchange &between);
[[nodiscard]] float height_of(const Theme &theme, const std::vector<Row> &rows);
// The panels' look, while it lives.
class PanelStyle {
public:
    explicit PanelStyle(const Theme &theme);
    ~PanelStyle();
    PanelStyle(const PanelStyle &) = delete;
    PanelStyle &operator=(const PanelStyle &) = delete;
};

}  // namespace gt::ui
