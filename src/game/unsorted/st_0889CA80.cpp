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

// Builder (out = {object, control block}, host with virtuals +0xFC and +0x104, block_a / block_b copied into the object,
// flag byte, user word): allocates the 0xBA0-byte object, links its shared pointer and registers its sub-tasks by name.
void func_0889CA80(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 host = argument(ctx, 1);
    const u32 block_a = argument(ctx, 2);
    const u32 block_b = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    const u32 user = argument(ctx, 5);
    GuestFrame frame(ctx, 0x80u);
    const u32 buffer = frame.at(0x24u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0xBA0u});
    call(rt, ctx, 0x08BACF7Cu, {object, block_a, block_b});
    put(rt, out, object);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, control + 4u, 1u);
    put(rt, control, 0x08CC23B8u);
    put(rt, control + 8u, 1u);
    put(rt, control + 0xCu, object);
    put(rt, out + 4u, control);
    call(rt, ctx, 0x08B8E380u, {out + 4u, object, object});

    const u32 name_owner = call_virtual(rt, ctx, host, 0x104u, {host});

    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 4u : 5u, 0u, name_owner, buffer, 0x20u});
    u32 part = hold_pointer_525(rt, ctx, frame, out, 0x1Cu);
    call(rt, ctx, 0x0890A188u, {part + 0x20u, block_a, buffer, 0x08CA08BCu, 0u, user, frame.at(0x1Cu)});
    release_block(rt, ctx, word(rt, frame.at(0x20u)));

    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 6u : 7u, 0u, name_owner, buffer, 0x20u});
    part = hold_pointer_525(rt, ctx, frame, out, 0x14u);
    call(rt, ctx, 0x0890A78Cu, {part + 0x28u, block_a, buffer, 0u, user, frame.at(0x14u)});
    release_block(rt, ctx, word(rt, frame.at(0x18u)));

    call(rt, ctx, 0x088A0DD4u, {0xAu, 0u, name_owner, buffer, 0x20u});
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    call(rt, ctx, 0x08BAC9ECu, {word(rt, out) + 0x58u, block_a, buffer, 0x08CA08C4u, user, 0x08BAC228u, 0x10u,
                                 frame.at(0xCu)});
    release_block(rt, ctx, word(rt, frame.at(0x10u)));

    if (call_virtual(rt, ctx, host, 0xFCu, {host}) == 0u) return;
    call(rt, ctx, 0x088A0DD4u, {3u, 0u, name_owner, buffer, 0x20u});
    part = hold_pointer_525(rt, ctx, frame, out, 4u);
    call(rt, ctx, 0x0890A78Cu, {part + 0x60u, block_b, buffer, 0u, user, frame.at(4u)});
    release_block(rt, ctx, word(rt, frame.at(8u)));
}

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

// index, flag, value, buffer, size: picks the format string for `index` (0-10, else null), with 0x72 / 0x66 as the
// extra argument for indices 8 and 9, and tail-calls 0x08B3767C(buffer, size, text, value, extra).
void func_088A0DD4(Runtime &rt, AllegrexContext &ctx) {
    static constexpr u32 kStrings[11] = {0x08CA08DCu, 0x08CA08E8u, 0x08CA08F8u, 0x08CA0908u, 0x08CA091Cu, 0x08CA092Cu,
                                         0x08CA0938u, 0x08CA0948u, 0x08CA0958u, 0x08CA096Cu, 0x08CA08CCu};
    const u32 index = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 buffer = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    u32 text = 0u;
    u32 extra = size;
    if (index < 11u) {
        text = kStrings[index];
        if (index == 8u || index == 9u) extra = flag != 0u ? 0x72u : 0x66u;
    }
    tail_call(ctx, 0x08B3767Cu, {buffer, size, text, value, extra});
}

} // namespace st_0889CA80
} // namespace gt::game

GT_DECOMP(0x0889CA80u, gt::game::st_0889CA80::func_0889CA80, gt::ReturnKind::Word);
GT_DECOMP(0x0889D910u, gt::game::st_0889CA80::func_0889D910, gt::ReturnKind::Word);
GT_DECOMP(0x0889D940u, gt::game::st_0889CA80::func_0889D940, gt::ReturnKind::Word);
GT_DECOMP(0x0889DC3Cu, gt::game::st_0889CA80::func_0889DC3C, gt::ReturnKind::Void);
GT_DECOMP(0x0889DDA4u, gt::game::st_0889CA80::func_0889DDA4, gt::ReturnKind::Word);
GT_DECOMP(0x0889E24Cu, gt::game::st_0889CA80::func_0889E24C, gt::ReturnKind::Word);
GT_DECOMP(0x088A0DD4u, gt::game::st_0889CA80::func_088A0DD4, gt::ReturnKind::Word);
