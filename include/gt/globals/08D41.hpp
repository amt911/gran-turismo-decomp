// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_GLOBAL(Object_08AEA0A4_slot, g_global_buffer_slot, 0x08D41AC4u);
GT_GLOBAL(u32, g_08D41AC8, 0x08D41AC8u);
GT_GLOBAL(u32, g_08D41ACC, 0x08D41ACCu);
GT_GLOBAL(u32, g_08D41AD0, 0x08D41AD0u);
GT_GLOBAL(u32, g_08D41AD4, 0x08D41AD4u);
GT_GLOBAL(u32, g_global_semaphore, 0x08D41ADCu);
GT_TABLE(u8, data_global_mutex, 0x08D41AE0u);
GT_GLOBAL(u32, g_08D41B04, 0x08D41B04u);
GT_GLOBAL(u32, g_08D41B08, 0x08D41B08u);
GT_GLOBAL(Object_08AEB9A8_record, g_thread_record, 0x08D41B18u);
GT_GLOBAL(u32, g_record_count, 0x08D41B5Cu);
GT_GLOBAL(u32, g_08D41B60, 0x08D41B60u);
GT_GLOBAL(u32, g_08D41B64, 0x08D41B64u);
GT_GLOBAL(Object_08AEC01C_slot, g_callback_slot, 0x08D41B68u);
GT_GLOBAL(u32, g_channel_entry_array, 0x08D41B6Cu);
GT_TABLE(u16, table_08D41EF4, 0x08D41EF4u);
GT_GLOBAL(u32, g_08D41F38, 0x08D41F38u);
GT_GLOBAL(u32, g_08D41F40, 0x08D41F40u);
GT_GLOBAL(u32, g_channel_entry_base, 0x08D41F48u);
GT_GLOBAL(u32, g_channel_entry_count, 0x08D41F4Cu);
GT_GLOBAL(Object_08AEE130_slot, g_08D41F60, 0x08D41F60u);
GT_GLOBAL(u32, g_08D41F64, 0x08D41F64u);
GT_GLOBAL(u32, g_08D41F68, 0x08D41F68u);
GT_GLOBAL(Object_08AEC030_handle_address, g_08D41F6C, 0x08D41F6Cu);
GT_GLOBAL(u32, g_08D41F70, 0x08D41F70u);
GT_GLOBAL(u32, g_08D41F74, 0x08D41F74u);
GT_GLOBAL(Object_08AEFC74_kPair, g_08D41F78, 0x08D41F78u);
GT_GLOBAL(Object_08AEC030_records_address, g_records_address, 0x08D41F80u);
GT_GLOBAL(u32, g_08D41F84, 0x08D41F84u);
GT_GLOBAL(Object_08AD8960_2, g_08D41FB0, 0x08D41FB0u);

}  // namespace gt::game
