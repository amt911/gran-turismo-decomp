// `stream >> value` of the C++ library (GCC 3.3, istream.tcc), for the values that the stream's facet for numbers reads: each one asks for another of its methods.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/stream_failure.hpp"

namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kFacet = 0x84u, kBuffer = 0x78u, kNothingYet = 0xFFFFFFFFu;

// Asks `method` for the value; `store` gets what went wrong and may add to it.
template <typename Places, typename Store>
u32 extract_number(Game &game, const Places &frame, u32 places, u32 copy, u32 stream, u32 method, u32 value, Store &&store) {
    const u32 sentry = frame.at(0u), errors = frame.at(4u), end = frame.at(places), begin = frame.at(places + 8u), first = frame.at(places - 8u);
    forward_locale_digit_step(game, sentry, stream, 0u);
    if (u8_at(game, sentry) == 0u) return stream;
    put(game, errors, 0u);
    catching(game, [&] {
        const u32 state = stream_state(game, stream);
        const u32 facet = word(game, state + kFacet);
        high_word_before(game, kNothingYet);
        if (facet == 0u) return void(throw_bad_cast(game));  // throws std::bad_cast
        const u32 buffer = word(game, state + kBuffer), methods = word(game, facet);
        put(game, begin, buffer);
        put(game, end + 4u, kNothingYet);
        put(game, begin + 4u, kNothingYet);
        put(game, end, 0u);
        const GuestResult reached = call_pointer(game, word(game, methods + method), {facet, begin, end, state, errors, value});
        put(game, first, reached.v0);
        put(game, first + 4u, reached.v1);
        put(game, copy, reached.v0);
        put(game, copy + 4u, reached.v1);
        store(errors);
    }, [&](u32 exception) { mark_stream(game, stream, exception); });
    const u32 wrong = word(game, errors);
    if (wrong != 0u) {
        const u32 state = stream_state(game, stream);
        Ios_clear(game, state, word(game, state + 0x14u) | wrong);
    }
    return stream;
}

u32 extract_number(Game &game, u32 stream, u32 method, u32 value) {
    GT_FRAME(0x40u);
    return extract_number(game, frame, 0x10u, frame.at(0x20u), stream, method, value, [](u32) {});
}

} // namespace

GT_FUNCTION(0x08C576B4u, read_pointer_from_stream, Word, (Game &game, u32 stream, u32 value)) { return extract_number(game, stream, 0x30u, value); }
GT_FUNCTION(0x08C577F0u, read_long_double_from_stream, Word, (Game &game, u32 stream, u32 value)) { return extract_number(game, stream, 0x2Cu, value); }
GT_FUNCTION(0x08C5792Cu, read_double_from_stream, Word, (Game &game, u32 stream, u32 value)) { return extract_number(game, stream, 0x28u, value); }
GT_FUNCTION(0x08C57A68u, read_float_from_stream, Word, (Game &game, u32 stream, u32 value)) { return extract_number(game, stream, 0x24u, value); }
GT_FUNCTION(0x08C57BA4u, read_unsigned_int64_from_stream, Word, (Game &game, u32 stream, u32 value)) { return extract_number(game, stream, 0x20u, value); }
GT_FUNCTION(0x08C57CE0u, read_int64_from_stream, Word, (Game &game, u32 stream, u32 value)) { return extract_number(game, stream, 0x1Cu, value); }
GT_FUNCTION(0x08C57E1Cu, read_unsigned_long_from_stream, Word, (Game &game, u32 stream, u32 value)) { return extract_number(game, stream, 0x18u, value); }
GT_FUNCTION(0x08C57F58u, read_long_from_stream, Word, (Game &game, u32 stream, u32 value)) { return extract_number(game, stream, 0x0Cu, value); }
GT_FUNCTION(0x08C58094u, read_unsigned_int_from_stream, Word, (Game &game, u32 stream, u32 value)) { return extract_number(game, stream, 0x14u, value); }
GT_FUNCTION(0x08C58314u, read_unsigned_short_from_stream, Word, (Game &game, u32 stream, u32 value)) { return extract_number(game, stream, 0x10u, value); }
GT_FUNCTION(0x08C585C4u, read_bool_from_stream, Word, (Game &game, u32 stream, u32 value)) { return extract_number(game, stream, 0x08u, value); }

// An int and a short are read as a long, and given only when it was one.
template <typename Give>
u32 extract_narrow(Game &game, u32 stream, Give &&give) {
    GT_FRAME(0x50u);
    const u32 whole = frame.at(8u);
    return extract_number(game, frame, 0x14u, frame.at(0x30u), stream, 0x0Cu, whole, [&](u32 errors) {
        const u32 wrong = word(game, errors);
        if ((wrong & kStreamFailed) != 0u || !give(s32_at(game, whole))) put(game, errors, wrong | kStreamFailed);
    });
}

GT_FUNCTION(0x08C581D0u, read_int_from_stream, Word, (Game &game, u32 stream, u32 value)) {
    return extract_narrow(game, stream, [&](s32 whole) {
        put(game, value, static_cast<u32>(whole));
        return true;
    });
}
GT_FUNCTION(0x08C58450u, read_short_from_stream, Word, (Game &game, u32 stream, u32 value)) {
    return extract_narrow(game, stream, [&](s32 whole) {
        if (whole < -0x8000 || whole > 0x7FFF) return false;
        put16(game, value, static_cast<u32>(whole));
        return true;
    });
}

} // namespace gt::game
