// What the C++ library's streams do when something throws inside them (GCC 3.3): the stream is marked as bad, and the exception goes on only when the stream's
// owner asked for that. Nearly every function that catches in the library is one of these.
#pragma once

#include "gt/functions/08B6.hpp"
#include "gt/game/structured.hpp"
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

} // namespace gt::game::structured
