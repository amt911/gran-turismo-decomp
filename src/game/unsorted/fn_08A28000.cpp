// Functions from 08A28000 on, in address order.
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/modules.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A280D4u, MProductInformation_GetProductTimeCode, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 value = static_cast<u32>(get_lower_of_two_results(game));
    adhoc_new_integer_object(game, address_of(temporary), value);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

GT_FUNCTION(0x08A29530u, MSystemCondition_ExitGame, Word, (Game &game)) {
    return request_shutdown(game);
}

GT_FUNCTION(0x08A29538u, MSystemCondition_ExecGame, Word, (Game &game)) {
    return func_08B1AB54(game);
}

GT_FUNCTION(0x08A29A94u, MSystemConfiguration_isSDTV, Word, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    {
        u32 out = value;
        u32 slot = frame.at(0x0u);
        adhoc_new_integer_object(game, slot, 1u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A29AD8u, MSystemConfiguration_is4x3, Word, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    {
        u32 out = value;
        u32 slot = frame.at(0x0u);
        adhoc_new_integer_object(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A2A110u, mGameObjectManager_the_class, Word, (Game &game)) {
    return g_m_game_object_manager_class;
}

GT_FUNCTION(0x08A2A11Cu, mGameObjectManager_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_game_object_manager_class = result;
    return result;
}

GT_FUNCTION(0x08A2A140u, mGameObjectManager_forget_class, Word, (Game &game)) {
    g_m_game_object_manager_class = 0u;
    return ((data_gameobject_manager_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A2A14Cu, mGameObjectManager_holder_class, Word, (Game &game)) {
    return mGameObjectManager_the_class(game);
}

// mGameObjectManager_construct_2(this): SlotObject_construct(this), vtable 0x08CBBAB0, +0x14 = 0.
GT_FUNCTION(0x08A2A154u, mGameObjectManager_construct_2, Void, (Game &game, Ptr<mGameObjectManager> self)) {
    {
        GT_FRAME(0x10u);
        (void)SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mGameObjectManager;
    self->f14 = 0u;
}

GT_FUNCTION(0x08A2A188u, mGameObjectManager_construct, Void, (Game &game, Ptr<mGameObjectManager> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_mGameObjectManager;
    }
    self->f14 = 0u;
}

GT_FUNCTION(0x08A2A1BCu, mGameObjectManager_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_game_object_manager_class_record, text_08CABBBC, 0x18u, 0x08A2A11Cu, 0x08A2A5ECu, 0x08A2A140u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A2A218u, func_08A2A218, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A2A220u, func_08A2A220, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A2A228u, func_08A2A228, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A2A230u, func_08A2A230, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A2A2E4u, mGameObjectManager_holder_from, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mGameObjectManager_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A2A324u, mGameObjectManager_holder_from_2, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mGameObjectManager_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A2A420u, mGameObjectManager_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mGameObjectManager> object = allocate_memory(game, 0x18u, 0x4u);
    mGameObjectManager_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A2A470u, mGameObjectManager_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mGameObjectManager_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A2A4B0u, func_08A2A4B0, Word, (Game &game, Ptr<mGameObjectManager> self)) {
    self->method_table = methods_of_mGameObjectManager;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A2A4C0u, mGameObjectManager_destroy, Word, (Game &game, Ptr<mGameObjectManager> self)) {
    self->method_table = methods_of_mGameObjectManager;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A2A4D0u, mGameObjectManager_destroy_and_free, Void, (Game &game, Ptr<mGameObjectManager> self)) {
    self->method_table = methods_of_mGameObjectManager;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A2AA7Cu, MSystemUtility_finalizeNetworkConfigUtility, Void, (Game &)) {
}

GT_FUNCTION(0x08A2AAE0u, MSystemUtility_waitUntilScanFinish, Word, (Game &game)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    for (;;) {
        const u32 answer = g_adhoc_scan_state;
        result = answer;
        if (answer != 1u) break;
        sleep_microseconds(game, 0x3E8u);
        if ((result = query_exit_game_flag(game)) != 0u) break;
    }
    return result;
}

GT_FUNCTION(0x08A2AB38u, MSystemUtility_connectInfrastructure, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08ACC0EC, local_8, 8u);
    make_object_static_pair_3(game, address_of(local_8));
    const bool has_value = request_connect_infrastructure(game, pointer_cast<Object_08ACB910>(&local_8)) != 0u;
    const Ptr<u32> cell = has_value ? frame.at(0u) : frame.at(4u);
    if (has_value) wait_for_netconf_end(game, pointer_cast<Object_08A2AA84>(&local_8));   // a1 = 0 in the bnez delay slot
    adhoc_new_bool_object(game, cell, has_value ? 1u : 0u);
    if (out != cell) gt_core_holder_reset(game, out, *cell);
    gt_core_holder_destroy(game, cell);
    return shut_down_and_release_handle_2(game, &local_8);
}

GT_FUNCTION(0x08A2ABF0u, MSystemUtility_showStatusInfrastructure, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08ACC0EC, local_8, 8u);
    make_object_static_pair_3(game, address_of(local_8));
    const bool has_value = request_infrastructure_status(game, pointer_cast<Object_08ACB910>(&local_8)) != 0u;
    const Ptr<u32> cell = has_value ? frame.at(0u) : frame.at(4u);
    if (has_value) wait_for_netconf_end(game, pointer_cast<Object_08A2AA84>(&local_8));   // a1 = 0 in the bnez delay slot
    adhoc_new_bool_object(game, cell, has_value ? 1u : 0u);
    if (out != cell) gt_core_holder_reset(game, out, *cell);
    gt_core_holder_destroy(game, cell);
    return shut_down_and_release_handle_2(game, &local_8);
}

GT_FUNCTION(0x08A2ACA8u, MSystemUtility_reconnectInfrastructure, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08ACC0EC, local_8, 8u);
    make_object_static_pair_3(game, address_of(local_8));
    const bool has_value = request_reconnect_infrastructure(game, pointer_cast<Object_08ACB910>(&local_8)) != 0u;
    const Ptr<u32> cell = has_value ? frame.at(0u) : frame.at(4u);
    if (has_value) wait_for_netconf_end(game, pointer_cast<Object_08A2AA84>(&local_8));   // a1 = 0 in the bnez delay slot
    adhoc_new_bool_object(game, cell, has_value ? 1u : 0u);
    if (out != cell) gt_core_holder_reset(game, out, *cell);
    gt_core_holder_destroy(game, cell);
    return shut_down_and_release_handle_2(game, &local_8);
}

GT_FUNCTION(0x08A2AD60u, MSystemUtility_disconnectInfrastructure, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = Class_08CDA730_switch_network_mode(game, &g_network_manager, 0u);
    adhoc_new_bool_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

// 0x08A2ADB4 (a0 = this, a1 = a mode, a2 = a holder): 0x08ACC220(&state) sets the state up. With mode 1 and a holder
// holding an object, the object's +0xC virtual writes a stack temporary, 0x08ACBEB0(&state, temporary) answers, and the
// temporary is released. Any other case answers 0x08ACBEB0(&state, 0). A zero answer converts to the stack holder at sp +
// 8 (0x08A97A6C with 0) and a nonzero one takes 0x08A2AA84(&state) and the holder at sp + 4 (0x08A97A6C with 1); the
// chosen holder is handed to this (0x08A5BAD8) and released, and 0x08ACC0F4(&state) ends the call.
GT_FUNCTION(0x08A2ADB4u, MSystemUtility_connectAdHoc, Word, (Game &game, u32 self, u32 mode, Ptr<Object_08A2ADB4_2> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_08ACC0EC, state, 0x10u);
    make_object_static_pair_3(game, address_of(state));
    u32 answer;
    if (mode == 1u && holder->f0 != 0u) {
        const u32 object = holder->f0;
        call_virtual(game, object, 0xCu, {address_of(local_C), object});
        answer = connect_adhoc(game, pointer_cast<Object_08ACB910>(&state), local_C);
        // The temporary's release, with the original's signed `bgtz` on the reference count.
        constexpr u32 kEmpty = &g_empty_string_sentinel;
        const u32 text = local_C;
        const u32 representation = text - 0xCu;
        if (representation != kEmpty) {
            const u32 count = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(count) <= 0) String_free_block(game, representation);
        }
    } else {
        answer = connect_adhoc(game, pointer_cast<Object_08ACB910>(&state), 0u);
    }
    const Ptr<u32> chosen = answer != 0u ? frame.at(0x4u) : frame.at(0x8u);
    if (answer != 0u) {
        wait_for_netconf_end(game, pointer_cast<Object_08A2AA84>(&state));
        adhoc_new_bool_object(game, chosen, 1u);
    } else {
        adhoc_new_bool_object(game, chosen, 0u);
    }
    // a1 is loaded in the branch's delay slot, so it holds the holder's word even when the hand-over is skipped.
    const Ptr<Object_0881B068> held = *chosen;
    if (self != chosen) gt_core_holder_reset(game, self, held);
    gt_core_holder_destroy(game, chosen);
    return shut_down_and_release_handle_2(game, &state);
}

// MSystemUtility_connectAdHoc with other constants:
GT_FUNCTION(0x08A2AEDCu, MSystemUtility_createAdHoc, Word, (Game &game, u32 self, u32 mode, Ptr<Object_08A2AEDC_2> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_08ACC0EC, state, 0x10u);
    make_object_static_pair_3(game, address_of(state));
    u32 answer;
    if (mode == 1u && holder->f0 != 0u) {
        const u32 object = holder->f0;
        call_virtual(game, object, 0xCu, {address_of(local_C), object});
        answer = create_adhoc(game, pointer_cast<Object_08ACB910>(&state), local_C);
        // The temporary's release, with the original's signed `bgtz` on the reference count.
        constexpr u32 kEmpty = &g_empty_string_sentinel;
        const u32 text = local_C;
        const u32 representation = text - 0xCu;
        if (representation != kEmpty) {
            const u32 count = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(count) <= 0) String_free_block(game, representation);
        }
    } else {
        answer = create_adhoc(game, pointer_cast<Object_08ACB910>(&state), 0u);
    }
    const Ptr<u32> chosen = answer != 0u ? frame.at(0x4u) : frame.at(0x8u);
    if (answer != 0u) {
        wait_for_netconf_end(game, pointer_cast<Object_08A2AA84>(&state));
        adhoc_new_bool_object(game, chosen, 1u);
    } else {
        adhoc_new_bool_object(game, chosen, 0u);
    }
    // a1 is loaded in the branch's delay slot, so it holds the holder's word even when the hand-over is skipped.
    const Ptr<Object_0881B068> held = *chosen;
    if (self != chosen) gt_core_holder_reset(game, self, held);
    gt_core_holder_destroy(game, chosen);
    return shut_down_and_release_handle_2(game, &state);
}

// Starts loading the resource named by a script value and waits for it with a timeout; the result string says what happened.
// `result` receives the result string, `count` is the number of script values at `values`.
GT_FUNCTION(0x08A2B004u, MSystemUtility_joinAdHoc, Word, (Game &game, u32 result, u32 count, Ptr<Object_08A2B004_2> values)) {
    const s32 wanted = static_cast<s32>(count);
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(Object_08ACC0EC, state, 0x30u);
    make_object_static_pair_3(game, address_of(state));
    // Writes a result code into `result` through a temporary string at `offset`.
    const auto answer = [&](u32 offset, u32 code) {
        const u32 temporary = frame.at(offset);
        adhoc_new_bool_object(game, temporary, code);
        if (result != temporary) gt_core_holder_reset(game, result, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    };
    // Drops the reference of the string held at `offset`.
    const auto release = [&](u32 offset) {
        const u32 chars = word(game, frame.at(offset));
        const u32 header = chars - 0xCu;
        if (header != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, chars - 0x4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
    };

    u32 started = 0u;
    u32 value = 0u;
    if (wanted > 0) value = values->f0;
    if (value == 0u) {
        started = request_join_adhoc(game, pointer_cast<Object_08ACB910>(&state), 0u, 0u);
    } else {
        const u32 first_class = hString_the_class(game);
        if (gt_game_isInstanceOf(game, value, first_class) != 0u) {
            u32 option = 0u;
            if (wanted == 2) {
                const u32 second = values->f4;
                if (second == 0u) gt_core_null_object_check(game);
                option = call_virtual(game, second, 0x4Cu, {second}).v0;
            }
            value = values->f0;
            if (value == 0u) gt_core_null_object_check(game);
            call_virtual(game, value, 0xCu, {address_of(local_24), value});
            started = request_join_adhoc(game, pointer_cast<Object_08ACB910>(&state), local_24, option);
            release(0x24u);
        } else {
            value = values->f0;
            if (value == 0u) gt_core_null_object_check(game);
            const u32 second_class = hMap_the_class(game);
            if (gt_game_isInstanceOf(game, value, second_class) == 0u) {
                answer(0xCu, 0u);
                return shut_down_and_release_handle_2(game, &state);
            }
            func_08A6BA34(game, address_of(local_24), values);
            Ptr<Object_08A2B004_slot> slot = get_or_insert_value_by_text(game, &local_24, text_08CAC004);
            u32 object = slot->f0;
            if (object == 0u) gt_core_null_object_check(game);
            const u32 port = call_virtual(game, object, 0x3Cu, {object}).v0;
            put(game, frame.at(0x38u), port);
            slot = get_or_insert_value_by_text(game, &local_24, text_08CAC00C);
            object = slot->f0;
            if (object == 0u) gt_core_null_object_check(game);
            call_virtual(game, object, 0xCu, {address_of(local_28), object});
            libc_strncpy(game, frame.at(0x3Cu), local_28, 0x8u);
            slot = get_or_insert_value_by_text(game, &local_24, text_08CAC018);
            hByteData_holder_from(game, &local_2C, slot);
            object = local_2C;
            if (object == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08A2B004_address> address = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
            put(game, frame.at(0x44u), unaligned_word(game, address));
            put8(game, frame.at(0x48u), address->f4);
            put8(game, frame.at(0x49u), address->f5);

            u64 timeout = 0x989680u;
            if (wanted == 2) {
                const u32 second = values->f4;
                if (second == 0u) gt_core_null_object_check(game);
                const u32 seconds = call_virtual(game, second, 0x3Cu, {second}).v0;
                if (seconds != 0u)
                    timeout = static_cast<u64>(static_cast<s64>(static_cast<s32>(seconds)) * 1000000);
            }
            const auto now = [&]() -> u64 { return func_08B2E05C(game); };
            u64 start = now();
            const auto expired = [&]() { return static_cast<s64>(timeout) < static_cast<s64>(now() - start); };

            bool cancelled = false;
            while (g_adhoc_scan_state == 1u) {
                sleep_microseconds(game, 1000u);
                if (query_exit_game_flag(game) != 0u) {
                    cancelled = true;
                    break;
                }
                if (expired()) break;
            }
            if (!cancelled) {
                if (join_adhoc_network(game, pointer_cast<Object_08B3209C>(&g_network_manager), frame.at(0x38u)) == 0u) {
                    answer(0x20u, 0u);
                } else {
                    start = now();
                    for (;;) {
                        if (get_adhoc_state(game) == 1u || g_08D69178 != 0u) {
                            if (get_adhoc_state(game) != 1u) answer(0x14u, 0u);
                            else answer(0x10u, 1u);
                            break;
                        }
                        sleep_microseconds(game, 1000u);
                        if (query_exit_game_flag(game) != 0u) {
                            answer(0x1Cu, 0u);
                            break;
                        }
                        if (expired()) {
                            answer(0x18u, 0u);
                            break;
                        }
                    }
                }
            }
            gt_core_holder_destroy(game, &local_2C);
            release(0x28u);
            gt_core_holder_destroy(game, &local_24);
            return shut_down_and_release_handle_2(game, &state);
        }
    }
    if (started == 0u) {
        answer(0x8u, 0u);
    } else {
        wait_for_netconf_end(game, pointer_cast<Object_08A2AA84>(&state));
        answer(0x4u, 1u);
    }
    return shut_down_and_release_handle_2(game, &state);
}

// 0x08A2B650 (a0 = the caller's hidden return slot): the object state test inverted (`xori 1`) and reduced to
// "not zero" (`sltiu 1`), which 0x08A97A6C puts in the temporary; the slot copies it unless it is this frame, and the
// temporary is destroyed.
GT_FUNCTION(0x08A2B650u, MSystemUtility_isAdHocConnected, Word, (Game &game, u32 slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    const u32 state = get_adhoc_state(game) ^ 1u;
    adhoc_new_bool_object(game, address_of(sp), state < 1u ? 1u : 0u);
    if (slot != address_of(sp)) gt_core_holder_reset(game, slot, sp);
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x08A2B6A4u, MSystemUtility_scanAdHocRequest, Word, (Game &game, u32 slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    const u32 value = request_adhoc_scan(game, pointer_cast<Object_08B325E0>(&g_network_manager));
    adhoc_new_bool_object(game, address_of(sp), value);
    if (slot != address_of(sp)) gt_core_holder_reset(game, slot, sp);
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x08A2B8D8u, MSystemUtility_allocateAdHocThreadStack, Word, (Game &game, u32 slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    const u32 value = Class_08CDA730_ensure_adhoc_stack_allocated(game, &g_network_manager);
    adhoc_new_bool_object(game, address_of(sp), value);
    if (slot != address_of(sp)) gt_core_holder_reset(game, slot, sp);
    return gt_core_holder_destroy(game, &sp);
}

// --- a record parser with a variable-length stack array ---
//
// a0 = the caller's holder. A temporary object (0x08A98A70) and a 0x290-byte text buffer are made; 0x08B31FAC
// fills the buffer and answers how many records it holds. Each record is 0x14 bytes of the buffer and one word of
// a stack array whose size the count picks (the original's `subu $sp`): the three 0x08A6BBE8 call sites take the
// record's string, its second string and its third field, each moved into the object the call answers unless that
// is the frame slot itself, and 0x08B8A03C stores the record into the object's list at +0x14. The array and the
// temporary are released at the end. v0 is the last release's.
GT_FUNCTION(0x08A2BA74u, build_scan_result_list, Word, (Game &game, u32 holder)) {
    GT_FRAME(0x70u);
    const u32 fp = frame.at(0u);
    const Ptr<u32> object_slot = fp + 0x18u;
    put(game, fp + 0x24u, holder);
    hArray_new_object(game, object_slot);
    Frame text_frame(game, 0x290u);
    const u32 text = text_frame.at(0u);
    const s32 count = static_cast<s32>(get_adhoc_scan_results(game, pointer_cast<Object_08B31FAC>(&g_network_manager), text, 0x20u));
    if (count > 0) {
        const u32 offsets = static_cast<u32>(count - 1) * 4u;
        put(game, fp + 0x20u, offsets);
        Frame array_frame(game, (offsets + 0x22u) & ~15u);
        const u32 array = array_frame.at(0u);
        put(game, fp + 0x2Cu, array);
        for (s32 made = 0; made != count; ++made) (void)func_08A6BA44(game, array + 4u * static_cast<u32>(made));
        for (s32 index = 0; index != count; ++index) {
            const Ptr<Object_08A2BA74_record> record = text + 0x14u * static_cast<u32>(index);
            const u32 element = array + 4u * static_cast<u32>(index);
            u32 moved_to = get_or_insert_value_by_text(game, element, text_08CAC004);
            adhoc_new_integer_object(game, fp + 0x14u, record->f0);
            if (moved_to != fp + 0x14u) (void)gt_core_holder_reset(game, moved_to, word(game, fp + 0x14u));
            gt_core_holder_destroy(game, fp + 0x14u);
            moved_to = get_or_insert_value_by_text(game, element, text_08CAC00C);
            String_from_text(game, fp + 0x0Cu, record + 4u, fp + 1u);
            StringObject_make(game, fp + 0x10u, fp + 0x0Cu);
            if (moved_to != fp + 0x10u) (void)gt_core_holder_reset(game, moved_to, word(game, fp + 0x10u));
            gt_core_holder_destroy(game, fp + 0x10u);
            const u32 characters = word(game, fp + 0x0Cu);
            if (characters - 0x0Cu != &g_empty_string_sentinel) {  // the shared empty string is not released
                const s32 shared = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
                if (shared <= 0) (void)String_free_block(game, characters - 0x0Cu);
            }
            moved_to = get_or_insert_value_by_text(game, element, text_08CAC018);
            make_holder_from_source(game, fp + 0x8u, address_of(record->fC), 6u, 0x10u);
            if (moved_to != fp + 0x8u) (void)gt_core_holder_reset(game, moved_to, word(game, fp + 0x8u));
            gt_core_holder_destroy(game, fp + 0x8u);
            const Ptr<Object_0881B068> object = *object_slot;
            if (object == 0u) (void)gt_core_null_object_check(game);
            const Ptr<Object_08B8A03C> list = address_of(object->interface_objects[1u]);
            Holder_copy_3(game, fp + 0x4u, element);
            const Ptr<Object_08B859C4_1> first = list->end;
            if (first == list->capacity) {
                insert_into_holder_vector(game, list, object->interface_objects[1u].end, fp + 0x4u);
            } else if (first == 0u) {
                list->end = 4u;
            } else {
                Holder_copy_3(game, first, fp + 0x4u);
                list->end = list->end + 4u;
            }
            gt_core_holder_destroy(game, fp + 0x4u);
        }
        if (word(game, fp + 0x24u) != object_slot)
            gt_core_holder_reset(game, word(game, fp + 0x24u), *object_slot);
        // The array's elements are released from the last one down to the first.
        for (u32 element = array + offsets;; element -= 4u) {
            gt_core_holder_destroy(game, element);
            if (element == array) break;
        }
    } else if (word(game, fp + 0x24u) != object_slot) {
        gt_core_holder_reset(game, word(game, fp + 0x24u), *object_slot);
    }
    return gt_core_holder_destroy(game, object_slot);
}

GT_FUNCTION(0x08A2BD50u, MSystemUtility_getAdHocScanResult, Word, (Game &game, u32 holder)) {
    return build_scan_result_list(game, holder);
}

GT_FUNCTION(0x08A2BD58u, MSystemUtility_scanAdHoc, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    // Waits while the global state is 1 and, when it becomes 2, finishes the request for a0.
    {
        GT_FRAME(0x10u);
        if ((result = request_adhoc_scan(game, pointer_cast<Object_08B325E0>(&g_network_manager))) == 0u) return result;
        u32 state = g_adhoc_scan_state;
        while (state == 1u) {
            sleep_microseconds(game, 1000u);
            if ((result = query_exit_game_flag(game)) != 0u) return result;
            state = g_adhoc_scan_state;
        }
        if (state != 2u) return 2u;
    }
    return build_scan_result_list(game, self);
}

// Lists up to 0x40 ids of wait records (platform::get_module_id_list), builds a name string for each in an alloca'd array, looks up each record (platform::query_module_info)
// and adds its fields as (key, integer object) entries to a list in a new object; stores that object's holder into `self` on success.
GT_FUNCTION(0x08A2BDF0u, MSystemUtility_getLoadedModuleList, Void, (Game &game, u32 self)) {
    GT_FRAME(0x120u);
    const SavedAndReloaded saved(game, frame, {{30u, 0x110u}, {21u, 0x104u}, {31u, 0x114u}, {23u, 0x10Cu}, {22u, 0x108u}, {20u, 0x100u},
                       {19u, 0xFCu}, {18u, 0xF8u}, {17u, 0xF4u}, {16u, 0xF0u}});
    VariableFrame below(game, 0u);  // where the alloca'd names go
    const u32 base = frame.at(0u);  // the fixed frame, which stays put when the alloca lowers sp
    const auto local = [base](u32 offset) { return base + offset; };
    VisibleRegisters visible(game);
    visible.set(8u, local(0u));
    visible.set(5u, self);
    const Ptr<u32> holder = local(0x2Cu);
    put(game, local(0xD4u), local(0u));
    hArray_new_object(game, holder);
    if (self != holder) gt_core_holder_reset(game, self, *holder);

    const Ptr<u32> ids = local(0x30u);
    visible.set(4u, ids);
    const s32 listed = platform::get_module_id_list(game, ids, 0x40u, local(0x28u));
    u32 count = word(game, local(0x28u));
    visible.set(2u, count);
    if (listed >= 0) {
        const u32 names_bytes = (count - 1u) * 4u;
        put(game, local(0xD8u), names_bytes);
        const Ptr<u32> names = below.alloca_bytes(names_bytes, 0x22u, 4u);
        visible.set(3u, names);
        if (count != 0u) {
            u32 name = names;
            u32 built = 0u;
            do {
                visible.set(0u, name);
                visible.set(1u, ++built);
                func_08A6BA44(game, name);
                name += 4u;
                visible.set(0u, name);
            } while (count != built);
            count = word(game, local(0x28u));
            visible.set(2u, count);
        }

        bool failed = false;
        if (signed_of(count) > 0) {
            Ptr<u32> id = ids;
            u32 name = names;
            visible.set(2u, id);
            put(game, local(0xD0u), 0u);
            visible.set(6u, local(0xCu));
            visible.set(7u, local(0x8u));
            visible.set(4u, local(0x4u));
            visible.set(1u, name);
            while (true) {
                put(game, local(0x70u), 0x60u);
                if (platform::query_module_info(game, *id, local(0x70u)) < 0) {
                    failed = true;
                    break;
                }
                // Stores the integer object made from `value` (made in the frame slot `slot`) into the holder `field`.
                const auto assign = [&](u32 field, u32 slot, u32 value) {
                    visible.set(0u, field);
                    adhoc_new_integer_object(game, local(slot), value);
                    if (field != local(slot)) gt_core_holder_reset(game, field, word(game, local(slot)));
                    gt_core_holder_destroy(game, local(slot));
                };
                const u32 id_field = get_or_insert_value_by_text(game, name, text_08CAC04C);
                assign(id_field, 0x24u, *id);
                const u32 status_field = get_or_insert_value_by_text(game, name, text_08CAC050);
                assign(status_field, 0x20u, static_cast<u32>(s8_at(game, local(0x74u))));
                const u32 field_58 = get_or_insert_value_by_text(game, name, text_08CAC058);
                assign(field_58, 0x1Cu, word(game, local(0x78u)));
                const u32 field_60 = get_or_insert_value_by_text(game, name, text_08CAC060);
                assign(field_60, 0x18u, word(game, local(0x7Cu)));
                const u32 field_68 = get_or_insert_value_by_text(game, name, text_08CAC068);
                assign(field_68, 0x14u, word(game, local(0x88u)));
                const u32 field_70 = get_or_insert_value_by_text(game, name, text_08CAC070);
                assign(field_70, 0x10u, word(game, local(0x8Cu)));
                const u32 field_78 = get_or_insert_value_by_text(game, name, text_08CAC078);
                assign(field_78, 0xCu, word(game, local(0xA4u)));
                const u32 field_80 = get_or_insert_value_by_text(game, name, text_08CAC080);
                assign(field_80, 0x8u, word(game, local(0xA8u)));
                const u32 field_88 = get_or_insert_value_by_text(game, name, text_08CAC088);
                assign(field_88, 0x4u, word(game, local(0xACu)));

                u32 list = *holder;
                visible.set(0u, list);
                if (list == 0u) gt_core_null_object_check(game);
                list += 0x14u;
                visible.set(0u, list);
                Holder_copy_3(game, local(0u), name);
                const Ptr<Object_08B859C4_1> end = word(game, list + 4u);
                if (end == word(game, list + 8u)) {
                    insert_into_holder_vector(game, list, end, local(0u));
                } else if (end != 0u) {
                    Holder_copy_3(game, end, local(0u));
                    put(game, list + 4u, word(game, list + 4u) + 4u);
                } else {
                    put(game, list + 4u, 4u);
                }
                gt_core_holder_destroy(game, local(0u));
                const u32 index = word(game, local(0xD0u)) + 1u;
                const u32 total = word(game, local(0x28u));
                name += 4u;
                visible.set(1u, name);
                put(game, local(0xD0u), index);
                ++id;
                visible.set(2u, id);
                if (!(signed_of(index) < signed_of(total))) break;
            }
        }

        if (!failed && self != holder) gt_core_holder_reset(game, self, *holder);
        const Ptr<u32> past = names + word(game, local(0xD8u)) + 4u;
        for (u32 name = past; name != names;) {
            name -= 4u;
            visible.set(0u, name);
            gt_core_holder_destroy(game, name);
        }
    }
    gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
