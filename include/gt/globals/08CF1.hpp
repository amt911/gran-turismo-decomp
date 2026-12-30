// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_TABLE(u8, data_scale_entries, 0x08CF1B10u);
GT_GLOBAL(Object_0891179C_output, g_sound_output, 0x08CF1B14u);
GT_GLOBAL(Object_088362AC_4, g_muffler_hpf_settings, 0x08CF1B30u);
GT_GLOBAL(Object_088362AC_4, g_muffler_lpf_settings, 0x08CF1B4Cu);
GT_GLOBAL(Vector4, g_08CF1B58, 0x08CF1B58u);
GT_GLOBAL(Object_088362AC_4, g_engine_hpf_settings, 0x08CF1B68u);
GT_GLOBAL(Object_088362AC_4, g_engine_lpf_settings, 0x08CF1B84u);
GT_GLOBAL(Vector4, g_08CF1B90, 0x08CF1B90u);
GT_GLOBAL(u8, g_helper_owner_toggle, 0x08CF1BA0u);
GT_GLOBAL(u8, g_sound_global_tables_is_ready, 0x08CF1BA1u);
GT_GLOBAL(float, g_08CF1BA8, 0x08CF1BA8u);
GT_GLOBAL(u32, g_08CF1BAC, 0x08CF1BACu);
GT_GLOBAL(u32, g_08CF1BB0, 0x08CF1BB0u);
GT_GLOBAL(float, g_08CF1BB4, 0x08CF1BB4u);
GT_GLOBAL(u32, g_08CF1BB8, 0x08CF1BB8u);
GT_GLOBAL(u32, g_08CF1BBC, 0x08CF1BBCu);
GT_GLOBAL(float, g_08CF1BC0, 0x08CF1BC0u);
GT_GLOBAL(u32, g_08CF1BC4, 0x08CF1BC4u);
GT_GLOBAL(u32, g_08CF1BC8, 0x08CF1BC8u);
GT_GLOBAL(float, g_08CF1BCC, 0x08CF1BCCu);
GT_GLOBAL(u32, g_08CF1BD0, 0x08CF1BD0u);
GT_GLOBAL(u32, g_08CF1BD4, 0x08CF1BD4u);
GT_GLOBAL(u32, g_08CF1BD8, 0x08CF1BD8u);
GT_GLOBAL(u32, g_08CF1BDC, 0x08CF1BDCu);
GT_GLOBAL(float, g_08CF1BE0, 0x08CF1BE0u);
GT_GLOBAL(u32, g_08CF1BE4, 0x08CF1BE4u);
GT_GLOBAL(float, g_08CF1BE8, 0x08CF1BE8u);
GT_GLOBAL(float, g_08CF1BEC, 0x08CF1BECu);
GT_GLOBAL(Vector3, g_source_vector_table, 0x08CF1BF0u);
GT_GLOBAL(float, g_08CF1BF4, 0x08CF1BF4u);
GT_GLOBAL(float, g_08CF1BF8, 0x08CF1BF8u);
GT_GLOBAL(Vector3, g_direction_vector_table, 0x08CF1BFCu);
GT_GLOBAL(float, g_08CF1C00, 0x08CF1C00u);
GT_GLOBAL(u32, g_08CF1C04, 0x08CF1C04u);
GT_GLOBAL(Object_08B84D4C, g_static_class_80, 0x08CF1C08u);
GT_GLOBAL(Object_08B84D4C, g_static_class_300, 0x08CF1C1Cu);
GT_TABLE(u8, data_suspension_curve_table_b, 0x08CF1C30u);
GT_TABLE(u8, data_suspension_curve_table_a, 0x08CF1E40u);

}  // namespace gt::game
