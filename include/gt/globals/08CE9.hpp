// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08BD.hpp"

namespace gt::game {

GT_TABLE(u8, data_static_block_secondary_base, 0x08CE9030u);
GT_TABLE(u8, table_08CE9B90, 0x08CE9B90u);
GT_TABLE(s8, table_driving_line_flags_guard, 0x08CE9B98u);
GT_GLOBAL(Object_088CB414, g_driving_line_display_object, 0x08CE9BA0u);
GT_GLOBAL(u32, g_light_enables_method_table, 0x08CE9BB8u);
GT_GLOBAL(u32, g_next_global_id, 0x08CE9BC8u);
GT_TABLE(u8, table_record_id_string_buffer, 0x08CE9BE8u);
GT_GLOBAL(u32, g_late_finishes, 0x08CE9C34u);
GT_GLOBAL(u32, g_text_request_buffer, 0x08CE9C54u);
GT_GLOBAL(Object_0893A854, g_suspension_record, 0x08CE9C88u);
GT_GLOBAL(Object_088F6518, g_node_motion_state, 0x08CE9E9Cu);
GT_GLOBAL(float, g_nearby_object_scale, 0x08CE9ECCu);
GT_GLOBAL(u32, g_current_table_index, 0x08CE9EF8u);
GT_GLOBAL(float, g_playback_time, 0x08CE9F28u);
GT_GLOBAL(u32, g_playback_total, 0x08CE9F2Cu);
GT_GLOBAL(u32, g_08CE9F3C, 0x08CE9F3Cu);
GT_GLOBAL(u32, g_entry_key, 0x08CE9F68u);
GT_GLOBAL(Object_08BDAE2C, g_view_object, 0x08CE9F74u);
GT_TABLE(u8, data_decibel_gain_tables, 0x08CE9FA8u);

}  // namespace gt::game
