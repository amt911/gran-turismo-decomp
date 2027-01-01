// What the home screen works with: the player's data folder, and what comes beside the program.
#pragma once

#include "app/launcher.hpp"

#include <filesystem>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace gt::app {

struct Places {
    std::filesystem::path program;  // the folder of this program: gt_play, pspdecrypt, gt_play.ini and fonts/ are in it
    std::filesystem::path data;     // the player's: settings.ini, savedata/, mods/, bindings.toml, the disc's path and its executable

    [[nodiscard]] std::filesystem::path settings() const { return data / "settings.ini"; }
    [[nodiscard]] std::filesystem::path mods() const { return data / "mods"; }
    // What gt_play is told of them.
    [[nodiscard]] std::vector<std::pair<std::string, std::string>> variables() const;
};

// Without the list of mods that can be downloaded: the program adds it.
[[nodiscard]] Tools tools_for(const Places &places);

// This program's turn with a data folder: two games must not write the same saved games. Empty if another has it. It lasts as long as what is
// given, or as a game that was started meanwhile; the system ends it too if they die.
[[nodiscard]] std::shared_ptr<void> only_one(const std::filesystem::path &data);

}  // namespace gt::app
