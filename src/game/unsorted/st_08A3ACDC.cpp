// Structured rewrites of functions from 08A3ACDC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A3ACDC {

using namespace gt::game::structured;

// If mode (a2) is 1: takes the low byte of holder (a3)->+0's virtual slot 0x30, fills a value object from a1 with
// 0x08A3A9D0, stores that byte in it through 0x08A3A4A0 and destroys it. Returns 1.
void func_08A3ACDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    give(ctx, 1u);
    if (mode != 1u) return;
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
    u32 flag = call_virtual(rt, ctx, object, 0x30u, {object});
    call(rt, ctx, 0x08A3A9D0u, {temporary, second});
    flag &= 0xFFu;
    object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
    call(rt, ctx, 0x08A3A4A0u, {object, flag});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// Tail call to 0x08A3B5CC with the global word at 0x08CF67A0.
void func_08A3B8B8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A3B5CCu, {word(rt, 0x08CF67A0u)});
}

// Tail call to 0x08A3CBE4(1, 0xFFFF).
void func_08A3CC34(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A3CBE4u, {1u, 0xFFFFu});
}

// Tail call to 0x08A3D1D0 with the global word at 0x08CF67BC.
void func_08A3D388(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A3D1D0u, {word(rt, 0x08CF67BCu)});
}

// Tail call to 0x08A3D788(1, 0xFFFF).
void func_08A3D7D8(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A3D788u, {1u, 0xFFFFu});
}

// Tail call to 0x08A3DC54 with the global word at 0x08CF67DC.
void func_08A3DE10(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A3DC54u, {word(rt, 0x08CF67DCu)});
}

// Script native (mode a0, value a1): returns 0xFFFF unless value is 0xFFFF; mode 1 registers four classes with
// 0x08A92114 and calls 0x08B85EB8(0x08CF6848, 0x08C8E804, frame+1); mode 0 releases the object at 0x08CF6848-0xC
// (unless it is the empty string) when 0x08B60804(word-4, -1) is not positive.
void func_08A3ED98(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 0xFFFFu);
    if (mode != 1u) {
        if (mode != 0u || value != 0xFFFFu) return;
        const u32 word_value = word(rt, 0x08CF6848u);
        const u32 object = word_value - 0xCu;
        give(ctx, 0x08D74FD0u);
        if (object == 0x08D74FD0u) return;
        if (signed_of(call(rt, ctx, 0x08B60804u, {word_value - 4u, 0xFFFFFFFFu})) > 0) return;
        call(rt, ctx, 0x08B8542Cu, {object, frame.at(0x0u)});
        return;
    }
    if (value != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF682Cu, 0x08CADA04u, 0x98u, 0x08A3E9B0u, 0x08A40940u, 0x08A3E9D4u});
    call(rt, ctx, 0x08A92114u, {0x08CF6814u, 0x08CADA18u, 0x38u, 0x08A3EA68u, 0x08A40850u, 0x08A3EA8Cu});
    call(rt, ctx, 0x08A92114u, {0x08CF67FCu, 0x08CADA2Cu, 0x108u, 0x08A3EB20u, 0x08A40640u, 0x08A3EB44u});
    call(rt, ctx, 0x08A92114u, {0x08CF67E4u, 0x08CADA3Cu, 0x10Cu, 0x08A3EBE0u, 0x08A40518u, 0x08A3EC04u});
    call(rt, ctx, 0x08B85EB8u, {0x08CF6848u, 0x08C8E804u, frame.at(0x1u)});
}

// Tail call to 0x08A3ED98(0, 0xFFFF).
void func_08A3EEF8(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A3ED98u, {0u, 0xFFFFu});
}

// Tail call to 0x08A3ED98(1, 0xFFFF).
void func_08A3EF04(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A3ED98u, {1u, 0xFFFFu});
}

// Tail call to 0x08A4037C with the global word at 0x08CF67F8.
void func_08A40518(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A4037Cu, {word(rt, 0x08CF67F8u)});
}

// Tail call to 0x08A40524 with the global word at 0x08CF6810.
void func_08A40640(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A40524u, {word(rt, 0x08CF6810u)});
}

} // namespace st_08A3ACDC
} // namespace gt::game

GT_DECOMP(0x08A3ACDCu, gt::game::st_08A3ACDC::func_08A3ACDC, gt::ReturnKind::Word);
GT_DECOMP(0x08A3B8B8u, gt::game::st_08A3ACDC::func_08A3B8B8, gt::ReturnKind::Word);
GT_DECOMP(0x08A3CC34u, gt::game::st_08A3ACDC::func_08A3CC34, gt::ReturnKind::Word);
GT_DECOMP(0x08A3D388u, gt::game::st_08A3ACDC::func_08A3D388, gt::ReturnKind::Word);
GT_DECOMP(0x08A3D7D8u, gt::game::st_08A3ACDC::func_08A3D7D8, gt::ReturnKind::Word);
GT_DECOMP(0x08A3DE10u, gt::game::st_08A3ACDC::func_08A3DE10, gt::ReturnKind::Word);
GT_DECOMP(0x08A3ED98u, gt::game::st_08A3ACDC::func_08A3ED98, gt::ReturnKind::Word);
GT_DECOMP(0x08A3EEF8u, gt::game::st_08A3ACDC::func_08A3EEF8, gt::ReturnKind::Word);
GT_DECOMP(0x08A3EF04u, gt::game::st_08A3ACDC::func_08A3EF04, gt::ReturnKind::Word);
GT_DECOMP(0x08A40518u, gt::game::st_08A3ACDC::func_08A40518, gt::ReturnKind::Word);
GT_DECOMP(0x08A40640u, gt::game::st_08A3ACDC::func_08A40640, gt::ReturnKind::Word);
