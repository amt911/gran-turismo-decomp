// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_GLOBAL(Object_08AD34E0, g_named_entry_table, 0x08D00000u);
GT_GLOBAL(u32, g_eight_entry_table_count, 0x08D00004u);
GT_TABLE(u8, data_eight_entry_table, 0x08D00008u);
GT_TABLE(u8, data_08D00018, 0x08D00018u);
GT_GLOBAL(u32, g_08D00108, 0x08D00108u);
GT_GLOBAL(u32, g_08D0010C, 0x08D0010Cu);
GT_GLOBAL(Object_08B1F928, g_record_list, 0x08D00114u);
GT_GLOBAL(u32, g_node_list, 0x08D00118u);
GT_GLOBAL(Object_08C3CF04, g_bank_list, 0x08D00120u);
GT_GLOBAL(Object_08C1A21C, g_bank_label, 0x08D00138u);
GT_GLOBAL(Object_08ACD7F4_1, g_heap_mutex, 0x08D00150u);
GT_GLOBAL(Object_08AD6334, g_voice_pool, 0x08D00178u);
GT_GLOBAL(Object_08C3C230, g_voice_pool_blob, 0x08D00194u);
GT_GLOBAL(Object_08ACA460, g_08D001B4, 0x08D001B4u);
GT_GLOBAL(Object_08B2EDD4, g_module_entry, 0x08D003E8u);
GT_GLOBAL(u32, g_avc_decode_result, 0x08D00408u);
GT_GLOBAL(Object_08ACF390_slot, g_timer_slot, 0x08D00414u);
GT_GLOBAL(Object_08ACF010_table, g_buffer_descriptor_table, 0x08D00440u);
GT_TABLE(u8, data_08D00480, 0x08D00480u);

}  // namespace gt::game
