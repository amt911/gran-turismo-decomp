// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08930AFC / 0x0893124C (key = key, a1, a2): lookup(key, a1, a2); null answers 0 (key = 0), else getter(v0) gives the
// pair (v0, v1) that goes to the tail call as key / a1 with a1 / a2 of this frame as a2 / a3.
u32 lookup_forward_tail(Game &game, u32 key, u32 a1, u32 a2, u32 lookup, u32 getter, u32 tail) {
    u32 object;
    u32 high;
    {
        GT_FRAME(0x10u);
        object = call_address(game, lookup, {key, a1, a2}).v0;
        if (object == 0u) {
            low_word_before(game, 0u); return 0u;
        }
        const GuestResult pair = call_address(game, getter, {object});
        object = pair.v0;
        high = pair.v1;
        low_word_before(game, object);
        high_word_before(game, high);
    }
    return call_address(game, tail, {object, high, a1, a2}).v0;
}

// The lazy globals: the signed guard byte at `guard` (0x08B6441C reads it, 0x08B64494 re-arms it) and the 12-byte
// object at `object`, zeroed (+8, +4, then +0 in the call's delay slot) the first time. v0 = the object, always.
u32 lazy_global(Game &game, u32 guard, u32 object) {
    u32 guard_value = 0u;
    GT_FRAME(0x10u);
    guard_value = static_cast<u32>(s8_at(game, guard));
    if (guard_value == 0u) {
        const u32 ready = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (ready != 0u) {
            put(game, object + 8u, 0u);
            put(game, object + 4u, 0u);
            put(game, object + 0u, 0u);
            cxa_guard_release(game, guard);
        }
    }
    return object;
}

} // namespace

GT_FUNCTION(0x08930AFCu, func_08930AFC, Word, (Game &game, u32 first, u32 second, u32 third)) {
    return lookup_forward_tail(game, first, second, third, 0x08930918u, 0x08930170u, 0x08930A9Cu);
}

GT_FUNCTION(0x0893124Cu, func_0893124C, Word, (Game &game, u32 first, u32 second, u32 third)) {
    return lookup_forward_tail(game, first, second, third, 0x08930918u, 0x08930170u, 0x089311ECu);
}

GT_FUNCTION(0x08B8E7A4u, func_08B8E7A4, Word, (Game &game)) {
    return lazy_global(game, &g_08D75138, &g_08D75240);
}

GT_FUNCTION(0x08B9B5B0u, func_08B9B5B0, Word, (Game &game)) {
    return lazy_global(game, &g_08D75798, &g_08D757DC);
}

GT_FUNCTION(0x08B9B7A4u, func_08B9B7A4, Word, (Game &game)) {
    return lazy_global(game, &g_08D757C8, &g_08D757E8);
}

GT_FUNCTION(0x08B9B808u, func_08B9B808, Word, (Game &game)) {
    return lazy_global(game, &g_08D75790, &g_08D757F4);
}

GT_FUNCTION(0x08B9B86Cu, func_08B9B86C, Word, (Game &game)) {
    return lazy_global(game, &g_08D75708, &g_08D75800);
}

GT_FUNCTION(0x08B9B8D0u, func_08B9B8D0, Word, (Game &game)) {
    return lazy_global(game, &g_08D75780, &g_08D7580C);
}

GT_FUNCTION(0x08B9B934u, func_08B9B934, Word, (Game &game)) {
    return lazy_global(game, &g_08D75778, &g_08D75818);
}

GT_FUNCTION(0x08B9B998u, func_08B9B998, Word, (Game &game)) {
    return lazy_global(game, &g_08D75770, &g_08D75824);
}

GT_FUNCTION(0x08B9B9FCu, func_08B9B9FC, Word, (Game &game)) {
    return lazy_global(game, &g_08D75768, &g_08D75830);
}

GT_FUNCTION(0x08B9BA60u, func_08B9BA60, Word, (Game &game)) {
    return lazy_global(game, &g_08D757C0, &g_08D7583C);
}

GT_FUNCTION(0x08B9BAC4u, func_08B9BAC4, Word, (Game &game)) {
    return lazy_global(game, &g_08D75788, &g_08D75848);
}

} // namespace gt::game
