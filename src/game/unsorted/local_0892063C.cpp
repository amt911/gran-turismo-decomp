// Functions that share the helpers of this file.
#include "gt/globals/08CF2.hpp"
#include "gt/types/0892.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Opens the stream sentry `sentry` over `stream`: clears its flag, stores the stream, resolves the stream's ios
// offset, and detaches/retargets a tied ios through flush_stream. Returns true when the stream is good and sets
// ios/state for the caller.
static bool open_sentry_211(Game &game, u32 sentry, u32 stream, u32 &ios, u32 &state) {
    u32 table = word(game, stream);
    put8(game, sentry, 0u);
    const u32 offset = word(game, table - 0xCu);
    put(game, sentry + 4u, stream);
    ios = stream + offset;
    const u32 tied = word(game, ios + 0x70u);
    if (tied != 0u && word(game, ios + 0x14u) == 0u) {
        flush_stream(game, tied);
        table = word(game, stream);
    }
    ios = stream + word(game, table - 0xCu);
    const u32 current = word(game, ios + 0x14u);
    state = current | 4u;
    if (current != 0u) return false;
    put8(game, sentry, 1u);
    return true;
}

} // namespace

// Class_08CC5F80_get_pad_turn_value(self): with K = the static float 0x08CF289C (set once to 0x3F860A92, about pi / 3, behind the guard
// 0x08CF2888) and o = func_089260EC(self->+8): a tail jump to apply_dead_zone(o; f12 = o's virtual slot 0x10, f13 = -K,
// f14 = -K when o's virtual slot 8 answers for 0x10, else K when it answers for 8, else 0; f15 = o's virtual slot 0x14).
GT_FUNCTION(0x0892063Cu, Class_08CC5F80_get_pad_turn_value, Float, (Game &game, Ptr<Object_0892063C> self)) {
    constexpr u32 kGuard = &g_pad_turn_guard;
    constexpr u32 kAngle = &g_pad_turn_angle;
    GT_FRAME(0x20u);
    if (u8_at(game, kGuard) == 0u && (cxa_guard_acquire(game, kGuard) & 0xFFFFFFFFu) != 0u) {
        put(game, kAngle, 0x3F860A92u);
        cxa_guard_release(game, kGuard);
    }
    const u32 object = func_089260EC(game, pointer_cast<Object_089260EC>(self->f8));
    float turn = 0.0f;
    if (call_virtual(game, object, 8u, {object, 8u}).v0 != 0u) turn = float_at(game, kAngle);
    if (call_virtual(game, object, 8u, {object, 0x10u}).v0 != 0u) turn = -float_at(game, kAngle);
    const float angle = float_at(game, kAngle);
    const float first = call_slot(game, object, 0x10u, {object}).f0;
    const float last = call_virtual(game, object, 0x14u, {object}).f0;
    frame.close();
    return apply_dead_zone(game, first, -angle, turn, last);
}

// Constructor of the stream sentry `sentry` over the stream `stream`; a stream that is not good gets bit 4 raised
// through Ios_clear.
GT_FUNCTION(0x08C70314u, construct_stream_sentry, Word, (Game &game, u32 sentry, u32 stream)) {
    u32 ios = 0u;
    u32 state = 0u;
    {
        GT_FRAME(0x10u);
        if (open_sentry_211(game, sentry, stream, ios, state)) return 1u;
    }
    return Ios_clear(game, ios, state);
}

// Constructor of the stream sentry `sentry` over the stream `stream` (another copy of 0x08C70314).
GT_FUNCTION(0x08C703ACu, construct_stream_sentry_2, Word, (Game &game, u32 sentry, u32 stream)) {
    u32 ios = 0u;
    u32 state = 0u;
    {
        GT_FRAME(0x10u);
        if (open_sentry_211(game, sentry, stream, ios, state)) return 1u;
    }
    return Ios_clear(game, ios, state);
}

} // namespace gt::game
