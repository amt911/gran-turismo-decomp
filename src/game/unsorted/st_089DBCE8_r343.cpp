// Structured rewrites of functions from 089DBCE8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Destructor of the object at a0: resets its two vtables, releases the string at +0x134, destroys the six member arrays
// from +0x128 down to +0xEC (two of each kind per loop) and finishes with 0x0896BC0C.
void func_089DBCE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08CBC738u);
    put(rt, self + 0x38u, 0x08CBC970u);
    call(rt, ctx, guest::holder_destroy, {self + 0x13Cu});
    call(rt, ctx, guest::holder_destroy, {self + 0x138u});
    const u32 text = word(rt, self + 0x134u);
    const u32 header = text - 0xCu;
    // The shared empty string is left alone.
    if (header != 0x08D74FD0u && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(3u)});
    }
    for (u32 cursor = self + 0x128u; cursor != self + 0x110u; cursor -= 0xCu) {
        call(rt, ctx, 0x08C06684u, {word(rt, cursor), word(rt, cursor + 4u), frame.at(2u)});
        const u32 block = word(rt, cursor);
        give(ctx, block);
        if (block != 0u) call(rt, ctx, guest::free, {block});
    }
    for (u32 cursor = self + 0x110u; cursor != self + 0xF8u; cursor -= 0xCu) {
        call(rt, ctx, 0x08BF0BF0u, {word(rt, cursor), word(rt, cursor + 4u), frame.at(1u)});
        const u32 block = word(rt, cursor);
        give(ctx, block);
        if (block != 0u) call(rt, ctx, guest::free, {block});
    }
    for (u32 cursor = self + 0xF8u; cursor != self + 0xE0u; cursor -= 0xCu) {
        call(rt, ctx, 0x08BF0BF0u, {word(rt, cursor), word(rt, cursor + 4u), frame.at(0u)});
        const u32 block = word(rt, cursor);
        give(ctx, block);
        if (block != 0u) call(rt, ctx, guest::free, {block});
    }
    call(rt, ctx, 0x0896BC0Cu, {self});
}

// Resizes the active vector of 16-byte elements (bit 9 of +0x140 picks it) of a0 to a2 elements, then copies a2 elements
// from the source array a1 into it.
void func_089DCD6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 want = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const float one = 1.0f;
    put_float(rt, frame.at(0u), one);
    put_float(rt, frame.at(4u), one);
    put_float(rt, frame.at(8u), one);
    put_float(rt, frame.at(0xCu), one);
    const u32 active = bit_field(word(rt, self + 0x140u), 9u, 1u);
    const u32 vector = self + 0x110u + 12u * active + 0xCu;
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 4);
    give(ctx, count);
    if (want < count) {
        call(rt, ctx, 0x08C06570u, {vector, begin + want * 0x10u, end, begin});
    } else {
        call(rt, ctx, 0x08C0729Cu, {vector, end, want - count, frame.at(0u)});
    }
    for (u32 index = 0u; index < want; ++index) {
        const u32 active_now = bit_field(word(rt, self + 0x140u), 9u, 1u);
        const u32 element_offset = index * 0x10u;
        const u32 holder = self + 12u * active_now;
        const u32 data = word(rt, holder + 0x11Cu);
        give(ctx, holder);
        call(rt, ctx, 0x089641C4u, {data + element_offset, source + index * 0x10u, element_offset});
    }
}

// Grows the rectangle at bounds (a0: x, y, width, height) to contain the box each node of the list at owner (a1) + 0xF4
// reports through 0x0896A35C; returns bounds.
void func_08A00D00(Runtime &rt, AllegrexContext &ctx) {
    const u32 bounds = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    put(rt, bounds, 0u);
    put(rt, bounds + 4u, 0u);
    put(rt, bounds + 8u, 0u);
    put(rt, bounds + 0xCu, 0u);
    u32 node = word(rt, owner + 0xF4u);
    while (node != 0u) {
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
        call(rt, ctx, 0x0896A35Cu, {node, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
        const float box_x = float_at(rt, frame.at(0u));
        const float box_y = float_at(rt, frame.at(4u));
        const float box_width = float_at(rt, frame.at(8u));
        const float box_height = float_at(rt, frame.at(0xCu));
        const float x = float_at(rt, bounds);
        const float left = x < box_x ? x : box_x;
        const float box_right = box_x + box_width;
        const float box_bottom = box_y + box_height;
        const float y = float_at(rt, bounds + 4u);
        const float top = y < box_y ? y : box_y;
        float right = x + float_at(rt, bounds + 8u);
        if (right < box_right) right = box_right;
        float bottom = y + float_at(rt, bounds + 0xCu);
        if (bottom < box_bottom) bottom = box_bottom;
        put_float(rt, bounds, left);
        put_float(rt, bounds + 8u, right - left);
        put_float(rt, bounds + 4u, top);
        put_float(rt, bounds + 0xCu, bottom - top);
        node = call(rt, ctx, 0x08968A38u, {node});
    }
    give(ctx, bounds);
}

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

// Appends a 16-byte float record to the vector at object (a0) + 0x3C. An empty vector takes the record at a1; otherwise the
// new one combines it with the last (x, y = max; z, w = min; z = x, w = y when z <= x or w <= y). 0x08C16984 grows it.
void func_08A15DA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 vector = object + 0x3Cu;
    const u32 end = word(rt, vector + 4u);
    const u32 begin = word(rt, vector);
    if (signed_of(end - begin) >> 4 == 0) {
        const u32 capacity = word(rt, vector + 8u);
        give(ctx, capacity);
        if (end == capacity) {
            call(rt, ctx, 0x08C16984u, {vector, end, record, vector});
            return;
        }
        u32 slot = end;
        if (end != 0u) {
            const float w = float_at(rt, record + 0xCu);
            const float x = float_at(rt, record);
            const float y = float_at(rt, record + 4u);
            const float z = float_at(rt, record + 8u);
            put_float(rt, end + 0xCu, w);
            put_float(rt, end, x);
            put_float(rt, end + 4u, y);
            put_float(rt, end + 8u, z);
            slot = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, slot + 0x10u);
        return;
    }
    const u32 last = end - 0x10u;
    float x = float_at(rt, last);
    const float new_x = float_at(rt, record);
    if (x < new_x) x = new_x;
    float y = float_at(rt, last + 4u);
    const float new_y = float_at(rt, record + 4u);
    if (y < new_y) y = new_y;
    float z = float_at(rt, last + 8u);
    const float new_z = float_at(rt, record + 8u);
    if (!(z < new_z)) z = new_z;
    float w = float_at(rt, last + 0xCu);
    const float new_w = float_at(rt, record + 0xCu);
    if (!(w < new_w)) w = new_w;
    if (z <= x || w <= y) {
        z = x;
        w = y;
    }
    const u32 capacity = word(rt, vector + 8u);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(8u), z);
    put_float(rt, frame.at(0xCu), w);
    give(ctx, capacity);
    if (end == capacity) {
        call(rt, ctx, 0x08C16984u, {vector, end, frame.at(0u), vector});
        return;
    }
    u32 slot = end;
    if (end != 0u) {
        put_float(rt, end + 0xCu, w);
        put_float(rt, end, x);
        put_float(rt, end + 4u, y);
        put_float(rt, end + 8u, z);
        slot = word(rt, vector + 4u);
    }
    put(rt, vector + 4u, slot + 0x10u);
}

} // namespace st_089DBCE8_r343
} // namespace gt::game

GT_DECOMP(0x089DBCE8u, gt::game::st_089DBCE8_r343::func_089DBCE8, gt::ReturnKind::Word);
GT_DECOMP(0x089DCD6Cu, gt::game::st_089DBCE8_r343::func_089DCD6C, gt::ReturnKind::Word);
GT_DECOMP(0x08A00D00u, gt::game::st_089DBCE8_r343::func_08A00D00, gt::ReturnKind::Word);
GT_DECOMP(0x08A01B7Cu, gt::game::st_089DBCE8_r343::func_08A01B7C, gt::ReturnKind::Void);
GT_DECOMP(0x08A15DA8u, gt::game::st_089DBCE8_r343::func_08A15DA8, gt::ReturnKind::Word);
