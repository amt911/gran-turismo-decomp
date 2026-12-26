// Structured rewrites of functions from 08C31FB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C31FB4 {

using namespace gt::game::structured;

namespace {

// Resolves a { entry, adjust } member function pointer on `object` (already adjusted): an odd adjust means `entry` is a
// vtable offset. The virtual case leaves the slot address in v0, as the original does.
static u32 member_function_669(Runtime &rt, AllegrexContext &ctx, u32 object, u32 adjust, u32 entry) {
    if ((adjust & 1u) == 0u) return entry;
    const u32 slot = word(rt, object) + entry;
    give(ctx, slot);
    return word(rt, slot);
}
// Compares two reference-counted strings (length at data - 0xC): negative when left sorts before right.
static s32 compare_strings_669(Runtime &rt, AllegrexContext &ctx, u32 left, u32 right, u32 left_length, u32 right_length) {
    const u32 shorter = right_length < left_length ? right_length : left_length;
    const s32 difference = signed_of(call(rt, ctx, guest::memcmp, {left, right, shorter}));
    return difference != 0 ? difference : signed_of(left_length - right_length);
}

} // namespace

} // namespace st_08C31FB4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C31FB4;

// Reads two values from the source holder (virtual +0xD8, +0xDC), hands the first to 0x08C31A00(target, value) and
// tail-calls virtual +0x10C of the target's member at +4 with (second, first). a1 = target, a2 = source holder.
GT_FUNCTION(0x08C31FB4u, func_08C31FB4, Word, (Game &game, u32, u32 target, u32 source)) {
    u32 destination, method, first, second;
    {
        Frame frame(game, 0x20u);
        u32 object = word(game, source);
        if (object == 0u) gt_core_null_object_check(game);
        first = call_virtual(game, object, 0xD8u, {object}).v0;
        func_08C31A00(game, target, first);
        object = word(game, source);
        if (object == 0u) gt_core_null_object_check(game);
        second = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
        destination = word(game, target + 4u);
        if (destination == 0u) gt_core_null_object_check(game);
        method = word(game, word(game, destination) + 0x10Cu);
    }
    return call_pointer(game, method, {destination, second, first}).v0;
}

// Calls the member function at this+0x14 on *a2, then the one at this+0x1C on its result to get a string, converts it
// with 0x08BE9EEC and stores the holder in a1. a0 = this.
GT_FUNCTION(0x08C37320u, func_08C37320, Void, (Game &game, u32 self, u32 output, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 adjust = word(game, self + 0x18u);
    const u32 base = word(game, holder);
    const u32 entry = word(game, self + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 getter = member_function_669(game.rt, game.ctx, object, adjust, entry);
    const u32 answer = call_pointer(game, getter, {object, entry, base}).v0;
    const u32 next_adjust = word(game, self + 0x20u);
    const u32 next_object = answer + static_cast<u32>(signed_of(next_adjust) >> 1);
    const u32 next = member_function_669(game.rt, game.ctx, next_object, next_adjust, word(game, self + 0x1Cu));
    low_word_before(game, (next_adjust & 1u) != 0u ? next_object : 0u);
    call_address(game, next, {frame.at(4u), next_object, answer});
    func_08BE9EEC(game, frame.at(8u), frame.at(4u));
    if (output != frame.at(8u)) gt_core_holder_reset(game, output, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    const u32 text = word(game, frame.at(4u));
    const u32 block = text - 0xCu;
    if (block == 0x08D74FD0u) {
        return;
    }
    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, block);
}

// Gets a pair from 0x08AA2854(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
GT_FUNCTION(0x08C38048u, func_08C38048, Word, (Game &game, u32 self, u32, u32 holder, u32, u32 key)) {
    u64 pair;
    u32 result, next_object, next;
    {
        Frame frame(game, 0x20u);
        pair = func_08AA2854(game, key);
        const u32 adjust = word(game, self + 0x18u);
        const u32 base = word(game, holder);
        const u32 entry = word(game, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(game.rt, game.ctx, object, adjust, entry);
        result = call_address(game, getter, {object, adjust, entry, getter}).v0;
        const u32 next_adjust = word(game, self + 0x20u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(game.rt, game.ctx, next_object, next_adjust, word(game, self + 0x1Cu));
    }
    return call_address(game, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)}).v0;
}

// Gets a float from 0x08AA2898(t0), calls the member function at this+0x14 on *a2 and ends in the one at this+0x1C on
// its result with (result) and the float. a0 = this.
GT_FUNCTION(0x08C38110u, func_08C38110, Word, (Game &game, u32 self, u32, u32 holder, u32, u32 key)) {
    float value;
    u32 result, next_object, next;
    {
        Frame frame(game, 0x20u);
        value = func_08AA2898(game, key);
        const u32 adjust = word(game, self + 0x18u);
        const u32 base = word(game, holder);
        const u32 entry = word(game, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(game.rt, game.ctx, object, adjust, entry);
        result = call_address(game, getter, {object, adjust, entry, getter}).v0;
        const u32 next_adjust = word(game, self + 0x20u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(game.rt, game.ctx, next_object, next_adjust, word(game, self + 0x1Cu));
    }
    return call_address(game, next, {next_object, result}, {value}).v0;
}

// Gets a pair from 0x08AA28DC(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
GT_FUNCTION(0x08C381C8u, func_08C381C8, Word, (Game &game, u32 self, u32, u32 holder, u32, u32 key)) {
    u64 pair;
    u32 result, next_object, next;
    {
        Frame frame(game, 0x20u);
        pair = func_08AA28DC(game, key);
        const u32 adjust = word(game, self + 0x18u);
        const u32 base = word(game, holder);
        const u32 entry = word(game, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(game.rt, game.ctx, object, adjust, entry);
        result = call_address(game, getter, {object, adjust, entry, getter}).v0;
        const u32 next_adjust = word(game, self + 0x20u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(game.rt, game.ctx, next_object, next_adjust, word(game, self + 0x1Cu));
    }
    return call_address(game, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)}).v0;
}

// Gets a pair from 0x08AA29EC(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
GT_FUNCTION(0x08C384B8u, func_08C384B8, Word, (Game &game, u32 self, u32, u32 holder, u32, u32 key)) {
    u64 pair;
    u32 result, next_object, next;
    {
        Frame frame(game, 0x20u);
        pair = func_08AA29EC(game, key);
        const u32 adjust = word(game, self + 0x18u);
        const u32 base = word(game, holder);
        const u32 entry = word(game, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(game.rt, game.ctx, object, adjust, entry);
        result = call_address(game, getter, {object, adjust, entry, getter}).v0;
        const u32 next_adjust = word(game, self + 0x20u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(game.rt, game.ctx, next_object, next_adjust, word(game, self + 0x1Cu));
    }
    return call_address(game, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)}).v0;
}

// Destructor: sets vtable 0x08CD5E30, destroys the holder at +0xC and the base, then tail-calls 0x08A5BC54(this, 0x14, 4).
GT_FUNCTION(0x08C3BDB0u, func_08C3BDB0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD5E30u);
        gt_core_holder_destroy(game, self + 0xCu);
        func_08A5BB5C(game, self);
    }
    func_08A5BC54(game, self);
}

// Constructor: base 0x08B1E334(this, a1, a2 & 0xFF), vtable 0x08CD1DB8, field_14 = 0, then tail-calls 0x08B1E1C0(this).
GT_FUNCTION(0x08C3C1F4u, func_08C3C1F4, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        func_08B1E334(game, self, a1, a2 & 0xFFu);
        put(game, self, 0x08CD1DB8u);
        put(game, self + 0x14u, 0u);
    }
    func_08B1E1C0(game, self);
}

// Tail-calls virtual +8 of the object at this+0x14; returns 0 when there is none. a0 = this.
GT_FUNCTION(0x08C3CEDCu, func_08C3CEDC, Word, (Game &game, u32 a0)) {
    const u32 child = word(game, a0 + 0x14u);
    if (child == 0u) {
        return 0u;
    }
    const u32 table = word(game, child);
    low_word_before(game, table);
    return call_address(game, word(game, table + 8u), {child}).v0;
}

// Erases [first, end_of_range) from the buffer: moves the tail down and shrinks the length at +4 by the span in
// whole words. a0 = object, a1 = first, a2 = end of the erased range. Returns first.
GT_FUNCTION(0x08C3D0C8u, func_08C3D0C8, Void, (Game &game, u32 object, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    gt_libc_memmove(game, first, second, word(game, object + 4u) - second);
    const u32 span = (second - first) & ~3u;
    put(game, object + 4u, word(game, object + 4u) - span);
}

} // namespace gt::game
