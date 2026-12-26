// Structured rewrites of functions from 08BED6FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BED6FC {

using namespace gt::game::structured;

namespace {

// A pointer to member function applied to an object: `delta` >> 1 adjusts the object, and its low bit says that `offset` is a
// slot in the adjusted object's vtable instead of the function itself.
struct MemberCall_663 {
    u32 object;
    u32 function;
};
static MemberCall_663 member_call_663(Runtime &rt, u32 object, u32 offset, u32 delta) {
    const u32 adjusted = object + static_cast<u32>(signed_of(delta) >> 1);
    return {adjusted, (delta & 1u) != 0u ? word(rt, word(rt, adjusted) + offset) : offset};
}
// Drops the reference of the string whose character pointer is in `holder` (the shared empty string is left alone).
static void release_string_663(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 scratch) {
    constexpr u32 empty_string = 0x08D74FD0u;
    const u32 text = word(rt, holder);
    const u32 header = text - 0xCu;
    if (header == empty_string) {
        give(ctx, empty_string);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08BED6FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BED6FC;

// Inserts `element` at `position` in a vector {begin, end, capacity} of 0x30-byte elements: appends in place when there is room
// and the position is the end, else 0x08BED390 does it. Returns the address of the inserted element.
GT_FUNCTION(0x08BED6FCu, func_08BED6FC, Word, (Game &game, u32 vector, u32 position, u32 element)) {
    Frame frame(game, 0x10u);
    // The position as a byte offset (index * 0x30), kept because the storage may move.
    const u32 offset = (position - word(game, vector)) & ~0xFu;
    const u32 end = word(game, vector + 4u);
    const u32 capacity = word(game, vector + 8u);
    if (end == capacity || position != end) {
        func_08BED390(game, vector, position, element);
    } else if (end == 0u) {
        put(game, vector + 4u, 0x30u);
    } else {
        const u32 field_04 = word(game, element + 4u);
        const u32 field_0C = word(game, element + 0xCu);
        const u32 field_10 = word(game, element + 0x10u);
        const u32 field_08 = word(game, element + 8u);
        const u32 field_14 = word(game, element + 0x14u);
        const u32 field_18 = word(game, element + 0x18u);
        const u32 field_1C = word(game, element + 0x1Cu);
        put(game, end + 4u, field_04);
        put(game, end + 8u, field_08);
        put(game, end + 0xCu, field_0C);
        put(game, end + 0x10u, field_10);
        put(game, end + 0x14u, field_14);
        put(game, end + 0x18u, field_18);
        put(game, end + 0x1Cu, field_1C);
        put(game, end, 0x08CCDE00u);  // vtable
        for (u32 field = 0x20u; field < 0x30u; field += 4u) put(game, end + field, word(game, element + field));
        put(game, vector + 4u, word(game, vector + 4u) + 0x30u);
    }
    return word(game, vector) + offset;
}

// Makes a 0x18-byte object (vtable 0x08CCE118, +0x14 = the fifth argument), wraps it in a counted pointer and hands that to
// 0x08A7C5C8 for `owner`.
GT_FUNCTION(0x08BEEB08u, func_08BEEB08, Void, (Game &game, u32 owner, u32 a1, u32, u32, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 record = frame.at(8u);
    func_08A69B3C(game, record, a1);
    const u32 object = func_08A5BC20(game, 0x18u, 4u);
    func_08A98220(game, object, record);
    put(game, object, 0x08CCE118u);
    put(game, object + 0x14u, value);
    func_08A69D68(game, record);
    put(game, frame.at(0u), object);
    func_08A5D414(game, frame.at(4u), frame.at(0u));
    func_08A7C5C8(game, owner, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));
}

// Stores in *out what 0x08BEEC3C answers for the other three arguments, and returns it.
GT_FUNCTION(0x08BEECE8u, func_08BEECE8, Word, (Game &game, u32 out, u32 a1, u32 a2, u32)) {
    Frame frame(game, 0x10u);
    const u32 result = func_08BEEC3C(game, a1, a2);
    put(game, out, result);
    return result;
}

// basic_string::replace(position, erase, count, fill): checks the new length, lets 0x08B8634C make room and writes `count`
// copies of the character. Returns the string.
GT_FUNCTION(0x08BEFC38u, func_08BEFC38, Void, (Game &game, u32 string, u32 position, u32 erase, u32 count, u32 a4)) {
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(a4)));
    Frame frame(game, 0x20u);
    const u32 length = word(game, word(game, string) - 0xCu);
    if (0x3FFFFFFCu - (length - erase) < count) func_08B5ADDC(game, 0x08CA3938u);  // length error
    func_08B8634C(game, string, position, erase, count);
    if (count != 0u) {
        const u32 destination = word(game, string) + position;
        if (count == 1u) {
            put8(game, destination, fill);
        } else {
            gt_libc_memset(game, destination, fill, count);
        }
    }
}

// Runs two member functions of `self` (+0x14/+0x18, then +0x1C/+0x20) starting at the object *source, builds a string from the
// second answer and its word at +0x10, and assigns it to `destination`.
GT_FUNCTION(0x08BF0784u, func_08BF0784, Word, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x40u);
    const u32 delta = word(game, self + 0x18u);
    const u32 base = word(game, source);
    const u32 offset = word(game, self + 0x14u);
    const MemberCall_663 first = member_call_663(game, base, offset, delta);
    const u32 value = call_pointer(game, first.function, {first.object, offset, base, delta}).v0;
    const u32 second_delta = word(game, self + 0x20u);
    const MemberCall_663 second = member_call_663(game, value, word(game, self + 0x1Cu), second_delta);
    const u32 selected = call_pointer(game, second.function, {second.object, value}).v0;
    const u32 local = frame.at(0x10u);
    func_0896418C(game, local, selected);
    const u32 field_10 = word(game, selected + 0x10u);
    put(game, frame.at(0x20u), field_10);
    func_08BEFE64(game, frame.at(0u), local);
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Fills `count` records of 0x24 bytes from `record` on with a copy of the 0x24-byte block (nine floats). A null record is skipped.
GT_FUNCTION(0x08BF0FB4u, func_08BF0FB4, Void, (Game &game, u32 record, u32 count, u32 block)) {
    for (u32 index = 0u; index != count; ++index, record += 0x24u) {
        if (record == 0u) continue;
        for (u32 offset = 0u; offset <= 0x20u; offset += 4u) put(game, record + offset, word(game, block + offset));
    }
}

// Reads a float from `source`, passes it through the member functions at self+0x14/+0x18 (on *holder) and self+0x1C/+0x20,
// makes a string of the answer and assigns it to `out`.
GT_FUNCTION(0x08BF28C0u, func_08BF28C0, Word, (Game &game, u32 self, u32 out, u32 holder, u32, u32 source)) {
    Frame frame(game, 0x30u);
    const float amount = func_08AA2898(game, source);
    const u32 delta = word(game, self + 0x18u);
    const u32 base = word(game, holder);
    const u32 offset = word(game, self + 0x14u);
    const MemberCall_663 first = member_call_663(game, base, offset, delta);
    const u32 part = call_pointer(game, first.function, {first.object, delta, offset, first.function}).v0;
    const u32 second_delta = word(game, self + 0x20u);
    const MemberCall_663 second = member_call_663(game, part, word(game, self + 0x1Cu), second_delta);
    const u32 value = call_pointer(game, second.function, {second.object, part}, {amount}).v0;
    func_08B8C564(game, frame.at(0u), value);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Runs the member function at self+0x14/+0x18 on *holder, has the one at self+0x1C/+0x20 write a string from its answer,
// converts that string and assigns the result to `out`.
GT_FUNCTION(0x08BF2C58u, func_08BF2C58, Void, (Game &game, u32 self, u32 out, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 delta = word(game, self + 0x18u);
    const u32 base = word(game, holder);
    const u32 offset = word(game, self + 0x14u);
    const MemberCall_663 first = member_call_663(game, base, offset, delta);
    const u32 part = call_pointer(game, first.function, {first.object, offset, base}).v0;
    const u32 second_delta = word(game, self + 0x20u);
    const MemberCall_663 second = member_call_663(game, part, word(game, self + 0x1Cu), second_delta);
    const u32 text = frame.at(4u);
    const u32 converted = frame.at(8u);
    call_pointer(game, second.function, {text, second.object, part});
    func_08BE9EEC(game, converted, text);
    if (out != converted) gt_core_holder_reset(game, out, word(game, converted));
    gt_core_holder_destroy(game, converted);
    release_string_663(game.rt, game.ctx, text, frame.at(0u));
}

// Inserts the 0x28-byte record `source` at `position` in a vector {begin, end, capacity}: appends in place when there is room
// and the position is the end, else 0x08BF5120 does it. Returns the address of the inserted element.
GT_FUNCTION(0x08BF5450u, func_08BF5450, Word, (Game &game, u32 vector, u32 position, u32 source)) {
    Frame frame(game, 0x10u);
    // The position as a byte offset (index * 0x28), kept because the storage may move.
    const u32 offset = (position - word(game, vector)) & ~7u;
    const u32 end = word(game, vector + 4u);
    const u32 capacity = word(game, vector + 8u);
    if (end == capacity || end != position) {
        func_08BF5120(game, vector, position, source);
    } else if (end == 0u) {
        put(game, vector + 4u, 0x28u);
    } else {
        const u32 field_04 = word(game, source + 4u);
        const u32 field_0C = word(game, source + 0xCu);
        const u32 field_10 = word(game, source + 0x10u);
        const u32 field_08 = word(game, source + 8u);
        const u32 field_14 = word(game, source + 0x14u);
        const u32 field_18 = word(game, source + 0x18u);
        const u32 field_1C = word(game, source + 0x1Cu);
        put(game, end + 4u, field_04);
        put(game, end + 8u, field_08);
        put(game, end + 0xCu, field_0C);
        put(game, end + 0x10u, field_10);
        put(game, end + 0x14u, field_14);
        put(game, end + 0x18u, field_18);
        put(game, end + 0x1Cu, field_1C);
        const u32 field_24 = word(game, source + 0x24u);
        const u32 field_20 = word(game, source + 0x20u);
        put(game, end, 0x08CCE6E0u);  // vtable
        put(game, end + 0x24u, field_24);
        put(game, end + 0x20u, field_20);
        put(game, vector + 4u, word(game, vector + 4u) + 0x28u);
    }
    return word(game, vector) + offset;
}

// Runs the member function at self+0x14/+0x18 on *holder, then the one at self+0x1C/+0x20 on its answer, makes a string of
// that, converts it and assigns the result to `out`.
GT_FUNCTION(0x08BF6B98u, func_08BF6B98, Void, (Game &game, u32 self, u32 out, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 delta = word(game, self + 0x18u);
    const u32 base = word(game, holder);
    const u32 offset = word(game, self + 0x14u);
    const MemberCall_663 first = member_call_663(game, base, offset, delta);
    const u32 part = call_pointer(game, first.function, {first.object, offset, base}).v0;
    const u32 second_delta = word(game, self + 0x20u);
    const MemberCall_663 second = member_call_663(game, part, word(game, self + 0x1Cu), second_delta);
    const u32 value = call_pointer(game, second.function, {second.object, second_delta, part}).v0;
    const u32 text = frame.at(4u);
    const u32 converted = frame.at(8u);
    func_08B88F44(game, text, value);
    func_08BE9EEC(game, converted, text);
    if (out != converted) gt_core_holder_reset(game, out, word(game, converted));
    gt_core_holder_destroy(game, converted);
    release_string_663(game.rt, game.ctx, text, frame.at(0u));
}

} // namespace gt::game
