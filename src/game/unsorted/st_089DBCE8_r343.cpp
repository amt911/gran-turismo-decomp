// Structured rewrites of functions from 089DBCE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DBCE8_r343 {

using namespace gt::game::structured;

namespace {

// $s0 and $s1 as the original holds them across its calls, put back on exit: callees save them in their frames, and a
// later callee reads those dead stack words into guest memory.
struct KeptRegisters_r343 {
    AllegrexContext &ctx;
    const u32 before_first, before_second;
    KeptRegisters_r343(AllegrexContext &context, u32 first, u32 second)
        : ctx(context), before_first(context.gpr[16]), before_second(context.gpr[17]) {
        ctx.gpr[16] = first;
        ctx.gpr[17] = second;
    }
    ~KeptRegisters_r343() {
        ctx.gpr[16] = before_first;
        ctx.gpr[17] = before_second;
    }
};

} // namespace

// If object (a0) passes 0x08965CE8 and child (a2) passes 0x08966168, only 0x08968CCC(child, a1) and 0x0896A8F8(child) run;
// otherwise a qualifying child first gets its position (0x0896B7AC) applied through 0x0896A9C4.
void func_08A01B7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 child = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const KeptRegisters_r343 kept(ctx, child, value);
    if (call(rt, ctx, 0x08965CE8u, {object, value}) == 0u || call(rt, ctx, 0x08966168u, {child}) == 0u) {
        if (call(rt, ctx, 0x08965CE8u, {child}) != 0u && call(rt, ctx, 0x08968C38u, {child}) != 0u) {
            call(rt, ctx, 0x0896B7ACu, {child, frame.at(0u), frame.at(4u)});
            const float x = float_at(rt, frame.at(0u));
            const float y = float_at(rt, frame.at(4u));
            put_float(rt, frame.at(0xCu), x);
            put_float(rt, frame.at(8u), y);
            call(rt, ctx, 0x0896A9C4u, {child, 0u, 0u, frame.at(0xCu), frame.at(8u)});
        }
    }
    call(rt, ctx, 0x08968CCCu, {child, value});
    call(rt, ctx, 0x0896A8F8u, {child});
}

} // namespace st_089DBCE8_r343
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089DBCE8_r343;

// Destructor of the object at a0: resets its two vtables, releases the string at +0x134, destroys the six member arrays
// from +0x128 down to +0xEC (two of each kind per loop) and finishes with 0x0896BC0C.
GT_FUNCTION(0x089DBCE8u, func_089DBCE8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    put(game, self, 0x08CBC738u);
    put(game, self + 0x38u, 0x08CBC970u);
    gt_core_holder_destroy(game, self + 0x13Cu);
    gt_core_holder_destroy(game, self + 0x138u);
    const u32 text = word(game, self + 0x134u);
    const u32 header = text - 0xCu;
    // The shared empty string is left alone.
    if (header != 0x08D74FD0u && signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, header);
    }
    for (u32 cursor = self + 0x128u; cursor != self + 0x110u; cursor -= 0xCu) {
        func_08C06684(game, word(game, cursor), word(game, cursor + 4u));
        const u32 block = word(game, cursor);
        if (block != 0u) gt_libc_free(game, block);
    }
    for (u32 cursor = self + 0x110u; cursor != self + 0xF8u; cursor -= 0xCu) {
        func_08BF0BF0(game, word(game, cursor), word(game, cursor + 4u));
        const u32 block = word(game, cursor);
        if (block != 0u) gt_libc_free(game, block);
    }
    for (u32 cursor = self + 0xF8u; cursor != self + 0xE0u; cursor -= 0xCu) {
        func_08BF0BF0(game, word(game, cursor), word(game, cursor + 4u));
        const u32 block = word(game, cursor);
        if (block != 0u) gt_libc_free(game, block);
    }
    return func_0896BC0C(game, self);
}

// Resizes the active vector of 16-byte elements (bit 9 of +0x140 picks it) of a0 to a2 elements, then copies a2 elements
// from the source array a1 into it.
GT_FUNCTION(0x089DCD6Cu, func_089DCD6C, Void, (Game &game, u32 self, u32 source, u32 want)) {
    Frame frame(game, 0x30u);
    const float one = 1.0f;
    put_float(game, frame.at(0u), one);
    put_float(game, frame.at(4u), one);
    put_float(game, frame.at(8u), one);
    put_float(game, frame.at(0xCu), one);
    const u32 active = bit_field(word(game, self + 0x140u), 9u, 1u);
    const u32 vector = self + 0x110u + 12u * active + 0xCu;
    const u32 begin = word(game, vector);
    const u32 end = word(game, vector + 4u);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 4);
    if (want < count) {
        func_08C06570(game, vector, begin + want * 0x10u, end);
    } else {
        func_08C0729C(game, vector, end, want - count, frame.at(0u));
    }
    for (u32 index = 0u; index < want; ++index) {
        const u32 active_now = bit_field(word(game, self + 0x140u), 9u, 1u);
        const u32 element_offset = index * 0x10u;
        const u32 holder = self + 12u * active_now;
        const u32 data = word(game, holder + 0x11Cu);
        func_089641C4(game, data + element_offset, source + index * 0x10u);
    }
}

// Appends a 16-byte float record to the vector at object (a0) + 0x3C. An empty vector takes the record at a1; otherwise the
// new one combines it with the last (x, y = max; z, w = min; z = x, w = y when z <= x or w <= y). 0x08C16984 grows it.
GT_FUNCTION(0x08A15DA8u, func_08A15DA8, Void, (Game &game, u32 object, u32 record)) {
    Frame frame(game, 0x20u);
    const u32 vector = object + 0x3Cu;
    const u32 end = word(game, vector + 4u);
    const u32 begin = word(game, vector);
    if (signed_of(end - begin) >> 4 == 0) {
        const u32 capacity = word(game, vector + 8u);
        if (end == capacity) {
            func_08C16984(game, vector, end, record);
            return;
        }
        u32 slot = end;
        if (end != 0u) {
            const float w = float_at(game, record + 0xCu);
            const float x = float_at(game, record);
            const float y = float_at(game, record + 4u);
            const float z = float_at(game, record + 8u);
            put_float(game, end + 0xCu, w);
            put_float(game, end, x);
            put_float(game, end + 4u, y);
            put_float(game, end + 8u, z);
            slot = word(game, vector + 4u);
        }
        put(game, vector + 4u, slot + 0x10u);
        return;
    }
    const u32 last = end - 0x10u;
    float x = float_at(game, last);
    const float new_x = float_at(game, record);
    if (x < new_x) x = new_x;
    float y = float_at(game, last + 4u);
    const float new_y = float_at(game, record + 4u);
    if (y < new_y) y = new_y;
    float z = float_at(game, last + 8u);
    const float new_z = float_at(game, record + 8u);
    if (!(z < new_z)) z = new_z;
    float w = float_at(game, last + 0xCu);
    const float new_w = float_at(game, record + 0xCu);
    if (!(w < new_w)) w = new_w;
    if (z <= x || w <= y) {
        z = x;
        w = y;
    }
    const u32 capacity = word(game, vector + 8u);
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(4u), y);
    put_float(game, frame.at(8u), z);
    put_float(game, frame.at(0xCu), w);
    if (end == capacity) {
        func_08C16984(game, vector, end, frame.at(0u));
        return;
    }
    u32 slot = end;
    if (end != 0u) {
        put_float(game, end + 0xCu, w);
        put_float(game, end, x);
        put_float(game, end + 4u, y);
        put_float(game, end + 8u, z);
        slot = word(game, vector + 4u);
    }
    put(game, vector + 4u, slot + 0x10u);
}

} // namespace gt::game

GT_DECOMP(0x08A01B7Cu, gt::game::st_089DBCE8_r343::func_08A01B7C, gt::ReturnKind::Void);
