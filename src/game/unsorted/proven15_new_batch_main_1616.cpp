// New batch, main session 1616 (draft, unverified): structured C from `tools.disasm`, 28 functions.
// Shapes: allocate(size, 4) -> constructor -> sink; scope open / assert / float pair; member action through a scope;
// vararg spills to the frame; float helpers with f12..f16 arguments. Functions whose output depends on a callee's
// allocation (0x08AB59A8, 0x08AB62EC) are left out until their gate mismatch is understood.
// No names: none has evidence beyond the call graph.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1616_p15 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call: v0 / v1 / f0 keep the callee's values, as after the jal.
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

void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// MIPS `ins rt, rs, pos, size`: the low `size` bits of `value` replace the field at `pos` of `target`.
u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (target & ~mask) | ((value << position) & mask);
}

// The scope shape of 0x0897E884 / 0x0898970C: open(&local); the object's floats at +0xF0+0x40/+0x44 are copied to
// +0xF0+0xBC/+0xC0; a null object asserts `message` first; close(&local).
void scope_copy_float_pair(Runtime &rt, AllegrexContext &ctx, u32 open, u32 message) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, open, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 base = object + 0xF0u;
    const float first = float_at(rt, base + 0x40u);
    const float second = float_at(rt, base + 0x44u);
    put_float(rt, base + 0xBCu, first);
    put_float(rt, base + 0xC0u, second);
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// The member shape of 0x089AB444 / 0x089AB49C / 0x089AB4F4: open(&local); member = *(object + 0x14); value = getter(message);
// action(member, value); close(&local). The message is in a0 when the getter runs, as the asm leaves it.
void scope_member_action(Runtime &rt, AllegrexContext &ctx, u32 open, u32 message, u32 getter, u32 action) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, open, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 member = word(rt, object + 0x14u);
    const u32 value = call(rt, ctx, getter, {message});
    call(rt, ctx, action, {member, value});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x0880BFC8 (a0 = self, a1 = value): 0x08B28DCC(self, value); block = 0x089BD4DC(value); 0x0880BEC4(self+0x28, block);
// 0x08869988(self+0x30); self+0x204 = value, self+0x200 = 0; tail call 0x08A76AA0(self+0x208).
void func_0880BFC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B28DCCu, {self, value});
    const u32 block = call(rt, ctx, 0x089BD4DCu, {value});
    call(rt, ctx, 0x0880BEC4u, {self + 0x28u, block});
    call(rt, ctx, 0x08869988u, {self + 0x30u});
    put(rt, self + 0x204u, value);
    put(rt, self + 0x200u, 0u);
    tail_call(ctx, 0x08A76AA0u, {self + 0x208u});
}

// 0x0887CC50 (a0 = a holder whose +4 is an object): two temporaries; the first is compared/merged with the second and
// the first word of the second is returned.

// 0x0891C480 (a0 = self): 0x08926D60(self); self's vtable = 0x08CC5C48; block = 0x08B62344(0xF0); 0x0891C35C(block);
// self+0x1F8 = block, self+0x1FC = 0; tail call 0x0891A6BC(self).

// 0x0897851C (a0 = self): two intrusive list heads at +0x184 and +0x18C, each initialised by 0x08BEDDC4 and made its own
// successor. v0 is the second call's.

// 0x0897E884: 0x0897E844(scope), the object's floats +0xF0 +0x40 / +0x44 to +0xBC / +0xC0 (message 0x08CA3400 if null).
void func_0897E884(Runtime &rt, AllegrexContext &ctx) { scope_copy_float_pair(rt, ctx, 0x0897E844u, 0x08CA3400u); }

// 0x0898970C: the same with 0x089896CC(scope) and the message 0x08CA39F0.
void func_0898970C(Runtime &rt, AllegrexContext &ctx) { scope_copy_float_pair(rt, ctx, 0x089896CCu, 0x08CA39F0u); }

// 0x089AB444: 0x089AB370(scope), member at +0x14, 0x089D5B30(message) as the value, 0x08978D3C(member, value).

// 0x089AB49C: the same with 0x08965418 as the getter and 0x0897BB18 as the action.

// 0x089AB4F4: the same with 0x08965418 as the getter and 0x08978D3C as the action.

// 0x08A0F800 (a0 = self, a1 = holder): 0x08B20920(frame, 0x08C8E004); v0 = 0x08B20A54(frame, *holder, 0);
// self+0x60 gets v0's low four bits inserted at bit 24.

// 0x08A18764 (a0 = self): 0x08B22594(self, 0, 0); vtable 0x08CD05F0; 0x08B20BA0(self+0x260); the four words
// self+0x280 / 0x284 / 0x288 / 0x28C are cleared. v0 = 0.

// 0x08A26ED8 (a0 = self): 0x08B344E0(self); the member at +0x28 is taken and cleared (in the delay slot of the next
// call); 0x08B3457C(self); a non-null member is tail-called through 0x08B1B99C.

// 0x08A337F8 (a0 = self, a1 = source): buffer at sp+1 (0x40 bytes) filled by 0x08ABE090 from 0x08A33148(source); then
// 0x08B85EB8(self, buffer, sp). v0 = self.

// 0x08A40324 (a0 = self): 0x08A76ACC(self); vtable 0x08CD12A0; self+0x14 = 0; 0x08B88F44(self+0x108, 0x08CF6848);
// tail call 0x08B215B8(self+0x18, 0, 0, 0, 0): a0-a3 and t0 carry the arguments.

// 0x08ADFA18: spills a2, a3, t0..t3 to the frame's variadic area (sp+0x418..0x42C); 0x08B373EC(sp, a0, sp+0x418);
// then 0x08ADF94C(sp, a1) with f12 = 0.0. v0 is the second call's.

// 0x08B28FDC (f12..f16 arguments, one float answer): x = (f13 - f12) - f15; e = f16 - f15;
// r = 0x08B28E04(1; x, e, f14, f15, f16); result = f12 + f14 * (f15 + r), with the entry values of f12 / f14 / f15.

// 0x088D2D2C (a0 = self, a1 = pointer to an object whose first word is the argument): value = 0x088DB5C4(*a1);
// two floats (f13, then f12) at sp+0 / sp+4; 0x088FB5D8(self, value, sp). v0 = self.
void func_088D2D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const float first = ctx.fpr[12];
    const float second = ctx.fpr[13];
    GuestFrame frame(ctx, 0x30u);
    const u32 value = call(rt, ctx, 0x088DB5C4u, {word(rt, pointer)});
    put_float(rt, frame.at(0u), second);
    put_float(rt, frame.at(4u), first);
    call(rt, ctx, 0x088FB5D8u, {self, value, frame.at(0u)});
    ctx.gpr[2] = self;
}

// 0x08A18F74 (a0 = self, a1 = argument): block = 0x08A7BCC0(a1); 0x08A5D5A0(self, block); vtable 0x08CD0618; then
// 0x089BAC3C(self+0x14, &local) with local = a1.

// 0x08A4D9EC (a0 = object, a1 / a2 = float outputs, a3 = argument): t0 = 1; 0x08A4D79C(object, a3, 0, 0, t0); then the
// object's floats at +0x34 / +0x38 are stored at *a1 / *a2.
void func_08A4D9EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 out_x = ctx.gpr[5];
    const u32 out_y = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[8] = 1u;
    call(rt, ctx, 0x08A4D79Cu, {object, argument, 0u, 0u});
    put_float(rt, out_x, float_at(rt, object + 0x34u));
    put_float(rt, out_y, float_at(rt, object + 0x38u));
}

// 0x08ADFA70 (f12 = float, a0 = first, a1..t3 spilled to sp+0x424..0x43C): 0x08B373EC(sp, a0, sp+0x424);
// then 0x08ADF94C(sp, 0) with f12 = the saved float. v0 is the second call's.
void func_08ADFA70(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const float value = ctx.fpr[12];
    GuestFrame frame(ctx, 0x440u);
    put(rt, frame.at(0x424u), ctx.gpr[5]);
    put(rt, frame.at(0x428u), ctx.gpr[6]);
    put(rt, frame.at(0x42Cu), ctx.gpr[7]);
    put(rt, frame.at(0x430u), ctx.gpr[8]);
    put(rt, frame.at(0x434u), ctx.gpr[9]);
    put(rt, frame.at(0x438u), ctx.gpr[10]);
    put(rt, frame.at(0x43Cu), ctx.gpr[11]);
    call(rt, ctx, 0x08B373ECu, {frame.at(0u), first, frame.at(0x424u)});
    call_full(rt, ctx, 0x08ADF94Cu, {frame.at(0u), 0u}, {value});
}

// 0x0881A708 (a0 = self, a1 = argument): block = allocate(0x1C, 4); object = 0x0881A5B4(block, a1); local = object;
// 0x08A76AB4(self, &local). v0 is the sink's.

// 0x08920154 (a0 = self, a1..a3 and t0 = the constructor arguments): 0x08925FE4(self, a1, a2, a3); the vtable is
// 0x08CC5E80; self+0x8 = a3, +0xC = t0, +0x10 = a2. v0 is the callee's.

// 0x08A3346C (a0 = self): 0x08A76ACC(self); vtable 0x08CD1900; clears the byte at +0x17, the bytes +0x19 / +0x1A / +0x1B
// and +0x18, the halves +0x14 / +0x16 / +0x18 / +0x1A and the word +0x1C.

// 0x08A4449C (a0 = self, a1 / a2 = words, a3 = a byte): 0x08A76ACC(self, a1, a2, a3); vtable 0x08CBE340;
// self+0x1C = a3 & 0xFF, +0x14 = a1, +0x18 = a2.

// 0x08A584B8 (a0 = self, a1 = argument): block = allocate(0x20, 4); object = 0x08A58394(block, a1); local = object;
// 0x08A76AB4(self, &local).

// 0x08A87E8C (a0 = self, f12 = float): block = allocate(0x18, 4); object = 0x08A87708(block, f12); local = object;
// 0x08A76AB4(self, &local).

// 0x08B1CCC0 (a0 = self, a1..a3 and t0..t3 = the variadic arguments): spills a2, a3, t0..t3 at sp+0x28..0x3C; the
// va_list pointer sp+0x28 is also the fifth argument; 0x08B375C8(word(self), word(self+4), a1, sp+0x28); then
// 0x08B1CB80(self). v0 is the second call's.

// 0x0884C52C (a0 = self, a1..a3 and t0 = the constructor's arguments): 0x08A76ACC(self, a1, a2, a3); vtable 0x08CBD348;
// self+0x18 = a2, +0x1C = a3, +0x20 = t0 (half), +0x22 = 0 (half).

} // namespace
} // namespace new_batch_main_1616_p15
} // namespace gt::game

// Registration: one line per drafted address (int results are Word, the float helper is Float).
#define NEWM1616(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1616_p15::name, gt::ReturnKind::kind)
NEWM1616(0x0880BFC8u, func_0880BFC8, Word);
NEWM1616(0x0897E884u, func_0897E884, Word);
NEWM1616(0x0898970Cu, func_0898970C, Word);
NEWM1616(0x088D2D2Cu, func_088D2D2C, Word);
NEWM1616(0x08A4D9ECu, func_08A4D9EC, Word);
NEWM1616(0x08ADFA70u, func_08ADFA70, Word);
