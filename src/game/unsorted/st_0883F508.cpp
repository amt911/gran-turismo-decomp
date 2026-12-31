// Structured rewrites of functions from 0883F508 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When `count` (a1) > 0: takes the object in *slot (a2), asserts it is not null (0x08C9BD48), asks its virtual +0x40
// (with the object as argument), crc32s that word and builds an integer object into a temporary, which replaces
// `self` (a0) unless `self` is the temporary. v0 is left as it was when count <= 0.
GT_FUNCTION(0x088407D0u, MSpecDB_getCodeHash, Void, (Game &game, u32 self, u32 count, Ptr<Object_088407D0_2> slot)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(count) > 0) {
        const u32 object = slot->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 answer = call_virtual(game, object, 0x40u, {object}).v0;
        const u32 crc_slot = frame.at(4u);
        put(game, crc_slot, answer);
        const u32 crc = gt_game_crc32(game, 0u, crc_slot, 4u);
        GT_LOCAL(u32, temporary, 0u);
        adhoc_new_integer_object(game, address_of(temporary), crc);
        if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
}

// Looks up the entry for `key` (a1) and builds its value (0x0888EB74); with count (a2) > 0 the first holder in *holders (a3)
// supplies the value through virtual +0x3C, with count >= 2 the second holder supplies the third argument.
// 0x0888EBF4(entry, value, third) is then assigned into `self` (a0) when it answers non-null.
GT_FUNCTION(0x088424D8u, MReplayInfo_getDriverParameter, Word, (Game &game, u32 self, u32 key, u32 count, Ptr<Object_088424D8_3> holders)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 4u);
    mReplayInfo_holder_from(game, &holder, key);
    const Ptr<Object_0881B068> entry_holder = holder;
    if (entry_holder == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885CCDC_2> entry = func_0884177C(game, entry_holder);
    gt_core_holder_destroy(game, &holder);
    u32 value = func_0888EB74(game, entry);
    if (static_cast<s32>(count) > 0) {
        const u32 item = holders->f0;
        if (item == 0u) gt_core_null_object_check(game);
        value = call_virtual(game, item, 0x3Cu, {item}).v0;
    }
    u32 third = 0u;
    if (static_cast<s32>(count) >= 2) {
        const u32 item = holders->f4;
        if (item == 0u) gt_core_null_object_check(game);
        third = call_virtual(game, item, 0x3Cu, {item}).v0;
    }
    const Ptr<Object_0884F2C4_1> result = get_table_entry(game, entry, value, third);
    if (result == 0u) return result;
    GT_LOCAL(u32, temporary, 0u);
    mCarDriverParameter_new_object_for(game, &temporary, result);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// Destructor of the object `self` (a0): sets vtable 0x08CBD898, releases the member pair at +0x14 through its first
// member's vtable entry 0, calls 0x08A780B0(self) and tail-calls 0x08A5BC54(self, 0x1C, 4) to free the object.
GT_FUNCTION(0x08843B60u, mRaceBuildParameter_destroy_and_free, Void, (Game &game, Ptr<mRaceBuildParameter> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mRaceBuildParameter;
        const u32 member = self->member.f4;
        if (member != 0u) {
            const Ptr<Object_088D43A8> other = self->member.f0;
            call_virtual(game, member, 0u, {member, other});
            self->member.f4 = 0u;
            self->member.f0 = 0u;
        }
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Registers the object's handlers: formats a text into a temporary (0x08B85EB8(text, 0x08C9CA90, frame+1)), passes it to
// the object's virtual +0x108(object, text), releases the text, replaces the weak reference at +0x38 with a fresh handle
// from 0x08A76A94 and registers the event handlers 0x08B8850C, 0x08B87108 and four 0x08B878E8 bindings.
GT_FUNCTION(0x08845F08u, mGameCondition_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const u32 virtual_call = object->method_table->registration_method;
    String_from_text(game, text, text_08C9CA90, frame.at(1u));
    call_address(game, virtual_call, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08846234u);
    register_native_method(game, object, text_08C9CACC, 0x08845910u);
    register_attribute(game, object, text_08C9CAD8, 0x08845BA8u, 0x08845BA8u);
    register_attribute(game, object, text_08C9CAE4, 0x088467D4u, 0x088467D4u);
    register_attribute(game, object, text_08C9CAF4, 0x08845CB0u, 0x08845CB0u);
    return register_attribute(game, object, text_08C9CB08, 0x088464ECu, 0x088464ECu);
}

// Handler `target` (a0) for the key `key` (a1), direction `flag` (a2), `value` (a3): with flag == 0 builds the value list
// (two value objects, then one per bit set in the bit set of the key) and assigns it to `target`; otherwise each entry of
// `value`'s list table (+0x14) through virtual +0x3C sets a bit of the key's bit set.
GT_FUNCTION(0x088464ECu, mGameCondition_failure_condition, Word, (Game &game, u32 target, u32 key, u32 flag, Ptr<Object_0881E0AC_3> value)) {
    GT_FRAME(0x50u);
    if (flag == 0u) {
        GT_LOCAL(u32, holder, 8u);
        mGameCondition_holder_from(game, &holder, key);
        const Ptr<Object_08845798> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08894170> chosen = func_08845798(game, object);
        gt_core_holder_destroy(game, &holder);
        const Ptr<Object_08894170_result> bits = func_08894170(game, chosen);
        GT_LOCAL(u32, first, 0x10u);
        ArrayObject_make(game, &first, 2u);
        const u32 packed = bits->f0[0u];
        const u32 sum = u8_at(game, data_failure_condition_weights + (packed >> 24)) + u8_at(game, data_failure_condition_weights + ((packed >> 16) & 0xFFu)) +
                        u8_at(game, data_failure_condition_weights + ((packed >> 8) & 0xFFu)) + u8_at(game, data_failure_condition_weights + (packed & 0xFFu));
        GT_LOCAL(u32, second, 0xCu);
        ArrayObject_make(game, &second, sum & 0xFFu);
        u32 used = 0u;
        for (s32 bit = 0; bit < 15; ++bit) {
            const u32 mask = bits->f0[static_cast<u32>(bit) >> 5];
            if (((mask >> (bit & 31)) & 1u) == 0u) continue;
            GT_LOCAL(u32, temporary, 4u);
            const u32 slot = word(game, second + 0x14u) + used * 4u;
            ++used;
            adhoc_new_integer_object(game, address_of(temporary), static_cast<u32>(bit));
            if (slot != address_of(temporary)) gt_core_holder_reset(game, slot, temporary);
            gt_core_holder_destroy(game, &temporary);
        }
        const u32 head = word(game, first + 0x14u);
        if (head != address_of(second)) gt_core_holder_reset(game, head, second);
        if (target != address_of(first)) gt_core_holder_reset(game, target, first);
        gt_core_holder_destroy(game, &second);
        return gt_core_holder_destroy(game, &first);
    }
    GT_LOCAL(u32, list, 0xCu);
    hArray_holder_from(game, &list, value);
    GT_LOCAL(u32, holder, 0u);
    mGameCondition_holder_from(game, &holder, key);
    const Ptr<Object_08845798> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 chosen = func_08845798(game, object);
    gt_core_holder_destroy(game, &holder);
    const Ptr<u32> bits = func_0889417C(game, chosen);
    const Ptr<Object_0881E0AC_3> table = word(game, list + 0x14u);
    if (table->f0 != 0u) {
        GT_LOCAL(u32, second, 0x10u);
        hArray_holder_from(game, &second, table);
        s32 index = 0;
        for (;;) {
            const Ptr<Object_088464EC_element> element = second;
            if (element == 0u) gt_core_null_object_check(game);
            const s32 count = static_cast<s32>(element->end - element->start) >> 2;
            const u32 offset = static_cast<u32>(index) * 4u;
            const s32 current = index++;
            if (!(current < count)) break;
            const u32 entry = word(game, word(game, second + 0x14u) + offset);
            if (entry == 0u) gt_core_null_object_check(game);
            const u32 bit = call_virtual(game, entry, 0x3Cu, {entry}).v0;
            if (static_cast<s32>(bit) < 0) continue;
            if (!(static_cast<s32>(bit) < 15)) continue;
            const Ptr<u32> address = address_of(bits[static_cast<s32>(bit) >> 5]);
            *address |= (1u << (bit & 31));
        }
        gt_core_holder_destroy(game, &second);
    }
    return gt_core_holder_destroy(game, &list);
}

// When `count` > 0: converts the text of `destination_text` and of `source_text` through 0x08847008/0x08846E50 and hands both results to 0x088D4824.
GT_FUNCTION(0x08847088u, MRaceParameter_deepCopy, Void, (Game &game, u32, u32 destination_text, u32 count, u32 source_text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first, 4u);
    if (static_cast<s32>(count) > 0) {
        mRaceParameter_holder_from(game, &first, destination_text);
        const u32 first_object = first;
        if (first_object == 0u) gt_core_null_object_check(game);
        const u32 first_result = func_08846E50(game, first_object);
        gt_core_holder_destroy(game, &first);
        GT_LOCAL(u32, second, 0u);
        mRaceParameter_holder_from(game, &second, source_text);
        const u32 second_object = second;
        if (second_object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0885BE70_1> second_result = func_08846E50(game, second_object);
        gt_core_holder_destroy(game, &second);
        copy_race_parameter(game, first_result, second_result);
    }
}

// Converts the text of source into a time through 0x08847008/0x08846E50 and 0x088D5D54; with mode (a2) > 0 asks the object in
// *other (a3) for its virtual +0x3C (masked to 16 bits), stores that halfword and sets the time through 0x088D5AC8; otherwise
// builds the value at the halfword of frame+0xA into `output` (a0).
GT_FUNCTION(0x0884AE4Cu, MRaceParameter_packet_timeout_latency, Word, (Game &game, u32 output, u32 source, s32 mode, Ptr<Object_0884AE4C_3> other)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u16, local_8, 8u);
    GT_LOCAL(u16, local_A, 0xAu);
    GT_LOCAL(u16, local_C, 0xCu);
    GT_LOCAL(u32, temporary, 4u);
    mRaceParameter_holder_from(game, &temporary, source);
    const u32 object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08861CB0_1> converted = func_08846E50(game, object);
    gt_core_holder_destroy(game, &temporary);
    RaceParameter_packet_timeouts(game, converted, &local_8, &local_A, &local_C);
    if (mode > 0) {
        const u32 member = other->packet_timeout_latency;
        if (member == 0u) gt_core_null_object_check(game);
        const u32 answer = call_virtual(game, member, 0x3Cu, {member}).v0 & 0xFFFFu;
        const u32 first = local_8;
        const u32 third = local_C;
        local_A = answer;
        return RaceParameter_set_packet_timeouts(game, converted, first, answer, third);
    } else {
        GT_LOCAL(u32, temporary_out, 0u);
        adhoc_new_integer_object(game, address_of(temporary_out), local_A);
        if (output != address_of(temporary_out)) gt_core_holder_reset(game, output, temporary_out);
        return gt_core_holder_destroy(game, &temporary_out);
    }
}

// Initialises the object `self` (a0) after 0x08A76ACC(self): vtable 0x08CBD348, `arg2` (a2) at +0x18, `arg3` (a3) at
// +0x1C, the halfword `arg4` (t0) at +0x20 and a zero halfword at +0x22. v0 is the vtable.
GT_FUNCTION(0x0884C590u, mCarThin_construct_2, Void, (Game &game, Ptr<mCarThin> self, u32, u32 arg2, u32 arg3, u32 arg4)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mCarThin;
    self->f18 = arg2;
    self->f1C = arg3;
    self->f20 = arg4;
    self->f22 = 0u;
}

// Initialises the object `self` (a0) after 0x08A76ACC(self): vtable 0x08CBD348, the halfword `arg5` (t1) at +0x22, `arg2`
// (a2) at +0x18, `arg3` (a3) at +0x1C and the halfword `arg4` (t0) at +0x20. v0 is the vtable.
GT_FUNCTION(0x0884C664u, mCarThin_construct_3, Void, (Game &game, Ptr<mCarThin> self, u32, u32 arg2, u32 arg3, u32 arg4, u32 arg5)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->f22 = arg5;
    self->method_table = methods_of_mCarThin;
    self->f18 = arg2;
    self->f1C = arg3;
    self->f20 = arg4;
}

// Builds the element at `out` (a0) from `arg2` (a2), `arg3` (a3) and `arg4` (t0): allocates 0x28 bytes (0x08A5BC20(0x28, 4)),
// constructs it with 0x0884C590(object, 4, arg2, arg3, arg4) and assigns it through 0x08A76AB4(out, &object). v0 is that call's.
GT_FUNCTION(0x0884CC18u, func_0884CC18, Void, (Game &game, Ptr<u32> out, Ptr<Object_0884CC18_1>, u32 arg2, u32 arg3, u32 arg4)) {
    GT_FRAME(0x30u);
    const Ptr<mCarThin> object = allocate_memory(game, 0x28u, 4u);
    mCarThin_construct_2(game, object, 4u, arg2, arg3, arg4);
    const u32 temporary = frame.at(0u);
    put(game, temporary, object);
    Holder_copy(game, out, temporary);
}

} // namespace gt::game
