// Structured rewrites of functions from 08961928 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961928_r339 {

using namespace gt::game::structured;

namespace {

// Raises the control block's count at +0x2C between its lock (0x08B34888) and unlock (0x08B34B24).
static void add_control_reference_r339(Runtime &rt, AllegrexContext &ctx, u32 control) {
    call(rt, ctx, 0x08B34888u, {control});
    put(rt, control + 0x2Cu, word(rt, control + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {control});
}

// Under the lock: a zero count destroys the control block, else the count drops and at zero the pair at +0x34 / +0x38 is
// taken and released after the unlock. `pass_owner` hands `owner` as third argument to the second object's release.
static void drop_control_reference_r339(Runtime &rt, AllegrexContext &ctx, u32 control, bool pass_owner, u32 owner) {
    call(rt, ctx, 0x08B34888u, {control});
    if (word(rt, control + 0x2Cu) == 0u) {
        call(rt, ctx, 0x08B34B24u, {control});
        const u32 item = word(rt, control + 0x38u);
        if (item != 0u) {
            call_virtual(rt, ctx, item, 0u, {item, word(rt, control + 0x34u)});
            put(rt, control + 0x38u, 0u);
            put(rt, control + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {control});
        call(rt, ctx, 0x08B64654u, {control});
        return;
    }
    put(rt, control + 0x2Cu, word(rt, control + 0x2Cu) - 1u);
    u32 first = 0u;
    u32 second = 0u;
    if (word(rt, control + 0x2Cu) == 0u) {
        const u32 pending = word(rt, control + 0x34u);
        if (pending != 0u) {
            second = word(rt, control + 0x38u);
            first = pending;
            put(rt, control + 0x34u, 0u);
            put(rt, control + 0x38u, 0u);
        }
        if (u8_at(rt, control + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {control});
    }
    call(rt, ctx, 0x08B34B24u, {control});
    if (first != 0u) call_virtual(rt, ctx, first, 8u, {first});
    if (second == 0u) return;
    if (pass_owner) {
        call_virtual(rt, ctx, second, 0u, {second, first, owner});
    } else {
        call_virtual(rt, ctx, second, 0u, {second, first});
    }
}

} // namespace

// Builds a 0x6C-byte node (class 0x08CC68D0) from the four-word record at `source`, wires it into the control block of
// `holder`, registers a 0x14-byte counted wrapper around it, then releases the temporary holders. a0 = source, a1..a3 = three
// words, t0 = holder pointer, t1 = a word, t2 = pair of body and control block.
void func_08961928(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 holder = argument(ctx, 4);
    const u32 arg5 = argument(ctx, 5);
    const u32 pair = argument(ctx, 6);
    const u32 body = word(rt, pair + 4u);
    const u32 block = word(rt, pair);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u},
                                      {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x34u}});
    retain_block(rt, ctx, body);
    const u32 self = call(rt, ctx, 0x08B62344u, {0x6Cu});
    call(rt, ctx, 0x08AC0640u, {self});
    put(rt, self + 0x30u, 0x08BE27C4u);
    put(rt, self, 0x08CC68D0u);
    put(rt, self + 0x38u, block);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x3Cu, body);
    retain_block(rt, ctx, body);
    put(rt, self + 0x40u, word(rt, source));
    const u32 second_source = word(rt, source + 4u);
    put(rt, self + 0x44u, second_source);
    retain_block(rt, ctx, second_source);
    put(rt, self + 0x48u, word(rt, source + 8u));
    const u32 fourth_source = word(rt, source + 0x0Cu);
    put(rt, self + 0x4Cu, fourth_source);
    retain_block(rt, ctx, fourth_source);
    call(rt, ctx, 0x08B93CD8u, {self + 0x50u, arg1, frame.at(0u)});
    put(rt, self + 0x54u, arg2);
    put(rt, self + 0x58u, arg3);
    put(rt, self + 0x5Cu, arg5);
    put(rt, self + 0x64u, 0u);
    put(rt, self + 0x68u, 0u);
    const u32 control = word(rt, holder);
    add_control_reference_r339(rt, ctx, control);
    put(rt, frame.at(4u), self);
    add_control_reference_r339(rt, ctx, control);
    add_control_reference_r339(rt, ctx, control);
    const u32 wrapper = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, wrapper + 4u, 1u);
    put(rt, wrapper + 8u, 1u);
    put(rt, wrapper, 0x08CC6910u);
    put(rt, wrapper + 0x0Cu, self);
    put(rt, wrapper + 0x10u, control);
    add_control_reference_r339(rt, ctx, control);
    put(rt, frame.at(8u), wrapper);
    drop_control_reference_r339(rt, ctx, control, false, 0u);
    if (word(rt, frame.at(8u)) == 0u) call_virtual(rt, ctx, self, 4u, {self});
    drop_control_reference_r339(rt, ctx, control, true, self);
    call(rt, ctx, 0x08BE0828u, {frame.at(8u), self + 0x20u, self});
    call(rt, ctx, 0x08BE27C4u, {word(rt, frame.at(4u))});
    release_block(rt, ctx, word(rt, frame.at(8u)));
    drop_control_reference_r339(rt, ctx, control, false, 0u);
    release_block(rt, ctx, body);
}

// Writes the layout's screen box (the box at +0x70..+0x7C, interpreted by the mode from 0x08965BD4) into the non-null
// outputs (x, y, w, h): mode 3 copies it; 2 adds the parent's (0x08965BE0) position; 1 scales by the parent's size and adds
// its position; any other mode copies it. v0: 1 for mode 3 and others, else what the parent calls leave.
void func_08969B98(Runtime &rt, AllegrexContext &ctx) {
    const u32 layout = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 y = argument(ctx, 2);
    const u32 w = argument(ctx, 3);
    const u32 h = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}});
    const u32 mode = call(rt, ctx, 0x08965BD4u, {layout});
    if (mode == 2u) {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(12u), 0u);
        const u32 parent = call(rt, ctx, 0x08965BE0u, {layout});
        if (parent != 0u) call(rt, ctx, 0x08969B98u, {parent, frame.at(8u), frame.at(12u), 0u, 0u});
        if (x != 0u) put_float(rt, x, float_at(rt, layout + 0x70u) + float_at(rt, frame.at(8u)));
        if (y != 0u) put_float(rt, y, float_at(rt, layout + 0x74u) + float_at(rt, frame.at(12u)));
    } else if (mode == 3u) {
        if (x != 0u) put_float(rt, x, float_at(rt, layout + 0x70u));
        if (y != 0u) put_float(rt, y, float_at(rt, layout + 0x74u));
        give(ctx, 1u);
    } else if (mode == 1u) {
        const u32 parent = call(rt, ctx, 0x08965BE0u, {layout});
        if (parent == 0u) return;
        call(rt, ctx, 0x08969B98u, {parent, frame.at(0u), frame.at(4u), frame.at(12u), frame.at(8u)});
        const float px = float_at(rt, frame.at(0u));
        const float py = float_at(rt, frame.at(4u));
        const float pw = float_at(rt, frame.at(12u));
        const float ph = float_at(rt, frame.at(8u));
        if (x != 0u) put_float(rt, x, psp_mul(float_at(rt, layout + 0x70u), pw) + px);
        if (y != 0u) put_float(rt, y, psp_mul(float_at(rt, layout + 0x74u), ph) + py);
        if (w != 0u) put_float(rt, w, psp_mul(float_at(rt, layout + 0x78u), pw));
        if (h != 0u) put_float(rt, h, psp_mul(float_at(rt, layout + 0x7Cu), ph));
        return;
    } else {
        if (x != 0u) put_float(rt, x, float_at(rt, layout + 0x70u));
        if (y != 0u) put_float(rt, y, float_at(rt, layout + 0x74u));
        give(ctx, 1u);
    }
    if (w != 0u) put_float(rt, w, float_at(rt, layout + 0x78u));
    if (h != 0u) put_float(rt, h, float_at(rt, layout + 0x7Cu));
}

} // namespace st_08961928_r339
} // namespace gt::game

GT_DECOMP(0x08961928u, gt::game::st_08961928_r339::func_08961928, gt::ReturnKind::Void);
GT_DECOMP(0x08969B98u, gt::game::st_08961928_r339::func_08969B98, gt::ReturnKind::Word);
