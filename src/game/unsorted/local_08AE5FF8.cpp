// Functions that share the helpers of this file.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

// Runs a track's events until its time runs out: reads each delta, dispatches the event and advances the clock.
GT_FUNCTION(0x08AE5FF8u, process_track_events, Word, (Game &game, u32 player, Ptr<Object_08AE3678> track, s32 step, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    const auto read_delta = [&]() {
        u32 total = 0u;
        u32 byte;
        do {
            byte = call_pointer(game, track->handler, {track, track, static_cast<u32>(step), fourth, fifth, sixth, seventh, eighth}).v0;
            total = (total << 7u) | (byte & 0x7Fu);
        } while ((byte & 0x80u) != 0u);
        return static_cast<s32>(total);
    };
    const auto add_delta = [&](s32 delta) {
        const float scaled = hot::psp_mul(static_cast<float>(delta), track->time_scale);
        const u32 clock = track->clock;
        track->clock = clock + static_cast<u32>(trunc_w_s(scaled));
    };
    if (track->start_position == track->current_position) {
        const s32 delta = read_delta();
        if (delta > 0) add_delta(delta);
    }
    s32 events = 0;
    for (;;) {
        const u32 stopped = track->stop_flag;
        if (static_cast<s8>(stopped) != 0) break;
        if (static_cast<s32>(track->clock) > 0) break;
        if (static_cast<s32>(call_pointer(game, track->f38, {track}).v0) <= 0) break;
        if (events >= 0x4000) break;
        if ((result = process_next_stream_event(game, player, track, 1u)) == 0u) return result;
        if (track->stop_flag == 0u) {
            const s32 delta = read_delta();
            if (delta > 0) add_delta(delta);
        }
        ++events;
    }
    if (events >= 0x4000) {
        if ((g_log_flags->flags & 1u) == 0u) {
            track->stop_flag = 1u;
            return 1u;
        }
        log_formatted_message(game, g_logger->log_handle, text_08C9145C, 0x9D4u, text_08C916D8);
        low_word_before(game, 1u);
        track->stop_flag = 1u;
        return 1u;
    }
    if (static_cast<s32>(call_pointer(game, track->f38, {track}).v0) <= 0) {
        track->stop_flag = 1u;
        return 1u;
    }
    const u32 next_clock = track->clock - static_cast<u32>(step);
    track->clock = next_clock;
    return next_clock;
}

} // namespace gt::game
