// Functions that share the helpers of this file.
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Lower bound of the key (key_ref points at the string pointer) in the tree at header + 8; a node has its children at +8 / +0xC
// and its key string at +0x10, with the length 0xC before the text. Gives the node with an equal key, else the sentinel (header + 4).
GT_FUNCTION(0x08C1B84Cu, find_by_string_key_2, Word, (Game &game, Ptr<Object_08C1B84C> header, Ptr<Object_08A40F7C_1> key_ref)) {
    const Ptr<Object_08C1B84C_result> sentinel = address_of(header->sentinel);
    Frame frame(game, 0x30u);
    const auto compare = [&game, &frame](Ptr<Object_08838DA8_1> left, Ptr<Object_08838DA8_1> right, u32 left_slot) {
        const u32 left_length = word(game, left - 0xCu);
        const u32 right_length = word(game, right - 0xCu);
        // The original picks the shorter length through these two stack words.
        put(game, frame.at(left_slot), left_length);
        put(game, frame.at(left_slot ^ 4u), right_length);
        const u32 result = gt_libc_memcmp(game, left, right, left_length < right_length ? left_length : right_length);
        return static_cast<s32>(result != 0u ? result : left_length - right_length);
    };
    Ptr<Object_08C1B84C_result> best = sentinel;
    Ptr<Object_08C1B84C_result> node = header->sentinel.f4;
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = key_ref->f0;
        while (node != 0u) {
            if (compare(node->key, key, 4u) < 0) {
                node = node->fC;
            } else {
                best = node;
                node = node->f8;
            }
        }
        if (best != sentinel && compare(key_ref->f0, best->key, 0u) < 0) best = sentinel;
    }
    return best;
}

} // namespace gt::game
