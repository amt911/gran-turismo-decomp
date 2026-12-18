// 0x0891E2A8 (a0 = destination, a1 = state whose floats at +0x234 / +0x238 are a blend weight and its phase,
// a2 = source: 16 words of floats then the kind word at +0x40, f12 = t): interpolates between the two 3-float
// rows (+0 / +0xC) and the pair at +0x18 of the source's two halves (words 0..7 against 8..15).
//   * kind 1: the phase (+0x238) steps by -4 or +4 (by whether 1 - t < 0.5), the weight (+0x234) adds the phase and
//     is clamped to [0, 1], and the weight blends;
//   * kind 2: the weight is set to t * 130.5... (t*130 / (t*60 + 100 - 30)) and blends;
//   * any other kind: t itself blends.
// The source words are copied to the frame first (the original reads them back from there); the weight is
// re-read from the state after each store, as the original does (the destination may alias the state).
// Returns the destination in v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_0891E2A8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kWeight = 0x234u;
constexpr u32 kPhase = 0x238u;

void func_0891E2A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4];
    const u32 state = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const float t = ctx.fpr[12];
    const u32 kind = word(rt, source + 0x40u);
    GuestFrame frame(ctx, 0x40u);
    for (u32 i = 0u; i < 16u; ++i) put(rt, frame.at(i * 4u), word(rt, source + i * 4u));
    const auto slot = [&](u32 index) { return float_at(rt, frame.at(index * 4u)); };
    const u32 weight_at = state + kWeight;

    if (kind != 1u && kind != 2u) {
        for (u32 i = 0u; i < 3u; ++i) {
            const float a = slot(i);
            const float b = slot(3u + i);
            const float da = slot(8u + i) - a;
            const float db = slot(11u + i) - b;
            put_float(rt, dest + i * 4u, a + t * da);
            put_float(rt, dest + 0xCu + i * 4u, b + t * db);
        }
        const float a = slot(6u);
        const float b = slot(7u);
        const float da = slot(14u) - a;
        const float db = slot(15u) - b;
        put_float(rt, dest + 0x18u, a + t * da);
        put_float(rt, dest + 0x1Cu, b + t * db);
        ctx.gpr[2] = dest;
        return;
    }

    if (kind == 1u) {
        float phase = float_at(rt, state + kPhase);
        if (1.0f - t < 0.5f) {
            phase = phase - 4.0f;
        } else {
            phase = phase + 4.0f;
        }
        put_float(rt, state + kPhase, phase);
        float weight = float_at(rt, weight_at) + phase;
        put_float(rt, weight_at, weight);
        if (weight < 0.0f) {
            weight = 0.0f;
            put_float(rt, weight_at, 0.0f);
        }
        if (1.0f < weight) {
            weight = 1.0f;
            put_float(rt, weight_at, 1.0f);
        }
        put_float(rt, weight_at, weight);
        float factor = weight;
        for (u32 i = 0u; i < 3u; ++i) {
            const float a = slot(i);
            const float b = slot(3u + i);
            const float da = slot(8u + i) - a;
            const float db = slot(11u + i) - b;
            put_float(rt, dest + i * 4u, a + da * factor);
            put_float(rt, dest + 0xCu + i * 4u, b + db * float_at(rt, weight_at));
            factor = float_at(rt, weight_at);
        }
    } else {
        const float scale = t * 130.0f;
        const float divisor = (t * 60.0f + 100.0f) - 30.0f;
        put_float(rt, weight_at, scale / divisor);
        for (u32 i = 0u; i < 3u; ++i) {
            const float a = slot(i);
            const float da = slot(8u + i) - a;
            const float factor = float_at(rt, weight_at);
            const float b = slot(3u + i);
            const float db = slot(11u + i) - b;
            put_float(rt, dest + i * 4u, a + da * factor);
            put_float(rt, dest + 0xCu + i * 4u, b + db * float_at(rt, weight_at));
        }
    }
    const float a = slot(6u);
    const float b = slot(7u);
    const float da = slot(14u) - a;
    const float db = slot(15u) - b;
    put_float(rt, dest + 0x18u, a + da * float_at(rt, weight_at));
    put_float(rt, dest + 0x1Cu, b + db * float_at(rt, weight_at));
    ctx.gpr[2] = dest;
}

} // namespace
} // namespace big_0891E2A8
} // namespace gt::game

#define BIG0891E2A8(address, name, kind) GT_DECOMP(address, gt::game::big_0891E2A8::name, gt::ReturnKind::kind)
BIG0891E2A8(0x0891E2A8u, func_0891E2A8, Word);
