// The menus over the game in the window: between the game's thread (what is open, and what the player did) and the one that presents (the drawing).
#pragma once

#include <filesystem>

#include "ui/screen.hpp"

namespace gt::ui {

// From here on the menus are drawn by Dear ImGui (lcs patch 0082). `fonts`: the folder of Barlow.
void start_menus(const std::filesystem::path &fonts);

// What the two threads give each other. Nothing is drawn while no page is shown.
Exchange &menus();

}  // namespace gt::ui
