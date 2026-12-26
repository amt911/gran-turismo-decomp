// Structured rewrites of functions from 08A8C174 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// self = a0, a1, a2 forwarded. Takes the object at self+0x30 (reports 0x08CB1CC0 through 0x08A5BB7C when null) and
// tail-calls 0x08A90644(object, a1, a2).
GT_FUNCTION(0x08A8C5D0u, func_08A8C5D0, Void, (Game &game, u32 self, u32 first, u32 second)) {
    const u32 object = word(game, self + 0x30u);
    {
        Frame frame(game, 0x10u);
        if (object == 0u) gt_core_null_object_check(game);
    }
    func_08A90644(game, object, first, second);
}

// self = a0. Builds a temporary holder at frame+0 with 0x08A76AB4(temp, 0x08CF6ED8); when self is not that holder,
// 0x08A5BAD8(self, word(temp)) resets it; then destroys the temporary (0x08A5B9EC).
GT_FUNCTION(0x08A8C6E4u, func_08A8C6E4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0u);
    func_08A76AB4(game, holder, 0x08CF6ED8u);
    if (self != holder) {
        gt_core_holder_reset(game, self, word(game, holder));
    }
    return gt_core_holder_destroy(game, holder);
}

// result = a0, self = a1, container_ref = a2, key = a3, tag = t0. Looks up key in container_ref's map at +0x24; when an
// entry is present and (tag == 8 or the node at entry+0x14 is of tag 8) it calls 0x08AAE5F0(container, key), else
// 0x08AAE214(result, &node) for a non-8 node. Otherwise copies a holder to frame+0x10 (0x08A5BAB8), makes a node of
// tag 5/1 (0x48 bytes, 0x08AAEBF0) or another tag (0x24 bytes, 0x08AAEB30), inserts it and stores the new holder
// with 0x08AAE678(container, key, &slot); then copies the slot into result (0x08AAE214) and releases it.
GT_FUNCTION(0x08A8D308u, func_08A8D308, Void, (Game &game, u32 result, u32 self, u32 container_ref, u32 key, u32 tag)) {
    Frame frame(game, 0x50u);
    const u32 object = word(game, container_ref);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 found = func_08C2B010(game, object + 0x24u, key);
    const u32 container = word(game, container_ref);
    if (container == 0u) gt_core_null_object_check(game);
    const u32 header = container + 0x28u;
    if (found != header) {
        if (tag == 8u) {
            const u32 target = word(game, container_ref);
            if (target == 0u) gt_core_null_object_check(game);
            func_08AAE5F0(game, target, key);
        } else {
            const u32 node_ref = found + 0x14u;
            const u32 node = word(game, found + 0x14u);
            if (node == 0u) gt_core_null_object_check(game);
            if (word(game, node + 0x14u) != 8u) {
                func_08AAE214(game, result, node_ref);
                return;
            }
            const u32 target = word(game, container_ref);
            if (target == 0u) gt_core_null_object_check(game);
            func_08AAE5F0(game, target, key);
        }
    }
    const u32 slot = frame.at(0x10u);
    gt_core_holder_copy_2(game, slot, 0x08CF6ED8u);
    if (tag == 5u || tag == 1u) {
        const u32 first = word(game, self + 0x78u);
        const u32 node = func_08A5BC20(game, 0x48u, 4u);
        func_08AAEBF0(game, node, container_ref, key, tag, self + 0x74u, first);
        put(game, node, 0x08CD5618u);
        put(game, node + 0x34u, node + 0x28u);
        put(game, node + 0x38u, 0u);
        put(game, node + 0x28u, 0u);
        put(game, node + 0x2Cu, 0u);
        put(game, node + 0x30u, node + 0x28u);
        put(game, node + 0x44u, 0u);
        put(game, node + 0x3Cu, 0u);
        put(game, node + 0x40u, 0u);
        put(game, frame.at(4u), node);
        func_08AAE204(game, frame.at(0xCu), frame.at(4u));
        if (slot != frame.at(0xCu)) {
            gt_core_holder_reset(game, slot, word(game, frame.at(0xCu)));
        }
        gt_core_holder_destroy(game, frame.at(0xCu));
    } else {
        const u32 second = word(game, self + 0x78u);
        const u32 node = func_08A5BC20(game, 0x24u, 4u);
        func_08AAEB30(game, node, container_ref, key, tag, self + 0x74u, second);
        put(game, frame.at(0u), node);
        gt_core_holder_copy_2(game, frame.at(8u), frame.at(0u));
        gt_core_holder_reset(game, slot, word(game, frame.at(8u)));
        gt_core_holder_destroy(game, frame.at(8u));
    }
    const u32 target = word(game, container_ref);
    if (target == 0u) gt_core_null_object_check(game);
    func_08AAE678(game, target, key, slot);
    func_08AAE214(game, result, slot);
    gt_core_holder_destroy(game, slot);
}

// self = a0. When the object at self+0x30 (reporting 0x08CB1E08 when null) has a non-empty range at +0x1C/+0x20, makes
// a 0x3C-byte block (0x08A5BC20 with 4), initialises it (0x08AB50FC), copies its holder into self+0x30 via a stack
// slot, and releases the slot. Then weak-releases the owner at self+0x14 (0x08A5B930) and clears it.
GT_FUNCTION(0x08A90888u, func_08A90888, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 slot = frame.at(4u);
    const u32 block_slot = frame.at(0u);
    const u32 field = self + 0x30u;
    const u32 object = word(game, field);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 begin = word(game, object + 0x1Cu);
    const u32 end = word(game, object + 0x20u);
    if (static_cast<s32>(end - begin) >> 2 != 0) {
        const u32 block = func_08A5BC20(game, 0x3Cu, 4u);
        func_08AB50FC(game, block);
        put(game, block_slot, block);
        gt_core_holder_copy_2(game, slot, block_slot);
        if (field != slot) {
            gt_core_holder_reset(game, field, word(game, slot));
        }
        gt_core_holder_destroy(game, slot);
    }
    const u32 owner = word(game, self + 0x14u);
    if (owner != 0u) gt_core_object_release_weak(game, owner);
    put(game, self + 0x14u, 0u);
}

} // namespace gt::game
