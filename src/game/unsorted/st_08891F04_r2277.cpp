// Structured rewrites of functions from 08891F04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08891F04_r2277 {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_08891F04_r2277
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08891F04_r2277;

// Formats a number (a0, a1 = its two words; a3 = decimals) into the buffer (t0, size t1), then rewrites it with a '.'
// before the decimals and, when a group size (a2) is given, a ',' between groups; the text is built backwards on the
// stack and copied back.
GT_FUNCTION(0x08ABE3A4u, format_decimal_number, Void, (Game &game, u32 low, u32 high, s32 group, s32 decimals, Ptr<u8> buffer, u32 size)) {
    GT_FRAME(0xA0u);
    // The caller's registers stay in the frame: a text buffer that reaches up here reads them.
    const Saved saved(game.rt, game.ctx, frame, {{19u, 0x8Cu}, {18u, 0x88u}, {17u, 0x84u}, {31u, 0x90u}, {16u, 0x80u}});
    gt_libc_snprintf(game, buffer, size, text_08CB467C, static_cast<u32>(decimals), low, high);
    const s32 length = signed_of(gt_libc_strlen(game, buffer));
    put8(game, frame.at(0x7Fu), 0u);
    s32 position = 0x7E;
    if (length > 0) {
        u32 source = buffer + static_cast<u32>(length) - 1u;
        u32 index = 1u - static_cast<u32>(decimals);  // wraps like the original's
        s32 copied = 0;
        do {
            put8(game, frame.at(static_cast<u32>(position)), *Ptr<u8>{source});
            ++copied;
            s32 next = position - 1;
            if (copied < length && s8_at(game, source - 1u) != '-') {
                if (decimals != 0 && decimals == copied) {
                    put8(game, frame.at(static_cast<u32>(next)), '.');
                    next = position - 2;
                } else if (group != 0 && remainder(signed_of(index), group) == 0) {
                    put8(game, frame.at(static_cast<u32>(next)), ',');
                    next = position - 2;
                }
            }
            position = next;
            --source;
            ++index;
        } while (length != copied);
    }
    // Not more digits than decimals: pad with zeros and put "0." in front.
    if (decimals >= length) {
        // the difference wraps like the original's (signed overflow here would let the compiler add a '0')
        const u32 zeros = static_cast<u32>(decimals) - static_cast<u32>(length);
        if (signed_of(zeros) > 0) {
            for (u32 index = 0u; index != zeros; ++index) {
                put8(game, frame.at(static_cast<u32>(position)), '0');
                --position;
            }
        }
        put8(game, frame.at(static_cast<u32>(position - 1)), '0');
        put8(game, frame.at(static_cast<u32>(position)), '.');
        position -= 2;
    }
    libc_strncpy(game, buffer, frame.at(static_cast<u32>(position + 1)), size);
    // v0 stays as the last call left it.
}

} // namespace gt::game

