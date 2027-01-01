// Functions that share the helpers of this file.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference of the string at `text` and frees its block (at text - 0xC) with the last one; the empty string stays.
void drop_string(Game &game, u32 text) {
    const u32 block = text - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    const u32 left = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
    if (signed_of(left) <= 0) String_free_block(game, block);
}

// The holder at self + 0x38 when it exists and has its word at +4 set, else null.
u32 ready_holder(Game &game, u32 self) {
    const u32 holder = word(game, self + 0x38u);
    if (holder != 0u && word(game, holder + 4u) != 0u) return holder;
    return 0u;
}

} // namespace

// After hModule_dispatch_head_node_insert, only with a ready holder: an empty list gets the holder assigned to the value found or inserted in the container;
// otherwise a first node whose string equals the one at 0x08CB1FD0 is destroyed, the holder is told (+0x11C) and the node is linked back.
GT_FUNCTION(0x08A930E8u, hClass_dispatch_head_node_insert, Void, (Game &game, Ptr<Object_089675A0> self, u32 first, Ptr<Object_089BA6E8_2> container, Ptr<Object_08A930E8_3> list)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    hModule_dispatch_head_node_insert(game, pointer_cast<Object_08808D54>(self), first, container, pointer_cast<Object_08A76E94_3>(list));
    const Ptr<Object_08A930E8_front> node = list->front;
    if (node == list) {
        if (ready_holder(game, self) == 0u) return;
        GT_LOCAL(u32, key, 0x20u);
        Symbol_copy(game, &key, &g_hclass_key);
        const Ptr<Object_08A930E8_found> found = find_symbol_table_lower_bound(game, container, &key);
        Ptr<Object_08A930E8_found> placed = found;
        if (found == container + 4u || key < found->key) {
            GT_LOCAL(u32, spare, 0xCu);
            GT_LOCAL(u32, value, 0x2Cu);
            func_08A5D438(game, &spare);
            Symbol_copy(game, &value, &key);
            func_08A5D424(game, &local_30, address_of(spare));
            placed = insert_unsigned_key_with_hint(game, container, pointer_cast<Object_08B5F174>(found), address_of(value));
            gt_core_holder_destroy(game, &local_30);
            Symbol_release(game, &value);
            gt_core_holder_destroy(game, &spare);
        }
        const u32 slot = placed + 0x14u;
        local_14 = ready_holder(game, self);
        func_08A924F0(game, address_of(local_18), address_of(local_14));
        build_named_value_wrapper_2(game, &local_1C, address_of(key), address_of(local_18));
        if (slot != address_of(local_1C)) gt_core_holder_reset(game, slot, local_1C);
        gt_core_holder_destroy(game, &local_1C);
        gt_core_holder_destroy(game, &local_18);
        Symbol_release(game, &key);
        return;
    }
    const u32 temporary = frame.at(8u);
    String_from_text(game, temporary, text_08CB1FD0, frame.at(3u));
    const Ptr<Object_08838DA8_1> text = word(game, temporary);
    const Ptr<Object_08838DA8_1> node_text = node->f0.f8;
    const u32 node_length = word(game, node_text - 0xCu);
    const u32 text_length = word(game, text - 0xCu);
    put(game, frame.at(0x24u), node_length);
    put(game, frame.at(0x28u), text_length);
    const Ptr<Object_08A930E8_shorter> shorter = text_length < node_length ? frame.at(0x28u) : frame.at(0x24u);
    const u32 compare = gt_libc_memcmp(game, node->f0.f8, text, shorter->length);
    const u32 difference = compare != 0u ? compare : node_length - text_length;
    drop_string(game, text);
    if (difference != 0u) return;
    if (ready_holder(game, self) == 0u) return;

    const Ptr<Object_08A930E8_front> front = list->front;
    func_08B5C094(game, pointer_cast<Object_08B5C094>(front));
    drop_string(game, front->f0.f8);
    free_memory(game, front);
    const Ptr<Object_08808D54> holder = ready_holder(game, self);
    call_virtual(game, holder, 0x11Cu, {holder, first, container, list});
    GT_LOCAL(u32, name, 0x10u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&name), text_08CB1FD0, frame.at(4u));
    const Ptr<Object_08A930E8_front> head = list->front;
    const u32 fresh = allocate_memory(game, 0xCu, 4u);
    if (fresh + 8u != 0u) String_copy(game, fresh + 8u, &name);
    ListNode_hook(game, fresh, address_of(head->f0));
    drop_string(game, name);
}

} // namespace gt::game
