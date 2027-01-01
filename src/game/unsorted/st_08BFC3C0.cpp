// Structured rewrites of functions from 08BFC3C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BFC3C0 {

using namespace gt::game::structured;

namespace {

// The code of a pointer to member function {function, adjustment} on `object`: an odd adjustment means `function` is an
// offset into the object's virtual table.
static u32 member_code_152(Game &game, u32 object, u32 function, s32 adjustment) {
    return (adjustment & 1) != 0 ? word(game, word(game, object) + function) : function;
}

} // namespace

} // namespace st_08BFC3C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BFC3C0;

// Runs the two bound members of `binding` (+0x14 / +0x18, then +0x1C / +0x20): the first on `target`, the second on what
// the first returned, which it also receives.
static u32 call_chain_152(Game &game, u32 binding, u32 target) {
    GT_FRAME(0x10u);
    const s32 adjustment = s32_at(game, binding + 0x18u);
    const u32 function = word(game, binding + 0x14u);
    const u32 object = target + static_cast<u32>(adjustment >> 1);
    u32 code = function;
    u32 slot = 0u;  // what v0 holds when the first member starts
    if ((adjustment & 1) != 0) {
        slot = word(game, object) + function;
        code = word(game, slot);
    }
    low_word_before(game, slot);
    const u32 result = call_address(game, code, {object, target, function, code}).v0;
    const s32 next_adjustment = s32_at(game, binding + 0x20u);
    const u32 next_object = result + static_cast<u32>(next_adjustment >> 1);
    const u32 next_code = member_code_152(game, next_object, word(game, binding + 0x1Cu), next_adjustment);
    return call_pointer(game, next_code, {next_object, result}).v0;
}

// Copies the bytes of [first, last) to `destination` (nothing is written while the cursor is null); v0 is the end of the copy.
static u32 copy_bytes_152(Game &game, u32 source, u32 last, u32 destination) {
    const u32 end = destination + (last - source);
    for (; destination != end; ++destination, ++source) {
        if (destination != 0u) put8(game, destination, u8_at(game, source));
    }
    return destination;
}

// Two chained bound members: a1 = the binding, a2 = the object of the first; the second gets a0 as its object argument
// (likely a result slot) and the adjusted result of the first. Returns a0.
GT_FUNCTION(0x08BFC3C0u, Class_08CCEC00_call_chained_members, Word, (Game &game, u32 output, Ptr<Object_08BFC3C0_1> binding, u32 target)) {
    GT_FRAME(0x10u);
    const s32 adjustment = binding->f18;
    const u32 object = target + static_cast<u32>(adjustment >> 1);
    const u32 function = binding->function;
    const u32 code = member_code_152(game, object, function, adjustment);
    const u32 result = call_pointer(game, code, {object, function, target}).v0;
    const s32 next_adjustment = binding->next_adjustment;
    const u32 next_object = result + static_cast<u32>(next_adjustment >> 1);
    const u32 next_code = member_code_152(game, next_object, binding->next_function, next_adjustment);
    call_pointer(game, next_code, {output, next_object});
    return output;
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
GT_FUNCTION(0x08BFDB48u, Class_08CCEE38_call_chained_members, Word, (Game &game, Ptr<Object_08BFDB48> binding, u32 target)) {
    return call_chain_152(game, binding, target);
}

// a0 = binding (members at +0x14 and +0x24), a1 = where the target object is stored, a2 = source of a temporary. The
// first member gives the object of the second, which is called with the temporary that 0x08BF7BE0 builds from a2.
GT_FUNCTION(0x08BFDD50u, Class_08CCEDF0_call_member_chain_with_holder, Word, (Game &game, Ptr<Object_08BFDD50> binding, Ptr<Object_08BFDD50_1> target_reference, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const s32 adjustment = binding->adjustment;
    const u32 target = target_reference->target;
    const u32 function = binding->function;
    const u32 object = target + static_cast<u32>(adjustment >> 1);
    const u32 code = member_code_152(game, object, function, adjustment);
    const u32 result = call_pointer(game, code, {object, target, function, static_cast<u32>(adjustment)}).v0;
    const s32 next_adjustment = binding->f28;
    const Ptr<Object_08BFDD50_next_object> next_object = result + static_cast<u32>(next_adjustment >> 1);
    u32 next_code = 0u;
    if ((next_adjustment & 1) != 0) {
        const u32 offset = binding->offset;
        const Ptr<Object_08BFDD50_slot> slot = next_object->f0 + offset;
        next_code = slot->next_code;
    } else {
        next_code = binding->offset;
    }
    copy_holder_2(game, address_of(local_0), source);
    call_address(game, next_code, {next_object, address_of(local_0)});
    return gt_core_holder_destroy(game, &local_0);
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
GT_FUNCTION(0x08BFF240u, Class_08CCEFB0_call_chained_members, Word, (Game &game, Ptr<Object_08BFDB48> binding, u32 target)) {
    return call_chain_152(game, binding, target);
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
GT_FUNCTION(0x08BFF454u, Class_08CCEF68_call_chained_members, Word, (Game &game, Ptr<Object_08BFDB48> binding, u32 target)) {
    return call_chain_152(game, binding, target);
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
GT_FUNCTION(0x08C00420u, Class_08CCF0C8_call_chained_members, Word, (Game &game, Ptr<Object_08BFDB48> binding, u32 target)) {
    return call_chain_152(game, binding, target);
}

// Unique insert in a search tree of length-prefixed strings: a0 = tree (+4 header, +8 root, +0xC leftmost), a1 = key.
// v0 = the new or already present node, v1 = the word holding the `inserted` byte.
GT_FUNCTION(0x08C01800u, insert_unique_prefixed_string_key, DoubleWord, (Game &game, Ptr<Object_08BF7448> tree, Ptr<Object_08C016FC_3> key_holder)) {
    GT_FRAME(0x40u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(tree->tree.parent.root);
    Ptr<Object_08B5F174> parent = address_of(tree->tree);
    bool below = true;  // the key sorts before `parent`; an empty tree counts as such
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = key_holder->key;
        for (;;) {
            const u32 key_size = word(game, key - 0xCu);
            put(game, frame.at(4u), key_size);
            const u32 node_size = word(game, node->entry.f0 - 0xCu);
            put(game, frame.at(0u), node_size);
            const u32 shorter = word(game, frame.at(node_size < key_size ? 0u : 4u));
            const u32 compare = gt_libc_memcmp(game, key, node->entry.f0, shorter);
            const u32 difference = compare != 0u ? compare : key_size - node_size;
            below = signed_of(difference) < 0;
            const Ptr<Object_08B5F174> next = word(game, node + (below ? 8u : 0xCu));
            if (next == 0u) break;
            node = next;
        }
        parent = node;
    }
    bool insert = below && parent == tree->tree.leftmost.leftmost;
    if (!insert) {
        if (below) node = get_previous_tree_node(game, parent);
        const Ptr<Object_08838DA8_1> node_key = node->entry.f0;
        const Ptr<Object_08838DA8_1> key = key_holder->key;
        const u32 node_size = word(game, node_key - 0xCu);
        put(game, frame.at(0u), node_size);
        const u32 key_size = word(game, key - 0xCu);
        put(game, frame.at(4u), key_size);
        const u32 shorter = word(game, frame.at(key_size < node_size ? 4u : 0u));
        const u32 compare = gt_libc_memcmp(game, node->entry.f0, key, shorter);
        const u32 difference = compare != 0u ? compare : node_size - key_size;
        insert = signed_of(difference) < 0;
    }
    if (insert) node = insert_node_at(game, tree, 0u, parent, key_holder);
    put8(game, frame.at(0xCu), insert ? 1u : 0u);
    return pair(node, word(game, frame.at(0xCu)));
}

// Byte copy of [a0, a1) to a2; returns the end of the destination.
GT_FUNCTION(0x08C01EA4u, copy_byte_range_via_copy_bytes, Word, (Game &game, Ptr<u8> source, u32 last, Ptr<u8> destination)) {
    return copy_bytes_152(game, source, last, destination);
}

// Byte copy of [a0, a1) to a2; returns the end of the destination.
GT_FUNCTION(0x08C01F20u, copy_byte_range, Void, (Game &game, Ptr<u8> source, u32 last, Ptr<u8> destination)) {
    copy_bytes_152(game, source, last, destination);
}

// Assigns the holder at a2 to every 4-byte holder in [a0, a1), skipping a2 itself.
GT_FUNCTION(0x08C02894u, fill_holder_range_2, Void, (Game &game, u32 cursor, u32 last, Ptr<Object_08C02894_2> value)) {
    GT_FRAME(0x10u);
    if (cursor == last) return;
    do {
        if (value != cursor) gt_core_holder_reset(game, cursor, value->f0);
        cursor += 4u;
    } while (cursor != last);
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
GT_FUNCTION(0x08C03F58u, Class_08CCF368_call_chained_members, Word, (Game &game, Ptr<Object_08BFDB48> binding, u32 target)) {
    return call_chain_152(game, binding, target);
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
GT_FUNCTION(0x08C05C88u, Class_08CCF4F0_call_chained_members, Word, (Game &game, Ptr<Object_08BFDB48> binding, u32 target)) {
    return call_chain_152(game, binding, target);
}

} // namespace gt::game
