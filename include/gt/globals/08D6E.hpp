// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_GLOBAL(u8, g_psp_lists_running, 0x08D6E0F0u);
GT_GLOBAL(Object_08B60804, g_locale_id_counter, 0x08D6E110u);
GT_GLOBAL(u32, g_lazy_word, 0x08D6E118u);
GT_GLOBAL(s8, g_08D6E11C, 0x08D6E11Cu);
GT_GLOBAL(u32, g_global_locale, 0x08D6E120u);
GT_GLOBAL(u32, g_global_object_handle, 0x08D6E124u);
GT_GLOBAL(u32, g_08D6E12C, 0x08D6E12Cu);
GT_GLOBAL(u32, g_saved_interrupt_state, 0x08D6E134u);
GT_GLOBAL(Object_08B61DF4_used_mask, g_pool_used_mask, 0x08D6E194u);
GT_GLOBAL(u32, g_pool_interrupt_state, 0x08D6E198u);
GT_TABLE(u8, data_exception_pool, 0x08D6E1A0u);

}  // namespace gt::game
