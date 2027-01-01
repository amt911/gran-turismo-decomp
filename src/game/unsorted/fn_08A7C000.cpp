// Functions from 08A7C000 on, in address order.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CF7.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A7C054u, dispatch_key_and_destination, Word, (Game &game, Ptr<Object_08A7C054> self, u32 key, u32 destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    func_08A5D438(game, &sp);
    call_pointer(game, self->method_table->f10C, {self, address_of(sp), key});
    call_pointer(game, self->method_table->f118, {self, address_of(sp), destination});
    const u32 flag = sp;
    gt_core_holder_destroy(game, &sp);
    return (flag != 0u) ? 1u : 0u;
}

GT_FUNCTION(0x08A7C0D8u, Holder_copy_5, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A7C0E0u, func_08A7C0E0, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A7C0E8u, func_08A7C0E8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A7C0F0u, func_08A7C0F0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

// import_module_into_object(x, y) -> import_module_by_key(the registry (acquire_initialized_instance), y, a holder of x (func_08A7C0E0)).
GT_FUNCTION(0x08A7C0F8u, import_module_into_object, Word, (Game &game, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A9D93C_2, local_8, 8u);
    (void)acquire_initialized_instance(game, address_of(local_4));
    local_0 = x;
    (void)func_08A7C0E0(game, &local_8.f0, address_of(local_0));
    const Ptr<Object_08A9BED4> registry = local_4;
    if (registry == 0u) (void)gt_core_null_object_check(game);
    const u32 result = import_module_by_key(game, registry, y, &local_8);
    (void)gt_core_holder_destroy(game, &local_8.f0);
    (void)gt_core_holder_destroy(game, &local_4);
    return result;
}

GT_FUNCTION(0x08A7C230u, get_live_attached_object_2, Word, (Game &game, Ptr<Object_08808D54> self)) {
    constexpr u32 kLockF450 = &g_attach_cache_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLockF450);
    Ptr<Object_08808D54> object = self->attached_object;
    if (object != 0u && object->f4 == 0u) object = 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kLockF450);
    return object;
}

GT_FUNCTION(0x08A7C28Cu, hModule_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A7C28C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->core_holder;
    if (object == 0u) return 0u;
    const u32 type = hModule_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->core_holder);
    return 1u;
}

GT_FUNCTION(0x08A7C2F8u, hModule_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A7C2F8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hModule_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A7C3A4u, hModule_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hModule_take_or_empty(game, out, source);
}

// 0x08A7C3E4: call 0x08A76AB4; tail 0x08A7C2F8.
GT_FUNCTION(0x08A7C3E4u, hModule_holder_from_2, Word, (Game &game, Ptr<u32> object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return hModule_take_or_empty(game, object, argument_value);
}

// hModule_has_key(this, holder) -> whether this's virtual +0x10C(&result, &key) leaves a result, for the key
// the held object's virtual +0x5C builds.
GT_FUNCTION(0x08A7C424u, hModule_has_key, Word, (Game &game, Ptr<Object_08A7C424> self, Ptr<Object_08A7C424_1> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)func_08A5D438(game, &local_4);
    const u32 handler = self->method_table->f10C;
    const Ptr<Object_08A7C424_object> object = holder->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->method_table->f5C, {address_of(local_0), object});
    (void)call_address(game, handler, {self, address_of(local_4), address_of(local_0)});
    (void)Symbol_release(game, &local_0);
    const u32 result = local_4;
    (void)gt_core_holder_destroy(game, &local_4);
    return result != 0u ? 1u : 0u;
}

// hModule_get_value_by_object_key(out, a, p) -> out: emptied, then lookup_named_value_by_key(a, out, &v) with v = *p's virtual +0x5C.
GT_FUNCTION(0x08A7C4CCu, hModule_get_value_by_object_key, Word, (Game &game, u32 out, u32 a, Ptr<Object_08A7C4CC_2> p)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)Holder_make_empty(game, out);
    const Ptr<Object_08A7C4CC_object> object = p->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->f0->f5C, {address_of(local_0), object});
    (void)lookup_named_value_by_key(game, a, out, address_of(local_0));
    (void)Symbol_release(game, &local_0);
    return out;
}

// call_method_with_resolved_value(this, p) -> this's virtual +0x110 (this, func_08A5D444(*p), p).
GT_FUNCTION(0x08A7C5C8u, call_method_with_resolved_value, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08A7C5C8_1> p)) {
    const u32 method = self->method_table->f110;
    const u32 object = p->value_holder;
    u32 value;
    {
        GT_FRAME(0x20u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        value = func_08A5D444(game, object);
    }
    call_address(game, method, {self, value, p});
}

GT_FUNCTION(0x08A7C63Cu, hModule_define_value_under_object_name, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08A7C63C_1> holder, Ptr<u32> text)) {
    // Gets the object's name and passes it with a1's second argument to the handler.
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08A7C63C_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->f0->f5C, {address_of(local_4), object});
    Holder_copy_3(game, address_of(local_0), text);
    define_value_under_key_2(game, self, address_of(local_4), &local_0);
    gt_core_holder_destroy(game, &local_0);
    Symbol_release(game, &local_4);
}

GT_FUNCTION(0x08A7C82Cu, call_method_with_built_value, Void, (Game &game, Ptr<Object_08808D54> self, u32 a1, u32 a2)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A7C5C8_1, local_0, 0u);
    (void)build_named_method_value(game, &local_0.value_holder, a1, a2);
    (void)call_method_with_resolved_value(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0.value_holder);
}

// call_method_with_temporary_value(this) -> gt_core_holder_destroy(&local), after build_symbol_value_pair(&local) and call_method_with_resolved_value(this,
// &local): a temporary built, filled and destroyed.
GT_FUNCTION(0x08A7C868u, call_method_with_temporary_value, Void, (Game &game, Ptr<Object_08808D54> self, u32 a1, u32 a2)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A7C5C8_1, local_0, 0u);
    (void)build_symbol_value_pair(game, &local_0.value_holder, a1, a2);
    (void)call_method_with_resolved_value(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0.value_holder);
}

// Calls 08A69654 on the local slot, 08A74F00 on the slot copy, 08A7C5C8 on this, 08A5B9EC and 08A69D68 on the copy and the slot.
GT_FUNCTION(0x08A7C8A4u, call_method_with_keyed_value, Void, (Game &game, Ptr<Object_08808D54> self, u32 key, u32 extra)) {
    GT_FRAME(0x20u);
    const u32 frame_base = frame.at(0u);
    const Ptr<u32> buffer = frame_base + 4u;
    set_interned_name(game, frame_base, key);
    build_named_method_value(game, buffer, frame_base, extra);
    call_method_with_resolved_value(game, self, pointer_cast<Object_08A7C5C8_1>(buffer));
    gt_core_holder_destroy(game, buffer);
    Symbol_release(game, frame_base);
}

GT_FUNCTION(0x08A7C910u, call_method_with_named_pair, Void, (Game &game, Ptr<Object_08808D54> self, u32 source, u32 value)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(0u);
    const Ptr<u32> pair_value = temporary + 4u;
    set_interned_name(game, temporary, source);
    build_symbol_value_pair(game, pair_value, temporary, value);
    call_method_with_resolved_value(game, self, pointer_cast<Object_08A7C5C8_1>(pair_value));
    gt_core_holder_destroy(game, pair_value);
    Symbol_release(game, temporary);
}

GT_FUNCTION(0x08A7C97Cu, call_method_with_named_value, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, u32 value)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(0u);
    const Ptr<u32> pair_value = temporary + 4u;
    Symbol_from_text(game, temporary, text);
    build_named_method_value(game, pair_value, temporary, value);
    call_method_with_resolved_value(game, self, pointer_cast<Object_08A7C5C8_1>(pair_value));
    gt_core_holder_destroy(game, pair_value);
    Symbol_release(game, temporary);
}

GT_FUNCTION(0x08A7C9E8u, call_method_with_symbol_value, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, u32 value)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(0u);
    const Ptr<u32> pair_value = temporary + 4u;
    Symbol_from_text(game, temporary, text);
    build_symbol_value_pair(game, pair_value, temporary, value);
    call_method_with_resolved_value(game, self, pointer_cast<Object_08A7C5C8_1>(pair_value));
    gt_core_holder_destroy(game, pair_value);
    Symbol_release(game, temporary);
}

// 0x08A7CA54 (a0 = object, a1 = source, a2 = value): 0x08A924F0(sp+4, &value), 0x08A91A38(sp+8, source, sp+4), the pair
// goes to 0x08A7C5C8(object, sp+8), then both temporaries are released, the first one last.
GT_FUNCTION(0x08A7CA54u, define_wrapped_word_value, Void, (Game &game, Ptr<Object_08808D54> self, u32 source, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(Object_08A7C5C8_1, second, 8u);
    local_0 = value;
    func_08A924F0(game, address_of(first), address_of(local_0));
    build_named_value_wrapper_2(game, &second.value_holder, source, address_of(first));
    call_method_with_resolved_value(game, self, &second);
    gt_core_holder_destroy(game, &second.value_holder);
    gt_core_holder_destroy(game, &first);
}

GT_FUNCTION(0x08A7CAD4u, define_word_value_by_name, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, u32 x)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    (void)Symbol_from_text(game, &local_0, text);
    (void)define_wrapped_word_value(game, self, address_of(local_0), x);
    (void)Symbol_release(game, &local_0.symbol);
}

// 0x08A7CB5C (76 B): builds a block at sp, 0x08A7CB20(a0, sp, a2), then 0x08A69D68(sp).
GT_FUNCTION(0x08A7CB5Cu, define_value_by_name, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, u32 third)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    Symbol_from_text(game, &local_0, text);
    define_named_value(game, self, address_of(local_0), third);
    Symbol_release(game, &local_0.symbol);
}

// set_named_value(this) -> gt_core_holder_destroy(&local), with the local built by build_named_value_wrapper and filled by
// call_method_with_resolved_value(this, &local) (as call_method_with_temporary_value).
GT_FUNCTION(0x08A7CBA8u, set_named_value, Void, (Game &game, Ptr<Object_08808D54> self, u32 a1, u32 a2)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A7C5C8_1, local_0, 0u);
    (void)build_named_value_wrapper(game, address_of(local_0), a1, a2);
    (void)call_method_with_resolved_value(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0.value_holder);
}

// set_value_by_name_2 / define_word_value_by_name(this, _, x): a local made by Symbol_from_text, set_named_value / define_wrapped_word_value(this,
// local, x), then the local released (Symbol_release).
GT_FUNCTION(0x08A7CBE4u, set_value_by_name_2, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, u32 x)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    (void)Symbol_from_text(game, &local_0, text);
    (void)set_named_value(game, self, address_of(local_0), x);
    (void)Symbol_release(game, &local_0.symbol);
}

// define_object_by_name(this, x): call_method_with_resolved_value(this, &v) for v = build_named_value_wrapper_2(func_08A7BCC0(x), the wrapper
// func_08A924F0 makes of x).
GT_FUNCTION(0x08A7CC30u, define_object_by_name, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08808D54> x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A7C5C8_1, local_8, 8u);
    local_0 = x;
    (void)func_08A924F0(game, address_of(local_4), address_of(local_0));
    const u32 kind = func_08A7BCC0(game, x);
    (void)build_named_value_wrapper_2(game, &local_8.value_holder, kind, address_of(local_4));
    (void)call_method_with_resolved_value(game, self, &local_8);
    (void)gt_core_holder_destroy(game, &local_8.value_holder);
    gt_core_holder_destroy(game, &local_4);
}

// define_holder_by_name(this, holder): call_method_with_resolved_value(this, &v) for the value build_named_value_wrapper(&v, func_08A7BCC0(object),
// holder) builds from the held object.
GT_FUNCTION(0x08A7CE50u, define_holder_by_name, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08A7CE50_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A7C5C8_1, local_0, 0u);
    const Ptr<Object_08808D54> object = holder->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 kind = func_08A7BCC0(game, object);
    (void)build_named_value_wrapper(game, address_of(local_0), kind, holder);
    (void)call_method_with_resolved_value(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0.value_holder);
}

// call_module_method_with_key(_, a, mode, key): in mode 1, the object hModule_holder_from gives gets its virtual +0x108 with
// func_08A6BF80 of the value convert_to_string makes of key.
GT_FUNCTION(0x08A7D140u, call_module_method_with_key, Void, (Game &game, u32, u32 a1, u32 mode, Ptr<u32> key)) {
    if (mode != 1u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)hModule_holder_from(game, &local_0, a1);
    (void)convert_to_string(game, &local_4, key);
    const Ptr<Object_08A7D140_target> target = local_0;
    if (target == 0u) (void)gt_core_null_object_check(game);
    const u32 handler = target->method_table->f108;
    const u32 source = local_4;
    if (source == 0u) (void)gt_core_null_object_check(game);
    const u32 value = func_08A6BF80(game, source);
    (void)call_address(game, handler, {target, value});
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// insert_entries_under_lock(this, out): insert_node_range(out, +0x2C, +0x24) under the registry lock.
GT_FUNCTION(0x08A7D1F8u, insert_entries_under_lock, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_089BA6E8_2> owner)) {
    constexpr u32 kRegistryLock = &g_attach_cache_lock;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kRegistryLock);
        (void)insert_node_range(game, owner, word(game, self + 44u), self + 36u);
    }
    gt_libc_page_heap_heap_unlock(game, kRegistryLock);
}

// Empties a collection under a lock. When self[0x18] already equals the word at 0x08CF6FDC nothing is done. Otherwise the lock at 0x08CFF450 is taken,
// a temporary copy is made from self + 0x18, self + 0x18 is set from 0x08CF6FDC, and every node of the collection at self + 0x20 (sentinel self + 0x24)
// has its payload (node[0x14]; a null one is reported) passed to evict_cache_entry with the table at 0x08CF705C and then to clear_key_if_linked_to.
// The collection is then emptied, self + 0x18 is restored from the temporary, the temporary is destroyed and the lock is released.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review):
// `if (payload == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1358u});`.
GT_FUNCTION(0x08A7D24Cu, clear_entries_and_evict_cache, Void, (Game &game, Ptr<Object_089675A0> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A6A23C_1, local_0, 0u);
    const Ptr<u32> state = address_of(self->state);
    const u32 emptying_state = g_empty_symbol;
    if (self->state == emptying_state) {
        return;
    }
    gt_libc_page_heap_heap_lock(game, &g_attach_cache_lock);
    Symbol_copy(game, pointer_cast<u32>(&local_0), state);
    const Ptr<Object_08C00860> collection = self + 0x20u;
    assign_reference_2(game, state, pointer_cast<Object_08A6A23C_1>(&g_empty_symbol));
    const Ptr<Object_08B5F174> sentinel = self + 0x24u;
    Ptr<Object_08B5F174> node = collection->tree.leftmost.leftmost;
    if (node != sentinel) {
        do {
            Ptr<Object_08A5D460> payload = node->entry.key;
            if (payload == 0u) (void)gt_core_null_object_check(game);
            const u32 payload_key = func_08A5D444(game, payload);
            evict_cache_entry(game, &g_symbol_registry, pointer_cast<Object_08AAD700_1>(self), payload_key);
            payload = node->entry.key;
            if (payload == 0u) (void)gt_core_null_object_check(game);
            clear_key_if_linked_to(game, payload, self);
            node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
        } while (sentinel != node);
    }
    const Ptr<Object_08B5F174> root = pointer_cast<Object_08B5F174>(collection->tree.parent.root);
    erase_subtree(game, collection, root);
    collection->tree.rightmost.f0 = sentinel;
    collection->tree.entry.f0 = 0u;
    collection->tree.leftmost.leftmost = sentinel;
    collection->tree.parent.root = 0u;
    assign_reference_2(game, state, &local_0);
    Symbol_release(game, pointer_cast<u32>(&local_0));
    gt_libc_page_heap_heap_unlock(game, &g_attach_cache_lock);
}

// hModule_clear_and_detach_object(this): hObject_release_block576_tree(this), clear_entries_and_evict_cache(this), then set_attached_object(this, 0).
GT_FUNCTION(0x08A7D398u, hModule_clear_and_detach_object, Word, (Game &game, Ptr<Object_089675A0> self)) {
    {
        GT_FRAME(0x10u);
        (void)hObject_release_block576_tree(game, pointer_cast<hObject>(self));
        (void)clear_entries_and_evict_cache(game, self);
    }
    return set_attached_object(game, pointer_cast<Object_08A7BE18>(self), 0u);
}

// 0x08A7D418 (a0 = a result, a1 = an argument): a new 0x2C-byte object (0x08B62344), vtable 0x08CD4108 (after 0x08CD1F30 for
// 0x08A76AA0(+4)), 0x08A76AAC(+8, frame word = a1), an empty list at +0xC (head +0x10) filled by 0x08A7D1F8(a1, list); the first
// and last links go to +0x24 / +0x28 and 0x08A851CC(result, object) takes it; v0 = the result.
GT_FUNCTION(0x08A7D418u, hModule_create_entry_iterator, Word, (Game &game, u32 result, Ptr<Object_08808D54> argument_value)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08C27D08> object = static_cast<u32>(operator_new(game, 0x2Cu));
    object->method_table = methods_08CD1F30;
    Holder_make_empty(game, object + 4u);
    const Ptr<Object_089BA6E8_2> list = object + 0xCu;
    const Ptr<Object_08B5F174> head = object + 0x10u;
    object->method_table = methods_08CD4108;
    put(game, frame.at(0), argument_value);
    Holder_copy_2(game, object + 8u, frame.at(0));
    list->member_list.f8 = pointer_cast<Object_08B93AE8_result>(head);
    list->member_list.fC = pointer_cast<Object_08B93AE8_result>(head);
    list->member_list.key = 0u;
    list->member_list.f0 = 0u;
    list->member_list.f4 = 0u;
    put(game, object + 0x24u, 0u);
    put(game, object + 0x28u, 0u);
    insert_entries_under_lock(game, argument_value, list);
    const Ptr<Object_08B5F174> first = pointer_cast<Object_08B5F174>(list->member_list.f8);
    put(game, object + 0x28u, head);
    put(game, object + 0x24u, first);
    hIterator_new_object_for_2(game, result, object);
    return result;
}

// hModule_destroy_2(this): destructor — vtable, erase_subtree(this + 0x20, +0x28), gt_core_object_release_weak(+0x1C),
// Symbol_release(this + 0x18), then SlotObject_destroy(this).
GT_FUNCTION(0x08A7D4E4u, hModule_destroy_2, Word, (Game &game, Ptr<hModule> self)) {
    self->method_table = methods_of_hModule;
    {
        GT_FRAME(0x10u);
        (void)erase_subtree(game, self + 0x20u, word(game, self + 0x28u));
        if (const u32 object = self->weak_reference; object != 0u) (void)gt_core_object_release_weak(game, object);
        Symbol_release(game, address_of(self->interned_member_name));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A7D53Cu, hModule_destroy, Word, (Game &game, Ptr<hModule> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_hModule;
        erase_subtree(game, self + 0x20u, word(game, self + 0x28u));
        const u32 member = self->weak_reference;
        if (member != 0u) gt_core_object_release_weak(game, member);
        Symbol_release(game, address_of(self->interned_member_name));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// hModule_destroy_and_free(this): deleting destructor of hModule_construct's objects — the tree +0x20 erased (erase_subtree),
// the reference +0x1C released, the value +0x18 destroyed, base SlotObject_destroy, 56 bytes freed.
GT_FUNCTION(0x08A7D594u, hModule_destroy_and_free, Void, (Game &game, Ptr<hModule> self)) {
    self->method_table = methods_of_hModule;
    {
        GT_FRAME(0x10u);
        (void)erase_subtree(game, self + 32u, word(game, self + 40u));
        if (const u32 reference = self->weak_reference; reference != 0u) (void)gt_core_object_release_weak(game, reference);
        (void)Symbol_release(game, address_of(self->interned_member_name));
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// find_value_through_cache(this, holder *out, key): under the registry lock, out = what the registry holds for (this,
// key) (find_cached_holder); when it holds nothing, out = the null value (func_08A5D414), then key's entry of the
// map +0x20, and the registry takes it (store_cache_entry).
GT_FUNCTION(0x08A7D5FCu, find_value_through_cache, Word, (Game &game, Ptr<Object_08808D54> self, u32 out, Ptr<u32> key)) {
    constexpr u32 kRegistryLock = &g_attach_cache_lock;
    constexpr u32 kRegistry = &g_symbol_registry;
    constexpr u32 kNullValue = &g_empty_holder;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    (void)gt_libc_page_heap_heap_lock(game, kRegistryLock);
    if (find_cached_holder(game, kRegistry, out, self, key) == 0u) {
        (void)func_08A5D414(game, &local_0, kNullValue);
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        (void)gt_core_holder_destroy(game, &local_0);
        const Ptr<Object_089BA6E8_2> map = self + 32u;
        if (map->member_list.key != 0u) {
            if (const Ptr<Object_08B5F174> it = find_registry_cached_node(game, map, key); it != self + 36u && out != it + 20u)
                (void)gt_core_holder_reset(game, out, it->entry.key);
        }
        (void)store_cache_entry(game, kRegistry, self, pointer_cast<Object_08A6A23C_1>(key), out);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kRegistryLock));
}

GT_FUNCTION(0x08A7D708u, func_08A7D708, Word, (Game &game, u32 self, u32 out, u32 key)) {
    return find_value_through_cache(game, self, out, key);
}

GT_FUNCTION(0x08A7D710u, evaluate_symbol_path, Void, (Game &game, u32 result, Ptr<Object_08808D54> list, Ptr<u32> out, u32 source)) {
    constexpr u32 kNullRef = &g_empty_holder;
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_30, 0x30u);
    put(game, frame.at(0x40u), result);  // the asm reloads a0 from this slot before 0x08A7C0E0 / 0x08A7C0F0
    const s32 count = static_cast<s32>(get_item_count_minus_one(game, source));
    if (count <= 0) {
        func_08A7C0E0(game, word(game, frame.at(0x40u)), kNullRef);
        return;
    }
    copy_symbol_at_index(game, &local_30, source, 0u);
    u32 tag = g_first_symbol_tag;
    u32 value = local_30;
    Symbol_release(game, &local_30);
    if (value == tag) {
        GT_LOCAL(u32, key, 0x28u);
        const u32 holder = frame.at(0x24u);
        copy_symbol_at_index(game, &key, source, 0u);
        acquire_initialized_instance(game, holder);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 name = get_first_member_after_lock_2(game, object);
        build_named_value_wrapper(game, frame.at(0x2Cu), address_of(key), name);
        {
            u32 holder = frame.at(0x2Cu);
            if (out != holder) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), word(game, holder));
        }
        gt_core_holder_destroy(game, frame.at(0x2Cu));
        gt_core_holder_destroy(game, holder);
        Symbol_release(game, &key);
    } else {
        copy_symbol_at_index(game, &local_20, source, 0u);
        tag = g_second_symbol_tag;
        value = local_20;
        Symbol_release(game, &local_20);
        if (value == tag) {
            GT_LOCAL(u32, key, 0x18u);
            copy_symbol_at_index(game, &key, source, 0u);
            {
                u32 destination = frame.at(0x14u);
                u32 slot = frame.at(0x10u);
                put(game, slot, list);
                func_08A7C0E0(game, destination, slot);
            }
            build_named_value_wrapper(game, frame.at(0x1Cu), address_of(key), frame.at(0x14u));
            {
                u32 holder = frame.at(0x1Cu);
                if (out != holder) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), word(game, holder));
            }
            gt_core_holder_destroy(game, frame.at(0x1Cu));
            gt_core_holder_destroy(game, frame.at(0x14u));
            Symbol_release(game, &key);
        } else {
            const Ptr<Object_0880FA20_table> table = list->method_table;
            const u32 method = table->f10C;
            copy_symbol_at_index(game, &local_C, source, 0u);
            call_address(game, method, {list, out, address_of(local_C)});
            Symbol_release(game, &local_C);
        }
    }

    if (*out == 0u) {
        func_08A7C0E0(game, word(game, frame.at(0x40u)), kNullRef);
        return;
    }
    GT_LOCAL(u32, chain, 0x34u);
    const u32 scratch = frame.at(0x38u);
    {
        u32 slot = frame.at(8u);
        put(game, slot, list);
        func_08A7C0E0(game, &chain, slot);
    }
    Holder_make_empty(game, scratch);
    bool emptied = false;
    if (count >= 2) {
        Ptr<Object_0897783C_object> item = *out;
        for (s32 index = 1;;) {
            if (item == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08A7D710_table> table = item->method_table;
            const u32 method = table->f1C;
            Holder_make_empty(game, address_of(local_4));
            call_address(game, method, {item, scratch, address_of(local_4)});
            gt_core_holder_destroy(game, &local_4);
            hModule_take_if_class(game, address_of(chain), scratch);
            const Ptr<Object_08A7D710_next> next = chain;
            if (next == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08A7D710_next_table> next_table = next->next_table;
            const u32 append = next_table->append;
            copy_symbol_at_index(game, &local_0, source, static_cast<u32>(index));
            call_address(game, append, {next, out, address_of(local_0)});
            Symbol_release(game, &local_0);
            item = *out;
            if (item == 0u) {
                emptied = true;
                break;
            }
            ++index;
            if (index == count) break;
        }
    }
    if (emptied) {
        func_08A7C0E0(game, word(game, frame.at(0x40u)), kNullRef);
    } else {
        func_08A7C0F0(game, word(game, frame.at(0x40u)), address_of(chain));
    }
    gt_core_holder_destroy(game, scratch);
    gt_core_holder_destroy(game, &chain);
}

// evaluate_path_in_scope_chain(out, scope, holder *result, key) -> out: when get_item_count_minus_one(key) is positive, the scopes from
// scope (next get_live_attached_object_2) are asked (evaluate_symbol_path) until result is set — out then wraps the answer
// (func_08A7C0F0) — else out = the shared default (func_08A7C0E0 with kLookupTable).
GT_FUNCTION(0x08A7DA34u, evaluate_path_in_scope_chain, Void, (Game &game, Ptr<u32> out, Ptr<Object_08808D54> scope, Ptr<u32> result, u32 key)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(get_item_count_minus_one(game, key)) > 0) {
        for (Ptr<Object_08808D54> node = scope; node != 0u;) {
            (void)evaluate_symbol_path(game, address_of(local_0), node, result, key);
            if (*result != 0u) {
                (void)func_08A7C0F0(game, out, address_of(local_0));
                (void)gt_core_holder_destroy(game, &local_0);
                return;
            }
            node = get_live_attached_object_2(game, node);
            (void)gt_core_holder_destroy(game, &local_0);
        }
    }
    (void)func_08A7C0E0(game, out, kLookupTable);
}

GT_FUNCTION(0x08A7DB1Cu, evaluate_scope_path_to_destination, Word, (Game &game, Ptr<Object_08808D54> self, u32 key, u32 destination)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<u32> slot = sp + 4u;
    func_08A5D438(game, slot);
    evaluate_path_in_scope_chain(game, sp, self, slot, key);
    gt_core_holder_destroy(game, sp);
    call_pointer(game, self->method_table->f118, {self, slot, destination});
    const Ptr<Object_0881B068> flag = *slot;
    gt_core_holder_destroy(game, slot);
    return (flag != 0u) ? 1u : 0u;
}

// evaluate_scoped_path_into_output(this, x, y) -> whether this's virtual +0x114(x, &result) leaves a result, after
// evaluate_path_in_scope_chain(&t, this, &result, y).
GT_FUNCTION(0x08A7DBB0u, evaluate_scoped_path_into_output, Void, (Game &game, Ptr<Object_08808D54> self, u32 x, Ptr<u32> y)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)func_08A5D438(game, &local_4);
    (void)evaluate_path_in_scope_chain(game, &local_0, self, &local_4, y);
    (void)gt_core_holder_destroy(game, &local_0);
    call_pointer(game, self->method_table->f114, {self, x, address_of(local_4)});
    (void)gt_core_holder_destroy(game, &local_4);
}

// evaluate_path_into_output(this, a, b) -> whether the holder word of the local {func_08A5D438} is positive after evaluate_symbol_path(&t, this, &local, b), the
// virtual +0x114(this, a, &local); the locals released.
GT_FUNCTION(0x08A7DCD8u, evaluate_path_into_output, Void, (Game &game, Ptr<Object_08808D54> self, u32 a, u32 b)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local, 4u);
    (void)func_08A5D438(game, &local);
    (void)evaluate_symbol_path(game, address_of(local_0), self, &local, b);
    (void)gt_core_holder_destroy(game, &local_0);
    call_pointer(game, self->method_table->f114, {self, a, address_of(local)});
    (void)gt_core_holder_destroy(game, &local);
}

// hModule_get_value_or_empty(_, out, holder): with no object, out = a fresh Holder_make_empty value; otherwise the object's
// virtual +0x1C(out, &fresh).
GT_FUNCTION(0x08A7DD6Cu, hModule_get_value_or_empty, Void, (Game &game, u32, u32 out, Ptr<Object_08A7DD6C_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (holder->f0 == 0u) {
        (void)Holder_make_empty(game, address_of(local_0));
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        gt_core_holder_destroy(game, &local_0);
    } else {
        (void)Holder_make_empty(game, address_of(local_4));
        const Ptr<Object_08A7DD6C_object> object = holder->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, object->method_table->f1C, {object, out, address_of(local_4)});
        gt_core_holder_destroy(game, &local_4);
    }
}

// remove_registry_entry_by_key(this, key): under the registry lock, removes key's entry from the map +0x20 (header +0x24):
// the registry forgets this (evict_cache_entry with func_08A5D444 of the value), the value detaches
// (clear_key_if_linked_to), the 24-byte node is unlinked (unlink_tree_node_and_rebalance) and freed, the count +0x34 drops.
GT_FUNCTION(0x08A7DE18u, remove_registry_entry_by_key, Void, (Game &game, Ptr<Object_08808D54> self, u32 key)) {
    constexpr u32 kRegistryLock = &g_attach_cache_lock;
    constexpr u32 kRegistry = &g_symbol_registry;
    const Ptr<Object_089BA6E8_2> map = self + 32u;
    const u32 header = self + 36u;
    {
        GT_FRAME(0x20u);
        (void)gt_libc_page_heap_heap_lock(game, kRegistryLock);
        if (map->member_list.key != 0u) {
            if (const Ptr<Object_08B5F174> it = find_registry_erase_node(game, map, key); it != header) {
                Ptr<Object_08A5D460> value = it->entry.key;
                if (value == 0u) (void)gt_core_null_object_check(game);
                (void)evict_cache_entry(game, kRegistry, pointer_cast<Object_08AAD700_1>(self), func_08A5D444(game, value));
                value = it->entry.key;
                if (value == 0u) (void)gt_core_null_object_check(game);
                (void)clear_key_if_linked_to(game, value, self);
                const Ptr<Object_08A7DE18_node> node = unlink_tree_node_and_rebalance(game, it, header);
                (void)gt_core_holder_destroy(game, node + 20u);
                (void)Symbol_release(game, address_of(node->symbol));
                (void)free_memory(game, node);
                map->member_list.key -= 1u;
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, kRegistryLock);
}

// 0x08A7E450 (a0 = self, a1 = other): when the two differ, self's sub-object at +0x18 is compared with 0x08A6A23C,
// the link at +0x1C is replaced by other's (releasing the old ones through 0x08A5BA08 / 0x08A5B930) and +0x20 is
// copied through 0x08C280A0. v0 = self.
GT_FUNCTION(0x08A7E450u, assign_from_other, Word, (Game &game, Ptr<Object_08A7E450> self, Ptr<Object_08A7E450_1> other)) {
    GT_FRAME(0x10u);
    if (self != other) {
        assign_reference_2(game, address_of(self->f18), address_of(other->reference));
        const u32 other_link = other->reference.f4;
        if (other_link != 0u) gt_core_object_retain_weak(game, other_link);
        const u32 self_link = self->self_link;
        if (self_link != 0u) gt_core_object_release_weak(game, self_link);
        self->self_link = other->reference.f4;
        assign_tree_2(game, self + 0x20u, other + 0x20u);
    }
    return self;
}

// 08A7E5E8: own copy of the shared body. At the 08C27F70 call a1 holds the source word at +0x28 and a2 the
// address self + 0x24, both loaded just before the branch.
GT_FUNCTION(0x08A7E5E8u, hModule_construct_3, Word, (Game &game, Ptr<hModule> self, Ptr<Object_08A5D7F0_1> src)) {
    GT_FRAME(0x10u);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(self), src);
    self->method_table = methods_of_hModule;
    const Ptr<Object_08A7E5E8_counter> counter = &g_module_id_counter;
    const u32 old = counter->count;
    counter->count = old + 1u;
    self->id = old;
    u32 result = Symbol_copy(game, address_of(self->interned_member_name), address_of(src->f18));
    const u32 a0v = src->f1C;
    self->weak_reference = a0v;
    if (a0v != 0u) result = gt_core_object_retain_weak(game, a0v);
    const Ptr<Object_08C00860> map = self + 0x20u;
    const Ptr<Object_08A7E5E8_s2b> source_map = src + 0x20u;
    map->tree.parent.root = 0u;
    const Ptr<Object_08B5F174> a2v = self + 0x24u;
    const u32 a1v = source_map->f8;
    map->tree.entry.f0 = 0u;
    map->tree.node_colour = 0u;
    map->tree.leftmost.leftmost = a2v;
    map->tree.rightmost.f0 = a2v;
    if (a1v != 0u) {
        const Ptr<Object_08B5F174> r = clone_subtree_2(game, map, a1v, a2v);
        put(game, self + 0x28u, r);
        Ptr<Object_08B5F174> node = r;
        for (;;) {
            const Ptr<Object_08B5F174> nxt = node->leftmost.leftmost;
            if (nxt == 0u) break;
            node = nxt;
        }
        put(game, self + 0x2Cu, node);
        Ptr<Object_08B5F174> n = word(game, self + 0x28u);
        for (;;) {
            const Ptr<Object_08B5F174> nxt = n->rightmost.f0;
            if (nxt == 0u) break;
            n = nxt;
        }
        map->tree.rightmost.f0 = n;
        const u32 tail = source_map->f14;
        map->tree.entry.f0 = tail;
        return tail;
    }
    return result;
}

// hModule_notify_and_set_entry_value(this, a, b): unless a is the shared value at 0x08CF6FDC, func_08A5D424's object for b gets
// virtual +0x30(this); then set_entry_value(this, a, b).
GT_FUNCTION(0x08A7E7E8u, hModule_notify_and_set_entry_value, Void, (Game &game, Ptr<Object_089675A0> self, Ptr<u32> a, Ptr<Object_08A7E6E0_2> b)) {
    if (*a == g_empty_symbol) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A5D424(game, &local_0, b);
    const Ptr<Object_08A7E7E8_object> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->method_table->f30, {object, self});
    (void)gt_core_holder_destroy(game, &local_0);
    set_entry_value(game, pointer_cast<Object_08808D54>(self), a, b);
}

// hModule_construct_2(this, x): base SlotObject_construct(this, x), the vtable, a fresh id (+0x14) from the counter at
// 0x08CFF05C, Symbol_copy(this + 0x18, x), then an empty tree at +0x20.
GT_FUNCTION(0x08A7E88Cu, hModule_construct_2, Void, (Game &game, Ptr<hModule> self, Ptr<u32> x)) {
    {
        GT_FRAME(0x10u);
        (void)SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_hModule;
        const u32 id = g_module_id_counter->count;
        g_module_id_counter->count = id + 1u;
        self->id = id;
        (void)Symbol_copy(game, address_of(self->interned_member_name), x);
    }
    const Ptr<Object_08B5F174> header = self + 0x24u;
    self->weak_reference = 0u;
    put(game, self + 0x30u, header);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, header);
}

// hModule_construct(this, x): constructor — base SlotObject_construct, vtable 0x08CB6DA8, +0x14 = the next id (counter
// at 0x08CFF05C), +0x18 = x (kHolderFrom), +0x1C cleared and an empty tree at +0x20.
GT_FUNCTION(0x08A7E914u, hModule_construct, Void, (Game &game, Ptr<hModule> self, Ptr<u32> x)) {
    GT_FRAME(0x10u);
    (void)SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hModule;
    const u32 id = g_module_id_counter->count;
    g_module_id_counter->count = id + 1u;
    self->id = id;
    (void)Symbol_copy(game, address_of(self->interned_member_name), x);
    self->weak_reference = 0u;
    put(game, self + 48u, self + 36u);
    put(game, self + 52u, 0u);
    put(game, self + 36u, 0u);
    put(game, self + 40u, 0u);
    put(game, self + 44u, self + 36u);
}

// add_missing_entries_from_value(result, holder, type, key): when the word type->+0 is the table type 0x08CF6FA0, holder->+0
// (gt_core_null_object_check(0x08CB1360) when 0) fills a frame tree map through insert_entries_under_lock, and every (key +0x10, value +0x14) node
// in order (tree_increment steps) goes to add_entry_if_missing(result, &key, &value); erase_subtree frees the tree. Otherwise
// holder->+0's virtual slot 0x10C(object, &value, type) fills a value object, and when it is set add_entry_if_missing(result,
// type when key->+0 is the type 0x08CF6FDC else key, &value); the value object is destroyed.
GT_FUNCTION(0x08A7E99Cu, add_missing_entries_from_value, Void, (Game &game, Ptr<Object_08808D54> result, Ptr<Object_08A7E99C_1> holder, Ptr<u32> type, Ptr<u32> key)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, value, 0u);
    if (*type == g_all_marker_symbol) {
        const Ptr<Object_08808D54> object = holder->f0;
        const u32 header = frame.at(4u);
        put(game, frame.at(0x14u), 0u);
        put(game, header, 0u);
        put(game, header + 4u, 0u);
        put(game, header + 8u, header);
        put(game, header + 0xCu, header);
        if (object == 0u) gt_core_null_object_check(game);
        insert_entries_under_lock(game, object, pointer_cast<Object_089BA6E8_2>(&value));
        for (Ptr<Object_08A7E99C_node> node = word(game, header + 8u); node != header;) {
            add_entry_if_missing(game, result, address_of(node->key), node + 0x14u);
            node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
        }
        erase_subtree(game, pointer_cast<Object_08C00860>(&value), word(game, header + 4u));
        return;
    }
    func_08A5D438(game, &value);
    const Ptr<Object_08808D54> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x10Cu, {object, address_of(value), type});
    if (value != 0u) {
        const Ptr<u32> which = *key == g_empty_symbol ? type : key;
        add_entry_if_missing(game, result, which, address_of(value));
    }
    gt_core_holder_destroy(game, &value);
}

// add_missing_entries_by_names(this, a, b, c): two holders made by set_interned_name(&h1, b) and set_interned_name(&h0, c); add_missing_entries_from_value(this, a, &h1, &h0);
// both released (Symbol_release).
GT_FUNCTION(0x08A7EAD8u, add_missing_entries_by_names, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08A7E99C_1> a, u32 b, u32 c)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_0, 0u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    (void)set_interned_name(game, &local_4, b);
    (void)set_interned_name(game, &local_0, c);
    (void)add_missing_entries_from_value(game, self, a, &local_4.name, &local_0.name);
    (void)Symbol_release(game, &local_0.name);
    (void)Symbol_release(game, &local_4.name);
}

// Module_import(_, first, mode, pair): mode 2 builds values from pair and first (hModule_holder_from), takes the value
// (pair+4)->slot 0x5C and calls add_missing_entries_from_value(first value's object, pair value, it, 0x08CF6FDC); mode 3 takes the
// slot-0x5C values of pair+4 and pair+8 and passes both. Null objects go to gt_core_null_object_check with the message
// 0x08CB1360 / 0x08CB1350 first. Any other mode returns 3.
GT_FUNCTION(0x08A7EB58u, Module_import, Word, (Game &game, u32, u32 first, u32 mode, Ptr<Object_08A7EB58_3> pair)) {
    GT_FRAME(0x40u);
    const auto object_at = [&](Ptr<Object_08A7EB58_address_object_at_> address) {
        const u32 object = address->f0;
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    if (mode == 2u) {
        GT_LOCAL(Object_08A7E99C_1, paired, 0x14u);
        GT_LOCAL(u32, held, 0x10u);
        GT_LOCAL(u32, value, 0xCu);
        hModule_holder_from(game, pointer_cast<u32>(&paired), pair);
        hModule_holder_from(game, &held, first);
        const Ptr<Object_08808D54> target = held;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 source = object_at(address_of(pair->source));
        call_virtual(game, source, 0x5Cu, {address_of(value), source});
        add_missing_entries_from_value(game, target, &paired, &value, &g_empty_symbol);
        Symbol_release(game, &value);
        gt_core_holder_destroy(game, &held);
        return gt_core_holder_destroy(game, pointer_cast<u32>(&paired));
    }
    if (mode != 3u) {
        return 3u;
    }
    GT_LOCAL(Object_08A7E99C_1, paired, 0x14u);
    GT_LOCAL(u32, held, 8u);
    GT_LOCAL(u32, value, 4u);
    GT_LOCAL(u32, other, 0u);
    hModule_holder_from(game, pointer_cast<u32>(&paired), pair);
    hModule_holder_from(game, &held, first);
    const Ptr<Object_08808D54> target = held;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 source = object_at(address_of(pair->source));
    call_virtual(game, source, 0x5Cu, {address_of(value), source});
    const u32 second = object_at(address_of(pair->f8));
    call_virtual(game, second, 0x5Cu, {address_of(other), second});
    add_missing_entries_from_value(game, target, &paired, &value, &other);
    Symbol_release(game, &other);
    Symbol_release(game, &value);
    gt_core_holder_destroy(game, &held);
    return gt_core_holder_destroy(game, pointer_cast<u32>(&paired));
}

// With exactly one argument reads a property of it, then stores the string result in the output.
GT_FUNCTION(0x08A7F140u, Module_load, Word, (Game &game, u32 output, u32 a1, u32 count, Ptr<Object_08A7F140_3> values)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    u32 value = 0u;
    if (count == 1u) {
        hModule_holder_from(game, &local_C, a1);
        const u32 target = local_C;
        if (target == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A7F140_source> source = values->f0;
        if (source == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A7F140_table> table = source->table;
        call_pointer(game, table->method, {address_of(local_8), source});
        value = require_script_in_object(game, target, address_of(local_8));
        const u32 text = local_8;
        const u32 header = text - 0xCu;
        if (header != &g_empty_string_sentinel) {
            if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, header);
        }
        gt_core_holder_destroy(game, &local_C);
    }
    adhoc_new_bool_object(game, address_of(local_4), value);
    if (output != address_of(local_4)) gt_core_holder_reset(game, output, local_4);
    return gt_core_holder_destroy(game, &local_4);
}

// 0x08A7F870 (a0 = self, table, key): two local blocks, destructed in order; returns self.
GT_FUNCTION(0x08A7F870u, make_unique_name_string, Word, (Game &game, u32 self, Ptr<Object_08808D54> table, u32 key)) {
    GT_FRAME(0x20u);
    const u32 l1 = frame.at(0u);
    const Ptr<u32> l2 = l1 + 4u;
    set_interned_name(game, l1, key);
    make_unique_name(game, l2, table, l1);
    String_copy(game, self, *l2 + 4u);
    Symbol_release(game, l2);
    Symbol_release(game, l1);
    return self;
}

// resolve_or_create_path_2(self, out, seq): n = get_item_count_minus_one(seq); a probe value of seq (copy_symbol_at_index(frame, seq, 0), tag compared with
// the words at 0x08CF6F04 / 0x08CF6F18) picks how the result value object `out` is made: tag 1: acquire_initialized_instance +
// get_first_member_after_lock_2 give a value build_named_value_wrapper(frame, probe, v) assigned to out; tag 2: func_08A7C0E0 + build_named_value_wrapper; else with fewer
// than 2 items seq the owner's virtual slot 0x10C(self, out, probe), or, walking the chain self, get_live_attached_object_2(self), ... that
// slot 0x10C(object, out, probe) until out is set. If out is still empty a default value (allocate_memory(0x38, 4) block,
// hModule_construct, Holder_copy, build_named_value_wrapper) is assigned and call_method_with_resolved_value(self, out) runs. For n >= 2 each further index i (1 ..
// n - 1) is offered the same way (hModule_take_if_class(iterator, frame + 0x60), slot 0x10C(object, out, probe(seq, i)); call_method_with_resolved_value
// fallback) until out is set; the frame values are destroyed (gt_core_holder_destroy / Symbol_release).
GT_FUNCTION(0x08A7FD4Cu, resolve_or_create_path_2, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08A7FD4C_1> out, Ptr<u32> seq)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_3C, 0x3Cu);
    GT_LOCAL(u32, local_40, 0x40u);
    GT_LOCAL(u32, local_44, 0x44u);
    GT_LOCAL(u32, local_48, 0x48u);
    GT_LOCAL(Object_08A7FD4C_1, local_4C, 0x4Cu);
    GT_LOCAL(u32, local_50, 0x50u);
    GT_LOCAL(u32, local_54, 0x54u);
    GT_LOCAL(u32, local_58, 0x58u);
    GT_LOCAL(Object_08A7FD4C_1, local_5C, 0x5Cu);
    constexpr u32 kProbe = 0x08A759E0u;
    constexpr u32 kProbeDestroy = 0x08A69D68u;
    const u32 count = get_item_count_minus_one(game, pointer_cast<Object_08A759BC>(seq));
    put(game, frame.at(0x70u), count);
    call_address(game, kProbe, {address_of(local_58), seq, 0u});
    u32 tag = g_first_symbol_tag;
    u32 probed = local_58;
    call_address(game, kProbeDestroy, {address_of(local_58)});
    const auto value_or_null = [&](Ptr<Object_08A7FD4C_1> address, u32 message) {
        const u32 object = address->f0;
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    // The temporary value made by build_named_value_wrapper goes to out (assigned unless it is out), then it is destroyed.
    const auto finish_value = [&](Ptr<u32> temporary) {
        if (out != temporary) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), *temporary);
        gt_core_holder_destroy(game, temporary);
    };
    if (probed == tag) {
        call_address(game, kProbe, {address_of(local_50), seq, 0u});
        acquire_initialized_instance(game, address_of(local_4C));
        const u32 source = value_or_null(&local_4C, text_08CB1348);
        const u32 converted = get_first_member_after_lock_2(game, source);
        build_named_value_wrapper(game, address_of(local_54), address_of(local_50), converted);
        finish_value(&local_54);
        gt_core_holder_destroy(game, &local_4C.f0);
        call_address(game, kProbeDestroy, {address_of(local_50)});
    } else {
        call_address(game, kProbe, {address_of(local_48), seq, 0u});
        tag = g_second_symbol_tag;
        probed = local_48;
        call_address(game, kProbeDestroy, {address_of(local_48)});
        if (probed == tag) {
            call_address(game, kProbe, {address_of(local_40), seq, 0u});
            local_38 = self;
            func_08A7C0E0(game, &local_3C, address_of(local_38));
            build_named_value_wrapper(game, address_of(local_44), address_of(local_40), address_of(local_3C));
            finish_value(&local_44);
            gt_core_holder_destroy(game, &local_3C);
            call_address(game, kProbeDestroy, {address_of(local_40)});
        } else {
            const u32 seq_size = static_cast<u32>(signed_of(seq[1u] - *seq) >> 2);
            if (seq_size < 2u) {
                const u32 slot = self->method_table->f10C;
                call_address(game, kProbe, {frame.at(0x34u), seq, 0u});
                call_address(game, slot, {self, out, frame.at(0x34u)});
                call_address(game, kProbeDestroy, {frame.at(0x34u)});
            } else if (self != 0u) {
                Ptr<Object_08808D54> object = self;
                for (;;) {
                    const u32 slot = object->method_table->f10C;
                    call_address(game, kProbe, {frame.at(0x30u), seq, 0u});
                    call_address(game, slot, {object, out, frame.at(0x30u)});
                    call_address(game, kProbeDestroy, {frame.at(0x30u)});
                    if (out->f0 != 0u) break;
                    object = get_live_attached_object_2(game, object);
                    if (object == 0u) break;
                }
            }
        }
    }
    if (out->f0 == 0u) {
        call_address(game, kProbe, {address_of(local_28), seq, 0u});
        call_address(game, kProbe, {address_of(local_20), seq, 0u});
        const Ptr<hModule> block = allocate_memory(game, 0x38u, 4u);
        hModule_construct(game, block, &local_20);
        local_4 = block;
        Holder_copy(game, &local_24, address_of(local_4));
        build_named_value_wrapper(game, address_of(local_2C), address_of(local_28), address_of(local_24));
        finish_value(&local_2C);
        gt_core_holder_destroy(game, &local_24);
        call_address(game, kProbeDestroy, {address_of(local_20)});
        call_address(game, kProbeDestroy, {address_of(local_28)});
        call_method_with_resolved_value(game, self, pointer_cast<Object_08A7C5C8_1>(out));
    }
    if (signed_of(count) < 2) return;
    Holder_copy(game, &local_5C.f0, &g_empty_holder);
    Holder_make_empty(game, frame.at(0x60u));
    u32 index = 1u;
    do {
        const Ptr<Object_08A7FD4C_object_v2> object = value_or_null(out, text_08CB1358);
        const u32 slot = object->f0->f1C;
        Holder_make_empty(game, address_of(local_1C));
        call_address(game, slot, {object, frame.at(0x60u), address_of(local_1C)});
        gt_core_holder_destroy(game, &local_1C);
        if (hModule_take_if_class(game, address_of(local_5C), frame.at(0x60u)) != 0u) {
            const Ptr<Object_08A7FD4C_target> target = value_or_null(&local_5C, text_08CB1360);
            const u32 target_slot = target->f0->f10C;
            call_address(game, kProbe, {frame.at(0x18u), seq, index});
            call_address(game, target_slot, {target, out, frame.at(0x18u)});
            call_address(game, kProbeDestroy, {frame.at(0x18u)});
            if (out->f0 == 0u) {
                call_address(game, kProbe, {address_of(local_10), seq, index});
                call_address(game, kProbe, {address_of(local_8), seq, index});
                const Ptr<hModule> block = allocate_memory(game, 0x38u, 4u);
                hModule_construct(game, block, &local_8);
                local_0 = block;
                Holder_copy(game, &local_C, address_of(local_0));
                build_named_value_wrapper(game, address_of(local_14), address_of(local_10), address_of(local_C));
                finish_value(&local_14);
                gt_core_holder_destroy(game, &local_C);
                call_address(game, kProbeDestroy, {address_of(local_8)});
                call_address(game, kProbeDestroy, {address_of(local_10)});
                const Ptr<Object_08808D54> last = value_or_null(&local_5C, text_08CB1360);
                call_method_with_resolved_value(game, last, pointer_cast<Object_08A7C5C8_1>(out));
            }
        }
        ++index;
    } while (count != index);
    gt_core_holder_destroy(game, frame.at(0x60u));
    gt_core_holder_destroy(game, &local_5C.f0);
}

} // namespace gt::game
