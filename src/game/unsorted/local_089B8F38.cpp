// Functions that share the helpers of this file.
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_counted(Game &game, u32 pointer, u32 marker) {
    if (pointer - 0xCu == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, pointer - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, pointer - 0xCu);
}

} // namespace

// 0x089B8F38 (a0 = this, a1 = a list node, a2 = a holder): 0x08A5BA28(node, node) runs and the node's word +0x48, when
// set, goes through 0x089B8BAC(node + 0x48, node); this's word +4 gets its virtual +0x18C(node, holder) while
// 0x08B344EC(0x08CF4C2C) holds a lock, the node is spliced between holder's neighbours (word +0x50 and +0x54: the two ends
// are rewired, this's words +0xC and +0x10 take the node when they are missing, and the node's +0x50/+0x54 take the
// holder's, which are cleared) with 0x089BA6CC(node, this) and 0x089BA6CC(holder, 0) on either side;
// 0x08B34584(0x08CF4C2C) releases the lock, 0x08A7DE18(this's word +4, 0x08A7BCC0(holder)) registers, 0x08A5B970(holder)
// and 0x08A7BDB0(node) run, a local description (0x08B85EB8(&local, 0x08A7BDB0(node), &marker)) is handed to
// word(0x08A7BDB0(node) + 0x108), the local's block is released and this's word +4 gets virtual +0x188(node).
GT_FUNCTION(0x089B8F38u, replace_node, Void, (Game &game, Ptr<Object_089B8F38> self, Ptr<Object_08808D54> node, Ptr<Object_08808D54> holder)) {
    GT_FRAME(0x30u);
    gt_core_object_retain(game, node);
    if (node->parent_container != 0u) func_089B8BAC(game, pointer_cast<Object_089B8804>(node->parent_container), node);
    const Ptr<Object_08808D54> manager = self->manager;
    call_pointer(game, manager->method_table->f18C, {manager, holder});
    lock_recursive_mutex(game, &g_nested_lock_mutex);
    const Ptr<Object_08808D54> next = holder->prev_sibling;
    const Ptr<Object_08808D54> previous = holder->next_sibling;  // the asm tests this before the stores below
    if (next != 0u) {
        next->next_sibling = node;
    } else {
        self->fC = node;
    }
    if (previous != 0u) {
        previous->prev_sibling = node;
    } else {
        self->f10 = node;
    }
    // The asm reloads both holder words after those stores, then stores them into node before the call.
    const Ptr<Object_08808D54> holder_previous = holder->next_sibling;
    const Ptr<Object_08808D54> holder_next = holder->prev_sibling;
    node->next_sibling = holder_previous;
    node->prev_sibling = holder_next;
    set_reference_and_cached_word(game, node, self);
    holder->prev_sibling = 0u;
    holder->next_sibling = 0u;
    set_reference_and_cached_word(game, holder, 0u);
    unlock_mutex_2(game, pointer_cast<Object_08B34584>(&g_nested_lock_mutex));
    const Ptr<Object_08808D54> object = self->manager;
    const u32 described = func_08A7BCC0(game, holder);
    remove_registry_entry_by_key(game, object, described);
    gt_core_object_release(game, pointer_cast<Object_08A5B970>(holder));
    // The asm loads the function from node's vtable before 0x08A7BDB0 runs (its delay slot), not from the answer.
    const u32 function = node->method_table->registration_method;
    const u32 registry = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(node));
    String_from_text(game, frame.at(4u), registry, frame.at(1u));
    // `jalr $s0` (9040) does not load v0: the callee starts with v0 = 0x08B85EB8's answer, so this is a plain `call`,
    // not `call_indirect` (which would put the target in v0).
    call_address(game, function, {node, frame.at(4u)});
    release_counted(game, word(game, frame.at(4u)), frame.at(0u));
    const Ptr<Object_08808D54> other = self->manager;
    call_pointer(game, other->method_table->f188, {other, node});
}

} // namespace gt::game
