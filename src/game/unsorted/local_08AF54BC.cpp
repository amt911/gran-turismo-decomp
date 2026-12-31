// Functions that share the helpers of this file.
#include "gt/types/08AF.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

// Copies the `count` 28-byte records at `src` into the 24-byte entry `id` of `dst` and sets bit `id` in a 256-bit mask;
// then copies the 6 floats at +0x50 of every 128-byte block of the table at self+0x9C whose index is not in the mask
// into the next entry of `dst`. Does nothing when self+0x9C is null.
GT_FUNCTION(0x08AF54BCu, fill_entries_with_overrides, Word, (Game &game, Ptr<Object_08AF54BC> self, Ptr<Object_08AF54BC_1> dst, Ptr<Object_08AF54BC_2> src, u32 count)) {
    GT_FRAME(0x40u);
    const Saved saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {31u, 0x30u}});
    if (self->f9C == 0u) return 0u;
    const u32 mask = frame.at(0u);
    fill_eight_words(game, mask, 0u);
    if (src != 0u) {
        const Ptr<Object_08AF54BC_2> end = src + count * 28u;
        for (Ptr<Object_08AF54BC_2> record = src; record != end; ++record) {
            const u32 id = record->f0;
            const u32 value_04 = unaligned_word(game.rt, record + 4u);
            const u32 value_08 = unaligned_word(game.rt, record + 8u);
            const u32 value_0c = unaligned_word(game.rt, record + 0xCu);
            const u32 value_10 = unaligned_word(game.rt, record + 0x10u);
            const u32 value_14 = unaligned_word(game.rt, record + 0x14u);
            const u32 value_18 = unaligned_word(game.rt, record + 0x18u);
            const Ptr<u32> mask_at = mask + static_cast<u32>(signed_of(id) >> 5) * 4u;
            *mask_at |= (1u << (id & 31u));
            const Ptr<Object_08AF54BC_1> out = dst + id * 24u;
            out->f14 = value_18;
            out->f0 = value_04;
            out->f4 = value_08;
            out->f8 = value_0c;
            out->fC = value_10;
            out->f10 = value_14;
        }
    }
    const u32 entries = self->f98;
    const u32 table = self->f9C;
    const u32 table_end = table + entries * 128u;
    if (table == table_end) return entries * 128u;
    u32 absent = 0u;
    Ptr<Object_08AF54BC_1> out = dst;
    for (u32 block = table, index = 0u; block != table_end; block += 0x80u, ++out, ++index) {
        const u32 mask_word = word(game, mask + static_cast<u32>(signed_of(index) >> 5) * 4u);
        absent = ((mask_word >> (index & 31u)) ^ 1u) & 1u;
        if (absent == 0u) continue;
        for (u32 offset = 0u; offset < 0x18u; offset += 4u) put(game, out + offset, word(game, block + 0x50u + offset));
    }
    return absent;
}

// Reads a signed 16-bit value from `stream` into the halfword at `destination`, through the virtual at +0xC of the base's
// member at +0x84. Errors and out of range values go to the base's state bits. Returns the stream.
GT_FUNCTION(0x08C58450u, read_short_from_stream, Word, (Game &game, Ptr<Object_08C58450> stream, Ptr<u16> destination)) {
    Frame frame(game, 0x50u);
    const Saved callers(game, frame, {{16u, 0x40u}, {17u, 0x44u}, {31u, 0x48u}});
    forward_locale_digit_step(game, frame.at(0u), pointer_cast<Object_08C55FDC_1>(stream), 0u);
    if (u8_at(game, frame.at(0u)) == 0u) return stream;
    return catching(game, [&]() -> u32 {
        const u32 stream_table = stream->f0;
        put(game, frame.at(4u), 0u);
        const u32 base_offset = word(game, stream_table - 0xCu);
        const Ptr<Object_08C58450_base> base = stream + base_offset;
        const Ptr<Object_08C58450_parser> parser = base->f84;
        u32 errors = 0u;
        if (parser == 0u) {
            // No parser: func_08B5A9FC raises; what follows is the catch handler, which sets the badbit.
            low_word_before(game, base_offset);
            func_08B5A9FC(game);
            begin_catch(game, later_argument(game, 0u));
            const Ptr<Object_08C58450_ios> ios = stream + word(game, stream->f0 - 0xCu);
            const u32 bad = ios->f14 | 1u;
            const bool rethrow = (ios->f10 & 1u) != 0u;
            ios->f14 = bad;
            if (rethrow) {
                throw_again(game);
                // Only the unwinder comes back here, with the exception already in a0: it is passed on as it stands.
                end_catch(game);
                func_08B75710(game, later_argument(game, 0u));
                // Should the rethrow come back, the code runs on into the next function.
                return read_bool_from_stream(game, stream, destination);
            }
            end_catch(game);
            errors = word(game, frame.at(4u));
        } else {
            const u32 buffer = base->f78;
            const Ptr<Object_08C58450_parser_table> parser_table = parser->f0;
            put(game, frame.at(0x1Cu), buffer);
            put(game, frame.at(0x18u), 0xFFFFFFFFu);
            put(game, frame.at(0x20u), 0xFFFFFFFFu);
            put(game, frame.at(0x14u), 0u);
            const u32 method = parser_table->fC;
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
                if (!failed) *destination = static_cast<u32>(value);
            }
            if (failed) {
                errors |= 4u;
                put(game, frame.at(4u), errors);
            }
        }
        if (errors != 0u) {
            const Ptr<Object_08C58450_state_base> state_base = stream + word(game, stream->f0 - 0xCu);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(state_base), state_base->f14 | errors);
        }
        return stream;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, stream, exception);
        return stream;
    });
}

} // namespace gt::game
