// Functions that share the helpers of this file.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/vector_math.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (result, output, text, count): builds a string in `result` from `text`: an empty one from 0x08C8913C, "/x" from "x", "name:..."
// from the whole text; otherwise from what 0x0886B31C answers for the character that stopped the scan. Returns `result`.
GT_FUNCTION(0x0886C798u, build_source_text_string, Void, (Game &game, Ptr<Object_0886C798> result, Ptr<Object_0886AF24> output, Ptr<s8> text)) {
    GT_FRAME(0x30u);
    if (text == 0u) {
        String_construct_characters(game, pointer_cast<Object_08B93CD8>(result), table_string_map, frame.at(0x4u));
        return;
    }
    s32 character = *text;
    if (character == '/') {
        String_construct_characters(game, pointer_cast<Object_08B93CD8>(result), text + 1u, frame.at(0x3u));
        return;
    }
    if (character != 0) {
        u32 cursor = text;
        u32 count = 0u;
        for (;;) {
            const u32 code = static_cast<u32>(character);
            const bool alphanumeric = code - 'a' < 26u || code - 'A' < 26u || code - '0' < 10u;
            ++count;
            if (!alphanumeric) break;
            ++cursor;
            character = *Ptr<s8>{cursor};  // read even when the eight characters are used up
            if (signed_of(count) >= 8 || character == 0) break;
            if (character == ':') {
                String_construct_characters(game, pointer_cast<Object_08B93CD8>(result), pointer_cast<u8>(text), frame.at(0x2u));
                return;
            }
        }
    }
    const u32 value = func_0886B31C(game, output);
    GT_LOCAL(Object_08B93CD8, buffer, 8u);
    String_construct_characters(game, &buffer, pointer_cast<u8>(text), frame.at(0x1u));
    construct_concatenated_string(game, result, value, pointer_cast<Object_08B953B4_1>(&buffer));
    const u32 characters = buffer.string_data;
    const u32 header = characters - 0xCu;
    if (header != data_shared_empty_cell) {
        const s32 status = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
        if (status <= 0) free_memory_3(game, header);
    }
}

// Filters `added` (a2) 16-bit samples at a1 in place, four at a time (two pairs of channels), through the one-pole filter of the meter a0,
// and adds them to its measures; at 0x2274 samples the meter is read out by 0x08AD47E4.
// Meter: +0 the filter's memory, +0x10 the peaks, +0x20 the sums of squares, +0x30 the samples so far, +0x34 feedback, +0x38 gain.
GT_FUNCTION(0x08AD49E8u, Class_08C907F8_filter_samples_one_pole_and_meter, DoubleWord, (Game &game, Ptr<Object_08AD47E4> meter, u32 data, u32 added)) {
    meter->sample_count = meter->sample_count + added;
    const float feedback = math::load_float(game, meter + 0x34u), gain = math::load_float(game, meter + 0x38u);
    float first = math::load_float(game, meter), second = math::load_float(game, meter + 4u);  // what the filter of each ear remembers
    math::Vector sums{}, peaks{}, passed{};
    const s32 groups = std::max(signed_of(added) >> 1, 2);
    for (s32 group = 0; group < groups; ++group) {
        const u32 place = data + 8u * group;
        const math::Vector samples = math::load_samples(game, place);
        passed.x = samples.x + first, passed.y = samples.y + second;
        first = passed.x * feedback, second = passed.y * feedback;
        passed.z = samples.z + first, passed.w = samples.w + second;
        first = passed.z * feedback, second = passed.w * feedback;
        const math::Vector out = passed * gain;
        math::store_samples(game, place, out);
        sums = sums + out * out;
        peaks = math::larger(math::magnitude(out), peaks);
    }
    const bool full = signed_of(meter->sample_count) >= 0x2274;
    sums = sums + math::load_vector(game, meter + 0x20u);
    peaks = math::larger(peaks, math::load_vector(game, meter + 0x10u));
    math::store(game, meter, math::Vector{first, second, passed.z, passed.w});
    math::store(game, meter + 0x10u, peaks);
    math::store(game, meter + 0x20u, sums);
    if (full) return compute_rms_and_peak_flags(game, meter);
    return pair(0u, data + 8u * (groups - 1) + 4u);
}

} // namespace gt::game
