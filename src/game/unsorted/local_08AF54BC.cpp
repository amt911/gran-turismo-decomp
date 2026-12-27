// Functions that share the helpers of this file.
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Copies the `count` 28-byte records at `src` into the 24-byte entry `id` of `dst` and sets bit `id` in a 256-bit mask;
// then copies the 6 floats at +0x50 of every 128-byte block of the table at self+0x9C whose index is not in the mask
// into the next entry of `dst`. Does nothing when self+0x9C is null.
GT_FUNCTION(0x08AF54BCu, func_08AF54BC, Word, (Game &game, u32 self, u32 dst, u32 src, u32 count)) {
    Frame frame(game, 0x40u);
    const Saved saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {31u, 0x30u}});
    if (word(game, self + 0x9Cu) == 0u) return 0u;
    const u32 mask = frame.at(0u);
    func_08C3FBF0(game, mask, 0u);
    if (src != 0u) {
        const u32 end = src + count * 28u;
        for (u32 record = src; record != end; record += 0x1Cu) {
            const u32 id = word(game, record);
            const u32 value_04 = unaligned_word(game.rt, record + 4u);
            const u32 value_08 = unaligned_word(game.rt, record + 8u);
            const u32 value_0c = unaligned_word(game.rt, record + 0xCu);
            const u32 value_10 = unaligned_word(game.rt, record + 0x10u);
            const u32 value_14 = unaligned_word(game.rt, record + 0x14u);
            const u32 value_18 = unaligned_word(game.rt, record + 0x18u);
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
    u32 absent = 0u;
    u32 out = dst;
    for (u32 block = table, index = 0u; block != table_end; block += 0x80u, out += 0x18u, ++index) {
        const u32 mask_word = word(game, mask + static_cast<u32>(signed_of(index) >> 5) * 4u);
        absent = ((mask_word >> (index & 31u)) ^ 1u) & 1u;
        if (absent == 0u) continue;
        for (u32 offset = 0u; offset < 0x18u; offset += 4u) put(game, out + offset, word(game, block + 0x50u + offset));
    }
    return absent;
}

// Reads a signed 16-bit value from `stream` into the halfword at `destination`, through the virtual at +0xC of the base's
// member at +0x84. Errors and out of range values go to the base's state bits. Returns the stream.
GT_FUNCTION(0x08C58450u, func_08C58450, Word, (Game &game, u32 stream, u32 destination)) {
    Frame frame(game, 0x50u);
    const Saved callers(game, frame, {{16u, 0x40u}, {17u, 0x44u}, {31u, 0x48u}});
    func_08C55FDC(game, frame.at(0u), stream, 0u);
    if (u8_at(game, frame.at(0u)) == 0u) return stream;
    const u32 stream_table = word(game, stream);
    put(game, frame.at(4u), 0u);
    const u32 base_offset = word(game, stream_table - 0xCu);
    const u32 base = stream + base_offset;
    const u32 parser = word(game, base + 0x84u);
    u32 errors = 0u;
    if (parser == 0u) {
        // No parser: func_08B5A9FC raises; what follows is the catch handler, which sets the badbit.
        low_word_before(game, base_offset);
        func_08B5A9FC(game);
        func_08B62198(game, later_argument(game, 0u));
        const u32 ios = stream + word(game, word(game, stream) - 0xCu);
        const u32 bad = word(game, ios + 0x14u) | 1u;
        const bool rethrow = (word(game, ios + 0x10u) & 1u) != 0u;
        put(game, ios + 0x14u, bad);
        if (rethrow) {
            func_08B6250C(game);
            // Only the unwinder comes back here, with the exception already in a0: it is passed on as it stands.
            func_08B62260(game);
            func_08B75710(game, later_argument(game, 0u));
            // Should the rethrow come back, the code runs on into the next function.
            return func_08C585C4(game, stream, destination);
        }
        func_08B62260(game);
        errors = word(game, frame.at(4u));
    } else {
        const u32 buffer = word(game, base + 0x78u);
        const u32 parser_table = word(game, parser);
        put(game, frame.at(0x1Cu), buffer);
        put(game, frame.at(0x18u), 0xFFFFFFFFu);
        put(game, frame.at(0x20u), 0xFFFFFFFFu);
        put(game, frame.at(0x14u), 0u);
        const u32 method = word(game, parser_table + 0xCu);
        const GuestResult parsed =
            call_pointer(game, method, {parser, frame.at(0x1Cu), frame.at(0x14u), base, frame.at(4u), frame.at(8u)});
        errors = word(game, frame.at(4u));
        put(game, frame.at(0xCu), parsed.v0);
        put(game, frame.at(0x10u), parsed.v1);
        put(game, frame.at(0x30u), parsed.v0);
        put(game, frame.at(0x34u), parsed.v1);
        bool failed = (errors & 4u) != 0u;
        if (!failed) {
            const s32 value = s32_at(game, frame.at(8u));
            failed = value < -0x8000 || value > 0x7FFF;
            if (!failed) put16(game, destination, static_cast<u32>(value));
        }
        if (failed) {
            errors |= 4u;
            put(game, frame.at(4u), errors);
        }
    }
    if (errors != 0u) {
        const u32 state_base = stream + word(game, word(game, stream) - 0xCu);
        func_08C54CFC(game, state_base, word(game, state_base + 0x14u) | errors);
    }
    return stream;
}

} // namespace gt::game
