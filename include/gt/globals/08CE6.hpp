// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"

namespace gt::game {

GT_GLOBAL(u32, g_sprite_mesh_guard, 0x08CE6DE0u);
GT_GLOBAL(s8, g_08CE6DE8, 0x08CE6DE8u);
GT_GLOBAL(s8, g_forwarded_static_instance_is_ready, 0x08CE6DF0u);
GT_GLOBAL(u32, g_forwarded_static_instance, 0x08CE6DF8u);
GT_GLOBAL(u32, g_08CE6DFC, 0x08CE6DFCu);
GT_GLOBAL(u32, g_method_table_3, 0x08CE6E00u);
GT_TABLE(u8, data_static_block_base_table, 0x08CE6E10u);
GT_TABLE(u8, data_static_block_words_table, 0x08CE6E38u);

}  // namespace gt::game
