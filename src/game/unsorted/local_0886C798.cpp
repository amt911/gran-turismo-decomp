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
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 lane_h01(u32 column, u32 index) { return column + index * 0x20u; }

} // namespace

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
    using vfpu::Binary;
    // The vectors, by what they hold between the steps of the loop.
    constexpr u32 scratch = 0u;
    constexpr u32 memory = 1u;
    constexpr u32 output = 2u;
    constexpr u32 input = 3u;                          // C000 C010 C020 C030
    constexpr u32 samples = 4u;
    constexpr u32 squares = 5u;
    constexpr u32 filtered = 6u;
    constexpr u32 feedback = 7u;                    // C100 C110 C120 C130
    constexpr u32 peaks = 8u;
    constexpr u32 sums = 9u;
    constexpr u32 gain = 10u;                                           // C200 C210 C220
    constexpr u32 later_scratch = 64u;
    constexpr u32 later_memory = 65u;
    constexpr u32 later_output = 66u;
    constexpr u32 later_samples = 68u;  // their second pair of lanes
    const auto load_pair = [&](u32 vector, u32 address) {
        vfpu::load_scalar(game.rt, game.ctx, lane_h01(vector, 0u), address);
        vfpu::load_scalar(game.rt, game.ctx, lane_h01(vector, 1u), address + 4u);
    };
    const auto copy = [&](u32 to, u32 from) { vfpu::unary(game.ctx, 0u, to, from, 4u); };
    const auto add_absolute_peak = [&](u32 to, u32 values, u32 against) {
        vfpu::prefix(game.ctx, 0u, 0xFE4u);  // the source reads as its absolute values
        vfpu::min_max(game.ctx, to, values, against, 4u, true);
    };

    const u32 before = meter->sample_count;
    vfpu::vector_init(game.ctx, sums, 4u, false);
    vfpu::load_quad(game.rt, game.ctx, input, meter);
    meter->sample_count = before + added;
    copy(scratch, sums);
    copy(memory, sums);
    load_pair(scratch, data);
    vfpu::load_scalar(game.rt, game.ctx, memory, meter + 0x34u);
    copy(output, sums);
    vfpu::unpack_ints(game.ctx, 3u, scratch, scratch, 2u);
    copy(feedback, memory);
    vfpu::load_scalar(game.rt, game.ctx, output, meter + 0x38u);
    vfpu::int_to_float(game.ctx, memory, scratch, 31u, 4u);
    copy(gain, output);
    load_pair(scratch, data + 8u);
    copy(output, memory);
    vfpu::unpack_ints(game.ctx, 3u, scratch, scratch, 2u);
    vfpu::binary(game.ctx, Binary::Add, output, memory, input, 2u);
    copy(peaks, sums);
    vfpu::scale(game.ctx, input, output, feedback, 2u);
    copy(memory, output);
    vfpu::int_to_float(game.ctx, samples, scratch, 31u, 4u);
    vfpu::binary(game.ctx, Binary::Add, later_memory, later_output, input, 2u);
    vfpu::scale(game.ctx, filtered, memory, gain, 4u);
    vfpu::scale(game.ctx, memory, later_memory, feedback, 2u);

    // Each step stores the four samples filtered before it and reads the four after the next.
    const s32 steps = (signed_of(added) >> 1) - 2;
    u32 next = data + 0x10u;
    for (s32 i = 0; i < steps; ++i, next += 8u) {
        load_pair(input, next);
        copy(scratch, samples);
        vfpu::float_to_int(game.ctx, 17u, output, filtered, 31u, 4u);
        vfpu::binary(game.ctx, Binary::Add, scratch, samples, memory, 2u);
        vfpu::binary(game.ctx, Binary::Mul, squares, filtered, filtered, 4u);
        vfpu::pack_ints(game.ctx, 3u, output, output, 4u);
        vfpu::scale(game.ctx, samples, scratch, feedback, 2u);
        copy(memory, scratch);
        vfpu::unpack_ints(game.ctx, 3u, input, input, 2u);
        vfpu::store_scalar(game.rt, game.ctx, lane_h01(output, 1u), next - 0xCu);
        add_absolute_peak(peaks, filtered, peaks);
        vfpu::binary(game.ctx, Binary::Add, later_memory, later_scratch, samples, 2u);
        vfpu::store_scalar(game.rt, game.ctx, lane_h01(output, 0u), next - 0x10u);
        vfpu::binary(game.ctx, Binary::Add, sums, sums, squares, 4u);
        vfpu::int_to_float(game.ctx, samples, input, 31u, 4u);
        vfpu::scale(game.ctx, filtered, memory, gain, 4u);
        vfpu::scale(game.ctx, memory, later_memory, feedback, 2u);
    }

    // The last eight samples, already read.
    const u32 last = next - 0x10u;
    copy(scratch, samples);
    vfpu::float_to_int(game.ctx, 17u, output, filtered, 31u, 4u);
    vfpu::binary(game.ctx, Binary::Add, scratch, samples, memory, 2u);
    vfpu::binary(game.ctx, Binary::Mul, input, filtered, filtered, 4u);
    vfpu::pack_ints(game.ctx, 3u, output, output, 4u);
    vfpu::scale(game.ctx, memory, scratch, feedback, 2u);
    copy(samples, scratch);
    vfpu::store_scalar(game.rt, game.ctx, lane_h01(output, 0u), last);
    vfpu::binary(game.ctx, Binary::Add, input, sums, input, 4u);
    vfpu::binary(game.ctx, Binary::Add, later_samples, later_scratch, memory, 2u);
    vfpu::store_scalar(game.rt, game.ctx, lane_h01(output, 1u), last + 4u);
    add_absolute_peak(squares, filtered, peaks);
    vfpu::scale(game.ctx, memory, samples, gain, 4u);
    vfpu::scale(game.ctx, samples, later_samples, feedback, 2u);
    vfpu::float_to_int(game.ctx, 17u, scratch, memory, 31u, 4u);
    vfpu::binary(game.ctx, Binary::Mul, output, memory, memory, 4u);
    add_absolute_peak(memory, memory, squares);
    vfpu::pack_ints(game.ctx, 3u, scratch, scratch, 4u);
    vfpu::binary(game.ctx, Binary::Add, input, input, output, 4u);
    vfpu::store_scalar(game.rt, game.ctx, lane_h01(scratch, 0u), last + 8u);
    vfpu::store_scalar(game.rt, game.ctx, lane_h01(scratch, 1u), last + 0xCu);

    vfpu::load_quad(game.rt, game.ctx, output, meter + 0x20u);
    vfpu::load_quad(game.rt, game.ctx, scratch, meter + 0x10u);
    const s32 total = signed_of(meter->sample_count);
    vfpu::binary(game.ctx, Binary::Add, input, input, output, 4u);
    vfpu::store_quad(game.rt, game.ctx, samples, meter);
    vfpu::min_max(game.ctx, memory, memory, scratch, 4u, true);
    const bool full = total >= 0x2274;
    vfpu::store_quad(game.rt, game.ctx, memory, meter + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, input, meter + 0x20u);
    if (full) return compute_rms_and_peak_flags(game, meter);
    return pair(0u, last + 4u);
}

} // namespace gt::game
