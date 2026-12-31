// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_GLOBAL(u32, g_08D42004, 0x08D42004u);
GT_GLOBAL(u32, g_channel_semaphore, 0x08D42008u);
GT_GLOBAL(u32, g_channel_event_flag, 0x08D4200Cu);
GT_GLOBAL(u32, g_active_record_block, 0x08D42010u);
GT_GLOBAL(Object_08AD8960_2, g_active_record_count, 0x08D42014u);
GT_GLOBAL(u32, g_channel_list_head, 0x08D42018u);
GT_GLOBAL(u32, g_channel_free_list, 0x08D42028u);
GT_GLOBAL(u32, g_interrupt_suspend_count, 0x08D42038u);
GT_GLOBAL(u32, g_interrupt_handle, 0x08D4203Cu);
GT_TABLE(u8, data_voice_mix_table, 0x08D42040u);

}  // namespace gt::game
