// Structured rewrites of functions from 08AD49E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"
#include "gt/vfpu.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD49E8 {

using namespace gt::game::structured;

namespace {

namespace v = gt::vfpu;

// Lanes of a vector register's column: S<m><c><r> is its column plus r * 0x20.
constexpr u32 lane_h01(u32 column, u32 index) { return column + index * 0x20u; }

} // namespace

// Filters `added` (a2) 16-bit samples at a1 in place, four at a time (two pairs of channels), through the one-pole filter of the meter a0,
// and adds them to its measures; at 0x2274 samples the meter is read out by 0x08AD47E4.
// Meter: +0 the filter's memory, +0x10 the peaks, +0x20 the sums of squares, +0x30 the samples so far, +0x34 feedback, +0x38 gain.
void func_08AD49E8(Runtime &rt, AllegrexContext &ctx) {
    using v::Binary;
    // The vectors, by what they hold between the steps of the loop.
    constexpr u32 scratch = 0u, memory = 1u, output = 2u, input = 3u;                          // C000 C010 C020 C030
    constexpr u32 samples = 4u, squares = 5u, filtered = 6u, feedback = 7u;                    // C100 C110 C120 C130
    constexpr u32 peaks = 8u, sums = 9u, gain = 10u;                                           // C200 C210 C220
    constexpr u32 later_scratch = 64u, later_memory = 65u, later_output = 66u, later_samples = 68u;  // their second pair of lanes
    const u32 meter = argument(ctx, 0), data = argument(ctx, 1), added = argument(ctx, 2);
    const auto load_pair = [&](u32 vector, u32 address) {
        v::load_scalar(rt, ctx, lane_h01(vector, 0u), address);
        v::load_scalar(rt, ctx, lane_h01(vector, 1u), address + 4u);
    };
    const auto copy = [&](u32 to, u32 from) { v::unary(ctx, 0u, to, from, 4u); };
    const auto add_absolute_peak = [&](u32 to, u32 values, u32 against) {
        v::prefix(ctx, 0u, 0xFE4u);  // the source reads as its absolute values
        v::min_max(ctx, to, values, against, 4u, true);
    };

    const u32 before = word(rt, meter + 0x30u);
    v::vector_init(ctx, sums, 4u, false);
    v::load_quad(rt, ctx, input, meter);
    put(rt, meter + 0x30u, before + added);
    copy(scratch, sums);
    copy(memory, sums);
    load_pair(scratch, data);
    v::load_scalar(rt, ctx, memory, meter + 0x34u);
    copy(output, sums);
    v::unpack_ints(ctx, 3u, scratch, scratch, 2u);
    copy(feedback, memory);
    v::load_scalar(rt, ctx, output, meter + 0x38u);
    v::int_to_float(ctx, memory, scratch, 31u, 4u);
    copy(gain, output);
    load_pair(scratch, data + 8u);
    copy(output, memory);
    v::unpack_ints(ctx, 3u, scratch, scratch, 2u);
    v::binary(ctx, Binary::Add, output, memory, input, 2u);
    copy(peaks, sums);
    v::scale(ctx, input, output, feedback, 2u);
    copy(memory, output);
    v::int_to_float(ctx, samples, scratch, 31u, 4u);
    v::binary(ctx, Binary::Add, later_memory, later_output, input, 2u);
    v::scale(ctx, filtered, memory, gain, 4u);
    v::scale(ctx, memory, later_memory, feedback, 2u);

    // Each step stores the four samples filtered before it and reads the four after the next.
    const s32 steps = (signed_of(added) >> 1) - 2;
    u32 next = data + 0x10u;
    for (s32 i = 0; i < steps; ++i, next += 8u) {
        load_pair(input, next);
        copy(scratch, samples);
        v::float_to_int(ctx, 17u, output, filtered, 31u, 4u);
        v::binary(ctx, Binary::Add, scratch, samples, memory, 2u);
        v::binary(ctx, Binary::Mul, squares, filtered, filtered, 4u);
        v::pack_ints(ctx, 3u, output, output, 4u);
        v::scale(ctx, samples, scratch, feedback, 2u);
        copy(memory, scratch);
        v::unpack_ints(ctx, 3u, input, input, 2u);
        v::store_scalar(rt, ctx, lane_h01(output, 1u), next - 0xCu);
        add_absolute_peak(peaks, filtered, peaks);
        v::binary(ctx, Binary::Add, later_memory, later_scratch, samples, 2u);
        v::store_scalar(rt, ctx, lane_h01(output, 0u), next - 0x10u);
        v::binary(ctx, Binary::Add, sums, sums, squares, 4u);
        v::int_to_float(ctx, samples, input, 31u, 4u);
        v::scale(ctx, filtered, memory, gain, 4u);
        v::scale(ctx, memory, later_memory, feedback, 2u);
    }

    // The last eight samples, already read.
    const u32 last = next - 0x10u;
    copy(scratch, samples);
    v::float_to_int(ctx, 17u, output, filtered, 31u, 4u);
    v::binary(ctx, Binary::Add, scratch, samples, memory, 2u);
    v::binary(ctx, Binary::Mul, input, filtered, filtered, 4u);
    v::pack_ints(ctx, 3u, output, output, 4u);
    v::scale(ctx, memory, scratch, feedback, 2u);
    copy(samples, scratch);
    v::store_scalar(rt, ctx, lane_h01(output, 0u), last);
    v::binary(ctx, Binary::Add, input, sums, input, 4u);
    v::binary(ctx, Binary::Add, later_samples, later_scratch, memory, 2u);
    v::store_scalar(rt, ctx, lane_h01(output, 1u), last + 4u);
    add_absolute_peak(squares, filtered, peaks);
    v::scale(ctx, memory, samples, gain, 4u);
    v::scale(ctx, samples, later_samples, feedback, 2u);
    v::float_to_int(ctx, 17u, scratch, memory, 31u, 4u);
    v::binary(ctx, Binary::Mul, output, memory, memory, 4u);
    add_absolute_peak(memory, memory, squares);
    v::pack_ints(ctx, 3u, scratch, scratch, 4u);
    v::binary(ctx, Binary::Add, input, input, output, 4u);
    v::store_scalar(rt, ctx, lane_h01(scratch, 0u), last + 8u);
    v::store_scalar(rt, ctx, lane_h01(scratch, 1u), last + 0xCu);

    v::load_quad(rt, ctx, output, meter + 0x20u);
    v::load_quad(rt, ctx, scratch, meter + 0x10u);
    const s32 total = s32_at(rt, meter + 0x30u);
    v::binary(ctx, Binary::Add, input, input, output, 4u);
    v::store_quad(rt, ctx, samples, meter);
    v::min_max(ctx, memory, memory, scratch, 4u, true);
    const bool full = total >= 0x2274;
    v::store_quad(rt, ctx, memory, meter + 0x10u);
    v::store_quad(rt, ctx, input, meter + 0x20u);
    give_pair(ctx, full ? 1u : 0u, last + 4u);
    if (full) tail_call(ctx, 0x08AD47E4u, {meter});
}

} // namespace st_08AD49E8
} // namespace gt::game

GT_DECOMP(0x08AD49E8u, gt::game::st_08AD49E8::func_08AD49E8, gt::ReturnKind::DoubleWord);
