// Draws the home screen (host/app/launcher.hpp) with Dear ImGui, between NewFrame and Render.
#pragma once

#include <imgui.h>

#include "app/launcher.hpp"
#include "ui/screen.hpp"

namespace gt::ui {

// `art`: the picture of the player's own disc, behind everything; none yet if its size is 0. The mouse's clicks go to `clicks`.
void paint_home(const app::View &view, Exchange &clicks, ImVec2 size, ImTextureID art = ImTextureID_Invalid, ImVec2 art_size = {});

}  // namespace gt::ui
