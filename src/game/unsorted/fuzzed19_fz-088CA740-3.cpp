// New batch, main session 1018: hand-written structured C from `tools/disasm`, not gated here.
//   0x0897BC08: push_back(true) on the bit vector at self + 0x74, then the trailing-set-bit loop (an earlier body sits
//               unregistered in hot_batch_117.cpp; this one fixes the argument registers of the notify calls and v1).
//   0x08B04000: two passes over an object's 240-byte elements (see func_08B04000 below).
//   0x088CA740: the basis/sampling step for the object at self+0xC (see func_088CA740 below).
// Skipped, not written (unsure): 0x08874C04 (0x240-byte frame, three inline string buffers, inline vtables, ll/sc
// reference counting and eight constructor calls), 0x088CCE44 (a float state machine whose vtable answers drive two
// scales), 0x088D351C (reads $f22 before any definition: the caller's value would have to be modelled).
// The float registers the original saves around its body (f20, f21) need no model: it restores them and this file never
// writes them. Same for s0-s7, fp and the VFPU.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1018_f19 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose argument registers are set the way the original sets them before its `jal`: a callee that reads a
// register the call does not pass sees what an earlier, different call left there (batches 93/96).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
             std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The same, keeping v1 (a 64-bit answer split over the pair: the caller stores both halves).
u32 call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
              std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: at the `jalr` v1 holds the vtable and v0 the target.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<s32>(static_cast<std::int16_t>(half_at(rt, address))); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }
// MIPS `ins rt, rs, pos, size`: `size` bits of `value` replace the field at `pos` of `target`.
u32 insert_bits(u32 target, u32 value, unsigned pos, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((value << pos) & mask);
}

// 0x0897BEEC: the bit at (end offset - 1) of the vector whose end word pointer is end_ptr. The original's signed
// divide-by-32 idiom: for a negative index (an offset of 0) the word is the end word itself and the bit 31.
bool bit_before_end(Runtime &rt, u32 end_ptr, u32 end_offset) {
    const s32 previous = signed_of(end_offset) - 1;
    s32 words = previous < 0 ? signed_of(end_offset) + 0x1E : previous;
    words >>= 5;
    const u32 bit = static_cast<u32>(previous) & 0x1Fu;
    return ((word(rt, end_ptr + static_cast<u32>(words) * 4u) >> bit) & 1u) != 0u;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x0897BC08 (a0 = self): push_back(true) on the bit vector at self + 0x74 {begin word pointer +0, begin offset +4, end
// word pointer +8 (self + 0x7C), end offset +0xC (self + 0x80), capacity word pointer +0x10}, after func_0897BB18(self,
// func_089D5B30()). With room the bit at the end iterator is set and the iterator steps; full, a block of 2 x size + 31
// bits (63 when empty, rounded down to words; func_08A5BC20(bytes, 4)) takes the bits copied one by one, the new bit and
// the tail, the old block is released (func_08A5BC54) and the members updated. Then, while the bit before the end is
// set: func_0897B6E4(self) and func_0897B800(self), by the byte at +0x88 func_08979C60 / func_08977318(self) and
// func_0897BB68(self), then func_08B1A844(self). When it is clear the end iterator steps back, the announcement runs
// again and, for an empty vector, func_08978574(self) decides on the tail jump to func_0897851C(self). v0 = the begin
// word pointer, v1 = the end word pointer.

// ---------------------------------------------------------------------------------------------------------------
// 0x08B04000 (a0 = the object): two passes. (1) From the signed index at +0x1C, walk the 240-byte elements of the array
// the pointer at +0x24 holds (next index at +0xE8, negative ends): each element whose halfword at +0xE2 lacks 0x80 is
// handed to 0x08B00DF0 and, unless its flags say otherwise (bit 2 set, bit 0x4000 set, and bit 14 of the 6-byte table
// entry at +0x7C + 6*(+0xEA) set), the element's flags lose bit 14. (2) For the slot at +0xC0, the index list
// [0x2C, 0x30): each later element is compared by its float at +0x98 + 4*slot against the current element's at
// +0xA4 + 4*slot and, unless a flag or a predicate says otherwise, merged (0x08AFD540, 0x08AFFA70, the two virtuals at
// +0xDC's slot 8); the round closes with 0x08B02FD4's report and 0x08B00E90. The cursor advances one index per round.
// v0 = the final cursor, 0 on an early out, else 0x08B0151C's answer.

// ---------------------------------------------------------------------------------------------------------------
// 0x088CA740 (a0 = self, a1 = four output vectors, a2 = flag byte, f12 = scale): the basis/sampling step for the object
// at self+0xC. The flag picks one of two virtual asks (slot 0x18, argument 9 then 2, or 8 then 1) whose answers select
// `mode` (s6) and `variant` (s7); both fall back to 6/5. 0x088CA2BC samples with (mode, the 64-bit pair at self+0x30,
// two frame vectors, 0.0 and 1.0 + scale) twice, its answers carried back into self+0x30; 0x088C969C closes on two of
// the vectors. The frame gets two matrices, transformed by vec_c (0x08B4A8D4) and normalized, so is vec_b; their cross
// product fills the first row of the matrix the four output vectors go through (0x08B4A774). v0 = that last call's.
void func_088CA740(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];      // s3
    const u32 out = ctx.gpr[5];       // s4: four 16-byte vectors
    u32 flag = ctx.gpr[6] & 0xFFu;    // s5
    const float scale = ctx.fpr[12];  // f21
    GuestFrame frame(ctx, 0xF0u);
    const u32 vec_a = frame.at(0x10u);  // s1
    const u32 vec_b = frame.at(0x40u);  // s2
    const u32 vec_c = frame.at(0x20u);  // s0
    // 0x088CA77C: the mode, from the object at self+0xC and its virtual slot 0x18.
    u32 mode;
    u32 variant;
    if (flag != 0u) {
        const u32 object = word(rt, self + 0xCu);
        if (call_virtual(rt, ctx, object, 0x18u, {object, 9u}) != 0u) {
            mode = 9u;
            variant = 8u;
        } else if (call_virtual(rt, ctx, word(rt, self + 0xCu), 0x18u, {word(rt, self + 0xCu), 2u}) != 0u) {  // reloaded
            mode = 2u;
            variant = 1u;
        } else {
            mode = 6u;
            variant = 5u;
        }
    } else {
        const u32 object = word(rt, self + 0xCu);
        if (call_virtual(rt, ctx, object, 0x18u, {object, 8u}) != 0u) {
            mode = 8u;
            variant = 7u;
        } else if (call_virtual(rt, ctx, word(rt, self + 0xCu), 0x18u, {word(rt, self + 0xCu), 1u}) != 0u) {  // reloaded
            mode = 1u;
            variant = 0u;
        } else {
            mode = 6u;
            variant = 5u;
        }
    }
    ctx.fpr[13] = scale;  // the ask's branch delay slot: everything after sees f13 = f21
    // 0x088CA828: the first sample, the 64-bit pair at self+0x30 as its a2/a3, floats (0.0, scale).
    u32 low = call_pair(rt, ctx, 0x088CA2BCu,
                        {self, mode, word(rt, self + 0x30u), word(rt, self + 0x34u), vec_a, vec_b}, {0.0f, scale});
    u32 high = ctx.gpr[3];
    put(rt, self + 0x30u, low);
    put(rt, self + 0x34u, high);
    // 0x088CA858: the second sample, same pair as its answer, floats (0.0, scale + 1.0), no second output vector.
    low = call_pair(rt, ctx, 0x088CA2BCu, {self, mode, low, high, vec_c, 0u}, {0.0f, scale + 1.0f});
    high = ctx.gpr[3];
    put(rt, self + 0x30u, low);
    put(rt, self + 0x34u, high);
    // 0x088CA888: the two closing calls, on vec_a and vec_c.
    low = call_pair(rt, ctx, 0x088C969Cu, {self, mode, low, high, vec_a});
    high = ctx.gpr[3];
    put(rt, self + 0x30u, low);
    put(rt, self + 0x34u, high);
    low = call_pair(rt, ctx, 0x088C969Cu, {self, mode, low, high, vec_c});
    high = ctx.gpr[3];
    put(rt, self + 0x30u, low);
    put(rt, self + 0x34u, high);
    // 0x088CA8C0: the frame matrix at sp: row 0 = vec_a with w 1.0, row 1 = vec_a itself with w 1.0, row 2 = vec_c
    // with w 1.0; sp+0x4C is cleared, then matrix x vec_c in place.
    put_float(rt, frame.at(0x00u), float_at(rt, vec_a));
    put_float(rt, frame.at(0x04u), float_at(rt, vec_a + 4u));
    put_float(rt, frame.at(0x08u), float_at(rt, vec_a + 8u));
    put_float(rt, frame.at(0x0Cu), 1.0f);
    put_float(rt, frame.at(0x1Cu), 1.0f);
    put_float(rt, frame.at(0x2Cu), 1.0f);
    put(rt, frame.at(0x4Cu), 0u);
    call_set(rt, ctx, 0x08B4A8D4u, {frame.at(0u), frame.at(0u), vec_c});
    put_float(rt, frame.at(0x1Cu), 1.0f);  // 0x088CA910: rewritten after the call
    // 0x088CA904: the result's first three lanes become a vector at sp+0x30, normalized (0x08B4A744 gives its squared
    // length, 0x08B4A6A0 scales it by 1 / sqrt of that).
    put_float(rt, frame.at(0x30u), float_at(rt, frame.at(0x00u)));
    put_float(rt, frame.at(0x34u), float_at(rt, frame.at(0x04u)));
    put_float(rt, frame.at(0x38u), float_at(rt, frame.at(0x08u)));
    put(rt, frame.at(0x3Cu), 0u);
    call_set(rt, ctx, 0x08B4A744u, {frame.at(0x30u)});
    const float length_a = std::sqrt(ctx.fpr[0]);
    call_set(rt, ctx, 0x08B4A6A0u, {frame.at(0x30u)}, {1.0f / length_a});
    // 0x088CA93C: vec_b normalized the same way (its w cleared).
    put(rt, frame.at(0x4Cu), 0u);
    call_set(rt, ctx, 0x08B4A744u, {vec_b});
    const float length_b = std::sqrt(ctx.fpr[0]);
    call_set(rt, ctx, 0x08B4A6A0u, {vec_b}, {1.0f / length_b});
    // 0x088CA958: the cross product of vec_b and the normalized vector.
    call_set(rt, ctx, 0x08B4A82Cu, {frame.at(0x60u), vec_b, frame.at(0x30u)});
    // 0x088CA968: the matrix the output vectors go through at sp+0x70: cross (w 0), vec_b, the normalized vector and
    // vec_a; the copy at sp+0x50 repeats the cross row and leaves sp+0x60 as the call wrote it.
    put_float(rt, frame.at(0x80u), float_at(rt, vec_b));
    put_float(rt, frame.at(0x84u), float_at(rt, vec_b + 4u));
    put_float(rt, frame.at(0x88u), float_at(rt, vec_b + 8u));
    put_float(rt, frame.at(0x8Cu), float_at(rt, vec_b + 0xCu));
    put_float(rt, frame.at(0x90u), float_at(rt, frame.at(0x30u)));
    put_float(rt, frame.at(0x94u), float_at(rt, frame.at(0x34u)));
    put_float(rt, frame.at(0x98u), float_at(rt, frame.at(0x38u)));
    put_float(rt, frame.at(0x9Cu), float_at(rt, frame.at(0x3Cu)));
    put_float(rt, frame.at(0xA0u), float_at(rt, vec_a));
    put_float(rt, frame.at(0xA4u), float_at(rt, vec_a + 4u));
    put_float(rt, frame.at(0xA8u), float_at(rt, vec_a + 8u));
    put_float(rt, frame.at(0xACu), float_at(rt, vec_a + 0xCu));
    const float cross_x = float_at(rt, frame.at(0x60u));
    const float cross_y = float_at(rt, frame.at(0x64u));
    const float cross_z = float_at(rt, frame.at(0x68u));
    put_float(rt, frame.at(0x70u), cross_x);
    put_float(rt, frame.at(0x74u), cross_y);
    put_float(rt, frame.at(0x78u), cross_z);
    put(rt, frame.at(0x7Cu), 0u);
    put_float(rt, frame.at(0x50u), cross_x);
    put_float(rt, frame.at(0x54u), cross_y);
    put_float(rt, frame.at(0x58u), cross_z);
    put(rt, frame.at(0x5Cu), 0u);
    // 0x088CA978: `movn s5, s5 ^ 1, (variant < 2)`: the two variants under 2 swap the template.
    ctx.gpr[2] = flag ^ 1u;           // xori v0: left in v0/v1 for the calls below
    ctx.gpr[3] = variant < 2u ? 1u : 0u;  // sltiu v1
    if (variant < 2u) flag ^= 1u;
    // 0x088CA9FC: the four vectors, then the matrix on each of them in place.
    const float two = 2.0f;
    const u32 second = out + 0x10u;  // s1
    const u32 third = out + 0x20u;   // s2
    const u32 fourth = out + 0x30u;  // s3
    if (flag != 0u) {
        put(rt, out, 0u);
        put_float(rt, out + 4u, 1.0f);
        put(rt, out + 8u, 0u);
        put_float(rt, out + 0xCu, 1.0f);
        put_float(rt, second, 1.0f);
        put_float(rt, second + 4u, 1.0f);
        put(rt, second + 8u, 0u);
        put_float(rt, second + 0xCu, 1.0f);
        put_float(rt, third, 1.0f);
        put_float(rt, third + 4u, two);
        put(rt, third + 8u, 0u);
        put_float(rt, third + 0xCu, 1.0f);
        put(rt, fourth, 0u);
        put_float(rt, fourth + 4u, two);
        put_float(rt, fourth + 0xCu, 1.0f);
        put(rt, fourth + 8u, 0u);
    } else {
        put(rt, out, 0u);
        put_float(rt, out + 4u, 1.0f);
        put(rt, out + 8u, 0u);
        put_float(rt, out + 0xCu, 1.0f);
        put_float(rt, second, -1.0f);
        put_float(rt, second + 4u, 1.0f);
        put(rt, second + 8u, 0u);
        put_float(rt, second + 0xCu, 1.0f);
        put_float(rt, third, -1.0f);
        put_float(rt, third + 4u, two);
        put(rt, third + 8u, 0u);
        put_float(rt, third + 0xCu, 1.0f);
        put(rt, fourth, 0u);
        put_float(rt, fourth + 4u, two);
        put(rt, fourth + 8u, 0u);
        put_float(rt, fourth + 0xCu, 1.0f);
    }
    call_set(rt, ctx, 0x08B4A774u, {out, frame.at(0x70u), out});
    call_set(rt, ctx, 0x08B4A774u, {second, frame.at(0x70u), second});
    call_set(rt, ctx, 0x08B4A774u, {third, frame.at(0x70u), third});
    call_set(rt, ctx, 0x08B4A774u, {fourth, frame.at(0x70u), fourth});
}

} // namespace
} // namespace new_batch_main_1018_f19
} // namespace gt::game

#define NEW1018(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1018_f19::name, gt::ReturnKind::kind)
NEW1018(0x088CA740u, func_088CA740, Word);
