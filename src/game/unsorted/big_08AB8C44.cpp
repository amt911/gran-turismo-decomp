// Big function 0x08AB8C44 (a0 = the running levels, one float per column; a1 = the columns, an array of a2 pointers to
// float tracks; a2 = the column count; a3 = the samples per column; t0 = the stride between a track's samples in floats;
// t1 = out: the largest absolute sample; t2 = out: the root of the mean level). Per column the mean square of its samples
// is taken (a quarter weight) and blended into the column's running level (three quarters of the old one); the levels
// sum up, the track's extremes are kept, and the result is the largest absolute extreme (written to *t1) and the square
// root (0x08B49D7C, 0 for negatives) of the summed levels per sample (written to *t2).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AB8C44 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kSquareRoot = 0x08B49D7Cu;  // float sqrt(float), 0 for a negative argument

void func_08AB8C44(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    u32 levels = ctx.gpr[4];
    u32 columns = ctx.gpr[5];
    const s32 column_count = static_cast<s32>(ctx.gpr[6]);
    const s32 sample_count = static_cast<s32>(ctx.gpr[7]);
    const u32 stride = ctx.gpr[8] << 2;
    const u32 max_abs_out = ctx.gpr[9];
    const u32 rms_out = ctx.gpr[10];

    float lowest = 0.0f;
    float highest = 0.0f;
    float level_sum = 0.0f;
    for (s32 column = 0; column < column_count; ++column) {
        u32 track = word(rt, columns);
        float square_sum = 0.0f;
        for (s32 sample = 0; sample < sample_count; ++sample) {
            const float value = float_at(rt, track);
            track += stride;
            square_sum = square_sum + psp_mul(value, value);
            if (!(lowest < value)) lowest = value;
            if (highest < value) highest = value;
        }
        // The level: a quarter of this column's square sum plus three quarters of the old level (a column without
        // samples blends nothing: its square sum, hence the first term, is 0).
        const float level = psp_mul(square_sum, 0.25f) + psp_mul(float_at(rt, levels), 0.75f);
        put_float(rt, levels, level);
        level_sum = level_sum + level;
        columns += 4u;
        levels += 4u;
    }
    const float low_abs = std::fabs(lowest);
    float peak = std::fabs(highest);
    if (peak < low_abs) peak = low_abs;
    put_float(rt, max_abs_out, peak);
    const float total = static_cast<float>(static_cast<s32>(static_cast<std::uint32_t>(column_count) *
                                                            static_cast<std::uint32_t>(sample_count)));
    const float mean = level_sum / total;
    put_float(rt, rms_out, call_guest(rt, ctx, kSquareRoot, {}, {mean}).f0);
}

} // namespace
} // namespace big_08AB8C44
} // namespace gt::game

GT_DECOMP(0x08AB8C44u, gt::game::big_08AB8C44::func_08AB8C44, gt::ReturnKind::Void);
