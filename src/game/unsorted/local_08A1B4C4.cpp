// Functions that share the helpers of this file.
#include "gt/globals/08CB1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- the two map inserts ------------------------------------------------------------------------------------
// a0 = the map, a1 = a holder whose first word is the tree. The key is `key_function(map, 0)`. With no tree, zero is
// released on the map (gt_core_holder_reset) and the answer is 1. With a tree, the key is looked up (gt_game_isInstanceOf): found ->
// the holder's tree is released and the answer is 1; not found -> Holder_make_empty puts a new node in the frame's first
// word, released when non-zero, the temporary is destroyed (gt_core_holder_destroy), and the answer is 1 when a node came
// back, else 0.
u32 map_insert(Game &game, u32 map, u32 holder, u32 key_function) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 inserted = 1u;
    const u32 tree = word(game, holder);
    if (tree == 0u) {
        gt_core_holder_reset(game, map, 0u);
        low_word_before(game, inserted); return inserted;
    }
    const u32 key = call_address(game, key_function, {map, 0u}).v0;
    if (gt_game_isInstanceOf(game, tree, key) != 0u) {
        gt_core_holder_reset(game, map, word(game, holder));
        return inserted;
    }
    inserted = 0u;  // the delay slot of the call below
    Holder_make_empty(game, address_of(local_0));
    const u32 node = local_0;
    if (node != 0u) {
        inserted = 1u;  // the delay slot of the call below
        gt_core_holder_reset(game, map, node);
    }
    gt_core_holder_destroy(game, &local_0);
    return inserted;
}

// --- the two map inserts ------------------------------------------------------------------------------------
// a0 = the map, a1 = a holder whose first word is the tree. The key is `key_function(map, 0)`. With no tree, zero is
// released on the map (gt_core_holder_reset) and the answer is 1. With a tree, the key is looked up (gt_game_isInstanceOf): found ->
// the holder's tree is released and the answer is 1; not found -> Holder_make_empty puts a new node in the frame's first
// word, released when non-zero, the temporary is destroyed (gt_core_holder_destroy), and the answer is 1 when a node came
// back, else 0.
void map_insert_void(Game &game, u32 map, u32 holder, u32 key_function) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 inserted = 1u;
    const u32 tree = word(game, holder);
    if (tree == 0u) {
        gt_core_holder_reset(game, map, 0u);
        low_word_before(game, inserted);
        return;
    }
    const u32 key = call_address(game, key_function, {map, 0u}).v0;
    if (gt_game_isInstanceOf(game, tree, key) != 0u) {
        gt_core_holder_reset(game, map, word(game, holder));
        return;
    }
    inserted = 0u;  // the delay slot of the call below
    Holder_make_empty(game, address_of(local_0));
    const u32 node = local_0;
    if (node != 0u) {
        inserted = 1u;  // the delay slot of the call below
        gt_core_holder_reset(game, map, node);
    }
    gt_core_holder_destroy(game, &local_0);
}

enum class PairTest {
    Less,      // b < a, strict
    NotLessA,  // !(a < b), i.e. a >= b
    NotLessB,  // !(b < a), i.e. b >= a
};

u32 pair_compare_emit(Game &game, u32 pair_value, u32 out, u32 holder_ref, u32 assert_text, u32 slot, PairTest test, bool sign_high) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 low = word(game, pair_value + 0x18u);
    const u32 high = word(game, pair_value + 0x1Cu);
    const u32 holder = word(game, holder_ref);
    if (holder == 0u) gt_core_null_object_check(game);
    high_word_before(game, word(game, holder));  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult loaded = call_pointer(game, word(game, word(game, holder) + slot), {holder});
    const auto below = [sign_high](u32 left, u32 right, u32 left_low, u32 right_low) {
        const bool high_below = sign_high ? signed_of(left) < signed_of(right) : left < right;
        return high_below || (left == right && left_low < right_low);
    };
    bool value = false;
    switch (test) {
    case PairTest::Less: value = below(loaded.v1, high, loaded.v0, low); break;
    case PairTest::NotLessA: value = !below(high, loaded.v1, low, loaded.v0); break;
    case PairTest::NotLessB: value = !below(loaded.v1, high, loaded.v0, low); break;
    }
    adhoc_new_bool_object(game, address_of(local_0), value ? 1u : 0u);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// --- the per-function wrappers ------------------------------------------------------------------------------
GT_FUNCTION(0x08A1B4C4u, mVoucher_take_or_empty, Word, (Game &game, Ptr<u32> map, Ptr<Object_08A1B4C4_1> holder)) {
    return map_insert(game, map, holder, 0x08A1B318u);
}

GT_FUNCTION(0x08A71D64u, hStream_take_or_empty, Void, (Game &game, Ptr<u32> map, Ptr<Object_08A71D64_1> holder)) {
    map_insert_void(game, map, holder, 0x08A719B8u);
}

GT_FUNCTION(0x08A83A10u, emit_pair_not_less_a, Word, (Game &game, Ptr<Object_08A83A10> pair_value, u32 out, u32, Ptr<Object_08A83A10_3> holder_ref)) {
    return pair_compare_emit(game, pair_value, out, holder_ref, text_08CB168C, 0x40u, PairTest::NotLessA, true);
}

} // namespace gt::game
