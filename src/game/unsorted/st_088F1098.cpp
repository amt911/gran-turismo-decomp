// Structured rewrites of functions from 088F1098 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F1098 {

using namespace gt::game::structured;

namespace {

// Ends the check of 0x088F13A4: sets or clears bit 1 of the flag byte at object+0x4F and returns the object's word +0.
static void finish_check_741(Runtime &rt, AllegrexContext &ctx, u32 object, bool set) {
    const u32 flags = u8_at(rt, object + 0x4Fu);
    put8(rt, object + 0x4Fu, set ? flags | 2u : with_bit_field(flags, 0u, 1u, 1u));
    give(ctx, word(rt, object));
}

} // namespace

// Checks entry count-1 of the owner's table for the object and updates bit 1 of the object's flag byte at +0x4F.
// Arguments: object, owner (table at +0x10), value, count. Returns the object's word +0, or 0 for a count of 0.
void func_088F13A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x088F1288u, {self, owner, value, count});
    if (count == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 index = count - 1u;
    const u32 table = word(rt, owner + 0x10u);
    u32 kind = 0u;
    if (index < 8u) kind = u8_at(rt, table + index * 8u + 0x24u);
    if (call(rt, ctx, 0x088EF910u, {word(rt, owner + 0x18u), 0u, 0u, index}) == 0u) {
        give(ctx, word(rt, self));
        return;
    }
    if (u8_at(rt, table + 0x6Bu) == 0u) {
        finish_check_741(rt, ctx, self, true);
        return;
    }
    const u32 object = call(rt, ctx, 0x088DCD90u, {word(rt, owner), value});
    if (object == 0u) {
        finish_check_741(rt, ctx, self, false);
        return;
    }
    const s32 total = signed_of(call_virtual(rt, ctx, object, 0x8Cu, {object}));
    s32 hits = 0;
    for (s32 i = 0; i < total; ++i) {
        if (call_virtual(rt, ctx, object, 0x94u, {object, static_cast<u32>(i)}) != 0u) ++hits;
    }
    if (total <= 0 || hits != total) {
        finish_check_741(rt, ctx, self, true);
        return;
    }
    const u32 second = word(rt, owner + 4u);
    const u32 vtable = word(rt, second);
    const float amount = call_float(rt, ctx, word(rt, vtable + 0x14u), {second});
    float level = float_at(rt, self + 0x14u);
    if (level < amount * 0.5f) level += amount;
    if (call_virtual(rt, ctx, second, 0x3Cu, {second, frame.at(0u)}) != 0u && !(level < float_at(rt, frame.at(0u)))) {
        finish_check_741(rt, ctx, self, true);
        return;
    }
    if ((u8_at(rt, self + 0x4Fu) & 2u) != 0u && u8_at(rt, self + 0x50u) == 0u) {
        const u32 result = call(rt, ctx, 0x088F10BCu, {kind, 0x64u});
        call(rt, ctx, 0x088F1098u, {self, result, 5u});
    }
    finish_check_741(rt, ctx, self, false);
}

} // namespace st_088F1098
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F1098;

// Appends the pair (first, second) to the list: a count at +0 followed by 8-byte entries. Returns the new count.
GT_FUNCTION(0x088F1098u, func_088F1098, Void, (Game &game, u32 list, u32 first, u32 second)) {
    const u32 count = word(game, list);
    const u32 entry = list + 4u + count * 8u;
    put(game, list, count + 1u);
    put(game, entry + 4u, second);
    put(game, entry, first);
}

// Clears the object's word +0 and calls 0x08BB8D60 on its part at +4, with its part at +0x14 and a local {0x08BB8D54, 0}.
GT_FUNCTION(0x088F1288u, func_088F1288, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    put(game, object, 0u);
    put(game, frame.at(0u), 0x08BB8D54u);
    put(game, frame.at(4u), 0u);
    func_08BB8D60(game, object + 4u, object + 0x14u, frame.at(0u));
}

// Per-frame update with the given factor: the float at +0x9BC times the factor raises the peak at +0x9C0 when larger, and
// the rise plus the pending amount at +0x9B8, if positive, goes to 0x088F5DF0 for the part at +0x844.
GT_FUNCTION(0x088F1AE8u, func_088F1AE8, Void, (Game &game, u32 self, float factor)) {
    Frame frame(game, 0x20u);
    float rise = 0.0f;
    const float level = float_at(game, self + 0x9BCu) * factor;
    const float peak = float_at(game, self + 0x9C0u);
    if (peak < level) {
        rise = level - peak;
        put_float(game, self + 0x9C0u, level);
    }
    const float amount = rise + float_at(game, self + 0x9B8u);
    if (0.0f < amount) {
        func_088F5DF0(game, self + 0x844u, amount);
        put_float(game, self + 0x9B8u, 0.0f);
    }
}

// When the byte at +0x9C4 of the object's part (word +8) is set, clears it and releases the array at +0x844 (0x088F60DC).
GT_FUNCTION(0x088F1C98u, func_088F1C98, Void, (Game &game, u32 self)) {
    const u32 part = word(game, self + 8u);
    const u32 active = u8_at(game, part + 0x9C4u);
    if (active == 0u) return;
    put8(game, part + 0x9C4u, 0u);
    func_088F60DC(game, word(game, self + 8u) + 0x844u);
}

// Destructor: runs 0x088F1C98, hands the word at +8 to the handler at +0xC (first virtual) and clears both, then leaves
// the base vtable at +0.
GT_FUNCTION(0x088F2078u, func_088F2078, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC3B48u);
    func_088F1C98(game, self);
    const u32 handler = word(game, self + 0xCu);
    if (handler != 0u) {
        call_virtual(game, handler, 0u, {handler, word(game, self + 8u)});
        put(game, self + 8u, 0u);
        put(game, self + 0xCu, 0u);
    }
    put(game, self, 0x08CBF518u);
    return 0x08CBF518u;
}

// Calls 0x088F29EC with (1, 0xFFFF).
GT_FUNCTION(0x088F2A3Cu, func_088F2A3C, Word, (Game &game)) {
    return func_088F29EC(game, 1u, 0xFFFFu);
}

// Walks the chain of 64-byte rows (rows at +4, first index at +8, next index in the low 13 bits of each row) and returns
// the index of the row with the smallest product of its floats at +0xC and +0x10; 0 when none is below 1e7.
GT_FUNCTION(0x088F2D38u, func_088F2D38, Word, (Game &game, u32 header)) {
    s32 index = s16_at(game, header + 8u);
    s32 best = 0;
    if (index >= 0) {
        const u32 rows = word(game, header + 4u);
        float smallest = 10000000.0f;
        do {
            const u32 row = rows + static_cast<u32>(index) * 64u;
            const float second = float_at(game, row + 0x10u);
            const float product = float_at(game, row + 0xCu) * second;
            const s32 next = signed_of(word(game, row) << 19) >> 19;
            if (product < smallest) {
                smallest = product;
                best = index;
            }
            index = next;
        } while (index >= 0);
    }
    return static_cast<u32>(best);
}

// Calls 0x088F4104 with (1, 0xFFFF).
GT_FUNCTION(0x088F4154u, func_088F4154, Word, (Game &game)) {
    return func_088F4104(game, 1u, 0xFFFFu);
}

// Pushes the node (third argument) at the front of the doubly linked list (second argument is the head pointer): previous
// at +0x104, next at +0x108. Returns the old head.
GT_FUNCTION(0x088F5BB8u, func_088F5BB8, Void, (Game &game, u32, u32 head, u32 node)) {
    put(game, node + 0x104u, 0u);
    put(game, node + 0x108u, word(game, head));
    const u32 old_head = word(game, head);
    if (old_head != 0u) put(game, old_head + 0x104u, node);
    put(game, head, node);
}

// Unlinks the node (third argument) from its doubly linked list (previous at +0x104, next at +0x108); the second argument
// is the head pointer. The node's links are cleared.
GT_FUNCTION(0x088F5C54u, func_088F5C54, Void, (Game &game, u32, u32 head, u32 node)) {
    const u32 previous = word(game, node + 0x104u);
    const u32 next = word(game, node + 0x108u);
    if (previous != 0u) {
        put(game, previous + 0x108u, next);
    } else {
        put(game, head, next);
    }
    const u32 following = word(game, node + 0x108u);
    if (following != 0u) {
        const u32 preceding = word(game, node + 0x104u);
        put(game, following + 0x104u, preceding);
    }
    put(game, node + 0x104u, 0u);
    put(game, node + 0x108u, 0u);
}

// Releases the object's array at +0xC (elements of 0x10C bytes, count in the word before it) through 0x08B61FC0 when the
// byte at +0x14 is set, then clears that byte and the words at +4 to +0x10.
GT_FUNCTION(0x088F60DCu, func_088F60DC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 array = word(game, self + 0xCu);
    if (array != 0u) {
        const u32 owned = u8_at(game, self + 0x14u);
        if (owned != 0u) {
            // The original walks back over the elements (no destructor to run) and ends at the array's start.
            func_08B61FC0(game, array - 4u);
        }
    }
    put8(game, self + 0x14u, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
}

} // namespace gt::game

GT_DECOMP(0x088F13A4u, gt::game::st_088F1098::func_088F13A4, gt::ReturnKind::Word);
