// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_TABLE(u32, methods_08CDC008, 0x08CDC008u);
GT_TABLE(u8, data_08CDC048, 0x08CDC048u);
GT_TABLE(u32, methods_08CDC070, 0x08CDC070u);
GT_TABLE(u32, methods_08CDC088, 0x08CDC088u);
GT_TABLE(u8, data_08CDC098, 0x08CDC098u);
GT_TABLE(u32, methods_08CDC0D0, 0x08CDC0D0u);
GT_TABLE(u32, methods_08CDC110, 0x08CDC110u);
GT_TABLE(u32, methods_08CDC170, 0x08CDC170u);
GT_TABLE(u32, methods_08CDC1B8, 0x08CDC1B8u);
GT_TABLE(u32, methods_08CDC298, 0x08CDC298u);
GT_GLOBAL(Object_08C79828_word_table, g_ifstream_table, 0x08CDC2F8u);
GT_TABLE(u32, methods_08CDC314, 0x08CDC314u);
GT_TABLE(u32, methods_08CDC328, 0x08CDC328u);
GT_GLOBAL(Object_08C79A90_table, g_ofstream_table, 0x08CDC358u);
GT_GLOBAL(u32, g_ofstream_destroy_table, 0x08CDC35Cu);
GT_GLOBAL(u32, g_ofstream_destroy_base, 0x08CDC360u);
GT_TABLE(u32, methods_08CDC374, 0x08CDC374u);
GT_TABLE(u32, methods_08CDC388, 0x08CDC388u);
GT_GLOBAL(Object_08C7A470_vtables, g_file_stream_vtables, 0x08CDC420u);
GT_GLOBAL(Object_08C553B0_1, g_fstream_vtable, 0x08CDC424u);
GT_TABLE(u32, methods_08CDC454, 0x08CDC454u);
GT_TABLE(u32, methods_08CDC468, 0x08CDC468u);
GT_TABLE(u32, methods_08CDC47C, 0x08CDC47Cu);
GT_GLOBAL(u32, g_static_constructor_cursor, 0x08CDC504u);
GT_TABLE(u8, data_first_constructor_data, 0x08CDC508u);
GT_GLOBAL(u32, g_08CDC588, 0x08CDC588u);
GT_GLOBAL(u32, g_08CDC58C, 0x08CDC58Cu);
GT_GLOBAL(u32, g_thread_attributes, 0x08CDC594u);
GT_GLOBAL(u32, g_thread_priority, 0x08CDC598u);
GT_GLOBAL(u32, g_thread_stack_size, 0x08CDC59Cu);
GT_TABLE(u8, data_second_constructor_data, 0x08CDC5A0u);
GT_TABLE(u8, data_08CDC5AC, 0x08CDC5ACu);
GT_GLOBAL(u32, g_localized_text_list, 0x08CDC5B4u);
GT_TABLE(u8, text_08CDC5B8, 0x08CDC5B8u);
GT_TABLE(u32, table_localization_strings, 0x08CDC5C8u);
GT_TABLE(u32, table_kind_entries, 0x08CDC5FCu);
GT_GLOBAL(u32, g_object_selector_fallback, 0x08CDC60Cu);
GT_TABLE(u8, data_mcontroller_declare_true_source, 0x08CDC610u);
GT_TABLE(u8, data_mcontroller_declare_false_source, 0x08CDC614u);
GT_TABLE(u8, data_registered_table_a, 0x08CDC618u);
GT_TABLE(u8, data_registered_table_1, 0x08CDC628u);
GT_TABLE(u8, data_registered_table_2, 0x08CDC650u);
GT_TABLE(u8, data_registered_table_3, 0x08CDC660u);
GT_TABLE(u8, data_registered_table_4, 0x08CDC7C8u);
GT_TABLE(u8, data_registered_table_5, 0x08CDC7F0u);
GT_TABLE(u8, data_registered_table_6, 0x08CDC890u);
GT_TABLE(u8, data_registered_table_7, 0x08CDC8A8u);
GT_TABLE(u8, data_registered_table_8, 0x08CDC8B8u);
GT_TABLE(u8, data_registered_table_9, 0x08CDC938u);
GT_TABLE(u8, data_registered_table_10, 0x08CDC9B0u);
GT_TABLE(u8, data_registered_table_11, 0x08CDC9D8u);
GT_TABLE(u8, data_registered_table_12, 0x08CDCA28u);
GT_TABLE(u8, data_registered_table_13, 0x08CDCA48u);
GT_TABLE(u8, data_registered_table_14, 0x08CDCAB0u);
GT_TABLE(u8, data_registered_table_15, 0x08CDCBA8u);
GT_TABLE(u8, data_registered_table_16, 0x08CDCBC8u);
GT_TABLE(u8, data_registered_table_17, 0x08CDCBF8u);
GT_TABLE(u8, data_registered_table_18, 0x08CDCC18u);
GT_TABLE(u8, data_registered_table_19, 0x08CDCC48u);
GT_TABLE(u8, data_registered_table_20, 0x08CDCC68u);
GT_GLOBAL(Object_0885A6BC_cursor, g_integer_constants_cursor, 0x08CDCC80u);
GT_TABLE(u8, data_integer_constants_end_1, 0x08CDCC98u);
GT_TABLE(u8, data_registered_table_21, 0x08CDCCC0u);
GT_TABLE(u8, data_registered_table_22, 0x08CDCCE8u);
GT_TABLE(u8, data_registered_table_23, 0x08CDCD60u);
GT_TABLE(u8, data_registered_table_24, 0x08CDCD80u);
GT_TABLE(u8, data_registered_table_25, 0x08CDCD90u);
GT_GLOBAL(Object_0885AEF0_cursor, g_integer_constants_cursor_2, 0x08CDCEC8u);
GT_TABLE(u8, data_integer_constants_end_2, 0x08CDCEE8u);
GT_TABLE(u8, data_registered_table_26, 0x08CDCF10u);
GT_TABLE(u8, data_registered_table_27, 0x08CDCF68u);
GT_TABLE(u8, data_registered_table_28, 0x08CDCF78u);
GT_TABLE(u8, data_registered_table_29, 0x08CDCF90u);
GT_TABLE(u8, data_registered_table_30, 0x08CDCFB0u);

}  // namespace gt::game
