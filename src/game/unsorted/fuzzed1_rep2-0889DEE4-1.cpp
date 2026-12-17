// New batch main 3572 (draft only, verified by formal proof): structured C from `tools.disasm`; delay slots run before
// their call or branch, v0 / v1 / f0 are left as the asm leaves them, frame offsets are the original's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3572_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The data pointer of an empty string rep: such a string owns nothing.
constexpr u32 kEmptyString = 0x08D74FD0u;

// Sets a0.. like the original before its jal; v0 / v1 / f0 are then the callee's. Returns v0.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) ctx.gpr[reg++] = argument;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Drops one reference of the string whose data pointer is at `holder`; `scratch` is the allocator byte on the frame.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 scratch) {
    const u32 data = word(rt, holder);
    const u32 rep = data - 0x0Cu;
    if (rep == kEmptyString) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

// Destructor: sets the two vtables, destroys the members and three strings, then the base.

// Picks the largest positive of `count` floats, notifies a change of the best index, then drives the object's three
// virtuals with it.

// Whether `point` lies, on all three axes, inside the box `centre` +- `extent` after moving it into the object's frame.
void func_0889DEE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 point = ctx.gpr[5];
    const u32 centre = ctx.gpr[6];
    GuestFrame frame(ctx, 0x60u);
    const u32 rotation = frame.at(0u);
    const u32 box_centre = frame.at(0x0Cu);
    const u32 box_extent = frame.at(0x18u);
    const u32 offset = frame.at(0x24u);

    // The prologue's saves of ra and s5..s0: a pointer read below may land on these slots.
    put(rt, frame.at(0x58u), ctx.gpr[31]);
    for (u32 saved = 0u; saved < 6u; ++saved) put(rt, frame.at(0x54u - saved * 4u), ctx.gpr[21u - saved]);

    u32 table = word(rt, self);
    u32 method = word(rt, table + 0x14u);
    ctx.gpr[2] = table;
    ctx.gpr[3] = method;
    call_set(rt, ctx, method, {self, offset});
    table = word(rt, self);
    method = word(rt, table + 0x10u);
    ctx.gpr[2] = table;
    ctx.gpr[3] = method;
    call_set(rt, ctx, method, {self, rotation});

    // neg.s flips the sign bit only (NaNs keep their payload).
    const float x = std::bit_cast<float>(word(rt, offset) ^ 0x80000000u);
    const float y = std::bit_cast<float>(word(rt, offset + 4u) ^ 0x80000000u);
    const float z = std::bit_cast<float>(word(rt, offset + 8u) ^ 0x80000000u);
    put_float(rt, offset, x);
    put_float(rt, offset + 4u, y);
    put_float(rt, offset + 8u, z);
    ctx.fpr[2] = x;
    ctx.fpr[1] = y;
    ctx.fpr[0] = z;
    call_set(rt, ctx, 0x08B4AA68u, {point, point, rotation});
    call_set(rt, ctx, 0x08B4BAA8u, {offset, point});
    table = word(rt, self);
    method = word(rt, table + 0x2Cu);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    call_set(rt, ctx, method, {self, box_centre, box_extent});

    u32 inside = 1u;
    ctx.gpr[3] = 3u;
    for (u32 axis = 0u; axis < 12u; axis += 4u) {
        const float middle = float_at(rt, centre + axis);
        const float low = float_at(rt, box_centre + axis) - middle;
        const float value = float_at(rt, point + axis);
        ctx.fpr[0] = low;
        if (value < low) {
            inside = 0u;
            break;
        }
        const float high = middle + float_at(rt, box_extent + axis);
        ctx.fpr[0] = high;
        if (high < value) {
            inside = 0u;
            break;
        }
    }
    ctx.gpr[2] = inside;
}

// Builds a 0x18-byte node holding a copy of the name and of the word array of a temporary, links it into the list at
// self+list_offset and notifies it. The two functions below differ only in that offset.
void append_node(Runtime &rt, AllegrexContext &ctx, u32 list_offset) {
    const u32 self = ctx.gpr[4];
    const u32 extra = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 name = frame.at(4u);
    const u32 begin = frame.at(8u);
    const u32 end = frame.at(0x0Cu);
    const u32 capacity = frame.at(0x10u);
    const u32 list = self + list_offset;

    call_set(rt, ctx, 0x08A696E4u, {name});
    put(rt, begin, 0u);
    put(rt, end, 0u);
    put(rt, capacity, 0u);
    const u32 node = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 vector = node + 0x0Cu;
    ctx.gpr[2] = node + 8u;
    if (node + 8u != 0u) {
        call_set(rt, ctx, 0x08A6972Cu, {node + 8u, name});
        const u32 limit = word(rt, end);
        const u32 first = word(rt, begin);
        put(rt, vector + 4u, 0u);
        const u32 bytes = (limit - first) & ~3u;
        put(rt, node + 0x0Cu, 0u);
        put(rt, vector + 8u, 0u);
        ctx.gpr[2] = first;
        const u32 storage = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        put(rt, node + 0x0Cu, storage);
        put(rt, vector + 4u, storage);
        const u32 from = word(rt, begin);
        const u32 to = word(rt, end);
        put(rt, vector + 8u, storage + bytes);
        const u32 copied = call_set(rt, ctx, 0x08C2AA50u, {from, to, storage, frame.at(1u)});
        put(rt, vector + 4u, copied);
    }
    call_set(rt, ctx, 0x08B5C078u, {node, list});
    const u32 to = word(rt, end);
    const u32 from = word(rt, begin);
    call_set(rt, ctx, 0x08C2AA40u, {from, to, frame.at(0u)});
    const u32 data = word(rt, begin);
    const u32 size = static_cast<u32>(static_cast<s32>(word(rt, capacity) - data) >> 2) << 2;
    ctx.gpr[2] = data;
    ctx.gpr[4] = data;
    ctx.gpr[5] = size;
    ctx.gpr[6] = 4u;
    if (data != 0u) call_set(rt, ctx, 0x08A5BC54u, {data, size, 4u});
    call_set(rt, ctx, 0x08A69D68u, {name});
    call_set(rt, ctx, 0x08A6A23Cu, {word(rt, list + 4u) + 8u, extra});
}



// Looks a name up and, if it is registered, hands the found object to `self`; v0 = whether one was handed over.

// Replaces the child at self+0x24 with its successor, after registering a new entry and notifying the child.

// Projects `position` with the matrix of entry `index` into the 0..1 screen square at `out`; v0 = 0 when behind.

// Formats a message from the object's two strings and a counter, reloads the resource at self+0x150 and passes it on.

} // namespace
} // namespace new_batch_main_3572_f1
} // namespace gt::game

#define NEW3572(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3572_f1::name, gt::ReturnKind::kind)
NEW3572(0x0889DEE4u, func_0889DEE4, Word);
