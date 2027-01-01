// Functions from 08A3C000 on, in address order.
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A3CB38u, mMonitor_the_class, Word, (Game &game)) {
    return g_mmonitor_class;
}

GT_FUNCTION(0x08A3CB44u, mMonitor_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mmonitor_class = result;
    return result;
}

GT_FUNCTION(0x08A3CB68u, mMonitor_forget_class, Word, (Game &game)) {
    g_mmonitor_class = 0u;
    return ((data_monitor_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3CB74u, mMonitor_holder_class, Word, (Game &game)) {
    return mMonitor_the_class(game);
}

GT_FUNCTION(0x08A3CB7Cu, mMonitor_construct, Void, (Game &game, Ptr<Object_08A3CB7C> self)) {
    {
        GT_FRAME(0x10u);
        {
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
            self->method_table = methods_of_mMonitor;
        }
    }
    RecursiveLock_reset(game, address_of(self->recursive_lock));
}

// 0x08A3CBB0: 0x08A76ACC(a0), the vtable 0x08CD1A10 at +0, then a tail call of 0x08B28D34(a0 + 0x14).
GT_FUNCTION(0x08A3CBB0u, mMonitor_construct_2, Word, (Game &game, Ptr<Object_08A3CB7C> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mMonitor;
    frame.close();
    return RecursiveLock_reset(game, address_of(self->recursive_lock));
}

GT_FUNCTION(0x08A3CBE4u, mMonitor_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_monitor_class_record, text_08CAD6FC, 0x40u, 0x08A3CB44u, 0x08A3D388u, 0x08A3CB68u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A3CC40u, func_08A3CC40, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3CC48u, func_08A3CC48, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3CC50u, func_08A3CC50, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3CC58u, func_08A3CC58, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3CC60u, mMonitor_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A3CC60_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mMonitor_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A3CCCCu, mMonitor_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A3CCCC_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mMonitor_holder_class(game);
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

GT_FUNCTION(0x08A3CD78u, mMonitor_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mMonitor_take_or_empty(game, out, source);
}

// The MMonitor family (0x08A3CDB8 .. 0x08A3D018): the action is one of the monitor's thread helpers at 0x08B3xxxx and
// gets the member at object + 0x14, not the object itself.
// --- 0x08A3CDB8: MMonitor::puls2 (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CDB8u, MMonitor_puls2, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMonitor_holder_from(game, &holder, source);
                                    const Ptr<Object_08A3CDB8_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    signal_waiter_locked(game, address_of(object->f14));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// The MMonitor family (0x08A3CDB8 .. 0x08A3D018): the action is one of the monitor's thread helpers at 0x08B3xxxx and
// gets the member at object + 0x14, not the object itself.
// --- 0x08A3CE04: MMonitor::wait2 (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CE04u, MMonitor_wait2, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMonitor_holder_from(game, &holder, source);
                                    const Ptr<Object_08A3CE04_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    wait_for_signal_locked(game, address_of(object->signal));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3CE50: MMonitor::clear2 (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CE50u, MMonitor_clear2, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMonitor_holder_from(game, &holder, source);
                                    const Ptr<Object_08A3CE50_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    clear_flags_locked(game, address_of(object->flags));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// The MMonitor family (0x08A3CDB8 .. 0x08A3D018): the action is one of the monitor's thread helpers at 0x08B3xxxx and
// gets the member at object + 0x14, not the object itself.
// --- 0x08A3CE9C: MMonitor::pulsAll (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CE9Cu, MMonitor_pulsAll, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMonitor_holder_from(game, &holder, source);
                                    const Ptr<Object_08A3CE9C_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    move_pending_nodes_to_list(game, address_of(object->pending_nodes));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3CEE8: MMonitor::puls (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CEE8u, MMonitor_puls, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMonitor_holder_from(game, &holder, source);
                                    const Ptr<Object_08A3CEE8_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    pulse_first_waiter(game, address_of(object->f14));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// The MMonitor family (0x08A3CDB8 .. 0x08A3D018): the action is one of the monitor's thread helpers at 0x08B3xxxx and
// gets the member at object + 0x14, not the object itself.
// --- 0x08A3CF34: MMonitor::wait (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CF34u, MMonitor_wait, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMonitor_holder_from(game, &holder, source);
                                    const Ptr<Object_08A3CF34_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    wait_releasing_lock(game, address_of(object->lock));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3CF80: MMonitor::unlock (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CF80u, MMonitor_unlock, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMonitor_holder_from(game, &holder, source);
                                    const Ptr<Object_08A3CF80_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    RecursiveLock_release(game, address_of(object->lock));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3CFCC: MMonitor::trylock (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CFCCu, MMonitor_trylock, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMonitor_holder_from(game, &holder, source);
                                    const Ptr<Object_08A3CFCC_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    try_acquire_without_flag(game, address_of(object->lock));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3D018: MMonitor::lock (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3D018u, MMonitor_lock, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMonitor_holder_from(game, &holder, source);
                                    const Ptr<Object_08A3D018_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    RecursiveLock_acquire(game, address_of(object->lock));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

GT_FUNCTION(0x08A3D064u, mMonitor_holder_from_2, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mMonitor_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A3D118u, mMonitor_destroy_2, Word, (Game &game, Ptr<Object_08A3CB7C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mMonitor;
        func_08B28BE0(game);
    }
    return SlotObject_destroy(game, self + 0x0u);
}

GT_FUNCTION(0x08A3D150u, mMonitor_destroy, Word, (Game &game, Ptr<Object_08A3CB7C> self)) {
    self->method_table = methods_of_mMonitor;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A3D188u, mMonitor_destroy_and_free, Void, (Game &game, Ptr<Object_08A3CB7C> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_of_mMonitor;
            func_08B28BE0(game);
            SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
        }
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A3D6CCu, mGpb_the_class, Word, (Game &game)) {
    return g_mgpb_class;
}

GT_FUNCTION(0x08A3D6D8u, mGpb_holder_class, Word, (Game &game)) {
    return mGpb_the_class(game);
}

GT_FUNCTION(0x08A3D6E0u, mGpb_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mgpb_class = result;
    return result;
}

GT_FUNCTION(0x08A3D704u, mGpb_forget_class, Word, (Game &game)) {
    g_mgpb_class = 0u;
    return ((data_gpb_class_id) & 0xFFFF0000u);
}

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw self, 4(self)
// 0x0885F428: j 0x0885F3FC; lw self, 0(self)
// 0x08891560: j 0x088910E4; lw self, 0(self)
// 0x088A3710: j 0x088A5E5C; addiu self, self, 8
// 0x089F0AF4: j 0x08B0B8CC; addiu self, self, 0xC
// 0x08A3D710: j 0x08B0B8CC; nop
GT_FUNCTION(0x08A3D710u, func_08A3D710, Word, (Game &game, Ptr<Object_08A3D710> self, u32 source)) {
    return load_gpb_file(game, self, source);
}

GT_FUNCTION(0x08A3D718u, func_08A3D718, Void, (Game &game, Ptr<Object_08A3D710> self)) {
    release_decoded_buffer(game, self);
}

GT_FUNCTION(0x08A3D788u, mGpb_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_gpb_class_record, text_08CAD8A0, 0x1Cu, 0x08A3D6E0u, 0x08A3DE10u, 0x08A3D704u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A3D7E4u, func_08A3D7E4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3D7ECu, func_08A3D7EC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3D7F4u, func_08A3D7F4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3D7FCu, func_08A3D7FC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3D804u, mGpb_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A3D804_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mGpb_holder_class(game);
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

GT_FUNCTION(0x08A3D8F0u, MGpb_endDecrypt, Void, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mGpb_holder_from(game, &sp, source);
    const Ptr<Object_08A3D8F0_guard> guard = sp;
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08B0B120> member = guard->f14;
    gt_core_holder_destroy(game, &sp);
    free_buffer_2(game, member);
}

// 0x08A3DA14: the same accessor with 0x08A3D8B0 / 0x08CAD8CC / 0x08A3D718 and the member at +0x14.
GT_FUNCTION(0x08A3DA14u, MGpb_unload, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mGpb_holder_from(game, &local_0, source);
    const Ptr<Object_08A3DA14_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    func_08A3D718(game, object->f14);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A3DA60u, mGpb_holder_from_2, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mGpb_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A3DAA0u, mGpb_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A3DAA0_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = mGpb_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

// Builds a resource name from three or four script arguments and stores it in the destination string.
GT_FUNCTION(0x08A3DE1Cu, MGpb_distribute, Void, (Game &game, u32 destination, u32 source, s32 count, Ptr<Object_08A3DE1C_3> arguments)) {
    if (count < 3) {
        return;
    }
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, holder, 8u);
    mGpb_holder_from(game, &holder, source);
    const Ptr<Object_08A3DE1C_owner> owner = holder;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08B0B294> key = owner->key;
    gt_core_holder_destroy(game, &holder);

    u32 item = arguments->item;
    if (item == 0u) gt_core_null_object_check(game);
    call_pointer(game, Ptr<Object_08A3DE1C_item>(item)->f0->fC, {address_of(local_C), item});
    item = arguments->item_v2;
    if (item == 0u) gt_core_null_object_check(game);
    call_pointer(game, Ptr<Object_08A3DE1C_item_v2>(item)->f0->fC, {address_of(local_10), item});
    item = arguments->f8;
    if (item == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A3DE1C_table> table = Ptr<Object_08A3DE1C_item_v3>(item)->f0;
    const u32 method = table->fC;
    call_address(game, method, {frame.at(0x14), item});
    u32 size = 0x400u;
    if (count >= 4) {
        item = arguments->fC;
        if (item == 0u) gt_core_null_object_check(game);
        size = call_pointer(game, Ptr<Object_08A3DE1C_item_v3>(item)->f0->f3C, {item}).v0;
    }
    const u32 built = unpack_archive_to_directory(game, key, local_C, local_10, word(game, frame.at(0x14)), size);
    GT_LOCAL(u32, result, 4u);
    adhoc_new_integer_object(game, address_of(result), built);
    if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
    gt_core_holder_destroy(game, &result);

    u32 text = word(game, frame.at(0x14));
    u32 rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) String_free_block(game, rep);
    }
    text = local_10;
    rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) String_free_block(game, rep);
    }
    text = local_C;
    rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) String_free_block(game, rep);
    }
}

// 0x08A3E4F8 (a0 = this, a1 = arg): base 0x08A76ACC, vtable 0x08CD13B0, an 0x1C-byte allocation kept at this+0x14,
// then the 0x08D77170 one-time init (byte flag, table 0x08D77178, hook 0x08B64494), this+0x18 = 0x08D77178, and a
// tail call 0x08A3D710(word(this+0x14), a1). v0 at the tail call is the callee's.
GT_FUNCTION(0x08A3E4F8u, mGpb_construct_3, Word, (Game &game, Ptr<mGpb> self, u32 arg)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mGpb;
    const Ptr<Object_08A3D710> allocated = static_cast<u32>(operator_new(game, 0x1Cu));
    reset_08(game, pointer_cast<Object_08B0B06C>(allocated));
    const Ptr<Object_08A3E4F8_inner> inner = address_of(self->inner);
    inner->f0 = allocated;
    if (g_m_gpb_is_ready->is_initialized == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_m_gpb_is_ready))) != 0u) {
            g_m_gpb_methods = methods_08CD1E80;
            cxa_guard_release(game, &g_m_gpb_is_ready);
        }
    }
    const Ptr<Object_08A3D710> member = inner->f0;
    inner->method_table = pointer_cast<Object_08C1B6D0>(&g_m_gpb_methods);
    frame.close();
    return func_08A3D710(game, member, arg);
}

// Constructor: vtable 0x08CD13B0u at +0; a member of 0x1Cu bytes from 0x08B62344, built by 0x08B0B06Cu, at +0x14u.
// Its function-local static at 0x08D77178u (guard byte 0x08D77170u; first use: 0x08B6441C takes the guard, then vtable 0x08CD1E80u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08A3E5BCu, mGpb_construct, Void, (Game &game, Ptr<mGpb> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mGpb;
    const Ptr<Object_08A3D710> member = static_cast<u32>(operator_new(game, 0x1Cu));
    reset_08(game, pointer_cast<Object_08B0B06C>(member));
    self->inner.f0 = member;
    const Ptr<Object_08A3E4F8_inner> handle = address_of(self->inner);
    const Ptr<s8> guard = pointer_cast<s8>(&g_m_gpb_is_ready);
    const Ptr<Object_08C1B6D0> object = pointer_cast<Object_08C1B6D0>(&g_m_gpb_methods);
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            object->method_table = methods_08CD1E80;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->method_table = object;
}

GT_FUNCTION(0x08A3E66Cu, mGpb_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mGpb> object = allocate_memory(game, 0x1Cu, 0x4u);
    mGpb_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A3E6BCu, mGpb_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mGpb_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x08A3E6FC (size 0x1C): mGpb_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A3E6FCu, mGpb_new_object_2, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<mGpb> object = allocate_memory(game, 0x1Cu, 4u);
    mGpb_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A3E980u, mGameInputAnalog_the_class, Word, (Game &game)) {
    return g_mgameinputanalog_class;
}

GT_FUNCTION(0x08A3E98Cu, mGameInputButton_the_class, Word, (Game &game)) {
    return g_mgameinputbutton_class;
}

GT_FUNCTION(0x08A3E998u, mGameInputData_the_class, Word, (Game &game)) {
    return g_mgameinputdata_class;
}

GT_FUNCTION(0x08A3E9A4u, mGamePort_the_class, Word, (Game &game)) {
    return g_mgameport_class;
}

GT_FUNCTION(0x08A3E9B0u, mGameInputAnalog_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mgameinputanalog_class = result;
    return result;
}

GT_FUNCTION(0x08A3E9D4u, mGameInputAnalog_forget_class, Word, (Game &game)) {
    g_mgameinputanalog_class = 0u;
    return ((data_input_analog_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3E9E0u, mGameInputAnalog_set_item, Void, (Game &)) {
}

// 0x08A3E9E8 (a0 = object): base constructor 0x08A76ACC(this), vtable 0x08CD0F70 at +0, then the tail call
// 0x08B36018(this + 0x14, 0, 0x82) that clears the 130-byte member; v0 = 0x08CD0F70.
GT_FUNCTION(0x08A3E9E8u, mGameInputAnalog_construct_2, Word, (Game &game, Ptr<mGameInputAnalog> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mGameInputAnalog;
    frame.close();
    return gt_libc_memset(game, address_of(self->f14), 0u, 0x82u);
}

GT_FUNCTION(0x08A3EA24u, mGameInputAnalog_construct, Word, (Game &game, Ptr<mGameInputAnalog> self)) {
    {
        GT_FRAME(0x10u);
        {
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
            self->method_table = methods_of_mGameInputAnalog;
        }
    }
    return gt_libc_memset(game, address_of(self->f14), 0u, 0x82u);
}

GT_FUNCTION(0x08A3EA60u, mGameInputAnalog_holder_class, Word, (Game &game)) {
    return mGameInputAnalog_the_class(game);
}

GT_FUNCTION(0x08A3EA68u, mGameInputButton_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mgameinputbutton_class = result;
    return result;
}

GT_FUNCTION(0x08A3EA8Cu, mGameInputButton_forget_class, Word, (Game &game)) {
    g_mgameinputbutton_class = 0u;
    return ((data_input_button_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3EA98u, mGameInputButton_set_item, Void, (Game &)) {
}

// 0x08A3EAA0: byte-identical shape to 0x08A3E9E8 with vtable 0x08CD1080 and the 0x24-byte member.
GT_FUNCTION(0x08A3EAA0u, mGameInputButton_construct_2, Word, (Game &game, Ptr<mGameInputButton> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mGameInputButton;
    frame.close();
    return gt_libc_memset(game, address_of(self->f14), 0u, 0x24u);
}

GT_FUNCTION(0x08A3EADCu, mGameInputButton_construct, Word, (Game &game, Ptr<mGameInputButton> self)) {
    {
        GT_FRAME(0x10u);
        {
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
            self->method_table = methods_of_mGameInputButton;
        }
    }
    return gt_libc_memset(game, address_of(self->f14), 0u, 0x24u);
}

GT_FUNCTION(0x08A3EB18u, mGameInputButton_holder_class, Word, (Game &game)) {
    return mGameInputButton_the_class(game);
}

GT_FUNCTION(0x08A3EB20u, mGameInputData_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mgameinputdata_class = result;
    return result;
}

GT_FUNCTION(0x08A3EB44u, mGameInputData_forget_class, Word, (Game &game)) {
    g_mgameinputdata_class = 0u;
    return ((data_input_data_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3EBD8u, mGameInputData_holder_class, Word, (Game &game)) {
    return mGameInputData_the_class(game);
}

GT_FUNCTION(0x08A3EBE0u, mGamePort_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mgameport_class = result;
    return result;
}

GT_FUNCTION(0x08A3EC04u, mGamePort_forget_class, Word, (Game &game)) {
    g_mgameport_class = 0u;
    return ((data_game_port_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3ED6Cu, mGamePort_holder_class, Word, (Game &game)) {
    return mGamePort_the_class(game);
}

GT_FUNCTION(0x08A3ED74u, func_08A3ED74, Word, (Game &game, Ptr<Object_08A3ED74> self, u32 lookup_key)) {
    return get_signed_entry(game, address_of(self->entry_table), lookup_key);
}

// Class_08CC2460_forward_to_member with other constants:
GT_FUNCTION(0x08A3ED7Cu, is_member_bit_set, Word, (Game &game, u32 record, u32 value)) {
    const u32 byte_table = record + 20u;
    {
        GT_FRAME(0x10u);
        {
            const u32 result = is_bit_set_2(game, byte_table, value);
            return result;
        }
    }
}

GT_FUNCTION(0x08A3EF10u, mGameInputAnalog_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A3EF10_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mGameInputAnalog_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A3EF7Cu, mGameInputAnalog_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A3EF7C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = mGameInputAnalog_holder_class(game);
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

GT_FUNCTION(0x08A3F028u, mGameInputButton_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A3F028_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = mGameInputButton_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A3F094u, mGameInputButton_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A3F094_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = mGameInputButton_holder_class(game);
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

GT_FUNCTION(0x08A3F140u, mGameInputData_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A3F140_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = mGameInputData_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A3F1ACu, mGameInputData_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A3F1AC_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = mGameInputData_holder_class(game);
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

GT_FUNCTION(0x08A3F2B4u, mGamePort_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A3F2B4_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = mGamePort_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A3F320u, mGamePort_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A3F320_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = mGamePort_holder_class(game);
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

// 0x08A3F458 (a0 = the destination, record = the record whose byte table sits at +0x14, holder = the holder of the object):
// the virtual slot 0x3C of *holder is looked up in the byte table of record+0x14 by get_signed_entry, adhoc_new_integer_object formats the
// answer into the string at sp, Holder_copy_3 hands that string to a0 and it is destroyed. v0 = a0. A null *holder trips
// the assert at 0x08CADA48.
GT_FUNCTION(0x08A3F458u, mGameInputAnalog_get_item, Word, (Game &game, Ptr<mGameInputAnalog> target, u32 record, Ptr<Object_08A3F458_2> holder)) {
    const u32 member = record + 0x14u;
    const Ptr<Object_08A3F458_object> object = holder->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = object->f0;
    const u32 slot = word(game, value + 0x3Cu);
    const u32 raw = call_pointer(game, slot, {object}).v0;
    const u32 text = get_signed_entry(game, member, raw);
    adhoc_new_integer_object(game, address_of(local_0), text);
    Holder_copy_3(game, target, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return target;
}

GT_FUNCTION(0x08A3F4E4u, func_08A3F4E4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3F4ECu, func_08A3F4EC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3F4F4u, func_08A3F4F4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3F4FCu, func_08A3F4FC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3F504u, mGameInputAnalog_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mGameInputAnalog_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A3F544u, mGameInputAnalog_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mGameInputAnalog_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A3F584u, func_08A3F584, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3F58Cu, func_08A3F58C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3F594u, func_08A3F594, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3F59Cu, func_08A3F59C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3F5A4u, mGameInputButton_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mGameInputButton_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A3F5E4u, mGameInputButton_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mGameInputButton_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A3F624u, func_08A3F624, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3F62Cu, func_08A3F62C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3F634u, func_08A3F634, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3F63Cu, func_08A3F63C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3F644u, mGameInputData_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mGameInputData_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A3F6C4u, MGamePort_GetLogitechAssignMode, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 value = func_08B213F8(game);
    adhoc_new_integer_object(game, address_of(temporary), value);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

GT_FUNCTION(0x08A3F70Cu, func_08A3F70C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3F714u, func_08A3F714, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3F71Cu, func_08A3F71C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3F724u, func_08A3F724, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3F72Cu, mGamePort_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mGamePort_take_or_empty(game, out, source);
}

// --- 0x08A3F7AC: MGamePort::update (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3F7ACu, MGamePort_update, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mGamePort_holder_from_2(game, &holder, source);
                                    const Ptr<Object_08A3EC10> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    refresh_input_state(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// 0x08A3F7F8 (size 0x98): mGameInputAnalog_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A3F7F8u, mGameInputAnalog_new_object, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<mGameInputAnalog> object = allocate_memory(game, 0x98u, 4u);
    mGameInputAnalog_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A3F848u, mGameInputAnalog_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mGameInputAnalog> object = allocate_memory(game, 0x98u, 0x4u);
    mGameInputAnalog_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

// 0x08A3F898 (size 0x38): mGameInputButton_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A3F898u, mGameInputButton_new_object, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<mGameInputButton> object = allocate_memory(game, 0x38u, 4u);
    mGameInputButton_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A3F8E8u, mGameInputButton_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mGameInputButton> object = allocate_memory(game, 0x38u, 0x4u);
    mGameInputButton_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

// 0x08A3F938 (size 0x108): mGameInputData_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A3F938u, mGameInputData_new_object, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<mGameInputData> object = allocate_memory(game, 0x108u, 4u);
    mGameInputData_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A3F988u, mGameInputData_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mGameInputData> object = allocate_memory(game, 0x108u, 0x4u);
    mGameInputData_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A3FF6Cu, func_08A3FF6C, Word, (Game &game, Ptr<mGameInputAnalog> self)) {
    self->method_table = methods_of_mGameInputAnalog;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A3FF7Cu, mGameInputAnalog_destroy, Word, (Game &game, Ptr<mGameInputAnalog> self)) {
    self->method_table = methods_of_mGameInputAnalog;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A3FF8Cu, mGameInputAnalog_destroy_and_free, Void, (Game &game, Ptr<mGameInputAnalog> self)) {
    self->method_table = methods_of_mGameInputAnalog;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A3FFC8u, func_08A3FFC8, Word, (Game &game, Ptr<mGameInputButton> self)) {
    self->method_table = methods_of_mGameInputButton;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A3FFD8u, mGameInputButton_destroy, Word, (Game &game, Ptr<mGameInputButton> self)) {
    self->method_table = methods_of_mGameInputButton;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A3FFE8u, mGameInputButton_destroy_and_free, Void, (Game &game, Ptr<mGameInputButton> self)) {
    self->method_table = methods_of_mGameInputButton;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

} // namespace gt::game
