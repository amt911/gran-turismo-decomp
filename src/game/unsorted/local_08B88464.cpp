// Functions that share the helpers of this file.
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 static_guard(Game &game, u32 flag, u32 slot, u32 ctor) {
    GT_FRAME(0x10u);
    const u32 answer = slot;
    const s32 guard = s8_at(game, flag);
    if (guard == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, flag)) != 0u) {
            put(game, slot, ctor);
            cxa_guard_release(game, flag);
        }
    }
    return answer;
}

} // namespace

// func_08BAD4C8 with other constants:
GT_FUNCTION(0x08B88464u, func_08B88464, Word, (Game &game)) {
    return static_guard(game, &g_static_guard_flag_a, &g_static_guard_storage_a, methods_08CBBCD0);
}

GT_FUNCTION(0x08B8A2C0u, func_08B8A2C0, Word, (Game &game)) {
    return static_guard(game, &g_static_guard_flag_b, &g_static_guard_storage_b, methods_08CBE560);
}

GT_FUNCTION(0x08B8C324u, func_08B8C324, Word, (Game &game)) {
    return static_guard(game, &g_organizer_is_ready, &g_organizer_methods, methods_08CBE908);
}

GT_FUNCTION(0x08B8D9ECu, func_08B8D9EC, Word, (Game &game)) {
    return static_guard(game, table_replay_info_is_ready, table_replay_info_instance, methods_08CBEBD8);
}

GT_FUNCTION(0x08B93900u, func_08B93900, Word, (Game &game)) {
    return static_guard(game, &g_08D752D0, &g_08D752D8, methods_08CBF690);
}

GT_FUNCTION(0x08B95660u, func_08B95660, Word, (Game &game)) {
    return static_guard(game, &g_08D752F0, &g_08D752F8, methods_08CBF810);
}

GT_FUNCTION(0x08B964ECu, func_08B964EC, Word, (Game &game)) {
    return static_guard(game, &g_static_object_is_ready, &g_static_object_methods, methods_08CBF970);
}

GT_FUNCTION(0x08B9A8C0u, func_08B9A8C0, Word, (Game &game)) {
    return static_guard(game, &g_clear_header_holder_is_ready, &g_clear_header_holder_methods, methods_08CBFE28);
}

GT_FUNCTION(0x08B9ABF0u, func_08B9ABF0, Word, (Game &game)) {
    return static_guard(game, table_08D753F8, &g_static_instance_methods, methods_08CBFED8);
}

GT_FUNCTION(0x08BA4D50u, func_08BA4D50, Word, (Game &game)) {
    return static_guard(game, table_member_block_is_ready, table_member_block_instance, methods_08CC1378);
}

GT_FUNCTION(0x08BABB10u, func_08BABB10, Word, (Game &game)) {
    return static_guard(game, table_08D75EB8, &g_08D75EC0, methods_08CC1DA8);
}

GT_FUNCTION(0x08BABBD0u, func_08BABBD0, Word, (Game &game)) {
    return static_guard(game, data_singleton_guard, &g_condition_handle, methods_08CC1DD8);
}

GT_FUNCTION(0x08BABD8Cu, func_08BABD8C, Word, (Game &game)) {
    return static_guard(game, &g_08D75ED8, &g_08D75EE0, methods_08CC1F30);
}

GT_FUNCTION(0x08BABE5Cu, func_08BABE5C, Word, (Game &game)) {
    return static_guard(game, &g_record_is_ready, &g_record_object, methods_08CC1FF0);
}

GT_FUNCTION(0x08BAD4C8u, func_08BAD4C8, Word, (Game &game)) {
    return static_guard(game, table_held_objects_is_ready, &g_held_objects, methods_08CC2560);
}

GT_FUNCTION(0x08BADDD4u, func_08BADDD4, Word, (Game &game)) {
    return static_guard(game, table_release_resources_is_ready, table_release_resources_object, methods_08CC28B0);
}

GT_FUNCTION(0x08BAE140u, func_08BAE140, Word, (Game &game)) {
    return static_guard(game, &g_08D75F28, &g_car_parameter, methods_08CC2C00);
}

GT_FUNCTION(0x08BAE848u, func_08BAE848, Word, (Game &game)) {
    return static_guard(game, table_shared_instance_is_ready, table_shared_instance_object, methods_08CC2EA8);
}

GT_FUNCTION(0x08BB8508u, func_08BB8508, Word, (Game &game)) {
    return static_guard(game, &g_race_parameter_block_is_ready, &g_race_parameter_block, methods_08CC36F8);
}

GT_FUNCTION(0x08BB8624u, func_08BB8624, Word, (Game &game)) {
    return static_guard(game, &g_08D75FE8, &g_08D75FF0, methods_08CC3748);
}

GT_FUNCTION(0x08BB8BE4u, func_08BB8BE4, Word, (Game &game)) {
    return static_guard(game, &g_08D75FF8, &g_08D76000, methods_08CC3B00);
}

GT_FUNCTION(0x08BB9078u, func_08BB9078, Word, (Game &game)) {
    return static_guard(game, data_08D76008, data_guarded_target_handler, methods_08CC3B78);
}

GT_FUNCTION(0x08BB92DCu, func_08BB92DC, Word, (Game &game)) {
    return static_guard(game, data_guarded_object_guard, data_guarded_object_field, methods_08CC3C28);
}

GT_FUNCTION(0x08BBA388u, func_08BBA388, Word, (Game &game)) {
    return static_guard(game, table_08D76128, table_08D76130, methods_08CC3E20);
}

GT_FUNCTION(0x08BBA984u, func_08BBA984, Word, (Game &game)) {
    return static_guard(game, &g_owner_record_is_ready, &g_owner_record, methods_08CC4060);
}

GT_FUNCTION(0x08BBA9FCu, func_08BBA9FC, Word, (Game &game)) {
    return static_guard(game, &g_value_part_is_ready, &g_value_part, methods_08CC4090);
}

GT_FUNCTION(0x08BBB880u, func_08BBB880, Word, (Game &game)) {
    return static_guard(game, &g_08D76150, &g_08D76158, methods_08CC40E0);
}

GT_FUNCTION(0x08BBCFBCu, func_08BBCFBC, Word, (Game &game)) {
    return static_guard(game, &g_task_callback_is_ready, &g_task_callback_methods, methods_08CC43A0);
}

GT_FUNCTION(0x08BBD704u, func_08BBD704, Word, (Game &game)) {
    return static_guard(game, &g_task_record_is_ready, &g_task_start_methods, methods_08CC51E8);
}

GT_FUNCTION(0x08BCF75Cu, func_08BCF75C, Word, (Game &game)) {
    return static_guard(game, &g_08D76988, table_08D76990, methods_08CC5370);
}

GT_FUNCTION(0x08BDA3ECu, func_08BDA3EC, Word, (Game &game)) {
    return static_guard(game, &g_08D769D0, &g_08D769D8, methods_08CC5660);
}

GT_FUNCTION(0x08BDB0DCu, func_08BDB0DC, Word, (Game &game)) {
    return static_guard(game, data_screen_component_guard_2, table_screen_component_methods, methods_08CC56D8);
}

GT_FUNCTION(0x08BDB154u, func_08BDB154, Word, (Game &game)) {
    return static_guard(game, data_08D769E0, table_screen_component_shared_methods, methods_08CC5708);
}

GT_FUNCTION(0x08BDBD30u, func_08BDBD30, Word, (Game &game)) {
    return static_guard(game, table_object_pair_is_ready, &g_08D76A00, methods_08CC57C8);
}

GT_FUNCTION(0x08BDBE2Cu, func_08BDBE2C, Word, (Game &game)) {
    return static_guard(game, &g_08D76A08, &g_08D76A10, methods_08CC5810);
}

GT_FUNCTION(0x08BDFF18u, func_08BDFF18, Word, (Game &game)) {
    return static_guard(game, &g_input_object_is_ready, table_input_object_instance, methods_08CC6768);
}

GT_FUNCTION(0x08C190E4u, func_08C190E4, Word, (Game &game)) {
    return static_guard(game, &g_m_voucher_is_ready, &g_m_voucher_methods, methods_08CD0D58);
}

GT_FUNCTION(0x08C191B4u, func_08C191B4, Word, (Game &game)) {
    return static_guard(game, &g_usb_psp_is_ready, &g_usb_psp_comm_instance, methods_08CD0D88);
}

GT_FUNCTION(0x08C192B0u, func_08C192B0, Word, (Game &game)) {
    return static_guard(game, table_save_data_is_ready, &g_save_data_psp_instance, methods_08CD0DB8);
}

GT_FUNCTION(0x08C19440u, func_08C19440, Word, (Game &game)) {
    return static_guard(game, table_engine_sound_is_ready, table_engine_sound_object, methods_08CD0DE8);
}

GT_FUNCTION(0x08C1A8F0u, func_08C1A8F0, Word, (Game &game)) {
    return static_guard(game, &g_pdi_user_is_ready, table_pdi_network_user_id, methods_08CD1E00);
}

GT_FUNCTION(0x08C1B39Cu, func_08C1B39C, Word, (Game &game)) {
    return static_guard(game, &g_m_recorder_is_ready, &g_m_recorder_instance, methods_08CD1E30);
}

GT_FUNCTION(0x08C1B714u, func_08C1B714, Word, (Game &game)) {
    return static_guard(game, &g_m_gpb_is_ready, &g_m_gpb_methods, methods_08CD1E80);
}

GT_FUNCTION(0x08C3CB88u, func_08C3CB88, Word, (Game &game)) {
    return static_guard(game, &g_static_instance_is_ready, &g_08D771A0, methods_08CD6660);
}

GT_FUNCTION(0x08C3D510u, func_08C3D510, Word, (Game &game)) {
    return static_guard(game, &g_object_static_pair_is_ready, &g_object_static_pair_object, methods_08CD6940);
}

GT_FUNCTION(0x08C3D748u, func_08C3D748, Word, (Game &game)) {
    return static_guard(game, table_static_object_is_ready, table_object_with_static_instance, methods_08CD69E8);
}

GT_FUNCTION(0x08C3D898u, func_08C3D898, Word, (Game &game)) {
    return static_guard(game, data_static_pair_storage, data_08D77248, methods_08CD6A70);
}

GT_FUNCTION(0x08C3D9E8u, func_08C3D9E8, Word, (Game &game)) {
    return static_guard(game, data_dialog_state_storage, data_dialog_state_guard, methods_08CD6AF8);
}

GT_FUNCTION(0x08C3DC4Cu, func_08C3DC4C, Word, (Game &game)) {
    return static_guard(game, &g_voice_pool_object_is_ready, &g_voice_pool_object, methods_08CD6CF0);
}

GT_FUNCTION(0x08C3F108u, func_08C3F108, Word, (Game &game)) {
    return static_guard(game, &g_list_state_holder_is_ready, &g_list_state_holder, methods_08CD7018);
}

GT_FUNCTION(0x08C3F844u, func_08C3F844, Word, (Game &game)) {
    return static_guard(game, &g_08D77280, &g_08D77288, methods_08CD7138);
}

GT_FUNCTION(0x08C49BB0u, func_08C49BB0, Word, (Game &game)) {
    return static_guard(game, data_08D77330, data_08D77338, methods_08CD79B0);
}

GT_FUNCTION(0x08C4C62Cu, func_08C4C62C, Word, (Game &game)) {
    return static_guard(game, table_manager_registration_is_ready, table_manager_registration_instance, methods_08CD7B20);
}

} // namespace gt::game
