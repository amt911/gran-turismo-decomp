// Functions that share the helpers of this file.
#include "gt/types/0884.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Looks up the object for `source`, converts it, formats the string at +0x20 of the result and stores the text in the holder `out`.
GT_FUNCTION(0x0884308Cu, func_0884308C, Void, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 holder_local = frame.at(0xCu);
    const u32 record = frame.at(4u);
    const u32 text = frame.at(8u);
    func_088418B4(game, holder_local, source);
    const Ptr<Object_0881B068> holder = word(game, holder_local);
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 converted = func_0884177C(game, holder);
    gt_core_holder_destroy(game, holder_local);
    const Ptr<Object_0884308C_value> value = func_0888EB9C(game, converted);
    func_08B85EB8(game, record, address_of(value->f20), frame.at(1u));
    func_08A6D2D4(game, text, record);
    if (out != text) gt_core_holder_reset(game, out, word(game, text));
    gt_core_holder_destroy(game, text);
    const u32 characters = word(game, record);
    const u32 block = characters - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, block);
}

// Finds the node with the signed key at `key` in the tree of `self` (root at +8, leftmost at +0xC), creating it when absent.
// Returns the node, and in the high word the frame word whose low byte says whether it was created.
GT_FUNCTION(0x08B94DF8u, func_08B94DF8, DoubleWord, (Game &game, Ptr<Object_08B93AB0> self, Ptr<s32> key)) {
    Frame frame(game, 0x30u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(self->f4.f4.f0);
    Ptr<Object_08B5F174> parent = address_of(self->f4);
    bool goes_left = true;
    if (node != 0u) {
        const s32 key_value = *key;
        for (;;) {
            goes_left = key_value < signed_of(node->f10.f0);
            const Ptr<Object_08B5F174> child = goes_left ? Ptr<Object_08B5F174>(node->f8.f0) : Ptr<Object_08B5F174>(node->fC.f0);
            parent = node;
            if (child == 0u) break;
            node = child;
        }
    }
    Ptr<Object_08B5F174> candidate = node;
    bool create = false;
    if (goes_left) {
        if (parent == self->f4.f8.f0) {
            create = true;
        } else {
            candidate = func_08B5F174(game, parent);
        }
    }
    if (!create) create = signed_of(candidate->f10.f0) < *key;
    Ptr<Object_08B5F174> answer = candidate;
    u32 created = 0u;
    if (create) {
        answer = func_08B94D30(game, self, 0u, parent, pointer_cast<Object_08B94D30_3>(key));
        created = 1u;
    }
    put8(game, frame.at(4u), created);
    return pair(answer, word(game, frame.at(4u)));
}

} // namespace gt::game
