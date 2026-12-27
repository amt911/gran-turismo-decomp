// Functions that share the helpers of this file.
#include "gt/types/0883.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Updates the fade of an effect and answers whether it has finished.
GT_FUNCTION(0x08835218u, func_08835218, Word, (Game &game, Ptr<Object_088350E4> effect)) {
    Frame frame(game, 0x20u);
    if ((effect->f60 & 0x40000u) == 0u) return 1u;
    const Ptr<Object_0881B068> source = effect->f7C.f0[0u];
    if (source == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885F068> channel = func_088294D0(game, source);
    const u32 mode = u8_at(game, effect + 0x81u);
    const float time = float_of(effect->f7C.f8);
    func_0885F068(game, channel, mode, time);
    const float progress = func_0885F07C(game, channel);
    const Ptr<Object_08808D54> target = effect->f78;
    const float remaining = 1.0f - progress;
    if (target != 0u) func_08967538(game, target, remaining);
    if (u8_at(game, effect + 0x80u) != 0u) return 0u;
    if (u8_at(game, effect + 0x81u) != 0u) return remaining <= 0.0f ? 1u : 0u;
    return 1.0f <= remaining ? 1u : 0u;
}

// Binary search for the string `key` in the table at word(object + 4) (8-byte elements, values at +0x14, count at +4),
// narrowed by 0x08938088 with (object, key, middle, length of key). Returns the found element's value, else -1.
GT_FUNCTION(0x08938188u, func_08938188, Word, (Game &game, Ptr<Object_08937DE8> object, Ptr<Object_08838DA8_1> key)) {
    Frame frame(game, 0x30u);
    const u32 length = gt_libc_strlen(game, pointer_cast<u8>(key));
    const Ptr<Object_08937E20_member> table = object->f4;
    const u32 count = table->f4;
    if (static_cast<s32>(count) <= 0) return 0xFFFFFFFFu;
    u32 high = count;
    u32 low = 0xFFFFFFFFu;
    do {
        const u32 middle = static_cast<u32>(static_cast<s32>(low + high) >> 1);
        const u32 answer = func_08938088(game, object, key, middle, length);
        if (answer == 0u) {
            if (static_cast<s32>(middle) < 0 || static_cast<s32>(middle) >= static_cast<s32>(count)) break;
            return table->f10[middle].f4;
        }
        if (static_cast<s32>(answer) <= 0) {
            high = middle;
        } else {
            low = middle;
        }
    } while (high != low + 1u);
    return 0xFFFFFFFFu;
}

// Finds or inserts the unsigned key at `key` in the tree (root at +8, end node at +0xC). The low word is the node; the high word
// is the stack word whose first byte is 1 when a node was created.
GT_FUNCTION(0x08C2BC8Cu, func_08C2BC8C, DoubleWord, (Game &game, Ptr<Object_08C2B064> tree, Ptr<Object_08C2BB8C_3> key)) {
    Frame frame(game, 0x30u);
    const auto finish = [&](u32 node, u32 created) {
        put8(game, frame.at(4u), created);
        return pair(node, word(game, frame.at(4u)));
    };
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(tree->f4.f4.f0);
    Ptr<Object_08B5F174> parent = address_of(tree->f4);
    bool goes_left = false;
    if (node != 0u) {
        const u32 key_value = key->f0.f0[0u];
        for (;;) {
            goes_left = key_value < node->f10.f0;
            const Ptr<Object_08B5F174> child = goes_left ? Ptr<Object_08B5F174>(node->f8.f0) : Ptr<Object_08B5F174>(node->fC.f0);
            parent = node;
            if (child == 0u) break;
            node = child;
        }
        if (!goes_left) {
            if (node->f10.f0 < key->f0.f0[0u]) return finish(func_08C2BB8C(game, tree, 0u, parent, key), 1u);
            return finish(node, 0u);
        }
    }
    if (parent == tree->f4.f8.f0) return finish(func_08C2BB8C(game, tree, 0u, parent, key), 1u);
    const Ptr<Object_08C2BC8C_previous> previous = func_08B5F174(game, parent);
    if (previous->f10 < key->f0.f0[0u]) return finish(func_08C2BB8C(game, tree, 0u, parent, key), 1u);
    return finish(previous, 0u);
}

} // namespace gt::game
