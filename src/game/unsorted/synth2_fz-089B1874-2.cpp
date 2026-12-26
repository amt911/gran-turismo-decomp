// Main-session batch 1022: five long functions (277-283 instructions) drafted before and either mismatched in the gate or never
// pinned down, written as structured C from `tools.disasm` (every branch target read, the delay slot of a `jal` / `jalr` as
// "before the call" and a `bnel` / `beql` / `bgtzl` delay slot as "only when the branch is taken"). Drafted, not verified: no gate
// ran on them here. Role words in the comments describe access shapes; none of them is a game name.
//
//   func_088C22C8 (per-frame state update)   func_0891ABC4 (steering floats)   func_089B1874 (filter + merge of two pointer lists)
//   func_08BCD6A8 (destructor of a composite)   func_08C21D48 (splices counted-pointer sequences)
//
// Written from the old drafts of commit 720e308 (0x088C22C8 / 0x0891ABC4 / 0x08C21D48 / 0x08BCD6A8) where they existed, each one
// re-read against the asm: 0x088C22C8 had the AND/OR of the 0x088BF760 reset path inverted (the reset runs when byte 0x25 is set
// AND bit 1 of the state halfword is clear, not when either holds) and let v0 of the two early returns be the last call's instead
// of the tail byte; 0x08BCD6A8 had no plain return for the owner's second release (it tail-called address 0 when the block at
// owner+0x38 was null); 0x0891ABC4 and 0x08C21D48 only needed the argument registers the callees read (0x08BFB9D8 takes the
// element's address in a2, 0x08A5BC20 the alignment in a1) and the f20/f24 roles kept straight.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15): `call_set`
// writes them to ctx like the original and the ones it leaves alone keep the caller's value; `call_setf` also passes the float
// registers. The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so
// there is no SavedRegs. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path; the dead
// stack is not reproduced, the frames that callees read or write are (`GuestFrame`, offsets as in the original).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace new_batch_main_1022_s2 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction
// sees, and a callee that sets no v0 hands the previous one on to the code after it.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                             std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                               std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                              std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// The same with float registers too (f12-f15), for the callees that take floats.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                             std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// The virtual call the way the compiler issues it: v1 = the object's vtable (object[0]), v0 = the slot's function, then jalr v0.
inline GuestResult call_virtual_full(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object,
                                     std::uint32_t offset, std::initializer_list<std::uint32_t> arguments) {
    const std::uint32_t table = word(rt, object);
    const std::uint32_t function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments, {});
}
inline std::uint32_t call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object,
                                  std::uint32_t offset, std::initializer_list<std::uint32_t> arguments) {
    return call_virtual_full(rt, ctx, object, offset, arguments).v0;
}

inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(value));
}
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
// `lb` / `lbu` / `lhu` and the `sra` / `sltu` the original uses: signed where the asm is signed.
inline std::int32_t signed_byte(psprecomp::Runtime &rt, std::uint32_t address) {
    return static_cast<std::int8_t>(rt.memory().load8(address));
}
inline std::uint32_t shift_right_arithmetic(std::uint32_t difference, unsigned bits) {
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(difference) >> bits);
}
inline float f32(std::uint32_t bits) { return std::bit_cast<float>(bits); }
inline std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }

// The reference-count steps of the shared-object holder: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful `sc`, then
// `addiu v0, zero, 1` in the delay slot); true when the old value was 1 (the count reached zero).
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old == 1u;
}
// The release the original repeats: the strong counter at +4 down; when it was 1 the vtable word at +8 runs with the object, then
// the weak counter at +8 down; when that was 1 the vtable word at +0xC runs. A null object does nothing.
inline void release_counted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_virtual(rt, ctx, object, 8u, {object});
    if (!count_down(rt, ctx, object + 8u)) return;
    (void)call_virtual(rt, ctx, object, 0xCu, {object});
}

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088C22C8 (a0 = self): the per-frame state update. 0x088BCA5C(self) runs first; the state block at self+0x24 has a mode byte at
// +0xA5: 7 and 9 only run 0x088BD0C4(self, 0.0) and answer with its v0. With the signed byte at word(self+8)+3 set the object is
// ended (a value of 2 runs 0x088C4BB0(self)). Otherwise the mode picks the work: mode 0 asks the member at self+0x1C for index 7 and
// reports an answer different from the byte at state+0x10 through 0x088BF94C. Modes 1/2/4/5 look an entry up with
// 0x088DF13C(word(self+0xC), word(self+0x10)); when its byte +0x25 is set and bit 1 of the state halfword at +2 is clear, the reset
// path raises byte 0x52 to 0x78, sets the bit and reports the member's virtual word 0x24 through 0x088BF94C. Every other answer of
// that look-up goes to the dispatch: the byte at state+0x10 (kind) picks the branch, kind 7 asks the member's virtual words 0x18
// with 3 / 0x24 with 3-or-6 (modes 2 / 4) or 0x088BF760 then word 0x24 (modes 1 / 5), reports through 0x088BF94C and, unless the
// answer was 3, through 0x088BF978(6, 0, self); any other kind asks word 0x18 for 7 and, when that is clear and word 0x18 for 3 is
// not, reports through 0x088BF978(3, 1, self) when byte word(self+8)+0x69E is 4 and the kind is not 3 or 4. Then 0x088BEC3C(self)
// (its f0 kept), bit 0 of word(self+0x2C) cleared when byte state+0x12 is set, 0x088BC21C(self), four lane records (0x0894268C with
// word(self+4), the lane and byte word(self+8)+0x70+lane*0x118+0xE9) summed, and the ratio (float word(self+8)+0x720 over a quarter
// of that sum, absolute) goes through 0x088BFE70 / 0x088C0738 / 0x088C10B0 / 0x088BE248 / 0x088BC000 / 0x088C12B0. The two early
// exits answer 4 / 0 (the tail byte the original loads into v0), the end of the chain its last call's v0.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0891ABC4 (a0 = self, a1 = other): the steering update. The float holder at self+0x1F8 answers three values (0x0891A698,
// 0x0891A874, 0x0891A864). With the kind word at self+0x1FC equal to 1, 3 or 4 the controller from 0x089260F4(self) is asked for
// three floats (its virtual word 0x30 with 0 / 4 / 8) and seven indices (word 0x28 with 0x19, 0x1A, 1, 2, 3, 4, 8): the byte at
// holder+0x29 picks -2.0 / 0.7 or -0.2 / 0.2 for the two accumulators, indices 1 / 2 / 3 / 4 add +-1, 0x19 / 0x1A pass an
// accumulator through 0x08B66684, index 8 flips the byte at holder+0x29, the third float scaled by 0x3C8EFA35 (degrees to radians)
// joins the third accumulator, and the first goes to float(self+0x200). Kind 2 skips all that. Any other kind takes the other
// branch: the float at self+0x200 is fed to 0x088D2BC8(word(other+0x61C)) and stored back, 0x088DA460(other) half of it is the
// step the first accumulator moves by (subtracting while the stored value is under half a step), then it relaxes toward the stored
// value by the factor at self+0x204. Both branches end with 0x0891A6A0(holder, f21, f22) / 0x0891A87C(holder, f23) and
// 0x0891A884(holder, f12, f13, f14) with the constants kind 3 and 4 pick (0 otherwise), other stored at holder+8,
// 0x0892632C(holder, self+0x10), and 0x08B4A774(self+0x1E4, self+0x10, sp) with a {0, 0, 0, 1.0} record; v0 is that last call's.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08BCD6A8 (a0 = self): the destructor of a composite object. The object's vtable word goes in at +0, its owner at +4 is asked
// through 0x08B34888, its case byte at +0x30 set around 0x08B34B2C while a word at +0x2C is not zero, 0x08B34B24 runs, the member
// at +0x540 goes through 0x08BBC0A0, the counted object at +0x53C and the pair at +0x528 / +0x52C are released (the pair through
// its own virtual word 0), five more vtable words go in at +0x74 / +0x70 (+0x74 twice) / +0x6C / +0x3C and the counted objects at
// +0x38 / +0x2C / +0x1C / +0x14 / +0xC are released (self+4 is the owner word, reloaded for the next 0x08B34888, not a
// counted object). 0x08B34888(owner) runs again, and the closing step depends on the owner's
// word at +0x2C: nonzero counts it down and, when it reaches zero, hands the block at +0x34 / +0x38 out and releases it after
// 0x08B34B24 (a nonzero +0x30 byte runs 0x08B34C1C first); a nonzero block word at +0x38 is then called through its virtual word 0
// with the released block as a1. When that block is null the object is tail-called into 0x08B64654(owner); otherwise its vtable word
// 0 is the tail target with (block, released). A zero +0x2C releases the owner's block the same way, runs 0x08B28BE0(owner) and
// tail-calls 0x08B64654(owner).

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08C21D48 (a0 = self, a1 = argument): splices a sequence of counted pointers to the length at self+8. 0x08A6158C(argument) gives
// the source (its word 0 dereferenced through virtual word 0x78), 0x08A6159C(argument, word(self+8)) the sequence whose words are
// stored at sp+0x20, and 0x08A76ABC(sp+0x14, source) a guard over the source. When the virtual word 0x78 answers zero the guard is
// rebuilt through 0x08A98C1C(sp+0x18, 1) and the values are swapped (0x08A5BAD8) into it. The virtual word 0x7C of the held object
// answers the number of elements the sequence holds; the target is the word at self+8. Zero or less does nothing more. Equal counts
// walk every sequence element: 0x08A98C1C(sp+0x10) is not used there, instead the held object's virtual word 0x84 fills the
// temporary at sp+0x10 with (held, index) and the element's virtual word 0xC4 takes it, each temporary released with 0x08A5B9EC.
// Fewer held than asked runs every held element that way with the temporary at sp+0xC, then the remaining ones with
// 0x08A76AA0(sp+8) as the temporary. More held than asked runs the first target-1 elements with the temporary at sp+4, rebuilds
// 0x08A98C1C(sp+0x18, held - target + 1), runs the still-missing range through the temporary at sp+0 and swaps each into the
// rebuilt container (0x08A5BAD8 with the slot at word(word(sp+0x18)+0x14) + offset), and closes with the element at target-1 through
// its virtual word 0xC4 with sp+0x18. Every null element reports through 0x08A5BB7C (which is `jr ra` and changes nothing).
// 0x08A61584(word(sp+0x24), sp+0x14) and the release of sp+0x14 close it; v0 is the last call's answer.

} // namespace
} // namespace new_batch_main_1022_s2
} // namespace gt::game

#define NEW1022(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1022_s2::name, gt::ReturnKind::kind)
