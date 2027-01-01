// Functions that share the helpers of this file.
#include "gt/game/stream_failure.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

using PairFinisher = void (*)(Game &game, u32 text, u32 out, u32 state);

// Extracts a range of a stream into a temporary string and lets `finisher` convert that text into `out`.
// `begin` and `end` point to two-word positions; returns the position the extraction reached.
static u64 build_pair(Game &game, u32 object, u32 begin, u32 end, u32 stream, u32 state, u32 out, PairFinisher finisher) {
    constexpr u32 kEmptyString = &g_empty_string_rep;
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08C684A4_2, local_14, 0x14u);
    const u32 end_low = word(game, end);
    const u32 begin_high = word(game, begin + 4u);
    const u32 begin_low = word(game, begin);
    const u32 end_high = word(game, end + 4u);
    put(game, frame.at(0x20u), begin_high);
    local_14.end_char = end_high;
    put(game, frame.at(0x1Cu), begin_low);
    local_14.end_buffer = end_low;
    put(game, frame.at(8u), kEmptyString + 0xCu);
    const OnException leave([&] { structured::leave_characters(game, frame.at(8u)); });
    reserve_string_capacity_2(game, frame.at(8u), 0x20u);
    const u64 reached = extract_float(game, object, frame.at(0x1Cu), &local_14, stream, state, frame.at(8u));
    put(game, frame.at(0x1Cu), static_cast<u32>(reached));
    put(game, frame.at(0x20u), static_cast<u32>(reached >> 32));
    put(game, frame.at(0x30u), static_cast<u32>(reached));
    put(game, frame.at(0x34u), static_cast<u32>(reached >> 32));
    const u32 text = word(game, frame.at(8u));
    local_4 = get_or_init_global_word(game);
    finisher(game, text, out, state);
    const u32 current = word(game, frame.at(8u));
    const u32 result_low = word(game, frame.at(0x1Cu));
    const u32 result_high = word(game, frame.at(0x20u));
    const u32 header = current - 0xCu;
    put(game, frame.at(0xCu), result_low);
    put(game, frame.at(0x10u), result_high);
    if (header != kEmptyString) {
        if (static_cast<s32>(exchange_and_add(game, current - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, header);
    }
    const u32 low = word(game, frame.at(0xCu));
    const u32 high = word(game, frame.at(0x10u));
    return pair(low, high);
}

} // namespace

// Extracts the text between `begin` and `end` and converts it into `out` with parse_double_c_locale.
GT_FUNCTION(0x08C696CCu, NumGet_do_get_double, DoubleWord, (Game &game, Ptr<Object_08C59B3C> object, u32 begin, u32 end, Ptr<Object_08C684A4_3> stream, u32 state, u32 out)) {
    return build_pair(game, object, begin, end, stream, state, out, with_words<parse_double_c_locale>);
}

// Extracts the text between `begin` and `end` and converts it into `out` with scan_long_double_c_locale.
GT_FUNCTION(0x08C69864u, NumGet_do_get_long_double, DoubleWord, (Game &game, Ptr<Object_08C59B3C> object, u32 begin, u32 end, Ptr<Object_08C684A4_3> stream, u32 state, u32 out)) {
    return build_pair(game, object, begin, end, stream, state, out, with_words<scan_long_double_c_locale>);
}

} // namespace gt::game
