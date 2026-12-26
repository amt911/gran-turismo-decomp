// Hot batch 118: functions of 240-300 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_118 {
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

// Copies `count` words from `source` to `destination`.
inline void copy_words(psprecomp::Runtime &rt, std::uint32_t destination, std::uint32_t source, std::uint32_t count) {
    for (std::uint32_t index = 0u; index < count; ++index) put(rt, destination + index * 4u, word(rt, source + index * 4u));
}

// What follows func_08B34888(owner) when one use is dropped: count 0 -> unlock, the weak holder (+0x34 / +0x38) told (virtual
// slot 0), then func_08B28BE0 and the free func_08B64654; otherwise the count steps down and, when it reaches 0, the
// weak state is taken out (virtual slots 8 and 0 run after the unlock, func_08B34C1C first when byte +0x30 is set).
inline void lock_drop_use(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t owner) {
    if (word(rt, owner + 0x2Cu) == 0u) {
        call_set(rt, ctx, 0x08B34B24u, {owner});
        const std::uint32_t weak = owner + 0x34u;
        const std::uint32_t holder = word(rt, weak + 4u);
        if (holder != 0u) {
            call_virtual_at(rt, ctx, holder, 0u, {holder, word(rt, owner + 0x34u)});
            put(rt, weak + 4u, 0u);
            put(rt, owner + 0x34u, 0u);
        }
        call_set(rt, ctx, 0x08B28BE0u, {owner});
        call_set(rt, ctx, 0x08B64654u, {owner});
        return;
    }
    std::uint32_t dropped_second = 0u;
    std::uint32_t dropped_first = 0u;
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
    if (word(rt, owner + 0x2Cu) == 0u) {
        const std::uint32_t weak_object = word(rt, owner + 0x34u);
        if (weak_object != 0u) {
            dropped_second = word(rt, owner + 0x38u);
            dropped_first = weak_object;
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
        }
        if (byte_u(rt, owner + 0x30u) != 0u) call_set(rt, ctx, 0x08B34C1Cu, {owner});
    }
    call_set(rt, ctx, 0x08B34B24u, {owner});
    if (dropped_first != 0u) call_virtual_at(rt, ctx, dropped_first, 8u, {dropped_first});
    if (dropped_second != 0u) call_virtual_at(rt, ctx, dropped_second, 0u, {dropped_second, dropped_first});
}

// Puts `item` (when non-null) on the free chain of the size-class record that func_08BB1F48()'s table gives for `key`
// (looked up, or made with func_08BB1D0C(+0x24, +0x28, &key, 0x08BB1B40) when missing or of another class): the record's
// +0x1C count goes down and the chain head (+0xC) takes the item. v0 ends as the original's: the new count with an item, else
// the lookup result (or `key` when the cached record matched).
inline void return_to_class(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t key, std::uint32_t item, std::uint32_t key_slot) {
    const std::uint32_t context = call_set(rt, ctx, 0x08BB1F48u, {});
    put(rt, key_slot, key);
    std::uint32_t record = word(rt, context + 0x34u);
    if (record != 0u) ctx.gpr[2] = word(rt, record + 0x10u);
    if (record == 0u || word(rt, record + 0x10u) != key) {
        const std::uint32_t found = call_set(rt, ctx, 0x08BB1D0Cu, {word(rt, context + 0x24u), word(rt, context + 0x28u), key_slot, 0x08BB1B40u});
        record = word(rt, found);
        put(rt, context + 0x34u, record);
    }
    if (item != 0u) {
        const std::uint32_t head = word(rt, record + 0xCu);
        const std::uint32_t count = word(rt, record + 0x1Cu) - 1u;
        put(rt, record + 0x1Cu, count);
        put(rt, item, head);
        put(rt, record + 0xCu, item);
        ctx.gpr[2] = count;
    }
}

} // namespace hot_batch_118
} // namespace gt::game

#define HOT118(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_118::name, gt::ReturnKind::kind)
// HOT118(0x08BACB64u, func_08BACB64, Word);  // batch 118: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT118(0x08A1ED68u, func_08A1ED68, Word);  // batch 118: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT118(0x0895FA54u, func_0895FA54, Word);  // batch 118: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT118(0x08867268u, func_08867268, Word);  // batch 118: mismatched in the full gate (the 0x9C branch at 0x088672BC is read backwards: a non-zero func_088CE914 jumps to 0x08867654); to rewrite
// HOT118(0x08BC728Cu, func_08BC728C, Word);  // batch 118: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT118(0x08BC9A34u, func_08BC9A34, Word);  // batch 118: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
