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
// FPU ops with the asm's operand order (fs first): on x86 two NaN inputs give the first operand's payload.
inline float fadd_o(float a, float b) { asm("addss %1, %0" : "+x"(a) : "x"(b)); return a; }
inline float fsub_o(float a, float b) { asm("subss %1, %0" : "+x"(a) : "x"(b)); return a; }
inline float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    asm("mulss %1, %0" : "+x"(a) : "x"(b)); return a;
}

static void body_08B6BAFC(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    const u32 out = ctx.gpr[4];
    const float x = ctx.fpr[12];
    const u32 sign_bits = float_bits(x);
    const s32 signed_bits = static_cast<s32>(sign_bits);
    const s32 abs_bits = static_cast<s32>(sign_bits & 0x7FFFFFFFu);
    auto finish = [&](u32 result) { ctx.gpr[2] = result; };
    if (!(0x3F490FD8 < abs_bits)) {
        put_float(rt, out, x);
        put(rt, out + 4u, 0u);
        finish(0u);
        return;
    }
    if (!(0x4016CBE3 < abs_bits)) {
        // |x| <= 3 pi / 4
        if (signed_bits <= 0) {
            float reduced = fadd_o(x, float_at(rt, 0x08CB6488u));
            if ((static_cast<u32>(abs_bits) & ~15u) == 0x3FC90FD0u) {
                float t = fadd_o(reduced, float_at(rt, 0x08CB6490u));
                const float tail = float_at(rt, 0x08CB6494u);
                const float head = fadd_o(t, tail);
                put_float(rt, out, head);
                put_float(rt, out + 4u, fadd_o(fsub_o(t, head), tail));
            } else {
                const float tail = float_at(rt, 0x08CB648Cu);
                const float head = fadd_o(reduced, tail);
                put_float(rt, out, head);
                put_float(rt, out + 4u, fadd_o(fsub_o(reduced, head), tail));
            }
            finish(0xFFFFFFFFu);
            return;
        }
        float reduced = fsub_o(x, float_at(rt, 0x08CB6488u));
        if ((static_cast<u32>(abs_bits) & ~15u) == 0x3FC90FD0u) {
            const float t = fsub_o(reduced, float_at(rt, 0x08CB6490u));
            const float tail = float_at(rt, 0x08CB6494u);
            const float head = fsub_o(t, tail);
            put_float(rt, out, head);
            put_float(rt, out + 4u, fsub_o(fsub_o(t, head), tail));
        } else {
            const float tail = float_at(rt, 0x08CB648Cu);
            const float head = fsub_o(reduced, tail);
            put_float(rt, out, head);
            put_float(rt, out + 4u, fsub_o(fsub_o(reduced, head), tail));
        }
        finish(1u);
        return;
    }
    if (!(0x43490F80 < abs_bits)) {
        // medium: n = (int)(|x| * 2/pi + 0.5)
        const float magnitude = call_keepf(rt, ctx, 0x08B663A4u, {}, {x}).f0;
        const float scaled = fadd_o(fmul_o(magnitude, float_at(rt, 0x08CB6498u)), float_at(rt, 0x08CB649Cu));
        const s32 n = static_cast<s32>(ctx.fpu_float_to_word_ct<1u>(scaled));
        const float fn = static_cast<float>(n);
        float r = fadd_o(magnitude, fmul_o(fn, float_at(rt, 0x08CB64A0u)));
        float w = fmul_o(fn, float_at(rt, 0x08CB648Cu));
        float high = 0.0f;
        const s32 exponent_x = abs_bits >> 23;
        bool refine = true;
        if (n < 0x20) {
            const u32 table = word(rt, 0x08C96550u + (static_cast<u32>(n) << 2) - 4u);
            if ((static_cast<u32>(abs_bits) & ~0xFFu) != table) {
                put_float(rt, out, fsub_o(r, w));
                refine = false;
            }
        }
        float f4 = r;
        float f3 = w;
        if (refine) {
            high = fsub_o(r, w);
            put_float(rt, out, high);
            const s32 diff = exponent_x - static_cast<s32>((float_bits(high) >> 23) & 0xFFu);
            if (diff >= 9) {
                const float c1 = fmul_o(fn, float_at(rt, 0x08CB6490u));
                const float c2 = fmul_o(fn, float_at(rt, 0x08CB6494u));
                const float t = fsub_o(r, c1);
                f4 = t;
                f3 = fsub_o(c2, fsub_o(fsub_o(r, t), c1));
                const float second = fsub_o(t, f3);
                put_float(rt, out, second);
                const s32 diff2 = exponent_x - static_cast<s32>((float_bits(second) >> 23) & 0xFFu);
                if (diff2 >= 0x1A) {
                    const float d1 = fmul_o(fn, float_at(rt, 0x08CB64A4u));
                    const float d2 = fmul_o(fn, float_at(rt, 0x08CB64A8u));
                    f4 = fsub_o(t, d1);
                    f3 = fsub_o(d2, fsub_o(fsub_o(t, f4), d1));
                    put_float(rt, out, fsub_o(f4, f3));
                }
            }
        }
        const float y0 = float_at(rt, out);
        const float y1 = fsub_o(fsub_o(f4, y0), f3);
        put_float(rt, out + 4u, y1);
        s32 result = n;
        if (signed_bits < 0) {
            put_float(rt, out, -y0);
            put_float(rt, out + 4u, -y1);
            result = -n;
        }
        finish(static_cast<u32>(result));
        return;
    }
    if (!(0x7F7FFFFF < abs_bits)) {
        // large: split into three 24-bit chunks and use the kernel
        const s32 exponent = (abs_bits >> 23) - 0x86;
        const u32 scaled_bits = static_cast<u32>(abs_bits) - (static_cast<u32>(exponent) << 23);
        float rest = bits_float(scaled_bits);
        const float shift = float_at(rt, 0x08CB64ACu);
        for (u32 i = 0u; i < 2u; ++i) {
            const float whole = static_cast<float>(static_cast<s32>(ctx.fpu_float_to_word_ct<1u>(rest)));
            rest = fmul_o(fsub_o(rest, whole), shift);
            put_float(rt, frame.at(i * 4u), whole);
        }
        put_float(rt, frame.at(8u), rest);
        u32 cursor = frame.at(8u);
        u32 length = 3u;
        while (float_at(rt, cursor) == 0.0f) {
            cursor -= 4u;
            --length;
        }
        const u32 result = call(rt, ctx, 0x08B6D6B4u, {frame.at(0u), out, static_cast<u32>(exponent), length, 2u, 0x08C96238u});
        if (signed_bits < 0) {
            put_float(rt, out, -float_at(rt, out));
            put_float(rt, out + 4u, -float_at(rt, out + 4u));
            finish(0u - result);
        } else {
            finish(result);
        }
        return;
    }
    // Inf or NaN
    const float nan = fsub_o(x, x);
    put_float(rt, out, nan);
    put_float(rt, out + 4u, nan);
    finish(0u);
}

void func_08B6BAFC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    body_08B6BAFC(rt, ctx, frame);
    ctx.gpr[31] = word(rt, frame.at(0x1Cu));
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}

// 0x088068B0 (a0 = result out, a1 = key, a2 = count, a3 = eight object pointers): with a count of 8 or more, query the objects
// through their virtual methods, build the record in the table at the +0x1C / +0x18 object (a 10-entry table of 24-byte records,
// +0xF0 into it when the first object's flag is set), find the record with the same (s2, s3) pair and the first one with a smaller
// word +8, shift the records up and insert the new one; then build the result (the index or -1) at sp and move it to a0.

// 0x088F6FC8 (a0 = projection object, a1 = key): load the object's matrices through the matrix-stack calls, copy its two 4x4
// rows sets to +0xC0 / +0xE4.. and derive the frustum fields: the near/far ratios (+0x130 / +0x134), the viewport extents
// (+0x110 .. +0x11C, +0x138 .. +0x144), the clamped integer sizes (+0x148 / +0x14C), the scales (+0x120 / +0x124) and the
// field of view in degrees (+0x128) with the aspect (+0x12C) when +0x14 is not zero.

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
NEW125(0x08B6BAFCu, func_08B6BAFC, Word);
