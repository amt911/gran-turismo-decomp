// Hot batch 110: functions of 41-60 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_110 {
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
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

} // namespace

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) {
        ctx.gpr[2] = empty;  // the original compares the rep with v0 = the empty rep, which a Word caller returns (synthetic cases)
        return;
    }
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// A C++ pointer to member function as this compiler lays it out: the function (or vtable offset) and the adjustment << 1,
// bit 0 set when the function is virtual. Returns the function to call for `object`, and sets `self` to the adjusted
// object.
inline std::uint32_t member_function(psprecomp::Runtime &rt, std::uint32_t &object, std::uint32_t function, std::uint32_t adjustment) {
    object += static_cast<std::uint32_t>(signed_of(adjustment) >> 1);
    if ((adjustment & 1u) != 0u) return word(rt, word(rt, object) + function);
    return function;
}

inline std::uint32_t unaligned_word(psprecomp::Runtime &rt, std::uint32_t address) {
    return byte_u(rt, address) | byte_u(rt, address + 1u) << 8 | byte_u(rt, address + 2u) << 16 | byte_u(rt, address + 3u) << 24;
}

} // namespace hot_batch_110
} // namespace gt::game

#define HOT110(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_110::name, gt::ReturnKind::kind)
// HOT110(0x08ABC388u, func_08ABC388, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08AC7EDCu, func_08AC7EDC, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08877354u, func_08877354, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08ACB3B4u, func_08ACB3B4, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08ACEF04u, func_08ACEF04, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08AD3E70u, func_08AD3E70, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08B0E6B0u, func_08B0E6B0, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08B327ACu, func_08B327AC, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x088A61A4u, func_088A61A4, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x088692E8u, func_088692E8, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x0885F46Cu, func_0885F46C, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x088BA534u, func_088BA534, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x088F19DCu, func_088F19DC, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08B1F2B8u, func_08B1F2B8, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
