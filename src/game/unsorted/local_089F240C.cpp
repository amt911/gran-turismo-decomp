// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds a string from a pair of words of self, OR-ing the low and high words with the pair returned by the object's
// virtual method at +0x50, and releases the temporary holder through the constructor and cleanup calls.
u32 or_pair_into_string(Game &game, u32 klass, u32 build, u32 self, u32 destination, u32 list) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = word(game, list);
    const u32 low = word(game, self + 0x18u);
    const u32 high = word(game, self + 0x1Cu);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult answer = call_virtual(game, object, 0x50u, {object});
    adhoc_new_long_object(game, &local_0, destination, low | answer.v0, high | answer.v1);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Inserts the entry for map into the tree held at holder: releases the holder's zero or the found tree, otherwise asks
// Holder_make_empty for a node in the frame, releases a non-zero node, and destroys the temporary.
GT_FUNCTION(0x089F240Cu, mFrameImageFace_take_or_empty, Void, (Game &game, u32 map, Ptr<Object_089F240C_1> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 tree = holder->tree;
    if (tree == 0u) {
        gt_core_holder_reset(game, map, 0u);
        return;
    }
    const u32 key = mFrameImageFace_holder_class(game);
    if (gt_game_isInstanceOf(game, tree, key) != 0u) {
        gt_core_holder_reset(game, map, holder->tree);
        return;
    }
    Holder_make_empty(game, address_of(local_0));
    const u32 node = local_0;
    if (node != 0u) gt_core_holder_reset(game, map, node);
    gt_core_holder_destroy(game, &local_0);
}

// Builds the string 0x08CB0080 for destination from self and list, then releases the temporary holder.
GT_FUNCTION(0x08A5ED84u, bitwise_or_value, Word, (Game &game, Ptr<Object_08A5ED84> self, u32 destination, u32, Ptr<Object_08A5ED84_3> list)) {
    return or_pair_into_string(game, text_08CB0080, 0x08A5DEE8u, self, destination, list);
}

// 0x08B11080: opens the root 0x08D47468 (0x08B34888), walks the list headed at 0x08D47460 (node + 8 is the next) and asks each node's
// object: vtable +0x1C with (object, a0) first; when that is non-zero, vtable +0x20 with the object, and the walk stops at that
// node. The root is closed again (0x08B34B24). Returns the stop value in v0 and the last v1 of the second call in v1.
GT_FUNCTION(0x08B11080u, find_first_result_for_query, DoubleWord, (Game &game, u32 query)) {
    constexpr Ptr<Object_08ACD404_1> root = &g_list_lock;
    GT_FRAME(0x20u);
    RecursiveLock_acquire(game, root);
    u32 found = 0u;
    u32 last_high = 0u;
    Ptr<Object_08B11080_node> node = g_second_global_list;
    while (node != 0u) {
        const u32 object = node->f0;
        if (call_virtual(game, object, 0x1Cu, {object, query}).v0 != 0u) {
            const GuestResult second = call_virtual(game, object, 0x20u, {object});
            found = second.v0;
            last_high = second.v1;
            if ((found | last_high) != 0u) break;
        }
        node = node->f8;
    }
    RecursiveLock_release(game, root);
    return pair(found, last_high);
}

// Spreads a 16-word block into registers and stack slots for the sixteen-element constructor.
GT_FUNCTION(0x08B50C8Cu, set_inverse_4x4, Void, (Game &game, Ptr<Object_0886CBE8_1> self, Ptr<float> source)) {
    Frame frame(game, 0x50u);
    const u32 sp = frame.at(0u);
    float values[16];
    for (u32 i = 0u; i < 16u; ++i) values[i] = source[i];
    for (u32 i = 0u; i < 8u; ++i) put(game, sp + i * 4u, self + 0x20u + i * 4u);
    for (u32 i = 0u; i < 8u; ++i) put_float(game, sp + 0x20u + i * 4u, values[8u + i]);
    invert_4x4_matrix(game, address_of(self->m00), address_of(self->m01), address_of(self->m02), address_of(self->m03), address_of(self->row_1.up_x), address_of(self->row_1.up_y), address_of(self->row_1.up_z), address_of(self->m13), values[0], values[1], values[2], values[3], values[4], values[5], values[6], values[7]);
}

} // namespace gt::game
