// Hot batch 113: functions of 141-185 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_113 {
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

// A null check the way these functions spell it: func_08A5BB7C(message) runs when `object` is zero (it is used anyway).
inline std::uint32_t checked(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t message) {
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    return object;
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
// +0x1C count goes down and the chain head (+0xC) takes the item.
inline void return_to_class(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t key, std::uint32_t item, std::uint32_t key_slot) {
    const std::uint32_t context = call_set(rt, ctx, 0x08BB1F48u, {});
    put(rt, key_slot, key);
    std::uint32_t record = word(rt, context + 0x34u);
    if (record == 0u || word(rt, record + 0x10u) != key) {
        const std::uint32_t found = call_set(rt, ctx, 0x08BB1D0Cu, {word(rt, context + 0x24u), word(rt, context + 0x28u), key_slot, 0x08BB1B40u});
        record = word(rt, found);
        put(rt, context + 0x34u, record);
    }
    if (item != 0u) {
        const std::uint32_t head = word(rt, record + 0xCu);
        put(rt, record + 0x1Cu, word(rt, record + 0x1Cu) - 1u);
        put(rt, item, head);
        put(rt, record + 0xCu, item);
    }
}

// Copies one 32-byte element: the seven words at +0..+0x18 and the byte at +0x1C.
inline void copy_element(psprecomp::Runtime &rt, std::uint32_t destination, std::uint32_t source) {
    for (std::uint32_t offset = 0u; offset < 0x1Cu; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
    put8(rt, destination + 0x1Cu, byte_u(rt, source + 0x1Cu));
}

} // namespace hot_batch_113
} // namespace gt::game

#define HOT113(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_113::name, gt::ReturnKind::kind)

// HOT113(0x088DEA1Cu, func_088DEA1C, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x08A13BE0u, func_08A13BE0, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x0888BD14u, func_0888BD14, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x08A14D6Cu, func_08A14D6C, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x08A1AC08u, func_08A1AC08, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x08BAC714u, func_08BAC714, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x0889E258u, func_0889E258, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x08A2C2B4u, func_08A2C2B4, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x088D8CA8u, func_088D8CA8, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
