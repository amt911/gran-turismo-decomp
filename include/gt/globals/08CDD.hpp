// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08BD.hpp"

namespace gt::game {

GT_TABLE(u8, data_registered_table_31, 0x08CDD000u);
GT_TABLE(u8, data_registered_table_32, 0x08CDD028u);
GT_TABLE(u32, table_entity_records, 0x08CDD048u);
GT_TABLE(u8, data_entity_records_end, 0x08CDD050u);
GT_TABLE(u32, table_gadget_names, 0x08CDD054u);
GT_TABLE(u8, data_packed_halfword_table, 0x08CDD07Cu);
GT_GLOBAL(u32, g_08CDD090, 0x08CDD090u);
GT_TABLE(u8, data_08CDD0A0, 0x08CDD0A0u);
GT_TABLE(u8, data_car_model_matrix, 0x08CDD0C0u);
GT_GLOBAL(float, g_projection_gain, 0x08CDD100u);
GT_GLOBAL(float, g_box_corner_scale, 0x08CDD104u);
GT_GLOBAL(float, g_impulse_restitution, 0x08CDD108u);
GT_GLOBAL(float, g_impulse_bend, 0x08CDD10Cu);
GT_GLOBAL(float, g_08CDD110, 0x08CDD110u);
GT_TABLE(u8, data_08CDD114, 0x08CDD114u);
GT_TABLE(u8, data_track_line_mode_start, 0x08CDD1ACu);
GT_TABLE(u8, data_track_line_mode_end, 0x08CDD1B6u);
GT_TABLE(u8, data_accepted_choice_table, 0x08CDD1B8u);
GT_GLOBAL(u32, g_strip_draw_guard, 0x08CDD208u);
GT_TABLE(u32, table_entry_flags, 0x08CDD20Cu);
GT_GLOBAL(Object_088CEA7C_1, g_parameter_record, 0x08CDD21Cu);
GT_TABLE(u8, data_event_table, 0x08CDD244u);
GT_GLOBAL(u32, g_text_request_kind, 0x08CDD3ACu);
GT_TABLE(u8, data_fourth_entry_descriptor, 0x08CDD3B0u);
GT_GLOBAL(u32, g_08CDD3C4, 0x08CDD3C4u);
GT_GLOBAL(u32, g_08CDD3C8, 0x08CDD3C8u);
GT_TABLE(u8, data_third_entry_descriptor, 0x08CDD3CCu);
GT_GLOBAL(u32, g_08CDD3E0, 0x08CDD3E0u);
GT_TABLE(u8, data_second_entry_descriptor, 0x08CDD3E8u);
GT_GLOBAL(u32, g_08CDD400, 0x08CDD400u);
GT_TABLE(u8, data_first_entry_descriptor, 0x08CDD564u);
GT_GLOBAL(u32, g_08CDD57C, 0x08CDD57Cu);
GT_GLOBAL(u32, g_08CDD580, 0x08CDD580u);
GT_GLOBAL(Object_088EF828_in, g_default_block_table, 0x08CDD650u);
GT_GLOBAL(u16, g_08CDD652, 0x08CDD652u);
GT_GLOBAL(u16, g_08CDD656, 0x08CDD656u);
GT_GLOBAL(u16, g_08CDD65C, 0x08CDD65Cu);
GT_GLOBAL(u16, g_08CDD65E, 0x08CDD65Eu);
GT_GLOBAL(u16, g_08CDD662, 0x08CDD662u);
GT_GLOBAL(u16, g_08CDD664, 0x08CDD664u);
GT_GLOBAL(u16, g_08CDD668, 0x08CDD668u);
GT_GLOBAL(u16, g_08CDD66A, 0x08CDD66Au);
GT_GLOBAL(u16, g_08CDD6B6, 0x08CDD6B6u);
GT_GLOBAL(u16, g_08CDD6BE, 0x08CDD6BEu);
GT_GLOBAL(u16, g_08CDD6C0, 0x08CDD6C0u);
GT_GLOBAL(u16, g_08CDD6C4, 0x08CDD6C4u);
GT_GLOBAL(u16, g_08CDD6C6, 0x08CDD6C6u);
GT_GLOBAL(u16, g_08CDD6CC, 0x08CDD6CCu);
GT_GLOBAL(u16, g_08CDD6D2, 0x08CDD6D2u);
GT_GLOBAL(u16, g_08CDD6D4, 0x08CDD6D4u);
GT_GLOBAL(u16, g_08CDD6D6, 0x08CDD6D6u);
GT_GLOBAL(u16, g_08CDD6D8, 0x08CDD6D8u);
GT_GLOBAL(Object_0893A854_1, g_suspension_records, 0x08CDD6E4u);
GT_GLOBAL(Object_088F574C_table, g_suspension_table, 0x08CDD700u);
GT_TABLE(u32, method_08CDD784, 0x08CDD784u);
GT_TABLE(u32, method_08CDD78C, 0x08CDD78Cu);
GT_TABLE(u32, method_08CDD794, 0x08CDD794u);
GT_TABLE(u32, method_08CDD79C, 0x08CDD79Cu);
GT_TABLE(float, table_arctangent_scales, 0x08CDD7A4u);
GT_TABLE(float, table_arctangent_offsets, 0x08CDD7C4u);
GT_GLOBAL(Object_08BDA574, g_flag_bit_index_table, 0x08CDD7E8u);
GT_GLOBAL(u8, g_render_view_toggle, 0x08CDD7F0u);
GT_GLOBAL(u32, g_nested_scene_view, 0x08CDD7F4u);
GT_GLOBAL(u32, g_frame_field_0c, 0x08CDD7F8u);
GT_GLOBAL(u32, g_frame_field_14, 0x08CDD800u);
GT_TABLE(u8, data_decibel_gain_table, 0x08CDD81Cu);
GT_GLOBAL(float, g_08CDD894, 0x08CDD894u);
GT_GLOBAL(float, g_08CDD898, 0x08CDD898u);
GT_GLOBAL(float, g_08CDD89C, 0x08CDD89Cu);
GT_GLOBAL(float, g_08CDD8A0, 0x08CDD8A0u);
GT_TABLE(u32, table_text_by_index, 0x08CDD8A4u);
GT_TABLE(u32, table_rtext_kind_names, 0x08CDD8E4u);
GT_GLOBAL(u32, g_frame_field_5c, 0x08CDD918u);
GT_GLOBAL(u32, g_object_update_snapshot, 0x08CDD91Cu);
GT_TABLE(u8, data_wheel_factor_table, 0x08CDD93Cu);
GT_TABLE(u8, data_suspension_b_records, 0x08CDD968u);
GT_TABLE(u8, data_suspension_b_record_field, 0x08CDD984u);
GT_TABLE(u8, data_08CDD988, 0x08CDD988u);
GT_TABLE(u8, data_08CDDA08, 0x08CDDA08u);
GT_TABLE(u8, data_08CDDA24, 0x08CDDA24u);
GT_TABLE(u8, data_high_level_record_table, 0x08CDDAA8u);
GT_GLOBAL(Object_08927350_2, g_low_level_record_table, 0x08CDDAD0u);
GT_GLOBAL(Object_08927350_2, g_08CDDAF8, 0x08CDDAF8u);
GT_GLOBAL(Object_08926488_1, g_08CDDB20, 0x08CDDB20u);
GT_GLOBAL(Object_08926488_1, g_08CDDB38, 0x08CDDB38u);
GT_GLOBAL(Object_08926488_1, g_08CDDB50, 0x08CDDB50u);
GT_GLOBAL(Object_08926488_1, g_08CDDB68, 0x08CDDB68u);
GT_GLOBAL(Object_08926488_1, g_08CDDB80, 0x08CDDB80u);
GT_GLOBAL(Object_08926488_1, g_08CDDB98, 0x08CDDB98u);
GT_GLOBAL(float, g_replay_camera_lead, 0x08CDDBB0u);
GT_GLOBAL(float, g_replay_camera_y_offset, 0x08CDDBB4u);
GT_GLOBAL(Object_08926488_1, g_08CDDBB8, 0x08CDDBB8u);
GT_GLOBAL(Object_08926488_1, g_08CDDBD0, 0x08CDDBD0u);
GT_TABLE(u8, data_08CDDBE8, 0x08CDDBE8u);
GT_TABLE(u8, data_08CDDC00, 0x08CDDC00u);
GT_GLOBAL(Object_08926488_1, g_08CDDC18, 0x08CDDC18u);
GT_GLOBAL(Object_08926488_1, g_08CDDC30, 0x08CDDC30u);
GT_GLOBAL(Object_08926488_1, g_08CDDC60, 0x08CDDC60u);
GT_TABLE(u8, data_08CDDC78, 0x08CDDC78u);
GT_TABLE(u8, data_08CDDC90, 0x08CDDC90u);
GT_TABLE(u8, data_08CDDCA8, 0x08CDDCA8u);
GT_TABLE(u8, data_08CDDCC0, 0x08CDDCC0u);
GT_GLOBAL(Object_08926488_1, g_08CDDCD8, 0x08CDDCD8u);
GT_GLOBAL(Object_08926488_1, g_08CDDCF0, 0x08CDDCF0u);
GT_GLOBAL(Object_08926488_1, g_08CDDD08, 0x08CDDD08u);
GT_GLOBAL(Object_08926488_1, g_08CDDD20, 0x08CDDD20u);
GT_GLOBAL(Object_0892331C_table, g_body_tilt_table, 0x08CDDD38u);
GT_GLOBAL(Object_08926488_1, g_extra_value_reset, 0x08CDDD50u);
GT_GLOBAL(float, g_frame_step, 0x08CDDD68u);
GT_TABLE(u32, table_flag_masks, 0x08CDDD6Cu);
GT_TABLE(u8, data_08CDDD9C, 0x08CDDD9Cu);
GT_TABLE(u8, data_08CDDDA4, 0x08CDDDA4u);
GT_GLOBAL(Object_0893641C_table, g_lookup_table_with_fallback, 0x08CDDDACu);
GT_TABLE(u32, table_mode_names, 0x08CDDE0Cu);
GT_TABLE(u8, data_mode_names_end, 0x08CDDE30u);
GT_GLOBAL(u32, g_expected_index, 0x08CDDE34u);
GT_TABLE(u8, data_database_name_table, 0x08CDDE38u);
GT_TABLE(u32, table_item_names, 0x08CDDE40u);
GT_TABLE(u8, data_page_items, 0x08CDDEF0u);
GT_GLOBAL(Object_0893AA4C, g_global_tables_block, 0x08CDDEF8u);
GT_TABLE(u8, table_ordered_bytes_start, 0x08CDDF03u);
GT_TABLE(u8, table_ordered_bytes_end, 0x08CDDF04u);
GT_TABLE(u8, table_ordered_bytes_start_2, 0x08CDDF2Du);
GT_TABLE(u8, table_ordered_bytes_end_2, 0x08CDDF2Fu);
GT_GLOBAL(u16, g_slide_rate_table, 0x08CDDF3Cu);
GT_TABLE(u8, data_default_speed_scale_table, 0x08CDDF48u);
GT_TABLE(u8, data_slide_speed_scale_table, 0x08CDDF9Cu);
GT_TABLE(u8, data_default_rpm_gain_table, 0x08CDDFCCu);

}  // namespace gt::game
