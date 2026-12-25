// Structured rewrites of functions from 089DBB5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DBB5C {

using namespace gt::game::structured;

namespace {

// Consumes a one-shot flag: if the word at `address` is 1 it is cleared to 0; returns the old value (v0 = 1 after the sc).
static u32 take_flag_782(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    if (old == 1u) put(rt, address, 0u);
    give(ctx, 1u);
    return old;
}

} // namespace

// Tail jump to 0x089DB7D0 with the word at 0x08CF5330.
void func_089DBB5C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089DB7D0u, {word(rt, 0x08CF5330u)});
}

// Tail jump to 0x089DFAD4 with arguments 1 and 0xFFFF.
void func_089E0074(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089DFAD4u, {1u, 0xFFFFu});
}

// Tail jump to 0x089DFAD4 with arguments 0 and 0xFFFF.
void func_089E0080(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089DFAD4u, {0u, 0xFFFFu});
}

// Constructor of the object `self`: runs the base constructor 0x08A08C20, installs the vtables at +0 and +0x38, sets
// the flag word +0x1B0, the shared pointers +0x1A4..+0x1AC, the block +0x1C0, the string members +0x20C..+0x220 and the
// default fields; returns 1.
void func_089E2210(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A08C20u, {self});
    put(rt, self + 0x0u, 0x08CBC4E0u);
    u32 flags = word(rt, self + 0x1B0u);
    flags = with_bit_field(flags, 0u, 3u, 3u);
    flags |= 0x46u;
    flags = with_bit_field(flags, 0u, 7u, 3u);
    put(rt, self + 0x38u, 0x08CBC71Cu);
    const u32 shared = 0x08D74FD0u + 0xCu;
    put(rt, self + 0x1ACu, shared);
    put(rt, self + 0x1B0u, flags);
    put(rt, self + 0x1A4u, shared);
    put(rt, self + 0x1A8u, shared);
    put(rt, self + 0x1C0u, 0u);
    put(rt, self + 0x1D0u, 0xFFFFFFFFu);
    put_float(rt, self + 0x1CCu, 1.0f);
    put(rt, self + 0x1C4u, 0u);
    put(rt, self + 0x1C8u, 0u);
    put(rt, self + 0x1E0u, 0u);
    put(rt, self + 0x1E4u, 0u);
    put8(rt, self + 0x209u, 1u);
    put8(rt, self + 0x208u, 1u);
    put8(rt, self + 0x20Au, 0u);
    put8(rt, self + 0x20Bu, 0u);
    for (u32 member = 0x20Cu; member <= 0x220u; member += 4u) call(rt, ctx, 0x089E4C14u, {self + member, 0x08CF6ED8u});
    put_float(rt, self + 0x204u, 1.0f);
    put(rt, self + 0x224u, 1u);
    put(rt, self + 0x228u, 0u);
    put(rt, self + 0x1E8u, 0u);
    put(rt, self + 0x1ECu, 0u);
    put_float(rt, self + 0x1F0u, 1.0f);
    put(rt, self + 0x1F4u, 0u);
    put_float(rt, self + 0x1F8u, 1.0f);
    put_float(rt, self + 0x1FCu, 1.0f);
    put(rt, self + 0x200u, 0u);
    give(ctx, 1u);
}

// Tail jump to 0x089E2860 with the word at 0x08CF5474.
void func_089E2DA4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089E2860u, {word(rt, 0x08CF5474u)});
}

// Tail jump to 0x089E519C with arguments 1 and 0xFFFF.
void func_089E5554(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089E519Cu, {1u, 0xFFFFu});
}

// Tail jump to 0x089E519C with arguments 0 and 0xFFFF.
void func_089E5560(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089E519Cu, {0u, 0xFFFFu});
}

// Returns the word at index a1 of the pointer array chosen by the count at self + 0x180 (entries of 12 bytes at +0x168).
void func_089E5814(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 slot = word(rt, self + 0x180u);
    const u32 array = word(rt, self + slot * 12u + 0x168u);
    give(ctx, word(rt, array + index * 4u));
}

// Returns the word at index a1 of the pointer array chosen by the count at self + 0x180 (entries of 12 bytes at +0x168).
void func_089E5A1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 slot = word(rt, self + 0x180u);
    const u32 array = word(rt, self + slot * 12u + 0x168u);
    give(ctx, word(rt, array + index * 4u));
}

} // namespace st_089DBB5C
} // namespace gt::game

GT_DECOMP(0x089DBB5Cu, gt::game::st_089DBB5C::func_089DBB5C, gt::ReturnKind::Word);
GT_DECOMP(0x089E0074u, gt::game::st_089DBB5C::func_089E0074, gt::ReturnKind::Word);
GT_DECOMP(0x089E0080u, gt::game::st_089DBB5C::func_089E0080, gt::ReturnKind::Word);
GT_DECOMP(0x089E2210u, gt::game::st_089DBB5C::func_089E2210, gt::ReturnKind::Word);
GT_DECOMP(0x089E2DA4u, gt::game::st_089DBB5C::func_089E2DA4, gt::ReturnKind::Word);
GT_DECOMP(0x089E5554u, gt::game::st_089DBB5C::func_089E5554, gt::ReturnKind::Word);
GT_DECOMP(0x089E5560u, gt::game::st_089DBB5C::func_089E5560, gt::ReturnKind::Word);
GT_DECOMP(0x089E5814u, gt::game::st_089DBB5C::func_089E5814, gt::ReturnKind::Word);
GT_DECOMP(0x089E5A1Cu, gt::game::st_089DBB5C::func_089E5A1C, gt::ReturnKind::Word);
