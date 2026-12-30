// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// A range of counted references (two instances; a0 = first, a1 = end, records of 8 bytes): each record's object at
// +4 is skipped when null; its counters at +4 and +8 are decremented and a counter that reaches zero calls the
// object's virtual +8 (first) or +0xC (second) with the object. The original's ll/sc pairs leave 1 in v0, which
// this models (a plain read-modify-write otherwise: one guest thread runs here).
void release_reference_range(Game &game, u32 begin, u32 end, u32 a2) {
    GT_FRAME(0x20u);
    for (u32 at = begin; at != end; at += 8u) {
        const u32 object = word(game, at + 4u);
        if (object == 0u) continue;
        const u32 first = word(game, object + 4u);
        put(game, object + 4u, first - 1u);
        if (first != 1u) continue;
        call_pointer(game, word(game, word(game, object) + 8u), {object, end, a2});
        const u32 second = word(game, object + 8u);
        put(game, object + 8u, second - 1u);
        if (second != 1u) continue;
        call_pointer(game, word(game, word(game, object) + 0xCu), {object});
    }
}

} // namespace

GT_FUNCTION(0x08B8ECACu, release_reference_range_2, Void, (Game &game, u32 begin, u32 end, u32 a2)) {
    release_reference_range(game, begin, end, a2);
}

GT_FUNCTION(0x08BA8FB0u, release_erased_shared_pointers, Void, (Game &game, Ptr<Object_08BA8FB0> begin, Ptr<Object_08BA8D90_1> end, u32 a2)) {
    release_reference_range(game, begin, end, a2);
}

} // namespace gt::game
