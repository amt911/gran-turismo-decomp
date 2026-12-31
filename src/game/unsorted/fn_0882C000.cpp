// Functions from 0882C000 on, in address order.
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0882.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// When count > 0: fetches a handle (0x088297A8 into a stack slot, 0x088294D0 on it, 0x08A5B9EC, 0x0885EDF8), gets an
// object from the slot the caller passed (a method at +0x3C, and at +0x30 for a second slot when count >= 2, the second
// result defaulting to 1), then 0x088D6928 with the handle's value. Calls 0x08A5BB7C with a message when a pointer is null.
GT_FUNCTION(0x0882C07Cu, MOrganizer_getPilotInVehicle, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_0882C07C_3> slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) > 0) {
        mOrganizer_holder_from(game, &local_0, source);
        Ptr<Object_0881B068> handle = local_0;
        if (handle == 0u) gt_core_null_object_check(game);
        handle = func_088294D0(game, handle);
        gt_core_holder_destroy(game, &local_0);
        const Ptr<Object_088D6928> value = func_0885EDF8(game, handle);
        const Ptr<Object_0882C07C_object> object = slot->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 first = call_pointer(game, object->method_table->f3C, {object}).v0;
        u32 second = 1u;
        if (static_cast<s32>(count) >= 2) {
            const Ptr<Object_0882C07C_object2> object2 = slot->object2;
            if (object2 == 0u) gt_core_null_object_check(game);
            second = call_pointer(game, object2->method_table->f30, {object2}).v0;
        }
        set_getting_pilot_flag(game, value, first, second);
    }
}

// 0x0882C234 (a0 = object): stores the vtable at +0, clears +0x14, releases the shared pointer at +0x1C (its vtable's
// first entry, given the word at +0x18) and clears both, calls 0x08A2A4B0, then tail-calls 0x08A5BC54(object, 0x20, 4).
GT_FUNCTION(0x0882C234u, mOrganizer_destroy_and_free, Void, (Game &game, Ptr<mOrganizer> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mOrganizer;
        self->f14 = 0u;
        const Ptr<Object_0882C234_holder_slot> holder_slot = address_of(self->holder_slot);
        const Ptr<Object_0882C234_holder> holder = holder_slot->holder;
        if (holder != 0u) {
            const Ptr<u32> vtable = holder->method_table;
            call_pointer(game, *vtable, {holder, holder_slot->f0});
            holder_slot->holder = 0u;
            holder_slot->f0 = 0u;
        }
        func_08A2A4B0(game, pointer_cast<mGameObjectManager>(self));
    }
    free_memory(game, self);
}

// Looks the object up for a1 and applies the string form of the first script argument to it.
GT_FUNCTION(0x0882D3E4u, MOrganizer_loadSoundEffect, Void, (Game &game, u32, u32 key, u32, Ptr<Object_0882D3E4_3> arguments)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_0882D3E4_object> object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0882D3E4_table> table = object->f0;
    const u32 method = table->method;
    call_address(game, method, {frame.at(0x8u), object});
    mOrganizer_holder_from(game, &local_4, key);
    const Ptr<Object_0881B068> found = local_4;
    if (found == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885F43C> target = func_088294D0(game, found);
    func_0885F43C(game, target, word(game, frame.at(0x8u)));
    gt_core_holder_destroy(game, &local_4);
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 references = exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, header);
    }
}

GT_FUNCTION(0x0882D918u, mOrganizer_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mOrganizer> object = allocate_memory(game, 0x20u, 0x4u);
    mOrganizer_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A2A218(game, out, frame.at(0u));
}

GT_FUNCTION(0x0882D968u, mOrganizer_new_object_2, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<mOrganizer> block = allocate_memory(game, 0x20u, 4u);
    mOrganizer_construct(game, block);
    put(game, frame.at(0u), block);
    return func_08A2A218(game, self, frame.at(0u));
}

GT_FUNCTION(0x0882D9B8u, mOrganizer_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mOrganizer_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x0882E8B0 (a0 = output, source): a temporary at sp+8 comes from 0x088297A8, 0x088294D0 / 0x0885E710 reduce it and
// 0x08917A98 classifies it; the answer picks the result at sp+4 (0) or sp (1), which 0x08A85B1C builds and which is
// assigned to a0 when it is not that temporary. v0 = the last destroy's.
GT_FUNCTION(0x0882E8B0u, MOrganizer_getCamearMeterDispMode, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    mOrganizer_holder_from(game, &local_8, source);
    const Ptr<Object_0881B068> first = local_8;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E710> reduced = func_088294D0(game, first);
    gt_core_holder_destroy(game, &local_8);
    const Ptr<Object_08917A98> value = func_0885E710(game, reduced);
    if (func_08917A98(game, value) == 0u) {
        adhoc_new_integer_object(game, address_of(local_0), 1u);
        if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
        return gt_core_holder_destroy(game, &local_0);
    }
    adhoc_new_integer_object(game, address_of(local_4), 0u);
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    return gt_core_holder_destroy(game, &local_4);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x0882E98C (a0 = the destination value object): build a handle at sp+4 (0x088297A8), report a null word through
// 0x08A5BB7C(0x08C9A2F8), unwrap it (0x088294D0), destroy the temporary, chain 0x0885E710(handle) and
// 0x08917918(first, 1), build the message at sp with 0x08A85B1C(sp, second), assign it to a0 and destroy sp.
// v0 = the last destroy's. Branches: the null holder and a0 == sp (assignment skipped).
GT_FUNCTION(0x0882E98Cu, MOrganizer_getCamearType, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(4u);
    mOrganizer_holder_from(game, temporary, source);
    const Ptr<Object_0881B068> handle = word(game, temporary);
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E710> inner = func_088294D0(game, handle);
    gt_core_holder_destroy(game, temporary);
    const Ptr<Object_0888E77C_2> first = func_0885E710(game, inner);
    const u32 second = get_second_element_value(game, first);
    adhoc_new_integer_object(game, frame.at(0u), second);
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x0882EA2Cu, MOrganizer_getOverRideMipMapLv, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), g_mipmap_override_level->f0);
    if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
    return gt_core_holder_destroy(game, &slot);
}

// MOrganizer_getVehicleTripKm(target, key, count, args): nothing when count < 0. With i = args->+0's virtual slot 0x3C and r the record
// func_088294D0(w) of the value object mOrganizer_holder_from(temp, key) fills (destroyed after; gt_core_null_object_check(0x08C9A2F8) for a
// zero word), o = get_entry_vehicle(func_0885EDF8(r), i): f = -1.0 when o is 0, else o's virtual slot 0x28(o, count >= 2 ?
// args->+4's slot 0x3C : -1) (gt_core_null_object_check(0x08C9A2B4) first for a null argument object); adhoc_new_float_object(temp; f12 = f)
// builds a value object that goes to target.
GT_FUNCTION(0x0882F04Cu, MOrganizer_getVehicleTripKm, Void, (Game &game, u32 target, u32 key, u32 count, Ptr<Object_0882F04C_3> args)) {
    if (signed_of(count) < 0) return;
    GT_FRAME(0x30u);
    const auto slot = [&](Ptr<Object_0882F04C_3> address) {
        const u32 object = address->f0;
        if (object == 0u) gt_core_null_object_check(game);
        return call_virtual(game, object, 0x3Cu, {object}).v0;
    };
    const u32 index = slot(args);
    GT_LOCAL(u32, source, 4u);
    mOrganizer_holder_from(game, &source, key);
    const Ptr<Object_0881B068> value = source;
    if (value == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> record = func_088294D0(game, value);
    gt_core_holder_destroy(game, &source);
    const Ptr<Object_08865F04_2> owner = func_0885EDF8(game, record);
    const u32 object = get_entry_vehicle(game, owner, index);
    float result = -1.0f;
    if (object != 0u) {
        const u32 argument = signed_of(count) < 2 ? 0xFFFFFFFFu : slot(args + 4u);
        const float answer = call_virtual(game, object, 0x28u, {object, argument}).f0;
        result = answer;
    }
    GT_LOCAL(u32, temporary, 0u);
    adhoc_new_float_object(game, address_of(temporary), result);
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
}

// 0x0882F5C0 (a0 = destination): mOrganizer_holder_from(sp + 4) fills a holder (reported through
// gt_core_null_object_check(0x08C9A2F8) when null), func_088294D0 turns it into an object that is released (gt_core_holder_destroy)
// right away; func_0885E9D8(object) answers a 64-bit value whose (-1, -1) leaves v0 = -1, else it is asked
// again and adhoc_new_long_object(sp, -1, low, high) builds a value object that gt_core_holder_reset assigns to a0 unless it is
// the frame address; gt_core_holder_destroy releases it.
GT_FUNCTION(0x0882F5C0u, MOrganizer_getCurrentCourseCode, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mOrganizer_holder_from(game, &local_4, source);
    const Ptr<Object_0881B068> holder = local_4;
    if (holder == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E9D8> object = func_088294D0(game, holder);
    gt_core_holder_destroy(game, &local_4);
    const u64 first = func_0885E9D8(game, object);
    if (static_cast<u32>(first) == 0xFFFFFFFFu && static_cast<u32>(first >> 32) == 0xFFFFFFFFu) return static_cast<u32>(first);
    const u64 second = func_0885E9D8(game, object);
    adhoc_new_long_object(game, &local_0, 0xFFFFFFFFu, static_cast<u32>(second), static_cast<u32>(second >> 32));
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x0882F7A0: builds a counted thing from a1 (0x088297A8/0x088294D0) and the record at a3; the flags for the first
// three block members (a3 + 4 / + 8 / + 0xC, asked through vtable slot +0x3C, only when a2 reaches 2 / 3 / 4) become
// a2-a4 of 0x08861CB0, and the handle from a3's first member becomes its a1. Then the result is handed back through the
// caller's a0 (via 0x08A97A6C/0x08A5BAD8) and the temporaries are released.
GT_FUNCTION(0x0882F7A0u, MOrganizer_startSession, Void, (Game &game, u32 out, u32 arg1, s32 count, Ptr<Object_0882F7A0_3> record)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    u32 flag1 = 0;
    u32 flag2 = 0;
    u32 flag3 = 0;
    if (count <= 0) return;
    if (count >= 2) {
        const Ptr<Object_0882F7A0_member> member = record->f4;
        if (member == 0u) gt_core_null_object_check(game);
        flag1 = call_pointer(game, member->f0->f3C, {member}).v0 != 0u ? 1u : 0u;
    }
    if (count >= 3) {
        const Ptr<Object_0882F7A0_member_v2> member = record->f8;
        if (member == 0u) gt_core_null_object_check(game);
        flag2 = call_pointer(game, member->f0->f3C, {member}).v0 != 0u ? 1u : 0u;
    }
    if (count >= 4) {
        const Ptr<Object_0882F7A0_member_v3> member = record->fC;
        if (member == 0u) gt_core_null_object_check(game);
        flag3 = call_pointer(game, member->f0->f3C, {member}).v0 != 0u ? 1u : 0u;
    }
    GT_LOCAL(u32, temporary, 8u);
    mOrganizer_holder_from(game, &temporary, arg1);
    const Ptr<Object_0881B068> element = temporary;
    if (element == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E41C> value = func_088294D0(game, element);
    gt_core_holder_destroy(game, &temporary);
    Ptr<Object_08861CB0_1> handle = 0;
    u32 made = 0;
    if (record->f0 != 0u) {
        mRaceParameter_holder_from(game, &local_0, record);
        const u32 scratch = local_0;
        if (scratch == 0u) gt_core_null_object_check(game);
        handle = func_08846E50(game, scratch);
        made = 1;
    }
    const u32 result = start_session(game, value, handle, flag1, flag2, flag3, 0u);
    GT_LOCAL(u32, holder, 4u);
    adhoc_new_bool_object(game, address_of(holder), result);
    if (out != address_of(holder)) gt_core_holder_reset(game, out, holder);
    gt_core_holder_destroy(game, &holder);
    if (made != 0u) gt_core_holder_destroy(game, &local_0);
}

// 0x0882FB48: the one member of the insert family that converts before it destroys the temporary — 0x0885EDF8's record
// is read at +0x5BA (a byte) and adhoc_new_bool_object builds the value at frame+0 from it.
GT_FUNCTION(0x0882FB48u, MOrganizer_isLoopSessionMode, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    mOrganizer_holder_from(game, &temporary, source);
    const Ptr<Object_0881B068> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> found = func_088294D0(game, object);
    const Ptr<Object_0882FB48_record> record = func_0885EDF8(game, found);
    gt_core_holder_destroy(game, &temporary);
    adhoc_new_bool_object(game, address_of(local_0), record->loop_session_mode);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
