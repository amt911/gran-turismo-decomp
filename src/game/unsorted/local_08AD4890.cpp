// Functions that share the helpers of this file.
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/vector_math.hpp"

namespace gt::game {

using namespace structured;

namespace {

// What one ear's filter remembers between two samples.
struct Memory {
    float next, after;
};

// One step of a filter with two poles and two zeros: `in` are its factors for the sample that enters, `back` those for the one that leaves.
float filtered(Memory &memory, const math::Vector &in, const math::Vector &back, float sample) {
    const float result = memory.next + in.x * sample;
    memory.next = in.y * sample + memory.after + back.x * result + 0.0f;
    memory.after = in.z * sample + back.y * result;
    return result;
}

} // namespace

// Filters `added` samples of 16 bits at `data` in place, those of each ear in turns, and counts them in the meter `self`; at 0x2274 samples the meter is read
// out by 0x08AD47E4. Meter: +0x10 the peaks, +0x20 the sums of squares, +0x40 and +0x50 what the filters of the two ears remember, +0x60 and +0x70 their factors.
GT_FUNCTION(0x08AD4890u, filter_samples_biquad_and_meter, DoubleWord, (Game &game, Ptr<Object_08AD47E4> self, u32 data, u32 added)) {
    self->sample_count = self->sample_count + added;
    const s32 groups = static_cast<s32>(added) >> 2;
    Memory first{math::load_float(game, self + 0x40u), math::load_float(game, self + 0x44u)};
    Memory second{math::load_float(game, self + 0x50u), math::load_float(game, self + 0x54u)};
    const math::Vector back = math::load_vector(game, self + 0x60u), in = math::load_vector(game, self + 0x70u);
    const auto step = [&](const math::Vector &samples) {
        math::Vector out;
        out.x = filtered(first, in, back, samples.x);
        out.y = filtered(second, in, back, samples.y);
        out.z = filtered(first, in, back, samples.z);
        out.w = filtered(second, in, back, samples.w);
        return out;
    };
    for (s32 group = 0; group < groups; ++group)
        for (const u32 place : {data + 0x10u * group, data + 0x10u * group + 8u}) math::store_samples(game, place, step(math::load_samples(game, place)));
    // The meter does not measure here: nothing is added to the sums, and the peaks are at least 0.
    math::Vector sums = math::load_vector(game, self + 0x20u), peaks = math::load_vector(game, self + 0x10u);
    const bool full = static_cast<s32>(self->sample_count) >= 0x2274;
    sums.x += 0.0f, sums.y += 0.0f;
    peaks.x = math::larger(peaks.x, 0.0f), peaks.y = math::larger(peaks.y, 0.0f);
    math::store_float(game, self + 0x40u, first.next), math::store_float(game, self + 0x44u, first.after);
    math::store(game, self + 0x10u, peaks);
    math::store_float(game, self + 0x50u, second.next), math::store_float(game, self + 0x54u, second.after);
    math::store(game, self + 0x20u, sums);
    if (full) return compute_rms_and_peak_flags(game, self);
    return pair(0u, static_cast<u32>(groups));
}

} // namespace gt::game
