// Big function 0x08AF3084 (a0 = the output object, a1 = the record): the record's word +4 (or, when that is null, +8) is an object
// whose virtual slot 8 writes a vector to the frame (a0 = the frame slot, a1 = the object). With neither, the function hands the
// output and the record to 0x08AF4294 and returns the output. Otherwise: a scale starts as the record's float +0x10 and, when the
// float +0x14 is non-zero, is multiplied by 0x08B66604(+0x14 * pi/360) times the vector's float at +0x14. Then the vector's +0x24 is
// raised by twice the record's +0x18 and its +0x20 moved by (-(+0xC) / scale) * the vector's +0 before the vector goes to
// 0x08B4E734(output, vector). Returns the output object. The callee-saved f20 of the original is a local here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AF3084 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kNoObject = 0x08AF4294u;   // (output, record)
constexpr u32 kRoot = 0x08B66604u;       // float function: f12 -> f0
constexpr u32 kApply = 0x08B4E734u;      // (output, vector)
constexpr float kHalfDegreesToRadians = std::bit_cast<float>(0x3C0EFA35u);  // pi / 360

void func_08AF3084(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    u32 object = word(rt, record + 4u);
    if (object == 0u) object = word(rt, record + 8u);
    if (object == 0u) {
        (void)call_guest(rt, ctx, kNoObject, {out, record});
        ctx.gpr[2] = out;
        return;
    }
    (void)call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {frame.at(0u), object});
    const float angle = float_at(rt, record + 0x14u);
    float scale = float_at(rt, record + 0x10u);
    if (!(angle == 0.0f)) {
        const GuestResult root = call_guest(rt, ctx, kRoot, {}, {psp_mul(angle, kHalfDegreesToRadians)});
        ctx.fpr[0] = root.f0;
        scale = psp_mul(scale, psp_mul(root.f0, float_at(rt, frame.at(0x14u))));
    }
    const float negated = std::bit_cast<float>(std::bit_cast<u32>(float_at(rt, record + 0xCu)) ^ 0x80000000u);
    const float shift = psp_mul(negated / scale, float_at(rt, frame.at(0u)));
    const float second = float_at(rt, record + 0x18u);
    put_float(rt, frame.at(0x24u), float_at(rt, frame.at(0x24u)) + (second + second));
    put_float(rt, frame.at(0x20u), float_at(rt, frame.at(0x20u)) + shift);
    (void)call_guest(rt, ctx, kApply, {out, frame.at(0u)});
    ctx.gpr[2] = out;
}

} // namespace
} // namespace big_08AF3084
} // namespace gt::game

GT_DECOMP(0x08AF3084u, gt::game::big_08AF3084::func_08AF3084, gt::ReturnKind::Word);
