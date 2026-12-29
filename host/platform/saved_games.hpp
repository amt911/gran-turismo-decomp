// The saved games: a folder of this computer with one folder for each save, as in the memory stick's PSP/SAVEDATA.
#pragma once

#include <filesystem>

namespace gt::host {

// GT_SAVEDATA_DIR, kept from one run to the next (gt_play sets it to savedata/ beside the program). Without it recomp/savedata, emptied when the program
// starts: every run without a window begins the same way.
const std::filesystem::path &saved_games_folder();

// Before the game starts: no dialog is open.
void start_saved_games();

}  // namespace gt::host
