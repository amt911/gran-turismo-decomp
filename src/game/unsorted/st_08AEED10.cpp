// Structured rewrites of functions from 08AEED10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEED10 {

using namespace gt::game::structured;

// (range): the [begin, end) pair at *range is halved to one element: twice the number of halvings goes to 0x08C3EEE0 and
// 0x08C3E9B0 with (begin, end); an empty range returns immediately (v0 = 0).
void func_08AF1124(Runtime &rt, AllegrexContext &ctx) {
    const u32 range = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 begin = word(rt, range);
    const u32 end = word(rt, range + 4u);
    if (begin == end) {
        give(ctx, 0u);
        return;
    }
    s32 count = static_cast<s32>(end - begin) >> 3;
    u32 halvings = 0u;
    while (count != 1) {
        count >>= 1;
        ++halvings;
    }
    const u32 twice = halvings << 1u;
    call(rt, ctx, 0x08C3EEE0u, {begin, end, twice});
    {
        GuestFrame tail_frame(ctx, 0x10u);
        tail_call(ctx, 0x08C3E9B0u, {begin, end, twice});
    }
}

} // namespace st_08AEED10
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AEED10;

// (this, count, value): 0x08AEEEF4(this, count, value), then the seven-argument command 0x08AEED10(this, 1, count, value, 0, 0, 0)
// and 0x08AEEFD4(this, 1). v0 = the last call's result.
GT_FUNCTION(0x08AEEE50u, func_08AEEE50, Void, (Game &game, u32 self, u32 count, u32 value)) {
    Frame frame(game, 0x10u);
    func_08AEEEF4(game, self);
    func_08AEED10(game, self, 1u, count, value, 0u, 0u, 0u);
    func_08AEEFD4(game, self, 1u);
}

// (this, x, a, b, c, d): 0x08AEED10(this, 2, x, a, b, c, d), the command variant with the selector 2.
GT_FUNCTION(0x08AEEEB8u, func_08AEEEB8, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    Frame frame(game, 0x10u);
    func_08AEED10(game, a0, 2u, a1, a2, a3, a4, a5);
}

// (self, source): reads two fixed-point (12-bit) lookups of source fields +4/+8 and +0xC, multiplies them by the table row at
// 0x08CE09D0 indexed by source+0x24/+0x1C, optionally averages the two through 0x08AD9860, and writes the results to the
// rows of 0x08D41AD0 for self+0x18 == 1 or 2 (with 0x08AEDB60 for 2); returns 2 for any other selector.
GT_FUNCTION(0x08AEF1D0u, func_08AEF1D0, Void, (Game &game, u32 self, u32 source)) {
    constexpr u32 kState = 0x08D41AD0u;
    Frame frame(game, 0x20u);
    const s32 base = static_cast<s32>((word(game, source + 0xCu) >> 1) & 0xFFFu);
    const s32 lookup1 = static_cast<s32>(func_08AF0E9C(game, static_cast<u32>(base + 0x600)));
    const s32 scale_a = (static_cast<s32>(word(game, source + 4u)) * lookup1) >> 12;
    const s32 lookup2 = static_cast<s32>(func_08AF0E9C(game, static_cast<u32>(base + 0x200)));
    const s32 product_b = static_cast<s32>(word(game, source + 8u)) * lookup2;
    const s32 scale_b = product_b >> 12;
    const u32 entry = 0x08CE09D0u + 8u * (2u * word(game, source + 0x24u) + word(game, source + 0x1Cu));
    const s32 raw_a = static_cast<s32>(word(game, entry + 4u)) * scale_b;
    const s32 raw_b = static_cast<s32>(word(game, entry)) * scale_a;
    s32 value_b = raw_b >> 12;
    s32 value_a = raw_a >> 12;
    if (func_08AD9860(game) == 0u) {
        value_b = (value_b + value_a) >> 1;
        value_a = value_b;
    }
    const s32 selector = static_cast<s32>(word(game, self + 0x18u));
    const u32 index = word(game, self + 0x1Cu);
    if (selector == 1) {
        const u32 row = kState + 8u * index;
        const s32 field14 = static_cast<s32>(word(game, source + 0x14u));
        const s32 field18 = static_cast<s32>(word(game, source + 0x18u));
        put16(game, row + 0x1A4u, static_cast<u32>(value_b * field14 >> 12));
        put16(game, row + 0x1A6u, static_cast<u32>(value_a * field14 >> 12));
        put16(game, row + 0x1A8u, static_cast<u32>(value_b * field18 >> 12));
        put16(game, row + 0x1AAu, static_cast<u32>(value_a * field18 >> 12));
        const u32 state = word(game, kState + 0x4B0u) + 0x6Cu * index;
        u32 flags = word(game, state + 4u) | 0x40u;
        put(game, state + 4u, flags);
        put(game, state + 0x1Cu, static_cast<u32>(value_b * field14 >> 12));
        flags = word(game, state + 4u) | 0x80u;
        put(game, state + 4u, flags);
        put(game, state + 0x20u, static_cast<u32>(value_a * field14 >> 12));
        flags = word(game, state + 4u) | 0x100u;
        put(game, state + 4u, flags);
        put(game, state + 0x24u, static_cast<u32>(value_b * field18 >> 12));
        put(game, state + 0x28u, static_cast<u32>(value_a * field18 >> 12));
        flags = word(game, state + 4u) | 0x200u;
        put(game, state + 4u, flags);
        return;
    }
    if (selector == 2) {
        const u32 row = kState + 8u * index;
        const s32 field14 = static_cast<s32>(word(game, source + 0x14u));
        put16(game, row + 0x2A4u, static_cast<u32>(value_b * field14 >> 12));
        put16(game, row + 0x2A6u, static_cast<u32>(value_a * field14 >> 12));
        func_08AEDB60(game, index, static_cast<u32>(value_b * field14 >> 12), static_cast<u32>(value_a * field14 >> 12));
        return;
    }
}

// (index): runs the entry index (56 bytes) of the table at 0x08D41B6C through 0x08AEF484 in state 1 or 0x08AEF714 in state 2;
// other states just return (v0 = state, or 2 / 1 from the tests).
GT_FUNCTION(0x08AEF874u, func_08AEF874, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 entry = word(game, 0x08D41B6Cu) + 56u * a0;
    const u32 state = word(game, entry + 0x18u);
    Frame frame(game, 0x10u);
    if (state == 1u) {
        func_08AEF484(game, entry, a1, a2, a3);
        return;
    }
    if (state == 2u) {
        func_08AEF714(game, entry, a1, a2);
        return;
    }
}

// (this, shared, x, flag, flag2): copies the shared pointer at shared (retaining its block), passes the copy on the stack to
// 0x08AF188C(this, &copy, x, 0, flag, flag2) and releases the copy afterwards.
GT_FUNCTION(0x08AF1B78u, func_08AF1B78, Void, (Game &game, u32 self, u32 source, u32 x, u32 a3, u32 a4)) {
    const u32 flag = a3 & 0xFFu;
    const u32 flag2 = a4 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 control = word(game, source + 4u);
    put(game, frame.at(0u), word(game, source));
    put(game, frame.at(4u), control);
    if (control != 0u) put(game, control + 4u, word(game, control + 4u) + 1u);
    func_08AF188C(game, self, frame.at(0u), x, 0u, flag, flag2);
    release_block(game, word(game, frame.at(4u)));
}

} // namespace gt::game

GT_DECOMP(0x08AF1124u, gt::game::st_08AEED10::func_08AF1124, gt::ReturnKind::Word);
