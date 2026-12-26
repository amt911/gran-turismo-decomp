// Structured rewrites of functions from 08931BB8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08931BB8 {

using namespace gt::game::structured;

// Fills a stack record from the object's +0x40/+0x44 pair through 0x089363FC and 0x08936584 and returns the byte at
// record+0x24.
void func_089326F4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = argument(ctx, 0);
    const GuestResult keyed = call_full(rt, ctx, 0x089363FCu, {self});
    const u32 second = word(rt, self + 0x40u);
    const u32 third = word(rt, self + 0x44u);
    call(rt, ctx, 0x08936584u, {keyed.v0, keyed.a1, second, third, frame.at(0u)});
    give(ctx, u8_at(rt, frame.at(0x24u)));
}

} // namespace st_08931BB8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08931BB8;

// Constructor for the object at `self`: installs the vtable 0x08CC67A8, allocates a 0xA0-byte block kept at self+4,
// runs 0x0893168C(self) and finishes in 0x08931B58(self).
GT_FUNCTION(0x08931BB8u, func_08931BB8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC67A8u);
        const u32 block = func_08937AF4(game, 0xA0u);
        put(game, self + 4u, block);
        func_0893168C(game, self);
    }
    func_08931B58(game, self);
}

// Checks the triple (a1, a2, a3) against the object `self` through 0x089363FC and 0x089368DC; when the check passes
// stores a2 at self+0x10 and a3 at self+0x14 and returns 1, otherwise returns 0.
GT_FUNCTION(0x08931CA0u, func_08931CA0, Word, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x10u);
    const u32 handle = func_089363FC(game);
    const u32 ok = func_089368DC(game, handle, first, second, third);
    u32 answer = 0u;
    if (ok != 0u) {
        put(game, self + 0x10u, second);
        answer = 1u;
        put(game, self + 0x14u, third);
    }
    return answer;
}

// Runs 0x08931B20 on the arguments, then looks the triple (a2, a3) up in a stack slot; a non-zero lookup result is
// stored at self+0x18 and the function returns 1, otherwise 0.
GT_FUNCTION(0x08931FF0u, func_08931FF0, Word, (Game &game, u32 self, u32 a1, u32 value2, u32 value3)) {
    Frame frame(game, 0x20u);
    func_08931B20(game, self);
    const u32 handle = func_089363FC(game);
    const u32 found = func_08936748(game, handle, a1, value2, value3, frame.at(0u));
    u32 answer = 0u;
    if (found != 0u) {
        put(game, self + 0x18u, found);
        answer = 1u;
    }
    return answer;
}

// Looks up entry `index` in the table at self+0x18 (when index < 0x0893205C(self) signed) and returns the pair of
// words at entry+0x10 and entry+0x14, or (-1, -1) when the index is out of range.
GT_FUNCTION(0x089320A4u, func_089320A4, DoubleWord, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 count = func_0893205C(game, self);
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (signed_of(index) < signed_of(count)) {
        const u32 entry = word(game, self + 0x18u) + index * 16u;
        low = word(game, entry + 0x10u);
        high = word(game, entry + 0x14u);
    }
    return pair(low, high);
}

// Looks up entry `index` in the table at self+0x18 (when index < 0x0893205C(self) signed) and returns the pair of
// words at entry+0x8 and entry+0xC, or (-1, -1) when the index is out of range.
GT_FUNCTION(0x08932100u, func_08932100, DoubleWord, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 count = func_0893205C(game, self);
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (signed_of(index) < signed_of(count)) {
        const u32 entry = word(game, self + 0x18u) + index * 16u;
        low = word(game, entry + 0x8u);
        high = word(game, entry + 0xCu);
    }
    return pair(low, high);
}

// Interpolates a1..a2 at step t0 of a3 (a3 = count): a1 + (t0 - 1) * (a2 - a1) / (a3 - 1) signed; returns a1 when a3 < 2.
GT_FUNCTION(0x089324F8u, func_089324F8, Word, (Game &, u32, s32 first, u32 a2, s32 count, u32 a4)) {
    if (count < 2) {
        return static_cast<u32>(first);
    }
    const s32 index = signed_of(a4 - 1u);
    const s32 span = signed_of(a2) - first;
    const s32 scaled = static_cast<s32>(static_cast<s64>(index) * span);
    return static_cast<u32>(first) + static_cast<u32>(quotient(scaled, count - 1));
}

// Fills a stack record from the object's +0x40/+0x44 pair through 0x089363FC and 0x08936584 and returns 1 when the
// byte at record+0x23 is 7, else 0.
GT_FUNCTION(0x08932644u, func_08932644, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 manager = func_089363FC(game);
    const u32 second = word(game, self + 0x40u);
    const u32 third = word(game, self + 0x44u);
    func_08936584(game, manager, 0u, second, third, frame.at(0u));
    return u8_at(game, frame.at(0x23u)) == 7u ? 1u : 0u;
}

// Fills a stack record from the object's +0x30/+0x34 pair through 0x089363FC and 0x08936584, then passes the record's
// word at +8 and the word at +0x1EC of 0x089363FC() to 0x08937D90.
GT_FUNCTION(0x08932B28u, func_08932B28, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x90u);
    const u32 manager = func_089363FC(game);
    const u32 second = word(game, self + 0x30u);
    const u32 third = word(game, self + 0x34u);
    func_08936584(game, manager, 0u, second, third, frame.at(0u));
    const u32 again = func_089363FC(game);
    return func_08937D90(game, word(game, again + 0x1ECu), word(game, frame.at(8u)));
}

// Fills a stack record from self+0 and self+4; zero returns 0. Otherwise the byte at record+0x15 picks: 1 -> 3,
// 2 -> 2, 0 or 3 -> 0x08932BFC(self, 3 or 0) > 0, anything else 0.
GT_FUNCTION(0x08932C5Cu, func_08932C5C, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x30u);
        const u32 handle = func_089363FC(game);
        const u32 ok = func_08936584(game, handle, 0u, word(game, self), word(game, self + 4u), frame.at(0u));
        if (ok != 0u) {
            const u32 kind = u8_at(game, frame.at(0x15u));
            if (kind == 1u) {
                result = 3u;
            } else if (kind == 2u) {
                result = 2u;
            } else if (kind == 0u || kind == 3u) {
                const u32 probe = func_08932BFC(game, self);
                result = signed_of(probe) > 0 ? 1u : 0u;
            } else {
                result = 0u;
            }
        }
    }
    return result;
}

} // namespace gt::game

GT_DECOMP(0x089326F4u, gt::game::st_08931BB8::func_089326F4, gt::ReturnKind::Word);
