// Structured rewrites of functions from 089A7120 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A7120 {

using namespace gt::game::structured;

// Decides whether `object` (a0) is active: 0 when the first probe is 0 or the second returns 3, else 0 when the third
// returns 2, otherwise 1.
void func_089A7120(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x089A70D4u, {object}) != 0u) {
        if (call(rt, ctx, 0x089A6EA4u, {object}) != 3u) {
            if (call(rt, ctx, 0x089A6F38u, {object}) != 2u) {
                give(ctx, 1u);
                return;
            }
        }
    }
    give(ctx, 0u);
}

// Tail-calls virtual slot 0xC of the object's vtable (vtable at +0, vtable slot at +0xC) found at a0+0x64, with (that object,
// a0, a1); v0 is a0, and v0 is left as a0 when the pointer is null.
void func_089A8D3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 aux = argument(ctx, 1);
    const u32 target = word(rt, object + 0x64u);
    if (target == 0u) {
        give(ctx, object);
        return;
    }
    call_virtual(rt, ctx, target, 0xCu, {target, object, aux});
}

// When `mode` (ratio_x) is zero, fills a handle at sp+0 with 0x089AB370(sp, a1, 0), reports a null handle via
// 0x08A5BB7C(0x08CA50C4), calls 0x0897BB68(handle->+0x14) and releases the handle with 0x08A5B9EC(sp); v0 is untouched when
// ratio_x is non-zero.
void func_089AB5D8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    if (mode != 0u) return;
    call(rt, ctx, 0x089AB370u, {frame.at(0u), source, mode});
    const u32 handle = word(rt, frame.at(0u));
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50C4u});
    call(rt, ctx, 0x0897BB68u, {word(rt, handle + 0x14u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Draws two segments forming a quad through virtual slot 0x10C of `object` (a0) with the vertex record built at sp from
// the float arguments f12..f15 (x0, y0, x1, y1) and the texture list 0x08C8CC14.
void func_089AC0A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float x0 = float_argument(ctx, 0), y0 = float_argument(ctx, 1);
    const float x1 = float_argument(ctx, 2), y1 = float_argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const float sum_x = x0 + x1;
    const float sum_y = y0 + y1;
    put_float(rt, frame.at(0x10u), x0);
    put_float(rt, frame.at(0x18u), sum_x);
    put_float(rt, frame.at(0x1Cu), sum_y);
    put_float(rt, frame.at(0u), x0);
    put_float(rt, frame.at(4u), y0);
    put_float(rt, frame.at(8u), sum_x);
    put_float(rt, frame.at(0xCu), y0);
    put_float(rt, frame.at(0x14u), sum_y);
    call_virtual(rt, ctx, object, 0x10Cu, {object, word(rt, 0x08C8CC14u), 4u, frame.at(0u), 0u, 0u});
}

// Writes a text into `object` (a0) through 0x08B85EB8 from `source` (a1): when source+0xC0 is set and source+0xFC is non-zero,
// 0x089DFAAC fills two stack words and the text 0x08CA510C/114/11C/128 (chosen ext_y source+0xF0/+0xF4) is written with the
// matching word at sp+4/3/2/1; otherwise the plain text 0x08C8C74C with sp+0. v0 = object.
void func_089ACBB4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 pending = word(rt, source + 0xC0u);
    if (pending != 0u && u8_at(rt, source + 0xFCu) != 0u) {
        call(rt, ctx, 0x089DFAACu, {pending, frame.at(8u), frame.at(0xCu)});
        const bool first_set = word(rt, source + 0xF0u) != 0u;
        const bool second_set = word(rt, source + 0xF4u) != 0u;
        u32 text, off;
        if (!first_set) {
            if (second_set) { text = 0x08CA5114u; off = 3u; }
            else { text = 0x08CA510Cu; off = 4u; }
        } else {
            if (second_set) { text = 0x08CA5128u; off = 1u; }
            else { text = 0x08CA511Cu; off = 2u; }
        }
        call(rt, ctx, 0x08B85EB8u, {object, text, frame.at(off)});
        give(ctx, object);
        return;
    }
    call(rt, ctx, 0x08B85EB8u, {object, 0x08C8C74Cu, frame.at(0u)});
    give(ctx, object);
}

// When `mode` (ratio_x) is 1: 0x089A354C fills the handle at sp+4 from a3, 0x089AB370 fills sp+0 from a1, a null handle reports
// via 0x08A5BB7C(0x08CA50C4), 0x089AFC78 takes both handles and both are released with 0x08A5B9EC. v0 = 1.
void func_089AFE00(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x089A354Cu, {frame.at(4u), extra});
    call(rt, ctx, 0x089AB370u, {frame.at(0u), source});
    const u32 handle = word(rt, frame.at(0u));
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50C4u});
    call(rt, ctx, 0x089AFC78u, {handle, word(rt, frame.at(4u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Replaces `object`'s (a0) pointer at +0x40 with `value` (a1) under the lock 0x08CF4ACC: retains value (0x08A5BA08), releases
// the old one (0x08A5B930), stores it, announces it (0x089AFE84) and tail-calls the unlock 0x08B3457C.
void func_089B0044(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    constexpr u32 kLock = 0x08CF4ACCu;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {kLock});
    if (value != 0u) call(rt, ctx, guest::object_retain_weak, {value});
    const u32 old = word(rt, object + 0x40u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x40u, value);
    call(rt, ctx, 0x089AFE84u, {object, value});
    tail_call(ctx, guest::heap_unlock, {kLock});
}

} // namespace st_089A7120
} // namespace gt::game

GT_DECOMP(0x089A7120u, gt::game::st_089A7120::func_089A7120, gt::ReturnKind::Word);
GT_DECOMP(0x089A8D3Cu, gt::game::st_089A7120::func_089A8D3C, gt::ReturnKind::Word);
GT_DECOMP(0x089AB5D8u, gt::game::st_089A7120::func_089AB5D8, gt::ReturnKind::Word);
GT_DECOMP(0x089AC0A0u, gt::game::st_089A7120::func_089AC0A0, gt::ReturnKind::Word);
GT_DECOMP(0x089ACBB4u, gt::game::st_089A7120::func_089ACBB4, gt::ReturnKind::Word);
GT_DECOMP(0x089AFE00u, gt::game::st_089A7120::func_089AFE00, gt::ReturnKind::Word);
GT_DECOMP(0x089B0044u, gt::game::st_089A7120::func_089B0044, gt::ReturnKind::Word);
