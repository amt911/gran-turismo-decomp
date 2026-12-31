// Structured rewrites of functions from 08A32678 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A32678 {

using namespace gt::game::structured;

namespace {

// The float that an object's virtual +0x54 answers (v0 holds the method while it runs).
static float float_method_089(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 method = word(rt, word(rt, object) + 0x54u);
    give(ctx, method);
    return call_float(rt, ctx, method, {object});
}

} // namespace

} // namespace st_08A32678
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A32678;

// Script method with (-, source, argument count, argument array): builds a target from source and passes it two values read from
// args[0] (virtuals +0xDC and +0xD8) and a flag, which is 0 only when a second argument exists and its integer is not 1.
GT_FUNCTION(0x08A32678u, mXml_parse, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_08A32678_3> args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (count <= 0) return;
    if (count >= 2) {
        convert_to_integer_2(game, &local_4, args + 4u);
        const Ptr<Object_0881B068> entry = local_4;
        if (entry == 0u) gt_core_null_object_check(game);
        func_08A855E8(game, entry);
        gt_core_holder_destroy(game, &local_4);
    }
    mXml_holder_from(game, &local_0, source);
    const Ptr<Object_08A32350> target = local_0;
    if (target == 0u) gt_core_null_object_check(game);
    u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, object, 0xD8u, {object}).v0;
    parse_document_with_callbacks(game, target, first, second);
    gt_core_holder_destroy(game, &local_0);
}

// Initialiser of a script class (self): calls its virtual +0x108 with a temporary name, stores a weakly held object at +0x38
// and registers its members.
GT_FUNCTION(0x08A32BF4u, mXml_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 method = self->method_table->registration_method;
    String_from_text(game, frame.at(4u), text_08CACBA8, frame.at(1u));
    call_pointer(game, method, {self, frame.at(4u)});
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {  // not the shared empty string
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> object = hObject_the_class(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, object);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A32AE4u);
    register_native_method(game, self, text_08CACC0C, 0x08A32678u);
    return register_attribute_with_one_handler(game, self, text_08CACC14, 0x08A327A4u, 0u);
}

// Script method (-, self, argument count, argument array): calls 08A34FB8 on self's object with the value made from args[0] and
// a float taken from args[1] (1.0 when absent).
GT_FUNCTION(0x08A36240u, MSound_fadeInMusic, Void, (Game &game, u32, u32 self, s32 count, Ptr<Object_08A36240_3> args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    if (count <= 0) return;
    float amount = 1.0f;
    if (count >= 2) {
        const u32 object = args->f4;
        if (object == 0u) gt_core_null_object_check(game);
        amount = float_method_089(game.rt, game.ctx, object);
    }
    const u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {frame.at(8u), object});
    mSound_holder_from_2(game, &local_4, self);
    const Ptr<Object_08A34FB8> target = local_4;
    if (target == 0u) gt_core_null_object_check(game);
    fade_in_music(game, target, word(game, frame.at(8u)), amount);
    gt_core_holder_destroy(game, &local_4);
    const u32 text = word(game, frame.at(8u));
    const u32 header = text - 0xCu;
      // the shared empty string
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
}

// Constructor (self): base constructor, vtable 0x08CD17F0, a new block at +0x14 and at +0x18 the descriptor 0x08D77168, which
// is set up once (guard byte 0x08D77160).
GT_FUNCTION(0x08A37B88u, mRecorder_construct, Void, (Game &game, Ptr<mRecorder> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRecorder;
    self->f14 = static_cast<u32>(operator_new(game, 1u));
    const Ptr<s8> guard = &g_m_recorder_is_ready;
    const Ptr<Object_08C1B394> descriptor = &g_m_recorder_instance;
    const bool ready = *guard != 0;
    if (!ready && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        descriptor->method_table = methods_08CD1E30;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    self->f18 = descriptor;
}

// Script method (destination holder, -, argument count, argument array) with two or more arguments: makes the integer
// first + f(second - first), where f is 0x08B1ECFC, and stores it in the destination.
GT_FUNCTION(0x08A38304u, MRandom_getValue, Void, (Game &game, u32 destination, u32, s32 count, u32 args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (count < 2) return;
    convert_to_integer_2(game, &local_8, args);
    Ptr<Object_0881B068> object = local_8;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = func_08A855E8(game, object);
    gt_core_holder_destroy(game, &local_8);
    convert_to_integer_2(game, &local_4, args + 4u);
    object = local_4;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 span = func_08A855E8(game, object) - first;
    gt_core_holder_destroy(game, &local_4);
    const float offset = get_random_scaled_float(game, static_cast<float>(signed_of(span)));
    const float sum = offset + static_cast<float>(signed_of(first));
    adhoc_new_integer_object(game, address_of(local_0), static_cast<u32>(gt::trunc_word(sum)));
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// Script method (destination holder, source, argument count, argument array): evaluates the source's curve (08B1EFBC) between
// two floats, args[0] and args[1] when given, else 0 and 1, and stores the answer as a float object in the destination.
GT_FUNCTION(0x08A386E8u, MRandom_getMTFloat, Word, (Game &game, u32 destination, u32 source, s32 count, u32 args)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    if (count >= 2) {
        construct_entry_and_assign(game, &local_14, args);
        u32 object = local_14;
        if (object == 0u) gt_core_null_object_check(game);
        const float from = float_method_089(game.rt, game.ctx, object);
        gt_core_holder_destroy(game, &local_14);
        construct_entry_and_assign(game, &local_10, args + 4u);
        object = local_10;
        if (object == 0u) gt_core_null_object_check(game);
        const float to = float_method_089(game.rt, game.ctx, object);
        gt_core_holder_destroy(game, &local_10);
        mRandom_holder_from(game, &local_8, source);
        const Ptr<Object_08A386E8_curve> curve = local_8;
        if (curve == 0u) gt_core_null_object_check(game);
        const float answer = get_random_float_in_range_2(game, address_of(curve->f14), from, to);
        adhoc_new_float_object(game, address_of(local_C), answer);
        if (destination != address_of(local_C)) gt_core_holder_reset(game, destination, local_C);
        gt_core_holder_destroy(game, &local_C);
        return gt_core_holder_destroy(game, &local_8);
    } else {
        mRandom_holder_from(game, &local_0, source);
        const Ptr<Object_08A386E8_curve_v2> curve = local_0;
        if (curve == 0u) gt_core_null_object_check(game);
        const float answer = get_random_float_in_range_2(game, address_of(curve->f14), 0.0f, 1.0f);
        adhoc_new_float_object(game, address_of(local_4), answer);
        if (destination != address_of(local_4)) gt_core_holder_reset(game, destination, local_4);
        gt_core_holder_destroy(game, &local_4);
        return gt_core_holder_destroy(game, &local_0);
    }
}

// Script method (-, self, argument count, argument array): calls 08A38F98 on self's object with two floats: (0, 1) by default,
// (0, args[0]) with one argument, (args[0], args[1]) with two or more.
GT_FUNCTION(0x08A392C8u, MProgress_setRange, Word, (Game &game, u32, u32 self, s32 count, Ptr<Object_08A392C8_3> args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    float from = 0.0f;
    float to = 1.0f;
    if (count == 1) {
        const u32 object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        to = float_method_089(game.rt, game.ctx, object);
    } else if (count >= 2) {
        u32 object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        from = float_method_089(game.rt, game.ctx, object);
        object = args->f4;
        if (object == 0u) gt_core_null_object_check(game);
        to = float_method_089(game.rt, game.ctx, object);
    }
    mProgress_holder_from_2(game, &local_0, self);
    const Ptr<Object_08A38BE0> target = local_0;
    if (target == 0u) gt_core_null_object_check(game);
    set_range(game, target, from, to);
    return gt_core_holder_destroy(game, &local_0);
}

// Writes the string (a1) into the object's (a0) 0x100-byte buffer at +0x14 (used count at +0x20, lock at +0x124), in pieces
// as room appears, sleeping between attempts; gives up after ten rounds.
GT_FUNCTION(0x08A39E64u, write_string_with_retry, Void, (Game &game, Ptr<Object_08A39E64> self, Ptr<u8> text)) {
    const u32 lock = self + 0x124u;
    {
        GT_FRAME(0x30u);
        s32 remaining = signed_of(gt_libc_strlen(game, text));
        bool finished = false;
        for (u32 round = 0u; round < 10u && !finished; ++round) {
            const s32 room = signed_of(0x100u - self->string_buffer.used_count);
            if (room > 0) {
                if (room >= remaining) {
                    gt_libc_page_heap_heap_lock(game, lock);
                    write_to_ring_buffer(game, address_of(self->string_buffer), text, static_cast<u32>(remaining));
                    gt_libc_page_heap_heap_unlock(game, lock);
                    finished = true;
                    continue;
                }
                remaining -= room;
                const u32 size = static_cast<u32>(room);
                const Ptr<u8> copy = static_cast<u32>(gt_libc_malloc(game, size));
                libc_strncpy(game, copy, text, size);
                gt_libc_page_heap_heap_lock(game, lock);
                write_to_ring_buffer(game, address_of(self->string_buffer), copy, size);
                gt_libc_page_heap_heap_unlock(game, lock);
                gt_libc_free(game, copy);
                text += size;
            }
            sleep_microseconds(game, 0x4E20u);
        }
        if (!finished) return;
    }
    sleep_microseconds(game, 0x4E20u);
}

// Script method (-, self, argument count, argument array): calls 08A3A4CC on self's object with the float of args[0]
// (0.0 without arguments).
GT_FUNCTION(0x08A3AC40u, MMusic_stop, Word, (Game &game, u32, u32 self, s32 count, Ptr<Object_08A3AC40_3> args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    float amount = 0.0f;
    if (count > 0) {
        const u32 object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        amount = float_method_089(game.rt, game.ctx, object);
    }
    mMusic_holder_from(game, &local_0, self);
    const Ptr<mMusic> target = local_0;
    if (target == 0u) gt_core_null_object_check(game);
    stop_playback_2(game, target, amount);
    return gt_core_holder_destroy(game, &local_0);
}

// (object, count, data, first holder, second holder): with count 0 resets the holders at +0x30 / +0x34 and returns 1; else,
// if the link at +0x18 exists, assigns the two holders, passes count and data to the link and returns 1; else returns 0.
GT_FUNCTION(0x08A3B330u, set_data_and_holders, Void, (Game &game, Ptr<Object_08A3B330> object, u32 count, u32 data, Ptr<Object_08A3B330_3> first_source, Ptr<Object_08A3B330_4> second_source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 first_slot = object + 0x30u;
    const u32 second_slot = object + 0x34u;
    if (count == 0u) {
        Holder_copy_2(game, address_of(local_4), &g_empty_holder);
        if (first_slot != address_of(local_4)) gt_core_holder_reset(game, first_slot, local_4);
        gt_core_holder_destroy(game, &local_4);
        Holder_copy_2(game, address_of(local_0), &g_empty_holder);
        if (second_slot != address_of(local_0)) gt_core_holder_reset(game, second_slot, local_0);
        gt_core_holder_destroy(game, &local_0);
    } else {
        const u32 link = object->link;
        if (link == 0u) return;
        if (first_slot != first_source) gt_core_holder_reset(game, first_slot, first_source->holder);
        if (second_slot != second_source) gt_core_holder_reset(game, second_slot, second_source->holder);
        pass_count_and_data_to_link(game, link, count, data);
    }
}

} // namespace gt::game
