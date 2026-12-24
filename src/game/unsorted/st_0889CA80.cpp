// Structured rewrites of functions from 0889CA80 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889CA80 {

using namespace gt::game::structured;

namespace {

// Writes a {object, control} pair of the shared pointer `out` at frame + at, retains the control block, and returns the
// object address. Shared by the sub-task registrations of 0x0889CA80.
static u32 hold_pointer_525(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 out, u32 at) {
    const u32 object = word(rt, out);
    const u32 control = word(rt, out + 4u);
    put(rt, frame.at(at), object);
    put(rt, frame.at(at + 4u), control);
    retain_block(rt, ctx, control);
    return object;
}

} // namespace

// Locks the heap, clears word +0x30 of the object held at a0, and unlocks the heap in a tail call.
void func_0889D910(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {object});
        put(rt, object + 0x30u, 0u);
    }
    tail_call(ctx, 0x08B3457Cu, {object});
}

// When a0 holds a helper pointer at +4, calls its first virtual (helper, value at +0) and clears both fields.
void func_0889D940(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 helper = word(rt, self + 4u);
    if (helper == 0u) return;
    call_virtual(rt, ctx, helper, 0u, {helper, word(rt, self)});
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
}

// Configures the view at self + 0x30 (mode, byte flag, c), then tail-calls 0x0891570C(view, *a, object).
void func_0889DC3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 b = argument(ctx, 4) & 0xFFu;
    u32 mode = argument(ctx, 5);
    const u32 c = argument(ctx, 6);
    const u32 view = self + 0x30u;
    {
        GuestFrame frame(ctx, 0x20u);
        bool keep = false;
        if (flag != 0u && call_virtual(rt, ctx, self, 0x20u, {self}) != 0u)
            keep = call_virtual(rt, ctx, object, 0x30u, {object}) == 0u;
        if (!keep) mode = 3u;
        call(rt, ctx, 0x08911284u, {view, mode});
        call(rt, ctx, 0x0891126Cu, {view, b});
        give(ctx, call(rt, ctx, 0x08911278u, {view, c}));
    }
    tail_call(ctx, 0x0891570Cu, {view, word(rt, a), object});
}

// Forwards to 0x0889DC3C on the member at a0 + 4, with the byte arguments masked.
void func_0889DDA4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0889DC3Cu, {argument(ctx, 0) + 4u, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3) & 0xFFu,
                                  argument(ctx, 4) & 0xFFu});
}

// Forwards to 0x0889E01C on the member at a0 + 4, with the fifth argument cut to a byte.
void func_0889E24C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0889E01Cu, {argument(ctx, 0) + 4u, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3),
                                  argument(ctx, 4) & 0xFFu});
}

} // namespace st_0889CA80
} // namespace gt::game

GT_DECOMP(0x0889D910u, gt::game::st_0889CA80::func_0889D910, gt::ReturnKind::Word);
GT_DECOMP(0x0889D940u, gt::game::st_0889CA80::func_0889D940, gt::ReturnKind::Word);
GT_DECOMP(0x0889DC3Cu, gt::game::st_0889CA80::func_0889DC3C, gt::ReturnKind::Void);
GT_DECOMP(0x0889DDA4u, gt::game::st_0889CA80::func_0889DDA4, gt::ReturnKind::Word);
GT_DECOMP(0x0889E24Cu, gt::game::st_0889CA80::func_0889E24C, gt::ReturnKind::Word);
