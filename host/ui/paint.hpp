// Draws a page of the menus with Dear ImGui, between NewFrame and Render. Nothing of Vulkan nor of the window.
#pragma once

#include <imgui.h>

#include "ui/screen.hpp"

namespace gt::ui {

// What the player does with the mouse goes to `between`. The pad and the keyboard do not pass through here: the cursor is the model's.
void paint(const Screen &screen, Exchange &between, ImVec2 size);

}  // namespace gt::ui
