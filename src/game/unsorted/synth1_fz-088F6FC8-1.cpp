// New batch main 125 (main session): functions emitted by the recompiler that no src/ file defines or registers.
// Written by hand from `tools/disasm` as structured C; a draft batch, not yet verified by the differential gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_125_s1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;
using s16 = std::int16_t;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them; float arguments go in f12-f15.
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: v0 = the vtable (object[0]), the callee = vtable[offset], a0 = object.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;
    return call_keepf(rt, ctx, function, arguments, {});
}
// The same behind the null check the compiler emits: a null object runs the handler 0x08A5BB7C(message), then the call goes on.
GuestResult call_virtual_checked(Runtime &rt, AllegrexContext &ctx, u32 object, u32 message, u32 offset) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    return call_virtual(rt, ctx, object, offset, {object});
}
s32 signed_half(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
float bits_float(u32 bits) { return std::bit_cast<float>(bits); }
u32 float_bits(float value) { return std::bit_cast<u32>(value); }

// 0x088AD9E0 (a0 = object table, eight 0x44-byte entries): for every entry whose flag bit 0 (+0x84) is set, walk the path
// node (+0x98) along its 16-byte point records (the count at +0xC; a negative count indexes backwards) until the vector
// to the entry (entry +0x70) is on the node's side, then update the entry's direction (+0x80) and the shared vectors at
// base +8 / +0x3C / +0x48; when the projection test fails the entry's flag bit 0 is cleared.

// 0x08B6BAFC (a0 = y[2] out, f12 = x): the single-precision argument reduction of x modulo pi/2 (fdlibm
// __ieee754_rem_pio2f): y[0] + y[1] ~ x - n * pi/2, v0 = n (negated for a negative x).

// 0x088068B0 (a0 = result out, a1 = key, a2 = count, a3 = eight object pointers): with a count of 8 or more, query the objects
// through their virtual methods, build the record in the table at the +0x1C / +0x18 object (a 10-entry table of 24-byte records,
// +0xF0 into it when the first object's flag is set), find the record with the same (s2, s3) pair and the first one with a smaller
// word +8, shift the records up and insert the new one; then build the result (the index or -1) at sp and move it to a0.

// 0x088F6FC8 (a0 = projection object, a1 = key): load the object's matrices through the matrix-stack calls, copy its two 4x4
// rows sets to +0xC0 / +0xE4.. and derive the frustum fields: the near/far ratios (+0x130 / +0x134), the viewport extents
// (+0x110 .. +0x11C, +0x138 .. +0x144), the clamped integer sizes (+0x148 / +0x14C), the scales (+0x120 / +0x124) and the
// field of view in degrees (+0x128) with the aspect (+0x12C) when +0x14 is not zero.
static void body_088F6FC8(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    const u32 self = ctx.gpr[4];
    // s1 takes v0 in the delay slot of the next jal: the settings are 0x08AF2834's result.
    const u32 settings = call(rt, ctx, 0x08AF2834u, {ctx.gpr[5]});
    call(rt, ctx, 0x08B56A00u, {1u});
    call(rt, ctx, 0x08B567F4u, {self});
    call(rt, ctx, 0x08B56A00u, {0u});
    call(rt, ctx, 0x08B567F4u, {self + 0x40u});
    call(rt, ctx, 0x08B569A0u);
    call(rt, ctx, 0x08B563C0u);
    call(rt, ctx, 0x08B567F4u, {self + 0x80u});
    call(rt, ctx, 0x08B56940u);
    static const u32 kRowOffsets[8] = {0x00u, 0x10u, 0x20u, 0x30u, 0x04u, 0x14u, 0x24u, 0x34u};
    float rows[8];
    for (u32 i = 0u; i < 8u; ++i) rows[i] = float_at(rt, self + kRowOffsets[i]);
    for (u32 i = 0u; i < 8u; ++i) put_float(rt, self + 0xC0u + i * 4u, rows[i]);
    for (u32 i = 0u; i < 4u; ++i) put(rt, frame.at(0x10u + i * 4u), word(rt, 0x08C8A420u + i * 4u));
    call(rt, ctx, 0x08B569A0u);
    call(rt, ctx, 0x08B563C0u);
    call(rt, ctx, 0x08B5A7A8u, {frame.at(0u), frame.at(0x10u)});
    call(rt, ctx, 0x08B56940u);
    const float one = 1.0f;
    const float zero = 0.0f;
    const float f10 = float_at(rt, self + 0x28u);
    const float minus = f10 - one;
    put_float(rt, self + 0xF8u, float_at(rt, self + 0x44u));
    put_float(rt, self + 0xECu, float_at(rt, self + 0x40u));
    put_float(rt, self + 0xF0u, float_at(rt, self + 0x50u));
    put_float(rt, self + 0xF4u, float_at(rt, self + 0x60u));
    put_float(rt, self + 0xFCu, float_at(rt, self + 0x54u));
    put_float(rt, self + 0x100u, float_at(rt, self + 0x64u));
    put_float(rt, self + 0x104u, float_at(rt, self + 0x48u));
    put_float(rt, self + 0x108u, float_at(rt, self + 0x58u));
    put_float(rt, self + 0x10Cu, float_at(rt, self + 0x68u));
    put_float(rt, self + 0x130u, bits_float(0x3C23D70Au));
    put_float(rt, self + 0x134u, 1000.0f);
    if (!(minus == zero)) put_float(rt, self + 0x130u, float_at(rt, self + 0x38u) / minus);
    const float plus = f10 + one;
    if (!(plus == zero)) put_float(rt, self + 0x134u, float_at(rt, self + 0x38u) / plus);
    u32 width = word(rt, settings + 4u);
    u32 height = word(rt, settings + 8u);
    float width_f = static_cast<float>(static_cast<s32>(width));
    if (!(static_cast<s32>(width) > 0)) {
        width_f = one;
        width = 1u;
    }
    float height_f = static_cast<float>(static_cast<s32>(height));
    if (!(static_cast<s32>(height) > 0)) {
        height = 1u;
        height_f = one;
    }
    const float f21 = float_at(rt, self);
    float f15, f10b, f11, f8;
    const float near_scale = float_at(rt, self + 0x130u);
    if (f21 == zero) {
        f15 = zero;
        f10b = -1.0f;
        f11 = 1.0f;
        f8 = 2.0f;
    } else {
        const float base = float_at(rt, self + 0x20u);
        f11 = psp_mul(near_scale, base + one) / f21;
        f10b = psp_mul(base - one, near_scale) / f21;
        f8 = f11 - f10b;
        f15 = f10b + f11;
    }
    const float f20 = float_at(rt, self + 0x14u);
    float f13, f6, f7, f5;
    if (f20 == zero) {
        f6 = -1.0f;
        f7 = 1.0f;
        f5 = 2.0f;
        f13 = zero;
    } else {
        const float base = float_at(rt, self + 0x24u);
        f7 = psp_mul(near_scale, base + one) / f20;
        f6 = psp_mul(base - one, near_scale) / f20;
        f5 = f7 - f6;
        f13 = f6 + f7;
    }
    const float f4 = psp_mul(near_scale, width_f);
    put_float(rt, self + 0xE4u, float_at(rt, frame.at(4u)));
    put_float(rt, self + 0xE0u, float_at(rt, frame.at(0u)));
    put_float(rt, self + 0xE8u, float_at(rt, frame.at(8u)));
    put(rt, self + 0x148u, width);
    put(rt, self + 0x14Cu, height);
    put_float(rt, self + 0x114u, f15);
    put_float(rt, self + 0x11Cu, f13);
    put_float(rt, self + 0x110u, f8);
    put_float(rt, self + 0x118u, f5);
    put_float(rt, self + 0x120u, one);
    if (!(f4 == zero)) put_float(rt, self + 0x120u, f8 / f4);
    const float scaled_height = psp_mul(near_scale, height_f);
    put_float(rt, self + 0x124u, one);
    if (!(scaled_height == zero)) put_float(rt, self + 0x124u, f5 / scaled_height);
    put_float(rt, self + 0x138u, f10b);
    put_float(rt, self + 0x13Cu, f11);
    put_float(rt, self + 0x140u, f6);
    put_float(rt, self + 0x144u, f7);
    put_float(rt, self + 0x128u, 90.0f);
    put_float(rt, self + 0x12Cu, one);
    // v0 / v1 / f0 as the original leaves them here: the clamped sizes and 90.0.
    ctx.gpr[2] = height;
    ctx.gpr[3] = width;
    ctx.fpr[0] = 90.0f;
    if (f20 == zero) return;
    const float arc = call_keepf(rt, ctx, 0x08B65F0Cu, {}, {one / f20}).f0;
    const float doubled = arc + arc;
    const GuestResult degrees = call_keepf(rt, ctx, 0x08B70F28u, {}, {psp_mul(doubled, 180.0f)});
    const GuestResult divided = call_keepf(rt, ctx, 0x08B71720u, {degrees.v0, degrees.v1, 0x54442D18u, 0x400921FBu}, {});
    const float angle = call_keepf(rt, ctx, 0x08B71EC8u, {divided.v0, divided.v1}, {}).f0;
    put_float(rt, self + 0x128u, angle);
    put_float(rt, self + 0x12Cu, f21 / f20);
}

void func_088F6FC8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    // Prologue saves; the epilogue reloads them (a callee can change the frame through a pointer).
    put(rt, frame.at(0x20u), ctx.gpr[16]);
    put(rt, frame.at(0x28u), ctx.gpr[31]);
    put(rt, frame.at(0x24u), ctx.gpr[17]);
    put_float(rt, frame.at(0x34u), ctx.fpr[21]);
    put_float(rt, frame.at(0x30u), ctx.fpr[20]);
    body_088F6FC8(rt, ctx, frame);
    ctx.gpr[31] = word(rt, frame.at(0x28u));
    ctx.gpr[17] = word(rt, frame.at(0x24u));
    ctx.gpr[16] = word(rt, frame.at(0x20u));
    ctx.fpr[21] = float_at(rt, frame.at(0x34u));
    ctx.fpr[20] = float_at(rt, frame.at(0x30u));
}

// 0x088BF3BC (a0 = object, a1 = key, a2 = position out): add up the object's steering contributions (the rotated vector from
// 0x088BF1FC and 0x08B498AC, the +2.0 margins at +0x58 / +0x5C, a half step for the wheel pair), clamp the sum to the limits
// taken from the +0x2C record and move the value at +0x54 toward it by one step (params +0x88 times the world's +0x4F4), then
// add that value times the world's +0x28 / +0x2C direction to the two floats at a2. v0 is left as the world pointer.

// 0x088F381C (a0 = renderer, a1 = box record): build the four corners (fp = sp+0x68, 12 bytes each) of the rotated square of
// the record's +0x14 angle and +8 half size around the point at a1, load the record's matrix (+0x30) into sp+8 and test the
// corners against its plane (sp+8.. + sp+0x14): bit i of the mask is set for each corner behind it (the corner is projected
// through 0x088F32A4 into sp+0x98). All or none outside: draw the whole thing through 0x088F3254; a partial mask clips
// the edges (0x088F3304 interpolation + 0x088F3400) and draws the clipped polygons (0x088F3484 / 0x088F3564 / 0x088F2F90).

// The `lw v0, offset(table); jalr v0` virtual call: the callee starts with v0 = its own address.
GuestResult call_virtual_target(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 function = word(rt, word(rt, object) + offset);
    ctx.gpr[2] = function;
    return call_keepf(rt, ctx, function, arguments, {});
}

// 0x0888C750 (a0 = manager, a1 = key, a2 = u16 id list, a3 = count, t0 = mode byte, t1 = flag byte): when the manager's
// 0x088D4C50 check is zero, first activate every listed object (virtual +0x1C then +0x18 / +0x14 by the flag); then for each id
// (stopping after the first one that reaches the report branch) look the entry up, pick the code (0x23..0x25 from the
// limit tests, -1, or the lookup) and queue an 0x14-byte record {0xD, -, id, code, mode, 0x088DB2C8(id)} through 0x088936A4.

// 0x0888619C (a0 = object, a1 = handler table, a2 = key, a3 = entity): refresh the object from the entity's records when both
// object words +0x40 / +0x44 are set. Pending bit 12 of +0x78 is cleared after the 0x0886B120 / 0x0886BAEC checks; the record
// with tag 3 must have bit 3 of its +4 word; the tag 4 record updates 0x08B4E9E0; the tag 5 record picks the slot (object +0x2B0 +
// 6 * index) whose two halfwords are filled from the controller's string table (0x08CDD048..0x08CDD050) the first time, and
// whose positions (object +0x174 .. +0x180) are read back; then the object's flags are cleared, its transform rebuilt and the
// three handlers of the tag 3 record (+0, +4 bits) called.

// 0x089A2C00 (a0 = phase, a1 = id): the module's event handler. Phase 1 with id 0xFFFF registers the module: 0x08B28DCC, the
// handlers through 0x08B2095C / 0x08A92114 / 0x0897D534 and fourteen name/handler pairs through 0x08BF5AC0, each pair read from
// the table at 0x08C8C580 (8 bytes) into the frame; phase 0 with id 0xFFFF tail-calls 0x08B28DC4 to unregister. v0 is 0xFFFF
// when the id is not 0xFFFF, 1 for another phase.

// 0x08AE991C (a0 = {first, last} index pair, a1 = minimum level, a2 = key, a3 = mode, t0 = minimum match count): look through
// the 56-byte records of the pool at word 0x08D40A3C in [first, last] (a record is live when bit 0 of its byte +4 is set and
// its word +8 equals the key). Mode 0 / 1: pick the live match whose halfword +6 is >= / > the level, preferring the
// largest halfword then the largest word +0xC, and answer its word +0; mode 2: count the matches and those at or above the
// level and answer the word +0 of a pseudo-random one (0x08AD9E2C modulo the count). Too few matches answer
// 0x08AE9798(a0, level); every failure answers -1, logging through 0x08AD83B8 when the flag at 0x08CDFB3C allows.

// 0x08874820 (a0 = object, a1 = key, a2 = spec string): when bit 0 of the halfword +0x26 of the record at a0 + 0xC is set, build a fresh 0x28-byte holder (vtable 0x08CBFC10) with its 16-byte reference block, swap it into the shared
// pointer at a0 + 0xC (releasing the old block: strong then weak count, virtual +8 / +0xC when they reach zero), then split the
// spec "prefix:body%tail" at its last ':' and last '%', and fill the record at +0xC: flags |= 0x10000, +8 = 0x0886B0A4(key),
// +4 = 0x0886B0C8(key, 0), kind byte +0x24 (1, or 2 with a tail), and the two names through 0x08B35F60 / 0x08B945C4 at
// +0xC / +0x10. Finishes with 0x08B98FB8(a0 + 0xC) and 0x0886BC14(key); v0 = 1.

// A virtual call behind the compiler's null check (handler 0x08A5BB7C(message) when the object is null): the callee is
// vtable[offset] of `object`, the arguments are the caller's, v0 holds the callee's address at the call.
GuestResult call_virtual_args(Runtime &rt, AllegrexContext &ctx, u32 object, u32 message, u32 offset,
                              std::initializer_list<u32> arguments) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 function = word(rt, word(rt, object) + offset);
    ctx.gpr[2] = function;
    return call_keepf(rt, ctx, function, arguments, {});
}

// 0x0883ED54 (a0 = result out, a1 = mode, a2 = list holder {+0 = source, +4 = names}): with a mode of 2 or more, read the
// names object (+4) and each entry of the source (+0) as strings (vtable +0x84), parse the entry's text with 0x08930170 into
// a pair of words (-1/-1 entries are dropped) and hand the pairs and the name count to 0x0893156C; on success convert each
// pair (0x0884CC18) into the names object's array slot. The temporaries (string reps released through 0x08B60804 /
// 0x08B8542C, the two work arrays) are freed, and the string at sp+8 moves to the result.

} // namespace
} // namespace new_batch_main_125_s1
} // namespace gt::game

#define NEW125(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_125_s1::name, gt::ReturnKind::kind)
NEW125(0x088F6FC8u, func_088F6FC8, Void);
