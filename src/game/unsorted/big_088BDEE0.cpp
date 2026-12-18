// 0x088BDEE0: ...
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088BDEE0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using s32 = std::int32_t;
using u32 = std::uint32_t;

// s0-s7 are callee-saved: the original saves and restores them.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[8];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose v0, v1 and f0 are all kept, with optional float arguments ($f12, $f13).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// The FPU's add / subtract: an infinity meeting its opposite is the PSP's default NaN (0x7FC00000), not the host's.
inline float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}
inline float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}

// a0 = object, a1 = index. Returns a value in f0, limited to the range [global 0x08CE30AC, data + 0x1360].
void func_088BDEE0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kLimitState = 0x08CE3090u;
    constexpr u32 kLowerLimit = 0x08CE30ACu;
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const u32 holder = frame.at(0u);
    const u32 link = self + 4u;
    const u32 car = word(rt, self + 0x24u);
    const u32 source = word(rt, self + 0x1Cu);
    const u32 kind_byte = rt.memory().load8(car + 0x10u);
    const u32 point = word(rt, self + 0x18u);
    call(rt, ctx, 0x088C50B8u, {holder, source, kind_byte});
    const u32 record = call(rt, ctx, 0x088C50C4u, {holder, index});
    const u32 first = word(rt, self);
    const u32 settings = word(rt, self + 0x14u);
    const u32 state = call(rt, ctx, 0x088B1A0Cu, {first});
    u32 selector = 1u;
    if (state != 2u) selector = (state ^ 3u) != 0u ? 0u : 2u;
    const float base = call_full(rt, ctx, 0x088BD6BCu, {record, point, link, settings, selector}).f0;
    const float scale = call_full(rt, ctx, 0x088BB664u, {record, point}, {base}).f0;

    const u32 data = word(rt, link + 4u);
    float grip = float_at(rt, point + 0xCu);
    const s32 category = signed_byte(rt, data + 3u);
    const float factor = float_at(rt, point + 8u);
    const float offset = float_at(rt, point + 0x10u);
    if (category == 0) grip = 1.0f;

    u32 tune = word(rt, self + 0x14u);
    if (rt.memory().load8(tune + 0xEu) != 0u && category == 2 && rt.memory().load8(car + 0xA5u) == 0u) {
        const float low = call_full(rt, ctx, 0x089468C0u, {tune + 0xB4u}, {grip}).f0;
        const float high = call_full(rt, ctx, 0x089468C0u, {word(rt, self + 0x14u) + 0xC0u}, {grip}).f0;
        grip = psp_add(grip, call_full(rt, ctx, 0x088BB5C4u, {car}, {low, high}).f0);
        tune = word(rt, self + 0x14u);
    }
    const u32 enabled = rt.memory().load8(tune + 0xDu);
    float result = psp_mul(grip, factor);
    if (enabled != 0u && (rt.memory().load16(car + 0x48u) & 0x3Eu) != 0u) {
        const u32 current = word(rt, link + 4u);
        float amount = float_at(rt, car + 0x78u);
        const s32 current_category = signed_byte(rt, current + 3u);
        const float weight = float_at(rt, tune + 0x98u);
        if (current_category == 0) amount = 1.0f;
        amount = psp_mul(amount, weight);
        result = psp_mul(result, psp_sub(1.0f, amount));
    }

    const s32 angle = signed_byte(rt, record + 2u);
    float bias = 0.0f;
    if (angle >= -0x7E) bias = psp_mul(static_cast<float>(angle), std::bit_cast<float>(0x3E8E38E4u));
    const u32 slot = static_cast<u32>(signed_byte(rt, record + 0x12u));
    const u32 shared = word(rt, link);
    const u32 locked = rt.memory().load8(slot + shared + 0x1318u);
    const float shift = psp_add(offset, bias);
    if (locked == 0u) {
        result = psp_mul(result, call_full(rt, ctx, 0x089468C0u, {tune + 0x160u, shared}, {float_at(rt, shared + 0x4B0u)}).f0);
    }

    const float scaled = psp_mul(result, scale);
    const s32 ready = signed_byte(rt, kLimitState);
    result = psp_add(scaled, shift);
    if (ready != 0) {
        ctx.gpr[3] = static_cast<u32>(ready);
    } else if (call_full(rt, ctx, 0x08B6441Cu, {kLimitState, shared}).v0 != 0u) {
        put(rt, kLowerLimit, 0x40B1C71Du);
        call_full(rt, ctx, 0x08B64494u, {kLimitState});
    }

    const float upper = float_at(rt, word(rt, link) + 0x1360u);
    if (upper < result) {
        result = upper;
    } else {
        const float lower = float_at(rt, kLowerLimit);
        if (result < lower) result = lower;
    }
    ctx.gpr[2] = 0x08CE0000u;
    ctx.fpr[0] = result;
}

} // namespace
} // namespace big_088BDEE0
} // namespace gt::game

GT_DECOMP(0x088BDEE0u, gt::game::big_088BDEE0::func_088BDEE0, gt::ReturnKind::Float);
