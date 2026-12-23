// Structured rewrites of functions from 08A394CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A394CC {

using namespace gt::game::structured;

// With a positive flag (a2) stores the number the source object (*a3) reports through virtual +0x54 in the float at +0x1C
// of the current object; otherwise makes a new float object from that field and puts it in the holder a0.
void func_08A394CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 set = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (set > 0) {
        const u32 holder = frame.at(8u);
        call(rt, ctx, 0x08A391F0u, {holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD378u});
        const u32 node = word(rt, source);
        if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD34Cu});
        const u32 getter = word(rt, word(rt, node) + 0x54u);
        give(ctx, getter);
        put_float(rt, object + 0x1Cu, call_float(rt, ctx, getter, {node}));
        call(rt, ctx, guest::holder_destroy, {holder});
    } else {
        const u32 holder = frame.at(0u);
        const u32 result = frame.at(4u);
        call(rt, ctx, 0x08A391F0u, {holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD378u});
        call(rt, ctx, guest::new_float_object, {result}, {float_at(rt, object + 0x1Cu)});
        // a1 holds the new object on both paths and flows on into the releases.
        u32 second = word(rt, result);
        if (out != result) second = call_full(rt, ctx, guest::holder_reset, {out, second}).a1;
        second = call_full(rt, ctx, guest::holder_destroy, {result, second}).a1;
        call(rt, ctx, guest::holder_destroy, {holder, second});
    }
}

// Calls 0x08A3972C on the object held in the global at 0x08CF6768.
void func_08A398A4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A3972Cu, {word(rt, 0x08CF6768u)});
}

// Calls 0x08A3995C with (1, 0xFFFF).
void func_08A399AC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A3995Cu, {1u, 0xFFFFu});
}

// Calls 0x08A39FA4 on the object held in the global at 0x08CF6784.
void func_08A3A0E4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A39FA4u, {word(rt, 0x08CF6784u)});
}

// Detaches the handle at +0x18 of the object (a0), if any, and passes it to 0x08ABCC48.
void func_08A3A480(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 handle = word(rt, object + 0x18u);
    give(ctx, handle);
    if (handle == 0u) return;
    put(rt, object + 0x18u, 0u);
    tail_call(ctx, 0x08ABCC48u, {handle});
}

// Stops the handle of the object (a0): with a positive time (f12) through 0x08A3A480, otherwise at once through
// 0x08ABCC1C, clearing the byte at +0x2C.
void func_08A3A4CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    if (0.0f < float_argument(ctx, 0)) {
        tail_call(ctx, 0x08A3A480u, {object});
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const u32 handle = word(rt, object + 0x18u);
    give(ctx, handle);
    if (handle != 0u) {
        put(rt, object + 0x18u, 0u);
        call(rt, ctx, 0x08ABCC1Cu, {handle});
    }
    put8(rt, object + 0x2Cu, 0u);
}

// Restarts the object's (a0) handle from its source at +0x14: stops the old one over the time at +0x28, then starts a
// new one with mode a1 and flag a2 (byte), fading in over that time if positive; f12 is the scale.
void func_08A3A520(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 source = word(rt, object + 0x14u);
    give(ctx, source);
    if (source == 0u) return;
    call(rt, ctx, 0x08A3A4CCu, {object}, {float_at(rt, object + 0x28u)});
    const float time = float_at(rt, object + 0x28u);
    u32 handle;
    if (0.0f < time) {
        handle = call(rt, ctx, 0x08ABCA10u, {word(rt, object + 0x14u), mode, flag}, {time, scale});
    } else {
        handle = call(rt, ctx, 0x08ABC958u, {word(rt, object + 0x14u), mode, flag}, {scale, scale});
    }
    put(rt, object + 0x18u, handle);
}

// Releases the source at +0x14 of the object (a0): stops its handle at once, passes the source to 0x08ABC92C and clears it.
void func_08A3A6FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 source = word(rt, object + 0x14u);
    give(ctx, source);
    if (source == 0u) return;
    call(rt, ctx, 0x08A3A4CCu, {object}, {0.0f});
    call(rt, ctx, 0x08ABC92Cu, {word(rt, object + 0x14u)});
    put(rt, object + 0x14u, 0u);
}

// Replaces the source at +0x14 of the object (a0) with the one 0x08ABC844 makes from a1 and a2.
void func_08A3A73C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 data = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A3A6FCu, {object});
    put(rt, object + 0x14u, call(rt, ctx, 0x08ABC844u, {data, value}));
}

// Passes the handle at +0x18 of the object (a0), if any, to 0x08ABCCA0.
void func_08A3A7C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = word(rt, argument(ctx, 0) + 0x18u);
    give(ctx, handle);
    if (handle != 0u) tail_call(ctx, 0x08ABCCA0u, {handle});
}

// Calls 0x08A3A83C with (1, 0xFFFF).
void func_08A3A88C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A3A83Cu, {1u, 0xFFFFu});
}

// Constructor of the object (a0): base constructor, table 0x08CBB9A0, default fields and the two members at +0x30 and
// +0x34 built by 0x08A76AA0.
void func_08A3AAB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76ACCu, {object});
        put(rt, object, 0x08CBB9A0u);
        put(rt, object + 0x1Cu, 0xFFFFFFFFu);
        put_float(rt, object + 0x20u, 1.0f);
        put8(rt, object + 0x24u, 1u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x28u, 0u);
        put8(rt, object + 0x2Cu, 0u);
        give(ctx, 1u);
        call(rt, ctx, 0x08A76AA0u, {object + 0x30u});
    }
    tail_call(ctx, 0x08A76AA0u, {object + 0x34u});
}

} // namespace st_08A394CC
} // namespace gt::game

GT_DECOMP(0x08A394CCu, gt::game::st_08A394CC::func_08A394CC, gt::ReturnKind::Void);
GT_DECOMP(0x08A398A4u, gt::game::st_08A394CC::func_08A398A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A399ACu, gt::game::st_08A394CC::func_08A399AC, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A0E4u, gt::game::st_08A394CC::func_08A3A0E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A480u, gt::game::st_08A394CC::func_08A3A480, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A4CCu, gt::game::st_08A394CC::func_08A3A4CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A520u, gt::game::st_08A394CC::func_08A3A520, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A6FCu, gt::game::st_08A394CC::func_08A3A6FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A73Cu, gt::game::st_08A394CC::func_08A3A73C, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A7C8u, gt::game::st_08A394CC::func_08A3A7C8, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A88Cu, gt::game::st_08A394CC::func_08A3A88C, gt::ReturnKind::Word);
GT_DECOMP(0x08A3AAB8u, gt::game::st_08A394CC::func_08A3AAB8, gt::ReturnKind::Word);
