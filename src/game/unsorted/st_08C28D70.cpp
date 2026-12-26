// Structured rewrites of functions from 08C28D70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C28D70 {

using namespace gt::game::structured;

// Copies the 0x10-byte record at a2 into the one at a0: 0x08A6972C(a0) first, then the words at +0 and +4, the
// 0x08B88F44(a0+0xC, a2+8) copy, and the word at +0xC.
void func_08C2BB2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    call(rt, ctx, 0x08A6972Cu, {record});
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    put(rt, record + 4u, first);
    put(rt, record + 8u, second);
    call(rt, ctx, 0x08B88F44u, {record + 0xCu, source + 8u});
    const u32 tail_word = word(rt, source + 0xCu);
    put(rt, record + 0x10u, tail_word);
    give(ctx, tail_word);
}

} // namespace st_08C28D70
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C28D70;

// Destructor of an object (a0): stores vtable 0x08CD41C8 at +0, destroys the holder at +8, stores vtable 0x08CD1F30
// at +0 and tail-calls the holder destructor on +4.
GT_FUNCTION(0x08C29860u, func_08C29860, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD41C8u);
        gt_core_holder_destroy(game, self + 8u);
        put(game, self, 0x08CD1F30u);
    }
    return gt_core_holder_destroy(game, self + 4u);
}

// Copies the words in [first, last) (a0, a1) to the address at cursor (a2), advancing the cursor; a null cursor skips the
// stores; returns the advanced cursor.
GT_FUNCTION(0x08C2AA50u, func_08C2AA50, Word, (Game &game, u32 first, u32 last, u32 cursor)) {
    while (first != last) {
        if (cursor != 0u) put(game, cursor, word(game, first));
        first += 4u;
        cursor += 4u;
    }
    return cursor;
}

// Destructor of an object (a0): stores vtable 0x08CD48A8 at +0, destroys the holder at +4, stores vtable 0x08CBE7C8
// at +0 and tail-calls 0x08B64654(self).
GT_FUNCTION(0x08C2DE90u, func_08C2DE90, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD48A8u);
        gt_core_holder_destroy(game, self + 4u);
        put(game, self, 0x08CBE7C8u);
    }
    func_08B64654(game, self);
}

// Destroys a circular list whose head is a0 (the last node points back at the head): every node but the head is
// released with 0x08A5BC54(node, 0xC, 4), reading the next node before the call.
GT_FUNCTION(0x08C2F9A4u, func_08C2F9A4, Void, (Game &game, u32 head)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, head);
    while (node != head) {
        const u32 next = word(game, node);
        func_08A5BC54(game, node);
        node = next;
    }
}

// Divides the 64-bit value out[4]:out[0] by d = hi:lo (a3:a2) in steps of 4d, 4d, 2d and d: writes the remainder
// back to out[0] and out[4] and returns the quotient (v0) and the high word of the remainder (v1).
GT_FUNCTION(0x08C3029Cu, func_08C3029C, Word, (Game &game, u32 out, u32, u32 lo, u32 hi)) {
    u32 result = 0u;
    const u64 d = (static_cast<u64>(hi) << 32) | lo;
    const u64 d4 = d << 2;
    const u64 d2 = d << 1;
    u64 n = (static_cast<u64>(word(game, out + 4u)) << 32) | word(game, out);
    u32 quotient = 0u;
    if (n >= d4) {
        n -= d4;
        quotient = 4u;
        if (n >= d4) {
            n -= d4;
            quotient = 8u;
        }
    }
    if (n >= d2) {
        n -= d2;
        quotient += 2u;
    }
    if (n >= d) {
        n -= d;
        quotient += 1u;
    }
    result = quotient;
    put(game, out, static_cast<u32>(n));
    put(game, out + 4u, static_cast<u32>(n >> 32));
    return result;
}

// For count (a1) entries 4 bytes apart starting at address (a0), calls 0x08B88F44(entry, argument a2) for each non-null
// entry; a zero count returns at once.
GT_FUNCTION(0x08C30E0Cu, func_08C30E0C, Void, (Game &game, u32 entry, u32 count, u32 argument_value)) {
    Frame frame(game, 0x20u);
    if (count == 0u) return;
    u32 index = 0u;
    do {
        ++index;
        if (entry != 0u) func_08B88F44(game, entry, argument_value);
        entry += 4u;
    } while (count != index);
}

// Tail jump to 0x08AA195C(a0, sign-extended low byte of a1).
GT_FUNCTION(0x08C31304u, func_08C31304, Void, (Game &game, u32 a0, u32 value)) {
    func_08AA195C(game, a0, static_cast<u32>(static_cast<s32>(static_cast<s8>(value))));
}

// Tail jump to 0x08AA19DC(a0, sign-extended low halfword of a1).
GT_FUNCTION(0x08C3131Cu, func_08C3131C, Void, (Game &game, u32 a0, u32 value)) {
    func_08AA19DC(game, a0, static_cast<u32>(static_cast<s32>(static_cast<s16>(value))));
}

} // namespace gt::game

GT_DECOMP(0x08C2BB2Cu, gt::game::st_08C28D70::func_08C2BB2C, gt::ReturnKind::Word);
