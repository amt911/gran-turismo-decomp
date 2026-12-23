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

// Builds a value object from a1 (holder) and reports it for a script (a2 = argc, a3 = argv): optional float from argv[2]
// (argc 3), byte from argv[1] (argc 2 or 3), and the text from argv[0] stored with 0x08A3A520; releases both.
void func_08A3C930(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self_ref = argument(ctx, 1);
    const u32 argc = argument(ctx, 2);
    const u32 argv = argument(ctx, 3);
    const u32 cast_out = frame.at(0xCu);
    const u32 text_out = frame.at(0x4u);
    const u32 text_copy = frame.at(0x8u);
    put(rt, text_copy, 0x08D74FDCu);
    call(rt, ctx, 0x08A3A9D0u, {cast_out, self_ref});
    u32 object = word(rt, cast_out);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
    u32 flag = call(rt, ctx, 0x08A3A318u, {object});
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
    float value = call_float(rt, ctx, 0x08A3A320u, {object});
    u32 text = 0u;
    if (argc == 3u) {
        const u32 arg2 = word(rt, argv + 8u);
        if (arg2 == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
        value = call_float(rt, ctx, word(rt, word(rt, arg2) + 0x54u), {arg2});
    }
    if (argc == 2u || argc == 3u) {
        const u32 arg1 = word(rt, argv + 4u);
        if (arg1 == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
        flag = call(rt, ctx, word(rt, word(rt, arg1) + 0x30u), {arg1}) & 0xFFu;
    }
    if (argc == 1u || argc == 2u || argc == 3u) {
        text = word(rt, argv);
        if (text == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
        const u32 method = word(rt, word(rt, text) + 0xCu);
        call(rt, ctx, method, {text_out, text});
        call(rt, ctx, 0x08B855E0u, {text_copy, text_out});
        const u32 header = word(rt, text_out);
        const u32 block = header - 0xCu;
        if (block != 0x08D74FD0u && signed_of(call(rt, ctx, 0x08B60804u, {header - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block, frame.at(0x1u)});
        }
        const u32 target = word(rt, cast_out);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
        call(rt, ctx, 0x08A3A520u, {target, word(rt, text_copy), flag}, {value});
    }
    call(rt, ctx, guest::holder_destroy, {cast_out});
    const u32 header = word(rt, text_copy);
    const u32 block = header - 0xCu;
    if (block != 0x08D74FD0u && signed_of(call(rt, ctx, 0x08B60804u, {header - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {block, frame.at(0x0u)});
    }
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
GT_DECOMP(0x08A3C930u, gt::game::st_08A3ACDC::func_08A3C930, gt::ReturnKind::Word);
GT_DECOMP(0x08A3CC34u, gt::game::st_08A3ACDC::func_08A3CC34, gt::ReturnKind::Word);
GT_DECOMP(0x08A3D388u, gt::game::st_08A3ACDC::func_08A3D388, gt::ReturnKind::Word);
GT_DECOMP(0x08A3D7D8u, gt::game::st_08A3ACDC::func_08A3D7D8, gt::ReturnKind::Word);
GT_DECOMP(0x08A3DE10u, gt::game::st_08A3ACDC::func_08A3DE10, gt::ReturnKind::Word);
GT_DECOMP(0x08A3ED98u, gt::game::st_08A3ACDC::func_08A3ED98, gt::ReturnKind::Word);
GT_DECOMP(0x08A3EEF8u, gt::game::st_08A3ACDC::func_08A3EEF8, gt::ReturnKind::Word);
GT_DECOMP(0x08A3EF04u, gt::game::st_08A3ACDC::func_08A3EF04, gt::ReturnKind::Word);
GT_DECOMP(0x08A40518u, gt::game::st_08A3ACDC::func_08A40518, gt::ReturnKind::Word);
GT_DECOMP(0x08A40640u, gt::game::st_08A3ACDC::func_08A40640, gt::ReturnKind::Word);
