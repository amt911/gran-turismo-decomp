// Structured rewrites of functions from 088824B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088824B8 {

using namespace gt::game::structured;

// func_088824B8(self, value): calls 0x0888244C(word(self + 0xC), word(self + 8)), then stores the float value
// at +0x16F8 of the object word(self + 0xC).
void func_088824B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), bits_of(value));
    call(rt, ctx, 0x0888244Cu, {word(rt, self + 0xCu), word(rt, self + 8u)});
    const u32 object = word(rt, self + 0xCu);
    put_float(rt, object + 0x16F8u, float_of(word(rt, frame.at(0x10u))));
}

// func_08884EF8(self): clears the halfword count at self+0x7A, then for each non-null word of the array at 0x08C89A10 asks
// word(self+0x48) virtual slot 0x30 for an s32 and, when non-negative, stores it as a halfword in the array self+0x7C and increments the count.
void func_08884EF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 owner = word(rt, self + 0x48u);
    put16(rt, self + 0x7Au, 0u);
    if (owner == 0u) return;
    u32 value = word(rt, 0x08C89A10u);
    put(rt, frame.at(4u), word(rt, 0x08C89A14u));
    put(rt, frame.at(0u), value);
    if (value != 0u) {
        u32 cursor = frame.at(4u);
        do {
            owner = word(rt, self + 0x48u);
            const s32 result = signed_of(call_virtual(rt, ctx, owner, 0x30u, {owner, value}));
            if (result >= 0) {
                const u32 count = u16_at(rt, self + 0x7Au);
                const u32 slot = self + (static_cast<u32>(static_cast<s32>(static_cast<s16>(count))) * 2u) + 0x7Cu;
                put16(rt, slot, static_cast<u32>(result));
                put16(rt, self + 0x7Au, count + 1u);
            }
            value = word(rt, cursor);
            cursor += 4u;
        } while (value != 0u);
        give(ctx, value);
    }
}

// func_08884FE4(self): stores 1.0f at self+0x170 and returns it in f0.
void func_08884FE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    give_float(ctx, 1.0f);
    put_float(rt, self + 0x170u, 1.0f);
}

// func_088854A8(self): returns the pair {u8 at (word(word(self+0xC)+0x40)->+0x30)+0x13, word at that +0x14}, or {0, 0} when either word is null.
void func_088854A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 low = 0u;
    u32 high = 0u;
    const u32 holder = word(rt, word(rt, self + 0xCu) + 0x40u);
    if (holder != 0u) {
        const u32 object = word(rt, holder + 0x30u);
        high = word(rt, object + 0x14u);
        low = u8_at(rt, object + 0x13u);
    }
    give_pair(ctx, low, high);
}

// func_08886E88(): returns the constant 60.0f in f0.
void func_08886E88(Runtime &rt, AllegrexContext &ctx) {
    give_float(ctx, 60.0f);
}

// func_08886FCC(self): returns 4 when the byte at self+0xC is zero, else 1.
void func_08886FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = u8_at(rt, argument(ctx, 0) + 0xCu);
    give(ctx, flag == 0u ? 4u : 1u);
}

// func_08889D4C(holder, node): appends node to the list at word(holder) (tail at +4, head at +0, count at +8),
// clears node+4, returns node+4 (0 when node is null) and the new count in v1.
void func_08889D4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = word(rt, argument(ctx, 0));
    const u32 node = argument(ctx, 1);
    const u32 tail = word(rt, list + 4u);
    if (tail != 0u) {
        put(rt, list + 4u, node);
        put(rt, tail + 4u, node);
    } else {
        put(rt, list + 4u, node);
        put(rt, list, node);
    }
    const u32 link = node == 0u ? 0u : node + 4u;
    put(rt, link, 0u);
    put(rt, list + 8u, word(rt, list + 8u) + 1u);
    give(ctx, link);
}

// func_0888A23C(self, a1, a3): tail-calls 0x0888A0F4(node+8, a1, node, a3) with node = word(self).
void func_0888A23C(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = word(rt, argument(ctx, 0));
    tail_call(ctx, 0x0888A0F4u, {node + 8u, argument(ctx, 1), node, argument(ctx, 3)});
}

// func_0888B29C(self): builds a 0x18-byte record in the frame (0x1B, 0, 0, 0, byte 0) and calls 0x088936A4(word(self+0x18), record).
void func_0888B29C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(0u), 0x1Bu);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put8(rt, frame.at(0x14u), 0u);
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
}

} // namespace st_088824B8
} // namespace gt::game

GT_DECOMP(0x088824B8u, gt::game::st_088824B8::func_088824B8, gt::ReturnKind::Word);
GT_DECOMP(0x08884EF8u, gt::game::st_088824B8::func_08884EF8, gt::ReturnKind::Word);
GT_DECOMP(0x08884FE4u, gt::game::st_088824B8::func_08884FE4, gt::ReturnKind::Word);
GT_DECOMP(0x088854A8u, gt::game::st_088824B8::func_088854A8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08886E88u, gt::game::st_088824B8::func_08886E88, gt::ReturnKind::Float);
GT_DECOMP(0x08886FCCu, gt::game::st_088824B8::func_08886FCC, gt::ReturnKind::Word);
GT_DECOMP(0x08889D4Cu, gt::game::st_088824B8::func_08889D4C, gt::ReturnKind::Word);
GT_DECOMP(0x0888A23Cu, gt::game::st_088824B8::func_0888A23C, gt::ReturnKind::Word);
GT_DECOMP(0x0888B29Cu, gt::game::st_088824B8::func_0888B29C, gt::ReturnKind::Word);
