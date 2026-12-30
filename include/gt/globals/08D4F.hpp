// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_TABLE(u8, data_08D4F2B0, 0x08D4F2B0u);
GT_TABLE(u8, data_08D4F495, 0x08D4F495u);
GT_GLOBAL(Object_08ACD7F4_1, g_light_mutex, 0x08D4F880u);
GT_GLOBAL(Object_08B15B20_entry, g_pair_table, 0x08D4F8A8u);

}  // namespace gt::game
