// Structured rewrites of functions from 08A0F0BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A0F0BC {

using namespace gt::game::structured;

namespace {

// The negated float: `neg.s` flips the sign bit even of a NaN, and keeping it out of line stops the compiler folding
// `x + -y` into `x - y` (which changes a NaN's sign).
[[gnu::noinline]] static float neg_s_578(float value) {
    return std::bit_cast<float>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

// Runs virtual slot `slot` of `self` as a tail call with (self, argument): the target is read after the load of the
// table, which stays in v0 when the callee returns.
static void tail_virtual_578(Runtime &rt, AllegrexContext &ctx, u32 self, u32 slot, u32 argument) {
    const u32 table = word(rt, self);
    give(ctx, table);
    tail_call(ctx, word(rt, table + slot), {self, argument});
}

} // namespace

// Runs the virtual +0x1A8 of `self` as a tail call with (self, 0).
void func_08A0F0BC(Runtime &rt, AllegrexContext &ctx) {
    tail_virtual_578(rt, ctx, argument(ctx, 0), 0x1A8u, 0u);
}

// Runs the virtual +0x1A8 of `self` as a tail call with (self, 1).
void func_08A0F15C(Runtime &rt, AllegrexContext &ctx) {
    tail_virtual_578(rt, ctx, argument(ctx, 0), 0x1A8u, 1u);
}

// Runs the virtual +0x1A4 of `self`, then tail-calls its virtual +0x1A8 (read before the call) with (self, answer ^ 1).
void func_08A0F16C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 tail;
    u32 tail_argument;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 table = word(rt, self);
        const u32 method = word(rt, table + 0x1A4u);
        tail = word(rt, table + 0x1A8u);
        const u32 answer = call(rt, ctx, method, {self}) ^ 1u;
        give(ctx, answer);
        tail_argument = answer & 0xFFu;
    }
    tail_call(ctx, tail, {self, tail_argument});
}

// (self): reads the kind in bits 20..23 of the word at +0x60; kind 0 returns the jump-table address 0x08C8E090, otherwise
// runs one of three prefix hooks by the kind's group of five, then tail-calls the virtual 0x1B0/0x1B4/0x1B8 (positions
// 1-3 of the group) or 0x08A0F0CC / 0x08A0F114 (positions 4 and 5) with (self).
void func_08A0F1B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = bit_field(word(rt, self + 0x60u), 20u, 4u);
    give(ctx, 0x08C8E090u + kind * 4u);
    if (kind == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 group = (kind - 1u) / 5u;
        if (group == 0u) call(rt, ctx, 0x08A0F0BCu, {self});
        else if (group == 1u) call(rt, ctx, 0x08A0F15Cu, {self});
        else call(rt, ctx, 0x08A0F16Cu, {self});
    }
    const u32 position = (kind - 1u) % 5u;
    if (position < 3u) {
        tail_virtual_578(rt, ctx, self, 0x1B0u + position * 4u, self);
        return;
    }
    tail_call(ctx, position == 3u ? 0x08A0F0CCu : 0x08A0F114u, {self});
}

// (self): reads the mode in the low nibble of the byte at +0x63; mode 0 returns the jump-table address 0x08C8E0D0,
// otherwise runs one of three prefix hooks by the mode's group of five, then tail-calls the virtual 0x1B0/0x1B4/0x1B8
// (positions 1-3 of the group) or 0x08A0F0CC / 0x08A0F114 (positions 4 and 5) with (self).
void func_08A0F344(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = u8_at(rt, self + 0x63u) & 0xFu;
    give(ctx, 0x08C8E0D0u + mode * 4u);
    if (mode == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 group = (mode - 1u) / 5u;
        if (group == 0u) call(rt, ctx, 0x08A0F0BCu, {self});
        else if (group == 1u) call(rt, ctx, 0x08A0F15Cu, {self});
        else call(rt, ctx, 0x08A0F16Cu, {self});
    }
    const u32 position = (mode - 1u) % 5u;
    if (position < 3u) {
        tail_virtual_578(rt, ctx, self, 0x1B0u + position * 4u, self);
        return;
    }
    tail_call(ctx, position == 3u ? 0x08A0F0CCu : 0x08A0F114u, {self});
}

// (self): walks the nodes from word(self + 0x4C); the first whose virtual +0x174 answers 0 is tail-called through its
// virtual +0x168 with (node), else the chain continues through the node's +0x4C and 0 is returned when it runs out.
void func_08A0F858(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 node = word(rt, self + 0x4Cu);
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        for (;;) {
            const u32 table = word(rt, node);
            const u32 method = word(rt, table + 0x174u);
            if (call(rt, ctx, method, {node}) == 0u) {
                target = word(rt, word(rt, node) + 0x168u);
                break;
            }
            node = word(rt, node + 0x4Cu);
            if (node == 0u) break;
        }
    }
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    tail_call(ctx, target, {node});
}

// (out, source): resets the holder `out` to the empty holder 0x08CF6ED8, then tail-calls the cast 0x08A120A4(out, source).
void func_08A12150(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A120A4u, {out, source});
}

// (self = a holder): the virtual +0x20 gives an object; when it exists the holder's +0x20 is cleared, the object
// released (0x08AF75A0) and, if the holder's byte +0x24 was set, freed and that byte cleared. v0 is 0 when nothing is
// left to free, else the result of the last call.
void func_08A1256C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call_virtual(rt, ctx, self, 0x20u, {self});
    }
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, self + 0x20u, 0u);
    call(rt, ctx, 0x08AF75A0u, {object});
    if (u8_at(rt, self + 0x24u) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::free, {object});
    put8(rt, self + 0x24u, 0u);
}

// (self): locks the mutex at self + 0x10, reads the word at +0x1C0 (in the second call's delay slot, so before it),
// unlocks and returns it.
void func_08A135B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mutex = self + 0x10u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34888u, {mutex});
    const u32 value = word(rt, self + 0x1C0u);
    call(rt, ctx, 0x08B34B24u, {mutex});
    give(ctx, value);
}

// (self): runs 0x08B2E924(self), then tail-calls 0x08A14B14(self).
void func_08A14D6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B2E924u, {self});
    }
    tail_call(ctx, 0x08A14B14u, {self});
}

// (holder, min_x, min_y, max_x, max_y; five output pointers): rotates the four corners and the midpoints of the box
// (min x, min y) / (max x, max y) by the angle in `holder` (word +0 clear: cosine at +4, negated sine at +8; else
// identity) and grows the box around the rotated points. The box floats are stored at the five output pointers.
// v0 is the frame's end address.
void func_08A153C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 min_x = argument(ctx, 1);
    const u32 min_y = argument(ctx, 2);
    const u32 max_x = argument(ctx, 3);
    const u32 max_y = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    float cosine = 1.0f;
    float sine = 0.0f;
    if (word(rt, holder) == 0u) {
        cosine = float_at(rt, holder + 0x4u);
        sine = neg_s_578(float_at(rt, holder + 0x8u));
    }
    const float x0 = float_at(rt, min_x);
    const float x1 = float_at(rt, max_x);
    const float y0 = float_at(rt, min_y);
    const float y1 = float_at(rt, max_y);
    const float mid_x = psp_mul(x0 + x1, 0.5f);
    const float mid_y = psp_mul(y0 + y1, 0.5f);
    put_float(rt, min_x, 999999.0f);
    put_float(rt, max_x, -999999.0f);
    put_float(rt, frame.at(0x8u), x1);
    put_float(rt, min_y, 999999.0f);
    put_float(rt, frame.at(0x10u), mid_x);
    put_float(rt, frame.at(0x14u), y1);
    put_float(rt, frame.at(0x18u), x0);
    put_float(rt, frame.at(0x1Cu), mid_y);
    put_float(rt, frame.at(0x0u), mid_x);
    put_float(rt, max_y, -999999.0f);
    put_float(rt, frame.at(0x4u), y0);
    put_float(rt, frame.at(0xCu), mid_y);
    const u32 end = frame.at(0x20u);
    u32 cursor = frame.at(0x0u);
    do {
        const float point_x = float_at(rt, cursor);
        const float point_y = float_at(rt, cursor + 0x4u);
        const float current_min_x = float_at(rt, min_x);
        float rotated_x = psp_mul(cosine, point_x);
        const float sine_y = psp_mul(sine, point_y);
        float rotated_y = psp_mul(sine, point_x);
        const float cosine_y = psp_mul(cosine, point_y);
        rotated_x = rotated_x - sine_y;
        const bool below = rotated_x < current_min_x;
        rotated_y = rotated_y + cosine_y;
        if (below) put_float(rt, min_x, rotated_x);
        if (float_at(rt, max_x) < rotated_x) put_float(rt, max_x, rotated_x);
        if (rotated_y < float_at(rt, min_y)) put_float(rt, min_y, rotated_y);
        if (float_at(rt, max_y) < rotated_y) put_float(rt, max_y, rotated_y);
        cursor += 0x8u;
    } while (cursor != end);
    give(ctx, end);
}

// (holder, first, second): runs 0x08A153C4(holder, first, first+4, first+8, first+0xC), then tail-calls it with the four
// words at `second`.
void func_08A154E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A153C4u, {holder, first, first + 4u, first + 8u, first + 0xCu});
    }
    tail_call(ctx, 0x08A153C4u, {holder, second, second + 4u, second + 8u, second + 0xCu});
}

} // namespace st_08A0F0BC
} // namespace gt::game

GT_DECOMP(0x08A0F0BCu, gt::game::st_08A0F0BC::func_08A0F0BC, gt::ReturnKind::Word);
GT_DECOMP(0x08A0F15Cu, gt::game::st_08A0F0BC::func_08A0F15C, gt::ReturnKind::Word);
GT_DECOMP(0x08A0F16Cu, gt::game::st_08A0F0BC::func_08A0F16C, gt::ReturnKind::Word);
GT_DECOMP(0x08A0F1B4u, gt::game::st_08A0F0BC::func_08A0F1B4, gt::ReturnKind::Word);
GT_DECOMP(0x08A0F344u, gt::game::st_08A0F0BC::func_08A0F344, gt::ReturnKind::Word);
GT_DECOMP(0x08A0F858u, gt::game::st_08A0F0BC::func_08A0F858, gt::ReturnKind::Word);
GT_DECOMP(0x08A12150u, gt::game::st_08A0F0BC::func_08A12150, gt::ReturnKind::Void);
GT_DECOMP(0x08A1256Cu, gt::game::st_08A0F0BC::func_08A1256C, gt::ReturnKind::Word);
GT_DECOMP(0x08A135B8u, gt::game::st_08A0F0BC::func_08A135B8, gt::ReturnKind::Word);
GT_DECOMP(0x08A14D6Cu, gt::game::st_08A0F0BC::func_08A14D6C, gt::ReturnKind::Word);
GT_DECOMP(0x08A153C4u, gt::game::st_08A0F0BC::func_08A153C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A154E4u, gt::game::st_08A0F0BC::func_08A154E4, gt::ReturnKind::Word);
