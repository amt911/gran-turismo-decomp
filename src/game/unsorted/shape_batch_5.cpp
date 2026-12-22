// shape_batch_5: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_5 {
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

// The FPU's add: inf + -inf is the PSP's default NaN, not the host's.
[[maybe_unused]] float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}

// Virtual call on the second argument, with the two arguments swapped.
void func_088B19BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    const u32 other = ctx.gpr[4];
    const u32 vtable = word(rt, self);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = self;
    gt::tail_call(ctx, word(rt, vtable + 0x34u), {self, other});
}
// func_088B19BC with other constants:
void func_088B44F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    const u32 other = ctx.gpr[4];
    const u32 vtable = word(rt, self);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = self;
    gt::tail_call(ctx, word(rt, vtable + 0x38u), {self, other});
}

// Copies two floats of the object at +0x28 to the destination.
void func_088B4860(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = word(rt, ctx.gpr[4] + 0x28u);
    const u32 out = ctx.gpr[5];
    ctx.gpr[2] = source;
    ctx.fpr[0] = float_at(rt, source + 0x3Cu);
    put_float(rt, out, ctx.fpr[0]);
    ctx.fpr[1] = float_at(rt, source + 0x40u);
    put_float(rt, out + 0x4u, ctx.fpr[1]);
}

// Static object setup: writes its vtable and jumps to the registration.
void func_088C8954(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CC1730u;
    put(rt, 0x08CE3BC0u, 0x08CC1730u);
    gt::tail_call(ctx, 0x08AF20E8u, {0x08CE3BC0u});
}
// func_088C8954 with other constants:
void func_088CA668(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CC1730u;
    put(rt, 0x08CE6E00u, 0x08CC1730u);
    gt::tail_call(ctx, 0x08AF20E8u, {0x08CE6E00u});
}
void func_088CC970(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CC1730u;
    put(rt, 0x08CE9BB8u, 0x08CC1730u);
    gt::tail_call(ctx, 0x08AF20E8u, {0x08CE9BB8u});
}
void func_08916A24(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CC1730u;
    put(rt, 0x08CF2118u, 0x08CC1730u);
    gt::tail_call(ctx, 0x08AF20E8u, {0x08CF2118u});
}

// Signed byte +1 of the object at +4, or -1 without one.
void func_088CDF50(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    s32 value = -1;
    if (object != 0u) value = static_cast<std::int8_t>(rt.memory().load8(object + 0x1u));
    ctx.gpr[3] = object;
    ctx.gpr[2] = static_cast<u32>(value);
}
// func_088CDF50 with other constants:
void func_088CDFE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    s32 value = -2;
    if (object != 0u) value = static_cast<std::int8_t>(rt.memory().load8(object + 0x2u));
    ctx.gpr[3] = object;
    ctx.gpr[2] = static_cast<u32>(value);
}
void func_088CE1D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    s32 value = -161;
    if (object != 0u) value = static_cast<std::int8_t>(rt.memory().load8(object + 0xA1u));
    ctx.gpr[3] = object;
    ctx.gpr[2] = static_cast<u32>(value);
}

// Signed halfword +4 of the object at +4, or 0 without one.
void func_088CDFF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    s32 value = 0;
    if (object != 0u) value = static_cast<std::int16_t>(rt.memory().load16(object + 0x4u));
    ctx.gpr[3] = object;
    ctx.gpr[2] = static_cast<u32>(value);
}

// Float +0x9C of the object at +4, or 0 without one.
void func_088CE190(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    float value = 0.0f;
    if (object != 0u) value = float_at(rt, object + 0x9Cu);
    ctx.gpr[2] = object;
    ctx.fpr[0] = value;
}
// func_088CE190 with other constants:
void func_08967574(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xD0u);
    float value = 0.0f;
    if (object != 0u) value = float_at(rt, object + 0x20u);
    ctx.gpr[2] = object;
    ctx.fpr[0] = value;
}

// Whether both bits 0x18 of the flags are set.
void func_0892962C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[3] = object;
    ctx.gpr[2] = (word(rt, object + 0x2134u) & 0x18u) == 0x18u ? 1u : 0u;
}

// Address of a static object when the second argument is 0, else null.
void func_08929AA0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[5] != 0u ? 0u : 0x08CF28DCu;
}
// func_08929AA0 with other constants:
void func_08929AB8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[5] != 0u ? 0u : 0x08CF28DCu;
}

// Float of the table at +0x330, indexed by half the argument.
void func_08956740(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4] + 0xCu);
    const u32 slot = (static_cast<u32>(static_cast<s32>(ctx.gpr[5]) >> 1) << 2) + table;
    ctx.gpr[2] = table;
    ctx.gpr[5] = slot;
    ctx.fpr[0] = float_at(rt, slot + 0x330u);
}
// func_08956740 with other constants:
void func_08956E6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4] + 0xCu);
    const u32 slot = (static_cast<u32>(static_cast<s32>(ctx.gpr[5]) >> 1) << 2) + table;
    ctx.gpr[2] = table;
    ctx.gpr[5] = slot;
    ctx.fpr[0] = float_at(rt, slot + 0x318u);
}
void func_08956E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4] + 0xCu);
    const u32 slot = (static_cast<u32>(static_cast<s32>(ctx.gpr[5]) >> 1) << 2) + table;
    ctx.gpr[2] = table;
    ctx.gpr[5] = slot;
    ctx.fpr[0] = float_at(rt, slot + 0x328u);
}

// Clears +0x78 when flag 0x200 is set, then continues in the shared routine.
void func_089C1760(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = word(rt, self + 0x60u) & 0x200u;
    ctx.gpr[2] = flag;
    if (flag != 0u) put(rt, self + 0x78u, 0u);
    gt::tail_call(ctx, 0x08A105B8u, {self});
}

// Counts +0x25C down, never below 0.
void func_089C4B0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 next = static_cast<s32>(word(rt, self + 0x25Cu) - 1u);
    const u32 value = next > 0 ? static_cast<u32>(next) : 0u;
    ctx.gpr[3] = 0u;
    ctx.gpr[2] = value;
    put(rt, self + 0x25Cu, value);
}

// Polynomial term: x^3 * scale + offset.
void func_089D6F70(Runtime &rt, AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    float power = psp_mul(ctx.fpr[14], x);
    power = psp_mul(x, power);
    power = psp_mul(x, power);
    ctx.fpr[14] = power;
    ctx.fpr[0] = psp_add(psp_mul(x, power), ctx.fpr[13]);
}

// Stores sixty times the magnitude at +0x88.
void func_089F6624(Runtime &rt, AllegrexContext &ctx) {
    const float scaled = psp_mul(std::fabs(ctx.fpr[12]), 60.0f);
    ctx.fpr[0] = 60.0f;
    ctx.fpr[12] = scaled;
    put_float(rt, ctx.gpr[4] + 0x88u, scaled);
}

// Calls the shared routine with four factors of 1.
void func_08A12B28(Runtime &rt, AllegrexContext &ctx) {
    ctx.fpr[12] = 1.0f;
    ctx.fpr[13] = 1.0f;
    ctx.fpr[14] = 1.0f;
    ctx.fpr[15] = 1.0f;
    gt::tail_call(ctx, 0x08B5A838u, {});
}

// Constructor: vtable, then the base setup with sizes 12 and 4.
void func_08A5B898(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD2318u;
    put(rt, self, 0x08CD2318u);
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0xCu, 0x4u});
}
// func_08A5B898 with other constants:
void func_08C2149C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3680u;
    put(rt, self, 0x08CD3680u);
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x4u, 0x4u});
}
void func_08C21984(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3680u;
    put(rt, self, 0x08CD3680u);
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0x8u, 0x4u});
}
void func_08C219AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD3680u;
    put(rt, self, 0x08CD3680u);
    gt::tail_call(ctx, 0x08A5BC54u, {self, 0xCu, 0x4u});
}

// Address of an element of a counted array, or null when out of range.
void func_08A6AD64(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, ctx.gpr[4] + 0x1Cu);
    const u32 index = ctx.gpr[5];
    const bool inside = index < word(rt, data - 0xCu);
    ctx.gpr[3] = inside ? 1u : 0u;
    ctx.gpr[2] = inside ? data + index : 0u;
}
// func_08A6AD64 with other constants:
void func_08A6BFE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, ctx.gpr[4] + 0x14u);
    const u32 index = ctx.gpr[5];
    const bool inside = index < word(rt, data - 0xCu);
    ctx.gpr[3] = inside ? 1u : 0u;
    ctx.gpr[2] = inside ? data + index : 0u;
}

// Forwards the word at the third argument unless it is the object itself.
void func_08AA0D94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    if (self == source) return;
    gt::tail_call(ctx, 0x08A5BAD8u, {self, word(rt, source)});
}

// Stores two words and initialises the member at +8 from the object.
void func_08AB9688(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[6];
    ctx.gpr[2] = self;
    put(rt, self, ctx.gpr[5]);
    put(rt, self + 0x4u, second);
    gt::tail_call(ctx, 0x08C3C040u, {self + 0x8u, self});
}
// func_08AB9688 with other constants:
void func_08AB9A5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[6];
    ctx.gpr[2] = self;
    put(rt, self, ctx.gpr[5]);
    put(rt, self + 0x4u, second);
    gt::tail_call(ctx, 0x08C3C040u, {self + 0x8u, self});
}

// Virtual call: the float moves to the second float argument, the first is 0, the flag is cut to a byte.
void func_08ABA600(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = vtable;
    ctx.fpr[13] = ctx.fpr[12];
    ctx.fpr[12] = 0.0f;
    ctx.gpr[7] &= 0xFFu;
    gt::tail_call(ctx, word(rt, vtable + 0x34u), {});
}

// Virtual call: the float moves to the second float argument, the first is 0, the flag is cut to a byte.
void func_08ABA618(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = vtable;
    ctx.fpr[13] = ctx.fpr[12];
    ctx.fpr[12] = 0.0f;
    ctx.gpr[8] &= 0xFFu;
    gt::tail_call(ctx, word(rt, vtable + 0x30u), {});
}

// 16.16 fixed point at +0x40 as a float.
void func_08AC1770(Runtime &rt, AllegrexContext &ctx) {
    const s32 fixed = static_cast<s32>(word(rt, ctx.gpr[4] + 0x40u));
    ctx.fpr[1] = static_cast<float>(fixed);
    ctx.fpr[0] = psp_mul(ctx.fpr[1], std::bit_cast<float>(0x37800000u));
}

// Continues with the member at +0x14 only for a negative third argument.
void func_08AC2508(Runtime &rt, AllegrexContext &ctx) {
    if (static_cast<s32>(ctx.gpr[6]) >= 0) return;
    gt::tail_call(ctx, 0x08AC26BCu, {word(rt, ctx.gpr[4] + 0x14u)});
}

// Virtual call with a byte flag, a zero float and a zero fourth argument.
void func_08AC6C48(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = vtable;
    ctx.fpr[14] = 0.0f;
    ctx.gpr[6] &= 0xFFu;
    ctx.gpr[7] = 0u;
    gt::tail_call(ctx, word(rt, vtable + 0x2Cu), {});
}

// Fills the static pair (value, 0) and returns it.
void func_08AC8DB0(Runtime &rt, AllegrexContext &ctx) {
    put(rt, 0x08D00108u, ctx.gpr[4]);
    ctx.gpr[3] = 0x08D00108u;
    ctx.gpr[2] = 0x08D00108u;
    put(rt, 0x08D00108u + 0x4u, 0u);
}

// Rotates three arguments and jumps.
void func_08ACCDB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
    gt::tail_call(ctx, 0x08ACCD68u, {ctx.gpr[6], first, second});
}
// func_08ACCDB4 with other constants:
void func_08B323CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
    gt::tail_call(ctx, 0x08B32394u, {ctx.gpr[6], first, second});
}
void func_08B46868(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
    gt::tail_call(ctx, 0x08B46800u, {ctx.gpr[6], first, second});
}

// Clears two state bytes and releases the member at +0x28.
void func_08AD6068(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = self;
    const u32 member = word(rt, self + 0x28u);
    rt.memory().store8(self + 0x1Du, 0u);
    rt.memory().store8(self + 0x20u, 0u);
    gt::tail_call(ctx, 0x08ABBEF8u, {member, 0u});
}

// Capacity (+0x44) minus the used span (+0x48 - +0x40).
void func_08AE30A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 end = word(rt, self + 0x48u);
    const u32 begin = word(rt, self + 0x40u);
    const u32 capacity = word(rt, self + 0x44u);
    ctx.gpr[5] = begin;
    ctx.gpr[3] = end - begin;
    ctx.gpr[2] = capacity - (end - begin);
}

// Half of the product of +0x14 and the argument.
void func_08AF4918(Runtime &rt, AllegrexContext &ctx) {
    ctx.fpr[1] = 0.5f;
    ctx.fpr[0] = psp_mul(psp_mul(float_at(rt, ctx.gpr[4] + 0x14u), ctx.fpr[12]), 0.5f);
}

// Sets one global flag byte and clears the one before it.
void func_08B1C8D4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 1u;
    rt.memory().store8(0x08D68A91u, 1u);
    rt.memory().store8(0x08D68A90u, 0u);
}
// func_08B1C8D4 with other constants:
void func_08B1C8BC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 1u;
    rt.memory().store8(0x08D68A91u, 1u);
    rt.memory().store8(0x08D68A90u, 0u);
}

// Address of the static table for index 0, else null.
void func_08B32A3C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[4] != 0u ? 0u : 0x08D69198u;
}

// The global pointer for index 0, else null.
void func_08B32A54(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[4] != 0u ? 0u : word(rt, 0x08CE0C8Cu);
}

// Calls the callback at +0x14 with the two arguments moved down and zeros after them.
void func_08B876C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = word(rt, ctx.gpr[4] + 0x14u);
    gt::tail_call(ctx, target, {ctx.gpr[5], ctx.gpr[6], 0u, 0u});
}
// func_08B876C8 with other constants:
void func_08B8D39C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = word(rt, ctx.gpr[4] + 0x14u);
    gt::tail_call(ctx, target, {ctx.gpr[5], ctx.gpr[6], 0u, 0u});
}

// The begin pointer of a word vector, or null when it is empty.
void func_08BA5388(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = word(rt, ctx.gpr[4] + 0x50u);
    const u32 end = word(rt, ctx.gpr[4] + 0x54u);
    const s32 count = static_cast<s32>(end - begin) >> 2;
    ctx.gpr[3] = static_cast<u32>(count);
    ctx.gpr[2] = count != 0 ? begin : 0u;
}

// Element of 96 bytes in the array at +0xA8.
void func_08BE5898(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 0xA8u);
    const u32 index = ctx.gpr[5];
    ctx.gpr[3] = base;
    ctx.gpr[5] = index << 5;
    ctx.gpr[2] = base + ((index << 7) - (index << 5));
}
// func_08BE5898 with other constants:
void func_08BE5A60(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 0xA8u);
    const u32 index = ctx.gpr[5];
    ctx.gpr[3] = base;
    ctx.gpr[5] = index << 5;
    ctx.gpr[2] = base + ((index << 7) - (index << 5));
}

// Element of 40 bytes in the array at +0xA8.
void func_08BE58C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 0xA8u);
    const u32 index = ctx.gpr[5];
    const u32 offset = (index << 3) + (index << 5);
    ctx.gpr[3] = index << 5;
    ctx.gpr[5] = offset;
    ctx.gpr[2] = base + offset;
}
// func_08BE58C0 with other constants:
void func_08BE5A38(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 0xA8u);
    const u32 index = ctx.gpr[5];
    const u32 offset = (index << 3) + (index << 5);
    ctx.gpr[3] = index << 5;
    ctx.gpr[5] = offset;
    ctx.gpr[2] = base + offset;
}

// Element of 48 bytes in the array at +0xA8.
void func_08BE58D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 0xA8u);
    const u32 index = ctx.gpr[5];
    ctx.gpr[3] = base;
    ctx.gpr[5] = index << 4;
    ctx.gpr[2] = base + ((index << 6) - (index << 4));
}
// func_08BE58D8 with other constants:
void func_08BE5A20(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 0xA8u);
    const u32 index = ctx.gpr[5];
    ctx.gpr[3] = base;
    ctx.gpr[5] = index << 4;
    ctx.gpr[2] = base + ((index << 6) - (index << 4));
}

// Forwards to virtual slot +0x48 with zeros as fourth and fifth arguments.
void func_08C44570(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    const u32 target = word(rt, vtable + 0x48u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, target, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], 0u, 0u});
}

// Characters left after the position, at most the count asked for.
void func_08C73564(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, ctx.gpr[4]);
    const u32 left = word(rt, data - 0xCu) - ctx.gpr[5];
    const u32 wanted = ctx.gpr[6];
    const bool shorter = wanted < left;
    ctx.gpr[3] = shorter ? 1u : 0u;
    ctx.gpr[2] = shorter ? wanted : left;
}

// Forwards to the member at +4 for an index below 24, else 0.
void func_0887AE38(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    if (index >= 0x18u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = 1u;
    gt::tail_call(ctx, 0x0887ADE4u, {word(rt, ctx.gpr[4] + 0x4u), index});
}

// Virtual slot +0xC of the object held by the member at +4.
void func_0887C5AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = word(rt, ctx.gpr[4] + 0x4u);
    const u32 object = word(rt, holder);
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + 0xCu);
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, target, {object});
}

// Writes the vector (1, 1, 1) and returns 0.
void func_08887000(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    ctx.fpr[0] = 1.0f;
    ctx.gpr[2] = 0u;
    put_float(rt, out + 0x8u, 1.0f);
    put_float(rt, out, 1.0f);
    put_float(rt, out + 0x4u, 1.0f);
}

// Element of 48 bytes in the array at +0x8F8 of the member at +0xC.
void func_0889FDC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 0xCu);
    const u32 index = ctx.gpr[5];
    ctx.gpr[3] = base;
    ctx.gpr[5] = index << 4;
    ctx.gpr[2] = (index << 6) - (index << 4) + base + 0x8F8u;
}

// Four-bit field (bits 21-24) of the member, or -1 when it is 15.
void func_088A0258(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0xCu);
    const u32 field = (word(rt, member + 0xAB8u) >> 21) & 0xFu;
    ctx.gpr[5] = member;
    ctx.gpr[3] = field;
    ctx.gpr[2] = field < 0xFu ? field : 0xFFFFFFFFu;
}

// Picks one of two routines by a byte flag.
void func_088A1308(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = ctx.gpr[5] & 0xFFu;
    ctx.gpr[5] = flag;
    if (flag != 0u) {
        gt::tail_call(ctx, 0x088AB3D0u, {});
    } else {
        gt::tail_call(ctx, 0x088AB3BCu, {});
    }
}

// Bits 3-5 of the flags of the object at +0x28, or 0 without one.
void func_088B4878(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x28u);
    u32 bits = 0u;
    if (object != 0u) bits = rt.memory().load16(object + 0x48u) & 0x38u;
    ctx.gpr[3] = object;
    ctx.gpr[2] = bits;
}

// Five-bit field (bits 8-12) of the object at +4, or 0 without one.
void func_088CE330(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 field = 0u;
    if (object != 0u) field = (word(rt, object + 0x34u) >> 8) & 0x1Fu;
    ctx.gpr[3] = object;
    ctx.gpr[2] = field;
}

// Sets state 4 and calls virtual slot +0x40 of the member at +0x538.
void func_088EAB7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x4E8u, 0x4u);
    const u32 member = word(rt, self + 0x538u);
    const u32 vtable = word(rt, member);
    ctx.gpr[2] = vtable;
    gt::tail_call(ctx, word(rt, vtable + 0x40u), {member});
}
// func_088EAB7C with other constants:
void func_088EB218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x4E8u, 0x4u);
    const u32 member = word(rt, self + 0x538u);
    const u32 vtable = word(rt, member);
    ctx.gpr[2] = vtable;
    gt::tail_call(ctx, word(rt, vtable + 0x54u), {member});
}

// Sets the value and its duration; a duration of 0 or less becomes 100.
void func_088EB1D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 duration = static_cast<s32>(ctx.gpr[6]);
    put(rt, self + 0x590u, ctx.gpr[5]);
    if (duration > 0) {
        put(rt, self + 0x594u, static_cast<u32>(duration));
        return;
    }
    ctx.gpr[2] = 0x64u;
    put(rt, self + 0x594u, 0x64u);
}

// Halfword tick count as seconds (60 per second).
void func_088F0F4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 ticks = rt.memory().load16(ctx.gpr[4]);
    ctx.gpr[4] = ticks;
    ctx.fpr[1] = static_cast<float>(ticks);
    ctx.fpr[0] = ctx.fpr[1] / 60.0f;
}

// Resets the state flags, with the first one set.
void func_088F8958(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 1u;
    rt.memory().store8(self + 0x8u, 1u);
    put(rt, self + 0x10u, 0u);
    rt.memory().store8(self + 0x9u, 0u);
    rt.memory().store8(self + 0xAu, 0u);
    rt.memory().store8(self + 0xBu, 0u);
}

// Byte field (bits 5-12) of the record at +4, or 0 without one.
void func_088FA33C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    u32 field = 0u;
    if (record != 0u) field = (word(rt, record) >> 5) & 0xFFu;
    ctx.gpr[3] = field;
    ctx.gpr[2] = field;
}

// Byte field (bits 13-20) of the record at +4, or 0 without one.
void func_088FA358(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    u32 field = 0u;
    if (record != 0u) field = (word(rt, record) >> 13) & 0xFFu;
    ctx.gpr[3] = field;
    ctx.gpr[2] = field;
}

// Stores three floats, the first scaled by a global factor.
void func_08926548(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float factor = float_at(rt, 0x08CDDD68u);
    put_float(rt, self + 0x28u, ctx.fpr[13]);
    ctx.fpr[0] = psp_mul(factor, ctx.fpr[12]);
    put_float(rt, self + 0x24u, ctx.fpr[14]);
    put_float(rt, self + 0x20u, ctx.fpr[0]);
}

// Polynomial term: x^4 * scale + offset.
void func_089D7060(Runtime &rt, AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    float power = psp_mul(ctx.fpr[14], x);
    power = psp_mul(x, power);
    power = psp_mul(x, power);
    power = psp_mul(x, power);
    ctx.fpr[14] = power;
    ctx.fpr[0] = psp_add(psp_mul(x, power), ctx.fpr[13]);
}

// Continues only when the second argument has something at +8.
void func_08ABAC10(Runtime &rt, AllegrexContext &ctx) {
    const u32 pending = word(rt, ctx.gpr[5] + 0x8u);
    ctx.gpr[2] = pending;
    if (pending != 0u) gt::tail_call(ctx, 0x08ABAB9Cu, {});
}

// Sets the flag of the static object and applies it.
void func_08AC8948(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = (ctx.gpr[5] & 0xFFu) != 0u ? 1u : 0u;
    ctx.gpr[2] = 0x08CFFE40u;
    rt.memory().store8(0x08CFFE40u + 0x84u, static_cast<std::uint8_t>(flag));
    gt::tail_call(ctx, 0x08AD44B4u, {0x08CFFE40u, flag});
}

} // namespace shape_batch_5
} // namespace gt::game

#define SHAPE5(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_5::name, gt::ReturnKind::kind)

SHAPE5(0x0887AE38u, func_0887AE38, Word);
SHAPE5(0x0887C5ACu, func_0887C5AC, Word);
SHAPE5(0x08887000u, func_08887000, Word);
SHAPE5(0x0889FDC4u, func_0889FDC4, Word);
SHAPE5(0x088A0258u, func_088A0258, Word);
SHAPE5(0x088A1308u, func_088A1308, Word);
SHAPE5(0x088B19BCu, func_088B19BC, Word);
SHAPE5(0x088B44F4u, func_088B44F4, Word);
SHAPE5(0x088B4860u, func_088B4860, Void);
SHAPE5(0x088B4878u, func_088B4878, Word);
SHAPE5(0x088C8954u, func_088C8954, Word);
SHAPE5(0x088CA668u, func_088CA668, Word);
SHAPE5(0x088CC970u, func_088CC970, Word);
SHAPE5(0x08916A24u, func_08916A24, Word);
SHAPE5(0x088CDF50u, func_088CDF50, Word);
SHAPE5(0x088CDFE0u, func_088CDFE0, Word);
SHAPE5(0x088CE1D0u, func_088CE1D0, Word);
SHAPE5(0x088CDFF8u, func_088CDFF8, Word);
SHAPE5(0x088CE190u, func_088CE190, Float);
SHAPE5(0x08967574u, func_08967574, Float);
SHAPE5(0x088CE330u, func_088CE330, Word);
SHAPE5(0x088EAB7Cu, func_088EAB7C, Word);
SHAPE5(0x088EB218u, func_088EB218, Word);
SHAPE5(0x088EB1D4u, func_088EB1D4, Word);
SHAPE5(0x088F0F4Cu, func_088F0F4C, Float);
SHAPE5(0x088F8958u, func_088F8958, Word);
SHAPE5(0x088FA33Cu, func_088FA33C, Word);
SHAPE5(0x088FA358u, func_088FA358, Word);
SHAPE5(0x08926548u, func_08926548, Void);
SHAPE5(0x0892962Cu, func_0892962C, Word);
SHAPE5(0x08929AA0u, func_08929AA0, Word);
SHAPE5(0x08929AB8u, func_08929AB8, Word);
SHAPE5(0x08956740u, func_08956740, Float);
SHAPE5(0x08956E6Cu, func_08956E6C, Float);
SHAPE5(0x08956E84u, func_08956E84, Float);
SHAPE5(0x089C1760u, func_089C1760, Word);
SHAPE5(0x089C4B0Cu, func_089C4B0C, Word);
SHAPE5(0x089D6F70u, func_089D6F70, Float);
SHAPE5(0x089D7060u, func_089D7060, Float);
SHAPE5(0x089F6624u, func_089F6624, Void);
SHAPE5(0x08A12B28u, func_08A12B28, Word);
SHAPE5(0x08A5B898u, func_08A5B898, Word);
SHAPE5(0x08C2149Cu, func_08C2149C, Word);
SHAPE5(0x08C21984u, func_08C21984, Word);
SHAPE5(0x08C219ACu, func_08C219AC, Word);
SHAPE5(0x08A6AD64u, func_08A6AD64, Word);
SHAPE5(0x08A6BFE4u, func_08A6BFE4, Word);
SHAPE5(0x08AA0D94u, func_08AA0D94, Word);
SHAPE5(0x08AB9688u, func_08AB9688, Word);
SHAPE5(0x08AB9A5Cu, func_08AB9A5C, Word);
SHAPE5(0x08ABA600u, func_08ABA600, Word);
SHAPE5(0x08ABA618u, func_08ABA618, Word);
SHAPE5(0x08ABAC10u, func_08ABAC10, Word);
SHAPE5(0x08AC1770u, func_08AC1770, Float);
SHAPE5(0x08AC2508u, func_08AC2508, Word);
SHAPE5(0x08AC6C48u, func_08AC6C48, Word);
SHAPE5(0x08AC8948u, func_08AC8948, Word);
SHAPE5(0x08AC8DB0u, func_08AC8DB0, Word);
SHAPE5(0x08ACCDB4u, func_08ACCDB4, Word);
SHAPE5(0x08B323CCu, func_08B323CC, Word);
SHAPE5(0x08B46868u, func_08B46868, Word);
SHAPE5(0x08AD6068u, func_08AD6068, Word);
SHAPE5(0x08AE30A8u, func_08AE30A8, Word);
SHAPE5(0x08AF4918u, func_08AF4918, Float);
SHAPE5(0x08B1C8D4u, func_08B1C8D4, Word);
SHAPE5(0x08B1C8BCu, func_08B1C8BC, Word);
SHAPE5(0x08B32A3Cu, func_08B32A3C, Word);
SHAPE5(0x08B32A54u, func_08B32A54, Word);
SHAPE5(0x08B876C8u, func_08B876C8, Word);
SHAPE5(0x08B8D39Cu, func_08B8D39C, Word);
SHAPE5(0x08BA5388u, func_08BA5388, Word);
SHAPE5(0x08BE5898u, func_08BE5898, Word);
SHAPE5(0x08BE5A60u, func_08BE5A60, Word);
SHAPE5(0x08BE58C0u, func_08BE58C0, Word);
SHAPE5(0x08BE5A38u, func_08BE5A38, Word);
SHAPE5(0x08BE58D8u, func_08BE58D8, Word);
SHAPE5(0x08BE5A20u, func_08BE5A20, Word);
SHAPE5(0x08C44570u, func_08C44570, Word);
SHAPE5(0x08C73564u, func_08C73564, Word);
