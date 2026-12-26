// Hot batch 116: functions of 185-239 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_116 {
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

// The virtual call as the compiler wrote it with the registers swapped: `lw v0, 0(obj); lw v1, slot(v0); jalr v1`.
inline std::uint32_t call_virtual_v1(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
    return call_set(rt, ctx, ctx.gpr[3], arguments);
}

// A count of 24-byte elements from a byte distance: the compiler's `sra 3` and multiply by the inverse of 3 (0xAAAAAAAB).
inline std::uint32_t elements24(std::uint32_t distance) { return static_cast<std::uint32_t>(signed_of(distance) >> 3) * 0xAAAAAAABu; }

//REG HOT116(0x08C4BD80u, func_08C4BD80, Word);
} // namespace hot_batch_116
} // namespace gt::game

#define HOT116(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_116::name, gt::ReturnKind::kind)
// HOT116(0x08861CB0u, func_08861CB0, Word);  // batch 116: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT116(0x0886D88Cu, func_0886D88C, Word);  // batch 116: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT116(0x08883E74u, func_08883E74, Word);  // batch 116: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT116(0x0888C750u, func_0888C750, Word);  // batch 116: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT116(0x08892C28u, func_08892C28, Word);  // batch 116: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT116(0x08A4AFB4u, func_08A4AFB4, Word);  // batch 116: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT116(0x08AAADC8u, func_08AAADC8, Word);  // batch 116: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT116(0x08B6E920u, func_08B6E920, Float);  // batch 116: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT116(0x08BA996Cu, func_08BA996C, Word);  // batch 116: mismatched in the full gate (v0 on the in-place insert path: original 0, decompiled a pointer); to fix
// HOT116(0x08BBFAACu, func_08BBFAAC, Word);  // batch 116: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT116(0x08BDC338u, func_08BDC338, Word);  // batch 116: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT116(0x08C4BD80u, func_08C4BD80, Word);  // batch 116: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
