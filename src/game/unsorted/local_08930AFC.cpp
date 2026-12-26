// Functions that share the helpers of this file.
#include "gt/functions/0893.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08930AFC / 0x0893124C (a0 = key, a1, a2): lookup(a0, a1, a2); null answers 0 (a0 = 0), else getter(v0) gives the
// pair (v0, v1) that goes to the tail call as a0 / a1 with a1 / a2 of this frame as a2 / a3.
u32 lookup_forward_tail(Game &game, u32 a0, u32 a1, u32 a2, u32 lookup, u32 getter, u32 tail) {
    u32 object;
    u32 high;
    {
        Frame frame(game, 0x10u);
        object = call_address(game, lookup, {a0, a1, a2}).v0;
        if (object == 0u) {
            low_word_before(game, 0u); return 0u;
        }
        const GuestResult pair = call_address(game, getter, {object});
        object = pair.v0;
        high = pair.v1;
        low_word_before(game, object); low_word_before(game, object);
        high_word_before(game, high);
    }
    return call_address(game, tail, {object, high, a1, a2}).v0;
}

// The lazy globals: the signed guard byte at `guard` (0x08B6441C reads it, 0x08B64494 re-arms it) and the 12-byte
// object at `object`, zeroed (+8, +4, then +0 in the call's delay slot) the first time. v0 = the object, always.
u32 lazy_global(Game &game, u32 guard, u32 object) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    kept_v1 = static_cast<u32>(s8_at(game, guard));
    if (kept_v1 == 0u) {
        const u32 ready = static_cast<u32>(func_08B6441C(game, guard));
        if (ready != 0u) {
            put(game, object + 8u, 0u);
            put(game, object + 4u, 0u);
            put(game, object + 0u, 0u);
            func_08B64494(game, guard);
        }
    }
    return object;
}

} // namespace

GT_FUNCTION(0x08930AFCu, func_08930AFC, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return lookup_forward_tail(game, a0, a1, a2, 0x08930918u, 0x08930170u, 0x08930A9Cu);
}

GT_FUNCTION(0x0893124Cu, func_0893124C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return lookup_forward_tail(game, a0, a1, a2, 0x08930918u, 0x08930170u, 0x089311ECu);
}

GT_FUNCTION(0x08B8E7A4u, func_08B8E7A4, Word, (Game &game)) {
    return lazy_global(game, 0x08D75138u, 0x08D75240u);
}

GT_FUNCTION(0x08B9B5B0u, func_08B9B5B0, Word, (Game &game)) {
    return lazy_global(game, 0x08D75798u, 0x08D757DCu);
}

GT_FUNCTION(0x08B9B7A4u, func_08B9B7A4, Word, (Game &game)) {
    return lazy_global(game, 0x08D757C8u, 0x08D757E8u);
}

GT_FUNCTION(0x08B9B808u, func_08B9B808, Word, (Game &game)) {
    return lazy_global(game, 0x08D75790u, 0x08D757F4u);
}

GT_FUNCTION(0x08B9B86Cu, func_08B9B86C, Word, (Game &game)) {
    return lazy_global(game, 0x08D75708u, 0x08D75800u);
}

GT_FUNCTION(0x08B9B8D0u, func_08B9B8D0, Word, (Game &game)) {
    return lazy_global(game, 0x08D75780u, 0x08D7580Cu);
}

GT_FUNCTION(0x08B9B934u, func_08B9B934, Word, (Game &game)) {
    return lazy_global(game, 0x08D75778u, 0x08D75818u);
}

GT_FUNCTION(0x08B9B998u, func_08B9B998, Word, (Game &game)) {
    return lazy_global(game, 0x08D75770u, 0x08D75824u);
}

GT_FUNCTION(0x08B9B9FCu, func_08B9B9FC, Word, (Game &game)) {
    return lazy_global(game, 0x08D75768u, 0x08D75830u);
}

GT_FUNCTION(0x08B9BA60u, func_08B9BA60, Word, (Game &game)) {
    return lazy_global(game, 0x08D757C0u, 0x08D7583Cu);
}

GT_FUNCTION(0x08B9BAC4u, func_08B9BAC4, Word, (Game &game)) {
    return lazy_global(game, 0x08D75788u, 0x08D75848u);
}

} // namespace gt::game
