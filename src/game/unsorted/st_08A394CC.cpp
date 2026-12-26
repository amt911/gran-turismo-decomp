// Structured rewrites of functions from 08A394CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08A394CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A394CC;

// Calls 0x08A3972C on the object held in the global at 0x08CF6768.
GT_FUNCTION(0x08A398A4u, func_08A398A4, Word, (Game &game)) {
    return func_08A3972C(game, word(game, 0x08CF6768u));
}

// Calls 0x08A3995C with (1, 0xFFFF).
GT_FUNCTION(0x08A399ACu, func_08A399AC, Word, (Game &game)) {
    return func_08A3995C(game, 1u, 0xFFFFu);
}

// Calls 0x08A39FA4 on the object held in the global at 0x08CF6784.
GT_FUNCTION(0x08A3A0E4u, func_08A3A0E4, Word, (Game &game)) {
    return func_08A39FA4(game, word(game, 0x08CF6784u));
}

// Detaches the handle at +0x18 of the object (a0), if any, and passes it to 0x08ABCC48.
GT_FUNCTION(0x08A3A480u, func_08A3A480, Void, (Game &game, u32 object, float f0)) {
    const u32 handle = word(game, object + 0x18u);
    if (handle == 0u) return;
    put(game, object + 0x18u, 0u);
    func_08ABCC48(game, handle, f0);
}

// Stops the handle of the object (a0): with a positive time (f12) through 0x08A3A480, otherwise at once through
// 0x08ABCC1C, clearing the byte at +0x2C.
GT_FUNCTION(0x08A3A4CCu, func_08A3A4CC, Void, (Game &game, u32 object, float f0)) {
    if (0.0f < f0) {
        func_08A3A480(game, object, f0);
        return;
    }
    Frame frame(game, 0x10u);
    const u32 handle = word(game, object + 0x18u);
    if (handle != 0u) {
        put(game, object + 0x18u, 0u);
        func_08ABCC1C(game, handle);
    }
    put8(game, object + 0x2Cu, 0u);
}

// Restarts the object's (a0) handle from its source at +0x14: stops the old one over the time at +0x28, then starts a
// new one with mode a1 and flag a2 (byte), fading in over that time if positive; f12 is the scale.
GT_FUNCTION(0x08A3A520u, func_08A3A520, Void, (Game &game, u32 object, u32 mode, u32 a2, float scale)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 source = word(game, object + 0x14u);
    if (source == 0u) return;
    func_08A3A4CC(game, object, float_at(game, object + 0x28u));
    const float time = float_at(game, object + 0x28u);
    u32 handle;
    if (0.0f < time) {
        handle = func_08ABCA10(game, word(game, object + 0x14u), mode, flag, time, scale);
    } else {
        handle = func_08ABC958(game, word(game, object + 0x14u), mode, flag, scale);
    }
    put(game, object + 0x18u, handle);
}

// Releases the source at +0x14 of the object (a0): stops its handle at once, passes the source to 0x08ABC92C and clears it.
GT_FUNCTION(0x08A3A6FCu, func_08A3A6FC, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 source = word(game, object + 0x14u);
    if (source == 0u) return;
    func_08A3A4CC(game, object, 0.0f);
    func_08ABC92C(game, word(game, object + 0x14u));
    put(game, object + 0x14u, 0u);
}

// Replaces the source at +0x14 of the object (a0) with the one 0x08ABC844 makes from a1 and a2.
GT_FUNCTION(0x08A3A73Cu, func_08A3A73C, Void, (Game &game, u32 object, u32 data, u32 value)) {
    Frame frame(game, 0x10u);
    func_08A3A6FC(game, object);
    put(game, object + 0x14u, func_08ABC844(game, data, value));
}

// Passes the handle at +0x18 of the object (a0), if any, to 0x08ABCCA0.
GT_FUNCTION(0x08A3A7C8u, func_08A3A7C8, Void, (Game &game, u32 a0, float f0)) {
    const u32 handle = word(game, a0 + 0x18u);
    if (handle != 0u) func_08ABCCA0(game, handle, f0);
}

// Calls 0x08A3A83C with (1, 0xFFFF).
GT_FUNCTION(0x08A3A88Cu, func_08A3A88C, Word, (Game &game)) {
    return func_08A3A83C(game, 1u, 0xFFFFu);
}

// Constructor of the object (a0): base constructor, table 0x08CBB9A0, default fields and the two members at +0x30 and
// +0x34 built by 0x08A76AA0.
GT_FUNCTION(0x08A3AAB8u, func_08A3AAB8, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A76ACC(game, object);
        put(game, object, 0x08CBB9A0u);
        put(game, object + 0x1Cu, 0xFFFFFFFFu);
        put_float(game, object + 0x20u, 1.0f);
        put8(game, object + 0x24u, 1u);
        put(game, object + 0x14u, 0u);
        put(game, object + 0x18u, 0u);
        put(game, object + 0x28u, 0u);
        put8(game, object + 0x2Cu, 0u);
        func_08A76AA0(game, object + 0x30u);
    }
    func_08A76AA0(game, object + 0x34u);
}

} // namespace gt::game

GT_DECOMP(0x08A394CCu, gt::game::st_08A394CC::func_08A394CC, gt::ReturnKind::Void);
