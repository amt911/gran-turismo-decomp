// Hot batch 117: functions of 240-300 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_117 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

} // namespace

// The reference-count steps of a shared object: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful
// `sc`); true when the old value was 1.
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// The `ll/sc` increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
inline void count_up(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
// Copies `bytes` (a multiple of 16) from `source` to `destination`, 16 bytes at a time: four words loaded, then four stored.
inline void copy_words16(psprecomp::Runtime &rt, std::uint32_t destination, std::uint32_t source, std::uint32_t bytes) {
    for (std::uint32_t offset = 0u; offset != bytes; offset += 16u) {
        const std::uint32_t a = word(rt, source + offset);
        const std::uint32_t b = word(rt, source + offset + 4u);
        const std::uint32_t c = word(rt, source + offset + 8u);
        const std::uint32_t d = word(rt, source + offset + 12u);
        put(rt, destination + offset, a);
        put(rt, destination + offset + 4u, b);
        put(rt, destination + offset + 8u, c);
        put(rt, destination + offset + 12u, d);
    }
}

// A word read at any alignment (the original's lwl/lwr pair), little-endian.
inline std::uint32_t word_unaligned(psprecomp::Runtime &rt, std::uint32_t address) {
    return byte_u(rt, address) | (byte_u(rt, address + 1u) << 8) | (byte_u(rt, address + 2u) << 16) | (byte_u(rt, address + 3u) << 24);
}
// A word stored at any alignment (the original's swl/swr pair), little-endian.
inline void put_unaligned(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    for (std::uint32_t index = 0u; index < 4u; ++index) put8(rt, address + index, value >> (index * 8u));
}

// The pool's free step (the allocator of func_08BB6964, state 0x08D75F5C): block `bp` (size in units at +4) is put back
// into the address-ordered ring starting at the head (+0x14), merged with the next / previous block when they touch, the
// in-use counter (+0x20) lowered and the head moved to the block it was inserted after. Leaves the last v0 of the code.
inline void pool_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t bp) {
    constexpr std::uint32_t state = 0x08D75F5Cu;
    std::uint32_t at = word(rt, state + 0x14u);
    for (;;) {
        const bool below = at < bp;
        const std::uint32_t next = word(rt, at);
        if (below && bp < next) break;
        if (at < next) {
            at = next;
            continue;
        }
        if (below || bp < next) break;
        at = next;
    }
    put(rt, state + 0x20u, word(rt, state + 0x20u) - word(rt, bp + 4u));
    const std::uint32_t size = word(rt, bp + 4u);
    const std::uint32_t after = word(rt, at);
    std::uint32_t v0 = bp + (size << 3);
    if (v0 != after) {
        put(rt, bp, after);
    } else {
        v0 = size + word(rt, after + 4u);
        put(rt, bp + 4u, v0);
        put(rt, bp, word(rt, after));
    }
    const std::uint32_t at_size = word(rt, at + 4u);
    v0 = (at_size << 3) + at;
    if (bp != v0) {
        put(rt, at, bp);
    } else {
        v0 = at_size + word(rt, bp + 4u);
        put(rt, at + 4u, v0);
        put(rt, at, word(rt, bp));
    }
    put(rt, state + 0x14u, at);
    ctx.gpr[2] = v0;
}

// The pool's first-use set-up behind the guard byte 0x08D75F50 (as in func_08BB6964).
inline void pool_setup(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t state = 0x08D75F5Cu;
    constexpr std::uint32_t guard = 0x08D75F50u;
    if (sext8(byte_u(rt, guard)) != 0u) return;
    if (call_set(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    put(rt, state + 0x18u, 0x1001u);
    put(rt, state, 0u);
    put(rt, state + 4u, 0u);
    put(rt, state + 8u, 0u);
    put(rt, state + 0x14u, 0x08D75F68u);
    put(rt, state + 0x1Cu, 0u);
    put(rt, state + 0x20u, 0u);
    put(rt, state + 0x24u, 0u);
    put(rt, state + 0xCu, 0x08D75F68u);
    put(rt, state + 0x10u, 0u);
    call_set(rt, ctx, 0x08B64494u, {guard});
    call_set(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
}

// Puts `item` (when non-null) on the free chain of the size-class record that func_08BB1F48()'s table gives for `key`
// (looked up, or made with func_08BB1D0C(+0x24, +0x28, &key, 0x08BB1B40) when missing or of another class): the record's
// A null check the way these functions spell it: func_08A5BB7C(message) runs when `object` is zero (it is used anyway).
inline std::uint32_t checked(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t message) {
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    return object;
}
// The virtual call as the compiler wrote it with the registers swapped: `lw v0, 0(obj); lw v1, slot(v0); jalr v1`.
inline std::uint32_t call_virtual_v1(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
    return call_set(rt, ctx, ctx.gpr[3], arguments);
}

} // namespace hot_batch_117
} // namespace gt::game

#define HOT117(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_117::name, gt::ReturnKind::kind)

// HOT117(0x08834670u, func_08834670, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x088541F0u, func_088541F0, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x0890F1C0u, func_0890F1C0, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x0894106Cu, func_0894106C, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x08948D04u, func_08948D04, Float);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x08963418u, func_08963418, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x0897BC08u, func_0897BC08, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x08A517B4u, func_08A517B4, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x08B90024u, func_08B90024, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x08BE476Cu, func_08BE476C, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
