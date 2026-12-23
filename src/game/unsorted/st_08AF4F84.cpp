// Structured rewrites of functions from 08AF4F84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF4F84 {

using namespace gt::game::structured;

// Tail call to 0x08AF4F34 with (0, 0xFFFF) as its first two arguments.
void func_08AF4F84(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08AF4F34u, {0u, 0xFFFFu});
}

// Returns 1 when the word at +0 is the tag "3SXT" or "3SXt" (0x54585333 / 0x74585333), else 0.
void func_08AF6CE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 tag = word(rt, argument(ctx, 0));
    give(ctx, ((tag + 0xABA7ACCDu) == 0u ? 1u : 0u) | ((tag + 0x8BA7ACCDu) == 0u ? 1u : 0u));
}

// Sets up the record at +0: the half at +0xE is 1 when the half at +4 is at least 2, bytes +0x16/+0x17 are 1, the half at +0xC
// and the word at +0x10 are 0, and the half at +0x14 is 1 when the float at the word +8 is negative (NaN gives 0).
// Returns that flag in v0 (the high word of the pair is not part of the result).
void func_08AF6FE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 source = word(rt, record + 8u);
    const u32 kind = u16_at(rt, record + 4u);
    put16(rt, record + 0xEu, kind >= 2u ? 1u : 0u);
    put8(rt, record + 0x17u, 1u);
    put16(rt, record + 0xCu, 0u);
    put(rt, record + 0x10u, 0u);
    put8(rt, record + 0x16u, 1u);
    const bool negative = float_at(rt, source) < 0.0f;
    const u32 flag = negative ? 1u : 0u;
    put16(rt, record + 0x14u, flag);
    give(ctx, flag);
}

// If 0x08AF6D14(self) holds, tail-calls 0x08AF7504(self); otherwise returns its result (0).
void func_08AF75A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holds = call(rt, ctx, 0x08AF6D14u, {self});
    give(ctx, holds);
    if (holds != 0u) tail_call(ctx, 0x08AF7504u, {self});
}

// Returns 0 when the float argument is above the threshold at 0x08CE0A14, 1 when above half of it, 2 when above a quarter, else 3.
void func_08AF826C(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_argument(ctx, 0);
    const float threshold = float_at(rt, 0x08CE0A14u);
    if (threshold < value) {
        give(ctx, 0u);
        return;
    }
    const float half = threshold * 0.5f;
    if (half < value) {
        give(ctx, 1u);
        return;
    }
    const float quarter = threshold * 0.25f;
    give(ctx, quarter < value ? 2u : 3u);
}

// Gives the 12-byte slot base + index*12 a new key and refreshes it (0x08AF6CE0(key)), unless it already has that key.
void func_08AF8858(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 slot = base + index * 12u;
    const u32 current = word(rt, slot);
    give(ctx, current);
    if (current == key) return;
    put(rt, slot + 4u, 0u);
    put(rt, slot, key);
    tail_call(ctx, 0x08AF6CE0u, {key});
}

// Tail call to 0x08AF961C with (1, 0xFFFF) as its first two arguments.
void func_08AF96B4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08AF961Cu, {1u, 0xFFFFu});
}

// Calls 0x08B58960 with the floats at +0x20/+0x24 of self, then 0x08B52A08 on self+0x2C; returns 1 when that returns non-zero.
void func_08AFAC20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B58960u, {}, {float_at(rt, self + 0x20u), float_at(rt, self + 0x24u)});
    const u32 found = call(rt, ctx, 0x08B52A08u, {self + 0x2Cu});
    give(ctx, found != 0u ? 1u : 0u);
}

// Initialises the object at a0: vtable 0x08CD7798 at +0, zeros at +4..+0x20, 1.0f at +0x24 (f0 = 1.0f).
void func_08AFB324(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give(ctx, 0x08CD7798u);
    give_float(ctx, 1.0f);
    put(rt, object, 0x08CD7798u);
    put_float(rt, object + 0x24u, 1.0f);
    for (u32 offset = 4u; offset < 0x24u; offset += 4u) put(rt, object + offset, 0u);
}

} // namespace st_08AF4F84
} // namespace gt::game

GT_DECOMP(0x08AF4F84u, gt::game::st_08AF4F84::func_08AF4F84, gt::ReturnKind::Word);
GT_DECOMP(0x08AF6CE8u, gt::game::st_08AF4F84::func_08AF6CE8, gt::ReturnKind::Word);
GT_DECOMP(0x08AF6FE0u, gt::game::st_08AF4F84::func_08AF6FE0, gt::ReturnKind::Word);
GT_DECOMP(0x08AF75A0u, gt::game::st_08AF4F84::func_08AF75A0, gt::ReturnKind::Word);
GT_DECOMP(0x08AF826Cu, gt::game::st_08AF4F84::func_08AF826C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF8858u, gt::game::st_08AF4F84::func_08AF8858, gt::ReturnKind::Word);
GT_DECOMP(0x08AF96B4u, gt::game::st_08AF4F84::func_08AF96B4, gt::ReturnKind::Word);
GT_DECOMP(0x08AFAC20u, gt::game::st_08AF4F84::func_08AFAC20, gt::ReturnKind::Word);
GT_DECOMP(0x08AFB324u, gt::game::st_08AF4F84::func_08AFB324, gt::ReturnKind::Word);
