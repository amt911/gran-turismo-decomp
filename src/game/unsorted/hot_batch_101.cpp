// Hot batch 101: reached, unregistered functions of the main checkout with batch 100 merged (probe `b101p`: `tools.family_members --write-probe-symbols FILE --max-insns 300`, 13,968 recompiled functions that no `src/` file registers, then `tools.decomp_gate probe b101p --symbols FILE`), filtered to those that store to memory, have no
// sce* import within two calls and are not written-but-unregistered elsewhere. Written from `tools.disasm` one function at a time. Role words in the comments describe access shapes; none is a game name.
//
// Written 60, registered 49 (every one compared in the five-route fast gate, 0 mismatches, sabotage pinned on all of them). Not registered (11, each has a commented HOT101 line with the reason): five whose compared cases are all "not comparable" (their callees reach sce* imports: func_08ABC9D0, func_08ABCC1C, func_08AC3308, func_08AD08A4, func_08AD0974),
// five that write memory but no compared case changed it (func_08870448, func_0891FEF0, func_0892C034, func_0885E788, func_08BD2D24) and func_08B93AE8, whose six compared cases all had an empty tree (the walk never ran).
//
// The pool this time: of the 13,968 unregistered recompiled functions the probe reached, the ones that store to memory (or are pure forwarders and getters), have no `sce*` import within a few calls (jal AND j targets past the end of .text) and are not written elsewhere are about 100; the hottest unwritten ones were tail-jump stubs and getters
// (func_08B4B864 134,690 probed calls, func_08B77BF4 97,882, func_08B4BAA8 86,154), which earlier batches had skipped as too small. A tail stub passes the argument registers it sets in its delay slot and leaves the rest alone.
//
// Left (read, not written): the copy-on-write string replace func_08B8634C, the soft-float 64-bit division func_08B71720 / func_08B71394, the VFPU-free but float-heavy physics func_08945F6C / func_089572C4, the allocator free-list tree func_08BE3C80 / func_08BE3DA8, the parsers func_08B51D60 / func_08B196B8 / func_08ADC4E0 / func_08ABE53C (long, many callees, few hits)
// and every function that is written but unregistered on main (func_08A9DD14 included: it switches off start-up code, FINDINGS).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value; `call_setf` also passes the float registers. The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs. The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `blezl` / `bc1fl` / `bc1tl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path; the dead stack is not reproduced, the frames that callees read or write are (`GuestFrame`, offsets as in the original).
// Branches the compared cases do not take are listed in each function's comment; they were read against the asm by hand.
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_101 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
// The value `lui` leaves for an address built by a relocated lui/addiu (or lui/load/store) pair: the high half, rounded up when the low half is negative.
inline constexpr std::uint32_t lui_of(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A guest call with integer and float argument registers set like the original sets them before the jal (a0-a3, t0-t3 and f12-f15): v0 / v1 / f0 of the callee stay in the context.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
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

// ---- functions ----

// func_0888AB4C(object = a0, value = a1): twenty 0xA8-byte entries: byte [0x11 + 0xA8 * i] = 0 and word [0xD20 + 4 * i] = i; object[0xD70] = 0; then for i in 0..3 func_0888A9B8(object, i, 0x08C89A84, a3, 0, 0, 1) followed by the halfwords [0x1C2A + 2i] = 0, [0x1558 + 2i] = 0xFFFF and [0x1C20 + 2i] = 0; finally byte [0x1C35] = value & 0xFF, halfwords [0x1C28] and [0x1C32] = 0, byte [0x1C34] = 0.
// v0 is the last func_0888A9B8's answer.
void func_0888AB4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    const std::uint32_t object = ctx.gpr[4];
    const std::uint32_t value = ctx.gpr[5] & 0xFFu;
    for (std::uint32_t i = 0u; i < 0x14u; ++i) {
        put8(rt, object + 0x11u + 0xA8u * i, 0u);
        put(rt, object + 0xD20u + 4u * i, i);
    }
    put(rt, object + 0xD70u, 0u);
    for (std::uint32_t i = 0u; i < 4u; ++i) {
        (void)call_set(rt, ctx, 0x0888A9B8u, {object, i, 0x08C89A84u, ctx.gpr[7], 0u, 0u, 1u});
        put16(rt, object + 0x1C2Au + 2u * i, 0u);
        put16(rt, object + 0x1558u + 2u * i, 0xFFFFu);
        put16(rt, object + 0x1C20u + 2u * i, 0u);
    }
    put8(rt, object + 0x1C35u, value);
    put16(rt, object + 0x1C28u, 0u);
    put16(rt, object + 0x1C32u, 0u);
    put8(rt, object + 0x1C34u, 0u);
}

// The halfword search of func_08C46E38 / func_08BB890C (the original unrolls by four and finishes with the 3/2/1-element tail): the pointer to the first halfword in [first, first + 2 * ((last - first) >> 1)) whose sign-extended value equals the word at *value_ref, or last; an odd byte distance leaves the odd byte unread.
inline void find_halfword(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t first = ctx.gpr[4];
    const std::uint32_t last = ctx.gpr[5];
    const std::int32_t halves = signed_of(last - first) >> 1;
    ctx.gpr[2] = last;
    if (halves > 0) {
        const std::uint32_t value = word(rt, ctx.gpr[6]);
        for (std::int32_t i = 0; i < halves; ++i) {
            const std::uint32_t address = first + 2u * static_cast<std::uint32_t>(i);
            if (sext16(half_u(rt, address)) == value) {
                ctx.gpr[2] = address;
                return;
            }
        }
    }
}
// func_08C46D74(object = a0, ...): a variadic-style wrapper that spills a2..t3 to its own (dead) frame and returns func_08C46D6C(object) (the sign-extended halfword at object + 0xEE).
void func_08C46D74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)call_set(rt, ctx, 0x08C46D6Cu, {ctx.gpr[4]}); }

// func_08B8E380(): only spills a1..t3 to its own frame (a variadic stub); nothing else changes.
void func_08B8E380(psprecomp::Runtime &, psprecomp::AllegrexContext &) {}

// ---- end of functions ----

}  // namespace
}  // namespace hot_batch_101
}  // namespace gt::game

#define HOT101(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_101::name, gt::ReturnKind::kind)
#define HOT101N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_101::name, gt::ReturnKind::kind)

// HOT101REGS
// HOT101(0x08870448u, func_08870448, Word);  // HOT101: writes memory but no compared case changed it (6 cases: the floats stored were already there)
// HOT101(0x0891FEF0u, func_0891FEF0, Word);  // HOT101: writes memory but no compared case changed it (5 cases: the word was already -1)
// HOT101(0x0885E788u, func_0885E788, Word);  // HOT101: writes memory but no compared case changed it (4 cases: the byte was already zero)
// HOT101(0x08BD2D24u, func_08BD2D24, Word);  // HOT101: writes memory but no compared case changed it (1 case)
// HOT101(0x08AC3308u, func_08AC3308, Word);  // HOT101: compared 0 in every run: every case is not comparable (the callee reaches sce* imports that block or switch threads)
// HOT101(0x08AD08A4u, func_08AD08A4, Word);  // HOT101: compared 0 in every run: every case is not comparable (the callees reach sce* imports that block or switch threads)
// HOT101(0x0892C034u, func_0892C034, Word);  // HOT101: writes memory but no compared case changed it (8 cases: every block pointer was already zero)
HOT101(0x0888AB4Cu, func_0888AB4C, Word);
// HOT101(0x08AD0974u, func_08AD0974, Word);  // HOT101: compared 0 in every run: every case is not comparable (the tail callee reaches sce* imports that block or switch threads)
// HOT101(0x08ABCC1Cu, func_08ABCC1C, Word);  // HOT101: compared 0 in every run: every case is not comparable (the virtual callee reaches sce* imports that block or switch threads)
// HOT101(0x08ABC9D0u, func_08ABC9D0, Word);  // HOT101: compared 0 in every run: every case is not comparable (the virtual callee reaches sce* imports that block or switch threads)
// HOT101(0x08B93AE8u, func_08B93AE8, Word);  // HOT101: compared 6 times but the tree was empty in every case (the root pointer was zero): the walk never ran, so the compared cases prove nothing about it
HOT101(0x08C46D74u, func_08C46D74, Word);
HOT101(0x08B8E380u, func_08B8E380, Word);
