// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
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
    GT_FRAME(0x30u);
    const u32 pair_value = frame.at(0u);
    GT_LOCAL(u32, node_slot, 4u);
    GT_LOCAL(u32, key_slot, 8u);
    call_address(game, prepare, {map, pair_value});
    const u32 node = word(game, holder);
    const u32 key = load_key(game, pair_value, kind);
    if (node == 0u) {
        call_address(game, insert, {address_of(key_slot), key});
        if (holder != address_of(key_slot)) gt_core_holder_reset(game, holder, key_slot);
        return gt_core_holder_destroy(game, &key_slot);
    }
    const u32 target = word(game, word(game, node) + 0xF4u);  // the jal's delay slot
    call_address(game, insert, {address_of(node_slot), key});
    call_address(game, target, {node, address_of(node_slot)});  // v0 = insert's answer entering the virtual, as the asm
    return gt_core_holder_destroy(game, &node_slot);
}

enum class PairOrder { UnsignedLess, UnsignedGreater, SignedLess, SignedGreater };

u32 pair_compare_emit(Game &game, u32 pair_value, u32 out, u32 holder_ref, u32 assert_text, u32 slot, PairOrder order) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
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
    adhoc_new_bool_object(game, address_of(local_0), less ? 1u : 0u);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08A5E7BCu, compare_less, Word, (Game &game, Ptr<Object_08A5E7BC> pair_value, u32 out, u32, Ptr<Object_08A5E7BC_3> holder_ref)) {
    return pair_compare_emit(game, pair_value, out, holder_ref, text_08CB0080, 0x50u, PairOrder::UnsignedLess);
}

GT_FUNCTION(0x08C32724u, Class_08CD53E8_insert_multi_s8_key, Word, (Game &game, Ptr<Object_08C3140C>, u32 map, Ptr<Object_08C32724_2> holder)) {
    return multimap_insert(game, map, holder, 0x08C31C64u, 0x08C31598u, KeyLoad::SignedByte);
}

GT_FUNCTION(0x08C327CCu, Class_08CD53C8_insert_multi_u8_key, Word, (Game &game, Ptr<Object_08C313E4>, u32 map, Ptr<Object_08C32724_2> holder)) {
    return multimap_insert(game, map, holder, 0x08C31CE8u, 0x08B8C564u, KeyLoad::UnsignedByte);
}

} // namespace gt::game
