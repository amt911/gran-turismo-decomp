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

