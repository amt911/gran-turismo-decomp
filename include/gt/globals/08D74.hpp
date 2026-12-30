// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08B6.hpp"

namespace gt::game {

GT_GLOBAL(u32, g_mixer_thread_handle, 0x08D740D4u);
GT_GLOBAL(u32, g_first_audio_channel, 0x08D740D8u);
GT_GLOBAL(u32, g_mixer_thread_argument, 0x08D740DCu);
GT_GLOBAL(u32, g_channel_data_1, 0x08D740E0u);
GT_GLOBAL(u32, g_channel_data_2, 0x08D740E4u);
GT_GLOBAL(u32, g_mixer_event_flag, 0x08D740E8u);
GT_TABLE(u32, table_sound_channel_handles, 0x08D740ECu);
GT_GLOBAL(u32, g_sound_library_state, 0x08D740F8u);
GT_TABLE(u8, data_sound_library_core, 0x08D74100u);
GT_GLOBAL(u32, g_game_entry_list_head, 0x08D74F40u);
GT_GLOBAL(u32, g_08D74F44, 0x08D74F44u);
GT_GLOBAL(u32, g_08D74F48, 0x08D74F48u);
GT_GLOBAL(s8, g_guard_1_is_ready, 0x08D74F50u);
GT_GLOBAL(s8, g_guard_2_is_ready, 0x08D74F58u);
GT_GLOBAL(Object_08B64494, g_guard_3_is_ready, 0x08D74F70u);
GT_GLOBAL(Object_08B64494, g_guard_4_is_ready, 0x08D74F78u);
GT_GLOBAL(Object_08B64494, g_guard_5_is_ready, 0x08D74F80u);
GT_GLOBAL(Object_08B64494, g_guard_6_is_ready, 0x08D74F88u);
GT_GLOBAL(Object_08B64494, g_guard_7_is_ready, 0x08D74F90u);
GT_GLOBAL(Object_08B64494, g_guard_8_is_ready, 0x08D74F98u);
GT_GLOBAL(Object_08B64494, g_linked_type_info_is_ready_a, 0x08D74FA0u);
GT_GLOBAL(Object_08B64494, g_linked_type_info_is_ready_b, 0x08D74FA8u);
GT_GLOBAL(Object_08B64494, g_guard_9_is_ready, 0x08D74FB0u);
GT_GLOBAL(Object_08B64494, g_guard_10_is_ready, 0x08D74FB8u);
GT_GLOBAL(Object_08B64494, g_guard_11_is_ready, 0x08D74FC0u);
GT_GLOBAL(Object_08B64494, g_linked_type_info_is_ready_c, 0x08D74FC8u);
GT_GLOBAL(Object_08A95718_sentinel, g_empty_string_sentinel, 0x08D74FD0u);
GT_GLOBAL(Object_08AB43B4_table, g_empty_string_table, 0x08D74FDCu);
GT_GLOBAL(s8, g_static_guard_flag_a, 0x08D74FE0u);
GT_GLOBAL(u32, g_static_guard_storage_a, 0x08D74FE8u);
GT_GLOBAL(Object_08B64494, g_linked_static_object_is_ready, 0x08D74FF0u);
GT_GLOBAL(Object_08B64494, g_spectator_display_face_is_ready, 0x08D74FF8u);

}  // namespace gt::game
