// Structured rewrites of functions from 08A89448 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A89448 {

using namespace gt::game::structured;

namespace {

// Releases the string reference at `slot` unless it is the empty string sentinel 0x08D74FD0: 0x08B60804(ref - 4, -1) is asked
// whether the reference was the last one; if so (or when the slot is not 0x08D74FD0 and the count went to zero) 0x08B8542C(ref - 0xC, flag) runs.
static void release_string_818(Runtime &rt, AllegrexContext &ctx, u32 ref, u32 flag) {
    if (ref - 0xCu == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {ref - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {ref - 0xCu, flag});
}

} // namespace

// Constructor of an object at `self` (arg 1 = optional buffer pointer): base constructors 0x08A719F0(self) and
// 0x08B0CC04(self + 0x20), vtables at +0 and +0x1C, +0x138 = arg, +0x13C/+0x140 = 0, +0x144 = 0; when arg is 0,
// 0x08B6461C(0x1000) allocates the buffer and +0x144 is set to 1.
void func_08A89448(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A719F0u, {self});
    put(rt, self, 0x08CCF110u);
    put(rt, self + 0x1Cu, 0x08D74FDCu);
    call(rt, ctx, 0x08B0CC04u, {self + 0x20u});
    put(rt, self + 0x138u, buffer);
    put(rt, self + 0x13Cu, 0u);
    put(rt, self + 0x140u, 0u);
    put8(rt, self + 0x144u, 0u);
    if (buffer == 0u) {
        call(rt, ctx, 0x08B6461Cu, {0x1000u});
        put8(rt, self + 0x144u, 1u);
        put(rt, self + 0x138u, given(ctx));
    }
}

// Tail call to 0x08A8964C with the global pointer at 0x08CFF574 (v0 = 0x08D00000 is left in place for it).
void func_08A89744(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    gt::tail_call(ctx, 0x08A8964Cu, {word(rt, 0x08CFF574u)});
}

// Tail call to 0x08A8990C with arguments 1 and 0xFFFF.
void func_08A8995C(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08A8990Cu, {1u, 0xFFFFu});
}

// Tail call to 0x08A89B78 with the global pointer at 0x08CFF590 (v0 = 0x08D00000 is left in place for it).
void func_08A89C90(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    gt::tail_call(ctx, 0x08A89B78u, {word(rt, 0x08CFF590u)});
}

// Tail call to 0x08A8A1B8 with arguments 1 and 0xFFFF.
void func_08A8A208(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08A8A1B8u, {1u, 0xFFFFu});
}

// Tail call to 0x08A8A720 with the global pointer at 0x08CFF5AC (v0 = 0x08D00000 is left in place for it).
void func_08A8A7E8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    gt::tail_call(ctx, 0x08A8A720u, {word(rt, 0x08CFF5ACu)});
}

// Tail call to 0x08A8AC90 with arguments 1 and 0xFFFF.
void func_08A8ACE0(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08A8AC90u, {1u, 0xFFFFu});
}

// Tail call to 0x08A8BD64 with the global pointer at 0x08CFF5C8 (v0 = 0x08D00000 is left in place for it).
void func_08A8BEF4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    gt::tail_call(ctx, 0x08A8BD64u, {word(rt, 0x08CFF5C8u)});
}

// Tail call to 0x08A8C010 with arguments 1 and 0xFFFF.
void func_08A8C060(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08A8C010u, {1u, 0xFFFFu});
}

// Tail call to 0x08A8E554 with the global pointer at 0x08CFF5E4 (v0 = 0x08D00000 is left in place for it).
void func_08A8E634(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    gt::tail_call(ctx, 0x08A8E554u, {word(rt, 0x08CFF5E4u)});
}

// Tail call to 0x08A903A0 with arguments 1 and 0xFFFF.
void func_08A903F0(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08A903A0u, {1u, 0xFFFFu});
}

} // namespace st_08A89448
} // namespace gt::game

GT_DECOMP(0x08A89448u, gt::game::st_08A89448::func_08A89448, gt::ReturnKind::Word);
GT_DECOMP(0x08A89744u, gt::game::st_08A89448::func_08A89744, gt::ReturnKind::Word);
GT_DECOMP(0x08A8995Cu, gt::game::st_08A89448::func_08A8995C, gt::ReturnKind::Word);
GT_DECOMP(0x08A89C90u, gt::game::st_08A89448::func_08A89C90, gt::ReturnKind::Word);
GT_DECOMP(0x08A8A208u, gt::game::st_08A89448::func_08A8A208, gt::ReturnKind::Word);
GT_DECOMP(0x08A8A7E8u, gt::game::st_08A89448::func_08A8A7E8, gt::ReturnKind::Word);
GT_DECOMP(0x08A8ACE0u, gt::game::st_08A89448::func_08A8ACE0, gt::ReturnKind::Word);
GT_DECOMP(0x08A8BEF4u, gt::game::st_08A89448::func_08A8BEF4, gt::ReturnKind::Word);
GT_DECOMP(0x08A8C060u, gt::game::st_08A89448::func_08A8C060, gt::ReturnKind::Word);
GT_DECOMP(0x08A8E634u, gt::game::st_08A89448::func_08A8E634, gt::ReturnKind::Word);
GT_DECOMP(0x08A903F0u, gt::game::st_08A89448::func_08A903F0, gt::ReturnKind::Word);
