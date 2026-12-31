// Functions from 08A1C000 on, in address order.
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A1C020u, mVoucher_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mVoucher_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A1C0B0u, mUsbPspCommPSP_the_class, Word, (Game &game)) {
    return g_m_usb_psp_comm_psp_class;
}

GT_FUNCTION(0x08A1C0BCu, mUsbPspCommPSP_holder_class, Word, (Game &game)) {
    return mUsbPspCommPSP_the_class(game);
}

GT_FUNCTION(0x08A1C0C4u, mUsbPspCommPSP_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_usb_psp_comm_psp_class = result;
    return result;
}

GT_FUNCTION(0x08A1C0E8u, mUsbPspCommPSP_forget_class, Word, (Game &game)) {
    g_m_usb_psp_comm_psp_class = 0u;
    return ((data_psp_comm_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A1C0F4u, func_08A1C0F4, Word, (Game &game, Ptr<Object_08A1C0F4> self)) {
    return self->f14;
}

// 0x08B14708: 0x08B144F0(a0) with the caller's own a0; v0 = its result.
// 0x08930844: 0x089306DC(1, 0); v0 = its result.
// 0x08A1C0FC: 0x08B2D584(), then v0 = 0.
GT_FUNCTION(0x08A1C0FCu, end_usb_export, Word, (Game &game)) {
    GT_FRAME(0x10u);
    shut_down_usb_transfer(game);
    return 0u;
}

GT_FUNCTION(0x08A1C184u, mUsbPspCommPSP_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_usb_psp_comm_psp_class_record, text_08CAA1E8, 0x1Cu, 0x08A1C0C4u, 0x08A1C6F8u, 0x08A1C0E8u);
    }
    return 0xFFFFu;
}

// 0x08A1C1E0: drops the first argument and passes the other three to 0x08B2D61C. Nothing is read or written.
GT_FUNCTION(0x08A1C1E0u, func_08A1C1E0, Word, (Game &game, u32, Ptr<u8> name, u32 field_54, u32 field_50)) {
    return start_usb_module(game, name, field_54, field_50);
}

GT_FUNCTION(0x08A1C1F0u, func_08A1C1F0, Word, (Game &game, Ptr<Object_08A1C1F0> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A1C264u, mUsbPspCommPSP_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A1C264_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = mUsbPspCommPSP_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A1C310u, func_08A1C310, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A1C318u, func_08A1C318, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A1C320u, func_08A1C320, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A1C328u, func_08A1C328, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A1C330u, mUsbPspCommPSP_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mUsbPspCommPSP_take_or_empty(game, out, source);
}

// ---- the `as class` casts ----
// (a0 = the output holder, a1 = the source holder.)
GT_FUNCTION(0x08A1C370u, mUsbPspCommPSP_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    constexpr u32 kEmptyHolder = &g_empty_holder;
    GT_FRAME(0x10u);
    Holder_copy(game, out, kEmptyHolder);
    frame.close();
    mUsbPspCommPSP_take_or_empty(game, out, source);
}

// 0x08A1C3B0: 0x08A1C370(scope), 0x08A1C0F4(scope) -> 0x08A1C0FC.
GT_FUNCTION(0x08A1C3B0u, MUsbPspCommPSP_endUSBExportData, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mUsbPspCommPSP_holder_from_2(game, &local_0, source);
    const Ptr<Object_08A1C0F4> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    func_08A1C0F4(game, object);
    gt_core_holder_destroy(game, &local_0);
    return end_usb_export(game);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08A1C408 (a0 = the destination value object): build the value object at sp+4 through 0x08A1C370, report a null
// word through 0x08A5BB7C(0x08CAA224), unwrap it with 0x08A1C0F4, destroy the temporary, turn the result into text
// with 0x08A1C11C, build the message at sp through 0x08A85B1C(sp, text), assign it to a0 and destroy sp.
// v0 = the last destroy's. Branches: the null holder (the report), and a0 == sp (the assignment is skipped).
GT_FUNCTION(0x08A1C408u, mUsbPspCommPSP_syncUSB, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(4u);
    mUsbPspCommPSP_holder_from_2(game, temporary, source);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_08A1C0F4(game, value);
    gt_core_holder_destroy(game, temporary);
    const u32 text = get_usb_state_code(game);
    adhoc_new_integer_object(game, frame.at(0u), text);
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// Destroy an object with a listener (28 instructions): this[0] = vtable; when this[6] (the listener) is set its virtual slot 0 runs with (listener,
// this[5]) and both fields are cleared (this[6] first); then SlotObject_destroy(this) and the free tail call (this, 0x1C, 4). v0 / v1 / f0 are SlotObject_destroy's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null listener (the `beqz` lands on the call of SlotObject_destroy, skipping the
// virtual call and both stores; its delay slot only sets a0). The compared cases all have a listener.
GT_FUNCTION(0x08A1C55Cu, mUsbPspCommPSP_destroy_and_free, Void, (Game &game, Ptr<mUsbPspCommPSP> self)) {
    self->method_table = methods_of_mUsbPspCommPSP;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C1919C> listener = self->listener;
        if (listener != 0u) {
            const u32 function = listener->method_table->f0;
            call_pointer(game, function, {listener, self->f14});
            self->listener = 0u;
            self->f14 = 0u;
        }
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// Mode 2: builds a text from the arguments through an object's methods; otherwise a default one.
GT_FUNCTION(0x08A1C704u, MUsbPspCommPSP_beginUSBExportData, Void, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_08A1C704_3> args)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (mode != 2u) {
        adhoc_new_integer_object(game, address_of(local_4), 1u);
        if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
        gt_core_holder_destroy(game, &local_4);
        return;
    }
    mUsbPspCommPSP_holder_from_2(game, &local_C, source);
    const Ptr<Object_08A1C0F4> owner = local_C;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 found = func_08A1C0F4(game, owner);
    gt_core_holder_destroy(game, &local_C);
    u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, Ptr<Object_08A1C704_object>(object)->f0->fC, {frame.at(0x10u), object});
    object = args->f4;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = call_pointer(game, Ptr<Object_08A1C704_object_v2>(object)->f0->fDC, {object, 0u}).v0;
    object = args->f4;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 second = call_pointer(game, Ptr<Object_08A1C704_object_v2>(object)->f0->fD8, {object}).v0;
    const u32 made = func_08A1C1E0(game, found, word(game, frame.at(0x10u)), first, second);
    adhoc_new_integer_object(game, address_of(local_8), made);
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 data = word(game, frame.at(0x10u));
    if (data - 0xCu != &g_empty_string_sentinel) {
        if (s32(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, data - 0xCu);
    }
}

// Setup of the object at self: vtable, a sub-object from operator_new(1) at +0x14, and a one-time registration of a
// vtable at 0x08D77120 that is written (and cxa_guard_release called) only while the flag byte at 0x08D77118 is zero.
GT_FUNCTION(0x08A1C8A8u, mUsbPspCommPSP_construct_2, Word, (Game &game, Ptr<mUsbPspCommPSP> self)) {
    constexpr u32 kHi0x08D7 = 0x08D70000u;
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mUsbPspCommPSP;
    const u32 sub = static_cast<u32>(operator_new(game, 1u));
    self->f14 = sub;
    const u32 flag = static_cast<u32>(g_usb_psp_is_ready);
    const Ptr<Object_08C1919C> slot = &g_usb_psp_comm_instance;
    u32 result = kHi0x08D7;
    if (flag == 0u) {
        const u32 registered = static_cast<u32>(cxa_guard_acquire(game, &g_usb_psp_is_ready)); result = registered;
        if (registered != 0u) {
            slot->method_table = pointer_cast<Object_08C1919C_0>(methods_08CD0D88);
            result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_usb_psp_is_ready)));
        }
    }
    self->listener = slot;
    return result;
}

GT_FUNCTION(0x08A1C9F0u, mUsbPspCommPSP_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mUsbPspCommPSP> object = allocate_memory(game, 0x1Cu, 0x4u);
    mUsbPspCommPSP_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A1CA40u, mUsbPspCommPSP_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local, 0u);
    (void)mUsbPspCommPSP_new_object(game, &local);
    if (out != address_of(local)) (void)gt_core_holder_reset(game, out, local);
    return gt_core_holder_destroy(game, &local);
}

GT_FUNCTION(0x08A1CAD0u, mSaveDataUtilPSP_the_class, Word, (Game &game)) {
    return g_m_save_data_util_psp_class;
}

GT_FUNCTION(0x08A1CADCu, mSaveDataUtilPSP_holder_class, Word, (Game &game)) {
    return mSaveDataUtilPSP_the_class(game);
}

GT_FUNCTION(0x08A1CAE4u, mSaveDataUtilPSP_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_save_data_util_psp_class = result;
    return result;
}

GT_FUNCTION(0x08A1CB08u, mSaveDataUtilPSP_forget_class, Word, (Game &game)) {
    g_m_save_data_util_psp_class = 0u;
    return ((data_save_util_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A1CB14u, func_08A1CB14, Word, (Game &game, Ptr<Object_08A1CB14> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A1CD60u, mSaveDataUtilPSP_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_save_data_util_psp_class_record, text_08CAA2EC, 0x1Cu, 0x08A1CAE4u, 0x08A1D904u, 0x08A1CB08u);
    }
    return 0xFFFFu;
}

// 0x08A1D398 (a0 = object, a1/a3 = words, a2 = record): call 0x08A1CDBC on a0+8, store a1 at +0x38, copy the record's
// two strings into +0x44 / +0x54, store a3 at +0x68, then run the 0x08ACB1BC loop and tail-call 0x08A1CB1C.
GT_FUNCTION(0x08A1D398u, run_named_request, Word, (Game &game, Ptr<Object_08A1CB1C> self, u32 first, Ptr<Object_08A1D398_2> record, Ptr<Object_08A1CECC_3> last)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A1CDBC> block = address_of(self->request);
    fill_info_block(game, block);
    block->f30 = first;  // sw in the beqz's delay slot: stored on both paths
    if (record != 0u) {
        libc_strncpy(game, address_of(self->request.f3C), record->f0, 0xDu);
        libc_strncpy(game, address_of(self->request.f4C), record->f4, 0x14u);
    }
    block->f60 = last;
    func_08ACB5B4(game, self, address_of(self->request));
    while (func_08ACB1BC(game, self) != 0u) {
    }
    frame.close();
    return get_status_code(game, self);
}

GT_FUNCTION(0x08A1D438u, func_08A1D438, Word, (Game &game, Ptr<Object_08A1D438> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A1D440u, func_08A1D440, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A1D448u, func_08A1D448, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A1D450u, func_08A1D450, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A1D458u, func_08A1D458, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A1D460u, mSaveDataUtilPSP_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A1D460_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mSaveDataUtilPSP_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A1D50Cu, mSaveDataUtilPSP_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mSaveDataUtilPSP_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A1D54Cu, mSaveDataUtilPSP_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mSaveDataUtilPSP_take_or_empty(game, self, argument_value);
}

// Inserts selector 0x8u in front of the four arguments.
GT_FUNCTION(0x08A1E03Cu, MSaveDataUtilPSP_getNeedSizeKB, Void, (Game &game, u32 first, u32 second, u32 third, Ptr<Object_08A1D910_4> fourth)) {
    run_save_request(game, 0x8u, first, second, third, fourth);
}

// MSaveDataUtilPSP_getNeedSizeKB with other constants:
GT_FUNCTION(0x08A1E05Cu, MSaveDataUtilPSP_fixedSave, Void, (Game &game, u32 first, u32 second, u32 third, Ptr<Object_08A1D910_4> fourth)) {
    run_save_request(game, 0x3u, first, second, third, fourth);
}

GT_FUNCTION(0x08A1E07Cu, MSaveDataUtilPSP_listSave, Void, (Game &game, u32 first, u32 second, u32 third, Ptr<Object_08A1D910_4> fourth)) {
    run_save_request(game, 0x5u, first, second, third, fourth);
}

GT_FUNCTION(0x08A1E09Cu, MSaveDataUtilPSP_autoSave, Void, (Game &game, u32 first, u32 second, u32 third, Ptr<Object_08A1D910_4> fourth)) {
    run_save_request(game, 0x1u, first, second, third, fourth);
}

GT_FUNCTION(0x08A1E3D0u, MSaveDataUtilPSP_fixedDelete, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    return run_delete_request(game, 0xAu, first, second, third, fourth);
}

GT_FUNCTION(0x08A1E3F0u, MSaveDataUtilPSP_listAllDelete, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    return run_delete_request(game, 0x7u, first, second, third, fourth);
}

GT_FUNCTION(0x08A1E410u, MSaveDataUtilPSP_listDelete, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    return run_delete_request(game, 0x6u, first, second, third, fourth);
}

GT_FUNCTION(0x08A1E430u, MSaveDataUtilPSP_autoDelete, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    // Checks that the current object exists, then forwards the arguments with command 9.
    GT_FRAME(0x30);
    GT_LOCAL(u32, local_0, 0u);
    mSaveDataUtilPSP_holder_from(game, &local_0, second);
    if (local_0 == 0) gt_core_null_object_check(game);
    gt_core_holder_destroy(game, &local_0);
    return run_delete_request(game, 9, first, second, third, fourth);
}

GT_FUNCTION(0x08A1E93Cu, MSaveDataUtilPSP_fixedLoad, Word, (Game &game, u32 first, u32 second, u32 third, Ptr<Object_08A1E4B4_4> fourth)) {
    return run_load_request(game, 0x2u, first, second, third, fourth);
}

GT_FUNCTION(0x08A1E95Cu, MSaveDataUtilPSP_listLoad, Word, (Game &game, u32 first, u32 second, u32 third, Ptr<Object_08A1E4B4_4> fourth)) {
    return run_load_request(game, 0x4u, first, second, third, fourth);
}

// Inserts selector 0x0u in front of the four arguments.
GT_FUNCTION(0x08A1E97Cu, MSaveDataUtilPSP_autoLoad, Word, (Game &game, u32 first, u32 second, u32 third, Ptr<Object_08A1E4B4_4> fourth)) {
    return run_load_request(game, 0x0u, first, second, third, fourth);
}

GT_FUNCTION(0x08A1EB04u, mSaveDataUtilPSP_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 object = allocate_memory(game, 0x1Cu, 0x4u);
    mSaveDataUtilPSP_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A1EB54u, mSaveDataUtilPSP_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mSaveDataUtilPSP_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A1EBE4u, MAX_LAPTIME1000_WaitAdvertiseEnd, Word, (Game &game)) {
    return call_global_virtual_query(game);
}

GT_FUNCTION(0x08A1EBECu, MAX_LAPTIME1000_SetDrawPerfMeter, Void, (Game &)) {
}

GT_FUNCTION(0x08A1EBF4u, MAX_LAPTIME1000_IsDrawPerfMeter, Void, (Game &)) {
}

GT_FUNCTION(0x08A1EBFCu, MAX_LAPTIME1000_SetFrameModeLetterBox, Void, (Game &)) {
}

GT_FUNCTION(0x08A1EC04u, MAX_LAPTIME1000_IsFrameModeLetterBox, Void, (Game &)) {
}

GT_FUNCTION(0x08A1F130u, MAX_LAPTIME1000_GetDipSwitch, Word, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    {
        u32 out = value;
        u32 slot = frame.at(0x0u);
        adhoc_new_integer_object(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

} // namespace gt::game
