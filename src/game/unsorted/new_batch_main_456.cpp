// Main-session batch 456: functions an earlier pass drafted and the gate rejected (or skipped), written by hand as
// structured C from `tools.disasm`. Draft only: no gate run here. Each body keeps the original's v0 on every exit path,
// every argument register a callee reads, the delay slot of a `jal` before the call, and the frame size of the
// original's prologue. No names: none has evidence.
//
// Here: 0x088B82DC (the earlier gate run's v0 was 0x08D80000, the wrong half of the address its `lui` holds: 0x08D70000),
// 0x08ACD920 (the earlier run called sceKernelDelayThread where the original did not: the mode/state branches and the
// likely-branch delay slots are followed one by one in the comment above the body) and 0x08B7E564 (its v0 was 0xCE502B55;
// the accumulator is now the original's own 32-bit multu/madd pair instead of a 64-bit product, and the limit test keeps
// the asm's signed remainder comparison).
//
// Skipped, still too unclear to draft honestly: 0x089B14F0 (C++ container traffic: a std::list copied at sp+0x10 and a
// std::map built at sp+0x1C with 08BFBB38 / 08BF9104 / 08BF99BC / 08B62344 node allocation and jalr slots 0x160 / 0x164) and
// 0x08C67BD8 (a printf-shaped formatter that allocates below sp with `subu` and writes its format bytes down from the
// moved sp, with t0-t3 arguments and an `ins`-masked size: the guest stack addresses the gate compares would have to be
// reproduced exactly).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_456 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;

// A guest call; afterwards v0 / v1 / f0 hold the callee's results, as after the original's `jal`.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// A guest call with the argument registers written like the original writes them before the jal (a0-a3, t0-t3).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The allocator's first-use set-up behind the guard byte 0x08D75F50 (the same body as func_08BB6964's): acquire, fill the
// state block 0x08D75F5C, clear its first word and release, then hand 0x088B8234 to the at-exit registration.
inline void pool_setup(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = 0x08D75F5Cu;
    constexpr u32 guard = 0x08D75F50u;
    if (signed_byte(rt, guard) != 0) return;
    if (call_set(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    put(rt, state + 0x18u, 0x1001u);
    put(rt, state + 0x0Cu, 0x08D75F68u);
    put(rt, state + 0x10u, 0u);
    put(rt, state + 0x04u, 0u);
    put(rt, state + 0x08u, 0u);
    put(rt, state + 0x14u, 0x08D75F68u);
    put(rt, state + 0x1Cu, 0u);
    put(rt, state + 0x20u, 0u);
    put(rt, state + 0x24u, 0u);
    put(rt, state, 0u);  // the store the original puts in the release call's delay slot
    call_set(rt, ctx, 0x08B64494u, {guard});
    call_set(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
}

// The block list's release step (the one of func_08BB6964's allocator, state 0x08D75F5C): block `bp` (its size in 8-byte
// units at +4) goes into the address-ordered ring from the head (+0x14), merged with the successor / predecessor when they
// touch, the in-use counter (+0x20) goes down by the block's size and the head becomes the block it was inserted after.
inline void pool_release(Runtime &rt, u32 bp) {
    constexpr u32 state = 0x08D75F5Cu;
    u32 at = word(rt, state + 0x14u);
    for (;;) {
        const bool below = at < bp;
        const u32 next = word(rt, at);
        if (below && bp < next) break;
        if (at < next) {
            at = next;
            continue;
        }
        if (below || bp < next) break;
        at = next;
    }
    put(rt, state + 0x20u, word(rt, state + 0x20u) - word(rt, bp + 4u));
    const u32 size = word(rt, bp + 4u);
    const u32 after = word(rt, at);
    if (bp + (size << 3) != after) {
        put(rt, bp, after);
    } else {
        const u32 after_size = word(rt, after + 4u);
        const u32 after_next = word(rt, after);
        put(rt, bp + 4u, size + after_size);
        put(rt, bp, after_next);
    }
    const u32 at_size = word(rt, at + 4u);
    if (bp != at + (at_size << 3)) {
        put(rt, at, bp);
    } else {
        const u32 merged = word(rt, bp + 4u);
        put(rt, at + 4u, at_size + merged);
        put(rt, at, word(rt, bp));
    }
    put(rt, state + 0x14u, at);
}

// 0x088B82DC (a0-a3 unused): the allocator's first-use set-up plus two releases: the block 8 bytes below the pointer at
// 0x08D75FC0 and the one below the pointer at 0x08D75F9C, each preceded by the empty stride walk 08BB1B20 / 08BB1B30 over
// that pointer's pair of words (0x08D75FC0..0x08D75FC4, 0x08D75F9C..0x08D75FA0) that the second call's delay slot clears
// word 0x08D75FB0 for. v0 ends as 0x08D70000 when the second pointer is null (the `lui` in the branch's delay slot) and as
// 0x08D75F5C otherwise.

// 0x08B7E564 (a0 = where a bad input is flagged, a1 = text, a2 = end-pointer out, a3 = base): a strtol-shaped 64-bit
// parser. It walks the whitespace class (bit 8 of the table at 0x08C96BD9), takes one sign, resolves base 0 / 0x
// ('0' then 'x'/'X' gives 16, a plain leading '0' octal, else ten), asks 08B702B4 for the 2^64-1 / base quotient and
// 08B708C4 for its remainder, then accumulates while the digit fits that limit. The result comes back in v1:v0 (negated
// for '-'); a text with no digit stores '"' at *a0 and returns -1. Rejected digits leave the accumulator as it was.
// The accumulator is the original's 32-bit cross-product (multu + two madds), not a plain 64-bit multiply: with a base
// whose bit 31 is set (`a3` is unvalidated) the two differ.

inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x08ACD920 (a0 = device, a1 = the transfer's state block): a read/retry state machine. The lock at +0x80 (08B344E0 /
// 08B3457C) guards the state byte +0xD4 and the mode +0xCC: a zero state returns at once, a zero mode takes the 08ACCD54
// path (0x2000-byte request through 08B24580, then 08B2440C or the state cleared), any other mode but 1 only waits
// 20000 us. Mode 1 works through up to sixteen 0x1400-byte slots at sp+0xC + attempt * 0x140: the slot's lock (+0x164 of
// the block at +0xAC), 08C7AD88 with the transfer's pointers, then (state byte still set) either a 0x80618001 answer
// (10000 us and 0xC9 set when +0x304 of a0 is set, 08ACD86C otherwise, the same slot retried) or no answer at all (the
// data copied by 08B79A88 from the block +0x10 / +0x14 and 5000 us). After the sixteenth slot a 0x1400-byte request goes
// out; every ending waits 20000 us and starts over.

} // namespace
} // namespace new_batch_main_456
} // namespace gt::game

#define MAIN456(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_456::name, gt::ReturnKind::kind)
