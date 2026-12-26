// Functions from 08810000 on, in address order.
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_08811D30(a0, a1, count, pair): nothing when count < 2. Otherwise o = the word of a value object func_0880F0C0
// fills (func_08A5BB7C(0x08C986F4) when 0) gives r = o->+0xE8; the virtual slot 0x3C of pair->+0 and pair->+4
// (func_08A5BB7C(0x08C986DC) when an object is 0) give x and y; func_08811684(r, r->+0x54, x, t, t, 0) when x and
// func_08811684(r, r->+0x58, y, t + 0x40, t + 0x60, 1) when y, with t = r->+0x23C.
GT_FUNCTION(0x08811D30u, func_08811D30, Void, (Game &game, u32, u32 a1, u32 a2, u32 pair)) {
    if (signed_of(a2) < 2) return;
    Frame frame(game, 0x30u);
    const u32 source = frame.at(0u);
    func_0880F0C0(game, source, a1);
    const u32 owner = word(game, source);
    if (owner == 0u) gt_core_null_object_check(game);
    u32 object = word(game, pair);
    const u32 record = word(game, owner + 0xE8u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, object, 0x3Cu, {object}).v0;
    object = word(game, pair + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, object, 0x3Cu, {object}).v0;
    if (first != 0u) {
        const u32 table = word(game, record + 0x23Cu);
        func_08811684(game, record, word(game, record + 0x54u), first, table, table, 0u);
    }
    if (second != 0u) {
        const u32 table = word(game, record + 0x23Cu);
        func_08811684(game, record, word(game, record + 0x58u), second, table + 0x40u, table + 0x60u, 1u);
    }
    gt_core_holder_destroy(game, source);
}

// func_08813044(self, q): draws a number as eight digits on the window w = self[0xA8] (nothing when null). When func_089DDC94(w) answers other than 0x10 the window is prepared: w[0xE8] = 6, func_089DE054(w, 0x10), func_089DE1BC(w, 0x10) and, for s = 0xE, 0xC, ... 0: f20 += func_0880E024(self + 0x220, w, s, 0x30; f12 = f20, f13 = 0.0f) + 1.0f (the sum is not used afterwards).
// n = the entry self[0x280 + 4 * i] for the first i in 0..3 whose halfword q[0x558 + 2 * i] equals func_08893684(self[4], 0) (0 when none). When n equals self[0x27C] nothing is drawn; otherwise table = self[0x220] and row(d) = table + ((d - (trunc(table[8]) - 1)) << 4) with the four floats at row + 0x300: func_089DB078(w, 0, row(n % 10) floats) draws the lowest digit, then seven times (index 2, 4, .. 0xE) n = n / 10 and func_089DB078(w, index, the floats of row(n % 10), or of the static record D_08CE29F0 (0x08CE29F0) when n is 0).
// self[0x27C] = n at its last value (the quotient left after the loop, as the asm stores s0).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (window == 0u) return;`; `for (u32 i = 0u; i != 4u; ++i) {`; `if (n != word(rt, self + 0x27Cu)) {`
GT_FUNCTION(0x08813044u, func_08813044, Void, (Game &game, u32 self, u32 q)) {
    const Frame original_frame(game, 0x40u);
    const u32 window = word(game, self + 0xA8u);
    if (window == 0u) return;
    const u32 list = self + 0x220u;
    if (func_089DDC94(game, window) != 0x10u) {
        put(game, window + 0xE8u, 6u);
        func_089DE054(game, window, 0x10u);
        float sum = 0.0f;
        func_089DE1BC(game, window, 0x10u);
        for (u32 s = 0xEu; s != 0xFFFFFFFEu; s -= 2u) {
            const float ret = func_0880E024(game, list, window, s, 0x30u, sum, 0.0f);
            sum = sum + (ret + 1.0f);
        }
    }
    const u32 wanted = func_08893684(game, word(game, self + 4u), 0u);
    u32 n = 0u;
    for (u32 i = 0u; i != 4u; ++i) {
        if (static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, q + 0x558u + 2u * i)))) == wanted) {
            n = word(game, self + 0x280u + 4u * i);
            break;
        }
    }
      // the lw v0 of the compare: the v0 the equal case leaves
    if (n != word(game, self + 0x27Cu)) {
        const auto row_of = [&](u32 table, u32 digit) {
            const s32 rows = static_cast<s32>(truncated_word(float_at(game, table + 8u)));
            return table + ((digit - static_cast<u32>(rows - 1)) << 4u) + 0x300u;
        };
        const u32 table = word(game, list);
        const u32 first = row_of(table, n % 10u);
        func_089DB078(game, window, 0u, float_at(game, first), float_at(game, first + 4u), float_at(game, first + 8u), float_at(game, first + 0xCu));
        for (u32 index = 2u; index != 0x10u; index += 2u) {
            n = n / 10u;
            u32 record;
            if (n == 0u) record = 0x08CE29F0u;
            else record = row_of(word(game, list), n % 10u);
            func_089DB078(game, window, index, float_at(game, record), float_at(game, record + 4u), float_at(game, record + 8u), float_at(game, record + 0xCu));
        }
    }
    put(game, self + 0x27Cu, n);
}

} // namespace gt::game
