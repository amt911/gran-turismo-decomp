// Structured rewrites of functions from 08AEED10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEED10 {

using namespace gt::game::structured;

// Appends one seven-word command to the ring buffer at kGlobal+0x500 (head +0x508, length +0x504), advancing head modulo
// length and the counter +0x510, between the two semaphores +0x4F4 and +0x4F8. v0 = the second semaphore's signal result.
void func_08AEED10(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kGlobal = 0x08D41AD0u;
    const u32 words[7] = {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3),
                          argument(ctx, 4), argument(ctx, 5), argument(ctx, 6)};
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08C7AA20u, {word(rt, kGlobal + 0x4F4u), 1u, 0u});
    call(rt, ctx, 0x08C7AA20u, {word(rt, kGlobal + 0x4F8u), 1u, 0u});
    const u32 entry = word(rt, kGlobal + 0x500u) + (word(rt, kGlobal + 0x508u) << 5);
    for (unsigned i = 0u; i < 7u; ++i) put(rt, entry + 4u * i, words[i]);
    put(rt, entry + 0x1Cu, 0u);
    const s32 next = static_cast<s32>(word(rt, kGlobal + 0x508u) + 1u);
    const s32 length = static_cast<s32>(word(rt, kGlobal + 0x504u));
    if (length == 0) {
        rt.unsupported(0x08AEEDC4u, 0x000701CDu, "break 0, 7: divide by zero");
        return;
    }
    const u32 counter = word(rt, kGlobal + 0x510u) + 1u;
    const u32 sema = word(rt, kGlobal + 0x4F8u);
    put(rt, kGlobal + 0x510u, counter);
    put(rt, kGlobal + 0x508u, static_cast<u32>(next % length));
    call(rt, ctx, 0x08C7AA08u, {sema, 1u});
    call(rt, ctx, 0x08C7AA08u, {word(rt, kGlobal + 0x4F0u), 1u});
}

// (this, count, value): 0x08AEEEF4(this, count, value), then the seven-argument command 0x08AEED10(this, 1, count, value, 0, 0, 0)
// and 0x08AEEFD4(this, 1). v0 = the last call's result.
void func_08AEEE50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AEEEF4u, {self, count, value});
    call(rt, ctx, 0x08AEED10u, {self, 1u, count, value, 0u, 0u, 0u});
    call(rt, ctx, 0x08AEEFD4u, {self, 1u});
}

// (this, x, a, b, c, d): 0x08AEED10(this, 2, x, a, b, c, d), the command variant with the selector 2.
void func_08AEEEB8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AEED10u, {argument(ctx, 0), 2u, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3),
                                argument(ctx, 4), argument(ctx, 5)});
}

// (self, source): reads two fixed-point (12-bit) lookups of source fields +4/+8 and +0xC, multiplies them by the table row at
// 0x08CE09D0 indexed by source+0x24/+0x1C, optionally averages the two through 0x08AD9860, and writes the results to the
// rows of 0x08D41AD0 for self+0x18 == 1 or 2 (with 0x08AEDB60 for 2); returns 2 for any other selector.
void func_08AEF1D0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kState = 0x08D41AD0u;
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const s32 base = static_cast<s32>((word(rt, source + 0xCu) >> 1) & 0xFFFu);
    const s32 lookup1 = static_cast<s32>(call(rt, ctx, 0x08AF0E9Cu, {static_cast<u32>(base + 0x600)}));
    const s32 scale_a = (static_cast<s32>(word(rt, source + 4u)) * lookup1) >> 12;
    const s32 lookup2 = static_cast<s32>(call(rt, ctx, 0x08AF0E9Cu, {static_cast<u32>(base + 0x200)}));
    const s32 product_b = static_cast<s32>(word(rt, source + 8u)) * lookup2;
    const s32 scale_b = product_b >> 12;
    const u32 entry = 0x08CE09D0u + 8u * (2u * word(rt, source + 0x24u) + word(rt, source + 0x1Cu));
    const s32 raw_a = static_cast<s32>(word(rt, entry + 4u)) * scale_b;
    const s32 raw_b = static_cast<s32>(word(rt, entry)) * scale_a;
    s32 value_b = raw_b >> 12;
    s32 value_a = raw_a >> 12;
    if (call(rt, ctx, 0x08AD9860u, {static_cast<u32>(raw_a), static_cast<u32>(product_b)}) == 0u) {
        value_b = (value_b + value_a) >> 1;
        value_a = value_b;
    }
    const s32 selector = static_cast<s32>(word(rt, self + 0x18u));
    const u32 index = word(rt, self + 0x1Cu);
    if (selector == 1) {
        const u32 row = kState + 8u * index;
        const s32 field14 = static_cast<s32>(word(rt, source + 0x14u));
        const s32 field18 = static_cast<s32>(word(rt, source + 0x18u));
        put16(rt, row + 0x1A4u, static_cast<u32>(value_b * field14 >> 12));
        put16(rt, row + 0x1A6u, static_cast<u32>(value_a * field14 >> 12));
        put16(rt, row + 0x1A8u, static_cast<u32>(value_b * field18 >> 12));
        put16(rt, row + 0x1AAu, static_cast<u32>(value_a * field18 >> 12));
        const u32 state = word(rt, kState + 0x4B0u) + 0x6Cu * index;
        u32 flags = word(rt, state + 4u) | 0x40u;
        put(rt, state + 4u, flags);
        put(rt, state + 0x1Cu, static_cast<u32>(value_b * field14 >> 12));
        flags = word(rt, state + 4u) | 0x80u;
        put(rt, state + 4u, flags);
        put(rt, state + 0x20u, static_cast<u32>(value_a * field14 >> 12));
        flags = word(rt, state + 4u) | 0x100u;
        put(rt, state + 4u, flags);
        put(rt, state + 0x24u, static_cast<u32>(value_b * field18 >> 12));
        put(rt, state + 0x28u, static_cast<u32>(value_a * field18 >> 12));
        flags = word(rt, state + 4u) | 0x200u;
        put(rt, state + 4u, flags);
        give(ctx, flags);
        return;
    }
    if (selector == 2) {
        const u32 row = kState + 8u * index;
        const s32 field14 = static_cast<s32>(word(rt, source + 0x14u));
        put16(rt, row + 0x2A4u, static_cast<u32>(value_b * field14 >> 12));
        put16(rt, row + 0x2A6u, static_cast<u32>(value_a * field14 >> 12));
        call(rt, ctx, 0x08AEDB60u, {index, static_cast<u32>(value_b * field14 >> 12),
                                    static_cast<u32>(value_a * field14 >> 12)});
        return;
    }
    give(ctx, 2u);
}

// (index): runs the entry index (56 bytes) of the table at 0x08D41B6C through 0x08AEF484 in state 1 or 0x08AEF714 in state 2;
// other states just return (v0 = state, or 2 / 1 from the tests).
void func_08AEF874(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = word(rt, 0x08D41B6Cu) + 56u * argument(ctx, 0);
    const u32 state = word(rt, entry + 0x18u);
    GuestFrame frame(ctx, 0x10u);
    if (state == 1u) {
        call(rt, ctx, 0x08AEF484u, {entry});
        return;
    }
    if (state == 2u) {
        call(rt, ctx, 0x08AEF714u, {entry});
        return;
    }
    give(ctx, state);
}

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

// (this, shared, x, flag, flag2): copies the shared pointer at shared (retaining its block), passes the copy on the stack to
// 0x08AF188C(this, &copy, x, 0, flag, flag2) and releases the copy afterwards.
void func_08AF1B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 x = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 flag2 = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 control = word(rt, source + 4u);
    put(rt, frame.at(0u), word(rt, source));
    put(rt, frame.at(4u), control);
    if (control != 0u) put(rt, control + 4u, word(rt, control + 4u) + 1u);
    call(rt, ctx, 0x08AF188Cu, {self, frame.at(0u), x, 0u, flag, flag2});
    release_block(rt, ctx, word(rt, frame.at(4u)));
}

// (object): tail-jumps to the virtual method at slot +8 of the object's vtable, with the same argument.
void func_08AF26B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    tail_call(ctx, word(rt, word(rt, object) + 8u), {object});
}

// (holder, vector): calls 0x08AF2724(*holder) for a vector and returns their dot product in f0 (0 when the result is null).
void func_08AF2758(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 vector = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 other = call(rt, ctx, 0x08AF2724u, {word(rt, holder)});
    float dot = 0.0f;
    if (other != 0u) {
        const float product0 = psp_mul(float_at(rt, vector), float_at(rt, other));
        const float product1 = psp_mul(float_at(rt, vector + 4u), float_at(rt, other + 4u));
        dot = product0 + product1;
        dot = dot + psp_mul(float_at(rt, vector + 8u), float_at(rt, other + 8u));
    }
    give_float(ctx, dot);
}

} // namespace st_08AEED10
} // namespace gt::game

GT_DECOMP(0x08AEED10u, gt::game::st_08AEED10::func_08AEED10, gt::ReturnKind::Word);
GT_DECOMP(0x08AEEE50u, gt::game::st_08AEED10::func_08AEEE50, gt::ReturnKind::Word);
GT_DECOMP(0x08AEEEB8u, gt::game::st_08AEED10::func_08AEEEB8, gt::ReturnKind::Word);
GT_DECOMP(0x08AEF1D0u, gt::game::st_08AEED10::func_08AEF1D0, gt::ReturnKind::Word);
GT_DECOMP(0x08AEF874u, gt::game::st_08AEED10::func_08AEF874, gt::ReturnKind::Void);
GT_DECOMP(0x08AF1124u, gt::game::st_08AEED10::func_08AF1124, gt::ReturnKind::Word);
GT_DECOMP(0x08AF1B78u, gt::game::st_08AEED10::func_08AF1B78, gt::ReturnKind::Void);
GT_DECOMP(0x08AF26B0u, gt::game::st_08AEED10::func_08AF26B0, gt::ReturnKind::Word);
GT_DECOMP(0x08AF2758u, gt::game::st_08AEED10::func_08AF2758, gt::ReturnKind::Float);
