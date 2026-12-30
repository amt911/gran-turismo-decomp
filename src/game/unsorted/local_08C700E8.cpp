// Functions that share the helpers of this file.
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Destructor of a stream sentry: flushes a unit-buffered stream and marks it bad when the flush fails.
u32 destroy_sentry(Game &game, u32 sentry) {
    GT_FRAME(0x10u);
    u32 stream = word(game, sentry + 4u);
    const u32 offset = word(game, word(game, stream) - 0xCu);
    const u32 unit_buffered = word(game, stream + offset + 0xCu) & 0x2000u;
    if (unit_buffered == 0u) return 0u;
    const u32 failed = has_uncaught_exception(game);
    if (failed != 0u) return failed;
    stream = word(game, sentry + 4u);
    u32 ios = stream + word(game, word(game, stream) - 0xCu);
    const u32 buffer = word(game, ios + 0x78u);
    if (buffer == 0u) return ios;
    const u32 flushed = call_virtual(game, buffer, 0x18u, {buffer}).v0;
    if (flushed != 0xFFFFFFFFu) return flushed;
    stream = word(game, sentry + 4u);
    ios = stream + word(game, word(game, stream) - 0xCu);
    const u32 state = word(game, ios + 0x14u) | 1u;
    frame.close();
    return Ios_clear(game, ios, state);
}

} // namespace

// Destructor of the stream sentry: flushes a unit-buffered stream and marks it bad when the flush fails.
GT_FUNCTION(0x08C700E8u, destroy_stream_sentry, Word, (Game &game, u32 sentry)) {
    return destroy_sentry(game, sentry);
}

// Destructor of the stream sentry (another copy of 0x08C700E8).
GT_FUNCTION(0x08C70190u, destroy_stream_sentry_2, Word, (Game &game, u32 sentry)) {
    return destroy_sentry(game, sentry);
}

} // namespace gt::game
