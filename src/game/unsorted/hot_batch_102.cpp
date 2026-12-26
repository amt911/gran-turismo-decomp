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
// func_089D5690(a = a0, b = a1): equality of two objects of one class: the answers of virtual slot 0x24 must match, then words +0x18 and +0x1C, then the answers of slot 0x114, then the pointer words at +0x24 (a pointer counts only when the word it points at, +4, is not zero; otherwise it counts as null), then +0x28, +0x2C and +0x30. v0 = 1 when everything matches, 0 at the first difference.
// Branches the routes do not take (checked against the asm by hand): everything after the first comparison (the single compared case had different slot-0x24 answers): words +0x18 / +0x1C, the slot-0x114 answers, the +0x24 pointer test, +0x28, +0x2C, +0x30 and the result 1.
void func_089D5690(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    const std::uint32_t a = ctx.gpr[4], b = ctx.gpr[5];
    const auto different = [&]() {
        ctx.gpr[2] = 0u;
    };
    std::uint32_t first = call_virtual(rt, ctx, a, 0x24u, {a});
    std::uint32_t second = call_virtual(rt, ctx, b, 0x24u, {b});
    if (first != second) return different();
    if (word(rt, a + 0x18u) != word(rt, b + 0x18u)) return different();
    if (word(rt, a + 0x1Cu) != word(rt, b + 0x1Cu)) return different();
    first = call_virtual(rt, ctx, a, 0x114u, {a});
    second = call_virtual(rt, ctx, b, 0x114u, {b});
    if (first != second) return different();
    const auto counted = [&](std::uint32_t pointer) { return (pointer != 0u && word(rt, pointer + 4u) != 0u) ? pointer : 0u; };
    if (counted(word(rt, a + 0x24u)) != counted(word(rt, b + 0x24u))) return different();
    if (word(rt, a + 0x28u) != word(rt, b + 0x28u)) return different();
    if (word(rt, a + 0x2Cu) != word(rt, b + 0x2Cu)) return different();
    ctx.gpr[2] = word(rt, a + 0x30u) == word(rt, b + 0x30u) ? 1u : 0u;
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

// func_088AAAE8(holder = a0, source = a1): holder[0] is a block base b: b[0x10] = source[0]; the counted pointer b[0x14] takes source[4]; b[0x18] = source[8]; the counted pointer b[0x1C] takes source[0xC]. v0 = source[8] unless a count or a virtual call changed it.
void func_088AAAE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t holder = ctx.gpr[4], source = ctx.gpr[5];
    const std::uint32_t base = word(rt, holder);
    const std::uint32_t previous = word(rt, base + 0x14u);
    put(rt, base + 0x10u, word(rt, source));
    assign_counted(rt, ctx, base + 0x14u, word(rt, source + 4u), previous);
    const std::uint32_t middle = word(rt, source + 8u);
    const std::uint32_t previous_last = word(rt, base + 0x1Cu);
    ctx.gpr[2] = middle;
    ctx.gpr[3] = previous_last;
    put(rt, base + 0x18u, middle);
    assign_counted(rt, ctx, base + 0x1Cu, word(rt, source + 0xCu), previous_last);
}

// func_088AAC74(holder = a0, source = a1, value = a2): the same copy one level up: holder[0] is a block base b: b[0x48] = a2, b[0] = source[0], the counted pointer b[4] takes source[4], b[8] = source[8], the counted pointer b[0xC] takes source[0xC].
void func_088AAC74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t holder = ctx.gpr[4], source = ctx.gpr[5];
    put(rt, word(rt, holder) + 0x48u, ctx.gpr[6]);
    const std::uint32_t base = word(rt, holder);
    const std::uint32_t first = word(rt, source);
    const std::uint32_t previous = word(rt, base + 4u);
    ctx.gpr[2] = first;
    ctx.gpr[3] = previous;
    put(rt, base, first);
    assign_counted(rt, ctx, base + 4u, word(rt, source + 4u), previous);
    const std::uint32_t middle = word(rt, source + 8u);
    const std::uint32_t previous_last = word(rt, base + 0xCu);
    ctx.gpr[2] = middle;
    ctx.gpr[3] = previous_last;
    put(rt, base + 8u, middle);
    assign_counted(rt, ctx, base + 0xCu, word(rt, source + 0xCu), previous_last);
}

// func_08BB1D9C(first = a0, last = a1, key = a2): a find over the pointer array [first, last): returns the address of the first element p for which func_088B5D6C(*(*p + 0xC), key) answers non-zero, or `last`. Unrolled by four (blocks of 16 bytes), then the 1-3 elements left over (a remainder count of 0 or above 3 after the blocks returns `last`).
// Branches the routes do not take (checked against the asm by hand): every range with one or more elements (the compared ranges were empty): the four-element blocks and the 1-3 leftover tests.
void func_08BB1D9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x40u);
    const std::uint32_t first = ctx.gpr[4], last = ctx.gpr[5], key = ctx.gpr[6];
    const auto found_at = [&](std::uint32_t slot) { return call_set(rt, ctx, 0x088B5D6Cu, {word(rt, word(rt, slot) + 0xCu), key}) != 0u; };
    const auto result = [&](std::uint32_t value) { ctx.gpr[2] = value; };
    std::uint32_t current = first;
    const std::int32_t blocks = signed_of(last - first) >> 4;
    std::int32_t remaining = signed_of(last - first) >> 2;
    if (blocks > 0) {
        for (std::int32_t done = 1;; ++done) {
            for (std::uint32_t step = 0u; step < 16u; step += 4u) {
                if (found_at(current + step)) return result(current + step);
            }
            current += 16u;
            if (blocks == done) break;
        }
        remaining = signed_of(last - current) >> 2;
    }
    if (remaining == 3) {
        if (found_at(current)) return result(current);
        current += 4u;
    }
    if (remaining == 3 || remaining == 2) {
        if (found_at(current)) return result(current);
        current += 4u;
    }
    if (remaining == 3 || remaining == 2 || remaining == 1) {
        if (found_at(current)) return result(current);
    }
    result(last);
}

// func_08A03FFC(a0, key = a1, count = a2, items = a3): four floats start at 1.0; for each of the first `count` (up to four) pointers items[i], virtual slot 0x54 of that object (a0 = it) answers the float (a null pointer first reports through func_08A5BB7C(0x08CA8D38) and then reads through it anyway, as the original). func_08A03E58(sp, key) fills a pointer s0 at sp + 0 (null: func_08A5BB7C(0x08CA8D40)); the four floats go to the frame at sp + 0x10, -1 at sp + 0x20, func_089641C4(s0 + 0x20, sp + 0x10) copies them (skipped when the two addresses are equal), s0[0x10] = the word at sp + 0x20, func_08A5B9EC(sp) ends it. v0 = its answer.
// Branches the routes do not take (checked against the asm by hand): a null item pointer (the func_08A5BB7C reports), a null frame pointer and the equal-address case of the copy.
void func_08A03FFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60);
    const std::uint32_t key = ctx.gpr[5], count = ctx.gpr[6], items = ctx.gpr[7];
    float values[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    for (std::uint32_t i = 0u; i < 4u; ++i) {
        if (signed_of(count) < static_cast<std::int32_t>(i + 1u)) continue;
        const std::uint32_t object = word(rt, items + 4u * i);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA8D38u});
        values[i] = call_virtual_full(rt, ctx, object, 0x54u, {object}).f0;
    }
    ctx.gpr[5] = key;
    (void)call_set(rt, ctx, 0x08A03E58u, {frame.at(0u), key});
    std::uint32_t target = word(rt, frame.at(0u));
    if (target == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA8D40u});
    ctx.gpr[2] = 0xFFFFFFFFu;
    target += 0x20u;
    put_float(rt, frame.at(0x10u), values[0]);
    put_float(rt, frame.at(0x14u), values[1]);
    put_float(rt, frame.at(0x18u), values[2]);
    put_float(rt, frame.at(0x1Cu), values[3]);
    put(rt, frame.at(0x20u), 0xFFFFFFFFu);
    if (target != frame.at(0x10u)) {  // beq s0, a1 at 0x08A04168 skips the call and the store both
        (void)call_set(rt, ctx, 0x089641C4u, {target, frame.at(0x10u)});
        put(rt, target + 0x10u, word(rt, frame.at(0x20u)));
    }
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// func_0895F7C0(group = a0): n = group[8] entries, reached through func_0894CF40(group, i) (an entry is "present" when its word +8 is not zero), func_0894CFB8(group, i) (a block whose float at +0x67C is a weight) and func_0894CFF8(group, i). With n > 0 every present entry's weight is set to 0; when func_0894D040(group) answers non-zero (and n > 0) every present entry i is paired with the later present entries j: when func_08955774 answers zero for both blocks, their byte +0xC bit 4 agree and the distance sqrt((d0 * d0 + d1 * d1) + d2 * d2) of the float triples at +0x10 of their words +8 is at most 200.0f, func_0895F4EC(block, other) is called for each block whose word +8 has a signed byte +3 other than 4. Then every present entry's weight is clamped down to 1.0f. v0 is the last callee's.
// Branches the routes do not take (checked against the asm by hand): count <= 0 and the gate answering zero, pairs that pass the three skip tests (the distance, the func_0895F4EC calls) and weights above 1.0.
void func_0895F7C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x40u);
    const std::uint32_t group = ctx.gpr[4];
    const std::int32_t count = signed_of(word(rt, group + 8u));
    const auto entry = [&](std::uint32_t i) { return call_set(rt, ctx, 0x0894CF40u, {group, i}); };
    const auto weight_block = [&](std::uint32_t i) { return call_set(rt, ctx, 0x0894CFB8u, {group, i}); };
    const auto pair_block = [&](std::uint32_t i) { return call_set(rt, ctx, 0x0894CFF8u, {group, i}); };
    const auto clamp_weights = [&]() {
        std::uint32_t index = 0u;
        do {
            const std::uint32_t present = word(rt, entry(index) + 8u);
            const std::uint32_t old = index++;
            if (present != 0u) {
                const std::uint32_t block = weight_block(old);
                if (1.0f < float_at(rt, block + 0x67Cu)) put_float(rt, block + 0x67Cu, 1.0f);
            }
        } while (index != static_cast<std::uint32_t>(count));
    };
    if (count > 0) {
        std::uint32_t index = 0u;
        do {
            const std::uint32_t present = word(rt, entry(index) + 8u);
            const std::uint32_t old = index++;
            if (present != 0u) put(rt, weight_block(old) + 0x67Cu, 0u);
        } while (index != static_cast<std::uint32_t>(count));
    }
    if (call_set(rt, ctx, 0x0894D040u, {group}) == 0u) return;
    if (count <= 0) return;
    std::int32_t outer = 0;
    while (outer < count) {
        if (word(rt, entry(static_cast<std::uint32_t>(outer)) + 8u) == 0u) {
            ++outer;
            continue;
        }
        const std::uint32_t first = pair_block(static_cast<std::uint32_t>(outer));
        const std::int32_t next = outer + 1;
        if (!(next < count)) {
            outer = next;
            continue;
        }
        const std::uint32_t remaining = static_cast<std::uint32_t>(count - next);
        std::uint32_t inner = static_cast<std::uint32_t>(next);
        do {
            if (word(rt, entry(inner) + 8u) == 0u) {
                ++inner;
                continue;
            }
            const std::uint32_t second = pair_block(inner);
            const std::uint32_t s7 = word(rt, first + 8u), s4 = word(rt, second + 8u);
            ++inner;
            if (call_set(rt, ctx, 0x08955774u, {first}) != 0u) continue;
            if (call_set(rt, ctx, 0x08955774u, {second}) != 0u) continue;
            if ((byte_u(rt, s7 + 0xCu) & 0x10u) != (byte_u(rt, s4 + 0xCu) & 0x10u)) continue;
            float delta[3];
            for (std::uint32_t k = 0u; k < 3u; ++k) delta[k] = float_at(rt, s4 + 0x10u + 4u * k) - float_at(rt, s7 + 0x10u + 4u * k);
            const float squared = (psp_mul(delta[0], delta[0]) + psp_mul(delta[1], delta[1])) + psp_mul(delta[2], delta[2]);
            const float distance = call_setf(rt, ctx, 0x08B49D7Cu, {}, {squared}).f0;
            if (std::bit_cast<float>(0x43480000u) < distance) continue;
            if (sext8(byte_u(rt, word(rt, first + 8u) + 3u)) != 4u) (void)call_set(rt, ctx, 0x0895F4ECu, {first, second});
            if (sext8(byte_u(rt, word(rt, second + 8u) + 3u)) != 4u) (void)call_set(rt, ctx, 0x0895F4ECu, {second, first});
        } while (inner != static_cast<std::uint32_t>(next) + remaining);
        outer = next;
    }
    clamp_weights();
}

// func_08A77940(a0, key = a1, mode = a2, items = a3): `mode` 1, 2 or 3 picks among three ways to combine virtual answers of up to three objects items[0..2] (each loaded from guest memory; a null one first reports through func_08A5BB7C(0x08CB0E38) and is then used anyway, as the original). func_08A76ABC(holder, key) fills a pointer s1 at the frame (null: the same report), whose vtable slot 0xE0 (s4) is called last as s4(s1, ...): mode 1: (s1, 0, items[0].slot_0xDC(0), items[0].slot_0xD8()); mode 2: (s1, items[0].slot_0x3C(), items[1].slot_0xDC(0), items[1].slot_0xD8()); mode 3: (s1, items[0].slot_0x3C(), items[1].slot_0xDC(0), items[2].slot_0x3C()). func_08A5B9EC(holder) ends each. Other modes return 3 in v0.
// Branches the routes do not take (checked against the asm by hand): modes 2 and 3 and any other mode (v0 = 3), null item pointers (the reports).
void func_08A77940(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30);
    const std::uint32_t key = ctx.gpr[5], mode = ctx.gpr[6], items = ctx.gpr[7];
    const auto check = [&](std::uint32_t pointer) {
        if (pointer == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    };
    ctx.gpr[2] = 1u;
    if (mode == 1u) {
        const std::uint32_t holder = frame.at(8u);
        (void)call_set(rt, ctx, 0x08A76ABCu, {holder, key});
        const std::uint32_t s1 = word(rt, holder);
        check(s1);
        const std::uint32_t s0 = word(rt, items);
        const std::uint32_t s4 = word(rt, word(rt, s1) + 0xE0u);
        check(s0);
        const std::uint32_t s3 = call_virtual(rt, ctx, s0, 0xDCu, {s0, 0u});
        const std::uint32_t again = word(rt, items);
        check(again);
        const std::uint32_t a3 = call_virtual(rt, ctx, again, 0xD8u, {again});
        (void)call_set(rt, ctx, s4, {s1, 0u, s3, a3});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {holder});
        return;
    }
    ctx.gpr[2] = 2u;
    if (mode == 2u) {
        const std::uint32_t first = word(rt, items);
        check(first);
        const std::uint32_t s5 = call_virtual(rt, ctx, first, 0x3Cu, {first});
        const std::uint32_t holder = frame.at(4u);
        (void)call_set(rt, ctx, 0x08A76ABCu, {holder, key});
        const std::uint32_t s1 = word(rt, holder);
        check(s1);
        const std::uint32_t second = word(rt, items + 4u);
        const std::uint32_t s4 = word(rt, word(rt, s1) + 0xE0u);
        check(second);
        const std::uint32_t s3 = call_virtual(rt, ctx, second, 0xDCu, {second, 0u});
        const std::uint32_t again = word(rt, items + 4u);
        check(again);
        const std::uint32_t a3 = call_virtual(rt, ctx, again, 0xD8u, {again});
        (void)call_set(rt, ctx, s4, {s1, s5, s3, a3});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {holder});
        return;
    }
    ctx.gpr[2] = 3u;
    if (mode != 3u) return;
    const std::uint32_t first = word(rt, items);
    check(first);
    const std::uint32_t s4 = call_virtual(rt, ctx, first, 0x3Cu, {first});
    const std::uint32_t third = word(rt, items + 8u);
    check(third);
    const std::uint32_t s3 = call_virtual(rt, ctx, third, 0x3Cu, {third});
    const std::uint32_t holder = frame.at(0u);
    (void)call_set(rt, ctx, 0x08A76ABCu, {holder, key});
    const std::uint32_t s1 = word(rt, holder);
    check(s1);
    const std::uint32_t second = word(rt, items + 4u);
    const std::uint32_t s2 = word(rt, word(rt, s1) + 0xE0u);
    check(second);
    const std::uint32_t a2 = call_virtual(rt, ctx, second, 0xDCu, {second, 0u});
    (void)call_set(rt, ctx, s2, {s1, s4, a2, s3});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {holder});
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
HOT102(0x089D5690u, func_089D5690, Word);
HOT102(0x088AAAE8u, func_088AAAE8, Word);
HOT102(0x088AAC74u, func_088AAC74, Word);
// HOT102(0x08B6C020u, func_08B6C020, Float);  // HOT102: compared 0 in every run: the routes never call it (calls 0 on all five)
HOT102(0x08BB1D9Cu, func_08BB1D9C, Word);
HOT102(0x08A03FFCu, func_08A03FFC, Word);
HOT102(0x0895F7C0u, func_0895F7C0, Word);
HOT102(0x08A77940u, func_08A77940, Word);
HOT102(0x089101F0u, func_089101F0, Word);
// HOT102(0x08B00E90u, func_08B00E90, Word);  // HOT102: writes memory but no compared case changed it (20 sampled cases and a dense race run of 3,000 cases, all equal: the cursor halfword it stores was already there and the iterator loop never ran)
// HOT102(0x08B2DBF0u, func_08B2DBF0, Word);  // HOT102: compared 0 in every run: all 5 cases not comparable (the import func_08C7AF70 is not recordable)
// HOT102(0x0897BB68u, func_0897BB68, Word);  // HOT102: compared 0 in every run: all 20 cases not comparable (its callees reach sce* imports that block or switch threads)
// HOT102(0x08825AE8u, func_08825AE8, Word);  // HOT102: compared 0 in every run: its one case is not comparable (func_0885D010 reaches an sce* import that blocks)
// HOT102(0x08B098A8u, func_08B098A8, Word);  // HOT102: compared 0 in every run: all 5 cases not comparable (its callees reach sce* imports that block or switch threads)
// HOT102(0x0885E940u, func_0885E940, Word);  // HOT102: compared 0 in every run: its one case is not comparable (the start-up chain reaches an sce* import that blocks)
