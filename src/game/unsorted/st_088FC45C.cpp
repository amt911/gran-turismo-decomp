// Structured rewrites of functions from 088FC45C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088FC45C {

using namespace gt::game::structured;

namespace {

// The sides of the area (left, top, right, bottom) a point lies beyond: 1 left, 2 right, 4 above, 8 below.
static u32 side_bits_043(float x, float z, float left, float top, float right, float bottom) {
    u32 bits = x < left ? 1u : 0u;
    if (right < x) bits |= 2u;
    if (z < top) bits |= 4u;
    if (bottom < z) bits |= 8u;
    return bits;
}

} // namespace

} // namespace st_088FC45C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088FC45C;

// (object): the word at object+0x10 with its bytes reversed.
GT_FUNCTION(0x088FDA54u, func_088FDA54, Word, (Game &game, u32 a0)) {
    return __builtin_bswap32(word(game, a0 + 0x10u));
}

// (self): after 0x088FE308, 0x08963418 makes two {value, block} pairs from {0x03200000, 0x05A00000}; they are assigned to
// the holders at +0x10 and +0x18 of the object at self+0, and the byte self+0xB is set. Returns 1.
GT_FUNCTION(0x088FED3Cu, func_088FED3C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    func_088FE308(game, self);
    const u32 object = word(game, self);
    const u32 request = frame.at(0u);
    const u32 result = frame.at(8u);
    put(game, request, 0x03200000u);
    put(game, request + 4u, 0x05A00000u);
    func_08963418(game, result, request);

    for (u32 i = 0u; i < 2u; ++i) {
        const u32 source = result + i * 8u;
        const u32 holder = object + 0x10u + i * 8u;
        const u32 value = word(game, source);
        const u32 current = word(game, holder + 4u);
        const u32 block = word(game, source + 4u);
        put(game, holder, value);
        if (block != current) {
            retain_block(game, block);
            release_block(game, word(game, holder + 4u));
            put(game, holder + 4u, block);
        }
    }

    release_block(game, word(game, result + 0xCu));
    release_block(game, word(game, result + 4u));
    put8(game, self + 0xBu, 1u);
    return 1u;
}

// (tree, node reference {index, sign}, callback, callback argument; f12-f15 = left, top, right, bottom): calls
// callback(entry, argument) for every entry of the node whose two points are not beyond the same side of the area.
GT_FUNCTION(0x089012D4u, func_089012D4, Void,
            (Game &game, u32 tree, u32 reference, u32 callback, u32 callback_argument, float left, float top, float right, float bottom)) {
    Frame frame(game, 0x30u);
    if (callback == 0u) return;
    const s32 sign = s32_at(game, reference + 4u);
    if (sign < 0) return;
    const u32 node = word(game, tree + 0x88u) + word(game, reference) * 20u;
    const u32 packed = word(game, node + 0x10u);
    const u32 first = bit_field(packed, 0u, 24u);
    const u32 end = first + (packed >> 24u);
    if (signed_of(first) >= signed_of(end)) {
        return;
    }
    for (u32 index = first; index != end; ++index) {
        const u32 slot = word(game, tree + 0xA8u) + index * 2u;
        const u32 entries = word(game, tree + 0xA0u);
        const u32 entry = entries + static_cast<u32>(s16_at(game, slot)) * 16u;
        const float x = float_at(game, entry);
        const float z = float_at(game, entry + 8u);
        const u32 here = side_bits_043(x, z, left, top, right, bottom);
        if (here == 0u) {
        } else {
            const s32 link = s16_at(game, entry + 0xCu);
            u32 other = entry + 0x10u;
            if (link < 0) other += static_cast<u32>(link) * 16u;
            const float other_x = float_at(game, other);
            const float other_z = float_at(game, other + 8u);
            const u32 shared = side_bits_043(other_x, other_z, left, top, right, bottom) & here;
            if (shared != 0u) continue;
        }
        call_address(game, callback, {entry, callback_argument});
    }
}

// (object): when the object has moved (word +4 holds its old address), shifts its fifteen pointers at +0x48..+0xB8 by the
// distance and relocates the elements of the three lists (counts at +0x44, +0x8C, +0xB4).
GT_FUNCTION(0x0890153Cu, func_0890153C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 old_address = word(game, object + 4u);
    const u32 delta = object - old_address;
    if (delta == 0u) return;
    put(game, object + 4u, object);
    for (u32 offset = 0x48u; offset <= 0xB8u; offset += 8u) {
        const u32 pointer = word(game, object + offset);
        if (pointer != 0u) put(game, object + offset, delta + pointer);
    }
    for (s32 i = 0; i < s32_at(game, object + 0x44u); ++i) {
        func_088FB578(game, word(game, object + 0x48u) + static_cast<u32>(i) * 8u, delta);
    }
    for (s32 i = 0; i < s32_at(game, object + 0x8Cu); ++i) {
        func_08900F7C(game, word(game, object + 0x90u) + static_cast<u32>(i) * 12u, delta);
    }
    const s32 count = s32_at(game, object + 0xB4u);
    if (count <= 0) {
        return;
    }
    for (s32 i = 0; i < s32_at(game, object + 0xB4u); ++i) {
        func_08901498(game, word(game, object + 0xB8u) + static_cast<u32>(i) * 40u, delta);
    }
}

} // namespace gt::game

