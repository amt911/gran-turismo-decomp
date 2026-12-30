// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"

namespace gt::game {

GT_TABLE(u32, methods_of_hArray, 0x08CB7108u);
GT_TABLE(u32, methods_of_hException, 0x08CB7218u);
GT_TABLE(u32, methods_of_hString, 0x08CB7328u);
GT_GLOBAL(u8, g_narrow_string_terminator, 0x08CB7430u);
GT_TABLE(u32, methods_of_stType, 0x08CB7440u);
GT_TABLE(u32, methods_of_stStructure, 0x08CB75B8u);
GT_TABLE(u32, methods_of_stRecord, 0x08CB7730u);
GT_TABLE(u32, methods_of_stByte, 0x08CB7840u);
GT_TABLE(u32, methods_of_stInt, 0x08CB79B8u);
GT_TABLE(u32, methods_of_stUInt, 0x08CB7B30u);
GT_TABLE(u32, methods_of_stLong, 0x08CB7CA8u);
GT_TABLE(u32, methods_of_stULong, 0x08CB7E20u);
GT_TABLE(u32, methods_of_stShort, 0x08CB7F98u);

}  // namespace gt::game
