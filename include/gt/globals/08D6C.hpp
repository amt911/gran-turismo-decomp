// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/render/state.hpp"

namespace gt::game {

GT_GLOBAL(u32, g_palette_copy_list, 0x08D6CDE4u);
GT_GLOBAL(u32, g_cached_list_count, 0x08D6CDE8u);
GT_GLOBAL(u32, g_08D6CDEC, 0x08D6CDECu);
GT_GLOBAL(render::State, render_state, 0x08D6CE00u);

}  // namespace gt::game
