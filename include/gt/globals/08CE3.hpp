// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_GLOBAL(float, g_08CE301C, 0x08CE301Cu);
GT_GLOBAL(u32, g_static_object_method_table, 0x08CE3034u);
GT_GLOBAL(float, g_speed_control_global_term, 0x08CE304Cu);
GT_GLOBAL(s8, g_08CE3050, 0x08CE3050u);
GT_GLOBAL(Object_08B64494, g_clamped_rate_is_ready, 0x08CE3058u);
GT_TABLE(u8, data_steering_angle_init_1, 0x08CE3060u);
GT_TABLE(u8, data_steering_angle_init_2, 0x08CE3068u);
GT_TABLE(u8, data_steering_angle_init_3, 0x08CE3070u);
GT_TABLE(u8, data_08CE3078, 0x08CE3078u);
GT_TABLE(u8, data_08CE3080, 0x08CE3080u);
GT_TABLE(u8, data_08CE3088, 0x08CE3088u);
GT_GLOBAL(s8, g_target_speed_limit_state, 0x08CE3090u);
GT_GLOBAL(float, g_08CE3098, 0x08CE3098u);
GT_GLOBAL(float, g_08CE309C, 0x08CE309Cu);
GT_GLOBAL(float, g_08CE30A0, 0x08CE30A0u);
GT_GLOBAL(float, g_clamped_rate_limit, 0x08CE30A4u);
GT_GLOBAL(float, g_08CE30A8, 0x08CE30A8u);
GT_GLOBAL(float, g_target_speed_lower_limit, 0x08CE30ACu);
GT_GLOBAL(float, g_steering_full_input, 0x08CE30B0u);
GT_GLOBAL(float, g_08CE30B4, 0x08CE30B4u);
GT_GLOBAL(float, g_steering_limit, 0x08CE30B8u);
GT_GLOBAL(Object_088C7948, g_track_strip_table, 0x08CE30D4u);
GT_GLOBAL(u32, g_08CE30E8, 0x08CE30E8u);
GT_GLOBAL(Object_08ACD7F4_1, g_static_table_mutex, 0x08CE30F0u);
GT_GLOBAL(s8, g_08CE3BA8, 0x08CE3BA8u);
GT_GLOBAL(s8, g_08CE3BB0, 0x08CE3BB0u);
GT_GLOBAL(u32, g_method_table_1, 0x08CE3BB8u);
GT_GLOBAL(u32, g_08CE3BBC, 0x08CE3BBCu);
GT_GLOBAL(u32, g_method_table_2, 0x08CE3BC0u);
GT_GLOBAL(Object_088C9918, g_sprite_mesh_container, 0x08CE3BD0u);
GT_GLOBAL(u32, g_08CE3BE4, 0x08CE3BE4u);
GT_GLOBAL(Object_08ACD7F4_1, g_global_mutex, 0x08CE3C08u);

}  // namespace gt::game
