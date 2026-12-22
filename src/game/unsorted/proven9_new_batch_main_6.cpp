// New batch, main session 6: 80 short functions the recompiler emitted, none decompiled before, written by hand as
// structured C from `tools.disasm`. Most repeat a few shapes, which the helpers below hold: a value looked up in a scope
// on the frame and handed to an action (the 0x08818xxx/0x0882xxxx/0x08847xxx/0x08854xxx/0x08A1Cxxx family), a script
// attribute written from a virtual getter (the 0x08C1Exxx/0x08C24xxx/0x08B87xxx/0x08B88xxx family), and two fixed-point
// rescalings. v0 is left as the original leaves it on every path (a callee that never writes v0 hands the previous value
// on, so the call helpers start it the way the original's `jal`/`jalr` has it). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_6_p9 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values, so a callee that never writes v0 hands
// the value the caller had on to the code after the call.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    return call_full(rt, ctx, target, arguments, floats).f0;
}

// `lw v1, (object); lw v0, slot(v1); jalr v0`: at the jalr v0 holds the target and v1 the vtable.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v0, (object); lw a1, slot(v0); jalr a1`: at the jalr v0 holds the vtable and a1 the target.
GuestResult call_virtual_in_a1(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                               std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[2] = table;
    ctx.gpr[5] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
float float_bits(u32 bits) { return std::bit_cast<float>(bits); }
u32 signed_byte(u32 value) { return static_cast<u32>(static_cast<std::int8_t>(value)); }
u32 signed_half(u32 value) { return static_cast<u32>(static_cast<std::int16_t>(value)); }
// MIPS `ins rt, rs, pos, size`: `size` low bits of `value` replace the field at `pos` of `target`.
u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << position;
    return (target & ~mask) | ((value << position) & mask);
}

// The VFPU operands of the `vmmul.q M100, E200, M000` in 0x08B5661C: destination M100 (register 4), target M000 (0), and
// the transposed source E200 (0x28: matrix 2 with bit 5 set). tools.disasm prints the mnemonic, not the vs/vt fields.
constexpr u32 kTransposedMatrix2 = 0x28u;

// --- a0 = an output block, a1 = a second word; the vararg registers are saved in the frame, the initializer runs and its
// v0, a1 and a zero byte go into the block (v0 stays the callee's).
void variadic_init(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 out = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x18), ctx.gpr[6]);
    put(rt, frame.at(0x1C), ctx.gpr[7]);
    put(rt, frame.at(0x20), ctx.gpr[8]);
    put(rt, frame.at(0x24), ctx.gpr[9]);
    put(rt, frame.at(0x28), ctx.gpr[10]);
    put(rt, frame.at(0x2C), ctx.gpr[11]);
    const u32 value = call(rt, ctx, target, {out, second});
    put(rt, out, value);
    put(rt, out + 4u, second);
    put_byte(rt, out + 8u, 0u);
}

// --- script attribute, scalar: a0 = the parameter block, a1 = pointer to the object; the object is null-checked (assert
// with `message`), its virtual getter's result is stored as a half or a byte at self + offset.
enum class Scalar { Half, Byte };
void store_scalar_from_virtual(Runtime &rt, AllegrexContext &ctx, u32 message, u32 slot, u32 offset, Scalar kind) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const GuestResult result = call_virtual(rt, ctx, object, slot, {object});
    if (kind == Scalar::Half) put_half(rt, self + offset, result.v0);
    else put_byte(rt, self + offset, result.v0);
}
// The same, but the getter's v0 and v1 both go into the block (two words at +0x18 / +0x1C).
void store_pair_from_virtual(Runtime &rt, AllegrexContext &ctx, u32 message, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const GuestResult result = call_virtual(rt, ctx, object, slot, {object});
    put(rt, self + 0x18u, result.v0);
    put(rt, self + 0x1Cu, result.v1);
}
// The same shape with the slot taken through a1, so v0 holds the vtable at the jalr (the original's `lw v0, (s0)`).
void store_pair_from_virtual_a1(Runtime &rt, AllegrexContext &ctx, u32 message, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const GuestResult result = call_virtual_in_a1(rt, ctx, object, slot, {object});
    put(rt, self + 0x18u, result.v0);
    put(rt, self + 0x1Cu, result.v1);
}
// The same, reduced to a flag: a byte at +0x14, 1 when the getter's v0 is non-zero (`sltu`).
void store_flag_from_virtual(Runtime &rt, AllegrexContext &ctx, u32 message, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const GuestResult result = call_virtual(rt, ctx, object, slot, {object});
    const u32 flag = result.v0 != 0u ? 1u : 0u;
    put_byte(rt, self + 0x14u, flag);
    ctx.gpr[2] = flag;
}

// --- a lookup in a scope on the frame: `open` fills the frame slot, the object it produced is null-checked (assert with
// `message`), `lookup` turns it into a value, the scope is closed and the value goes to `action` (v0 = the action's).
void scope_action(Runtime &rt, AllegrexContext &ctx, u32 open, u32 message, u32 lookup, u32 action) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, open, {frame.at(0)});
    const u32 object = word(rt, frame.at(0));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 value = call(rt, ctx, lookup, {object});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    call(rt, ctx, action, {value});
}
// The same scope, but the object's two floats at +0xF0+0x40 / +0x44 are copied to +0xF0+0xBC / +0xC0.
void scope_copy_float_pair(Runtime &rt, AllegrexContext &ctx, u32 open, u32 message) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, open, {frame.at(0)});
    const u32 object = word(rt, frame.at(0));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 base = object + 0xF0u;
    const float first = float_at(rt, base + 0x40u);
    const float second = float_at(rt, base + 0x44u);
    put_float(rt, base + 0xBCu, first);
    put_float(rt, base + 0xC0u, second);
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}
// The same scope, but the object's member at +0x14 and a no-argument getter's result go to a two-argument action
// (a0 = the member, a1 = the getter's value; the getter is called with a0 still the assert message, as the compiler left it).
void scope_member_action(Runtime &rt, AllegrexContext &ctx, u32 open, u32 message, u32 getter, u32 action) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, open, {frame.at(0)});
    const u32 object = word(rt, frame.at(0));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 member = word(rt, object + 0x14u);
    const u32 value = call(rt, ctx, getter, {message});
    call(rt, ctx, action, {member, value});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

// --- fixed-point: (value * factor) as a 32-bit product, then the compiler's signed division by 1000 (`0x10624DD3`, shift 6).
s32 scaled_by_1000(s32 value, u32 factor) {
    const s32 product = static_cast<s32>(static_cast<u32>(value) * factor);
    return product / 1000;
}
// The same for the compiler's signed division by 100 (`0x51EB851F`, shift 5, sign correction).
s32 scaled_by_100(s32 value, u32 factor) {
    const s32 product = static_cast<s32>(static_cast<u32>(value) * factor);
    return product / 100;
}

// 0x08BC5178: builds a three-word block at a0 out of the initializer 0x08BC50AC's v0 and a1.

// 0x08BC60E4: the same with the initializer 0x08BC6018.

// 0x08C1E04C: a half at +0x14 from the object's vtable slot 0x38.

// 0x08C1E458: a byte at +0x14 from the object's vtable slot 0x34.

// 0x08C24790: a half at +0x14 from the object's vtable slot 0x48.

// 0x08C247E4: a byte at +0x14 from the object's vtable slot 0x44.
void func_08C247E4(Runtime &rt, AllegrexContext &ctx) { store_scalar_from_virtual(rt, ctx, 0x08CB06B8u, 0x44u, 0x14u, Scalar::Byte); }

// 0x0881800C: 0x08817FCC(scope), 0x08817A54(scope) -> 0x08817A0C.
void func_0881800C(Runtime &rt, AllegrexContext &ctx) { scope_action(rt, ctx, 0x08817FCCu, 0x08C98D6Cu, 0x08817A54u, 0x08817A0Cu); }

// 0x0882994C: 0x088297A8(scope), 0x088294D0(scope) -> 0x0885EEE0.
void func_0882994C(Runtime &rt, AllegrexContext &ctx) { scope_action(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885EEE0u); }

// 0x08829E58: the same scope and lookup, action 0x0885F46C.

// 0x08829EB0: action 0x0885EBB0.
void func_08829EB0(Runtime &rt, AllegrexContext &ctx) { scope_action(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885EBB0u); }

// 0x08829F08: action 0x0885E414.
void func_08829F08(Runtime &rt, AllegrexContext &ctx) { scope_action(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885E414u); }

// 0x08829F60: action 0x0885F460.

// 0x08829FB8: action 0x0885F444.

// 0x0882A010: action 0x0885EA48.

// 0x0882A068: action 0x0885E940.

// 0x0882A118: action 0x0885E8DC.
void func_0882A118(Runtime &rt, AllegrexContext &ctx) { scope_action(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885E8DCu); }

// 0x0882A170: action 0x0885E878.

// 0x0882A220: action 0x0885E7DC.
void func_0882A220(Runtime &rt, AllegrexContext &ctx) { scope_action(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885E7DCu); }

// 0x0882A480: action 0x0885E764.
void func_0882A480(Runtime &rt, AllegrexContext &ctx) { scope_action(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885E764u); }

// 0x0882A4D8: action 0x0886006C.

// 0x0882A588: action 0x088622B8.

// 0x0882A5E0: action 0x08863340.
void func_0882A5E0(Runtime &rt, AllegrexContext &ctx) { scope_action(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x08863340u); }

// 0x08847580: 0x08847008(scope), 0x08846E50(scope) -> 0x088D5AFC.
void func_08847580(Runtime &rt, AllegrexContext &ctx) { scope_action(rt, ctx, 0x08847008u, 0x08C9CBBCu, 0x08846E50u, 0x088D5AFCu); }

// 0x08847958: action 0x088D4D24.

// 0x088479B0: action 0x088D59B8.

// 0x088548B0: 0x088547C4(scope), 0x08854678(scope) -> 0x088A719C.
void func_088548B0(Runtime &rt, AllegrexContext &ctx) { scope_action(rt, ctx, 0x088547C4u, 0x08C9E188u, 0x08854678u, 0x088A719Cu); }

// 0x0885FC4C (a0 = a holder): runs three calls on the object it holds -- 0x08866918 on the object, then 0x088D6E58 and
// 0x088D5EAC on the word at the object's +0x5AC (the second with +4) -- and ends in a tail call 0x088F27F8(object + 0x45A4,
// result of the third call).

// 0x088E4464 (a0 = a holder): while the object at *a0 answers non-zero from its vtable slot 0x4C, 0x08B1A844 is asked; a
// non-zero answer ends the loop, otherwise 0x08B2E2B8(0x7D0) runs and the object is asked again.

// 0x088ED0D4 (a0 = an object, a1 = a byte, a2 = 8 bytes of data): the two words at a2 and the byte go to a 9-byte block on
// the frame, then the object's vtable slot 0xF4 runs with (object, 0, -1, 0xB, block, 0xC).

// 0x089190BC (a0 = an object, a1, a2 = a lookup's arguments, a3 = an output float): 0x088DF13C(a1, a2) gives a pair
// (float +0, word +0x18); 0x08918FB0(object, word, float) turns it into a float that goes to *a3 and into f12, and the
// function ends in a tail call 0x08918C84(object, object->0x1F8).

// 0x0897851C (a0 = an object): initialises the two intrusive list heads at +0x184 and +0x18C with 0x08BEDDC4 and makes
// each one its own successor.

// 0x0897E884: 0x0897E844(scope), then the object's floats +0x130 / +0x134 to +0x1AC / +0x1B0, scope closed.

// 0x0898970C: the same with 0x089896CC(scope) and the message 0x08CA39F0.

// 0x089AB444: 0x089AB370(scope), the object's member at +0x14, 0x089D5B30() as the value, 0x08978D3C(member, value).

// 0x089AB49C: the same with 0x08965418() and 0x0897BB18(member, value).

// 0x089AB4F4: 0x08965418() and 0x08978D3C(member, value).

// 0x08A0F800 (a0 = an object, a1 = pointer to a word): 0x08B20920(frame, 0x08C8E004) and 0x08B20A54(frame, word, 0)
// produce four bits that replace bits 24..27 of the object's +0x60 (`ins`).

// 0x08A1C3B0: 0x08A1C370(scope), 0x08A1C0F4(scope) -> 0x08A1C0FC.
void func_08A1C3B0(Runtime &rt, AllegrexContext &ctx) { scope_action(rt, ctx, 0x08A1C370u, 0x08CAA224u, 0x08A1C0F4u, 0x08A1C0FCu); }

// 0x08A26ED8 (a0 = an object): 0x08B344E0(object), the member at +0x28 is taken and cleared, 0x08B3457C(object), and a
// non-null member is tail-called through 0x08B1B99C.

// 0x08A94B90 (a0 = a container, a1 = a byte offset, a2 = pointer to an object): stores the object's virtual getter's
// byte result at *(container + 0x14 + a1); a null object asserts with 0x08CB211C.
void func_08A94B90(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = ctx.gpr[4];
    const u32 holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 target = word(rt, container + 0x14u) + ctx.gpr[5];
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB211Cu});
    const GuestResult result = call_virtual(rt, ctx, object, 0x3Cu, {object});
    put_byte(rt, target, result.v0);
}

// 0x08AA91A0 (a0 = a holder, a1, a2, a3): tail-calls 0x08C31374(member at +4, a1, a2, a3); a null member asserts with
// 0x08CB30B0.

// 0x08AC0388 (a0 = an object): two virtual calls (slots 0x0C and 0x10), 0x08B15B10(object->+8, object + 0x10, -1), then a
// tail call through the vtable slot 0x08 of object->+8.

// 0x08B0DA60: walks the global list at 0x08D7734C, asking each node's object at +4 for its vtable slot 0x3C; the first
// answer that is zero ends the walk with v0 = 0, a null node ends it with v0 = 1 (and so does an empty list).

// 0x08B0E560 (a0 = an object, a1 = another object): 0x08B34888(object + 4), other->+0x58 = object,
// 0x08B1FBEC(object + 0xF8, other + 0x5C), object->+0xA4 = 0, tail call 0x08B34B24(object + 4).
void func_08B0E560(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 base = self + 4u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {base});
        put(rt, other + 0x58u, self);
        call(rt, ctx, 0x08B1FBECu, {self + 0xF8u, other + 0x5Cu});
        put(rt, self + 0xA4u, 0u);
    }
    tail_call(ctx, 0x08B34B24u, {base});
}

// 0x08B173EC (a0 = an object): 0x08B28C44(object + 0x18D4) and, while the byte at +0x19DC stays non-zero,
// 0x08B17240(object) and 0x08B28C74(object + 0x1900); v0 is the byte that ended the loop (0).

// 0x08B48EAC (a0 = pointer to a mode, f12 = a value): mode 0 scales by 0x40666666 (3.6), mode 1 also by 0x3F1F136A,
// anything else passes the value through; f0 (and f12) is the result, v0 = 1.

// 0x08B5420C (a0 = an object): 0x08B56E20(0x08D6D0E0) after taking the global handle at 0x08D6DDE0, then the constant at
// 0x08CE0DD0 into f12, four words of 0x08CB6A60 into C000, and a tail call 0x08B54104(object, handle, result).

// 0x08B5661C (a0 = an object): the 4x4 matrix at the object's +0xD00 + 4 * word(+0xD10) is multiplied by M000
// (vmmul.q M100, M200, M000) and stored back; the words at +0xD18 / +0xD1C are OR'ed with +0xD20 / +0xD24.

// 0x08B877D4: the object's vtable slot 0x50 gives two words for +0x18 / +0x1C.

// 0x08B8897C: the object's vtable slot 0x40 gives two words for +0x18 / +0x1C.

// 0x08B88AB0: the object's vtable slot 0x30 gives a flag at +0x14 (1 when non-zero).

// 0x08C1FF18: the object's vtable slot 0x58 (taken through a1) gives two words for +0x18 / +0x1C.
void func_08C1FF18(Runtime &rt, AllegrexContext &ctx) { store_pair_from_virtual_a1(rt, ctx, 0x08CB0284u, 0x58u); }
// func_08C1FF18 with other constants:
void func_08A8AD68(Runtime &rt, AllegrexContext &ctx) { store_pair_from_virtual_a1(rt, ctx, 0x08CB1BE8u, 0x58u); }

// 0x08C37CC0 (a0 = an object, a1 = a word, a2 unused): the word goes to a 4-byte block on the frame, most significant
// byte first when the word at +0x1C is zero and least significant first otherwise, then the object's vtable slot 0x108
// runs with (object, block, 4).

// 0x08C4B078 (a0 = destination, a1 = source, a2 = a base address): copies 0x70-byte blocks from a2 to a0, advancing both
// by 0x70, until the destination reaches a1 (a self-check first: equal pointers copy nothing).

// 0x08C750C0 (a0 = a pointer to a buffer pointer, a1 = an end pointer, a2 = a signed byte): 0x08C74FAC(object, end - base,
// 0, 1, byte), then -1 goes to *(base - 4) and v0 = base + (end - base).
void func_08C750C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 extra = signed_byte(ctx.gpr[6]);
    GuestFrame frame(ctx, 0x10u);
    const u32 base = word(rt, self);
    const u32 count = end - base;
    call(rt, ctx, 0x08C74FACu, {self, count, 0u, 1u, extra});
    const u32 pointer = word(rt, self);
    put(rt, pointer - 4u, 0xFFFFFFFFu);
    ctx.gpr[2] = pointer + count;
}

// 0x088183D4 (a0 = an object, a1..t3 = a description of a call, the caller's seventh argument a pointer to a source):
// builds a block on the frame out of the argument registers, 0x08B7C830(block + 0x14, *source, 0x80), then
// 0x08818168(object, block).
void func_088183D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xB0u);
    const u32 source = word(rt, frame.at(0xB0));
    put(rt, frame.at(0x00), ctx.gpr[5]);
    put_byte(rt, frame.at(0x05), ctx.gpr[6]);
    put(rt, frame.at(0x08), ctx.gpr[8]);
    put_byte(rt, frame.at(0x0C), ctx.gpr[10]);
    put(rt, frame.at(0x10), ctx.gpr[11]);
    put_byte(rt, frame.at(0x04), 1u);
    call(rt, ctx, 0x08B7C830u, {frame.at(0x14), word(rt, source), 0x80u});
    call(rt, ctx, 0x08818168u, {self, frame.at(0)});
}

// 0x0885EC98 (a0 = a holder, a1 = an argument): 0x088DA0BC(object at *a0's +0x5AC), 0x088DE700(that, a1) and, when it
// answers non-zero, 0x088A40B0(answer); the function ends in a tail call 0x088DA57C(object, a1).
void func_0885EC98(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        object = word(rt, word(rt, holder) + 0x5ACu);
        call(rt, ctx, 0x088DA0BCu, {object});
        const u32 answer = call(rt, ctx, 0x088DE700u, {object, argument});
        if (answer != 0u) call(rt, ctx, 0x088A40B0u, {answer});
    }
    tail_call(ctx, 0x088DA57Cu, {object, argument});
}

// 0x088D2C30 (a0 = an object, a1 = an argument): the object's +0x14C member answers its vtable slot 0x2C; when that is
// non-null its slot 0x18 runs with (answer, a1) and its v0 is the result (0 when the first answer is null).

// 0x088EF554 (a0 = an object, a1 = an index, a2 = a value): sets the byte at +0x92, then, for an index below 0x33 and a
// non-negative value, clamps the value into the pair at 0x08C89F6C + 8 * index and jumps to the case block at
// 0x08C8A120 + 4 * index with (clamped, low, raised, object). The case blocks write halfwords into this function's own
// frame (sp + 6..sp + 26) and the shared exit at 0x088EF7AC pops it, so sp stays lowered on the dispatch path instead of
// a GuestFrame's scope, and the two early exits pop it themselves.

// 0x088FE308 (a0 = an object): 0x08B344E0(object + 0x10), byte +0xB = 0, 0x0896275C(object->+0x10), 0x08B36018 of
// object->+0x44 with (0, 0x20), then a tail call 0x08B3457C(object + 0x10).
void func_088FE308(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 area = self + 0x10u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {area});
        put_byte(rt, self + 0xBu, 0u);
        call(rt, ctx, 0x0896275Cu, {word(rt, self) + 0x10u});
        call(rt, ctx, 0x08B36018u, {word(rt, self) + 0x44u, 0u, 0x20u});
    }
    tail_call(ctx, 0x08B3457Cu, {area});
}

// 0x0892CE18 (a1 = a record, a2 = a factor block): the signed half at +0x20 and the byte at +0x24 are each scaled by the
// record's factors (u16 at +0, byte at +5) and divided by 1000 and 100; v0 is the first result.

// --- 0x0892CF40 / 0x0892D108 / 0x0892D164 / 0x0892D648 / 0x0892D6A4: the u16 at +0x10A and +0x10C are each scaled by
// (u16 at a2 + 0) / (u16 at a2 + 2), as a signed 32-bit product divided by 100; v0 is the first result.
void scale_two_halves(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    const u32 factors = ctx.gpr[6];
    const s32 first = scaled_by_100(static_cast<s32>(rt.memory().load16(self + 0x10Au)),
                                    rt.memory().load16(factors));
    const s32 second = scaled_by_100(static_cast<s32>(rt.memory().load16(self + 0x10Cu)),
                                     rt.memory().load16(factors + 2u));
    put_half(rt, self + 0x10Au, static_cast<u32>(first));
    put_half(rt, self + 0x10Cu, static_cast<u32>(second));
    ctx.gpr[2] = static_cast<u32>(first);
}
// 0x0892CF40.

// 0x0892D108: byte-identical to 0x0892CF40.

// 0x0892D164: byte-identical to 0x0892CF40.

// 0x0892D648: byte-identical to 0x0892CF40.

// 0x0892D6A4: byte-identical to 0x0892CF40.

// 0x0899E2A8 (a0 = an object): installs the vtables 0x08CCB5F8 and 0x08CCB850 (at +0x38), closes the members at +0x16C,
// +0x168, +0x164 and +0x160 and ends in a tail call 0x089A29E4(object).

// 0x089C6A58 (a0 = an object): installs the vtable 0x08CCD338, destroys the member at +0x240 through its first vtable
// word (unless it is empty or the end marker at +0x4D0), 0x08B22AF0(object + 0x208), tail call 0x08978B04(object).

// 0x08A13AD8 (a0 = an object, f12 = a value): 0x08B34888(object + 0x10) with f12 kept in f20, then, when the byte at
// +0x1F6 is non-zero, 0x08ACD1F8(object + 0x240, f12); tail call 0x08B34B24(object + 0x10) with f20 restored.

// 0x08A35894 (a0 = an object): installs the vtable 0x08CCE588 (in the first call's delay slot), 0x08A35114(object), closes
// the members at +0x1C, +0x18 and +0x14, 0x08A780B0(object), tail call 0x08A5BC54(object, 0x28, 4).
void func_08A35894(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCE588u);
        call(rt, ctx, 0x08A35114u, {self});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x1Cu});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x18u});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x14u});
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x28u, 4u});
}

// 0x08A64198 (a0 = an argument): 0x08A61C18(scope) gives an object (assert 0x08CB02D0 when null), 0x08A640EC(object, a0),
// scope closed.

// 0x08A9DD14 (a0 = an argument): 0x08A9DCB0(0) gives a word that goes to the frame, 0x08A5BAB8(a0, frame); when the byte
// at +0x7C of a second 0x08A9DCB0(0) is zero, 0x08A9C340(that object).

// 0x08AAD860 (a0 = a base address): 0x08AAD7A0(); for 0x800 blocks from base + 0x7FF0 down, 0x08A5B9EC(block + 0xC) and
// 0x08A69D68(block + 8).
void func_08AAD860(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AAD7A0u);
    ctx.gpr[2] = 0x8000u;
    if (base == 0u) return;
    u32 element = base + 0x8000u;
    for (u32 count = 0x800u; count != 0u; ) {
        element -= 0x10u;
        call(rt, ctx, 0x08A5B9ECu, {element + 0x0Cu});
        count -= 1u;
        call(rt, ctx, 0x08A69D68u, {element + 8u});
    }
}

// 0x08AC2D10 (a0 = a block): when the word at +0 is negative 0x08AC2CDC(object) runs first; 0x08C7A850(object + 0xC) is
// stored at +0 and at +8 (always), and a negative answer also gets +4 = -1, byte +0xC = 0 and returns 0, else 1.

// 0x08AF1068 (a0 = a pair of words, a1 = an argument, a2 = a mode byte): a non-zero mode converts the pair with
// 0x08C3EACC(frame + 4, frame, a1, a1), mode 0 with 0x08C3EB78(word, second word, a1).
void func_08AF1068(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const bool mode = (ctx.gpr[6] & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x20u);
    if (mode) {
        put(rt, frame.at(0), word(rt, self));
        put(rt, frame.at(4), word(rt, self + 4u));
        call(rt, ctx, 0x08C3EACCu, {frame.at(4), frame.at(0), argument, argument});
    } else {
        call(rt, ctx, 0x08C3EB78u, {word(rt, self), word(rt, self + 4u), argument});
    }
}

// 0x08B053E8 (a0 = a container): 0x08B05370 on each of the lhu(+0x7E) elements of 0x200 bytes starting at +0x80 (v0 = 0).

// 0x08B0C71C (a0 = an object): with the byte at +0x16 zero it answers -1; otherwise it clears the byte, 0x08B0C43C(object)
// and, when that answers non-null, a tail call through its vtable slot 0x78 with (object, object).

// 0x08B1FC78 (a0 = a list head, a1 and a2 = two nodes): splices the node at a1's +4 out of the chain through +8 and the
// node at a2's +8 out of the chain through +4, then clears both; v0 = the word at a2 + 8.

// 0x08B2DD2C: when the global at 0x08D68D64 is not positive, 0x08B2ECAC(0x08CB546C, 0x08B2DC98, 0) creates it,
// 0x08C7AF60(-1, created) gets a handle, and both are stored (the handle also at 0x08CE0C78).

// 0x08B2DF58: 0x08C7B008(frame) then 0x08C7B010(frame + 8, frame); either failure answers v0 = v1 = -1, success runs
// 0x08B2DE94(frame + 8) and keeps its v0 / v1.

} // namespace
} // namespace new_batch_main_6_p9
} // namespace gt::game

#define NEW_MAIN6(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_6_p9::name, gt::ReturnKind::kind)
NEW_MAIN6(0x08C247E4u, func_08C247E4, Word);
NEW_MAIN6(0x0881800Cu, func_0881800C, Word);
NEW_MAIN6(0x0882994Cu, func_0882994C, Word);
NEW_MAIN6(0x08829EB0u, func_08829EB0, Word);
NEW_MAIN6(0x08829F08u, func_08829F08, Word);
NEW_MAIN6(0x0882A118u, func_0882A118, Word);
NEW_MAIN6(0x0882A220u, func_0882A220, Word);
NEW_MAIN6(0x0882A480u, func_0882A480, Word);
NEW_MAIN6(0x0882A5E0u, func_0882A5E0, Word);
NEW_MAIN6(0x08847580u, func_08847580, Word);
NEW_MAIN6(0x088548B0u, func_088548B0, Word);
NEW_MAIN6(0x08A1C3B0u, func_08A1C3B0, Word);
NEW_MAIN6(0x08A94B90u, func_08A94B90, Word);
NEW_MAIN6(0x08B0E560u, func_08B0E560, Word);
NEW_MAIN6(0x08C1FF18u, func_08C1FF18, Word);
NEW_MAIN6(0x08A8AD68u, func_08A8AD68, Word);
NEW_MAIN6(0x08C750C0u, func_08C750C0, Word);
NEW_MAIN6(0x088183D4u, func_088183D4, Word);
NEW_MAIN6(0x0885EC98u, func_0885EC98, Word);
NEW_MAIN6(0x088FE308u, func_088FE308, Word);
NEW_MAIN6(0x08A35894u, func_08A35894, Word);
NEW_MAIN6(0x08AAD860u, func_08AAD860, Word);
NEW_MAIN6(0x08AF1068u, func_08AF1068, Word);