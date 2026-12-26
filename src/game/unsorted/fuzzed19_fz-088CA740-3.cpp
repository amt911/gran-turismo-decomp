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

} // namespace
} // namespace new_batch_main_1018_f19
} // namespace gt::game

#define NEW1018(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1018_f19::name, gt::ReturnKind::kind)
