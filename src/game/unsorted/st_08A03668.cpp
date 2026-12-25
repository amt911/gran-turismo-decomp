// Structured rewrites of functions from 08A03668 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A03668 {

using namespace gt::game::structured;

// Tail call 0x08A03618 with arguments 1 (a0) and 0xFFFF (a1).
void func_08A03668(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A03618u, {1u, 0xFFFFu});
}

// Tail call 0x08A0398C with the global pointer at 0x08CF5D70 as its argument; v0 is preset to the pointer's base 0x08CF0000.
void func_08A03A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = 0x08CF0000u;
    give(ctx, table);
    tail_call(ctx, 0x08A0398Cu, {word(rt, 0x08CF5D70u)});
}

// Tail call 0x08A03B08 with arguments 1 (a0) and 0xFFFF (a1).
void func_08A03B58(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A03B08u, {1u, 0xFFFFu});
}

// Constructor of `self` (a0) taking fields from `other` (a1): calls 0x08A76ACC(self), sets the vtable word at self[0],
// builds the sub-object at self + 0x20 with 0x0896418C and copies other[0x10] into self[0x30]; returns that word.
void func_08A03BB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CBBE10u);
    const u32 sub = self + 0x20u;
    call(rt, ctx, 0x0896418Cu, {sub, other});
    const u32 value = word(rt, other + 0x10u);
    put(rt, sub + 0x10u, value);
    give(ctx, value);
}

// Same as 08A03BB8: constructs `self` (a0) from `other` (a1), setting the vtable, the sub-object at self + 0x20 and
// self[0x30] = other[0x10]; returns that word.
void func_08A03CFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CBBE10u);
    const u32 sub = self + 0x20u;
    call(rt, ctx, 0x0896418Cu, {sub, other});
    const u32 value = word(rt, other + 0x10u);
    put(rt, sub + 0x10u, value);
    give(ctx, value);
}

// Tail call 0x08A04860 with the global pointer at 0x08CF5D8C; v0 is preset to 0x08CF0000.
void func_08A04BC4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A04860u, {word(rt, 0x08CF5D8Cu)});
}

// Tail call 0x08A04CB4 with arguments 1 (a0) and 0xFFFF (a1).
void func_08A04E78(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A04CB4u, {1u, 0xFFFFu});
}

// For `self` (a0): calls 0x08C10DE0 and if its result's word at +0x14 is zero tail-calls 0x089D7D14(self); otherwise returns
// leaving v0 as 0x08C10DE0 returned it.
void func_08A05BF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08C10DE0u);
        if (word(rt, given(ctx) + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x089D7D14u, {self});
}

// Tail call 0x08A06244 with the global pointer at 0x08CF5DC8; v0 is preset to 0x08CF0000.
void func_08A0640C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A06244u, {word(rt, 0x08CF5DC8u)});
}

// Tail call 0x08A06FC0 with arguments 1 (a0) and 0xFFFF (a1).
void func_08A073D4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A06FC0u, {1u, 0xFFFFu});
}

// Sets bit 3 of the word at self + 0x1A0 to whether the float at self + 0x13C equals 1.0 (false for NaN); returns the new word.
void func_08A075E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const bool is_one = float_at(rt, self + 0x13Cu) == 1.0f;
    const u32 flags = with_bit_field(word(rt, self + 0x1A0u), is_one ? 1u : 0u, 3u, 1u);
    put(rt, self + 0x1A0u, flags);
    give(ctx, flags);
}

} // namespace st_08A03668
} // namespace gt::game

GT_DECOMP(0x08A03668u, gt::game::st_08A03668::func_08A03668, gt::ReturnKind::Word);
GT_DECOMP(0x08A03A6Cu, gt::game::st_08A03668::func_08A03A6C, gt::ReturnKind::Word);
GT_DECOMP(0x08A03B58u, gt::game::st_08A03668::func_08A03B58, gt::ReturnKind::Word);
GT_DECOMP(0x08A03BB8u, gt::game::st_08A03668::func_08A03BB8, gt::ReturnKind::Word);
GT_DECOMP(0x08A03CFCu, gt::game::st_08A03668::func_08A03CFC, gt::ReturnKind::Word);
GT_DECOMP(0x08A04BC4u, gt::game::st_08A03668::func_08A04BC4, gt::ReturnKind::Word);
GT_DECOMP(0x08A04E78u, gt::game::st_08A03668::func_08A04E78, gt::ReturnKind::Word);
GT_DECOMP(0x08A05BF4u, gt::game::st_08A03668::func_08A05BF4, gt::ReturnKind::Word);
GT_DECOMP(0x08A0640Cu, gt::game::st_08A03668::func_08A0640C, gt::ReturnKind::Word);
GT_DECOMP(0x08A073D4u, gt::game::st_08A03668::func_08A073D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A075E4u, gt::game::st_08A03668::func_08A075E4, gt::ReturnKind::Word);
