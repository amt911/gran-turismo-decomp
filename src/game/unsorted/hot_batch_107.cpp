// Hot batch 107: small functions the 11-route gate reaches for the first time, written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name. Several of them are listed longer than they are: their code ends
// at a tail jump and the rest belongs to the next function.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_107 {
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
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
// The value `lui` leaves for an address built by a relocated lui/addiu (or lui/load/store) pair: the high half, rounded up when the low half is negative.
inline constexpr std::uint32_t lui_of(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}




// ---- functions ----





// Byte-reversed word (wsbw).
std::uint32_t swapped(std::uint32_t value) { return __builtin_bswap32(value); }

// The `call target(this, a1, k); return this` shape (`addiu a2, zero, k` before the jal).
void call_k_return_self(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t k) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[6] = k;
    (void)call_set(rt, ctx, target, {self});
    ctx.gpr[2] = self;
}
// func_08BBBE68(to, from): copies four floats.
void func_08BBBE68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    for (std::uint32_t i = 0u; i < 4u; ++i) {
        const std::uint32_t bits = word(rt, ctx.gpr[5] + 4u * i);
        ctx.set_fpr_bits((i & 1u) == 0u ? 1u : 0u, bits);
        put(rt, ctx.gpr[4] + 4u * i, bits);
    }
}
// func_08BAE364(to, from): to = -from (three floats).
void func_08BAE364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    for (std::uint32_t i = 0u; i < 3u; ++i) {
        const float value = -float_at(rt, ctx.gpr[5] + 4u * i);
        ctx.fpr[(i & 1u) == 0u ? 1u : 0u] = value;
        put_float(rt, ctx.gpr[4] + 4u * i, value);
    }
}
// func_08895074 / func_08895098 / func_088950BC() -> the byte-reversed word at +0x18 / +0xC / +8 of func_08894B68().
void byte_reversed_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t object = call_set(rt, ctx, 0x08894B68u, {});
    ctx.gpr[2] = swapped(word(rt, object + offset));
}
}  // namespace
}  // namespace hot_batch_107
}  // namespace gt::game

#define HOT107(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_107::name, gt::ReturnKind::kind)

// HOT107REGS
// HOT107(0x089833ACu, func_089833AC, Float);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x088D4E08u, func_088D4E08, Word);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x08917E80u, func_08917E80, Word);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x0885F43Cu, func_0885F43C, Word);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x08891534u, func_08891534, Word);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x08BB8B40u, func_08BB8B40, Word);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x08BB8B98u, func_08BB8B98, Word);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x08BB8B6Cu, func_08BB8B6C, Word);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x08BB8D28u, func_08BB8D28, Word);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x08BB8E40u, func_08BB8E40, Word);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
HOT107(0x08BBBE68u, func_08BBBE68, Word);
HOT107(0x08BAE364u, func_08BAE364, Word);
// HOT107(0x08AD58D8u, func_08AD58D8, Word);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x088D61E0u, func_088D61E0, Float);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x088FDD68u, func_088FDD68, Float);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT107(0x088CEF14u, func_088CEF14, Word);  // batch 107: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
