// Structured rewrites of functions from 08A781D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF7.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Wraps the object at `source` (asserted non-null): formats it via virtual +0x5C into a frame string, builds a 0x18-byte
// block (0x08A5BC20) with vtable 0x08CB6B88 and +0x14 built from that string (0x08A6972C), wraps the block at frame+8
// (0x08A76AB4), assigns it into `owner` (0x08A5BAD8) unless it is the wrapper, then releases both.
GT_FUNCTION(0x08A79354u, Object_toSymbol, Void, (Game &game, u32 owner, Ptr<Object_08A79354_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, out, 4u);
    GT_LOCAL(u32, wrapper, 8u);
    const Ptr<Object_08A79354_object> object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A79354_table> table = object->method_table;
    const u32 method = table->to_symbol_method;
    call_pointer(game, method, {address_of(out), object});
    const Ptr<hSymbol> block = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(block));
    block->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(block->symbol_value), &out);
    local_0 = block;
    Holder_copy(game, &wrapper, address_of(local_0));
    if (owner != address_of(wrapper)) gt_core_holder_reset(game, owner, wrapper);
    gt_core_holder_destroy(game, &wrapper);
    Symbol_release(game, &out);
}

// Builds a text in the frame slot out (0x08A5D438), fills a second holder (0x08A7D710), releases it, calls the object's
// virtual +0x118(self, out, arg2), releases out and returns whether out's word was non-zero.
GT_FUNCTION(0x08A7DC44u, evaluate_symbol_path_to_second, Word, (Game &game, Ptr<Object_08808D54> self, u32 first, u32 second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 0u);
    GT_LOCAL(u32, out, 4u);
    func_08A5D438(game, &out);
    evaluate_symbol_path(game, address_of(holder), self, &out, first);
    gt_core_holder_destroy(game, &holder);
    call_virtual(game, self, 0x118u, {self, address_of(out), second});
    const u32 flag = out;
    gt_core_holder_destroy(game, &out);
    return flag != 0u ? 1u : 0u;
}

// Under the global lock 0x08CFF450: looks up `key` in self's table at +0x20 (0x08BFE7D0). When the entry is the end
// marker (self+0x24) or its word +0x10 differs from key's word, builds a temporary pair (0x08A6972C/0x08A5D424) and inserts
// it (0x08BFEBAC), then releases it. Ends with 0x08AAD93C(0x08CF705C, self, key, extra) and unlocks.
GT_FUNCTION(0x08A7E360u, add_entry_if_missing, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u32> key, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_089BA6E8_2> table = self + 0x20u;
    gt_libc_page_heap_heap_lock(game, &g_attach_cache_lock);
    const Ptr<Object_08A7E360_item> item = find_symbol_table_lower_bound(game, table, key);
    if (item == self + 0x24u || item->key != *key) {
        Symbol_copy(game, &local_0, key);
        func_08A5D424(game, &local_4, extra);
        insert_unsigned_key_with_hint(game, table, pointer_cast<Object_08B5F174>(item), address_of(local_0));
        gt_core_holder_destroy(game, &local_4);
        Symbol_release(game, &local_0);
    }
    store_cache_entry(game, &g_symbol_registry, self, pointer_cast<Object_08A6A23C_1>(key), extra);
    gt_libc_page_heap_heap_unlock(game, &g_attach_cache_lock);
}

// Under the global lock 0x08CFF450: looks up `key` in self's table at +0x20; on a hit with equal key word, refreshes the
// payload at entry+0x14 with `value`'s word (0x08A5BAD8) unless it is that payload; otherwise inserts a new entry built
// from the frame temporaries (0x08A6972C/0x08A5D424/0x08BFEBAC) and releases them. Ends with 0x08AAD93C and unlock.
GT_FUNCTION(0x08A7E6E0u, set_entry_value, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u32> key, Ptr<Object_08A7E6E0_2> value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_089BA6E8_2> table = self + 0x20u;
    gt_libc_page_heap_heap_lock(game, &g_attach_cache_lock);
    const Ptr<Object_08A7E6E0_found> found = find_symbol_table_lower_bound(game, table, key);
    if (found != self + 0x24u && found->key == *key) {
        const u32 payload = found + 0x14u;
        if (value != payload) gt_core_holder_reset(game, payload, value->reference);
    } else {
        Symbol_copy(game, &local_0, key);
        func_08A5D424(game, &local_4, value);
        insert_unsigned_key_with_hint(game, table, pointer_cast<Object_08B5F174>(found), address_of(local_0));
        gt_core_holder_destroy(game, &local_4);
        Symbol_release(game, &local_0);
    }
    store_cache_entry(game, &g_symbol_registry, self, pointer_cast<Object_08A6A23C_1>(key), pointer_cast<Object_08AAD93C_3>(value));
    gt_libc_page_heap_heap_unlock(game, &g_attach_cache_lock);
}

// Builds a 0xC-byte node: vtable 0x08CD1F30, initialises node+4 (0x08A76AA0), stamps vtable 0x08CD4168, creates its
// member at node+8 (0x08A62AB8, asserted non-null), fills it (0x08A641F4(member, holder, second, third)), registers the node
// with `object` (0x08A851CC), releases the holder and returns `object`.
GT_FUNCTION(0x08A80840u, hMethodObject_create_iterator_on_new_thread, Word, (Game &game, Ptr<hMethodObject> object, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A641F4_1, holder, 4u);
    local_0 = first;
    Holder_copy_2(game, address_of(holder), address_of(local_0));
    const Ptr<Object_08C2822C> node = static_cast<u32>(operator_new(game, 0xCu));
    node->method_table = methods_08CD1F30;
    Holder_make_empty(game, node + 4u);
    node->method_table = methods_08CD4168;
    hThread_new_object(game, node + 8u);
    const Ptr<Object_08A61584> member = node->member;
    if (member == 0u) gt_core_null_object_check(game);
    call_object_and_resume(game, member, &holder, second, third);
    hIterator_new_object_for_2(game, pointer_cast<u32>(object), node);
    gt_core_holder_destroy(game, pointer_cast<u32>(&holder));
    return object;
}

// Replaces self's vtable with 0x08CB8798, destroys self+0x30 and self+0x2C (0x08A5B9EC), clears the list at self+0x14
// (0x08C28648(list, word(list+8))) and tail-calls 0x08A780B0(self).
GT_FUNCTION(0x08A81288u, hMap_destroy, Word, (Game &game, Ptr<Object_08A80F84> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08A80F84_0>(methods_of_hMap);
        gt_core_holder_destroy(game, self + 0x30u);
        gt_core_holder_destroy(game, self + 0x2Cu);
        const Ptr<Object_08C28648> list = address_of(self->root);
        destroy_map_tree_nodes(game, list, list->header.f4);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Gives `self` the text held at `holder`, assigning it from `source` first: source+0x28 clear assigns it to source+0x30
// (0x08A5BAD8 unless already there); otherwise source+0x30's object is asked virtual +0x24 and 0x08A76F20(text, answer)
// decides whether the text is taken as it is or whether the object's virtual +0x68(sp, object, holder) produces a new
// holder for it. A non-empty holder is assigned to self (0x08A76ABC); an empty one gets 0x08A76AA0(self). Returns self.
GT_FUNCTION(0x08A818A0u, assign_converted_value, Void, (Game &game, u32 self, Ptr<Object_08A80F84> source, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local, 0u);
    const Ptr<Object_08A8220C> text = *holder;
    if (text == 0u) {
        Holder_make_empty(game, self);
        return;
    }
    if (source->root.header.holder == 0u) {
        const Ptr<u32> slot = source + 0x30u;
        if (holder != slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), text);
        Holder_copy_3(game, self, holder);
        return;
    }
    const Ptr<Object_08A818A0_next> object = source->root.header.f18;
    if (object == 0u) {
        Holder_make_empty(game, self);
        return;
    }
    const Ptr<Object_08A818A0_next_table> table = object->f0;
    const u32 method = table->f24;
    const u32 answer = call_pointer(game, method, {object}).v0;
    if (gt_game_isInstanceOf(game, text, answer) != 0u) {
        Holder_copy_3(game, self, holder);
        return;
    }
    const Ptr<Object_08A818A0_next> next = source->root.header.f18;
    if (next == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A818A0_next_table> next_table = next->f0;
    const u32 write = next_table->write;
    call_address(game, write, {address_of(local), next, holder});
    if (local != 0u) {
        Holder_copy_3(game, self, &local);
        gt_core_holder_destroy(game, &local);
    } else {
        gt_core_holder_destroy(game, &local);
        Holder_make_empty(game, self);
    }
}

// Calls 0x08A818A0(holder, self, arg1) into a frame holder; when the holder is non-empty, asks 0x08C29370(self+0x14,
// holder) for a pointer and returns whether it differs from self+0x18 (0 when the holder is empty). Releases the holder.
GT_FUNCTION(0x08A81BF4u, hMap_has_key, Word, (Game &game, Ptr<Object_08A80F84> self, u32 arg1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    assign_converted_value(game, address_of(local_0), self, arg1);
    u32 result = 0u;
    if (local_0 != 0u) {
        const u32 found = find_predicate_map_node(game, address_of(self->root), address_of(local_0));
        result = found != self + 0x18u ? 1u : 0u;
    }
    gt_core_holder_destroy(game, &local_0);
    return result;
}

} // namespace gt::game
