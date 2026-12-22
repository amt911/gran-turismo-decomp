// Big function 0x088CFB14 (a0 = a ramp-controlled value holder, a1 = the source object whose vtable slot 0x1C answers a float):
// one update step. The holder's first word is the world block; its row `index = word(+0x10)` is found by 0x088DA788
// (block + 0xC0 -> table, 0x3E8 bytes per row, +0x30) and its first float taken. 0x088CFA9C(self, f12 = float +0x144,
// f13 = that float) gives the ramp target (f22); 0x088CF414(self, float +0x140) is stored at +0x114; 0x088CF4AC(self, f22)
// at +0x120; the source's slot 0x1C answers a float that 0x088CF4F8 turns into the value at +0x118; 0x088CF554 gives the
// one at +0x11C. The product rate = 0x11C-value * (+0x114 * +0x120 * +0x118) (f21) is scaled by 1000 and by 0x3C88AB7C (f20).
// When f20 is positive the source is asked again and 0x088CF5F4(self, f12 = f21, f13 = f22, f14 = answer) applies it; the
// result is f20. Otherwise the byte word at +0xBC is cleared and the result is +0.0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088CFB14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `lw v1, 0(source); lw v0, 0x1C(v1); jalr v0` with a0 = source.
float ask_source(Runtime &rt, AllegrexContext &ctx, u32 source) {
    return call_indirect(rt, ctx, word(rt, word(rt, source) + 0x1Cu), {source}, {}).f0;
}

void func_088CFB14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);

    const float rate_seed = float_at(rt, self + 0x144u);
    const u32 row = call_full(rt, ctx, 0x088DA788u, {word(rt, self), word(rt, self + 0x10u)}).v0;
    const float row_value = float_at(rt, row);
    const float target = call_full(rt, ctx, 0x088CFA9Cu, {self}, {rate_seed, row_value}).f0;
    const float ramp = call_full(rt, ctx, 0x088CF414u, {self}, {float_at(rt, self + 0x140u)}).f0;
    put_float(rt, self + 0x114u, ramp);
    const float shaped = call_full(rt, ctx, 0x088CF4ACu, {self}, {target}).f0;
    put_float(rt, self + 0x120u, shaped);
    const float answer = ask_source(rt, ctx, source);
    const float scaled = call_full(rt, ctx, 0x088CF4F8u, {self}, {answer}).f0;
    put_float(rt, self + 0x118u, scaled);
    const float last = call_full(rt, ctx, 0x088CF554u, {self}).f0;
    put_float(rt, self + 0x11Cu, last);

    const float product = psp_mul(psp_mul(ramp, shaped), scaled);
    const float rate = psp_mul(last, product);
    const float result_scaled = psp_mul(psp_mul(rate, 1000.0f), std::bit_cast<float>(0x3C88AB7Cu));
    float result = result_scaled;
    if (0.0f < result_scaled) {
        const float again = ask_source(rt, ctx, source);
        (void)call_full(rt, ctx, 0x088CF5F4u, {self}, {rate, target, again});
    } else {
        result = 0.0f;
        put(rt, self + 0xBCu, 0u);
    }
    ctx.fpr[0] = result;
}

}  // namespace
}  // namespace big_088CFB14
}  // namespace gt::game

GT_DECOMP(0x088CFB14u, gt::game::big_088CFB14::func_088CFB14, gt::ReturnKind::Float);
