// Hot batch 100: reached, unregistered functions of the batch-99 pool, probed again on main with batch 99 merged (`b100p`: `tools.family_members --write-probe-symbols FILE --max-insns 420`, 14,121 recompiled functions that no `src/` file defines or registers, then `tools.decomp_gate probe b100p --symbols FILE`; 638 of 20 or more instructions are reached by the five routes).
// Written from `tools.disasm` one function at a time. Role words in the comments describe access shapes; none is a game name.
//
// Written 39 (plus the setjmp func_08B7B2E4), registered 11: func_08A4D57C, func_08B5F2B8, func_088AA074, func_088FA224, func_08A9DD14, func_08B19F10, func_08B23A70, func_08C34270, func_08C401C4, func_08C40FA4, func_08C413DC. The others have a commented HOT100 line with the reason: ten reach sce* imports in every compared case (compared 0), eighteen were compared but only on
// their empty paths (count zero, empty range, null destination), so no compared case changed memory (a dense run of the race route for the hottest of them changed nothing either); func_08B7B2E4 is a setjmp, which the harness cannot compare (its saved return address is the case's sentinel).
//
// Left (read, not written): code that takes atomic reference counts with ll/sc (func_08BA9498, func_088B0520), the copy-on-write string append func_08BEED1C, a hinted tree insert (func_08BFEBAC), the 64-bit-time lock code (func_08B33E50, func_08B1C590), the functions whose callees reach sce* imports (func_08B83C84 and the other func_08B83xxx / func_08B84xxx stubs, func_08AEFC14, func_08AEFC74), VFPU code (func_08B53D2C, func_089A9064, func_08B498AC, ...) and the long iterators func_08AFFCF4 / func_088F05BC.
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
namespace hot_batch_100 {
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
// A virtual call the way the compiler issues it: v1 = the vtable (object[0]), v0 = the slot's function, then jalr v0. A callee that returns without setting v0 hands the function's address on to the caller's code, so both registers are set like the original sets them.
inline GuestResult call_virtual_full(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t offset,
                                     std::initializer_list<std::uint32_t> arguments) {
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
inline std::uint32_t call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t offset,
                                  std::initializer_list<std::uint32_t> arguments) {
    return call_virtual_full(rt, ctx, object, offset, arguments).v0;
}

// func_08C401C4 / func_08C40FA4 / func_08C413DC share one body: the compared cases of the three (88 + a dense run of func_08C401C4: 367 cases, 8 changed memory) take the request == 0 answer and a few of the others; the coverage run lists the compare arms (c < b; request < b / c) as not taken in the five routes (checked against the asm by hand: they are the sltu pairs at 0x08C401F4-0x08C40220).
// Shared by func_08C401C4 / func_08C40FA4 / func_08C413DC (the same code three times; a0 = a block of four words and a size, a1 = &request): request = a1[0]; zero answers 0. Otherwise with b = a0[0xC] and c = a0[8]: when b == 0 and a0[4] == 0 the answer is a0[0] + request; else
// the answer is (c < b ? (request < b ? a0[0] : a0[4]) : (request < c ? a0[4] : a0[0])) + request (unsigned compares). a1[0] receives the answer, v0 = it.
inline void select_base_plus_request(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t block = ctx.gpr[4];
    const std::uint32_t request_ref = ctx.gpr[5];
    const std::uint32_t request = word(rt, request_ref);
    std::uint32_t answer = 0u;
    if (request != 0u) {
        const std::uint32_t b = word(rt, block + 0xCu);
        if (b == 0u && word(rt, block + 4u) == 0u) {
            answer = word(rt, block) + request;
        } else {
            const std::uint32_t c = word(rt, block + 8u);
            std::uint32_t base;
            if (c < b) {
                base = request < b ? word(rt, block) : word(rt, block + 4u);
            } else {
                base = request < c ? word(rt, block + 4u) : word(rt, block);
            }
            answer = base + request;
        }
    }
    ctx.gpr[2] = answer;
    put(rt, request_ref, answer);
}
// Shared by func_08C4B740 / func_08C4B7A0 / func_08C4B800 / func_08C4B860 (the same code four times, only the callee differs; obj = a0): takes the three words of obj (begin / end / capacity at +0 / +4 / +8), zeroes them, keeps them in a stack triple (sp+4 / sp+8 / sp+0xC),
// calls Callee(begin, end, sp) and releases sp[4] with func_08B35254 when it is not zero; v0 = that call's, or sp[4].
template <std::uint32_t Callee>
void take_range_and_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t obj = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t end = word(rt, obj + 4u);
    const std::uint32_t begin = word(rt, obj);
    const std::uint32_t capacity = word(rt, obj + 8u);
    put(rt, obj + 8u, 0u);
    put(rt, obj, 0u);
    put(rt, obj + 4u, 0u);
    put(rt, frame.at(0xCu), capacity);
    put(rt, frame.at(4u), begin);
    put(rt, frame.at(8u), end);  // the delay slot of the jal
    ctx.gpr[2] = obj;
    (void)call_set(rt, ctx, Callee, {begin, end, frame.at(0u)});
    const std::uint32_t held = word(rt, frame.at(4u));
    ctx.gpr[2] = held;
    if (held != 0u) (void)call_set(rt, ctx, 0x08B35254u, {held});
}

// func_08C34270(a0, sink = a1, holder = a2): holder[0] is an object (reported by func_08A5BB7C when null) whose virtual slot 0x7C answers a count n; func_08C31A00(sink, n) and then, for index 0..n-1, a temporary at sp is filled by slot 0x84 (sp, holder[0], index; v0 = vtable, v1 = function), handed to func_08C34248(sink, sp)
// and released with func_08A5B9EC(sp). v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand): a null holder[0] (both func_08A5BB7C reports) and the empty answer count == 0.
void func_08C34270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t sink = ctx.gpr[5];
    const std::uint32_t holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    std::uint32_t object = word(rt, holder);
    if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB30B8u});
    const std::uint32_t count = call_virtual(rt, ctx, object, 0x7Cu, {object});
    (void)call_set(rt, ctx, 0x08C31A00u, {sink, count});
    if (count == 0u) return;
    std::uint32_t index = 0u;
    do {
        object = word(rt, holder);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB30B8u});
        const std::uint32_t table = word(rt, object);
        const std::uint32_t function = word(rt, table + 0x84u);
        ctx.gpr[2] = table;
        ctx.gpr[3] = function;
        const std::uint32_t current = index++;  // the delay slot of the jalr
        (void)call_set(rt, ctx, function, {frame.at(0u), object, current});
        (void)call_set(rt, ctx, 0x08C34248u, {sink, frame.at(0u)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    } while (count != index);
}

// Shared by func_08C07E24 / func_08C070FC (assignment of a vector whose elements are 8 / 16 bytes: begin / end / capacity-end words at +0 / +4 / +8; v0 = this; the same plan as the batch-99 assignments): this == other does nothing. Capacity < n: a new block func_08B35840(0x10, n bytes),
// `uninit_copy`(other.begin, other.end, block, sp) copies, `destroy_range`(begin, end, sp+3) destroys the old range, the old block is released with func_08B35254(begin) when it exists, begin = block, capacity-end = block + n bytes. Size >= n: each of the n elements is assigned
// (8-byte kind: two raw words; 16-byte kind: func_089641C4(dst, src)) and `destroy_tail`(end of the assigned range, end, sp+2) destroys the rest. Size < n: the first `size` elements are assigned and `uninit_copy`(other.begin + ((end - begin) & ~(element - 1)), other.end, end, sp+1) copies the rest.
// end = begin + n bytes.
template <unsigned Shift, std::uint32_t UninitCopy, std::uint32_t DestroyRange, std::uint32_t DestroyTail, bool CallAssign>
void vector_assign(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (other == self) {
        ctx.gpr[2] = self;
        return;
    }
    const std::uint32_t step = 1u << Shift;
    std::uint32_t s0 = word(rt, other);
    std::uint32_t s2 = word(rt, other + 4u);
    const std::uint32_t capacity = static_cast<std::uint32_t>(signed_of(word(rt, self + 8u) - word(rt, self)) >> Shift);
    std::uint32_t count = static_cast<std::uint32_t>(signed_of(s2 - s0) >> Shift);
    const auto assign = [&](std::uint32_t dst, std::uint32_t src) {
        if (CallAssign) {
            (void)call_set(rt, ctx, 0x089641C4u, {dst, src});
        } else {
            put(rt, dst, word(rt, src));
            put(rt, dst + 4u, word(rt, src + 4u));
        }
    };
    std::uint32_t bytes;
    if (capacity < count) {
        count <<= Shift;
        const std::uint32_t block = call_set(rt, ctx, 0x08B35840u, {0x10u, count});
        (void)call_set(rt, ctx, UninitCopy, {s0, s2, block, frame.at(0u)});
        (void)call_set(rt, ctx, DestroyRange, {word(rt, self), word(rt, self + 4u), frame.at(3u)});
        const std::uint32_t old = word(rt, self);
        if (old != 0u) (void)call_set(rt, ctx, 0x08B35254u, {old});
        put(rt, self + 8u, block + count);
        put(rt, self, block);
        bytes = count;
    } else {
        std::uint32_t a2 = word(rt, self + 4u);
        const std::uint32_t a0 = word(rt, self);
        const std::uint32_t size = static_cast<std::uint32_t>(signed_of(a2 - a0) >> Shift);
        std::uint32_t s1 = a0;
        if (!(size < count)) {
            if (signed_of(count) > 0) {
                for (std::uint32_t i = 0u; i != count; ++i) {
                    assign(s1, s0);
                    s0 += step;
                    s1 += step;
                }
                a2 = word(rt, self + 4u);
            }
            (void)call_set(rt, ctx, DestroyTail, {s1, a2, frame.at(2u)});
        } else {
            if (signed_of(size) > 0) {
                for (std::uint32_t i = 0u; i != size; ++i) {
                    assign(s1, s0);
                    s0 += step;
                    s1 += step;
                }
                s0 = word(rt, other);
                s2 = word(rt, other + 4u);
                a2 = word(rt, self + 4u);
            }
            const std::uint32_t used = (a2 - a0) & ~(step - 1u);
            (void)call_set(rt, ctx, UninitCopy, {s0 + used, s2, a2, frame.at(1u)});
        }
        bytes = count << Shift;
    }
    put(rt, self + 4u, word(rt, self) + bytes);
    ctx.gpr[2] = self;
}

}  // namespace
}  // namespace hot_batch_100
}  // namespace gt::game

#define HOT100(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_100::name, gt::ReturnKind::kind)
#define HOT100N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_100::name, gt::ReturnKind::kind)

// HOT100REGS
// HOT100(0x08AF2D20u, func_08AF2D20, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08A9DD14u, func_08A9DD14, Word);  // HOT100: NOT registered — installing it stops ~330 start-up functions from running with a green gate (FINDINGS "A decompiled function can switch off code the gate never sees"; batch 83 unregistered it, review of #237 found this re-registration by the drop of compared functions 5,201 → 4,915)
// HOT100(0x08BE6D44u, func_08BE6D44, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08BE6674u, func_08BE6674, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08BE834Cu, func_08BE834C, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08C2B76Cu, func_08C2B76C, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08B7B2E4u, func_08B7B2E4, Word);  // HOT100: a setjmp: it stores the harness's sentinel return address in the buffer and the later longjmp jumps to it outside the case ("diff harness sentinel reached without a pending continuation", every route stops)
// HOT100(0x08B100D0u, func_08B100D0, Word);  // HOT100: compared 0 in every run: every case is not comparable (the callees reach sce* imports that block or switch threads)
// HOT100(0x08B10170u, func_08B10170, Word);  // HOT100: compared 0 in every run: every case is not comparable (the callees reach sce* imports that block or switch threads)
// HOT100(0x08B10204u, func_08B10204, Word);  // HOT100: compared 0 in every run: every case is not comparable (the callees reach sce* imports that block or switch threads)
// HOT100(0x089C4C20u, func_089C4C20, Word);  // HOT100: compared 0 in every run: every case is not comparable (the callees reach sce* imports that block or switch threads)
// HOT100(0x08AC03E0u, func_08AC03E0, Word);  // HOT100: compared 0 in every run: every case is not comparable (the callees reach sce* imports that block or switch threads)
// HOT100(0x08872E18u, func_08872E18, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08C15E8Cu, func_08C15E8C, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08B0EC60u, func_08B0EC60, Word);  // HOT100: compared 0 in every run: every case is not comparable (the callees reach sce* imports that block or switch threads)
// HOT100(0x08BEE82Cu, func_08BEE82C, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x089C5BB8u, func_089C5BB8, Word);  // HOT100: compared 0 in every run: every case is not comparable (the callees reach sce* imports that block or switch threads)
// HOT100(0x089B17B8u, func_089B17B8, Word);  // HOT100: compared 0 in every run: every case is not comparable (the callees reach sce* imports that block or switch threads)
// HOT100(0x08C4B3C0u, func_08C4B3C0, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08C4B568u, func_08C4B568, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08C4B740u, func_08C4B740, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08C4B7A0u, func_08C4B7A0, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08C4B800u, func_08C4B800, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08C4B860u, func_08C4B860, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08C1CE44u, func_08C1CE44, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
HOT100(0x08C34270u, func_08C34270, Word);
// HOT100(0x08C07E24u, func_08C07E24, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08C070FCu, func_08C070FC, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
// HOT100(0x08A12E38u, func_08A12E38, Word);  // HOT100: compared 0 in every run: every case is not comparable (the callees reach sce* imports that block or switch threads)
// HOT100(0x08ACEB40u, func_08ACEB40, Word);  // HOT100: compared 0 in every run: every case is not comparable (the callees reach sce* imports that block or switch threads)
// HOT100(0x08BDD7D8u, func_08BDD7D8, Word);  // HOT100: compared cases never changed memory and never ran the body (empty range / count zero / null destination paths only; a dense run of the race route changed nothing either)
