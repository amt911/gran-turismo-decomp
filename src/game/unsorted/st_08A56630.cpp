// Structured rewrites of functions from 08A56630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A56630 {

using namespace gt::game::structured;

// (out, holder, value): asks holder's handler (holder+0x14) through vtable slot +0x140 with (out, handler, holder, value) and returns out.
void func_08A56630(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 handler = word(rt, holder + 0x14u);
    if (handler == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF798u});
    call_virtual(rt, ctx, handler, 0x140u, {out, handler, holder, value});
    give(ctx, out);
}

// Initialiser (object): formats its title text through 0x08B85EB8 and the virtual +0x108, releases the text, takes a new handle
// from 0x08A5261C, swaps it into +0x38, then registers two callbacks and two 8-byte pairs with 0x08C1EAC0.
void func_08A58CE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(0x4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAF8D8u, frame.at(0x1u)});
    call_virtual(rt, ctx, object, 0x108u, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A5261Cu, {});
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08BFD550u, {object, 0x08CF6F14u, 0x08A59014u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A58C2Cu});
}

// Initialiser (object): formats the title text and passes it to virtual +0x108, releases the text, takes a new handle from
// 0x08A5261C and swaps it into +0x38, registers two callbacks and registers the two 8-byte pairs copied from 0x08C8EA64 and 0x08C8EA5C.
void func_08A5AA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0x4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAFB60u, frame.at(0x1u)});
    call_virtual(rt, ctx, object, 0x108u, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A5261Cu, {});
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A5B788u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A5A828u});
    put(rt, frame.at(0x10u), word(rt, 0x08C8EA64u));
    put(rt, frame.at(0x14u), word(rt, 0x08C8EA64u + 4u));
    put(rt, frame.at(0x8u), word(rt, 0x08C8EA5Cu));
    put(rt, frame.at(0xCu), word(rt, 0x08C8EA5Cu + 4u));
    call(rt, ctx, 0x08C1EAC0u, {object, 0x08CAFB88u, frame.at(0x10u), frame.at(0x8u)});
}

// Variant dispatch (self, -, kind, cell): when kind == 1, fetches a handle into frame+0, calls the object [cell]'s virtual +0x50,
// passes the handle, result and vtable to 0x08A5D8D4 and releases the scratch slot. Otherwise v0 = 1.
void func_08A5DD38(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = argument(ctx, 2);
    const u32 cell = argument(ctx, 3);
    give(ctx, 1u);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 scratch = frame.at(0u);
        if (kind == 1u) {
            call(rt, ctx, 0x08A5DCF8u, {scratch});
            const u32 handle = word(rt, scratch);
            if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB00B4u});
            const u32 inner = word(rt, cell);
            if (inner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0080u});
            const u32 vtable = word(rt, inner);
            const u32 result = call_virtual(rt, ctx, inner, 0x50u, {inner});
            call(rt, ctx, 0x08A5D8D4u, {handle, 0u, result, vtable});
            call(rt, ctx, 0x08A5B9ECu, {scratch});
        }
    }
}

} // namespace st_08A56630
} // namespace gt::game

GT_DECOMP(0x08A56630u, gt::game::st_08A56630::func_08A56630, gt::ReturnKind::Word);
GT_DECOMP(0x08A58CE8u, gt::game::st_08A56630::func_08A58CE8, gt::ReturnKind::Word);
GT_DECOMP(0x08A5AA18u, gt::game::st_08A56630::func_08A5AA18, gt::ReturnKind::Word);
GT_DECOMP(0x08A5DD38u, gt::game::st_08A56630::func_08A5DD38, gt::ReturnKind::Word);
