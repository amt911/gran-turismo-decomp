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
// offset, and detaches/retargets a tied ios through func_08C70238. Returns true when the stream is good and sets
// ios/state for the caller.
static bool open_sentry_211(Game &game, u32 sentry, u32 stream, u32 &ios, u32 &state) {
    u32 table = word(game, stream);
    put8(game, sentry, 0u);
    const u32 offset = word(game, table - 0xCu);
    put(game, sentry + 4u, stream);
    ios = stream + offset;
    const u32 tied = word(game, ios + 0x70u);
    if (tied != 0u && word(game, ios + 0x14u) == 0u) {
        func_08C70238(game, tied);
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

// func_0892063C(self): with K = the static float 0x08CF289C (set once to 0x3F860A92, about pi / 3, behind the guard
// 0x08CF2888) and o = func_089260EC(self->+8): a tail jump to func_089202A0(o; f12 = o's virtual slot 0x10, f13 = -K,
// f14 = -K when o's virtual slot 8 answers for 0x10, else K when it answers for 8, else 0; f15 = o's virtual slot 0x14).
GT_FUNCTION(0x0892063Cu, func_0892063C, Float, (Game &game, Ptr<Object_0892063C> self)) {
    constexpr u32 kGuard = &g_08CF2888;
    constexpr u32 kAngle = &g_08CF289C;
    GT_FRAME(0x20u);
    if (u8_at(game, kGuard) == 0u && (func_08B6441C(game, kGuard) & 0xFFFFFFFFu) != 0u) {
        put(game, kAngle, 0x3F860A92u);
        func_08B64494(game, kGuard);
    }
    const u32 object = func_089260EC(game, pointer_cast<Object_089260EC>(self->f8));
    float turn = 0.0f;
    if (call_virtual(game, object, 8u, {object, 8u}).v0 != 0u) turn = float_at(game, kAngle);
    if (call_virtual(game, object, 8u, {object, 0x10u}).v0 != 0u) turn = -float_at(game, kAngle);
    const float angle = float_at(game, kAngle);
    const float first = call_slot(game, object, 0x10u, {object}).f0;
    const float last = call_virtual(game, object, 0x14u, {object}).f0;
    frame.close();
    return func_089202A0(game, first, -angle, turn, last);
}

// Constructor of the stream sentry `sentry` over the stream `stream`; a stream that is not good gets bit 4 raised
// through func_08C54CFC.
GT_FUNCTION(0x08C70314u, func_08C70314, Word, (Game &game, u32 sentry, u32 stream)) {
    u32 ios = 0u;
    u32 state = 0u;
    {
        GT_FRAME(0x10u);
        if (open_sentry_211(game, sentry, stream, ios, state)) return 1u;
    }
    return func_08C54CFC(game, ios, state);
}

// Constructor of the stream sentry `sentry` over the stream `stream` (another copy of 0x08C70314).
GT_FUNCTION(0x08C703ACu, func_08C703AC, Word, (Game &game, u32 sentry, u32 stream)) {
    u32 ios = 0u;
    u32 state = 0u;
    {
        GT_FRAME(0x10u);
        if (open_sentry_211(game, sentry, stream, ios, state)) return 1u;
    }
    return func_08C54CFC(game, ios, state);
}

} // namespace gt::game
