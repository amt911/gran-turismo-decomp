// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The halfword search of find_halfword_3 / find_halfword_2 (the original unrolls by four and finishes with the 3/2/1-element tail): the pointer to the first halfword in [first, first + 2 * ((last - first) >> 1)) whose sign-extended value equals the word at *value_ref, or last; an odd byte distance leaves the odd byte unread.
u32 find_halfword(Game &game, u32 first, u32 last, u32 value_ref) {
    const s32 halves = signed_of(last - first) >> 1;
    if (halves > 0) {
        const u32 value = word(game, value_ref);
        for (s32 i = 0; i < halves; ++i) {
            const u32 address = first + 2u * static_cast<u32>(i);
            if (static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, address)))) == value) {
                return address;
            }
        }
    }
    return last;
}

} // namespace

// find_halfword_2(first = a0, last = a1, value_ref = value_ref): the same search as find_halfword_3 (a second instance of the template).
GT_FUNCTION(0x08BB890Cu, find_halfword_2, Word, (Game &game, Ptr<u16> first, Ptr<u16> last, u32 value_ref)) {
    return find_halfword(game, first, last, value_ref);
}

// find_halfword_3(first = a0, last = a1, value_ref = value_ref): find_halfword.
GT_FUNCTION(0x08C46E38u, find_halfword_3, Word, (Game &game, Ptr<u16> first, Ptr<Object_08C46E38_1> last, u32 value_ref)) {
    return find_halfword(game, first, last, value_ref);
}

} // namespace gt::game
