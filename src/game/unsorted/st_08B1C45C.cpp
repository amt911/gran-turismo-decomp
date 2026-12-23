// Structured rewrites of functions from 08B1C45C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1C45C {

using namespace gt::game::structured;

// Tail call to 0x08B1C40C with the argument 0 (a0 = 0, a1 = 0xFFFF).
void func_08B1C45C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C40Cu, {0u, 0xFFFFu});
}

// Tail call to 0x08B1C4A4 with the argument 1 (a0 = 1, a1 = 0xFFFF).
void func_08B1C4E8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C4A4u, {1u, 0xFFFFu});
}

// Tail call to 0x08B1C4A4 with the argument 0 (a0 = 0, a1 = 0xFFFF).
void func_08B1C4F4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C4A4u, {0u, 0xFFFFu});
}

// Looks up the entry for (key = a0) in the table 0x08D68A94 with 0x08B1DEB4 and converts its tagged value to a double (v1:v0).
// The default result (a2, a3) comes back when the entry is missing, its tag is outside 0..5 or the tag is unknown.
void func_08B1D5C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    u32 low = argument(ctx, 2);
    u32 high = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = call(rt, ctx, 0x08B1DEB4u, {0x08D68A94u, key, low, high});
    const u32 node = slot != 0u ? word(rt, slot) : 0u;
    if (node != 0u) {
        switch (word(rt, node)) {
        case 0u:
            low = call(rt, ctx, 0x08B71CE0u, {word(rt, node + 8u)});
            high = given_high(ctx);
            break;
        case 1u: {
            const u32 number = word(rt, node + 8u);
            low = call(rt, ctx, 0x08B71CE0u, {number});
            high = given_high(ctx);
            if (static_cast<s32>(number) < 0) {
                low = call(rt, ctx, 0x08B71328u, {low, high, 0u, 0x41F00000u});
                high = given_high(ctx);
            }
            break;
        }
        case 2u:
            low = call(rt, ctx, 0x08B6EE80u, {word(rt, node + 8u), word(rt, node + 0xCu)});
            high = given_high(ctx);
            break;
        case 3u: {
            const u32 value_low = word(rt, node + 8u);
            const u32 value_high = word(rt, node + 0xCu);
            if (static_cast<s32>(call(rt, ctx, 0x08B6EE4Cu, {value_low, value_high, 0u, 0u})) > 0) {
                low = call(rt, ctx, 0x08B6EE80u, {value_low, value_high});
                high = given_high(ctx);
            } else {
                // Unsigned: convert half of it (the low bit kept) and add it to itself.
                const u32 carry = value_high << 31;
                const u32 half_low = (value_low & 1u) | carry | (value_low >> 1);
                const u32 half = call(rt, ctx, 0x08B6EE80u, {half_low, value_high >> 1, carry});
                const u32 half_high = given_high(ctx);
                low = call(rt, ctx, 0x08B71328u, {half, half_high, half, half_high});
                high = given_high(ctx);
            }
            break;
        }
        case 4u:
            low = call(rt, ctx, 0x08B70F28u, {}, {float_at(rt, node + 8u)});
            high = given_high(ctx);
            break;
        case 5u:
            low = word(rt, node + 8u);
            high = word(rt, node + 0xCu);
            break;
        default:
            break;
        }
    }
    give_pair(ctx, low, high);
}

// Tail call to 0x08B1D748 with the argument 1 (a0 = 1, a1 = 0xFFFF).
void func_08B1D7A4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1D748u, {1u, 0xFFFFu});
}

// Tail call to 0x08B1D748 with the argument 0 (a0 = 0, a1 = 0xFFFF).
void func_08B1D7B0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1D748u, {0u, 0xFFFFu});
}

// True when the table 0x08D68A94 has an entry for key = a0 whose first word is nonzero.
void func_08B1D7BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = call(rt, ctx, 0x08B1DEB4u, {0x08D68A94u, key});
    const u32 node = slot != 0u ? word(rt, slot) : 0u;
    give(ctx, node != 0u ? 1u : 0u);
}

// Tail call to 0x08B1DCB8 with the argument 1 (a0 = 1, a1 = 0xFFFF).
void func_08B1DD14(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1DCB8u, {1u, 0xFFFFu});
}

// Tail call to 0x08B1DCB8 with the argument 0 (a0 = 0, a1 = 0xFFFF).
void func_08B1DD20(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1DCB8u, {0u, 0xFFFFu});
}

// Tail call to 0x08B1E00C with the argument 1 (a0 = 1, a1 = 0xFFFF).
void func_08B1E030(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1E00Cu, {1u, 0xFFFFu});
}

// Tail call to 0x08B1E00C with the argument 0 (a0 = 0, a1 = 0xFFFF).
void func_08B1E03C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1E00Cu, {0u, 0xFFFFu});
}

// Walks the list at [0x08D773E4] (next at +0, object at +4); for each object whose inner pointer (+0xC) is set it calls
// strcmp(inner, a0) and keeps the last object whose answer is zero. Returns that object, or 0.
void func_08B1E048(Runtime &rt, AllegrexContext &ctx) {
    const u32 name = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 found = 0u;
    for (u32 node = word(rt, 0x08D773E4u); node != 0u; node = word(rt, node)) {
        const u32 object = word(rt, node + 4u);
        const u32 inner = word(rt, object + 0xCu);
        if (inner != 0u && call(rt, ctx, guest::strcmp, {inner, name}) == 0u) found = object;
    }
    give(ctx, found);
}

} // namespace st_08B1C45C
} // namespace gt::game

GT_DECOMP(0x08B1C45Cu, gt::game::st_08B1C45C::func_08B1C45C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C4E8u, gt::game::st_08B1C45C::func_08B1C4E8, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C4F4u, gt::game::st_08B1C45C::func_08B1C4F4, gt::ReturnKind::Word);
GT_DECOMP(0x08B1D5C0u, gt::game::st_08B1C45C::func_08B1D5C0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B1D7A4u, gt::game::st_08B1C45C::func_08B1D7A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B1D7B0u, gt::game::st_08B1C45C::func_08B1D7B0, gt::ReturnKind::Word);
GT_DECOMP(0x08B1D7BCu, gt::game::st_08B1C45C::func_08B1D7BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B1DD14u, gt::game::st_08B1C45C::func_08B1DD14, gt::ReturnKind::Word);
GT_DECOMP(0x08B1DD20u, gt::game::st_08B1C45C::func_08B1DD20, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E030u, gt::game::st_08B1C45C::func_08B1E030, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E03Cu, gt::game::st_08B1C45C::func_08B1E03C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E048u, gt::game::st_08B1C45C::func_08B1E048, gt::ReturnKind::Word);
