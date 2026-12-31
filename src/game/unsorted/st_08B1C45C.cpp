// Structured rewrites of functions from 08B1C45C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B1.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x08B1C40C with the argument 0 (a0 = 0, a1 = 0xFFFF).
GT_FUNCTION(0x08B1C45Cu, func_08B1C45C, Void, (Game &game)) {
    func_08B1C40C(game, 0u, 0xFFFFu);
}

// Tail call to 0x08B1C4A4 with the argument 1 (a0 = 1, a1 = 0xFFFF).
GT_FUNCTION(0x08B1C4E8u, func_08B1C4E8, Void, (Game &game)) {
    func_08B1C4A4(game, 1u, 0xFFFFu);
}

// Tail call to 0x08B1C4A4 with the argument 0 (a0 = 0, a1 = 0xFFFF).
GT_FUNCTION(0x08B1C4F4u, func_08B1C4F4, Void, (Game &game)) {
    func_08B1C4A4(game, 0u, 0xFFFFu);
}

// Looks up the entry for (key = a0) in the table 0x08D68A94 with 0x08B1DEB4 and converts its tagged value to a double (v1:v0).
// The default result (a2, a3) comes back when the entry is missing, its tag is outside 0..5 or the tag is unknown.
GT_FUNCTION(0x08B1D5C0u, get_double_by_path, DoubleWord, (Game &game, u32 key, u32, u32 low, u32 high)) {
    u64 both_8 = 0u;
    u64 both_7 = 0u;
    u64 both_5 = 0u;
    u64 both_4 = 0u;
    u64 both_3 = 0u;
    u64 both_2 = 0u;
    u64 both = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08B1D5C0_slot> slot = find_node_by_path(game, &g_global_tree, key);
    const Ptr<Object_08B1D5C0_node> node = slot != 0u ? Ptr<Object_08B1D5C0_node>(slot->f0) : nullptr;
    if (node != 0u) {
        switch (node->type) {
        case 0u:
            low = static_cast<u32>(both = convert_int_to_double(game, bits(node->value_low)));
            high = static_cast<u32>(both >> 32);
            break;
        case 1u: {
            const u32 number = bits(node->value_low);
            low = static_cast<u32>(both_2 = convert_int_to_double(game, number));
            high = static_cast<u32>(both_2 >> 32);
            if (static_cast<s32>(number) < 0) {
                low = static_cast<u32>(both_3 = double_add(game, low, high, 0u, 0x41F00000u));
                high = static_cast<u32>(both_3 >> 32);
            }
            break;
        }
        case 2u:
            low = static_cast<u32>(both_4 = convert_int64_to_double(game, bits(node->value_low), node->fC));
            high = static_cast<u32>(both_4 >> 32);
            break;
        case 3u: {
            const u32 value_low = bits(node->value_low);
            const u32 value_high = node->fC;
            if (static_cast<s32>(compare_signed_int64(game, value_low, value_high, 0u, 0u)) > 0) {
                low = static_cast<u32>(both_5 = convert_int64_to_double(game, value_low, value_high));
                high = static_cast<u32>(both_5 >> 32);
            } else {
                // Unsigned: convert half of it (the low bit kept) and add it to itself.
                const u32 carry = value_high << 31;
                const u32 half_low = (value_low & 1u) | carry | (value_low >> 1);
                const u64 both_6 = convert_int64_to_double(game, half_low, value_high >> 1);
                const u32 half = static_cast<u32>(both_6);
                const u32 half_high = static_cast<u32>(both_6 >> 32);
                low = static_cast<u32>(both_7 = double_add(game, half, half_high, half, half_high));
                high = static_cast<u32>(both_7 >> 32);
            }
            break;
        }
        case 4u:
            low = static_cast<u32>(both_8 = float_to_double(game, node->value_low));
            high = static_cast<u32>(both_8 >> 32);
            break;
        case 5u:
            low = bits(node->value_low);
            high = node->fC;
            break;
        default:
            break;
        }
    }
    return pair(low, high);
}

// Tail call to 0x08B1D748 with the argument 1 (a0 = 1, a1 = 0xFFFF).
GT_FUNCTION(0x08B1D7A4u, func_08B1D7A4, Void, (Game &game)) {
    init_or_destroy_static_node(game, 1u, 0xFFFFu);
}

// Tail call to 0x08B1D748 with the argument 0 (a0 = 0, a1 = 0xFFFF).
GT_FUNCTION(0x08B1D7B0u, func_08B1D7B0, Void, (Game &game)) {
    init_or_destroy_static_node(game, 0u, 0xFFFFu);
}

// True when the table 0x08D68A94 has an entry for key = a0 whose first word is nonzero.
GT_FUNCTION(0x08B1D7BCu, has_value_at_path, Word, (Game &game, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B1D7BC_slot> slot = find_node_by_path(game, &g_global_tree, key);
    const u32 node = slot != 0u ? u32(slot->node) : 0u;
    return node != 0u ? 1u : 0u;
}

// Tail call to 0x08B1DCB8 with the argument 1 (a0 = 1, a1 = 0xFFFF).
GT_FUNCTION(0x08B1DD14u, func_08B1DD14, Void, (Game &game)) {
    init_or_destroy_static_node_2(game, 1u, 0xFFFFu);
}

// Tail call to 0x08B1DCB8 with the argument 0 (a0 = 0, a1 = 0xFFFF).
GT_FUNCTION(0x08B1DD20u, func_08B1DD20, Void, (Game &game)) {
    init_or_destroy_static_node_2(game, 0u, 0xFFFFu);
}

// Tail call to 0x08B1E00C with the argument 1 (a0 = 1, a1 = 0xFFFF).
GT_FUNCTION(0x08B1E030u, func_08B1E030, Word, (Game &game)) {
    return initialize_global_empty_container(game, 1u, 0xFFFFu);
}

// Tail call to 0x08B1E00C with the argument 0 (a0 = 0, a1 = 0xFFFF).
GT_FUNCTION(0x08B1E03Cu, func_08B1E03C, Word, (Game &game)) {
    return initialize_global_empty_container(game, 0u, 0xFFFFu);
}

// Walks the list at [0x08D773E4] (next at +0, object at +4); for each object whose inner pointer (+0xC) is set it calls
// strcmp(inner, a0) and keeps the last object whose answer is zero. Returns that object, or 0.
GT_FUNCTION(0x08B1E048u, find_object_by_name, Word, (Game &game, Ptr<u8> name)) {
    GT_FRAME(0x20u);
    Ptr<Object_08B1E048_result> found = 0u;
    for (Ptr<Object_08B1E048_node> node = g_named_objects_list; node != 0u; node = node->next) {
        const Ptr<Object_08B1E048_result> object = node->f4;
        const Ptr<u8> inner = object->fC;
        if (inner != 0u && gt_libc_strcmp(game, inner, name) == 0u) found = object;
    }
    return found;
}

} // namespace gt::game
