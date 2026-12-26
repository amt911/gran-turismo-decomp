// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls `callee` with the two words at self + first and self + second, returning the v0 it leaves.
u32 fields_call(Game &game, u32 self, u32 first, u32 second, u32 callee) {
    Frame frame(game, 0x10u);
    return call_address(game, callee, {word(game, self + first), word(game, self + second)}).v0;
}

} // namespace

// from and to are x, y, z floats at +0/+4/+8, radius is the float argument. When radius² < the squared distance, to is
// moved to from + radius * (to - from) / distance; otherwise nothing is written.
GT_FUNCTION(0x088F3400u, func_088F3400, Void, (Game &game, u32, u32 from, u32 to, float radius)) {
    const float dx = float_at(game, to) - float_at(game, from);
    const float dy = float_at(game, to + 0x4u) - float_at(game, from + 0x4u);
    const float dz = float_at(game, to + 0x8u) - float_at(game, from + 0x8u);
    const float distance_squared = dx * dx + dy * dy + dz * dz;
    if (!(radius * radius < distance_squared)) return;
    const float scale = radius / __builtin_sqrtf(distance_squared);
    put_float(game, to, float_at(game, from) + dx * scale);
    put_float(game, to + 0x4u, float_at(game, from + 0x4u) + dy * scale);
    put_float(game, to + 0x8u, float_at(game, from + 0x8u) + dz * scale);
}

// Returns the float selected by the kind byte (+0x270, below 12; the jump table at 0x08C8B3B8 gives the handler) of the sub-object
// at record + 0xC, using object at record + 8: 0x08949D78 takes object + 0x600, 0x08949D80 object + 0x5FC, 0x08949D88 their mean,
// 0x08949DA4 object + 0x600 + (sub-object + 0x278) * (object + 0x5FC - object + 0x600). Any other kind leaves 0.
GT_FUNCTION(0x08949D40u, func_08949D40, Float, (Game &game, u32 record)) {
    const u32 object = word(game, record + 8u);
    const u32 sub = word(game, record + 0xCu);
    float result = 0.0f;
    const u32 kind = u8_at(game, sub + 0x270u);
    if (kind >= 0xCu) return result;
    switch (word(game, 0x08C8B3B8u + (kind << 2))) {
    case 0x08949D78u: result = float_at(game, object + 0x600u); break;
    case 0x08949D80u: result = float_at(game, object + 0x5FCu); break;
    case 0x08949D88u: result = (float_at(game, object + 0x5FCu) + float_at(game, object + 0x600u)) * 0.5f; break;
    case 0x08949DA4u: {
        const float first = float_at(game, object + 0x600u);
        const float second = float_at(game, object + 0x5FCu);
        const float weight = float_at(game, sub + 0x278u);
        result = first + weight * (second - first);
        break;
    }
    default: break;
    }
    return result;
}

// Locks object + 0x40 (0x08B34888), inserts value into object + 8 (0x08BE4120) and counts its entries (0x08BE3B38 with
// 0x80); when the count equals object[0x3C] calls 0x08B34CA0, then tail-calls the unlock 0x08B34B24(object + 0x40).
GT_FUNCTION(0x0896264Cu, func_0896264C, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 lock = object + 0x40u;
    const u32 inner = object + 8u;
    func_08B34888(game, lock);
    func_08BE4120(game, inner, value);
    const u32 count = func_08BE3B38(game, inner, 0x80u);
    const u32 expected = word(game, object + 0x3Cu);
    if (count == expected) func_08B34CA0(game, lock);
    frame.close();
    const u64 left = func_08B34B24(game, lock);
    return static_cast<u32>(left);
}

// If object is not null and 0x089660E8(object) answers 0, calls the virtual slot +0x1EC of object with (object, source, self)
// and returns its v0; otherwise returns 0. self, source and object are the arguments.
GT_FUNCTION(0x089C36D4u, func_089C36D4, Word, (Game &game, u32 self, u32 source, u32 object)) {
    Frame frame(game, 0x10u);
    if (object == 0u) return 0u;
    if (func_089660E8(game, object) != 0u) return 0u;
    frame.close();
    return call_virtual(game, object, 0x1ECu, {object, source, self}).v0;
}

// Calls func_08B6EF68 with the words at self + 0x18 and self + 0x1C, returning the v0 it leaves.
GT_FUNCTION(0x08A82CA0u, func_08A82CA0, Word, (Game &game, u32 self)) {
    return fields_call(game, self, 24u, 28u, 0x08B6EF68u);
}

// Calls func_08B71EC8 with the words at self + 0x18 and self + 0x1C, returning the v0 it leaves.
GT_FUNCTION(0x08A8AB58u, func_08A8AB58, Word, (Game &game, u32 self)) {
    return fields_call(game, self, 24u, 28u, 0x08B71EC8u);
}

// Pops the front node of `list` (head +0, tail +4, count +8). `pair` holds {that node, the node before it or 0}.
// Returns the node after the popped one and the node before it.
GT_FUNCTION(0x08BBD1B8u, func_08BBD1B8, DoubleWord, (Game &game, u32 list, u32 entry)) {
    const u32 node = word(game, entry);
    const u32 count = word(game, list + 8u);
    const u32 previous = word(game, entry + 4u);
    const u32 next = word(game, node != 0u ? node + 4u : 0u);
    put(game, list + 8u, count - 1u);
    if (previous != 0u) {
        put(game, previous + 4u, next);
        if (next == 0u) put(game, list + 4u, previous);
    } else {
        put(game, list, next);
        if (next == 0u) put(game, list + 4u, 0u);
    }
    return pair(next, previous);
}

// Calls the virtual at +0x108 of self with a1 = a two-byte scratch in the frame and a2 = 2. When it answers 2, the scratch bytes
// are packed: byte i goes to bit 8 * i (8 * (1 - i) when the word at +0x24 is non-zero), OR-ed together and kept to 16 bits
// (unsigned); otherwise 0. Returns the packed value in v0 and the last shift (2 on the other path) in v1.
GT_FUNCTION(0x08C39D10u, func_08C39D10, DoubleWord, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 scratch = frame.at(0u);
    const u32 answer = call_virtual(game, self, 0x108u, {self, scratch, 2u}).v0;
    u32 result = 0u;
    u32 high = 2u;
    if (answer == 2u) {
        const u32 reversed = word(game, self + 0x24u);
        u32 packed = 0u;
        for (u32 i = 0u; i < 2u; ++i) {
            const u32 byte = u8_at(game, scratch + i);
            const u32 slot = reversed == 0u ? i : 1u - i;
            packed = (packed | (byte << (slot * 8u))) & 0xFFFFu;
        }
        result = packed;
        high = reversed == 0u ? 8u : 0u;
    }
    return pair(result, high);
}

} // namespace gt::game
