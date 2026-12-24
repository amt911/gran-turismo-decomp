// Structured rewrites of functions from 089CD048 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089CD048 {

using namespace gt::game::structured;

// Forwards to 0x089CCAA4 with the constant arguments 1 and 0xFFFF.
void func_089CD048(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089CCAA4u, {1u, 0xFFFFu});
}

// Forwards to 0x089CCAA4 with the constant arguments 0 and 0xFFFF.
void func_089CD054(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089CCAA4u, {0u, 0xFFFFu});
}

// True when the list of object (from 0x089CDFC4) is non-empty and either object+0x14C has bit 2 or index is in range.
void func_089CE03C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x10u);
    const s32 count = signed_of(call(rt, ctx, 0x089CDFC4u, {object, static_cast<u32>(index)}));
    u32 result = 0u;
    if (count > 0) {
        if ((word(rt, object + 0x14Cu) & 4u) != 0u) result = 1u;
        else if (index >= 0 && index < count) result = 1u;
    }
    give(ctx, result);
}

// Runs 0x089CE508(object, source, flag & 0xFF) under the heap lock 0x08CF5134, then unlocks it.
void func_089CE564(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {0x08CF5134u});
        call(rt, ctx, 0x089CE508u, {object, source, flag});
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF5134u});
}

// Runs 0x089CE694(object, source, flag & 0xFF) under the heap lock 0x08CF5134, then unlocks it.
void func_089CE6F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {0x08CF5134u});
        call(rt, ctx, 0x089CE694u, {object, source, flag});
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF5134u});
}

// Runs 0x089CE964(object, source, third) under the heap lock 0x08CF5134, then unlocks it.
void func_089CE9B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {0x08CF5134u});
        call(rt, ctx, 0x089CE964u, {object, source, third});
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF5134u});
}

// Runs 0x089CEAE8(object, source, flag & 0xFF) under the heap lock 0x08CF5134, then unlocks it.
void func_089CEB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {0x08CF5134u});
        call(rt, ctx, 0x089CEAE8u, {object, source, flag});
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF5134u});
}

// Runs 0x089CEC74(object, source, flag & 0xFF) under the heap lock 0x08CF5134, then unlocks it.
void func_089CECD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {0x08CF5134u});
        call(rt, ctx, 0x089CEC74u, {object, source, flag});
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF5134u});
}

// Runs 0x089CEE00(object, source, flag & 0xFF) under the heap lock 0x08CF5134, then unlocks it.
void func_089CEE5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {0x08CF5134u});
        call(rt, ctx, 0x089CEE00u, {object, source, flag});
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF5134u});
}

// When mode (a2) is 2, fills three smart pointers on the stack (0x089CD62C, 0x089AB244, 0x08969188), checks the first
// is non-null with 0x08CA69B8, calls 0x089CFD28 on the three targets, and destroys the pointers. Returns 2.
void func_089CFDA0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 arg1 = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 text_a = frame.at(8u);
    const u32 text_b = frame.at(0xCu);
    const u32 text_c = frame.at(0x10u);
    give(ctx, 2u);
    if (mode == 2u) {
        call(rt, ctx, 0x089CD62Cu, {text_a, arg1, mode, source});
        put(rt, frame.at(4u), word(rt, source));
        call(rt, ctx, 0x089AB244u, {text_b, frame.at(4u)});
        put(rt, frame.at(0u), word(rt, source + 4u));
        call(rt, ctx, 0x08969188u, {text_c, frame.at(0u)});
        const u32 object = word(rt, text_a);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
        call(rt, ctx, 0x089CFD28u, {object, word(rt, text_b), word(rt, text_c)});
        call(rt, ctx, guest::holder_destroy, {text_c});
        call(rt, ctx, guest::holder_destroy, {text_b});
        call(rt, ctx, guest::holder_destroy, {text_a});
    }
}

} // namespace st_089CD048
} // namespace gt::game

GT_DECOMP(0x089CD048u, gt::game::st_089CD048::func_089CD048, gt::ReturnKind::Word);
GT_DECOMP(0x089CD054u, gt::game::st_089CD048::func_089CD054, gt::ReturnKind::Word);
GT_DECOMP(0x089CE03Cu, gt::game::st_089CD048::func_089CE03C, gt::ReturnKind::Word);
GT_DECOMP(0x089CE564u, gt::game::st_089CD048::func_089CE564, gt::ReturnKind::Word);
GT_DECOMP(0x089CE6F0u, gt::game::st_089CD048::func_089CE6F0, gt::ReturnKind::Word);
GT_DECOMP(0x089CE9B8u, gt::game::st_089CD048::func_089CE9B8, gt::ReturnKind::Word);
GT_DECOMP(0x089CEB44u, gt::game::st_089CD048::func_089CEB44, gt::ReturnKind::Word);
GT_DECOMP(0x089CECD0u, gt::game::st_089CD048::func_089CECD0, gt::ReturnKind::Word);
GT_DECOMP(0x089CEE5Cu, gt::game::st_089CD048::func_089CEE5C, gt::ReturnKind::Word);
GT_DECOMP(0x089CFDA0u, gt::game::st_089CD048::func_089CFDA0, gt::ReturnKind::Word);
