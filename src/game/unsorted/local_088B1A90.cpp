// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds a temporary value object on the stack from `value`, assigns it to `self`, destroys the temporary and returns `self`.
u32 assign_built(Game &game, u32 self, void (*build)(Game &, u32, u32), u32 value) {
    Frame frame(game, 0x20u);
    build(game, frame.at(0u), value);
    func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return self;
}

} // namespace

// Releases the child object and resets the three queues and the bit set of the object.
GT_FUNCTION(0x088B1A90u, func_088B1A90, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 child = word(game, self + 0x330u);
    if (child != 0u) {
        const u32 table = word(game, child);
        const u32 method = word(game, table + 0x2Cu);
        low_word_before(game, table);
        high_word_before(game, method);
        call_address(game, method, {child});
        put(game, self + 0x330u, 0u);
    }
    func_088B40F8(game, self + 0x310u);
    const u32 count = word(game, self + 0x2E0u);
    const u32 items = word(game, self + 0x2DCu);
    put(game, frame.at(0x4u), 0x088B4638u);
    put(game, frame.at(0x8u), 0u);
    low_word_before(game, 0x088B4638u);
    const u64 end = func_08BB0D40(game, items, items + (count << 10u), frame.at(0x4u));
    const u32 low = static_cast<u32>(end);
    const u32 high = static_cast<u32>(end >> 32u);
    const u32 pointer_count = word(game, self + 0x2E8u);
    const u32 pointers = word(game, self + 0x2E4u);
    put(game, frame.at(0xCu), low);
    put(game, frame.at(0x10u), high);
    put(game, frame.at(0x20u), low);
    put(game, frame.at(0x24u), high);
    put(game, frame.at(0x0u), 0u);
    func_08BB0C78(game, pointers, pointers + (pointer_count << 2u), frame.at(0x0u));
    const u32 bits = word(game, self + 0x2F4u);
    const u32 first = word(game, self + 0x2E4u);
    const u32 map = word(game, self + 0x2F0u);
    put(game, self + 0x2ECu, first);
    const u64 cleared = gt_libc_memset(game, map, 0u, ((bits + 0x1Fu) >> 5u) << 2u);
    put8(game, self + 0x328u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    return static_cast<u32>(cleared);
}

// Builds on the stack an identity matrix with the position of `source` in its last row and gives it to the camera at
// object + 0x10, then passes it source[4], source[3] and source[5].
GT_FUNCTION(0x08922DF4u, func_08922DF4, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x50u);
    const u32 camera = object + 0x10u;
    const u32 matrix = frame.at(0u);
    const float x = float_at(game, source);
    const float y = float_at(game, source + 4u);
    const float z = float_at(game, source + 8u);
    put_float(game, matrix + 0x30u, x);
    put_float(game, matrix + 0x34u, y);
    put_float(game, matrix + 0x38u, z);
    put_float(game, matrix + 0x3Cu, 1.0f);
    put_float(game, matrix, 1.0f);
    put_float(game, matrix + 0x14u, 1.0f);
    put_float(game, matrix + 0x28u, 1.0f);
    put(game, matrix + 0x10u, 0u);
    put(game, matrix + 0x20u, 0u);
    put(game, matrix + 4u, 0u);
    put(game, matrix + 0x24u, 0u);
    put(game, matrix + 8u, 0u);
    put(game, matrix + 0x18u, 0u);
    put(game, matrix + 0xCu, 0u);
    put(game, matrix + 0x1Cu, 0u);
    put(game, matrix + 0x2Cu, 0u);
    func_08B4E9D4(game, camera, matrix);
    func_08B4F3B0(game, camera, float_at(game, source + 0x10u));
    func_08B4F2E4(game, camera, float_at(game, source + 0xCu));
    return func_08B4F47C(game, camera, float_at(game, source + 0x14u));
}

// Assigns to `self` the value built from the member at +0x14 of `source`; returns `self`.
GT_FUNCTION(0x08A6D334u, func_08A6D334, Word, (Game &game, u32 self, u32 source)) {
    return assign_built(game, self, func_08A6D2D4, source + 0x14u);
}

// Assigns to `self` a boolean object built from the byte at +0x14 of `source`; returns `self`.
GT_FUNCTION(0x08A97B40u, func_08A97B40, Word, (Game &game, u32 self, u32 source)) {
    return assign_built(game, self, adhoc_new_bool_object, u8_at(game, source + 0x14u) != 0u ? 1u : 0u);
}

// Assigns to `self` a boolean object built from the low byte of `value`.
GT_FUNCTION(0x08AA20B0u, func_08AA20B0, Void, (Game &game, u32 self, u32 value)) {
    assign_built(game, self, adhoc_new_bool_object, value & 0xFFu);
}

// Returns a pair of words: from a table for index < 0x18, otherwise the pair of the globals advanced `index` times.
GT_FUNCTION(0x08B821A4u, func_08B821A4, DoubleWord, (Game &game, u32 index)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(index) < 0x18) {
        const u32 entry = 0x08C97640u + (index << 3u);
        const u32 low = word(game, entry);
        return pair(low, word(game, entry + 4u));
    }
    u32 low = word(game, 0x08CB6998u);
    u32 high = word(game, 0x08CB699Cu);
    const u32 key_low = word(game, 0x08CB69A0u);
    const u32 key_high = word(game, 0x08CB69A4u);
    for (u32 i = 0u; i != index; ++i) {
        const u64 next = func_08B71394(game, low, high, key_low, key_high);
        low = static_cast<u32>(next);
        high = static_cast<u32>(next >> 32u);
    }
    return pair(low, high);
}

} // namespace gt::game
