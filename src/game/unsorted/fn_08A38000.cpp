// Functions from 08A38000 on, in address order.
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A38038u, mRandom_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mRandom_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A38078u, mRandom_holder_from_2, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mRandom_take_or_empty(game, slot, object);
}

// 0x08A38418 (a0 = this, a1 = a holder, a2 = a count, a3 = an object): with a positive count 0x08A85940(&entry, a3) takes
// an entry, its +0x3C virtual is asked, 0x08A38038(&element, holder) takes an element and 0x08B1ED7C(element + 0x14, answer)
// receives it; both temporaries are released. Without a count the element's word +0x9D8 is copied into a stack holder
// (0x08A85B1C) that this receives (0x08A5BAD8) and releases.
GT_FUNCTION(0x08A38418u, mRandom_mt_seed, Word, (Game &game, u32 self, u32 holder, u32 count, u32 object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32[2], local_C, 0xCu);
    if ((static_cast<s32>(0u) < static_cast<s32>(count))) {
        convert_to_integer_2(game, &local_C[0], object);
        const u32 entry = local_C[0];
        if (entry == 0u) gt_core_null_object_check(game);
        const u32 answer = call_virtual(game, entry, 0x3Cu, {entry}).v0;
        gt_core_holder_destroy(game, &local_C[0]);
        mRandom_holder_from(game, &local_8, holder);
        const Ptr<Object_08A38418_element> element = local_8;
        if (element == 0u) gt_core_null_object_check(game);
        seed_mersenne_twister(game, address_of(element->f14), answer);
        return gt_core_holder_destroy(game, &local_8);
    }
    mRandom_holder_from(game, &local_4, holder);
    const Ptr<Object_08A38418_element_v2> element = local_4;
    if (element == 0u) gt_core_null_object_check(game);
    const u32 value = element->f9D8;
    local_C[1] = value;
    gt_core_holder_destroy(game, &local_4);
    // The original reloads the spilled word from the frame after the release (`lw $a1, 0x10($sp)` in the jal's delay
    // slot), so what it passes is the frame's content at that point, not the value it stored before the call.
    adhoc_new_integer_object(game, address_of(local_0), local_C[1]);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Registers the script methods of an MRandom object: names it, keeps a weak reference to the handle of hObject_the_class at
// +0x38, then binds each method name to its native function. `object` is the script object being set up.
GT_FUNCTION(0x08A388ACu, mRandom_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 name = frame.at(4u);
    const u32 set_name = object->method_table->registration_method;
    String_from_text(game, name, text_08CAD29C, frame.at(1u));
    call_pointer(game, set_name, {object, name});

    const u32 text = word(game, name);
    const u32 representation = text - 0xCu;
    if (representation != &g_empty_string_sentinel) {  // the shared empty string is not counted
        const u32 remaining = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, representation);
    }

    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    register_method_by_symbol(game, object, &g_method_symbol, 0x08C1B434u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A37D50u);
    register_named_method(game, object, text_08CAD2C4, 0x08A38170u);
    register_native_method(game, object, text_08CAD2D0, 0x08A38304u);
    register_attribute(game, object, text_08CAD2DC, 0x08A38418u, 0x08A38418u);
    register_native_method(game, object, text_08CAD2E4, 0x08A38540u);
    return register_native_method(game, object, text_08CAD2F0, 0x08A386E8u);
}

GT_FUNCTION(0x08A38A2Cu, mProgress_the_class, Word, (Game &game)) {
    return g_mprogress_class;
}

GT_FUNCTION(0x08A38A38u, mProgress_holder_class, Word, (Game &game)) {
    return mProgress_the_class(game);
}

GT_FUNCTION(0x08A38A40u, mProgress_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mprogress_class = result;
    return result;
}

GT_FUNCTION(0x08A38A64u, mProgress_forget_class, Word, (Game &game)) {
    g_mprogress_class = 0u;
    return ((data_progress_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A38B14u, func_08A38B14, Void, (Game &game, Ptr<Object_08A38B14> self)) {
    float difference = self->f18;
    const float subtrahend = self->f1C;
    self->f40 = 0u;
    difference = difference - subtrahend;
    self->difference_bits = bits_of(difference);
}

GT_FUNCTION(0x08A38BD4u, func_08A38BD4, Void, (Game &game, Ptr<Object_08A38BD4> self)) {
    const float copied_value = self->f20;
    self->value_bits = bits_of(copied_value);
}

GT_FUNCTION(0x08A38CCCu, mProgress_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_progress_class_record, text_08CAD340, 0xD8u, 0x08A38A40u, 0x08A398A4u, 0x08A38A64u);
    }
    return 0xFFFFu;
}

// 0x08A38D28 (object = object, f12 = the limit): a rate tracker. The upper bound at +0x14 and the limit give the larger value, the
// floor at +0x18 the smaller of it and that (stored at +0x20, and at +0x2C when that is higher). When it equals the bound or the
// float at +0x30 is zero the clock words (0x08B2E05C: +0x38 / +0x3C and +0x48 / +0x4C) are restarted, +0x40 = -1 and the 32
// samples at +0x50 and the index at +0xD0 are cleared (v0 = object + 0x80). Otherwise 0x08B6F518 gives the elapsed milliseconds: at
// 251 and more a sample ((value - float +0x30) * 1000 / elapsed) goes at +0x50 + 4 * index (the index wraps at 32) and the clock
// restarts; when over 900000 ticks passed since +0x48 the positive samples are averaged and, with 5 or more of them,
// (floor - value at +0x20) / average goes to +0x40 when that is within it.
GT_FUNCTION(0x08A38D28u, update_progress_time_estimate, Void, (Game &game, Ptr<Object_08A38BE0> object, float limit)) {
    const Ptr<Object_08A38BE0> self = object;  // s0
    GT_FRAME(0x20u);
    const float bound = self->base;  // f1
    const float larger = (limit < bound) ? bound : limit;
    float value = self->span;  // f20
    if (!(value <= larger)) value = larger;
    self->top = value;
    if (value < self->displayed_progress.z_position) self->displayed_progress.z_position = value;
    if (value == self->base || self->f30 == 0.0f) {
        self->f30 = value;
        GuestResult first = call_address(game, 0x08B2E05Cu, {});
        self->f38 = first.v0;
        self->f3C = first.v1;
        GuestResult second = call_address(game, 0x08B2E05Cu, {});
        self->f48 = second.v0;
        self->f40 = -1.0f;
        self->f4C = second.v1;
        for (u32 i = 0u; i < 32u; ++i) self->f50[i] = 0.0f;
        self->fD0 = 0u;
        high_word_before(game, 0x20u);
        return;
    }
    const u64 now = func_08B2E05C(game);
    const u32 now_low = static_cast<u32>(now);   // s2
    const u32 now_high = static_cast<u32>(now >> 32);  // s3
    u32 base_low = self->f38;
    u32 base_high = self->f3C;
    u32 delta_low = now_low - base_low;                       // object
    const u32 borrow = (now_low < delta_low) ? 1u : 0u;      // t0
    u32 delta_high = now_high - base_high;                    // a1
    delta_high -= borrow;
    const u32 elapsed = static_cast<u32>(divide_signed_int64(game, delta_low, delta_high, 1000u, 0u));
    base_low = 0u;
    if (!(static_cast<s32>(elapsed) < 0xFB)) {
        const float sampled = value - self->f30;
        const u32 slot = self->fD0;
        const u32 next = slot + 1u;
        const float rate = hot::psp_mul(sampled, 1000.0f) / static_cast<float>(static_cast<s32>(elapsed));
        self->fD0 = next;
        self->f50[slot] = rate;
        if (!(static_cast<s32>(next) < 0x20)) self->fD0 = 0u;
        self->f30 = value;
        const u64 restarted = func_08B2E05C(game);
        self->f38 = static_cast<u32>(restarted);
        self->f3C = static_cast<u32>(restarted >> 32);
    }
    base_low = self->f48;   // v0
    base_high = self->f4C;  // v1
    const u32 since_low = now_low - base_low;                    // a2
    const u32 since_borrow = (now_low < since_low) ? 1u : 0u;    // object
    u32 since_high = now_high - base_high;                       // a3
    since_high -= since_borrow;
    if (!(static_cast<s32>(since_high) > 0)) {
        if (since_high != 0u) return;
        if (!(900000u < since_low)) return;
    }
    self->f48 = now_low;
    self->f4C = now_high;
    float sum = 0.0f;  // f1
    u32 positives = 0u;  // v0
    for (u32 i = 0u; i < 32u; ++i) {
        const float sample = self->f50[i];
        if (0.0f < sample) {
            sum = sum + sample;
            ++positives;
        }
    }
    const float average = sum / static_cast<float>(static_cast<s32>(positives));  // f3
    if (!(0.0f < average)) return;
    if (static_cast<s32>(positives) < 5) return;
    const float span = self->span - self->top;
    const float current = self->f40;  // f4
    const float adjusted = span / average;             // f0
    if (current <= 0.0f || adjusted < current) self->f40 = adjusted;
}

// 0x08A38FD4 (a0 = self): the vtable 0x08CCB088 and the defaults of a 0x80-byte object: +0x18 = 1.0f, +0x40 = -1.0f,
// the words of +0x50..+0xCC cleared. v0 = self + 0x80 (the loop's last pointer); f0 = -1.0f.
GT_FUNCTION(0x08A38FD4u, mProgress_construct_2, Word, (Game &game, Ptr<mProgress> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->f18 = 1.0f;
    self->method_table = methods_of_mProgress;
    self->f14 = 0u;
    self->f1C = 0u;
    self->f20 = 0u;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    self->f38 = 0u;
    self->f3C = 0u;
    self->f48 = 0u;
    self->f4C = 0u;
    self->f40 = -1.0f;
    self->f30 = 0u;
    self->fD0 = 0u;
    self->fD4 = 0u;
    for (u32 i = 0; i < 0x20u; ++i) self->f50[i] = 0u;
    return self + 0x80u;
}

GT_FUNCTION(0x08A390E4u, mProgress_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A390E4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = mProgress_holder_class(game);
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

GT_FUNCTION(0x08A39190u, func_08A39190, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A39198u, func_08A39198, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A391A0u, func_08A391A0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A391A8u, func_08A391A8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A391B0u, mProgress_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mProgress_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A391F0u, mProgress_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mProgress_take_or_empty(game, out, source);
}

// --- 0x08A39230: MProgress::warp (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A39230u, MProgress_warp, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mProgress_holder_from_2(game, &holder, source);
                                    const Ptr<Object_08A38BD4> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A38BD4(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3927C: MProgress::complete (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3927Cu, MProgress_complete, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mProgress_holder_from_2(game, &holder, source);
                                    const Ptr<Object_08A38B14> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A38B14(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// 0x08A393EC (size 0xD8): mProgress_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A393ECu, mProgress_new_object, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<mProgress> object = allocate_memory(game, 0xD8u, 4u);
    mProgress_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A3943Cu, mProgress_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mProgress> object = allocate_memory(game, 0xD8u, 0x4u);
    mProgress_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A3948Cu, mProgress_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mProgress_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A398B0u, mPipe_the_class, Word, (Game &game)) {
    return g_mpipe_class;
}

GT_FUNCTION(0x08A398BCu, mPipe_holder_class, Word, (Game &game)) {
    return mPipe_the_class(game);
}

GT_FUNCTION(0x08A398C4u, mPipe_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mpipe_class = result;
    return result;
}

GT_FUNCTION(0x08A398E8u, mPipe_forget_class, Word, (Game &game)) {
    g_mpipe_class = 0u;
    return ((data_pipe_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A398F4u, mPipe_construct, Void, (Game &game, Ptr<Object_08A398F4> self)) {
    {
        GT_FRAME(0x10u);
        {
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
            self->method_table = methods_of_mPipe;
        }
    }
    Class_08CD1E60_construct(game, address_of(self->f14));
}

// 0x08A39928: 0x08A76ACC(a0), the vtable 0x08CCC730 at +0, then a tail call of 0x08C1B4D8(a0 + 0x14).
GT_FUNCTION(0x08A39928u, mPipe_construct_2, Word, (Game &game, Ptr<Object_08A398F4> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mPipe;
    frame.close();
    return Class_08CD1E60_construct(game, address_of(self->f14));
}

GT_FUNCTION(0x08A3995Cu, mPipe_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_pipe_class_record, text_08CAD44C, 0x14Cu, 0x08A398C4u, 0x08A3A0E4u, 0x08A398E8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A399B8u, func_08A399B8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A399C0u, func_08A399C0, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A399C8u, func_08A399C8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A399D0u, func_08A399D0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A399D8u, mPipe_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A399D8_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mPipe_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A39A44u, mPipe_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A39A44_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mPipe_holder_class(game);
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

GT_FUNCTION(0x08A39AF0u, mPipe_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mPipe_take_or_empty(game, out, source);
}

// 0x08A39B30: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A39A44(a0, a1).
GT_FUNCTION(0x08A39B30u, mPipe_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mPipe_take_or_empty(game, self, other);
}

// 0x08A39BE0 (a0 = the object, a1 and a2 = the call's arguments): the object's lock at +0x124 is taken, 0x08C1B56C runs on its
// +0x14 with (a1, a2), the lock is released and v0 is 0x08C1B56C's answer.
GT_FUNCTION(0x08A39BE0u, read_buffer_locked, Word, (Game &game, Ptr<Object_08A39BE0> self, u32 argument1, u32 argument2)) {
    GT_FRAME(0x20u);
    const u32 lock = self + 0x124u;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 result = read_from_ring_buffer(game, address_of(self->ring_buffer), argument1, argument2);
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// 0x08A39CCC (size 0x14C): mPipe_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A39CCCu, mPipe_new_object, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A398F4> object = allocate_memory(game, 0x14Cu, 4u);
    mPipe_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A39D1Cu, mPipe_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A398F4> object = allocate_memory(game, 0x14Cu, 0x4u);
    mPipe_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A39D6Cu, mPipe_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mPipe_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A39DACu, mPipe_destroy_2, Word, (Game &game, Ptr<Object_08A398F4> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mPipe;
        Class_08CD1E60_destroy(game, address_of(self->f14));
    }
    return SlotObject_destroy(game, self + 0x0u);
}

GT_FUNCTION(0x08A39DE4u, mPipe_destroy, Word, (Game &game, Ptr<Object_08A398F4> self)) {
    self->method_table = methods_of_mPipe;
    {
        GT_FRAME(0x10u);
        Class_08CD1E60_destroy(game, address_of(self->f14));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A39E1Cu, mPipe_destroy_and_free, Void, (Game &game, Ptr<Object_08A398F4> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_of_mPipe;
            Class_08CD1E60_destroy(game, address_of(self->f14));
            SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
        }
    }
    free_memory(game, self);
}

// Formats into a 0x100-byte buffer and assigns the converted string to the output.
GT_FUNCTION(0x08A3A0F0u, MPipe_get, Void, (Game &game, u32 output, u32 pipe)) {
    GT_FRAME(0x140u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u8, local_10, 0x10u);
    mPipe_holder_from(game, &local_C, pipe);
    const Ptr<Object_08A39BE0> source = local_C;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 length = read_buffer_locked(game, source, address_of(local_10), 0x100u);
    gt_core_holder_destroy(game, &local_C);
    put8(game, frame.at(0u) + length + 0x10u, 0u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), &local_10, frame.at(1u));
    StringObject_make(game, &local_8, &local_4);
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
    }
}

GT_FUNCTION(0x08A3A2CCu, mMusic_the_class, Word, (Game &game)) {
    return g_mmusic_class;
}

GT_FUNCTION(0x08A3A2D8u, mMusic_holder_class, Word, (Game &game)) {
    return mMusic_the_class(game);
}

GT_FUNCTION(0x08A3A2E0u, mMusic_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mmusic_class = result;
    return result;
}

GT_FUNCTION(0x08A3A304u, mMusic_forget_class, Word, (Game &game)) {
    g_mmusic_class = 0u;
    return ((data_music_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3A310u, func_08A3A310, Word, (Game &game, Ptr<Object_08A3A310> self)) {
    return self->f1C;
}

GT_FUNCTION(0x08A3A318u, func_08A3A318, Word, (Game &game, Ptr<Object_08A3A310> self)) {
    return self->f24;
}

GT_FUNCTION(0x08A3A320u, func_08A3A320, Float, (Game &game, Ptr<Object_08A3A310> self)) {
    return self->f20;
}

GT_FUNCTION(0x08A3A328u, func_08A3A328, Word, (Game &game, Ptr<Object_08A3A328> self)) {
    return self->f2C;
}

GT_FUNCTION(0x08A3A330u, func_08A3A330, Void, (Game &game, Ptr<Object_08A3A330> self, float value)) {
    self->f20 = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08A3A338u, func_08A3A338, Void, (Game &game, Ptr<Object_08A3A338> self, u32 value)) {
    self->f24 = value;
}

GT_FUNCTION(0x08A3A340u, func_08A3A340, Void, (Game &game, Ptr<Object_08A3A340> self, u32 value)) {
    self->f1C = value;
}

GT_FUNCTION(0x08A3A7E4u, copy_member_holder, Void, (Game &game, u32 self, Ptr<Object_08A3A7E4_1> record)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, address_of(record->member_holder));
}

GT_FUNCTION(0x08A3A810u, copy_second_member_holder, Void, (Game &game, u32 self, Ptr<Object_08A3A810_1> record)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, address_of(record->second_member_holder));
}

GT_FUNCTION(0x08A3A83Cu, mMusic_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_music_class_record, text_08CAD510, 0x38u, 0x08A3A2E0u, 0x08A3B8B8u, 0x08A3A304u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A3A898u, mMusic_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A3A898_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mMusic_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A3A904u, func_08A3A904, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3A90Cu, func_08A3A90C, Void, (Game &game, Ptr<u32> target, u32 cell8)) {
    Holder_copy(game, target, cell8);
}

GT_FUNCTION(0x08A3A914u, func_08A3A914, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3A91Cu, func_08A3A91C, Word, (Game &game, Ptr<u32> target, Ptr<u32> source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3A924u, mMusic_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A3A924_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mMusic_holder_class(game);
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

GT_FUNCTION(0x08A3A9D0u, mMusic_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mMusic_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A3AA10u, mMusic_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mMusic_take_or_empty(game, self, argument_value);
}

// 0x08A3AA50 (a0 = this): 0x08A76ACC(this), vtable 0x08CBB9A0, word +0x1C = -1, float +0x20 = 1, byte +0x24 = 1, words +0x14
// / +0x18 / +0x28 = 0, byte +0x2C = 0; the members at +0x30 and +0x34 are built by 0x08A76AA0 (the second in a tail call).
GT_FUNCTION(0x08A3AA50u, mMusic_construct_2, Word, (Game &game, Ptr<mMusic> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mMusic;
    self->f1C = 0xFFFFFFFFu;
    self->f20 = 1.0f;
    self->f24 = 1u;
    self->source = 0u;
    self->playback_handle = 0u;
    self->fade_time = 0.0f;
    self->f2C = 0u;
    Holder_make_empty(game, self + 0x30u);
    frame.close();
    return Holder_make_empty(game, self + 0x34u);
}

GT_FUNCTION(0x08A3AB20u, mMusic_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mMusic> object = allocate_memory(game, 0x38u, 0x4u);
    mMusic_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

// --- 0x08A3ABF4: MMusic::unload (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3ABF4u, MMusic_unload, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMusic_holder_from(game, &holder, source);
                                    const Ptr<mMusic> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    unload_source(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// 0x08A3AE10 (size 0x38): mMusic_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A3AE10u, mMusic_new_object_2, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<mMusic> object = allocate_memory(game, 0x38u, 4u);
    mMusic_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

// 0x08A3AEE8 (a0 = this): the vtable word at +0, 0x08A3A6FC(this), the two members +0x34 and +0x30 destroyed, the
// base destructor at +0, then the release of the whole object in a tail call.
GT_FUNCTION(0x08A3AEE8u, mMusic_destroy_and_free, Void, (Game &game, Ptr<mMusic> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_of_mMusic;
    unload_source(game, self);
    gt_core_holder_destroy(game, self + 0x34u);
    gt_core_holder_destroy(game, address_of(self->core_holder));
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    frame.close();
    free_memory(game, self);
}

// apply_held_value_to_music(this, a, n, holder): for n > 0, func_08A3A340(the object mMusic_holder_from gives, the value of
// holder's object's virtual +0x3C).
GT_FUNCTION(0x08A3AF3Cu, apply_held_value_to_music, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_08A3AF3C_3> holder)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mMusic_holder_from(game, &local_0, source);
    const Ptr<Object_08A3A340> target = local_0;
    if (target == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08A3AF3C_object> object = holder->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f3C, {object}).v0;
    (void)func_08A3A340(game, target, value);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A3B1E0u, mMusic_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mMusic_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x08A3B5CC (a0 = object): a registration function. Asks the object's virtual +0x108 for a string through a stack slot (0x08B85EB8 builds
// the name 0x08CAD544), drops the string, swaps the counted object at +0x38 for the one 0x08A76A94 answers (0x08A5BA08 counts a use of the
// new one, 0x08A5B930 drops the old), then registers handlers on the object: one 0x08B8850C call, 18 name/handler pairs through 0x08B87108
// and four name/handler/handler triples through 0x08B878E8. v0 = the last call's result.
GT_FUNCTION(0x08A3B5CCu, mMusic_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    static const u32 pairs[][2] = {
        {text_08CAD590, 0x08A3BD88u},
        {text_08CAD598, 0x08A3ABF4u},
        {text_08CAD5A0, 0x08A3BCB4u},
        {text_08CAD5A8, 0x08A3C6B8u},
        {text_08CAD5B0, 0x08A3C930u},
        {text_08CAD5BC, 0x08A3BBE0u},
        {text_08CAD5C4, 0x08A3BB0Cu},
        {text_08CAD5D0, 0x08A3AC40u},
        {text_08CAD5D8, 0x08A3ACDCu},
        {text_08CAD5E0, 0x08A3B9E8u},
        {text_08CAD5E8, 0x08A3B8C4u},
        {text_08CAD5F8, 0x08A3AD70u},
        {text_08CAD600, 0x08A3B220u},
        {text_08CAD60C, 0x08A3B2A8u},
        {text_08CAD618, 0x08A3C544u},
        {text_08CAD624, 0x08A3BE8Cu},
        {text_08CAD630, 0x08A3B4B4u},
    };
    static const u32 triples[][3] = {
        {text_08CAD644, 0x08A3B0D8u, 0x08A3AF3Cu},
        {text_08CAD64C, 0x08A3B050u, 0x08A3B540u},
        {text_08CAD654, 0x08A3AFC8u, 0x08A3B428u},
        {text_08CAD65C, 0x08A3B160u, 0x08A3AB70u},
    };
    GT_FRAME(0x20u);
    const u32 handler = self->method_table->registration_method;
    String_from_text(game, frame.at(4), text_08CAD544, frame.at(1));
    call_pointer(game, handler, {self, frame.at(4)});
    const u32 text = word(game, frame.at(4));
    if (text - 0xCu != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, text - 0xCu);
    }
    const Ptr<Object_08808D54> replacement = hObject_the_class(game);
    if (replacement != 0u) gt_core_object_retain_weak(game, replacement);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, replacement);
    u32 result = register_method_by_symbol(game, self, &g_method_symbol, 0x08A3B1E0u);
    for (const auto &entry : pairs) result = register_native_method(game, self, entry[0], entry[1]);
    for (const auto &entry : triples) result = register_attribute(game, self, entry[0], entry[1], entry[2]);
    return result;
}

} // namespace gt::game
