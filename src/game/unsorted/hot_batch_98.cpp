// Hot batch 98: 35 functions written, 33 registered. Two pools: the 11 first-read reached functions of the 121-300 instruction bands left by batches 93-97 (the b93p / b95p probes and a new 231-300 probe, `b98p`: the draft's func_089C5FE0 ... func_089F7F64 and a family of three vector-resize functions, func_08BED9A0 / func_08C0D538 / func_08C11D08) and the reached functions of 22-120 instructions nobody had registered (a new probe, `b98s`, of all 7,866 unregistered functions of 20-120 instructions found 43 the routes call; the float-only ones among them were written, the VFPU ones and the ones that reach `sce*` imports were left). (main includes batch 97, 6,494 functions.)
//
// Left (read, not written): copy-on-write string code (func_089A50A0, func_089E1C90, func_089C06C0, func_08A43398, func_08BC17C8, func_08998838), the vector fill-insert / atomic-pointer code (func_08BA996C, func_0890673C, func_08BDFB84), 64-bit and soft-float wrappers (func_08B6728C, func_08B66E88, func_08C3EEE0 an introsort), the VFPU functions of the graphics library, the ones that reach sce* imports (func_08ACB3B4, the func_08B8443C family) and the long state machines (func_089525EC, func_0895D7CC, func_08C160CC).
//
// Not registered (2, each has a commented HOT98 line): func_0888E81C (reached once per run, 0 or 1 compared case, none changed memory) and func_0893B824 (two calls on the routes, compared 0 in every run).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f19): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value; `call_setf` also passes the float registers. A callee that reads a float argument register (func_08949B04 reads f12) must be given it: `tools.arg_reads` checks only the integer ones (FINDINGS). The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs; $f20-$f27 are locals. The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `blezl` / `bc1fl` / `bc1tl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path, including the constants a test leaves in v0; the dead stack is not reproduced, the frames that callees read are.
// Branches the compared cases do not take are listed in each function's comment; they were read against the asm by hand and by three independent read-only reviews (which found func_08AE78E8's n[0x40] store, func_088DFB68's read order before a slot call and func_08881A68's table read order).
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <vector>

namespace gt::game {
namespace hot_batch_98 {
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
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (call_indirect's rule).
inline std::uint32_t call_set_v0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = address;
    return call_set(rt, ctx, address, arguments);
}
// A virtual call: the slot at `offset` of the object's vtable (the word at object[0]).
inline std::uint32_t slot_of(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t offset) { return word(rt, word(rt, object) + offset); }
// The HI of the MIPS signed `div` (what `mfhi` reads): the remainder; a zero divisor leaves the dividend (the recompiler's rule), INT_MIN / -1 leaves 0.
inline std::uint32_t mips_hi(std::uint32_t dividend, std::uint32_t divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0u;
    return static_cast<std::uint32_t>(signed_of(dividend) % signed_of(divisor));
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


// The low word of a MIPS `mult` shifted right 12 arithmetically (`mflo; sra 12`): fixed-point 20.12 scaling of two signed values.
inline std::uint32_t mul_sra12(std::uint32_t a, std::uint32_t b) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(a * b) >> 12); }

// ---- the "resize a vector, then hand each element to an object" family (func_08BED9A0, func_08C0D538, func_08C11D08): self[8] = n, self[0xC] = a vector of elements of 0x30 / 0x40 / 0x60 bytes ----
// The descriptor {vtable, string data pointer (the shared empty string's data 0x08D74FDC), -1, element pointer} at `desc`.
inline void descriptor_init(psprecomp::Runtime &rt, std::uint32_t desc, std::uint32_t vtable, std::uint32_t element) {
    put(rt, desc, vtable);
    put(rt, desc + 4u, 0x08D74FDCu);
    put(rt, desc + 8u, 0xFFFFFFFFu);
    put(rt, desc + 0xCu, element);
}
// The end of a descriptor: its vtable is reset to 0x08CCD990 and its string released: unless the representation (data - 0xC) is the shared empty one, func_08B60804(data - 4, -1) and, when that answers
// zero or less, func_08B8542C(rep, a1). v0 is the empty-case constant, or the last call's.
inline void descriptor_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t desc, std::uint32_t empty_v0, std::uint32_t frame_argument) {
    const std::uint32_t data = word(rt, desc + 4u);
    put(rt, desc, 0x08CCD990u);
    const std::uint32_t rep = data - 0xCu;
    if (rep == 0x08D74FD0u) {
        ctx.gpr[2] = empty_v0;
        return;
    }
    const std::uint32_t count = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (signed_of(count) > 0) return;
    (void)call_set(rt, ctx, 0x08B8542Cu, {rep, frame_argument});
}
// The element count of a vector {begin, end}: (end - begin) >> shift (arithmetic) times 0xAAAAAAAB, the inverse of 3 (elements of 0x30 or 0x60 bytes), or just the shifted difference (0x40 bytes).
inline std::uint32_t element_count(std::uint32_t begin, std::uint32_t end, unsigned shift, bool times_inverse) {
    const std::uint32_t scaled = static_cast<std::uint32_t>(signed_of(end - begin) >> shift);
    return times_inverse ? scaled * 0xAAAAAAABu : scaled;
}

// The release of a counted block (the asm's ll / sc pairs, one thread: a plain load and store; v0 = 1 and a0 = the old count after each): the strong count at c[4] is decremented and, when it was 1, the virtual slot 8 of c runs; then the weak count at c[8] is decremented and, when that was 1, the slot 0xC.
inline void release_counted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t counted) {
    std::uint32_t old = word(rt, counted + 4u);
    put(rt, counted + 4u, old - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = old;
    if (old != 1u) return;
    (void)call_set(rt, ctx, slot_of(rt, counted, 8u), {counted});
    old = word(rt, counted + 8u);
    put(rt, counted + 8u, old - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = old;
    if (old != 1u) return;
    (void)call_set(rt, ctx, slot_of(rt, counted, 0xCu), {counted});
}

// @@END

}  // namespace
}  // namespace hot_batch_98
}  // namespace gt::game

#define HOT98(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_98::name, gt::ReturnKind::kind)
#define HOT98N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_98::name, gt::ReturnKind::kind)

// HOT98REGS
// HOT98(0x0888E81Cu, func_0888E81C, Word);  // HOT98: compared 0 or 1 case per run (hits=1), none changed memory
// HOT98(0x0893B824u, func_0893B824, Word);  // HOT98: compared 0 in every run (two calls on the routes)
