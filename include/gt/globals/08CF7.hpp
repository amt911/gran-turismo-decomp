// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08AA.hpp"

namespace gt::game {

GT_TABLE(u8, data_08CF7000, 0x08CF7000u);
GT_TABLE(u8, data_08CF7004, 0x08CF7004u);
GT_TABLE(u32, table_function_object_symbol, 0x08CF7008u);
GT_TABLE(u8, data_08CF700C, 0x08CF700Cu);
GT_TABLE(u8, data_08CF7010, 0x08CF7010u);
GT_TABLE(u8, data_local_variable_attribute, 0x08CF7014u);
GT_TABLE(u8, data_08CF7018, 0x08CF7018u);
GT_TABLE(u8, data_08CF701C, 0x08CF701Cu);
GT_TABLE(u8, data_08CF7020, 0x08CF7020u);
GT_TABLE(u8, data_08CF7024, 0x08CF7024u);
GT_TABLE(u8, data_08CF7028, 0x08CF7028u);
GT_TABLE(u8, data_08CF702C, 0x08CF702Cu);
GT_TABLE(u8, data_08CF7030, 0x08CF7030u);
GT_TABLE(u8, data_08CF7034, 0x08CF7034u);
GT_TABLE(u8, data_08CF7038, 0x08CF7038u);
GT_TABLE(u8, data_08CF703C, 0x08CF703Cu);
GT_TABLE(u8, data_08CF7040, 0x08CF7040u);
GT_TABLE(u8, data_08CF7044, 0x08CF7044u);
GT_TABLE(u8, data_08CF7048, 0x08CF7048u);
GT_TABLE(u8, data_08CF704C, 0x08CF704Cu);
GT_TABLE(u8, data_08CF7050, 0x08CF7050u);
GT_TABLE(u32, table_08CF7054, 0x08CF7054u);
GT_GLOBAL(Object_08AAD860, g_symbol_registry, 0x08CF705Cu);

}  // namespace gt::game
