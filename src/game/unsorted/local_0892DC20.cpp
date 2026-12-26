// Functions that share the helpers of this file.
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Copies the section's fields from `buffer` to `out` (+0xE / +0x10 with 0x7C added; +0x1A / +0x1B plus source+0x15E); when
// func_08932D40(source) / func_08932DA0(source) answer 6..10, bytes +0x18 / +0x19 also go to out+0x1E2 / +0x1E4,
// respectively out+0x1E3 / +0x1E5.
GT_FUNCTION(0x0892DC20u, func_0892DC20, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    Frame frame(game, 0x10u);
    put8(game, out + 0x22u, u8_at(game, buffer + 0x14u));
    put8(game, out + 0x2Au, u8_at(game, buffer + 0xEu) + 0x7Cu);
    put8(game, out + 0x2Bu, u8_at(game, buffer + 0x10u) + 0x7Cu);
    put16(game, out + 0x1Au, u16_at(game, buffer + 4u));
    put16(game, out + 0x20u, u16_at(game, buffer + 6u));
    put8(game, out + 0x24u, u8_at(game, buffer + 0x15u));
    put8(game, out + 0x27u, u8_at(game, buffer + 0x16u));
    put16(game, out + 0x10u, u16_at(game, buffer));
    put16(game, out + 0x1Au, u16_at(game, buffer + 4u));
    put16(game, out + 0x20u, u16_at(game, buffer + 6u));
    put16(game, out + 0x3Au, u16_at(game, buffer + 6u));
    put8(game, out + 0x27u, u8_at(game, buffer + 0x16u));
    put16(game, out + 0x10u, u16_at(game, buffer));
    put8(game, out + 2u, u8_at(game, buffer + 0x17u));
    put8(game, out + 0x38u, u8_at(game, buffer + 0x1Au) + u8_at(game, source + 0x15Eu));
    put8(game, out + 0x39u, u8_at(game, buffer + 0x1Bu) + u8_at(game, source + 0x15Eu));
    if (func_08932D40(game, source) - 6u < 5u) {
        put8(game, out + 0x1E2u, u8_at(game, buffer + 0x18u));
        put8(game, out + 0x1E4u, u8_at(game, buffer + 0x19u));
    }
    if (func_08932DA0(game, source) - 6u < 5u) {
        put8(game, out + 0x1E3u, u8_at(game, buffer + 0x18u));
        put8(game, out + 0x1E5u, u8_at(game, buffer + 0x19u));
    }
}

// Copies the `count` 28-byte records at `src` into the 24-byte entry `id` of `dst` and sets bit `id` in a 256-bit mask;
// then copies the 6 floats at +0x50 of every 128-byte block of the table at self+0x9C whose index is not in the mask
// into the next entry of `dst`. Does nothing when self+0x9C is null.
GT_FUNCTION(0x08AF54BCu, func_08AF54BC, Word, (Game &game, u32 self, u32 dst, u32 src, u32 count)) {
    Frame frame(game, 0x40u);
    if (word(game, self + 0x9Cu) == 0u) return 0u;
    const u32 mask = frame.at(0u);
    func_08C3FBF0(game, mask, 0u);
    if (src != 0u) {
        const u32 end = src + count * 28u;
        for (u32 record = src; record != end; record += 0x1Cu) {
            const u32 id = word(game, record);
            const u32 value_04 = unaligned_word(game, record + 4u);
            const u32 value_08 = unaligned_word(game, record + 8u);
            const u32 value_0c = unaligned_word(game, record + 0xCu);
            const u32 value_10 = unaligned_word(game, record + 0x10u);
            const u32 value_14 = unaligned_word(game, record + 0x14u);
            const u32 value_18 = unaligned_word(game, record + 0x18u);
            const u32 mask_at = mask + static_cast<u32>(signed_of(id) >> 5) * 4u;
            put(game, mask_at, word(game, mask_at) | (1u << (id & 31u)));
            const u32 out = dst + id * 24u;
            put(game, out + 0x14u, value_18);
            put(game, out, value_04);
            put(game, out + 4u, value_08);
            put(game, out + 8u, value_0c);
            put(game, out + 0xCu, value_10);
            put(game, out + 0x10u, value_14);
        }
    }
    const u32 entries = u16_at(game, self + 0x98u);
    const u32 table = word(game, self + 0x9Cu);
    const u32 table_end = table + entries * 128u;
    if (table == table_end) return entries * 128u;
    u32 out = dst;
    u32 absent = 0u;
    for (u32 block = table, index = 0u; block != table_end; block += 0x80u, out += 0x18u, ++index) {
        const u32 mask_word = word(game, mask + static_cast<u32>(signed_of(index) >> 5) * 4u);
        absent = ((mask_word >> (index & 31u)) ^ 1u) & 1u;
        if (absent == 0u) continue;
        for (u32 offset = 0u; offset < 0x18u; offset += 4u) {
            put(game, out + offset, word(game, block + 0x50u + offset));
        }
    }
    return absent;
}

} // namespace gt::game
