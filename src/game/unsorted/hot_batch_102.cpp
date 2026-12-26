// Hot batch 102: reached, unregistered functions of main with batch 101 (PR #242) excluded (probe `b101p`: the 13,968 recompiled functions that no `src/` file registered, up to 300 instructions, run on the five routes), filtered to those with no `sce*` import within five calls (a static walk of `jal` and `j` targets past the end of `.text`),
// no VFPU instruction and no definition (registered, commented or written-but-unregistered) elsewhere in `src/` or in batch 101. Written from `tools.disasm` one function at a time. Role words in the comments describe access shapes; none is a game name.
//
// Written 54, registered 42 (28 compared in the real-time full gate, all 42 in the five-route fast gate, 0 mismatches, sabotage pinned on all of them). Not registered (12, each has a commented HOT102 line with the reason): ten whose compared cases are all "not comparable" (their callees reach sce* imports the harness cannot record, or the routes never call them:
// func_08BD74BC, func_08B35418, func_08AEB850, func_08B2DBF0, func_0897BB68, func_08B098A8, func_08825AE8, func_0885E940, func_08B7771C, func_08B6C020) and two that write memory but no compared case changed it, a dense race run of 3,000 cases included (func_0888879C, func_08B00E90).
//
// The pool this time: of the 225 reached, unregistered functions of at most 300 instructions the VFPU matrix helpers are the hottest (func_08B53D2C 10M probed calls) and are kept out; the 62 without VFPU and without an import stub within five calls were read, plus the ones the static walk marked whose stubs looked harmless (those that reach only 0x08C7A888..0x08C7A8B0 mostly compared; func_0897BB68 reaches only those and still did not). Left: the libm wrappers over 64-bit soft-float helpers (func_08B6EF68, func_08B67418, func_08B6728C), the copy-on-write string temporaries (func_0883C988 and its twin) and the 200+ instruction parsers.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value; `call_setf` also passes the float registers. The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs. The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `blezl` / `bc1fl` / `bc1tl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path; the dead stack is not reproduced, the frames that callees read or write are (`GuestFrame`, offsets as in the original).
// Branches the compared cases do not take are listed in each function's comment; they were read against the asm by hand.
//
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
namespace hot_batch_102 {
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
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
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
// ---- functions ----

// The reference-count steps of the shared-object holder: `ll/sc` on a word of guest memory (single-threaded here, the host never preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful `sc`, then `addiu v0, zero, 1` in the delay slot); true when the old value was 1 (the count reached zero).
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// The two list walkers: the head of a singly linked list lives in a static word; every node's second word is a pointer to a vtable whose slot 8 is called with a0 = 0 (and v1 = the vtable, v0 = the slot's function), then the next node is node[0]. v0 ends as the last call's answer (the lui of the address pair when the list is empty), a0 = 0 after a call.
inline void walk_list_calling_slot_8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t head_address) {
    ctx.gpr[2] = lui_of(head_address);
    std::uint32_t node = word(rt, head_address);
    while (node != 0u) {
        const std::uint32_t table = word(rt, node + 4u);
        const std::uint32_t function = word(rt, table + 8u);
        ctx.gpr[3] = table;
        ctx.gpr[2] = function;
        (void)call_set(rt, ctx, function, {0u});
        node = word(rt, node);
    }
}
// A counted-pointer slot assigned: when `replacement` differs from `previous` (the value read before), its count at +4 goes up (v1 = the address, v0 = 1), the block that was in the slot (when not null) is counted down at +4 (not 1: done) and, if that reached zero, destroyed through virtual slot 8 and counted down at +8 (reaching zero: virtual slot 0xC), then the slot gets the replacement.
inline void assign_counted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t replacement, std::uint32_t previous) {
    if (replacement == previous) return;
    if (replacement != 0u) {
        const std::uint32_t counter = word(rt, replacement + 4u);
        ctx.gpr[3] = replacement + 4u;
        ctx.gpr[2] = 1u;
        put(rt, replacement + 4u, counter + 1u);
    }
    const std::uint32_t block = word(rt, slot);
    if (block != 0u && count_down(rt, ctx, block + 4u)) {
        (void)call_virtual_full(rt, ctx, block, 8u, {block});
        if (count_down(rt, ctx, block + 8u)) (void)call_virtual_full(rt, ctx, block, 0xCu, {block});
    }
    put(rt, slot, replacement);
}

// func_089101F0(view = a0, records = a1, count = a2): ranks `count` 20-byte records. With count > 0: f22 = func_08AB8990(view, 0, 0), a 3-float vector copied from func_08AB8940(view, 0) to frame +4, and, when func_08AB8718(view) >= 2, the same pair with index 1 (vector to frame +0x10, f23 = the float). For each record: its 3 floats are rotated by func_08B4AA68 (twice, frame vectors +0x10 and +4), a = max(sqrt(func_08B4A720(v)), 1) and b = max(sqrt(func_08B4A720(v')), 1), key = (f22 / a + f23 / b) squared-and-scaled with the record's float at +0xC (k * (k * w) with k = f22 / a + f23 / b); an 8-byte element (index, key bits) is stored in a stack array; func_08BDBB44(array, end, 2 * floor(log2(count))) sorts it and func_08BDB970(array, end) finishes it; then walking the sorted array from the last element to the first, the record named by the element's low byte gets byte +0x10 = its rank (0, 1, 2, ...) and byte +0x11 = the signed byte of the table at 0x08C8A5F4 (3 from the fifth rank on). v0 = the last record address.
// Branches the routes do not take (checked against the asm by hand): count <= 0 or 1, the second vector (func_08AB8718 >= 2) and ranks above 3.
void func_089101F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame fixed(ctx, 0xA0);
    const std::uint32_t fp = ctx.gpr[29];
    const std::uint32_t view = ctx.gpr[4], records = ctx.gpr[5], count = ctx.gpr[6];
    put(rt, fp + 0x44u, records);
    if (signed_of(count) <= 0) return;
    float f23 = 0.0f;
    put(rt, fp + 0x10u, 0u);
    put_float(rt, fp + 0x14u, f23);
    put_float(rt, fp + 0x18u, f23);
    std::uint32_t vector = call_set(rt, ctx, 0x08AB8940u, {view, 0u});
    put(rt, fp + 4u, word(rt, vector));
    put(rt, fp + 8u, word(rt, vector + 4u));
    put(rt, fp + 0xCu, word(rt, vector + 8u));
    const float f22 = call_setf(rt, ctx, 0x08AB8990u, {view, 0u, 0u}, {}).f0;
    if (signed_of(call_set(rt, ctx, 0x08AB8718u, {view})) >= 2) {
        vector = call_set(rt, ctx, 0x08AB8940u, {view, 1u});
        put(rt, fp + 0x10u, word(rt, vector));
        put(rt, fp + 0x14u, word(rt, vector + 4u));
        put(rt, fp + 0x18u, word(rt, vector + 8u));
        f23 = call_setf(rt, ctx, 0x08AB8990u, {view, 1u, 0u}, {}).f0;
    }
    put(rt, fp + 0x40u, count * 8u);
    GuestFrame array(ctx, (count * 8u + 0x26u) & ~0xFu);
    const std::uint32_t base = array.at(0u);
    std::uint32_t source = records, slot = base;
    std::uint32_t low = 0u, high = 0u;
    for (std::uint32_t done = 1u;; ++done) {
        put(rt, fp + 0x1Cu, word(rt, source));
        put(rt, fp + 0x20u, word(rt, source + 4u));
        put(rt, fp + 0x24u, word(rt, source + 8u));
        put(rt, fp, 0u);
        (void)call_set(rt, ctx, 0x08B4AA68u, {fp + 0x28u, fp + 0x1Cu, fp + 0x10u});
        (void)call_set(rt, ctx, 0x08B4AA68u, {fp + 0x1Cu, fp + 0x1Cu, fp + 4u});
        float f20 = std::sqrt(call_setf(rt, ctx, 0x08B4A720u, {fp + 0x1Cu}, {}).f0);
        if (f20 < 1.0f) f20 = 1.0f;
        float f0 = std::sqrt(call_setf(rt, ctx, 0x08B4A720u, {fp + 0x28u}, {}).f0);
        const float f2 = f22 / f20;
        const std::uint32_t next_low = low + 1u;
        const std::uint32_t carry = next_low < low ? 1u : 0u;
        const std::uint32_t next_high = carry + high;
        if (f0 < 1.0f) f0 = 1.0f;
        f0 = f23 / f0;
        const float weight = float_at(rt, source + 0xCu);
        source += 0x14u;
        f0 = f2 + f0;
        const float f1 = psp_mul(f0, weight);
        f0 = psp_mul(f0, f1);
        put_float(rt, fp, f0);
        const std::uint32_t bits = word(rt, fp);
        put(rt, slot, low | 0u);
        put(rt, slot + 4u, high | bits);
        low = next_low;
        high = next_high;
        if (count == done) break;
        slot += 8u;
    }
    const std::uint32_t end = base + count * 8u;
    if (base != end) {
        const std::int32_t elements = signed_of(end - base) >> 3;
        std::uint32_t depth = 0u;
        if (elements != 1) {
            std::int32_t shifted = elements;
            do {
                shifted >>= 1;
                ++depth;
            } while (shifted != 1);
            depth <<= 1;
        }
        (void)call_set(rt, ctx, 0x08BDBB44u, {base, end, depth});
        (void)call_set(rt, ctx, 0x08BDB970u, {base, end});
    }
    std::uint32_t cursor = base + (count - 1u) * 8u;
    std::uint32_t table = 0x08C8A5F4u;
    for (std::uint32_t rank = 0u;;) {
        const std::uint32_t element = byte_u(rt, cursor);
        cursor -= 8u;
        const std::uint32_t record = element * 20u + records;
        ctx.gpr[2] = record;
        put8(rt, record + 0x10u, rank);
        std::uint32_t value = 3u;
        if (signed_of(rank) < 4) value = sext8(byte_u(rt, table));
        put8(rt, record + 0x11u, value);
        ctx.gpr[3] = value;
        ++rank;
        ++table;
        if (count == rank) break;
    }
}

// The two singleton-string getters: a holder fetched with func_088248E4 (null reports through func_08A5BB7C(0x08C99B4C) and is read anyway), field +0x14 of it, the holder released with func_08A5B9EC, then `resolver(field)` and func_08A97A6C(sp, answer) fill a frame string that func_08A5BAD8(out, *(sp)) copies into `out` unless out is that frame address, and func_08A5B9EC(sp) ends it.
inline void fetch_singleton_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t resolver) {
    GuestFrame frame(ctx, 0x20);
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t holder = frame.at(4u);
    (void)call_set(rt, ctx, 0x088248E4u, {holder});
    std::uint32_t object = word(rt, holder);
    if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const std::uint32_t field = word(rt, object + 0x14u);
    (void)call_set(rt, ctx, 0x08A5B9ECu, {holder});
    const std::uint32_t answer = call_set(rt, ctx, resolver, {field});
    (void)call_set(rt, ctx, 0x08A97A6Cu, {frame.at(0u), answer});
    if (out != frame.at(0u)) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// ---- end of functions ----

}  // namespace
}  // namespace hot_batch_102
}  // namespace gt::game

#define HOT102(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_102::name, gt::ReturnKind::kind)
#define HOT102N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_102::name, gt::ReturnKind::kind)

// HOT102REGS
// HOT102(0x0888879Cu, func_0888879C, Word);  // HOT102: writes memory but no compared case changed it (18 sampled cases and a dense race run of 3,000 cases, all equal, none with the first block counted down: every holder[4] was empty)
// HOT102(0x08BD74BCu, func_08BD74BC, Word);  // HOT102: compared 0 in every run: all 10 cases not comparable (the member function it calls reaches a blocking import)
// HOT102(0x08B6C020u, func_08B6C020, Float);  // HOT102: compared 0 in every run: the routes never call it (calls 0 on all five)
HOT102(0x089101F0u, func_089101F0, Word);
// HOT102(0x08B00E90u, func_08B00E90, Word);  // HOT102: writes memory but no compared case changed it (20 sampled cases and a dense race run of 3,000 cases, all equal: the cursor halfword it stores was already there and the iterator loop never ran)
// HOT102(0x08B2DBF0u, func_08B2DBF0, Word);  // HOT102: compared 0 in every run: all 5 cases not comparable (the import func_08C7AF70 is not recordable)
// HOT102(0x0897BB68u, func_0897BB68, Word);  // HOT102: compared 0 in every run: all 20 cases not comparable (its callees reach sce* imports that block or switch threads)
// HOT102(0x08825AE8u, func_08825AE8, Word);  // HOT102: compared 0 in every run: its one case is not comparable (func_0885D010 reaches an sce* import that blocks)
// HOT102(0x08B098A8u, func_08B098A8, Word);  // HOT102: compared 0 in every run: all 5 cases not comparable (its callees reach sce* imports that block or switch threads)
// HOT102(0x0885E940u, func_0885E940, Word);  // HOT102: compared 0 in every run: its one case is not comparable (the start-up chain reaches an sce* import that blocks)
