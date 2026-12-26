// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops a use of a shared pointer's control block. `left` is what v0 holds before; returns what it holds afterwards.
u32 release_keeping_result(Game &game, u32 block, u32 left) {
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    return call_virtual(game, block, 0xCu, {block}).v0;
}

} // namespace

// (self, a, b, c): virtual 0x38 of self fills a {target, block} pair; if the target accepts (a, b, c) through 0x089064D8,
// a copy of the pair goes to virtual 0x1C of the object at 0x08CFFAAC. The pair's block is released at the end.
GT_FUNCTION(0x088FC45Cu, func_088FC45C, Word, (Game &game, u32 self, u32 a, u32 b, u32 c)) {
    Frame frame(game, 0x20u);
    const u32 copy = frame.at(0u);
    const u32 result = frame.at(8u);
    const u32 table = word(game, self);
    low_word_before(game, table);
    u32 left = call_address(game, word(game, table + 0x38u), {result, self}).v0;
    const u32 target = word(game, result);
    if (target != 0u) {
        const u32 info = word(game, target + 4u);
        left = info;
        if (word(game, info + 0x2Cu) == 0u) {
            left = func_089064D8(game, target + 0x34u, a, b, c, target + 0x6Cu, u8_at(game, target + 0x30u));
            if (left != 0u) {
                const u32 receiver = word(game, 0x08CFFAACu);
                const u32 block = word(game, result + 4u);
                const u32 value = word(game, result);
                const u32 receiver_table = word(game, receiver);
                const u32 method = word(game, receiver_table + 0x1Cu);
                put(game, copy, value);
                put(game, copy + 4u, block);
                retain_block(game, block);
                low_word_before(game, block != 0u ? 1u : receiver_table);
                left = call_address(game, method, {receiver, copy, method}).v0;
                left = release_keeping_result(game, word(game, copy + 4u), left);
            }
        }
    }
    return release_keeping_result(game, word(game, result + 4u), left);
}

// Picks the pair of record indices (bytes +9 and +0x19) of the object for the value at +0x2C (at least 200),
// from its +0x28 records of 16 bytes at +0x24, then applies the changes pending in the two 16-byte entries at +4.
GT_FUNCTION(0x08AD8094u, func_08AD8094, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    s32 level = s32_at(game, self + 0x2Cu);
    const s32 count = s32_at(game, self + 0x28u);
    u32 record = word(game, self + 0x24u);
    if (level < 200) level = 200;

    if (count > 0) {
        u32 previous = 0u;
        s32 index = 0;
        do {
            const bool below = level < s16_at(game, record + 2u);
            if (!below && s16_at(game, record + 4u) >= level) {
                put8(game, self + 9u, static_cast<u32>(index));
                put8(game, self + 0x19u, 0xFFFFFFFFu);
                break;
            }
            if (previous != 0u && s16_at(game, previous + 4u) < level && below) {
                const s32 upper = static_cast<s8>(index);
                put8(game, self + 9u, static_cast<u32>(upper - 1));
                put8(game, self + 0x19u, static_cast<u32>(upper));
                break;
            }
            ++index;
            previous = record;
            record += 0x10u;
        } while (index != count);
    }

    const s32 chosen = s8_at(game, self + 9u);
    const s32 active = s8_at(game, self + 0x18u);
    const u32 other = u8_at(game, self + 0x19u);
    if (active == chosen || static_cast<s8>(other) == s8_at(game, self + 8u)) {
        put8(game, self + 9u, other);
        put8(game, self + 0x19u, static_cast<u32>(chosen));
    }

    u32 left = 0u;
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 entry = self + 4u + i * 0x10u;
        const s32 next = s8_at(game, entry + 5u);
        const s32 old = s8_at(game, entry + 4u);
        left = static_cast<u32>(old);
        put8(game, entry + 4u, static_cast<u32>(next));
        if (next >= 0) {
            low_word_before(game, left);
            const u32 known = call_virtual(game, self, 0x18u, {self, static_cast<u32>(old), static_cast<u32>(next)}).v0;
            if (known != 0u) {
                func_08AD800C(game, self, i, static_cast<u32>(level), 1u);
                left = call_virtual(game, self, 0x20u, {self, i}).v0;
            } else {
                // v0 holds the table, not the method, during this call.
                const u32 table = word(game, self);
                low_word_before(game, table);
                call_address(game, word(game, table + 0x28u), {self, i, static_cast<u32>(level), 1u});
                func_08AD800C(game, self, i, static_cast<u32>(level), 0u);
                call_virtual(game, self, 0x1Cu, {self, entry, static_cast<u32>(next)});
                left = call_virtual(game, self, 0x24u, {self, i}).v0;
            }
        } else if (old >= 0) {
            const u32 table = word(game, self);
            low_word_before(game, table);
            left = call_address(game, word(game, table + 0x28u), {self, i, static_cast<u32>(next)}).v0;
        }
    }
    return left;
}

} // namespace gt::game
