// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference to a counted string (the text is at `data`); the last one frees its cell.
void release_text(Game &game, u32 data) {
    const u32 cell = data - 0xCu;
    if (cell == &g_empty_string_sentinel) return;  // the shared empty string
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, cell);
}

} // namespace

// Walks the list of names (nodes: text at +0, next at +0xC) and inserts each into the tree `tree`.
GT_FUNCTION(0x08975088u, insert_listed_names_into_tree, Void, (Game &game, Ptr<Object_0896BF44> tree)) {
    GT_FRAME(0x50u);
    register_listed_names_3(game, tree);
    for (Ptr<Object_08975088_node> node = push_listed_name_node(game, 0u); node != 0u; node = node->next) {
        String_from_text(game, frame.at(4u), node->text_id, frame.at(2u));
        String_copy(game, frame.at(0x10u), frame.at(4u));
        put(game, frame.at(0x14u), node);
        const u64 inserted = find_or_insert_string_key_3(game, tree, frame.at(0x10u));
        const u32 found = static_cast<u32>(inserted);
        const u32 added = static_cast<u32>(inserted >> 32);
        put(game, frame.at(0x24u), added);
        put(game, frame.at(8u), found);
        put8(game, frame.at(0xCu), added);
        put(game, frame.at(0x20u), found);
        release_text(game, word(game, frame.at(0x10u)));
        release_text(game, word(game, frame.at(4u)));
    }
}

// Sets the vtable of `self` to 0x08CC6910 and drops a reference on the object at +0x10: its last one hands over and releases
// the pair at +0x34 / +0x38. Ends with the base vtable 0x08CBF488 in `self`, which is also the result.
GT_FUNCTION(0x08BE2D10u, Class_08CC6910_destroy, Word, (Game &game, Ptr<Object_08BE0668> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CC6910;
    const Ptr<Object_0890A188_user> object = self->control;
    RecursiveLock_acquire(game, address_of(object->lock));
    if (object->lock.node.f0 == 0u) {
        const Ptr<Object_08BD64D4_object> slot = object + 0x34u;
        RecursiveLock_release(game, address_of(object->lock));
        const u32 owner = slot->owner;
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, object->lock.node.f8.count});
            slot->owner = 0u;
            object->lock.node.f8.count = 0u;
        }
        func_08B28BE0(game);
        operator_delete(game, object);
    } else {
        Ptr<Object_08BD64D4_object> pending = 0u;
        u32 pending_owner = 0u;
        object->lock.node.f0 -= 1u;
        if (object->lock.node.f0 == 0u) {
            const Ptr<Object_08BD64D4_object> first = object->lock.node.f8.count;
            if (first != 0u) {
                pending_owner = object->lock.node.f8.interrupt_state;
                pending = first;
                object->lock.node.f8.count = 0u;
                object->lock.node.f8.interrupt_state = 0u;
            }
            if (u8_at(game, object + 0x30u) != 0u) pulse_first_waiter(game, address_of(object->lock));
        }
        RecursiveLock_release(game, address_of(object->lock));
        if (pending != 0u) call_virtual(game, pending, 8u, {pending});
        if (pending_owner != 0u) call_virtual(game, pending_owner, 0u, {pending_owner, pending});
    }
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

} // namespace gt::game
