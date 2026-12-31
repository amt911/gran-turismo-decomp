// Structured rewrites of functions from 08A92A9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A92A9C {

using namespace gt::game::structured;

} // namespace st_08A92A9C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A92A9C;

// Sets the object up (0x08A7ED20). With a non-empty holder list it compares a freshly formatted key against the node's text and,
// when they are equal and the pool is live, removes the node and hands it to the pool's virtual +0x11C, storing a new key
// record. With an empty list it looks an entry up in the pool, copies it when the key is shorter and stores it in the entry.
GT_FUNCTION(0x08A92A9Cu, hClass_insert_entries_from_head_node, Void, (Game &game, Ptr<Object_089675A0> self, u32 first, Ptr<Object_089BA6E8_2> second, Ptr<Object_08A92A9C_3> holder)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    hModule_insert_entries_from_head_node(game, pointer_cast<Object_08808D54>(self), first, second, pointer_cast<Object_08A7ED20_3>(holder));
    const Ptr<Object_08A92A9C_current> node = holder->node;
    if (node == holder) {
        const Ptr<Object_08808D54> pool = word(game, self + 0x38u);
        if (pool == 0u) return;
        if (pool->f4 == 0u) return;
        if (word(game, self + 0x38u) == 0u) return;
        Symbol_copy(game, &local_20, &g_hclass_key);
        const Ptr<Object_08A92A9C_entry> entry = find_symbol_table_lower_bound(game, second, &local_20);
        u32 found;
        if (entry == second + 0x4u || local_20 < entry->key) {
            GT_LOCAL(u32, copy1, 0xCu);
            GT_LOCAL(u32, copy2, 0x2Cu);
            GT_LOCAL(u32, copy3, 0x30u);
            func_08A5D438(game, &copy1);
            Symbol_copy(game, &copy2, &local_20);
            func_08A5D424(game, &copy3, address_of(copy1));
            found = insert_unsigned_key_with_hint(game, second, pointer_cast<Object_08B5F174>(entry), address_of(copy2));
            gt_core_holder_destroy(game, &copy3);
            Symbol_release(game, &copy2);
            gt_core_holder_destroy(game, &copy1);
        } else {
            found = entry;
        }
        const Ptr<Object_08808D54> live = word(game, self + 0x38u);
        local_14 = live != 0u && live->f4 != 0u ? live.address : 0u;
        const u32 ahead = found + 0x14u;
        func_08A924F0(game, address_of(local_18), address_of(local_14));
        build_named_value_wrapper_2(game, &local_1C, address_of(local_20), address_of(local_18));
        if (ahead != address_of(local_1C)) gt_core_holder_reset(game, ahead, local_1C);
        gt_core_holder_destroy(game, &local_1C);
        gt_core_holder_destroy(game, &local_18);
        Symbol_release(game, &local_20);
        return;
    }
    String_from_text(game, frame.at(0x8u), text_08CB1FD0, frame.at(0x3u));
    const Ptr<Object_08838DA8_1> key = word(game, frame.at(0x8u));
    const Ptr<Object_08838DA8_1> other = node->f0.f8;
    const u32 other_length = word(game, other - 0xCu);
    put(game, frame.at(0x24u), other_length);
    const u32 own_length = word(game, key - 0xCu);
    put(game, frame.at(0x28u), own_length);
    const Ptr<Object_08A92A9C_shortest> shortest = own_length < other_length ? frame.at(0x28u) : frame.at(0x24u);
    u32 difference = other_length - own_length;
    const u32 compared = gt_libc_memcmp(game, other, key, shortest->f0);
    if (compared != 0u) difference = compared;
    if (key - 0xCu != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, key - 0x4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, key - 0xCu);
    }
    if (difference != 0u) return;
    if (word(game, self + 0x38u) == 0u) return;
    if (word(game, word(game, self + 0x38u) + 0x4u) == 0u) return;
    if (word(game, self + 0x38u) == 0u) return;
    const Ptr<Object_08A92A9C_current> current = holder->node;
    func_08B5C094(game, pointer_cast<Object_08B5C094>(current));
    const Ptr<Object_08838DA8_1> text = current->f0.f8;
    if (text - 0xCu != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, text - 0xCu);
    }
    free_memory(game, current);
    Ptr<Object_08808D54> pool = word(game, self + 0x38u);
    if (pool != 0u && pool->f4 == 0u) pool = 0u;
    call_virtual(game, pool, 0x11Cu, {pool, first, second, holder});
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_10), text_08CB1FD0, frame.at(0x4u));
    const Ptr<Object_08A92A9C_current> removed = holder->node;
    const u32 record = allocate_memory(game, 0xCu, 4u);
    if (record + 0x8u != 0u) String_copy(game, record + 0x8u, &local_10);
    ListNode_hook(game, record, address_of(removed->f0));
    const u32 written = local_10;
    if (written - 0xCu != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, written - 0x4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, written - 0xCu);
    }
}

// Formats the text on the frame, calls the object's virtual +0x108(object, text), releases the text, replaces the handle at
// object + 0x38 with a newly obtained one and registers the handler callbacks.
GT_FUNCTION(0x08A92DF8u, hClass_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x30u);
    const u32 text = frame.at(0x4u);
    const u32 virtual_call = object->method_table->registration_method;
    String_from_text(game, text, text_08CB1FDC, frame.at(0x1u));
    call_address(game, virtual_call, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = hModule_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A92734u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A92F60u);
    register_value_member_with_pair(game, object, table_08CF6FC0, 0x08A927B8u);
    register_value_member_with_pair(game, object, table_08CF6F9C, 0x08A92850u);
    register_value_member_with_pair(game, object, table_08CF6FE0, 0x08A928E8u);
    return register_value_member_with_pair(game, object, table_attribute_methods, 0x08A928E8u);
}

// Initializes the object: 0x08A719F0(self), vtable 0x08CD3B28, 0x08A76AA0(self + 0x1C), 0x08A94CE8(self + 0x20),
// word(self + 0x24) = 0, then tail-calls 0x08A93DD4(self).
GT_FUNCTION(0x08A9402Cu, hByteStream_construct_2, Void, (Game &game, Ptr<hByteStream> self)) {
    {
        GT_FRAME(0x10u);
        hStream_construct(game, pointer_cast<Object_08A719F0>(self));
        self->method_table = pointer_cast<Object_08A93698_0>(methods_of_hByteStream);
        Holder_make_empty(game, self + 0x1Cu);
        func_08A94CE8(game, self + 0x20u);
        self->cursor = 0u;
    }
    open_empty_buffer(game, self);
}

// Stores vtable 0x08CD3B28 at self, calls 0x08A93704(self), releases self + 0x20 and self + 0x1C and tail-calls 0x08A72308.
GT_FUNCTION(0x08A942A0u, hByteStream_destroy, Word, (Game &game, Ptr<hByteStream> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08A93698_0>(methods_of_hByteStream);
        reset_stream_state(game, self);
        gt_core_holder_destroy(game, self + 0x20u);
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    return func_08A72308(game, pointer_cast<hStream>(self));
}

// Builds a temporary integer from the byte at word(object + 0x14) + index, appends it to self and destroys the temporary; answers self.
GT_FUNCTION(0x08A948DCu, hByteData_get_element, Word, (Game &game, Ptr<hByteData> self, Ptr<Object_08A948DC_1> object, u32 index)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<u8> entry = object->f14 + index;
    adhoc_new_integer_object(game, address_of(local_0), *entry);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

// Reads the object *a1 (checking null with 0x08A5BB7C), takes virtual +0xD8(object) and +0xDC(object, 0), calls
// 0x08A948A8(self, n) and, with both values set, tail-calls 0x08B79A88(word(self + 0x14), p, n).
GT_FUNCTION(0x08A94BE8u, hByteData_copy_bytes_from_object, Word, (Game &game, Ptr<hByteData> self, Ptr<Object_08A94BE8_1> holder)) {
    u32 result = 0u;
    {
        GT_FRAME(0x20u);
        auto object_of = [&]() {
            const u32 object = holder->f0;
            if (object == 0u) gt_core_null_object_check(game);
            return object;
        };
        u32 object = object_of();
        const u32 n = call_virtual(game, object, 0xD8u, {object}).v0;
        object = object_of();
        const Ptr<u8> p = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
        result = hByteData_set_size(game, self, n);
        if (p != 0u && n != 0u) { frame.close(); return gt_libc_memcpy(game, self->buffer, p, n); }
    }
    return result;
}

// Stores the sentinel table 0x08D74FD0 + 0xC at self. When word(source_object + 0x1C) is set, 0x08C00AD4 builds an object (from source_object + 0x14
// and that word), 0x08B35F60 / 0x08B8A4C0 work on self and it, and the node at slot - 0xC is released unless it is the sentinel.
// Answers self.
GT_FUNCTION(0x08A95718u, hByteData_to_string, Word, (Game &game, Ptr<hByteData> value, Ptr<Object_08A95718_1> source_object)) {
    {
        GT_FRAME(0x20u);
        const Ptr<hByteData> self = value;
        const Ptr<Object_08A95718_1> source = source_object;
        const Ptr<Object_08A95718_sentinel> sentinel = &g_empty_string_sentinel;
        self->method_table = address_of(sentinel->method_table);
        const u32 extra = source->extra;
        if (extra != 0u) {
            create_chars_from_bytes(game, frame.at(4u), source->f14, extra, frame.at(1u));
            const Ptr<u8> obj = word(game, frame.at(4u));
            const u32 length = gt_libc_strlen(game, obj);
            assign_chars(game, pointer_cast<u32>(self), obj, length);
            const u32 slot = word(game, frame.at(4u));
            if (slot - 0xCu != sentinel) {
                if (static_cast<s32>(exchange_and_add(game, slot - 4u, 0xFFFFFFFFu)) <= 0)
                    String_free_block(game, slot - 0xCu);
            }
        }
        return self;
    }
}

// Builds a temporary integer from -(signed byte at a0 + 0x14) and assigns it to the target a1 (released first unless it is the
// temporary), then destroys the temporary.
GT_FUNCTION(0x08A96A10u, get_negated_value, Word, (Game &game, Ptr<Object_08A96A10> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    adhoc_new_integer_object(game, address_of(temporary), 0u - static_cast<u32>(self->f14));
    if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// Builds a temporary integer from the signed byte at a0 + 0x14 and assigns it to the target a1 (released first unless it is
// the temporary), then destroys the temporary.
GT_FUNCTION(0x08A96A58u, get_integer_value_2, Word, (Game &game, Ptr<Object_08A96A58> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    adhoc_new_integer_object(game, address_of(temporary), static_cast<u32>(self->f14));
    if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

} // namespace gt::game

