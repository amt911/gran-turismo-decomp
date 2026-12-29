// Starting and stopping the library. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// read: every field of the state gets its first value
inline void start_library(Game &game) { game::PspLists_start_library(game); }

// read: takes the lock, the callback and the handler away
inline u32 stop_library(Game &game) { return game::PspLists_stop_library(game); }

}  // namespace gt::render
