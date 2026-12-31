// What the rest of the host asks the files that the game has open. The game's own functions are in answers.hpp.
#pragma once

#include "gt/memory.hpp"

#include <functional>
#include <memory>

namespace gt {
class IsoDisc;
}

namespace gt::host {

// Before the game starts, with no file open. `disc_ready` is called when the game asks for the disc.
void start_files(std::function<void()> disc_ready);

// The game's disc is this image from now on, and not a folder; null goes back to the folder.
void play_from(std::shared_ptr<const IsoDisc> disc);

bool is_open(s32 file);
// Opened by its place on the disc and not by its name.
bool is_disc_place(s32 file);

}  // namespace gt::host
