// shape_batch_35: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_35 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Zeroes eight words at a0.
void func_08AB8B9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    for (u32 index = 0; index < 8u; ++index) put(rt, base + index * 4u, 0u);
    ctx.gpr[2] = 8u;
    ctx.gpr[3] = 8u;
}
// Zeroes eight words at a0.
void func_08AB8BBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    for (u32 index = 0; index < 8u; ++index) put(rt, base + index * 4u, 0u);
    ctx.gpr[2] = 8u;
    ctx.gpr[3] = 8u;
}
// Copies a pair into a0, then tail calls with the parts 8 bytes further on.
void func_08AB96A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 in = ctx.gpr[5];
    const u32 second = word(rt, in + 4u);
    const u32 first = word(rt, in);
    ctx.gpr[2] = out;
    ctx.gpr[3] = second;
    put(rt, out + 4u, second);
    put(rt, out, first);
    gt::tail_call(ctx, 0x08C3C040u, {out + 8u, out, first});
}
// Virtual call on the global object with a byte argument.
void func_08ABCE94(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = ctx.gpr[4] & 0xFFu;
    const u32 object = word(rt, 0x08CFFAACu);
    ctx.gpr[3] = object;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x40u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object, value});
}
// Word +0x18 of record a0 (56 bytes each) in the global table.
void func_08AE9F38(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, 0x08D40A3Cu);
    const u32 record = ctx.gpr[4] * 56u + table;
    ctx.gpr[3] = record;
    ctx.gpr[2] = word(rt, record + 0x18u);
}
// Empty loop counting to the halfword at a0+0x2A.
void func_08AF86BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = rt.memory().load16(ctx.gpr[4] + 0x2Au);
    ctx.gpr[3] = count;
    // The bne's delay slot adds one more on the way out.
    ctx.gpr[2] = count == 0u ? 0u : count + 1u;
}
// Empty loop up to the byte-swapped-halves word at a0+0xC (signed).
void func_08B0B1B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    const u32 limit = ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu);
    const s32 signed_limit = static_cast<s32>(limit);
    // Delay slot: the counter goes one past the last value compared.
    ctx.gpr[4] = limit;
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = signed_limit > 0 ? limit + 1u : 1u;
}
// Sets the position and grows the end past it, then notifies.
void func_08B207CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 end = word(rt, self + 8u);
    const u32 next = position + 1u;
    const u32 inside = static_cast<s32>(position) < static_cast<s32>(end) ? 1u : 0u;
    ctx.gpr[2] = inside;
    put(rt, self + 4u, position);
    if (inside == 0u) put(rt, self + 8u, next);
    gt::tail_call(ctx, 0x08B20760u, {self, position, next});
}
// Sets the end and pulls the position below it, then notifies.
void func_08B207EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 position = word(rt, self + 4u);
    const u32 previous = end - 1u;
    const u32 below = static_cast<s32>(position) < static_cast<s32>(end) ? 1u : 0u;
    ctx.gpr[2] = below;
    put(rt, self + 8u, end);
    if (below == 0u) put(rt, self + 4u, previous);
    gt::tail_call(ctx, 0x08B20760u, {self, end, previous});
}
// Calls on with the smaller of the halfword count and a2.
void func_08B47B5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    u32 count = rt.memory().load16(self);
    const u32 wanted = ctx.gpr[6];
    const u32 smaller = wanted < count ? 1u : 0u;
    ctx.gpr[2] = smaller;
    if (smaller != 0u) count = wanted;
    ctx.gpr[3] = count;
    gt::tail_call(ctx, 0x08B79A88u, {source, self + 0x18u, count, self});
}
// Sum of four floats.
void func_08B4A7CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 in = ctx.gpr[4];
    float sum = float_at(rt, in) + float_at(rt, in + 4u);
    sum = sum + float_at(rt, in + 8u);
    ctx.fpr[0] = sum + float_at(rt, in + 0xCu);
}
// Passes the four floats at a1 and the four fields of a0 on.
void func_08B50BF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    ctx.fpr[15] = float_at(rt, source + 0xCu);
    ctx.fpr[12] = float_at(rt, source);
    ctx.fpr[13] = float_at(rt, source + 4u);
    ctx.fpr[14] = float_at(rt, source + 8u);
    gt::tail_call(ctx, 0x08B50D78u, {self, self + 4u, self + 8u, self + 0xCu});
}
// Writes the screen size (480x272) to the non-null outputs.
void func_08B55110(Runtime &rt, AllegrexContext &ctx) {
    const u32 width = ctx.gpr[4];
    const u32 height = ctx.gpr[5];
    if (width != 0u) put(rt, width, 0x1E0u);
    if (height != 0u) put(rt, height, 0x110u);
    ctx.gpr[2] = 0x110u;
}
// Clears a flag byte of record a0 (40 bytes each).
void func_08B5718C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4] * 40u + 0x08D6CE0Cu;
    ctx.gpr[2] = 0x08D6CE0Cu;
    ctx.gpr[3] = ctx.gpr[4] << 5;
    rt.memory().store8(record - 0xE12u, 0u);
}
// Packs an 8888 colour into 5551.
void func_08B57E7C(Runtime &, AllegrexContext &ctx) {
    const u32 colour = ctx.gpr[4];
    const u32 red = (colour >> 3) & 0x1Fu;
    const u32 green = (colour >> 11) & 0x1Fu;
    const u32 blue = (colour >> 19) & 0x1Fu;
    const u32 alpha = (colour >> 31) & 1u;
    const u32 high = blue | (alpha << 5);
    ctx.gpr[3] = high;
    ctx.gpr[2] = red | (green << 5) | (high << 10);
}
// Virtual call on the object in a1, if any.
void func_08B8E65C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x18u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object, object});
}
// Virtual call on the object in a1, if any.
void func_08BB9044(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x8u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object, object});
}
// Virtual call on the object in a1, if any.
void func_08BBA65C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x8u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object, object});
}
// Virtual call on the object in a1, if any.
void func_08BBA67C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x8u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object, object});
}
// Virtual call on the object in a1, if any.
void func_08BDAEBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x8u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object, object});
}
// Virtual call on the object in a1, if any.
void func_08C3D6C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x18u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object, object});
}
// Virtual call on the object in a1, if any.
void func_08C3D878(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x18u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object, object});
}
// Virtual call on the object in a1, if any.
void func_08C3D9C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x18u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object, object});
}
// Sets the bits a1 in the state of the virtual base.
void func_08C55788(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 base = self + word(rt, word(rt, self) - 0xCu);
    const u32 state = word(rt, base + 0xCu) | ctx.gpr[5];
    ctx.gpr[2] = self;
    ctx.gpr[3] = state;
    put(rt, base + 0xCu, state);
}
// Installs the vtables of a stream and its virtual base from the VTT.
void func_08C55DD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 table = ctx.gpr[5];
    const u32 vtable = word(rt, table);
    const u32 base_vtable = word(rt, table + 4u);
    const u32 offset = word(rt, vtable - 0xCu);
    put(rt, self, vtable);
    const u32 base = self + offset;
    put(rt, self + 4u, 0u);
    ctx.gpr[2] = base;
    ctx.gpr[3] = vtable;
    put(rt, base, base_vtable);
}
// Calls on unless the reference count before the data is negative.
void func_08C75580(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 data = word(rt, self);
    ctx.gpr[2] = data;
    const u32 references = word(rt, data - 4u);
    ctx.gpr[3] = references;
    if (static_cast<s32>(references) < 0) return;
    gt::tail_call(ctx, 0x08C75524u, {self});
}
// Scales the two strides by a1 and tail calls.
void func_08864718(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 first = word(rt, self + 0x6Cu);
    const u32 third = word(rt, self + 0x7Cu);
    const u32 fourth = word(rt, self + 0x80u);
    const u32 second = word(rt, self + 0x70u);
    gt::tail_call(ctx, 0x08863D8Cu, {self, index, first * index, second, index * third, fourth});
}
// Forwards to the object held by the owner at a0+0xC, or returns 0.
void func_08881FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[5] = owner;
    ctx.gpr[2] = 0u;
    const u32 object = word(rt, owner + 0x4Cu);
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    if (object == 0u) return;
    gt::tail_call(ctx, 0x0889DD6Cu, {object, owner});
}
// Virtual call on the member object, if any.
void func_088987BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x40u);
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x28u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object});
}
// Virtual call on the member object, if any.
void func_088987E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x40u);
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x2Cu);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object});
}
// Copies an RGB triple from a0+0x64 into a1 with alpha 0.
void func_0889D30C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const std::uint8_t red = rt.memory().load8(self + 0x64u);
    ctx.gpr[2] = out;
    rt.memory().store8(out, red);
    const std::uint8_t green = rt.memory().load8(self + 0x65u);
    ctx.gpr[3] = green;
    rt.memory().store8(out + 1u, green);
    const std::uint8_t blue = rt.memory().load8(self + 0x66u);
    rt.memory().store8(out + 3u, 0u);
    rt.memory().store8(out + 2u, blue);
}
// Virtual call on the member object, if any.
void func_088A95A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x18u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object});
}
// Flips the flag of entry a1 (1 - value).
void func_088CB3F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5] * 4u + 0x08CDD20Cu;
    const u32 old = word(rt, slot);
    const u32 flipped = 1u - old;
    ctx.gpr[2] = flipped;
    ctx.gpr[3] = old;
    put(rt, slot, flipped);
}
// Stores a2 and a3, then forwards to the object at a0+0x640.
void func_088D9F88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    const u32 object = word(rt, self + 0x640u);
    ctx.gpr[2] = object;
    put(rt, self + 0x80u, third);
    put(rt, self + 0x84u, fourth);
    ctx.gpr[4] = object;
    if (object == 0u) return;
    gt::tail_call(ctx, 0x088E642Cu, {object, ctx.gpr[5], third, fourth});
}
// Toggles the byte at a0+1 while the word at a0+0xC is zero.
void func_08909818(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 busy = word(rt, self + 0xCu);
    ctx.gpr[2] = busy;
    if (busy != 0u) return;
    const u32 value = (rt.memory().load8(self + 1u) ^ 1u) != 0u ? 1u : 0u;
    ctx.gpr[2] = value;
    rt.memory().store8(self + 1u, static_cast<std::uint8_t>(value));
}
// Virtual call on the member object, if any.
void func_0891C67C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x1FCu);
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x38u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object});
}
// 1 for the values 0x14 and 0x16.
void func_0892FBBC(Runtime &, AllegrexContext &ctx) {
    const u32 value = ctx.gpr[4];
    const u32 found = (value == 0x14u || value == 0x16u) ? 1u : 0u;
    ctx.gpr[2] = found;
    ctx.gpr[3] = found;
}
// True when the 64-bit field at a0+0xE8 is all ones.
void func_08933844(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 low = word(rt, self + 0xE8u);
    ctx.gpr[3] = low;
    u32 all_ones = 0u;
    if (low == 0xFFFFFFFFu) all_ones = ~word(rt, self + 0xECu) < 1u ? 1u : 0u;
    ctx.gpr[5] = all_ones;
    ctx.gpr[2] = all_ones;
}
// func_08933844 with other constants:
void func_08933868(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 low = word(rt, self + 0xF8u);
    ctx.gpr[3] = low;
    u32 all_ones = 0u;
    if (low == 0xFFFFFFFFu) all_ones = ~word(rt, self + 0xFCu) < 1u ? 1u : 0u;
    ctx.gpr[5] = all_ones;
    ctx.gpr[2] = all_ones;
}
// Virtual call on the member object, if any.
void func_08ABFA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x58u);
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0x8u);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object});
}
// Virtual call on the member object, if any.
void func_08ABFA3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x58u);
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0xCu);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object});
}
// Aligns the start a1 up to a2 and resets the used size.
void func_08AD8F54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 start = ctx.gpr[5];
    const u32 alignment = ctx.gpr[6];
    const u32 rounded = start + alignment - 1u;
    const u32 mask = 0u - alignment;
    ctx.gpr[2] = rounded;
    ctx.gpr[3] = mask;
    if (static_cast<s32>(alignment) > 0) start = rounded & mask;
    put(rt, self + 8u, alignment);
    put(rt, self, start);
    put(rt, self + 4u, 0u);
}
// Calls on with a zero inserted as the second argument.
void func_08ADADA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0u), ctx.gpr[31]);
    call(rt, ctx, 0x08ADADC8u, {self, 0u, second, third});
}
// 64-bit field +0x28 of record a0 (56 bytes each).
void func_08AE9ED8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, 0x08D40A3Cu);
    const u32 record = ctx.gpr[4] * 56u + table;
    ctx.gpr[5] = record;
    ctx.gpr[2] = word(rt, record + 0x28u);
    ctx.gpr[3] = word(rt, record + 0x2Cu);
}
// Empty loop counting to the owner word at +0x298 (signed).
void func_08AF1500(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 4u);
    const u32 count = word(rt, owner + 0x298u);
    ctx.gpr[3] = count;
    ctx.gpr[2] = static_cast<s32>(count) > 0 ? count + 1u : 0u;
}
// Stores four floats into globals.
void func_08AF7F10(Runtime &rt, AllegrexContext &ctx) {
    put_float(rt, 0x08CE0A1Cu, ctx.fpr[12]);
    put_float(rt, 0x08D47270u, ctx.fpr[13]);
    put_float(rt, 0x08D4726Cu, ctx.fpr[14]);
    put_float(rt, 0x08CE0A18u, ctx.fpr[15]);
}
// Empty loop counting to the halfword at a0+0x1E.
void func_08AF9298(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = rt.memory().load16(ctx.gpr[4] + 0x1Eu);
    ctx.gpr[4] = count;
    if (count == 0u) {
        ctx.gpr[3] = 0u;
        return;
    }
    // Delay slot: the counter goes one past the last value compared.
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = count + 1u;
}
// Maps the mode in a1: 0x10 gives 4, 0x100 gives 5, others 1.
void func_08B093A4(Runtime &, AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[5];
    u32 kind = 4u;
    if (mode != 0x10u) kind = (mode ^ 0x100u) != 0u ? 1u : 5u;
    ctx.gpr[4] = mode ^ 0x100u;
    ctx.gpr[2] = kind;
    ctx.gpr[3] = kind;
}
// Forwards to the object at a0+4 when a1 is set.
void func_08B0B7B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    if (flag == 0u) return;
    const u32 object = word(rt, self + 4u);
    ctx.gpr[2] = object;
    if (object == 0u) return;
    ctx.gpr[4] = object;
    gt::tail_call(ctx, 0x08B0B748u, {object, flag});
}
// func_08B0B7B8 with other constants:
void func_08B0B84C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    if (flag == 0u) return;
    const u32 object = word(rt, self + 4u);
    ctx.gpr[2] = object;
    if (object == 0u) return;
    ctx.gpr[4] = object;
    gt::tail_call(ctx, 0x08B0B7DCu, {object, flag});
}
// Virtual call on the member object, if any.
void func_08B22D68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const u32 method = word(rt, vtable + 0xCu);
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {object});
}
// Resets the state fields; the field at +0x14 becomes 1.
void func_08B24A3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = word(rt, self + 0x10u);
    ctx.gpr[3] = 1u;
    put(rt, self + 0x14u, 1u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
}
// Divides a pair by the pair at a2.
void func_08B4AC78(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 in = ctx.gpr[5];
    const u32 divisor = ctx.gpr[6];
    float below = float_at(rt, divisor);
    float above = float_at(rt, in);
    put_float(rt, out, above / below);
    above = float_at(rt, in + 4u);
    below = float_at(rt, divisor + 4u);
    put_float(rt, out + 4u, above / below);
}
// Size of the global block in units of 8 KiB, shifted up.
void func_08B59AEC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0u), ctx.gpr[31]);
    const u32 count = call(rt, ctx, 0x08B59F44u, {0x08D6DE70u});
    ctx.gpr[2] = count << 13;
}
// Swaps the two links of every node of the ring.
void func_08B5C054(Runtime &rt, AllegrexContext &ctx) {
    const u32 head = ctx.gpr[4];
    u32 node = head;
    u32 next = 0u;
    u32 previous = 0u;
    do {
        next = word(rt, node);
        previous = word(rt, node + 4u);
        put(rt, node + 4u, next);
        put(rt, node, previous);
        node = next;
    } while (head != next);
    ctx.gpr[5] = node;
    ctx.gpr[2] = next;
    ctx.gpr[3] = previous;
}
// Destructor: leaves the base's tables and destroys the base.
void func_08BE7370(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x38u, 0x08CC800Cu);
    put(rt, self, 0x08CC7E40u);
    ctx.gpr[3] = 0x08CC800Cu;
    gt::tail_call(ctx, 0x08A101F8u, {self, 0x08CC7E40u});
}
// Destructor: leaves the base's tables and destroys the base.
void func_08BE750C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x38u, 0x08CCA54Cu);
    put(rt, self, 0x08CCA380u);
    ctx.gpr[3] = 0x08CCA54Cu;
    gt::tail_call(ctx, 0x08A101F8u, {self, 0x08CCA380u});
}
// Destructor: leaves the base's tables and destroys the base.
void func_08C45CE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0xD4u, 0x08CBF428u);
    put(rt, self, 0x08CD78F8u);
    ctx.gpr[3] = 0x08CBF428u;
    gt::tail_call(ctx, 0x08AFB12Cu, {self, 0x08CD78F8u});
}

// Thunk: adjusts this by -0x38.
void func_08BE7368(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BE7370u, {ctx.gpr[4] - 0x38u});
}
// Thunk: adjusts this by -0x38.
void func_08BE7504(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BE750Cu, {ctx.gpr[4] - 0x38u});
}
// Thunk: adjusts this by -0xD4.
void func_08C45CD8(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08C45CE0u, {ctx.gpr[4] - 0xD4u});
}
// Clears the bits a1 in the state of the virtual base.
void func_08C557A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mask = ~ctx.gpr[5];
    const u32 base = self + word(rt, word(rt, self) - 0xCu);
    const u32 state = word(rt, base + 0xCu) & mask;
    ctx.gpr[2] = self;
    ctx.gpr[3] = state;
    put(rt, base + 0xCu, state);
}
// func_08C557A8 with other constants:
void func_08C70054(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mask = ~ctx.gpr[5];
    const u32 base = self + word(rt, word(rt, self) - 0xCu);
    const u32 state = word(rt, base + 0xCu) & mask;
    ctx.gpr[2] = self;
    ctx.gpr[3] = state;
    put(rt, base + 0xCu, state);
}
// Copy of the range a1..a2 into a0, with the one-byte case inline.
void func_08C74248(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 length = ctx.gpr[6] - first;
    ctx.gpr[3] = length;
    ctx.gpr[2] = 1u;
    if (length != 1u) {
        gt::tail_call(ctx, 0x08B79A88u, {out, first, length});
        return;
    }
    const std::uint8_t byte = rt.memory().load8(first);
    ctx.gpr[2] = byte;
    rt.memory().store8(out, byte);
}
// func_08C74248 with other constants:
void func_08C7426C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 length = ctx.gpr[6] - first;
    ctx.gpr[3] = length;
    ctx.gpr[2] = 1u;
    if (length != 1u) {
        gt::tail_call(ctx, 0x08B79A88u, {out, first, length});
        return;
    }
    const std::uint8_t byte = rt.memory().load8(first);
    ctx.gpr[2] = byte;
    rt.memory().store8(out, byte);
}
void func_08C74290(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 length = ctx.gpr[6] - first;
    ctx.gpr[3] = length;
    ctx.gpr[2] = 1u;
    if (length != 1u) {
        gt::tail_call(ctx, 0x08B79A88u, {out, first, length});
        return;
    }
    const std::uint8_t byte = rt.memory().load8(first);
    ctx.gpr[2] = byte;
    rt.memory().store8(out, byte);
}
void func_08C742B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 length = ctx.gpr[6] - first;
    ctx.gpr[3] = length;
    ctx.gpr[2] = 1u;
    if (length != 1u) {
        gt::tail_call(ctx, 0x08B79A88u, {out, first, length});
        return;
    }
    const std::uint8_t byte = rt.memory().load8(first);
    ctx.gpr[2] = byte;
    rt.memory().store8(out, byte);
}
// Copies a vector into the object at a0+0xC (+0x30).
void func_08870488(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 in = ctx.gpr[5];
    const u32 first = word(rt, self + 0xCu);
    put(rt, first + 0x30u, word(rt, in));
    const u32 y = word(rt, in + 4u);
    const u32 second = word(rt, self + 0xCu);
    put(rt, second + 0x34u, y);
    const u32 third = word(rt, self + 0xCu);
    put(rt, third + 0x38u, word(rt, in + 8u));
    ctx.gpr[2] = third;
    ctx.gpr[3] = second;
}
// Reads four floats of the object at a0+0xC (+0x30) into a1.
void func_088704F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 out = ctx.gpr[5];
    ctx.gpr[2] = object;
    put(rt, out, word(rt, object + 0x30u));
    put(rt, out + 4u, word(rt, object + 0x34u));
    put(rt, out + 8u, word(rt, object + 0x38u));
    put(rt, out + 0xCu, word(rt, object + 0x3Cu));
}

} // namespace shape_batch_35
} // namespace gt::game

#define SHAPE35(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_35::name, gt::ReturnKind::kind)

SHAPE35(0x08BE7370u, func_08BE7370, Word);
SHAPE35(0x08BE750Cu, func_08BE750C, Word);
SHAPE35(0x08C45CE0u, func_08C45CE0, Word);
SHAPE35(0x08AB8B9Cu, func_08AB8B9C, DoubleWord);
SHAPE35(0x08AB8BBCu, func_08AB8BBC, DoubleWord);
SHAPE35(0x08AB96A0u, func_08AB96A0, Word);
SHAPE35(0x08ABCE94u, func_08ABCE94, Word);
SHAPE35(0x08AE9F38u, func_08AE9F38, Word);
SHAPE35(0x08AF86BCu, func_08AF86BC, DoubleWord);
SHAPE35(0x08B0B1B8u, func_08B0B1B8, DoubleWord);
SHAPE35(0x08B207CCu, func_08B207CC, Word);
SHAPE35(0x08B207ECu, func_08B207EC, Word);
SHAPE35(0x08B47B5Cu, func_08B47B5C, Word);
SHAPE35(0x08B4A7CCu, func_08B4A7CC, Float);
SHAPE35(0x08B50BF8u, func_08B50BF8, Word);
SHAPE35(0x08B55110u, func_08B55110, Word);
SHAPE35(0x08B5718Cu, func_08B5718C, Word);
SHAPE35(0x08B57E7Cu, func_08B57E7C, DoubleWord);
SHAPE35(0x08B8E65Cu, func_08B8E65C, Word);
SHAPE35(0x08BB9044u, func_08BB9044, Word);
SHAPE35(0x08BBA65Cu, func_08BBA65C, Word);
SHAPE35(0x08BBA67Cu, func_08BBA67C, Word);
SHAPE35(0x08BDAEBCu, func_08BDAEBC, Word);
SHAPE35(0x08C3D6C0u, func_08C3D6C0, Word);
SHAPE35(0x08C3D878u, func_08C3D878, Word);
SHAPE35(0x08C3D9C8u, func_08C3D9C8, Word);
SHAPE35(0x08C55788u, func_08C55788, Word);
SHAPE35(0x08C55DD0u, func_08C55DD0, Word);
SHAPE35(0x08C75580u, func_08C75580, Word);
SHAPE35(0x08864718u, func_08864718, Word);
SHAPE35(0x08881FCCu, func_08881FCC, Word);
SHAPE35(0x088987BCu, func_088987BC, Word);
SHAPE35(0x088987E0u, func_088987E0, Word);
SHAPE35(0x0889D30Cu, func_0889D30C, Word);
SHAPE35(0x088A95A4u, func_088A95A4, Word);
SHAPE35(0x088CB3F0u, func_088CB3F0, DoubleWord);
SHAPE35(0x088D9F88u, func_088D9F88, Word);
SHAPE35(0x08909818u, func_08909818, Word);
SHAPE35(0x0891C67Cu, func_0891C67C, Word);
SHAPE35(0x0892FBBCu, func_0892FBBC, DoubleWord);
SHAPE35(0x08933844u, func_08933844, Word);
SHAPE35(0x08933868u, func_08933868, Word);
SHAPE35(0x08ABFA18u, func_08ABFA18, Word);
SHAPE35(0x08ABFA3Cu, func_08ABFA3C, Word);
SHAPE35(0x08AD8F54u, func_08AD8F54, DoubleWord);
SHAPE35(0x08ADADA4u, func_08ADADA4, Word);
SHAPE35(0x08AE9ED8u, func_08AE9ED8, DoubleWord);
SHAPE35(0x08AF1500u, func_08AF1500, DoubleWord);
SHAPE35(0x08AF7F10u, func_08AF7F10, Void);
SHAPE35(0x08AF9298u, func_08AF9298, DoubleWord);
SHAPE35(0x08B093A4u, func_08B093A4, DoubleWord);
SHAPE35(0x08B0B7B8u, func_08B0B7B8, Word);
SHAPE35(0x08B0B84Cu, func_08B0B84C, Word);
SHAPE35(0x08B22D68u, func_08B22D68, Word);
SHAPE35(0x08B24A3Cu, func_08B24A3C, DoubleWord);
SHAPE35(0x08B4AC78u, func_08B4AC78, Void);
SHAPE35(0x08B59AECu, func_08B59AEC, Word);
SHAPE35(0x08B5C054u, func_08B5C054, Word);
SHAPE35(0x08BE7368u, func_08BE7368, Word);
SHAPE35(0x08BE7504u, func_08BE7504, Word);
SHAPE35(0x08C45CD8u, func_08C45CD8, Word);
SHAPE35(0x08C557A8u, func_08C557A8, Word);
SHAPE35(0x08C70054u, func_08C70054, Word);
SHAPE35(0x08C74248u, func_08C74248, Word);
SHAPE35(0x08C7426Cu, func_08C7426C, Word);
SHAPE35(0x08C74290u, func_08C74290, Word);
SHAPE35(0x08C742B4u, func_08C742B4, Word);
SHAPE35(0x08870488u, func_08870488, Void);
SHAPE35(0x088704F4u, func_088704F4, Void);
