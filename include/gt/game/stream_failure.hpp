// What the C++ library's streams do when something throws inside them (GCC 3.3): the stream is marked as bad, and the exception goes on only when the stream's
// owner asked for that. Nearly every function that catches in the library is one of these.
#pragma once

#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"

namespace gt::game::structured {

constexpr u32 kStreamIsBad = 1u, kStreamFailed = 4u;

// The part that all streams have, which is where the methods say.
inline u32 stream_state(Game &game, u32 stream) { return stream + word(game, word(game, stream) - 0xCu); }

// The handler: `catching(game, body, [&](u32 exception) { mark_stream(game, stream, exception); })`.
inline void mark_stream(Game &game, u32 stream, u32 exception, u32 bits = kStreamIsBad) {
    begin_catch(game, exception);
    const OnException end([&] { end_catch(game); });
    const u32 state = stream_state(game, stream);
    const u32 throws_for = word(game, state + 0x10u);
    put(game, state + 0x14u, word(game, state + 0x14u) | bits);
    if ((throws_for & bits) != 0u) throw_again(game);
    end_catch(game);
}

// `catch (...) {}`.
template <typename Body>
void lose_exceptions(Game &game, Body &&body) {
    catching(game, std::forward<Body>(body), [&](u32 exception) {
        begin_catch(game, exception);
        end_catch(game);
    });
}

// An object of the library that was not finished: what `delete` does with it, through the second of its methods.
inline void delete_unfinished(Game &game, u32 object) {
    if (object != 0u) call_virtual(game, object, 4u, {object});
}

// The characters that the string at `text` shares with others (GCC 3.3: their count is 4 bytes before them): one owner less, and nobody gives back the empty ones.
inline void leave_characters(Game &game, u32 text) {
    const u32 characters = word(game, text);
    if (characters - 0xCu != &g_empty_string_rep && signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, characters - 0xCu);
}

} // namespace gt::game::structured
