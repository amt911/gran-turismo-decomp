// shape_batch_3: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_3 {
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

// The Allegrex trunc.w.s: toward zero, NaN and out of range give 0x7FFFFFFF.
s32 truncate(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
} // namespace

// Signed field as a 64-bit result.
void func_08A85614(Runtime &rt, AllegrexContext &ctx) {
    const s32 value = static_cast<s32>(word(rt, ctx.gpr[4] + 0x14u));
    ctx.gpr[2] = static_cast<u32>(value);
    ctx.gpr[3] = static_cast<u32>(value >> 31);
}

// Unsigned word field as a 64-bit result.
void func_08A8563C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = value;
    ctx.gpr[3] = 0u;
}

// Float field truncated to an integer (the integer bits stay in f0).
void func_08A87894(Runtime &rt, AllegrexContext &ctx) {
    const s32 value = truncate(float_at(rt, ctx.gpr[4] + 0x14u));
    ctx.fpr[0] = std::bit_cast<float>(value);
    ctx.gpr[2] = static_cast<u32>(value);
}

// Signed field as a 64-bit result.
void func_08A95BF4(Runtime &rt, AllegrexContext &ctx) {
    const s32 value = static_cast<std::int8_t>(rt.memory().load8(ctx.gpr[4] + 0x14u));
    ctx.gpr[2] = static_cast<u32>(value);
    ctx.gpr[3] = static_cast<u32>(value >> 31);
}

// Byte field, zero-extended to 64 bits.
void func_08A95C1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = rt.memory().load8(ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = value;
    ctx.gpr[3] = 0u;
}

// Integer field converted to float.
void func_08A95C2C(Runtime &rt, AllegrexContext &ctx) {
    const s32 value = static_cast<std::int8_t>(rt.memory().load8(ctx.gpr[4] + 0x14u));
    ctx.fpr[0] = static_cast<float>(value);
}

// Integer field converted to float.
void func_08A97524(Runtime &rt, AllegrexContext &ctx) {
    const s32 value = rt.memory().load8(ctx.gpr[4] + 0x14u);
    ctx.fpr[0] = static_cast<float>(value);
}
// func_08A97524 with other constants:
void func_08AB14F4(Runtime &rt, AllegrexContext &ctx) {
    const s32 value = rt.memory().load8(ctx.gpr[4] + 0x14u);
    ctx.fpr[0] = static_cast<float>(value);
}

// Integer field converted to float.
void func_08AAFD70(Runtime &rt, AllegrexContext &ctx) {
    const s32 value = rt.memory().load16(ctx.gpr[4] + 0x14u);
    ctx.fpr[0] = static_cast<float>(value);
}

// Copies the word at +8 to +4 and returns 0.
void func_08A9E8D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = word(rt, self + 0x8u);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = value;
    put(rt, self + 0x4u, value);
}
// func_08A9E8D8 with other constants:
void func_08B36348(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = word(rt, self + 0x8u);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = value;
    put(rt, self + 0x4u, value);
}

// Virtual call through slot +0x38 with a zero float argument.
void func_08ABA630(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x38u);
    ctx.gpr[2] = vtable;
    ctx.fpr[12] = 0.0f;
    gt::tail_call(ctx, method, {});
}

// Clears the flag byte at +0x14 and continues with the member at +4.
void func_08ABD01C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = word(rt, self + 0x4u);
    ctx.gpr[2] = self;
    rt.memory().store8(self + 0x14u, 0u);
    gt::tail_call(ctx, 0x08B1B99Cu, {member});
}

// Stores the float argument at +0x2598 of a1, if a1 is not null.
void func_08AC4784(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = ctx.gpr[5];
    if (target != 0u) put_float(rt, target + 0x2598u, ctx.fpr[12]);
}
// func_08AC4784 with other constants:
void func_08AC6E68(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = ctx.gpr[5];
    if (target != 0u) put_float(rt, target + 0x550u, ctx.fpr[12]);
}

// Rounds the size up to 16 and passes it on with alignment 16.
void func_08AC8634(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 size = (ctx.gpr[4] + 0xFu) & ~0xFu;
    gt::tail_call(ctx, 0x08B2B4D8u, {0x10u, size});
}

// Forwards to the handler with the member of a1 and a2.
void func_08AC9148(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[5] + 0x4u);
    gt::tail_call(ctx, 0x08AD5990u, {member + 0x8u, ctx.gpr[6]});
}

// Sets the flag byte of the object a1 refers to.
void func_08AC9528(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = object;
    rt.memory().store8(object + 0x34u, 1u);
}

// Virtual call through slot +0x54 with the word at a1+4.
void func_08AD0038(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x54u);
    const u32 argument = word(rt, ctx.gpr[5] + 0x4u);
    ctx.gpr[2] = vtable;
    gt::tail_call(ctx, method, {ctx.gpr[4], argument});
}

// Stores the float at +0x30 when a1 is null, then continues with the member at +0x28.
void func_08AD5F64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    if (ctx.gpr[5] == 0u) put_float(rt, self + 0x30u, ctx.fpr[12]);
    gt::tail_call(ctx, 0x08ABC034u, {word(rt, self + 0x28u)});
}
// func_08AD5F64 with other constants:
void func_08AD6180(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    if (ctx.gpr[5] == 0u) put_float(rt, self + 0x30u, ctx.fpr[12]);
    gt::tail_call(ctx, 0x08ABB788u, {word(rt, self + 0x24u)});
}

// Product of the floats at +0xC and +0x30.
void func_08AD5F74(Runtime &rt, AllegrexContext &ctx) {
    const float factor = float_at(rt, ctx.gpr[4] + 0x30u);
    const float value = float_at(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = psp_mul(value, factor);
}
// func_08AD5F74 with other constants:
void func_088CF0C8(Runtime &rt, AllegrexContext &ctx) {
    const float factor = float_at(rt, ctx.gpr[4] + 0x120u);
    const float value = float_at(rt, ctx.gpr[4] + 0x11Cu);
    ctx.fpr[0] = psp_mul(value, factor);
}
// func_08AD5F74 with other constants:
void func_08AD5F84(Runtime &rt, AllegrexContext &ctx) {
    const float factor = float_at(rt, ctx.gpr[4] + 0x30u);
    const float value = float_at(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = psp_mul(value, factor);
}
void func_08AD6190(Runtime &rt, AllegrexContext &ctx) {
    const float factor = float_at(rt, ctx.gpr[4] + 0x30u);
    const float value = float_at(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = psp_mul(value, factor);
}
void func_08AD61A0(Runtime &rt, AllegrexContext &ctx) {
    const float factor = float_at(rt, ctx.gpr[4] + 0x30u);
    const float value = float_at(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = psp_mul(value, factor);
}

// Byte of the array at +0x48.
void func_08AE3084(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = word(rt, ctx.gpr[4] + 0x48u) + ctx.gpr[5];
    ctx.gpr[3] = entry;
    ctx.gpr[2] = rt.memory().load8(entry);
}

// Writes 2 at a1+4 and returns -1.
void func_08B10608(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[5] + 0x4u, 2u);
    ctx.gpr[2] = 0xFFFFFFFFu;
}
// func_08B10608 with other constants:
void func_08B10618(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[5] + 0x4u, 2u);
    ctx.gpr[2] = 0xFFFFFFFFu;
}
void func_08B10628(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[5] + 0x4u, 2u);
    ctx.gpr[2] = 0xFFFFFFFFu;
}
void func_08B1064C(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[5] + 0x4u, 2u);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

// Raises a global flag and runs the common path.
void func_08B1AB54(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 1u;
    rt.memory().store8(0x08D68A2Cu, 1u);
    gt::tail_call(ctx, 0x08B1AB08u, {});
}

// Forwards a1 with a constant name.
void func_08B219A0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x08B7C830u, {ctx.gpr[5], 0x08CB53C4u});
}

// Copies a global word into the object and continues.
void func_08B495C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, 0x08D6959Cu);
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = value;
    put(rt, ctx.gpr[4], value);
    gt::tail_call(ctx, 0x08B4956Cu, {});
}
// func_08B495C8 with other constants:
void func_08B495D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, 0x08D6959Cu);
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = value;
    put(rt, ctx.gpr[4], value);
    gt::tail_call(ctx, 0x08B4956Cu, {});
}

// f12 * f15 - f13 * f14.
void func_08B513A0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float left = psp_mul(ctx.fpr[12], ctx.fpr[15]);
    const float right = psp_mul(ctx.fpr[13], ctx.fpr[14]);
    ctx.fpr[12] = left;
    ctx.fpr[0] = left - right;
}

// Clears the first two words and continues with size 0x200.
void func_08B54F34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x4u, 0u);
    put(rt, self, 0u);
    gt::tail_call(ctx, 0x08B54E98u, {self, 0x200u});
}
// func_08B54F34 with other constants:
void func_08B54F44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x4u, 0u);
    put(rt, self, 0u);
    gt::tail_call(ctx, 0x08B54E98u, {self, 0x200u});
}

// Runs the helper on the graphics state with 1.
void func_08B5A2E8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x08C7A898u, {0x08D6CE00u, 0x1u});
}
// func_08B5A2E8 with other constants:
void func_08B52DA0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x08B54E98u, {0x08D695C8u, 0x200u});
}

// Fills two output words and returns 3.
void func_08B6466C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 3u;
    put(rt, ctx.gpr[8], ctx.gpr[6]);
    put(rt, ctx.gpr[11], ctx.gpr[9]);
}
// func_08B6466C with other constants:
void func_08B64688(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 3u;
    put(rt, ctx.gpr[8], ctx.gpr[6]);
    put(rt, ctx.gpr[11], ctx.gpr[9]);
}

// Clears two words and returns the object.
void func_08B8ED64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = self;
    put(rt, self, 0u);
    put(rt, self + 0x4u, 0u);
}
// func_08B8ED64 with other constants:
void func_08B8ED74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = self;
    put(rt, self, 0u);
    put(rt, self + 0x4u, 0u);
}

// Entry a1 of the array at +0xC.
void func_08B97488(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + (ctx.gpr[5] << 2) + 0xCu);
}
// func_08B97488 with other constants:
void func_08B9773C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + (ctx.gpr[5] << 2) + 0xCu);
}
void func_08B994E4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + (ctx.gpr[5] << 2) + 0xCu);
}
void func_08BA3BC8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + (ctx.gpr[5] << 2) + 0xCu);
}
void func_08BA615C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + (ctx.gpr[5] << 2) + 0xCu);
}

// Adjusts `this` by -4 and stores a1 at +8 (the jump target is the next two instructions).
void func_08BBA554(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x8u, ctx.gpr[5]);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BBA54C(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BBA554u, {ctx.gpr[4] - 0x4u});
}

// Calls the function pointer at +0x10 with the word at +0xC.
void func_08BE3BC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 method = word(rt, self + 0x10u);
    const u32 argument = word(rt, self + 0xCu);
    ctx.gpr[2] = self;
    gt::tail_call(ctx, method, {argument});
}
// func_08BE3BC0 with other constants:
void func_08C3DB14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 method = word(rt, self + 0x10u);
    const u32 argument = word(rt, self + 0xCu);
    ctx.gpr[2] = self;
    gt::tail_call(ctx, method, {argument});
}

// Difference of the floats at +0x9C and +0x90.
void func_08C0456C(Runtime &rt, AllegrexContext &ctx) {
    const float low = float_at(rt, ctx.gpr[4] + 0x90u);
    const float high = float_at(rt, ctx.gpr[4] + 0x9Cu);
    ctx.fpr[0] = high - low;
}

// Resets the index to -1 and stores the float argument.
void func_08C10228(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0xFFFFFFFFu;
    put(rt, ctx.gpr[4] + 0x30u, 0xFFFFFFFFu);
    put_float(rt, ctx.gpr[4] + 0x20u, ctx.fpr[12]);
}

// Replaces the upper 24 bits of the word at +4.
void func_08C1F624(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = (word(rt, self + 0x4u) & 0xFFu) | (ctx.gpr[5] << 8);
    ctx.gpr[2] = value;
    put(rt, self + 0x4u, value);
}

// Copies the word at +8 into the object a1 refers to.
void func_08C1F678(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = word(rt, ctx.gpr[5] + 0x3Cu);
    const u32 value = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = value;
    ctx.gpr[3] = target;
    put(rt, target + 0x1Cu, value);
}

// Forwards a1 with the word at +8.
void func_08C1F7D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = value;
    gt::tail_call(ctx, 0x08A615D4u, {ctx.gpr[5], value});
}
// func_08C1F7D8 with other constants:
void func_08C2187C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = value;
    gt::tail_call(ctx, 0x08A61DD4u, {ctx.gpr[5], value});
}
void func_08C233C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = value;
    gt::tail_call(ctx, 0x08A62D08u, {ctx.gpr[5], value});
}

// Returns `this` adjusted by -0x28 (the jump target is the next two instructions).
void func_08C44560(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    ctx.gpr[2] = ctx.gpr[4];
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08C44558(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08C44560u, {ctx.gpr[4] - 0x28u});
}

// The same as 08C458F0.
void func_08C45B58(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08C458F0u, {});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08C45B50(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x08C45B58u, {ctx.gpr[4] - 0xD4u});
}

// Copies one word and returns the destination.
void func_08C73F3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = word(rt, ctx.gpr[5]);
    ctx.gpr[2] = self;
    ctx.gpr[3] = value;
    put(rt, self, value);
}

// Forwards the members at +0x5C and +8 and the address of +0xC.
void func_08872470(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = word(rt, self + 0x8u);
    const u32 first = word(rt, self + 0x5Cu);
    gt::tail_call(ctx, 0x088723F4u, {first, second, self + 0xCu});
}

// 4 when the byte at +0xC is zero, else 1.
void func_08886FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = rt.memory().load8(ctx.gpr[4] + 0xCu);
    ctx.gpr[5] = flag;
    ctx.gpr[3] = 4u;
    ctx.gpr[2] = flag == 0u ? 4u : 1u;
}

// Copies one global float to its neighbour.
void func_088AB3BC(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_at(rt, 0x08CDD110u);
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[3] = 0x08CE0000u;
    ctx.fpr[0] = value;
    put_float(rt, 0x08CDD10Cu, value);
}
// func_088AB3BC with other constants:
void func_088AB3D0(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_at(rt, 0x08CE301Cu);
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[3] = 0x08CE0000u;
    ctx.fpr[0] = value;
    put_float(rt, 0x08CDD10Cu, value);
}

// Clears entry a1 of the array at +8.
void func_088AF310(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = base;
    put(rt, (ctx.gpr[5] << 2) + base, 0u);
}

// Forwards the member at +4, a1 and the object.
void func_088B21A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = word(rt, self + 0x4u);
    ctx.gpr[2] = self;
    gt::tail_call(ctx, 0x088B1F60u, {member, self, ctx.gpr[5]});
}

// Sets a global pointer and returns it.
void func_088C8940(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CBF518u;
    ctx.gpr[3] = 0x08CE0000u;
    put(rt, 0x08CE3BB8u, 0x08CBF518u);
}
// func_088C8940 with other constants:
void func_088CA654(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CBF518u;
    ctx.gpr[3] = 0x08CE0000u;
    put(rt, 0x08CE6DF8u, 0x08CBF518u);
}
void func_088CC95C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CBF518u;
    ctx.gpr[3] = 0x08CF0000u;
    put(rt, 0x08CE9BA0u, 0x08CBF518u);
}
void func_08916A10(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CBF518u;
    ctx.gpr[3] = 0x08CF0000u;
    put(rt, 0x08CF2110u, 0x08CBF518u);
}
void func_08B19894(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CBFF88u;
    ctx.gpr[3] = 0x08D70000u;
    put(rt, 0x08D68930u, 0x08CBFF88u);
}
void func_08B1F118(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CD9460u;
    ctx.gpr[3] = 0x08D70000u;
    put(rt, 0x08D68B38u, 0x08CD9460u);
}
void func_08B20678(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CD94D0u;
    ctx.gpr[3] = 0x08D70000u;
    put(rt, 0x08D68B48u, 0x08CD94D0u);
}

// Stores a1 at +0xC0 and calls slot +0x10 with the address of +0xBC.
void func_088EF8FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 vtable = word(rt, self);
    put(rt, self + 0xC0u, ctx.gpr[5]);
    const u32 method = word(rt, vtable + 0x10u);
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {self, self + 0xBCu});
}

// Virtual call through slot +0x3C.
void func_088FBAEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x3Cu);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
// func_088FBAEC with other constants:
void func_08C58A0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x20u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08C58CA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x20u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08C5A364(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x8u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08C5A58C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x8u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08C5A5A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x8u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08C5AA20(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x10u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08C72C70(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0xCu);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08C72DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x18u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08C72DE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x20u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08C72E20(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x30u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
// func_088FBAEC with other constants:
void func_08965544(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x118u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08B47E20(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x7Cu);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08B867C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x120u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08B974B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x20u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08B974F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x20u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08B9953C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x20u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08BA3BA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x20u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}
void func_08BA60EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x20u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {});
}

// Byte +0x1FC4 of the object in entry a1 of the array at +8.
void func_08917A68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, (ctx.gpr[5] << 2) + ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = object;
    ctx.gpr[2] = rt.memory().load8(object + 0x1FC4u);
}
// func_08917A68 with other constants:
void func_08917A7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, (ctx.gpr[5] << 2) + ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = object;
    ctx.gpr[2] = rt.memory().load8(object + 0x1FCEu);
}
void func_08917E1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, (ctx.gpr[5] << 2) + ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = object;
    ctx.gpr[2] = rt.memory().load8(object + 0x2105u);
}

// Forwards a0 with a constant table and the counts 4 and 2.
void func_0895F0C8(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x0895EEF8u, {ctx.gpr[4], 0x08CDE700u, 0x4u, 0x2u});
}
// func_0895F0C8 with other constants:
void func_0895F0DC(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x0895EEF8u, {ctx.gpr[4], 0x08CDE700u, 0x4u, 0x2u});
}

// Virtual call through slot +0x1AC.
void func_089674BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x1ACu);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = method;
    gt::tail_call(ctx, method, {});
}

// Stores the float argument in the child at +0xD0, if there is one.
void func_0896758C(Runtime &rt, AllegrexContext &ctx) {
    const u32 child = word(rt, ctx.gpr[4] + 0xD0u);
    ctx.gpr[2] = child;
    if (child != 0u) put_float(rt, child + 0x20u, ctx.fpr[12]);
}

// Moves a1 and a2 two places up and passes zeros in their place.
void func_0896AD44(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x0896A35Cu, {ctx.gpr[4], 0u, 0u, ctx.gpr[5], ctx.gpr[6]});
}

// Sets flag bit 8 and clears bit 9 at +0x60.
void func_089BA588(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x60u) | 0x100u) & ~0x200u;
    ctx.gpr[2] = flags;
    put(rt, self + 0x60u, flags);
}

// f12 * (f12 * (f14 * f12)) + f13.
void func_089D6A14(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const float x = ctx.fpr[12];
    ctx.fpr[14] = psp_mul(x, psp_mul(ctx.fpr[14], x));
    ctx.fpr[0] = psp_mul(x, ctx.fpr[14]) + ctx.fpr[13];
}

// Stores f12 / 60 at +0x25C.
void func_089EDBE8(Runtime &rt, AllegrexContext &ctx) {
    const float frames = 60.0f;
    ctx.fpr[0] = frames;
    ctx.fpr[12] = ctx.fpr[12] / frames;
    put_float(rt, ctx.gpr[4] + 0x25Cu, ctx.fpr[12]);
}

// Virtual call through slot +0x1B0 with a zero argument.
void func_08A06EAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x1B0u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {ctx.gpr[4], 0u});
}
// func_08A06EAC with other constants:
void func_08BB1758(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 method = word(rt, vtable + 0x20u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {ctx.gpr[4], 0u});
}

// Calls the helper with a constant object and function.
void func_08A26E28(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x08A26DB0u, {0x08CF64FCu, 0x08B0DAB8u});
}
// func_08A26E28 with other constants:
void func_08A26EB0(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x08A26DB0u, {0x08CF64FCu, 0x08B0D9B0u});
}
void func_08A26EC4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x08A26DB0u, {0x08CF64FCu, 0x08B0DA08u});
}

// Whether either of the words at +0x18 and +0x1C is non-zero.
void func_08A5D8F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 high = word(rt, ctx.gpr[4] + 0x1Cu);
    const u32 low = word(rt, ctx.gpr[4] + 0x18u);
    ctx.gpr[3] = high;
    ctx.gpr[2] = (low | high) != 0u ? 1u : 0u;
}
// func_08A5D8F4 with other constants:
void func_08A82C44(Runtime &rt, AllegrexContext &ctx) {
    const u32 high = word(rt, ctx.gpr[4] + 0x1Cu);
    const u32 low = word(rt, ctx.gpr[4] + 0x18u);
    ctx.gpr[3] = high;
    ctx.gpr[2] = (low | high) != 0u ? 1u : 0u;
}

// Sets the vtable and continues with size 8.
void func_08A619C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
// func_08A619C8 with other constants:
void func_08A64D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A64E20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A65314(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A6561C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A656E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A659F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A65AB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A65B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A65C48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A65D10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A65DD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A65EA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A660B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A661A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A6629C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A66364(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A66414(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A664DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A667B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A66864(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A6692C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A677A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A67884(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x10u});
}
void func_08A67978(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A67A58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x10u});
}
void func_08A67B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A67C14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A67E58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x10u});
}
void func_08A67F20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A68014(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A680C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A681B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A682AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A68374(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A68424(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A68518(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A685E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A686C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x10u});
}
void func_08A687A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x10u});
}
void func_08A68894(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A68988(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}
void func_08A68A50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A68B18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08A68BE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
void func_08C1F610(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3638u;
    put(rt, self, 0x08CD3638u);
    gt::tail_call(ctx, 0x08A5BB84u, {self, 0x8u});
}

// Forwards a2 as the fourth argument with a constant object.
void func_08A80F14(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x08A7858Cu, {ctx.gpr[4], 0x08CF6FA8u, 0x2u, ctx.gpr[6]});
}

} // namespace shape_batch_3
} // namespace gt::game

#define SHAPE3(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_3::name, gt::ReturnKind::kind)

SHAPE3(0x08C45B58u, func_08C45B58, Word);
SHAPE3(0x08A85614u, func_08A85614, DoubleWord);
SHAPE3(0x08A8563Cu, func_08A8563C, DoubleWord);
SHAPE3(0x08A87894u, func_08A87894, Word);
SHAPE3(0x08A95BF4u, func_08A95BF4, DoubleWord);
SHAPE3(0x08A95C1Cu, func_08A95C1C, DoubleWord);
SHAPE3(0x08A95C2Cu, func_08A95C2C, Float);
SHAPE3(0x08A97524u, func_08A97524, Float);
SHAPE3(0x08AB14F4u, func_08AB14F4, Float);
SHAPE3(0x08AAFD70u, func_08AAFD70, Float);
SHAPE3(0x08A9E8D8u, func_08A9E8D8, Word);
SHAPE3(0x08B36348u, func_08B36348, Word);
SHAPE3(0x08ABA630u, func_08ABA630, Word);
SHAPE3(0x08ABD01Cu, func_08ABD01C, Word);
SHAPE3(0x08AC4784u, func_08AC4784, Void);
SHAPE3(0x08AC6E68u, func_08AC6E68, Void);
SHAPE3(0x08AC8634u, func_08AC8634, Word);
SHAPE3(0x08AC9148u, func_08AC9148, Word);
SHAPE3(0x08AC9528u, func_08AC9528, Word);
SHAPE3(0x08AD0038u, func_08AD0038, Word);
SHAPE3(0x08AD5F64u, func_08AD5F64, Word);
SHAPE3(0x08AD6180u, func_08AD6180, Word);
SHAPE3(0x08AD5F74u, func_08AD5F74, Float);
SHAPE3(0x088CF0C8u, func_088CF0C8, Float);
SHAPE3(0x08AD5F84u, func_08AD5F84, Float);
SHAPE3(0x08AD6190u, func_08AD6190, Float);
SHAPE3(0x08AD61A0u, func_08AD61A0, Float);
SHAPE3(0x08AE3084u, func_08AE3084, Word);
SHAPE3(0x08B10608u, func_08B10608, Word);
SHAPE3(0x08B10618u, func_08B10618, Word);
SHAPE3(0x08B10628u, func_08B10628, Word);
SHAPE3(0x08B1064Cu, func_08B1064C, Word);
SHAPE3(0x08B1AB54u, func_08B1AB54, Word);
SHAPE3(0x08B219A0u, func_08B219A0, Word);
SHAPE3(0x08B495C8u, func_08B495C8, Word);
SHAPE3(0x08B495D8u, func_08B495D8, Word);
SHAPE3(0x08B513A0u, func_08B513A0, Float);
SHAPE3(0x08B54F34u, func_08B54F34, Word);
SHAPE3(0x08B54F44u, func_08B54F44, Word);
SHAPE3(0x08B5A2E8u, func_08B5A2E8, Word);
SHAPE3(0x08B52DA0u, func_08B52DA0, Word);
SHAPE3(0x08B6466Cu, func_08B6466C, Word);
SHAPE3(0x08B64688u, func_08B64688, Word);
SHAPE3(0x08B8ED64u, func_08B8ED64, Word);
SHAPE3(0x08B8ED74u, func_08B8ED74, Word);
SHAPE3(0x08B97488u, func_08B97488, Word);
SHAPE3(0x08B9773Cu, func_08B9773C, Word);
SHAPE3(0x08B994E4u, func_08B994E4, Word);
SHAPE3(0x08BA3BC8u, func_08BA3BC8, Word);
SHAPE3(0x08BA615Cu, func_08BA615C, Word);
SHAPE3(0x08BBA554u, func_08BBA554, Void);
SHAPE3(0x08BBA54Cu, func_08BBA54C, Void);
SHAPE3(0x08BE3BC0u, func_08BE3BC0, Word);
SHAPE3(0x08C3DB14u, func_08C3DB14, Word);
SHAPE3(0x08C0456Cu, func_08C0456C, Float);
SHAPE3(0x08C10228u, func_08C10228, Word);
SHAPE3(0x08C1F624u, func_08C1F624, Word);
SHAPE3(0x08C1F678u, func_08C1F678, Word);
SHAPE3(0x08C1F7D8u, func_08C1F7D8, Word);
SHAPE3(0x08C2187Cu, func_08C2187C, Word);
SHAPE3(0x08C233C0u, func_08C233C0, Word);
SHAPE3(0x08C44560u, func_08C44560, Word);
SHAPE3(0x08C44558u, func_08C44558, Word);
SHAPE3(0x08C45B50u, func_08C45B50, Word);
SHAPE3(0x08C73F3Cu, func_08C73F3C, Word);
SHAPE3(0x08872470u, func_08872470, Word);
SHAPE3(0x08886FCCu, func_08886FCC, Word);
SHAPE3(0x088AB3BCu, func_088AB3BC, Void);
SHAPE3(0x088AB3D0u, func_088AB3D0, Void);
SHAPE3(0x088AF310u, func_088AF310, Word);
SHAPE3(0x088B21A0u, func_088B21A0, Word);
SHAPE3(0x088C8940u, func_088C8940, Word);
SHAPE3(0x088CA654u, func_088CA654, Word);
SHAPE3(0x088CC95Cu, func_088CC95C, Word);
SHAPE3(0x08916A10u, func_08916A10, Word);
SHAPE3(0x08B19894u, func_08B19894, Word);
SHAPE3(0x08B1F118u, func_08B1F118, Word);
SHAPE3(0x08B20678u, func_08B20678, Word);
SHAPE3(0x088EF8FCu, func_088EF8FC, Word);
SHAPE3(0x088FBAECu, func_088FBAEC, Word);
SHAPE3(0x08C58A0Cu, func_08C58A0C, Word);
SHAPE3(0x08C58CA4u, func_08C58CA4, Word);
SHAPE3(0x08C5A364u, func_08C5A364, Word);
SHAPE3(0x08C5A58Cu, func_08C5A58C, Word);
SHAPE3(0x08C5A5A0u, func_08C5A5A0, Word);
SHAPE3(0x08C5AA20u, func_08C5AA20, Word);
SHAPE3(0x08C72C70u, func_08C72C70, Word);
SHAPE3(0x08C72DB0u, func_08C72DB0, Word);
SHAPE3(0x08C72DE4u, func_08C72DE4, Word);
SHAPE3(0x08C72E20u, func_08C72E20, Word);
SHAPE3(0x08965544u, func_08965544, Word);
SHAPE3(0x08B47E20u, func_08B47E20, Word);
SHAPE3(0x08B867C8u, func_08B867C8, Word);
SHAPE3(0x08B974B0u, func_08B974B0, Word);
SHAPE3(0x08B974F4u, func_08B974F4, Word);
SHAPE3(0x08B9953Cu, func_08B9953C, Word);
SHAPE3(0x08BA3BA4u, func_08BA3BA4, Word);
SHAPE3(0x08BA60ECu, func_08BA60EC, Word);
SHAPE3(0x08917A68u, func_08917A68, Word);
SHAPE3(0x08917A7Cu, func_08917A7C, Word);
SHAPE3(0x08917E1Cu, func_08917E1C, Word);
SHAPE3(0x0895F0C8u, func_0895F0C8, Word);
SHAPE3(0x0895F0DCu, func_0895F0DC, Word);
SHAPE3(0x089674BCu, func_089674BC, Word);
SHAPE3(0x0896758Cu, func_0896758C, Word);
SHAPE3(0x0896AD44u, func_0896AD44, Word);
SHAPE3(0x089BA588u, func_089BA588, Word);
SHAPE3(0x089D6A14u, func_089D6A14, Float);
SHAPE3(0x089EDBE8u, func_089EDBE8, Void);
SHAPE3(0x08A06EACu, func_08A06EAC, Word);
SHAPE3(0x08BB1758u, func_08BB1758, Word);
SHAPE3(0x08A26E28u, func_08A26E28, Word);
SHAPE3(0x08A26EB0u, func_08A26EB0, Word);
SHAPE3(0x08A26EC4u, func_08A26EC4, Word);
SHAPE3(0x08A5D8F4u, func_08A5D8F4, Word);
SHAPE3(0x08A82C44u, func_08A82C44, Word);
SHAPE3(0x08A619C8u, func_08A619C8, Word);
SHAPE3(0x08A64D2Cu, func_08A64D2C, Word);
SHAPE3(0x08A64E20u, func_08A64E20, Word);
SHAPE3(0x08A65314u, func_08A65314, Word);
SHAPE3(0x08A6561Cu, func_08A6561C, Word);
SHAPE3(0x08A656E4u, func_08A656E4, Word);
SHAPE3(0x08A659F0u, func_08A659F0, Word);
SHAPE3(0x08A65AB8u, func_08A65AB8, Word);
SHAPE3(0x08A65B80u, func_08A65B80, Word);
SHAPE3(0x08A65C48u, func_08A65C48, Word);
SHAPE3(0x08A65D10u, func_08A65D10, Word);
SHAPE3(0x08A65DD8u, func_08A65DD8, Word);
SHAPE3(0x08A65EA0u, func_08A65EA0, Word);
SHAPE3(0x08A660B4u, func_08A660B4, Word);
SHAPE3(0x08A661A8u, func_08A661A8, Word);
SHAPE3(0x08A6629Cu, func_08A6629C, Word);
SHAPE3(0x08A66364u, func_08A66364, Word);
SHAPE3(0x08A66414u, func_08A66414, Word);
SHAPE3(0x08A664DCu, func_08A664DC, Word);
SHAPE3(0x08A667B4u, func_08A667B4, Word);
SHAPE3(0x08A66864u, func_08A66864, Word);
SHAPE3(0x08A6692Cu, func_08A6692C, Word);
SHAPE3(0x08A677A4u, func_08A677A4, Word);
SHAPE3(0x08A67884u, func_08A67884, Word);
SHAPE3(0x08A67978u, func_08A67978, Word);
SHAPE3(0x08A67A58u, func_08A67A58, Word);
SHAPE3(0x08A67B20u, func_08A67B20, Word);
SHAPE3(0x08A67C14u, func_08A67C14, Word);
SHAPE3(0x08A67E58u, func_08A67E58, Word);
SHAPE3(0x08A67F20u, func_08A67F20, Word);
SHAPE3(0x08A68014u, func_08A68014, Word);
SHAPE3(0x08A680C4u, func_08A680C4, Word);
SHAPE3(0x08A681B8u, func_08A681B8, Word);
SHAPE3(0x08A682ACu, func_08A682AC, Word);
SHAPE3(0x08A68374u, func_08A68374, Word);
SHAPE3(0x08A68424u, func_08A68424, Word);
SHAPE3(0x08A68518u, func_08A68518, Word);
SHAPE3(0x08A685E0u, func_08A685E0, Word);
SHAPE3(0x08A686C0u, func_08A686C0, Word);
SHAPE3(0x08A687A0u, func_08A687A0, Word);
SHAPE3(0x08A68894u, func_08A68894, Word);
SHAPE3(0x08A68988u, func_08A68988, Word);
SHAPE3(0x08A68A50u, func_08A68A50, Word);
SHAPE3(0x08A68B18u, func_08A68B18, Word);
SHAPE3(0x08A68BE0u, func_08A68BE0, Word);
SHAPE3(0x08C1F610u, func_08C1F610, Word);
SHAPE3(0x08A80F14u, func_08A80F14, Word);
