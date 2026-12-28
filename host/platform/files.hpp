// What the rest of the host asks the files that the game has open. The game's own functions are in answers.hpp.
#pragma once

#include "gt/memory.hpp"

#include <functional>

namespace gt::host {

// Before the game starts, with no file open. `disc_ready` is called when the game asks for the disc.
void start_files(std::function<void()> disc_ready);

bool is_open(s32 file);
// Opened by its place on the disc and not by its name.
bool is_disc_place(s32 file);

}  // namespace gt::host
