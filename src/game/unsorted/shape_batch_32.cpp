// shape_batch_32: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_32 {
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

// The word 12 bytes before the table the object at +0x14 points to.
void func_08B85420(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[3] = table;
    ctx.gpr[2] = word(rt, table - 0xCu);
}

// Swaps the field at +0x70, returning the old value.
void func_08C546D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 previous = word(rt, object + 0x70u);
    put(rt, object + 0x70u, value);
    ctx.gpr[2] = previous;
}

// Jumps to the function passed in a1.
void func_08C55554(Runtime &/*rt*/, AllegrexContext &ctx) {
    const u32 target = ctx.gpr[5];
    ctx.gpr[25] = target;
    gt::tail_call(ctx, target, {ctx.gpr[4], target});
}
// func_08C55554 with other constants:
void func_08C6FE68(Runtime &/*rt*/, AllegrexContext &ctx) {
    const u32 target = ctx.gpr[5];
    ctx.gpr[25] = target;
    gt::tail_call(ctx, target, {ctx.gpr[4], target});
}

// Reads a field of the object's owner (+8).
void func_08C58B00(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = owner;
    ctx.gpr[2] = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(owner + 0x11u)));
}

// Reads a field of the object's owner (+8).
void func_08C58B0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = owner;
    ctx.gpr[2] = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(owner + 0x12u)));
}

// Reads a field of the object's owner (+8).
void func_08C58B18(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = owner;
    ctx.gpr[2] = word(rt, owner + 0x2Cu);
}

// Reads a field of the object's owner (+8).
void func_08C58D98(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = owner;
    ctx.gpr[2] = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(owner + 0x11u)));
}

// Reads a field of the object's owner (+8).
void func_08C58DA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = owner;
    ctx.gpr[2] = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(owner + 0x12u)));
}

// Reads a field of the object's owner (+8).
void func_08C58DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = owner;
    ctx.gpr[2] = word(rt, owner + 0x2Cu);
}

// Reads a field of the object's owner (+8).
void func_08C595A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = owner;
    ctx.gpr[2] = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(owner + 0x24u)));
}

// Reads a field of the object's owner (+8).
void func_08C595B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = owner;
    ctx.gpr[2] = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(owner + 0x25u)));
}

// Stores a1 and returns it.
void func_08C7348C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = ctx.gpr[5];
    put(rt, ctx.gpr[4], value);
    ctx.gpr[2] = value;
}

// The top bit of the field at +8.
void func_08C73498(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x8u) >> 31;
}

// The constant 0x3FFFFFFC.
void func_08C734A4(Runtime &/*rt*/, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x3FFFFFFCu;
}

// The first word plus a1.
void func_08C734F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = base + ctx.gpr[5];
}

// Forwards to 088D74DC with the object's field 0x5AC.
void func_0885E64C(Runtime &rt, AllegrexContext &ctx) {
    const u32 inner = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = inner;
    gt::tail_call(ctx, 0x088D74DCu, {word(rt, inner + 0x5ACu), ctx.gpr[5], ctx.gpr[6], ctx.gpr[7] & 0xFFu});
}

// Forwards to 0886B0D4 on the member at +0x4238 of the object's field 4.
void func_08869F9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x4u) + 0x4238u;
    gt::tail_call(ctx, 0x0886B0D4u, {member, ctx.gpr[5] & 0xFFu});
}

// The constant 60.0.
void func_08886E88(Runtime &/*rt*/, AllegrexContext &ctx) {
    ctx.gpr[1] = 0x42700000u;
    ctx.fpr[0] = std::bit_cast<float>(0x42700000u);
}

// Forwards to 08889F64 on the object's first word plus 8.
void func_0888A048(Runtime &rt, AllegrexContext &ctx) {
    const u32 inner = word(rt, ctx.gpr[4]);
    gt::tail_call(ctx, 0x08889F64u, {inner + 0x8u, ctx.gpr[5], inner});
}

// True when the byte at +0xB2 of the first word is zero.
void func_0889716C(Runtime &rt, AllegrexContext &ctx) {
    const u32 inner = word(rt, ctx.gpr[4]);
    ctx.gpr[3] = inner;
    const u32 value = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(inner + 0xB2u)));
    ctx.gpr[2] = value < 1u ? 1u : 0u;
}

// Sets the global flag.
void func_088C78A4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[3] = 1u;
    ctx.gpr[2] = 0x08CE0000u;
    put(rt, 0x08CDD208u, 1u);
}

// Forwards to 08B1BF1C on the member at +0x40.
void func_088F9528(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x8u);
    const u32 argument = word(rt, ctx.gpr[5] + 0x10u);
    gt::tail_call(ctx, 0x08B1BF1Cu, {member + 0x40u, argument});
}

// Forwards to 08927AC0 with the a1-th pointer at +8.
void func_08917A20(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = (ctx.gpr[5] << 2) + ctx.gpr[4];
    gt::tail_call(ctx, 0x08927AC0u, {word(rt, slot + 0x8u), slot});
}

// Byte a1 of the array at +0xC.
void func_0892C7A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 element = word(rt, ctx.gpr[4] + 0xCu) + ctx.gpr[5];
    ctx.gpr[3] = element;
    ctx.gpr[2] = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(element)));
}

// The byte at +0x15E, or -1 when it is zero.
void func_089335E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = rt.memory().load8(ctx.gpr[4] + 0x15Eu);
    ctx.gpr[3] = value;
    ctx.gpr[2] = value != 0u ? value : 0xFFFFFFFFu;
}

// Low bit of the byte at +0x74B of the owner.
void func_0895579C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = owner;
    ctx.gpr[2] = rt.memory().load8(owner + 0x74Bu) & 0x1u;
}

// Forwards to 0895601C with 1.0.
void func_08956088(Runtime &/*rt*/, AllegrexContext &ctx) {
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[12] = std::bit_cast<float>(0x3F800000u);
    gt::tail_call(ctx, 0x0895601Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Sets the flag at +0x18 and clears +0x14.
void func_089916D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    ctx.gpr[2] = 1u;
    rt.memory().store8(object + 0x18u, 1u);
    put(rt, object + 0x14u, 0u);
}

// Forwards to 089A3868 with 1 and two zero floats.
void func_089A3F44(Runtime &/*rt*/, AllegrexContext &ctx) {
    ctx.fpr[12] = 0.0f;
    ctx.fpr[13] = 0.0f;
    gt::tail_call(ctx, 0x089A3868u, {ctx.gpr[4], 1u});
}

// Increments the counter at +0x25C.
void func_089C4AFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = word(rt, object + 0x25Cu) + 1u;
    put(rt, object + 0x25Cu, count);
    ctx.gpr[2] = count;
}

// Address of the a1-th 8-byte entry at +0x1E8.
void func_089DFA7C(Runtime &/*rt*/, AllegrexContext &ctx) {
    ctx.gpr[2] = (ctx.gpr[5] << 3) + ctx.gpr[4] + 0x1E8u;
}

// Increments the counter at +0x20.
void func_089EC778(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = word(rt, object + 0x20u) + 1u;
    put(rt, object + 0x20u, count);
    ctx.gpr[2] = count;
}

// Decrements the counter at +0x20.
void func_089EC788(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = word(rt, object + 0x20u) - 1u;
    put(rt, object + 0x20u, count);
    ctx.gpr[2] = count;
}

// Copies the first word into a global.
void func_08A5BBB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4]);
    ctx.gpr[3] = value;
    ctx.gpr[2] = 0x08CE0000u;
    put(rt, 0x08CDF7BCu, value);
}

// Sum of the words at +4 and +8.
void func_08AD8F78(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = second;
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x4u) + second;
}

// The constant 8.0.
void func_08AF48BC(Runtime &/*rt*/, AllegrexContext &ctx) {
    ctx.gpr[1] = 0x41000000u;
    ctx.fpr[0] = std::bit_cast<float>(0x41000000u);
}

// Sets the type to 4 and the float at +8.
void func_08B1D558(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    ctx.gpr[2] = 4u;
    put_float(rt, object + 0x8u, ctx.fpr[12]);
    put(rt, object, 4u);
}

// Forwards to 08C4FD3C with an 8-byte element size and a callback.
void func_08B2A3C0(Runtime &/*rt*/, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08C4FD3Cu, {ctx.gpr[4], ctx.gpr[5] << 3, ctx.gpr[6], 0x08B2A2B0u});
}

// Forwards to 08B35840 with the size rounded up to 4 KiB.
void func_08B35D84(Runtime &/*rt*/, AllegrexContext &ctx) {
    const u32 size = (ctx.gpr[4] + 0xFFFu) & ~0xFFFu;
    gt::tail_call(ctx, 0x08B35840u, {0x1000u, size});
}

// Sets the word to -1 and returns 0.
void func_08B77AEC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[2] = 0u;
    put(rt, ctx.gpr[4], 0xFFFFFFFFu);
}

// The constant -1.0.
void func_08BAC038(Runtime &/*rt*/, AllegrexContext &ctx) {
    ctx.gpr[1] = 0xBF800000u;
    ctx.fpr[0] = std::bit_cast<float>(0xBF800000u);
}

// Returns its object.
void func_08C445A8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[4];
}

// The same as 08C45B60.
void func_08C45CC0(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08C45B60u, {});
}

// Adjusts this by -0xD4 and jumps to 08C445A8.
void func_08C445A0(Runtime &/*rt*/, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08C445A8u, {ctx.gpr[4] - 0xD4u});
}

// Adjusts this by -0x28 and jumps to 08C45CC0.
void func_08C45CB8(Runtime &/*rt*/, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08C45CC0u, {ctx.gpr[4] - 0x28u});
}

// True when bit 0 or 2 of the flags at +0x14 is set.
void func_08C54C10(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = (word(rt, ctx.gpr[4] + 0x14u) & 0x5u) != 0u ? 1u : 0u;
}

// Adds a1 to the field at +8.
void func_08C72DD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 value = word(rt, object + 0x8u) + ctx.gpr[5];
    put(rt, object + 0x8u, value);
    ctx.gpr[2] = value;
}

// Initialises three fields.
void func_08C72EAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    put(rt, object + 0x18u, ctx.gpr[6]);
    put(rt, object + 0x10u, ctx.gpr[5]);
    put(rt, object + 0x14u, ctx.gpr[5]);
}

// The object adjusted by the offset stored 12 bytes before its vtable.
void func_08C7357C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4]);
    ctx.gpr[3] = table;
    ctx.gpr[2] = table + word(rt, table - 0xCu);
}

// True when the word 12 bytes before the table is zero.
void func_08C7358C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4]);
    ctx.gpr[3] = table;
    ctx.gpr[2] = word(rt, table - 0xCu) < 1u ? 1u : 0u;
}

// Stores two floats in the inner object, reloading its pointer between.
void func_0885F2DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 first = word(rt, object);
    ctx.gpr[2] = first;
    put_float(rt, first + 0x4640u, ctx.fpr[12]);
    const u32 second = word(rt, object);
    ctx.gpr[3] = second;
    put_float(rt, second + 0x4644u, ctx.fpr[13]);
}

// Forwards to 0886B510 on the member at +0x4238 of the object's field 4.
void func_08869F74(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x4u) + 0x4238u;
    gt::tail_call(ctx, 0x0886B510u, {member, ctx.gpr[5], ctx.gpr[6] & 0xFFFFu, ctx.gpr[7] & 0xFFu});
}

// Sum of two floats of the inner object.
void func_0886B16C(Runtime &rt, AllegrexContext &ctx) {
    const u32 inner = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = inner;
    const float first = float_at(rt, inner + 0x174u);
    const float second = float_at(rt, inner + 0x15Cu);
    ctx.fpr[1] = first;
    ctx.fpr[0] = second + first;
}

// The float at +0x8450 of the inner object.
void func_088936E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 address = word(rt, ctx.gpr[4]) + 0x10000u;
    ctx.gpr[2] = address;
    ctx.gpr[3] = 0x10000u;
    ctx.fpr[0] = float_at(rt, address - 0x7BB0u);
}

// Stores a byte-swapped 1 at +0x9C.
void func_08896EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 inner = word(rt, ctx.gpr[4]);
    ctx.gpr[3] = inner;
    const u32 swapped = 0x00000100u; // wsbw swaps the bytes of each half-word
    ctx.gpr[2] = swapped;
    put(rt, inner + 0x9Cu, swapped);
}

// The byte of the table entry at a2.
void func_089161B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = ctx.gpr[6] + 0x08CF205Cu;
    ctx.gpr[6] = entry;
    ctx.gpr[2] = rt.memory().load8(entry + 0x8u);
}

// Virtual call on the member at +0x1FC.
void func_0891C64C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x1FCu);
    const u32 table = word(rt, member);
    ctx.gpr[2] = table;
    const u32 target = word(rt, table + 0x14u);
    ctx.gpr[25] = target;
    gt::tail_call(ctx, target, {member, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Virtual call on the member at +0x1FC.
void func_0891C660(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x1FCu);
    const u32 table = word(rt, member);
    ctx.gpr[2] = table;
    const u32 target = word(rt, table + 0x1Cu);
    ctx.gpr[25] = target;
    gt::tail_call(ctx, target, {member, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Signed byte a1 of the table at 0x08C8B25C.
void func_0893197C(Runtime &rt, AllegrexContext &ctx) {
    const u32 element = ctx.gpr[5] + 0x08C8B25Cu;
    ctx.gpr[5] = element;
    ctx.gpr[2] = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(element)));
}

// Initialises the two-word head and clears the other two.
void func_08960FFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    put(rt, object, ctx.gpr[5]);
    put(rt, object + 0x4u, ctx.gpr[6]);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x8u, 0u);
}

// True when a1 selects any of bits 4..7 at +0xE0.
void func_0896740C(Runtime &rt, AllegrexContext &ctx) {
    const u32 field = (word(rt, ctx.gpr[4] + 0xE0u) >> 4u) & 0xFu;
    ctx.gpr[2] = (field & ctx.gpr[5]) != 0u ? 1u : 0u;
}

// True when a1 selects any of bits 8..11 at +0xE0.
void func_0896745C(Runtime &rt, AllegrexContext &ctx) {
    const u32 field = (word(rt, ctx.gpr[4] + 0xE0u) >> 8u) & 0xFu;
    ctx.gpr[2] = (field & ctx.gpr[5]) != 0u ? 1u : 0u;
}

} // namespace shape_batch_32
} // namespace gt::game

#define SHAPE32(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_32::name, gt::ReturnKind::kind)

SHAPE32(0x08C445A8u, func_08C445A8, Word);
SHAPE32(0x08C45CC0u, func_08C45CC0, Word);
SHAPE32(0x08B85420u, func_08B85420, Word);
SHAPE32(0x08C546D0u, func_08C546D0, Word);
SHAPE32(0x08C55554u, func_08C55554, Word);
SHAPE32(0x08C6FE68u, func_08C6FE68, Word);
SHAPE32(0x08C58B00u, func_08C58B00, Word);
SHAPE32(0x08C58B0Cu, func_08C58B0C, Word);
SHAPE32(0x08C58B18u, func_08C58B18, Word);
SHAPE32(0x08C58D98u, func_08C58D98, Word);
SHAPE32(0x08C58DA4u, func_08C58DA4, Word);
SHAPE32(0x08C58DB0u, func_08C58DB0, Word);
SHAPE32(0x08C595A4u, func_08C595A4, Word);
SHAPE32(0x08C595B0u, func_08C595B0, Word);
SHAPE32(0x08C7348Cu, func_08C7348C, Word);
SHAPE32(0x08C73498u, func_08C73498, Word);
SHAPE32(0x08C734A4u, func_08C734A4, Word);
SHAPE32(0x08C734F0u, func_08C734F0, Word);
SHAPE32(0x0885E64Cu, func_0885E64C, Word);
SHAPE32(0x08869F9Cu, func_08869F9C, Word);
SHAPE32(0x08886E88u, func_08886E88, Float);
SHAPE32(0x0888A048u, func_0888A048, Word);
SHAPE32(0x0889716Cu, func_0889716C, Word);
SHAPE32(0x088C78A4u, func_088C78A4, Void);
SHAPE32(0x088F9528u, func_088F9528, Word);
SHAPE32(0x08917A20u, func_08917A20, Word);
SHAPE32(0x0892C7A8u, func_0892C7A8, Word);
SHAPE32(0x089335E0u, func_089335E0, Word);
SHAPE32(0x0895579Cu, func_0895579C, Word);
SHAPE32(0x08956088u, func_08956088, Word);
SHAPE32(0x089916D8u, func_089916D8, Word);
SHAPE32(0x089A3F44u, func_089A3F44, Word);
SHAPE32(0x089C4AFCu, func_089C4AFC, Word);
SHAPE32(0x089DFA7Cu, func_089DFA7C, Word);
SHAPE32(0x089EC778u, func_089EC778, Word);
SHAPE32(0x089EC788u, func_089EC788, Word);
SHAPE32(0x08A5BBB4u, func_08A5BBB4, Void);
SHAPE32(0x08AD8F78u, func_08AD8F78, Word);
SHAPE32(0x08AF48BCu, func_08AF48BC, Float);
SHAPE32(0x08B1D558u, func_08B1D558, Word);
SHAPE32(0x08B2A3C0u, func_08B2A3C0, Word);
SHAPE32(0x08B35D84u, func_08B35D84, Word);
SHAPE32(0x08B77AECu, func_08B77AEC, Word);
SHAPE32(0x08BAC038u, func_08BAC038, Float);
SHAPE32(0x08C445A0u, func_08C445A0, Word);
SHAPE32(0x08C45CB8u, func_08C45CB8, Word);
SHAPE32(0x08C54C10u, func_08C54C10, Word);
SHAPE32(0x08C72DD4u, func_08C72DD4, Word);
SHAPE32(0x08C72EACu, func_08C72EAC, Void);
SHAPE32(0x08C7357Cu, func_08C7357C, Word);
SHAPE32(0x08C7358Cu, func_08C7358C, Word);
SHAPE32(0x0885F2DCu, func_0885F2DC, Void);
SHAPE32(0x08869F74u, func_08869F74, Word);
SHAPE32(0x0886B16Cu, func_0886B16C, Float);
SHAPE32(0x088936E4u, func_088936E4, Float);
SHAPE32(0x08896EE8u, func_08896EE8, Word);
SHAPE32(0x089161B4u, func_089161B4, Word);
SHAPE32(0x0891C64Cu, func_0891C64C, Word);
SHAPE32(0x0891C660u, func_0891C660, Word);
SHAPE32(0x0893197Cu, func_0893197C, Word);
SHAPE32(0x08960FFCu, func_08960FFC, Void);
SHAPE32(0x0896740Cu, func_0896740C, Word);
SHAPE32(0x0896745Cu, func_0896745C, Word);
