// Structured rewrites of functions from 08BE6200 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE6200 {

using namespace gt::game::structured;

// Copies `count` 0x28-byte records from `source` into the array at `dest` (a null dest skips the copy, the pointer
// still advances); each record gets the vtable 0x08CCE6E0 at +0 and the fields +4/+8 and floats +0xC..+0x24.
// v1 = last word at +8 (or the incoming v1), v0 = the final dest, or 0x08CD0000 when count is 0.
void func_08BE6C50(Runtime &rt, AllegrexContext &ctx) {
    u32 dest = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 value0 = 0x08CD0000u;
    u32 value1 = argument(ctx, 3);
    if (count == 0u) {
        give_pair(ctx, value0, value1);
        return;
    }
    u32 copied = 0u;
    do {
        copied += 1u;
        if (dest != 0u) {
            // asm also leaves f0..f4 = rec_20, rec_24, rec_14, rec_18, rec_1c; not part of the compared result
            const float rec_0c = float_at(rt, source + 0xCu);
            const float rec_10 = float_at(rt, source + 0x10u);
            value0 = word(rt, source + 4u);
            value1 = word(rt, source + 8u);
            const float rec_14 = float_at(rt, source + 0x14u);
            const float rec_18 = float_at(rt, source + 0x18u);
            const float rec_1c = float_at(rt, source + 0x1Cu);
            put(rt, dest + 4u, value0);
            put(rt, dest + 8u, value1);
            put_float(rt, dest + 0xCu, rec_0c);
            put_float(rt, dest + 0x10u, rec_10);
            put_float(rt, dest + 0x14u, rec_14);
            put_float(rt, dest + 0x18u, rec_18);
            put_float(rt, dest + 0x1Cu, rec_1c);
            const float rec_20 = float_at(rt, source + 0x20u);
            const float rec_24 = float_at(rt, source + 0x24u);
            put(rt, dest, 0x08CCE6E0u);
            put_float(rt, dest + 0x20u, rec_20);
            put_float(rt, dest + 0x24u, rec_24);
        }
        dest += 0x28u;
    } while (count != copied);
    give_pair(ctx, value0, value1);
}

} // namespace st_08BE6200
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BE6200;

// Copies the object at `source` into the field at `object + 0x140`: runs 0x089641C4 on the destination
// first and copies the word at +0x10 when the source differs from the destination.
GT_FUNCTION(0x08BE6200u, func_08BE6200, Void, (Game &game, u32 a0, u32 source)) {
    const u32 slot = a0 + 0x140u;
    Frame frame(game, 0x10u);
    if (source != slot) {
        func_089641C4(game, slot, source);
        const u32 value = word(game, source + 0x10u);
        put(game, slot + 0x10u, value);
    }
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
GT_FUNCTION(0x08BE73DCu, func_08BE73DC, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, object + 0x24u);
        put(game, object, 0x08CC9628u);
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return func_08965A3C(game, object);
}

// Deleting destructor: vtable 0x08CCBA90, destroys the members at +0x3C and +0x38, the vector at +0x2C (elements via
// 0x08B856B0, storage freed when non-null), runs 0x08974124 and frees the object (0x48 bytes, 4).
GT_FUNCTION(0x08BE764Cu, func_08BE764C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object, 0x08CCBA90u);
    gt_core_holder_destroy(game, object + 0x3Cu);
    gt_core_holder_destroy(game, object + 0x38u);
    func_08B856B0(game, word(game, object + 0x2Cu), word(game, object + 0x30u), frame.at(0u));
    const u32 storage = word(game, object + 0x2Cu);
    if (storage != 0u) func_08A5BC54(game, storage);
    func_08974124(game, object);
    func_08A5BC54(game, object);
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
GT_FUNCTION(0x08BE8B34u, func_08BE8B34, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, object + 0x24u);
        put(game, object, 0x08CC9628u);
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return func_08965A3C(game, object);
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
GT_FUNCTION(0x08BE8BCCu, func_08BE8BCC, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, object + 0x24u);
        put(game, object, 0x08CC9628u);
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return func_08965A3C(game, object);
}

// Stores the float argument f12 in a stack slot and calls 0x08966E24(a0, 0, &slot).
GT_FUNCTION(0x08BE8E4Cu, func_08BE8E4C, Word, (Game &game, u32 a0, float f0)) {
    Frame frame(game, 0x20u);
    put_float(game, frame.at(0u), f0);
    return func_08966E24(game, a0, 0u, frame.at(0u));
}

// Calls 0x0896A860(a0, 0, &slot) and returns the float it left in the slot.
GT_FUNCTION(0x08BE93A4u, func_08BE93A4, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    func_0896A860(game, a0, 0u, frame.at(0u));
    return float_at(game, frame.at(0u));
}

// Calls 0x0896A860(a0, &slot, 0) and returns the float it left in the slot.
GT_FUNCTION(0x08BE93C8u, func_08BE93C8, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    func_0896A860(game, a0, frame.at(0u), 0u);
    return float_at(game, frame.at(0u));
}

// Fills the float array [first, end) with the float at *source; v0 = the final `first`.
GT_FUNCTION(0x08BEF068u, func_08BEF068, Void, (Game &game, u32 first, u32 end, u32 a2)) {
    const float value = float_at(game, a2);
    if (end == first) return;
    do {
        put_float(game, first, value);
        first += 4u;
    } while (end != first);
}

// Copies the float array [first, end) to `dest` when dest is non-null; v0 = dest + 4 * count, v1 = the source end read.
GT_FUNCTION(0x08BEF0BCu, func_08BEF0BC, Void, (Game &game, u32 source, u32 end, u32 dest)) {
    if (source == end) return;
    do {
        const u32 next_source = source + 4u;
        if (dest != 0u) {
            const float value = float_at(game, source);
            put_float(game, dest, value);
        }
        source = next_source;
        dest += 4u;
    } while (source != end);
}

} // namespace gt::game

GT_DECOMP(0x08BE6C50u, gt::game::st_08BE6200::func_08BE6C50, gt::ReturnKind::Word);
