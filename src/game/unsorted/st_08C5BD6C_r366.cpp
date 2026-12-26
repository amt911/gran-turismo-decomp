// Structured rewrites of functions from 08C5BD6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C5BD6C_r366 {

using namespace gt::game::structured;

namespace {

// The character under a stream buffer's read position, or what its virtual +0x24 answers when the buffer is used up.
static u32 peek_char_r366(Runtime &rt, AllegrexContext &ctx, u32 stream) {
    const u32 at = word(rt, stream + 8u);
    if (at < word(rt, stream + 0xCu)) return u8_at(rt, at);
    return call_virtual(rt, ctx, stream, 0x24u, {stream});
}

} // namespace

// Money put of a floating value: prints t2:t3 with the format at 0x08CB5810, widens the text, makes a string of it and formats it
// through 0x08C6500C (international, a2) or 0x08C65724. a0 = result iterator, a1 = {buffer, failed}, a3 = ios_base, t0 = fill.
void func_08C65F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 iterator = argument(ctx, 1);
    const u32 international = argument(ctx, 2) & 0xFFu;
    const u32 ios = argument(ctx, 3);
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 4))));
    const u32 value_low = argument(ctx, 6);
    const u32 value_high = argument(ctx, 7);
    GuestFrame frame(ctx, 0x190u);
    // The fixed frame's base: the blocks taken below lower sp, and frame.at() follows sp.
    const u32 base = frame.at(0u);
    const u32 iterator_failed = u8_at(rt, iterator + 4u);
    const u32 iterator_buffer = word(rt, iterator);
    put(rt, base + 0x138u, result);
    put8(rt, base + 0x1Cu, iterator_failed);
    put(rt, base + 0x13Cu, international);
    put(rt, base + 0x18u, iterator_buffer);
    put(rt, base + 0x140u, fill);
    const u32 locale = base + 8u;
    call(rt, ctx, 0x08B5C450u, {locale, ios + 0x6Cu});
    const u32 ctype = call(rt, ctx, 0x08B64C80u, {locale});
    {
        GuestFrame printed_frame(ctx, 0x150u);
        const u32 printed = printed_frame.at(0u);
        const u32 c_locale = call(rt, ctx, 0x08B5C230u);
        put(rt, base + 4u, c_locale);
        // a3 is not set for this call: it goes as the previous callee left it.
        const u32 length = call(rt, ctx, 0x08C6F354u,
                                {printed, 0u, 0x08CB5810u, argument(ctx, 3), value_low, value_high, base + 4u, 0u});
        put(rt, base + 0x134u, length);
        put(rt, base + 0x130u, printed + length);
        GuestFrame wide_frame(ctx, 0x150u);
        const u32 wide = wide_frame.at(0u);
        // The ctype cache: state at +0x1C (1 copies), table at +0x1D. State 0 builds the identity table and marks the state 1
        // (2 if the tables differ), then converts through the facet's virtual +0x1C.
        const s32 state = s8_at(rt, ctype + 0x1Cu);
        if (state == 1) {
            call(rt, ctx, 0x08B79A88u, {wide, printed, word(rt, base + 0x130u) - printed});
        } else {
            if (state == 0) {
                for (u32 value = 0u; value != 0x100u; ++value) put8(rt, base + 0x20u + value, value);
                const u32 table = ctype + 0x1Du;
                call_virtual(rt, ctx, ctype, 0x1Cu, {ctype, base + 0x20u, base + 0x120u, table});
                put8(rt, ctype + 0x1Cu, 1u);
                if (call(rt, ctx, 0x08B36170u, {base + 0x20u, table, 0x100u}) != 0u) put8(rt, ctype + 0x1Cu, 2u);
            }
            call_virtual(rt, ctx, ctype, 0x1Cu, {ctype, printed, word(rt, base + 0x130u), wide});
        }
        const u32 digits_string = base + 0xCu;
        call(rt, ctx, 0x08C749D0u, {digits_string, wide, word(rt, base + 0x134u), base + 1u});
        const u32 put_money = word(rt, base + 0x13Cu) != 0u ? 0x08C6500Cu : 0x08C65724u;
        const GuestResult written = call_full(rt, ctx, put_money,
                                             {word(rt, base + 0x138u), base + 0x18u, ios, word(rt, base + 0x140u), digits_string});
        put(rt, base + 0x124u, written.v1);
        const u32 data = word(rt, digits_string);
        const u32 failed = u8_at(rt, base + 0x124u);
        put(rt, base + 0x10u, written.v0);
        put(rt, base + 0x120u, written.v0);
        put8(rt, base + 0x14u, failed);
        // Drop the counted string: the shared empty representation 0x08D77498 is left alone, otherwise 0x08B60804 drops a
        // reference on data-4 and, when it was the last, 0x08C74884 frees the representation.
        const u32 header = data - 0xCu;
        give(ctx, 0x08D77498u);
        if (header != 0x08D77498u) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08C74884u, {header, base});
            }
        }
        call(rt, ctx, 0x08B5D34Cu, {locale});
        give_pair(ctx, word(rt, base + 0x10u), word(rt, base + 0x14u));
    }
}

} // namespace st_08C5BD6C_r366
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C5BD6C_r366;

// Reads up to four digits from the input range [{stream, char} at a1, {stream, char} at a2) through the ctype facet of the locale
// at a3+0x6C; t0 = state flags, t1 = record (+0x14 gets a 2 or 4 digit number). Returns the position reached: v0 = stream, v1 = char.
GT_FUNCTION(0x08C5BD6Cu, func_08C5BD6C, DoubleWord, (Game &game, u32, u32 a1, u32 a2, u32 ios, u32 state_argument, u32 record_argument)) {
    u32 stream = word(game, a1);
    u32 end_stream = word(game, a2);
    u32 held = word(game, a1 + 4u);
    u32 end_held = word(game, a2 + 4u);
    Frame frame(game, 0x60u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u},
                                  {21u, 0x44u}, {22u, 0x48u}, {23u, 0x4Cu}, {30u, 0x50u}, {31u, 0x54u}});
    put(game, frame.at(0x14u), state_argument);
    put(game, frame.at(0x18u), record_argument);
    const u32 ctype = func_08B64C80(game, ios + 0x6Cu);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x24u), 0u);
    put(game, frame.at(0x10u), 0u);
    s32 digits = 0;
    for (;;) {
        // A stream that runs out is dropped (null); a null stream is at its end.
        if (stream != 0u && held == 0xFFFFFFFFu) {
            held = peek_char_r366(game.rt, game.ctx, stream);
            if (held == 0xFFFFFFFFu) stream = 0u;
        }
        if (end_stream != 0u && end_held == 0xFFFFFFFFu) {
            end_held = peek_char_r366(game.rt, game.ctx, end_stream);
            if (end_held == 0xFFFFFFFFu) end_stream = 0u;
        }
        if ((stream == 0u) == (end_stream == 0u) || digits == 4) break;

        const u32 character = stream != 0u ? static_cast<u32>(static_cast<s32>(static_cast<s8>(held))) : 0xFFFFFFFFu;
        const u32 slot = ctype + 0x11Du + (character & 0xFFu);
        s32 narrowed = s8_at(game, slot);
        if (narrowed == 0) {
            const u32 answer = call_virtual(game, ctype, 0x20u, {ctype, character, 0x2Au}).v0;
            if (answer != 0x2Au) put8(game, slot, answer);
            narrowed = static_cast<s8>(answer);
        }
        if (((static_cast<u32>(narrowed) - 0x30u) & 0xFFu) >= 10u) break;
        put(game, frame.at(0x10u), word(game, frame.at(0x10u)) * 10u + static_cast<u32>(narrowed) - 0x30u);
        if (stream != 0u) {
            const u32 at = word(game, stream + 8u);
            if (at < word(game, stream + 0xCu)) {
                put(game, stream + 8u, at + 1u);
            } else {
                call_virtual(game, stream, 0x28u, {stream});
            }
            held = 0xFFFFFFFFu;
        }
        ++digits;
    }
    if (digits == 2 || digits == 4) {
        if (digits == 4) put(game, frame.at(0x10u), word(game, frame.at(0x10u)) - 0x76Cu);
        const u32 value = word(game, frame.at(0x10u));
        put(game, word(game, frame.at(0x18u)) + 0x14u, value);
    } else {
        const u32 state = word(game, frame.at(0x14u));
        put(game, state, word(game, state) | 4u);
    }
    if ((stream == 0u) == (end_stream == 0u)) {
        const u32 state = word(game, frame.at(0x14u));
        put(game, state, word(game, state) | 2u);
    }
    put(game, frame.at(0x20u), stream);
    put(game, frame.at(0x24u), held);
    return pair(word(game, frame.at(0x20u)), word(game, frame.at(0x24u)));
}

} // namespace gt::game

GT_DECOMP(0x08C65F04u, gt::game::st_08C5BD6C_r366::func_08C65F04, gt::ReturnKind::DoubleWord);
