// Hot batch 109: functions of up to 40 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_109 {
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
inline std::uint32_t swapped(std::uint32_t value) { return __builtin_bswap32(value); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

} // namespace

// The shared body of func_088FDB9C / func_088FDC78 -> a float of a block tagged 'Gcif' (big-endian at +0): -1.0 unless the
// tag matches and index < func_088FDA60(block); otherwise the byte-swapped word at +field of func_088FDA84(block, index).
inline void tagged_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t field) {
    constexpr std::uint32_t kTag = 0x47636966u;
    const std::uint32_t block = ctx.gpr[4];
    const std::uint32_t index = ctx.gpr[5];
    ctx.fpr[0] = -1.0f;
    if (swapped(word(rt, block)) != kTag) {
        ctx.gpr[2] = kTag;
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t count = call_set(rt, ctx, 0x088FDA60u, {});
    ctx.fpr[0] = -1.0f;
    if (!(signed_of(index) < signed_of(count))) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::uint32_t entry = call_set(rt, ctx, 0x088FDA84u, {block, index});
    ctx.fpr[0] = std::bit_cast<float>(swapped(word(rt, entry + field)));
}

} // namespace hot_batch_109
} // namespace gt::game

#define HOT109(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_109::name, gt::ReturnKind::kind)

// HOT109(0x08AC0B50u, func_08AC0B50, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08ADF910u, func_08ADF910, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B31960u, func_08B31960, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08AD96D8u, func_08AD96D8, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08AD5524u, func_08AD5524, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08A30E48u, func_08A30E48, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08862BF8u, func_08862BF8, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B0E560u, func_08B0E560, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B8DA64u, func_08B8DA64, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x088909BCu, func_088909BC, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08BF8B64u, func_08BF8B64, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x088F9C80u, func_088F9C80, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x0888B5CCu, func_0888B5CC, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x088E0BE4u, func_088E0BE4, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08AC45F4u, func_08AC45F4, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08ADC27Cu, func_08ADC27C, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x088DD870u, func_088DD870, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B34060u, func_08B34060, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08A2B5DCu, func_08A2B5DC, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08AA22BCu, func_08AA22BC, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08AA2494u, func_08AA2494, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B2DEE4u, func_08B2DEE4, DoubleWord);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08ADD674u, func_08ADD674, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x088D3D10u, func_088D3D10, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x088D6114u, func_088D6114, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B1D860u, func_08B1D860, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
