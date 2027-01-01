// Structured rewrites of functions from 08AF54BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D47.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF54BC {

using namespace gt::game::structured;

namespace {

// Copies the 15 words at `from` to `to`: three blocks of four words, then the last three.
static void copy_fifteen_words_r354(Runtime &rt, u32 to, u32 from) {
    for (u32 block = 0u; block != 3u; ++block, to += 0x10u, from += 0x10u) {
        const u32 first = word(rt, from);
        const u32 second = word(rt, from + 4u);
        const u32 third = word(rt, from + 8u);
        const u32 fourth = word(rt, from + 0xCu);
        put(rt, to, first);
        put(rt, to + 4u, second);
        put(rt, to + 8u, third);
        put(rt, to + 0xCu, fourth);
    }
    const u32 last = word(rt, from + 8u);
    const u32 head = word(rt, from);
    const u32 middle = word(rt, from + 4u);
    put(rt, to + 8u, last);
    put(rt, to, head);
    put(rt, to + 4u, middle);
}

} // namespace

} // namespace st_08AF54BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AF54BC;

// If the handler at 0x08D47348 is set, stores the word at 0x08D47344 at self+0x1C and tail-calls the handler with self.
// v0 is 0x08D40000 (the address half) on both paths.
GT_FUNCTION(0x08B09538u, invoke_global_handler, Word, (Game &game, Ptr<Object_08B09538> self)) {
    const u32 handler = g_08D47348;
    if (handler == 0u) return 0x08D40000u;
    self->global_handler = g_08D47344;
    return call_address(game, g_08D47348, {self}).v0;
}

// (self): when the callback at +0x48 is set, clears it and calls it with (word at +0x4C, self); then, when the
// function pointer at +0x30 is set, clears it and tail-calls it with (word at +0x34, self).
GT_FUNCTION(0x08B0DEB0u, fire_and_clear_callbacks, Word, (Game &game, Ptr<Object_08AC0248_1> self)) {
    u32 result = 0u;
    u32 target;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 callback = word(game, self + 0x48u);
        put(game, self + 0x48u, 0u);
        if (callback != 0u) {
            result = call_pointer(game, callback, {word(game, self + 0x4Cu), self}).v0;
        } else {
            result = callback;
        }
        target = self->lock.node.f0;
        self->lock.node.f0 = 0u;
    }
    low_word_before(game, result);
    if (target != 0u) return call_address(game, target, {self->lock.node.f4, self}).v0;
    return result;
}

// (out, key, config, pair, t0 = a 2-word value, t1 = mode byte): stores the pair at t0 in a 2-word option block on the frame,
// calls 0x08B0F264 with (frame + 0x10, key, config, pair, option block, t1 & 0xFF), copies the 15 words at frame + 0x10 to `out`
// and returns `out`.
GT_FUNCTION(0x08B0F3A4u, request_file_with_pair_option, Word, (Game &game, u32 out, u32 key, Ptr<Object_08AC04B4_4> config, u32 pair, Ptr<Object_08B0F3A4_4> source, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08B0F264_4, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    const u32 high = source->high;
    const u32 low = source->low;
    local_0.second_end = high;
    local_0.second_start = low;
    local_0.first_start = 0u;
    local_0.first_end = 0u;
    run_configured_file_request(game, frame.at(0x10u), key, config, pair, &local_0, mode);
    copy_fifteen_words_r354(game, out, frame.at(0x10u));
    return out;
}

// (out, key, config, a3, t0, t1 = mode byte): stores the pair (a3, t0) on the frame, calls 0x08B0F920 with (frame + 0x10, key, config,
// frame, t1 & 0xFF), copies the 15 words at frame + 0x10 to `out` and returns `out`.
GT_FUNCTION(0x08B0F9C0u, request_file_with_config_pair, Word, (Game &game, u32 out, u32 key, Ptr<Object_08AC04B4_4> config, u32 a3, u32 a4, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x60u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    put(game, frame.at(0u), a3);
    put(game, frame.at(4u), a4);
    request_file_with_empty_ranges(game, frame.at(0x10u), key, config, frame.at(0u), mode);
    copy_fifteen_words_r354(game, out, frame.at(0x10u));
    return out;
}

// (out, key, config, mode_word = mode byte): as 0x08B0F9C0 with the pair (0, 0) on the frame.
GT_FUNCTION(0x08B0FA54u, request_file_with_zero_pair, Word, (Game &game, u32 out, u32 key, Ptr<Object_08AC04B4_4> config, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x60u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    request_file_with_empty_ranges(game, frame.at(0x10u), key, config, frame.at(0u), mode);
    copy_fifteen_words_r354(game, out, frame.at(0x10u));
    return out;
}

} // namespace gt::game

