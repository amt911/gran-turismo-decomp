// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class KeyLoad { UnsignedByte, SignedByte };

u32 load_key(Runtime &rt, u32 address, KeyLoad kind) {
    const u32 value = u8_at(rt, address);
    return kind == KeyLoad::SignedByte ? static_cast<u32>(static_cast<s32>(static_cast<s8>(value))) : value;
}

u32 multimap_insert(Game &game, u32 map, u32 holder, u32 prepare, u32 insert, KeyLoad kind) {
    Frame frame(game, 0x30u);
    const u32 pair_value = frame.at(0u);
    const u32 node_slot = frame.at(4u);
    const u32 key_slot = frame.at(8u);
    call_address(game, prepare, {map, pair_value});
    const u32 node = word(game, holder);
    const u32 key = load_key(game, pair_value, kind);
    if (node == 0u) {
        call_address(game, insert, {key_slot, key});
        if (holder != key_slot) gt_core_holder_reset(game, holder, word(game, key_slot));
        return gt_core_holder_destroy(game, key_slot);
    }
    const u32 target = word(game, word(game, node) + 0xF4u);  // the jal's delay slot
    call_address(game, insert, {node_slot, key});
    call_address(game, target, {node, node_slot});  // v0 = insert's answer entering the virtual, as the asm
    return gt_core_holder_destroy(game, node_slot);
}

enum class PairOrder { UnsignedLess, UnsignedGreater, SignedLess, SignedGreater };

u32 pair_compare_emit(Game &game, u32 pair_value, u32 out, u32 holder_ref, u32 assert_text, u32 slot, PairOrder order) {
    Frame frame(game, 0x30u);
    const u32 low = word(game, pair_value + 0x18u);
    const u32 high = word(game, pair_value + 0x1Cu);
    const u32 object = word(game, holder_ref);
    if (object == 0u) gt_core_null_object_check(game);
    high_word_before(game, word(game, object));  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult loaded = call_pointer(game, word(game, word(game, object) + slot), {object});
    bool less = false;
    switch (order) {
    case PairOrder::UnsignedLess:
        less = loaded.v1 < high || (loaded.v1 == high && loaded.v0 < low);
        break;
    case PairOrder::UnsignedGreater:
        less = high < loaded.v1 || (loaded.v1 == high && low < loaded.v0);
        break;
    case PairOrder::SignedLess:
        less = static_cast<s32>(loaded.v1) < static_cast<s32>(high) || (loaded.v1 == high && loaded.v0 < low);
        break;
    case PairOrder::SignedGreater:
        less = static_cast<s32>(high) < static_cast<s32>(loaded.v1) || (loaded.v1 == high && low < loaded.v0);
        break;
    }
    adhoc_new_bool_object(game, frame.at(0u), less ? 1u : 0u);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace

GT_FUNCTION(0x08A5E7BCu, func_08A5E7BC, Word, (Game &game, Ptr<Object_08A5E7BC> pair_value, u32 out, u32, Ptr<Object_08A5E7BC_3> holder_ref)) {
    return pair_compare_emit(game, pair_value, out, holder_ref, 0x08CB0080u, 0x50u, PairOrder::UnsignedLess);
}

GT_FUNCTION(0x08C32724u, func_08C32724, Word, (Game &game, Ptr<Object_08C3140C>, u32 map, Ptr<Object_08C32724_2> holder)) {
    return multimap_insert(game, map, holder, 0x08C31C64u, 0x08C31598u, KeyLoad::SignedByte);
}

GT_FUNCTION(0x08C327CCu, func_08C327CC, Word, (Game &game, Ptr<Object_08C313E4>, u32 map, Ptr<Object_08C32724_2> holder)) {
    return multimap_insert(game, map, holder, 0x08C31CE8u, 0x08B8C564u, KeyLoad::UnsignedByte);
}

} // namespace gt::game
