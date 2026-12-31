// Functions that share the helpers of this file.
#include "gt/globals/08D68.hpp"
#include "gt/types/08B1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Fills the head of a node: the value at +0, the two words of `pair` at +4 and +8, and zero at +0xC.
void node_init(Game &game, u32 node, u32 value, u32 pair_address) {
    const u32 first = word(game, pair_address);
    const u32 second = word(game, pair_address + 4u);
    put(game, node, value);
    put(game, node + 8u, second);
    put(game, node + 4u, first);
    put(game, node + 12u, 0u);
}

// Takes the object held by the first word of `list`, asks it for a number (method at +0x4C), combines that with the signed
// byte at +0x14 of `self` and stores the result as a new integer object in `destination`.
u32 store_combined(Game &game, u32 self, u32 destination, u32 list, u32 (*combine)(u32, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = word(game, list);
    const u32 field = static_cast<u32>(s8_at(game, self + 0x14u));
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x4Cu, {object}).v0;
    adhoc_new_integer_object(game, address_of(local_0), combine(field, value));
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}
u32 combine_and(u32 field, u32 value) { return field & value; }
u32 combine_or(u32 field, u32 value) { return field | value; }

} // namespace

// Stores (signed byte of `self` and the number of the listed object) into `destination`.
GT_FUNCTION(0x08A96BF8u, bitwise_and_argument, Word, (Game &game, u32 self, u32 destination, u32, u32 list)) {
    return store_combined(game, self, destination, list, combine_and);
}

// Stores (signed byte of `self` or the number of the listed object) into `destination`.
GT_FUNCTION(0x08A96C78u, bitwise_or_signed_byte_with_list, Word, (Game &game, u32 self, u32 destination, u32, u32 list)) {
    return store_combined(game, self, destination, list, combine_or);
}

// Looks up the 64-bit value entry for `key` and returns its pair (kinds 4 and 5 convert float or pair);
// on a miss returns the fallback pair.
GT_FUNCTION(0x08B1D9C8u, get_int64_value_or_default, DoubleWord, (Game &game, u32 key, u32, u32 fallback_low, u32 fallback_high)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B1D9C8_holder> holder = static_cast<u32>(find_node_by_path(game, &g_global_tree, key));
    const u64 fallback = pair(fallback_low, fallback_high);
    if (holder == 0u) return fallback;
    const Ptr<Object_08B1D9C8_entry> entry = holder->f0;
    if (entry == 0u) return fallback;
    const u32 kind = entry->f0;
    if (kind >= 6u) return fallback;
    switch (kind) {
    case 0u: {
        const u32 low = bits(entry->f8);
        return pair(low, static_cast<u32>(static_cast<s32>(low) >> 31));
    }
    case 1u:
        return pair(bits(entry->f8), 0u);
    case 4u:
        return convert_float_to_int64(game, entry->f8);
    case 5u: {
        const u32 low = bits(entry->f8);
        const u32 high = entry->fC;
        return convert_double_to_int64(game, low, high);
    }
    default: {
        const u32 low = bits(entry->f8);
        const u32 high = entry->fC;
        return pair(low, high);
    }
    }
}

// Initialises `node` with `value` and the two words of `pair_address`, then continues in push_free_node.
GT_FUNCTION(0x08BE8E0Cu, initialize_widget_enlist_node, Word, (Game &game, Ptr<Object_08BE8DE8> node, u32 value, u32 pair_address)) {
    node_init(game, node, value, pair_address);
    return push_free_node(game, node);
}

// Initialises `node` with `value` and the two words of `pair_address`, then continues in func_08BEF030.
GT_FUNCTION(0x08BEF04Cu, init_static_member_node, Word, (Game &game, Ptr<Object_08BE8DE8> node, u32 value, u32 pair_address)) {
    node_init(game, node, value, pair_address);
    return func_08BEF030(game, node);
}

// Initialises `node` with `value` and the two words of `pair_address`, then continues in func_08BF5A9C.
GT_FUNCTION(0x08BF5AC0u, init_root_window_member_node, Word, (Game &game, Ptr<Object_08BE8DE8> node, u32 value, u32 pair_address)) {
    node_init(game, node, value, pair_address);
    return func_08BF5A9C(game, node);
}

// Initialises `node` with `value` and the two words of `pair_address`, then continues in push_free_node_3.
GT_FUNCTION(0x08C02424u, init_and_push_free_node_2, Word, (Game &game, Ptr<Object_08BE8DE8> node, u32 value, u32 pair_address)) {
    node_init(game, node, value, pair_address);
    return push_free_node_3(game, node);
}

// Initialises `node` with `value` and the two words of `pair_address`, then continues in push_free_node_three.
GT_FUNCTION(0x08C0645Cu, init_and_push_free_node_3, Word, (Game &game, Ptr<Object_08BE8DE8> node, u32 value, u32 pair_address)) {
    node_init(game, node, value, pair_address);
    return push_free_node_three(game, node);
}

// Initialises `node` with `value` and the two words of `pair_address`, then continues in push_m.
GT_FUNCTION(0x08C0800Cu, init_and_push_m, Word, (Game &game, Ptr<Object_08BE8DE8> node, u32 value, u32 pair_address)) {
    node_init(game, node, value, pair_address);
    return push_m(game, node);
}

// Initialises `node` with `value` and the two words of `pair_address`, then continues in push_m_2.
GT_FUNCTION(0x08C09694u, init_and_push_m_2, Word, (Game &game, Ptr<Object_08BE8DE8> node, u32 value, u32 pair_address)) {
    node_init(game, node, value, pair_address);
    return push_m_2(game, node);
}

// Initialises `node` with `value` and the two words of `pair_address`, then continues in push_node_to_list_2.
GT_FUNCTION(0x08C0B44Cu, register_frame_image_face_property, Word, (Game &game, Ptr<Object_08BE8DE8> node, u32 value, u32 pair_address)) {
    node_init(game, node, value, pair_address);
    return push_node_to_list_2(game, node);
}

// Initialises `node` with `value` and the two words of `pair_address`, then continues in push_node_on_list_3.
GT_FUNCTION(0x08C12044u, init_and_push_list3_node, Word, (Game &game, Ptr<Object_08BE8DE8> node, u32 value, u32 pair_address)) {
    node_init(game, node, value, pair_address);
    return push_node_on_list_3(game, node);
}

// Initialises `node` with `value` and the two words of `pair_address`, then continues in func_08C14714.
GT_FUNCTION(0x08C14738u, init_and_push_box_node, Word, (Game &game, Ptr<Object_08BE8DE8> node, u32 value, u32 pair_address)) {
    node_init(game, node, value, pair_address);
    return func_08C14714(game, node);
}

// Initialises `node` with `value` and the two words of `pair_address`, then continues in func_08C18E94.
GT_FUNCTION(0x08C18EB0u, init_and_push_named_entry_node, Word, (Game &game, Ptr<Object_08BE8DE8> node, u32 value, u32 pair_address)) {
    node_init(game, node, value, pair_address);
    return func_08C18E94(game, node);
}

} // namespace gt::game
