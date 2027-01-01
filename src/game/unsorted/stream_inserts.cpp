// `stream << value` of the C++ library (GCC 3.3, ostream.tcc), for the values that the stream's facet for numbers writes: each one asks for another of its methods.
#include "gt/types/08C5.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"

namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kFlushesAlways = 0x2000u, kNothing = 0xFFFFFFFFu;

// The end of the sentry at `sentry`: a stream that keeps nothing back writes now, unless an exception is on its way. What it calls may change the stream.
void close_sentry(Game &game, u32 sentry) {
    const auto state = [&] { return stream_state(game, word(game, sentry + 4u)); };
    if ((Ptr<Object_08C71D00_head_v2>(state())->fC & kFlushesAlways) == 0u || has_uncaught_exception(game) != 0u) return;
    const u32 buffer = Ptr<Object_08C71D00_head_v2>(state())->f78;
    if (buffer == 0u || call_virtual(game, buffer, 0x18u, {buffer}).v0 != kNothing) return;
    const Ptr<Object_08C71D00_state_object> failed = state();
    Ios_clear(game, pointer_cast<Object_08C54CFC>(failed), failed->f14 | kStreamIsBad);
}

// `low` and `high`: the value, in one word or in two.
u32 insert_number(Game &game, u32 stream, u32 method, std::initializer_list<u32> value) {
    GT_FRAME(0x50u);
    const u32 result = frame.at(0u), place = frame.at(8u), sentry = frame.at(0x10u), copy = frame.at(0x20u);
    construct_stream_sentry(game, sentry, stream);
    const OnException leave([&] { close_sentry(game, sentry); });
    if (u8_at(game, sentry) != 0u) {
        catching(game, [&] {
            const Ptr<Object_08C71D00_ios> state = stream_state(game, stream);
            const u32 facet = state->facet;
            if (facet == 0u) return void(throw_bad_cast(game));  // throws std::bad_cast
            const u32 buffer = state->position;
            if (state->f75 == 0u) {
                state->fill_char = func_08C5477C(game, state, ' ');
                state->f75 = 1u;
            }
            const u32 fill = static_cast<u32>(static_cast<s32>(state->fill_char));
            put8(game, place + 4u, buffer == 0u ? 1u : 0u);
            put(game, place, buffer);
            const u32 low = *value.begin();
            const GuestResult written = value.size() == 1u ? call_virtual(game, facet, method, {facet, place, state, fill, low})
                                                           : call_virtual(game, facet, method, {facet, place, state, fill, low, *(value.begin() + 1)});
            put(game, copy + 4u, written.v1);
            put(game, result, written.v0);
            put(game, copy, written.v0);
            put8(game, result + 4u, written.v1);
            if ((written.v1 & 0xFFu) == 0u) return;
            const Ptr<Object_08C71D00_state_object> failed = stream_state(game, stream);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(failed), failed->f14 | kStreamIsBad);
        }, [&](u32 exception) { mark_stream(game, stream, exception); });
    }
    close_sentry(game, sentry);
    return stream;
}

} // namespace

GT_FUNCTION(0x08C70D64u, write_unsigned_long_to_stream, Word, (Game &game, u32 stream, u32 value)) { return insert_number(game, stream, 0x10u, {value}); }
GT_FUNCTION(0x08C71544u, write_unsigned_int64_to_stream, Word, (Game &game, u32 stream, u32, u32 low, u32 high)) { return insert_number(game, stream, 0x18u, {low, high}); }
GT_FUNCTION(0x08C717C8u, write_double_to_stream, Word, (Game &game, u32 stream, u32, u32 low, u32 high)) { return insert_number(game, stream, 0x1Cu, {low, high}); }
GT_FUNCTION(0x08C71A7Cu, write_long_double_to_stream, Word, (Game &game, u32 stream, u32, u32 low, u32 high)) { return insert_number(game, stream, 0x20u, {low, high}); }
GT_FUNCTION(0x08C71D00u, write_pointer_to_stream, Word, (Game &game, u32 stream, u32 value)) { return insert_number(game, stream, 0x24u, {value}); }

} // namespace gt::game
