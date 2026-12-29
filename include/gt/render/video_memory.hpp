// The chip's own memory, in blocks of 8 KB. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// read: blocks of 8 KB of the video memory
inline u32 take_video_memory(Game &game, u32 bytes) { return game::PspLists_take_video_memory(game, bytes); }

// read: gives them back
inline u32 give_video_memory(Game &game, u32 address) { return game::PspLists_give_video_memory(game, address); }

// read: the library's own lock (sceKernelLockLwMutexCB)
inline void lock(Game &game) { game::PspLists_lock(game); }

// read: the same (sceKernelUnlockLwMutex)
inline u32 unlock(Game &game) { return game::PspLists_unlock(game); }

}  // namespace gt::render
