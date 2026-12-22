// shape_batch_33: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_33 {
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

// Stores a2 in the child object unless a1 is set.
void func_0886B0B0(Runtime &rt, AllegrexContext &ctx) {
    if (ctx.gpr[5] == 0u) {
        const u32 child = word(rt, ctx.gpr[4] + 0x4u);
        put(rt, child + 0x70u, ctx.gpr[6]);
        ctx.gpr[2] = child;
    }
}

// Sets bit 0 of the flags word.
void func_08881D10(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = (word(rt, owner + 0x16ECu) & ~1u) | (ctx.gpr[5] & 1u);
    put(rt, owner + 0x16ECu, flags);
    ctx.gpr[2] = flags;
    ctx.gpr[3] = owner;
}

// Forwards to a virtual method of the member object.
void func_08886EDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x18u);
    ctx.gpr[3] = table;
    ctx.gpr[25] = target;
    ctx.gpr[2] = target;
    gt::tail_call(ctx, target, {object});
}

// Forwards to a virtual method of the member object.
void func_08886EF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x1Cu);
    ctx.gpr[3] = table;
    ctx.gpr[25] = target;
    ctx.gpr[2] = target;
    gt::tail_call(ctx, target, {object});
}

// Forwards to a virtual method of the member object.
void func_08886F0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x20u);
    ctx.gpr[3] = table;
    ctx.gpr[25] = target;
    ctx.gpr[2] = target;
    gt::tail_call(ctx, target, {object});
}

// Forwards to a virtual method of the member object.
void func_08886F24(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x24u);
    ctx.gpr[3] = table;
    ctx.gpr[25] = target;
    ctx.gpr[2] = target;
    gt::tail_call(ctx, target, {object});
}

// Forwards to a virtual method of the member object.
void func_08886F3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x28u);
    ctx.gpr[3] = table;
    ctx.gpr[25] = target;
    ctx.gpr[2] = target;
    gt::tail_call(ctx, target, {object});
}

// Forwards to a virtual method of the member object.
void func_08886F5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x10u);
    ctx.gpr[3] = table;
    ctx.gpr[25] = target;
    ctx.gpr[2] = target;
    gt::tail_call(ctx, target, {object});
}

// Copies a pair into the target object.
void func_08894158(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = word(rt, ctx.gpr[4]);
    const u32 second = word(rt, ctx.gpr[5] + 0x4u);
    const u32 first = word(rt, ctx.gpr[5]);
    put(rt, target + 0x18u, second);
    put(rt, target + 0x14u, first);
    ctx.gpr[2] = second;
    ctx.gpr[3] = first;
}

// Copies a pair into the target object.
void func_08894188(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = word(rt, ctx.gpr[4]);
    const u32 second = word(rt, ctx.gpr[5] + 0x4u);
    const u32 first = word(rt, ctx.gpr[5]);
    put(rt, target + 0x20u, second);
    put(rt, target + 0x1Cu, first);
    ctx.gpr[2] = second;
    ctx.gpr[3] = first;
}

// Toggles a global flag.
void func_088C78C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = 1u - word(rt, 0x08CDD208u);
    put(rt, 0x08CDD208u, flag);
    ctx.gpr[2] = flag;
}

// Signed halfword of the record, 0 without one.
void func_088CE374(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(record + 0x28u))));
    ctx.gpr[2] = value;
    ctx.gpr[3] = record;
}

// Signed halfword of the record, 0 without one.
void func_088CE38C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(record + 0x2Au))));
    ctx.gpr[2] = value;
    ctx.gpr[3] = record;
}

// Signed halfword of the record, 0 without one.
void func_088CE3EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(record + 0x2Cu))));
    ctx.gpr[2] = value;
    ctx.gpr[3] = record;
}

// Word of the record, -1 without one.
void func_088CE49C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = record != 0u ? word(rt, record + 0x30u) : 0xFFFFFFFFu;
    ctx.gpr[3] = record;
}

// Word of the record, -1 without one.
void func_088CE52C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = record != 0u ? word(rt, record + 0x3Cu) : 0xFFFFFFFFu;
    ctx.gpr[3] = record;
}

// Address of the halfword list, 0 when it starts with -1.
void func_088E488C(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4]);
    const s32 head = static_cast<std::int16_t>(rt.memory().load16(base + 0x458u));
    ctx.gpr[2] = head == -1 ? 0u : base + 0x458u;
    ctx.gpr[3] = ~static_cast<u32>(head);
}

// Forwards to a virtual method of the member object.
void func_088EB1BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x538u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x8Cu);
    ctx.gpr[3] = table;
    ctx.gpr[25] = target;
    ctx.gpr[2] = target;
    gt::tail_call(ctx, target, {object, ctx.gpr[5] & 0xFFu});
}

// Forwards to a virtual method of the member object.
void func_088EB714(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x538u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0xE8u);
    ctx.gpr[3] = table;
    ctx.gpr[25] = target;
    ctx.gpr[2] = target;
    gt::tail_call(ctx, target, {object});
}

// Number of words between the two pointers.
void func_088FA074(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = word(rt, ctx.gpr[4]);
    const u32 begin = word(rt, vector + 0x4u);
    const u32 end = word(rt, vector + 0x8u);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    ctx.gpr[3] = vector;
}

// Stores the value and marks the object as changed.
void func_08917AD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    rt.memory().store8(word(rt, self + 0xCu) + 0x2106u, static_cast<std::uint8_t>(ctx.gpr[5]));
    const u32 target = word(rt, self + 0xCu);
    rt.memory().store8(target + 0x1FC5u, 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = target;
}

// Tests the two mode bits.
void func_0892966C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = (word(rt, owner + 0x2134u) & 0x18u) == 0x8u ? 1u : 0u;
    ctx.gpr[3] = owner;
}

// Tests the two mode bits.
void func_08929684(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = (word(rt, owner + 0x2134u) & 0x18u) == 0x10u ? 1u : 0u;
    ctx.gpr[3] = owner;
}

// Float of a table entry.
void func_0894E720(Runtime &rt, AllegrexContext &ctx) {
    ctx.fpr[0] = float_at(rt, 0x08CF2F0Cu + (ctx.gpr[4] << 2) + 0x8u);
}

// Reads a halfword, and optionally a byte into a1.
void func_089557E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x8u);
    if (ctx.gpr[5] != 0u) put(rt, ctx.gpr[5], rt.memory().load8(record + 0x74Bu));
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(record + 0x74Cu))));
    ctx.gpr[3] = record;
}

// Stores the value, at least 1.
void func_089CA70C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x120u, ctx.gpr[5]);
    if (static_cast<s32>(ctx.gpr[5]) <= 0) {
        ctx.gpr[2] = 1u;
        put(rt, self + 0x120u, 1u);
    }
}

// Product of two fields.
void func_089E4E8C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x154u) * word(rt, ctx.gpr[4] + 0x158u);
    ctx.gpr[3] = word(rt, ctx.gpr[4] + 0x158u);
}

// Sets two floats and clears flag bit 8.
void func_08A4D720(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = word(rt, self + 0x58u) & ~0x100u;
    put_float(rt, self + 0x28u, ctx.fpr[12]);
    put(rt, self + 0x58u, flags);
    put_float(rt, self + 0x2Cu, ctx.fpr[13]);
    ctx.gpr[2] = flags;
}

// Pushes a node on a global list head.
void func_08A5BB8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = ctx.gpr[4];
    const u32 next_head = ctx.gpr[5];
    const u32 old_head = word(rt, 0x08CDF7BCu);
    put(rt, node, old_head);
    put(rt, 0x08CDF7BCu, next_head);
    ctx.gpr[2] = old_head;
}

// Sets a field of the linked object, when there is one.
void func_08A70258(Runtime &rt, AllegrexContext &ctx) {
    const u32 linked = word(rt, ctx.gpr[4] + 0x14u);
    if (linked != 0u) put(rt, linked + 0x14u, ctx.gpr[5]);
    ctx.gpr[2] = linked;
}

// Decrements a counter of the shared object.
void func_08A8C0A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 shared = word(rt, ctx.gpr[4] + 0x60u);
    const u32 count = word(rt, shared + 0x8u) - 1u;
    put(rt, shared + 0x8u, count);
    ctx.gpr[2] = count;
    ctx.gpr[3] = shared;
}

// Forwards with a zero second argument and the others shifted up.
void func_08A90344(Runtime &, AllegrexContext &ctx) {
    const u32 third = ctx.gpr[6];
    ctx.gpr[2] = third;
    gt::tail_call(ctx, 0x08A90034u, {ctx.gpr[4], 0u, ctx.gpr[5], third, ctx.gpr[7]});
}

// Initialises the object and forwards with swapped arguments.
void func_08AA3010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, ctx.gpr[6]);
    ctx.gpr[2] = self;
    put(rt, self + 0x4u, 0u);
    gt::tail_call(ctx, 0x08AA2FE4u, {ctx.gpr[5], self});
}

// The value at a1, clamped to 26 (unsigned).
void func_08AAC958(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[5]);
    ctx.gpr[2] = value < 0x1Bu ? value : 0x1Au;
}

// Raises the stored maximum.
void func_08ABD12C(Runtime &rt, AllegrexContext &ctx) {
    const bool larger = static_cast<s32>(word(rt, ctx.gpr[4] + 0x1Cu)) < static_cast<s32>(ctx.gpr[5]);
    if (larger) put(rt, ctx.gpr[4] + 0x1Cu, ctx.gpr[5]);
    ctx.gpr[2] = larger ? 1u : 0u;
}

// Forwards to a virtual method of the member object.
void func_08AD3FBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x14u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x28u);
    ctx.gpr[2] = table;
    ctx.gpr[25] = target;
    gt::tail_call(ctx, target, {object});
}

// Forwards to a virtual method of the member object.
void func_08AD3FD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x14u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x2Cu);
    ctx.gpr[2] = table;
    ctx.gpr[25] = target;
    gt::tail_call(ctx, target, {object});
}

// Forwards to a virtual method of the member object.
void func_08AD3FE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x14u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x34u);
    ctx.gpr[2] = table;
    ctx.gpr[25] = target;
    gt::tail_call(ctx, target, {object});
}

// Sets the float and clears the four words after it.
void func_08AD733C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put_float(rt, self, ctx.fpr[12]);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
}

// Jumps to the float formatter with swapped arguments and a zero value.
void func_08AF2118(Runtime &, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    ctx.fpr[12] = 0.0f;
    ctx.gpr[2] = first;
    gt::tail_call(ctx, 0x08AF2978u, {ctx.gpr[5], first});
}

// Is the global state equal to 1.
void func_08AF7ED4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, 0x08D472B0u) == 1u ? 1u : 0u;
}

// Increments a global counter.
void func_08AF7FB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = word(rt, 0x08D47294u) + 1u;
    put(rt, 0x08D47294u, count);
    ctx.gpr[2] = count;
}

// Forwards a1 when a0 is set.
void func_08AFBD98(Runtime &, AllegrexContext &ctx) {
    if (ctx.gpr[4] != 0u) gt::tail_call(ctx, 0x08B52578u, {ctx.gpr[5]});
}

// Stores the squares of two floats.
void func_08B05618(Runtime &rt, AllegrexContext &ctx) {
    ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[12]);
    ctx.fpr[13] = psp_mul(ctx.fpr[13], ctx.fpr[13]);
    put_float(rt, ctx.gpr[4] + 0x44u, ctx.fpr[12]);
    put_float(rt, ctx.gpr[4] + 0x48u, ctx.fpr[13]);
}

// Copies a pair; returns the destination.
void func_08B0B0DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = word(rt, ctx.gpr[5] + 0x4u);
    const u32 first = word(rt, ctx.gpr[5]);
    put(rt, self + 0x4u, second);
    ctx.gpr[2] = self;
    ctx.gpr[3] = first;
    put(rt, self, first);
}

// Initialises a two-pointer record.
void func_08B1C934(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 start = ctx.gpr[5];
    put(rt, self + 0x4u, start);
    put(rt, self + 0xCu, 0u);
    put(rt, self, start);
    rt.memory().store8(self + 0x8u, 0u);
}

// Sets type 2 and its two values.
void func_08B1D508(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self, 2u);
    ctx.gpr[2] = 2u;
}

// Adds a float to the value at a0; returns a0.
void func_08B28F20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.fpr[0] = float_at(rt, self) + ctx.fpr[12];
    ctx.gpr[2] = self;
    put_float(rt, self, ctx.fpr[0]);
}

// Sets two values and clears the two after them.
void func_08B292B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x1Cu, ctx.gpr[7]);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x18u, ctx.gpr[6]);
    put(rt, self + 0x20u, 0u);
}

// -1 when the global is set, else 0.
void func_08B2B420(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = word(rt, 0x08D68CF4u);
    ctx.gpr[2] = flag != 0u ? 0xFFFFFFFFu : 0u;
    ctx.gpr[3] = flag;
}

// Sum of three floats.
void func_08B4A7B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 values = ctx.gpr[4];
    ctx.fpr[0] = float_at(rt, values) + float_at(rt, values + 0x4u) + float_at(rt, values + 0x8u);
}

// Clears two globals.
void func_08B52DC8(Runtime &rt, AllegrexContext &ctx) {
    put(rt, 0x08D695BCu, 0u);
    put(rt, 0x08D695C0u, 0u);
}

// Scales an integer to float and forwards it.
void func_08B55558(Runtime &rt, AllegrexContext &ctx) {
    const float value = static_cast<float>(static_cast<s32>(ctx.gpr[4]));
    ctx.fpr[0] = float_at(rt, 0x08CB61ACu);
    ctx.fpr[12] = psp_mul(value, ctx.fpr[0]);
    gt::tail_call(ctx, 0x08B554D4u, {});
}

// Sets a field of the virtual base; returns this.
void func_08C55634(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 table = word(rt, self);
    const u32 offset = word(rt, table - 0xCu);
    ctx.gpr[2] = self;
    ctx.gpr[3] = offset;
    put(rt, self + offset + 0x4u, ctx.gpr[5]);
}

// Copies a pair out of the object.
void func_08C59EE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = word(rt, ctx.gpr[4] + 0x8u);
    const u32 out = ctx.gpr[5];
    ctx.gpr[2] = word(rt, source + 0x8u);
    put(rt, out, ctx.gpr[2]);
    ctx.gpr[3] = word(rt, source + 0xCu);
    put(rt, out + 0x4u, ctx.gpr[3]);
}

// Constructs a boolean value object.
void func_08C5D200(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[6] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB9E0u);
    put(rt, self + 0x4u, value);
    ctx.gpr[2] = 0x08CDB9E0u;
}

// Constructs a boolean value object.
void func_08C5D7F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB900u);
    put(rt, self + 0x4u, value);
    ctx.gpr[2] = 0x08CDB900u;
}

// Sets the vtable pointer.
void func_08C74370(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[4], 0x08D774A4u);
    ctx.gpr[2] = 0x08D774A4u;
}

// Sets the vtable pointer.
void func_08C74384(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[4], 0x08D774A4u);
    ctx.gpr[2] = 0x08D774A4u;
}

} // namespace shape_batch_33
} // namespace gt::game

#define SHAPE33(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_33::name, gt::ReturnKind::kind)

SHAPE33(0x0886B0B0u, func_0886B0B0, Void);
SHAPE33(0x08881D10u, func_08881D10, Word);
SHAPE33(0x08886EDCu, func_08886EDC, Word);
SHAPE33(0x08886EF4u, func_08886EF4, Word);
SHAPE33(0x08886F0Cu, func_08886F0C, Word);
SHAPE33(0x08886F24u, func_08886F24, Word);
SHAPE33(0x08886F3Cu, func_08886F3C, Word);
SHAPE33(0x08886F5Cu, func_08886F5C, Word);
SHAPE33(0x08894158u, func_08894158, Word);
SHAPE33(0x08894188u, func_08894188, Word);
SHAPE33(0x088C78C0u, func_088C78C0, Word);
SHAPE33(0x088CE374u, func_088CE374, Word);
SHAPE33(0x088CE38Cu, func_088CE38C, Word);
SHAPE33(0x088CE3ECu, func_088CE3EC, Word);
SHAPE33(0x088CE49Cu, func_088CE49C, Word);
SHAPE33(0x088CE52Cu, func_088CE52C, Word);
SHAPE33(0x088E488Cu, func_088E488C, Word);
SHAPE33(0x088EB1BCu, func_088EB1BC, Word);
SHAPE33(0x088EB714u, func_088EB714, Word);
SHAPE33(0x088FA074u, func_088FA074, Word);
SHAPE33(0x08917AD8u, func_08917AD8, Word);
SHAPE33(0x0892966Cu, func_0892966C, Word);
SHAPE33(0x08929684u, func_08929684, Word);
SHAPE33(0x0894E720u, func_0894E720, Float);
SHAPE33(0x089557E4u, func_089557E4, Word);
SHAPE33(0x089CA70Cu, func_089CA70C, Void);
SHAPE33(0x089E4E8Cu, func_089E4E8C, Word);
SHAPE33(0x08A4D720u, func_08A4D720, Void);
SHAPE33(0x08A5BB8Cu, func_08A5BB8C, Word);
SHAPE33(0x08A70258u, func_08A70258, Word);
SHAPE33(0x08A8C0A0u, func_08A8C0A0, Word);
SHAPE33(0x08A90344u, func_08A90344, Word);
SHAPE33(0x08AA3010u, func_08AA3010, Word);
SHAPE33(0x08AAC958u, func_08AAC958, Word);
SHAPE33(0x08ABD12Cu, func_08ABD12C, Word);
SHAPE33(0x08AD3FBCu, func_08AD3FBC, Word);
SHAPE33(0x08AD3FD0u, func_08AD3FD0, Word);
SHAPE33(0x08AD3FE4u, func_08AD3FE4, Word);
SHAPE33(0x08AD733Cu, func_08AD733C, Void);
SHAPE33(0x08AF2118u, func_08AF2118, Word);
SHAPE33(0x08AF7ED4u, func_08AF7ED4, Word);
SHAPE33(0x08AF7FB8u, func_08AF7FB8, Word);
SHAPE33(0x08AFBD98u, func_08AFBD98, Word);
SHAPE33(0x08B05618u, func_08B05618, Void);
SHAPE33(0x08B0B0DCu, func_08B0B0DC, Word);
SHAPE33(0x08B1C934u, func_08B1C934, Void);
SHAPE33(0x08B1D508u, func_08B1D508, Word);
SHAPE33(0x08B28F20u, func_08B28F20, Word);
SHAPE33(0x08B292B0u, func_08B292B0, Void);
SHAPE33(0x08B2B420u, func_08B2B420, Word);
SHAPE33(0x08B4A7B4u, func_08B4A7B4, Float);
SHAPE33(0x08B52DC8u, func_08B52DC8, Void);
SHAPE33(0x08B55558u, func_08B55558, Word);
SHAPE33(0x08C55634u, func_08C55634, Word);
SHAPE33(0x08C59EE4u, func_08C59EE4, Void);
SHAPE33(0x08C5D200u, func_08C5D200, Word);
SHAPE33(0x08C5D7F8u, func_08C5D7F8, Word);
SHAPE33(0x08C74370u, func_08C74370, Word);
SHAPE33(0x08C74384u, func_08C74384, Word);
