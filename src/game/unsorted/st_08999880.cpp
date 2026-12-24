// Structured rewrites of functions from 08999880 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08999880 {

using namespace gt::game::structured;

// Calls 0x08999784 with the fixed arguments (1, 0xFFFF).
void func_08999880(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08999784u, {1u, 0xFFFFu});
}

// Calls 0x08999784 with the fixed arguments (0, 0xFFFF).
void func_0899988C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08999784u, {0u, 0xFFFFu});
}

// Constructor of the object in a0: runs 0x089FB918 on it, installs the tables at +0 and +0x38, clears the seven words
// at +0x120..+0x138 and continues in 0x089689C8 with (object, 0).
void func_0899A300(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x089FB918u, {object});
        put(rt, object, 0x08CCBBA8u);
        put(rt, object + 0x38u, 0x08CCBE00u);
        for (u32 offset = 0x120u; offset <= 0x138u; offset += 4u) put(rt, object + offset, 0u);
    }
    give(ctx, 0x08CCBE00u);
    tail_call(ctx, 0x089689C8u, {object, 0u});
}

// Destructor of the object in a0: reinstalls its tables at +0 and +0x38, drops the weak reference held at +0x138 and
// continues in 0x089FC750 with the object.
void func_0899A490(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, object + 0x138u);
        put(rt, object, 0x08CCBBA8u);
        put(rt, object + 0x38u, 0x08CCBE00u);
        give(ctx, member);
        if (member != 0u) call(rt, ctx, guest::object_release_weak, {member});
    }
    tail_call(ctx, 0x089FC750u, {object});
}

// Calls 0x0899A540 on the object whose pointer is stored at 0x08CF45E4.
void func_0899A654(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x0899A540u, {word(rt, 0x08CF45E4u)});
}

// Passes the object to 0x08A0E050 unless the word at +0x14 of what 0x08BF3384 returns is set.
void func_0899A794(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08BF3384u);
        if (word(rt, state + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A0E050u, {object});
}

// Calls 0x0899AAD0 with the fixed arguments (1, 0xFFFF).
void func_0899AC90(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x0899AAD0u, {1u, 0xFFFFu});
}

// Passes the object to 0x08A027C8 unless the word at +0x14 of what 0x08BF37C0 returns is set.
void func_0899B180(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08BF37C0u);
        if (word(rt, state + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A027C8u, {object});
}

// Calls 0x0899B224 on the object whose pointer is stored at 0x08CF4648.
void func_0899B490(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x0899B224u, {word(rt, 0x08CF4648u)});
}

// Calls 0x0899B8F0 with the fixed arguments (1, 0xFFFF).
void func_0899B940(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x0899B8F0u, {1u, 0xFFFFu});
}

// Calls 0x0899C0C4 on the object whose pointer is stored at 0x08CF46C4.
void func_0899C204(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x0899C0C4u, {word(rt, 0x08CF46C4u)});
}

// Calls 0x0899C254 with the fixed arguments (1, 0xFFFF).
void func_0899C2A4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x0899C254u, {1u, 0xFFFFu});
}

} // namespace st_08999880
} // namespace gt::game

GT_DECOMP(0x08999880u, gt::game::st_08999880::func_08999880, gt::ReturnKind::Word);
GT_DECOMP(0x0899988Cu, gt::game::st_08999880::func_0899988C, gt::ReturnKind::Word);
GT_DECOMP(0x0899A300u, gt::game::st_08999880::func_0899A300, gt::ReturnKind::Word);
GT_DECOMP(0x0899A490u, gt::game::st_08999880::func_0899A490, gt::ReturnKind::Word);
GT_DECOMP(0x0899A654u, gt::game::st_08999880::func_0899A654, gt::ReturnKind::Word);
GT_DECOMP(0x0899A794u, gt::game::st_08999880::func_0899A794, gt::ReturnKind::Word);
GT_DECOMP(0x0899AC90u, gt::game::st_08999880::func_0899AC90, gt::ReturnKind::Word);
GT_DECOMP(0x0899B180u, gt::game::st_08999880::func_0899B180, gt::ReturnKind::Word);
GT_DECOMP(0x0899B490u, gt::game::st_08999880::func_0899B490, gt::ReturnKind::Word);
GT_DECOMP(0x0899B940u, gt::game::st_08999880::func_0899B940, gt::ReturnKind::Word);
GT_DECOMP(0x0899C204u, gt::game::st_08999880::func_0899C204, gt::ReturnKind::Word);
GT_DECOMP(0x0899C2A4u, gt::game::st_08999880::func_0899C2A4, gt::ReturnKind::Word);
