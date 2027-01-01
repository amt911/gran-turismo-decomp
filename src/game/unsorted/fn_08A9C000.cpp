// Functions from 08A9C000 on, in address order.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// create_module_2(holder *out, list, bool queue) -> out: out = a new 164-byte object (hModule_construct_2 with
// 0x08CF6FDC, vtable 0x08CB6FE0, +0x38..+0xA0 cleared; func_08A924F0); queued on the list (+0x2C, under the
// lock +0x4C) in a 12-byte node holding it (func_08A92500), or else its +0xC set from hClass_the_class.
GT_FUNCTION(0x08A9C0A8u, create_module_2, Void, (Game &game, Ptr<Object_08A9C0A8> out, Ptr<Object_08A9C0A8_1> list, u32 queue_word)) {
    const u32 queue = queue_word & 0xFFu;
    GT_FRAME(0x30u);
    const Ptr<Object_089675A0> object = allocate_memory(game, 164u, 4u);
    (void)hModule_construct_2(game, pointer_cast<hModule>(object), &g_empty_symbol);
    object->method_table = methods_of_hClass;
    put(game, object + 56u, 0u);
    for (u32 offset = 60u; offset <= 160u; offset += 4u) put(game, object + offset, 0u);
    put(game, frame.at(0u), object);
    (void)func_08A924F0(game, out, frame.at(0u));
    if (queue != 0u) {
        (void)gt_libc_page_heap_heap_lock(game, list + 76u);
        const Ptr<Object_08A9C0A8_node> node = allocate_memory(game, 12u, 4u);
        if (node + 8u != 0u) (void)func_08A92500(game, address_of(node->f8), out);
        (void)ListNode_hook(game, pointer_cast<Object_089613A8>(node), address_of(list->list_head));
        (void)gt_libc_page_heap_heap_unlock(game, list + 76u);
    } else {
        const Ptr<Object_08A9C0A8_held> held = out->f0;
        if (held == 0u) (void)gt_core_null_object_check(game);
        held->class_handle = hClass_the_class(game);
    }
}

GT_FUNCTION(0x08A9C4C4u, count_second_list_entries, Word, (Game &game, Ptr<Object_08A9C4C4> self)) {
    const u32 list = self + 0x4Cu;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, list);
    const Ptr<Object_08A9C4C4_p> p = self->second_list;
    if (p == 0u) gt_core_null_object_check(game);
    const u32 begin = p->begin;
    const u32 end = p->end;
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    gt_libc_page_heap_heap_unlock(game, list);
    return count;
}

GT_FUNCTION(0x08A9C52Cu, count_first_list_entries, Word, (Game &game, Ptr<Object_08A9C52C> self)) {
    const u32 list = self + 0x4Cu;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, list);
    const Ptr<Object_08A9C52C_p> p = self->first_list;
    if (p == 0u) gt_core_null_object_check(game);
    const u32 begin = p->begin;
    const u32 end = p->end;
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    gt_libc_page_heap_heap_unlock(game, list);
    return count;
}

// 0x08A9C594 (188 B): under the lock at this+0x4C, builds a holder from `object` and appends it to the vector at +0x14 of the
// member at +0x78; the result is that of the unlock.
GT_FUNCTION(0x08A9C594u, append_string_locked, Word, (Game &game, Ptr<Object_08A9C594> self, u32 object)) {
    const u32 mutex = self + 0x4Cu;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    gt_libc_page_heap_heap_lock(game, mutex);
    const Ptr<Object_08A9C594_field> field = self->f78;
    const Ptr<Object_08B8A03C> vector = address_of(field->strings);
    if (field == 0u) gt_core_null_object_check(game);
    StringObject_make(game, &holder, object);
    const Ptr<Object_08B859C4_1> end = vector->end;
    const u32 capacity_end = vector->capacity;
    if (end == capacity_end) {
        insert_into_holder_vector(game, vector, end, &holder);
    } else {
        Ptr<Object_08B859C4_1> last = end;
        if (end != 0u) {
            Holder_copy_3(game, end, &holder);
            last = vector->end;
        }
        vector->end = last + 4u;
    }
    gt_core_holder_destroy(game, &holder);
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

// 0x08A9C7B8 (a0 = a result object, a2 = a second object): the global handle at 0x08CF6ED8 is taken through 0x08A90470 and 0x08A894C8 into a
// temporary, which is found by 0x08A8917C (with the second object and 1). When it is not found the temporary is released (0x08A5B9EC) and the
// result is returned. Else a new entry is built (0x08AA6740, 0x08AA61D8, and 0x08B7C6BC with the 0x08CB2668 string; a non-zero answer clears
// the byte at +0x14, else 0x08B7DF7C gives a count, and an array of 0x34-byte items from 0x08A5BC20 is filled through 0x08A90FE4 and 0x08A76AB4
// when the count is below 9, else 0x08AA6B80 runs). The result's word, when it is not the entry, is re-pointed (0x08A5BAD8) and the entry is
// released, the result's first word is handled with 0x08A9109C, and the temporary's word is passed to its virtual +0x11C, then the array of
// the frame is replaced (0x08C2FBF8, 0x08A5BC54 for the size) and 0x08C0DD50 runs. v0 = the result object. The callee-saved registers hold
// what the asm keeps in them (their stores land on the stack).
GT_FUNCTION(0x08A9C7B8u, load_code_from_file, Void, (Game &game, Ptr<u32> result, Ptr<Object_08A9BED4>, Ptr<u32> other)) {
    GT_FRAME(0x1070u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, temp, 0xCu);
    GT_LOCAL(Object_08AA61D8, entry, 0x18u);
    GT_LOCAL(u8, slot, 0x10u);

    func_08A90470(game, result, &g_empty_holder);
    hFileStream_new_object_for(game, address_of(temp), frame.at(0x44u));
    const Ptr<Object_08A8917C> handle = temp;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 found = open_file_stream_from_path(game, handle, other, 1u);
    if (found == 0u) {
        gt_core_holder_destroy(game, &temp);
        return;
    }

    construct_stream_entry(game, pointer_cast<Object_08AA6740>(&entry), address_of(temp));
    read_bytes_from_held_object(game, &entry, address_of(slot), 8u);
    const u32 flag = compare_string_prefix(game, &slot, text_08CB2668, 4u);
    if (flag != 0u) {
        put8(game, frame.at(0x14u), 0u);
    } else {
        const u32 count = parse_signed_current_thread(game, frame.at(0x14u), 0u, 0xAu);
        put(game, frame.at(0x40u), count);
        if (static_cast<s32>(count) >= 9) read_string_vector(game, pointer_cast<Object_08AA6908_1>(&entry));
        const Ptr<hCode> alloc = allocate_memory(game, 0x34u, 4u);
        hCode_construct_2(game, alloc, count);
        local_4 = alloc;
        Holder_copy(game, &local_8, address_of(local_4));
        if (result != address_of(local_8)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(result), local_8);
        gt_core_holder_destroy(game, &local_8);
        const Ptr<Object_08A8220C> first = *result;
        if (first == 0u) gt_core_null_object_check(game);
        load_from_stream(game, pointer_cast<hCode>(first), pointer_cast<Object_08A616DC_1>(&entry));
    }

    const Ptr<Object_08A9C7B8_handle2> handle2 = temp;
    if (handle2 == 0u) gt_core_null_object_check(game);
    const u32 method = handle2->method_table->f11C;
    call_pointer(game, method, {handle2});
    release_string_range_2(game, word(game, frame.at(0x34u)), word(game, frame.at(0x38u)));
    const u32 begin = word(game, frame.at(0x34u));
    if (begin != 0u) free_memory(game, begin);
    erase_string_key(game, frame.at(0x1Cu), word(game, frame.at(0x24u)));
    gt_core_holder_destroy(game, pointer_cast<u32>(&entry));
    gt_core_holder_destroy(game, &temp);
}

// 0x08A9C998: build a record through 0x08A9109C (or copy the one already there) and drop the temporaries.
GT_FUNCTION(0x08A9C998u, load_code_from_string, Word, (Game &game, u32, Ptr<Object_08A9C998_1> self, u32 argument_value)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u8, local_10, 0x10u);
    GT_LOCAL(Object_08AA61D8, local_18, 0x18u);
    hStringStream_new_object_for(game, address_of(local_C), argument_value);
    construct_stream_entry(game, pointer_cast<Object_08AA6740>(&local_18), address_of(local_C));
    read_bytes_from_held_object(game, &local_18, address_of(local_10), 8u);
    if (compare_string_prefix(game, &local_10, text_08CB2668, 4u) != 0u) {
        put8(game, frame.at(0x14u), 0u);
    } else {
        const u32 parsed = parse_signed_current_thread(game, frame.at(0x14u), 0u, 0xAu);
        put(game, frame.at(0x40u), parsed);
        if (static_cast<s32>(parsed) >= 9) read_string_vector(game, pointer_cast<Object_08AA6908_1>(&local_18));
        const Ptr<hCode> allocated = allocate_memory(game, 0x34u, 4u);
        // The constructor's result is dropped: the delay slot saved the raw allocation into the temporary.
        hCode_construct_2(game, allocated, parsed);
        local_4 = allocated;
        Holder_copy(game, &local_8, address_of(local_4));
        if (self != address_of(local_8)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), local_8);
        gt_core_holder_destroy(game, &local_8);
        const Ptr<hCode> existing = self->f0;
        Ptr<hCode> object = existing;
        if (object == 0u) {
            gt_core_null_object_check(game);
            object = 0u;
        }
        load_from_stream(game, object, pointer_cast<Object_08A616DC_1>(&local_18));
    }
    const Ptr<Object_08A9C998_object> object = local_C;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A9C998_vtable> vtable = object->f0;
    call_pointer(game, vtable->method, {object});
    release_string_range_2(game, word(game, frame.at(0x34u)), word(game, frame.at(0x38u)));
    const u32 begin = word(game, frame.at(0x34u));
    if (begin != 0u) free_memory(game, begin);
    erase_string_key(game, frame.at(0x1Cu), word(game, frame.at(0x24u)));
    gt_core_holder_destroy(game, pointer_cast<u32>(&local_18));
    return gt_core_holder_destroy(game, &local_C);
}

// set_value_by_key(this, key, value): gt_libc_page_heap_heap_lock(this + 0x4C); n = set_value_by_key_lower_bound(this + 0xC, key) (a lower-bound search; this + 0x10 is the end node). When n is not the end node the key string's length (the word at data - 0xC) is compared with the one of n's key (n[0x10]): gt_libc_memcmp(key data, n's key data,
// the smaller length) gives r (r, or when it is 0 the length difference, is the answer): a non-negative answer stores value at n[0x14]. Otherwise (the end node, or a negative answer) a new node comes from set_value_by_key_hinted_insert(this + 0xC, n, h) with the holder h at sp + 0xC filled by String_copy(h, key) (sp[0x10] = 0 first), its value is stored at [0x14], and
// h's string data is released (exchange_and_add(data - 4, -1), then String_free_block(data - 0xC, sp) when that is not positive; skipped when it is D_08D74FD0 + 0xC). gt_libc_page_heap_heap_unlock(this + 0x4C) ends the function.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the key being found with a non-negative answer (0x08A9CBDC bgezl: node[0x14] = value, 0x08A9CC48) never happened (every case inserted a new node), gt_libc_memcmp never returned 0 (the length difference, 0x08A9CBD8, was never the answer) and the string data was never released by String_free_block (0x08A9CC38-0x08A9CC40: its reference count was never <= 0 at 0x08A9CC20-0x08A9CC24 bgtz, which was always taken). Read from the asm only: those three paths.
GT_FUNCTION(0x08A9CB38u, set_value_by_key, Void, (Game &game, Ptr<Object_08A9CB38> self, Ptr<u32> key, Ptr<Object_08A5D460> value)) {
    GT_FRAME(0x50u);
    constexpr u32 empty = &g_empty_string_sentinel;
    const u32 holder = frame.at(0xCu);
    u32 loaded = self + 0x10u;
    gt_libc_page_heap_heap_lock(game, self + 0x4Cu);
    const Ptr<Object_08B5F174> node = set_value_by_key_lower_bound(game, address_of(self->entries), key);
    // the delay slot of the beq
    bool inserted = true;
    if (self + 0x10u != node) {
        const Ptr<Object_08838DA8_1> text = *key;
        u32 length = word(game, text - 0xCu);
        loaded = length;
        put(game, frame.at(4u), length);
        const Ptr<Object_08838DA8_1> node_text = node->entry.f0;
        const u32 node_length = word(game, node_text - 0xCu);
        put(game, frame.at(8u), node_length);
        Ptr<Object_08A9CB38_shorter> shorter = node_length < length ? frame.at(8u) : frame.at(4u);
        const u32 difference = length - node_length;
        loaded = difference;
        shorter = shorter->next;
        const u32 order = gt_libc_memcmp(game, text, node->entry.f0, shorter);
        loaded = order != 0u ? order : difference;
        if (signed_of(loaded) >= 0) {
            node->entry.key = value;  // the delay slot of the bgezl, only when taken
            inserted = false;
        }
    }
    if (inserted) {
        String_copy(game, holder, key);
        put(game, frame.at(0x10u), 0u);  // the delay slot of the jal below
        const Ptr<Object_08B5F174> fresh = set_value_by_key_hinted_insert(game, address_of(self->entries), node, holder);
        const u32 data = word(game, holder);
        loaded = data - 0xCu;
        if (data - 0xCu != empty) {
            const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
            // the delay slot of the bgtz
            if (signed_of(count) <= 0) (void)String_free_block(game, data - 0xCu);
        }
        fresh->entry.key = value;
    }
    gt_libc_page_heap_heap_unlock(game, self + 0x4Cu);
}

// 0x08A9CC80 (a0 = self, a1 = arg): fills the holders at self+0x4C and self+0x48 and drains the two temporary lists: each
// non-sentinel head gets 0x08B60804(head-4, -1) and, when that is <= 0, 0x08B8542C(node, slot).
GT_FUNCTION(0x08A9CC80u, set_resolved_path, Void, (Game &game, Ptr<Object_08A9CC80> self, u32 arg)) {
    const u32 sentinel = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    const u32 holder_a = self + 0x4Cu;
    const Ptr<u32> holder_b = address_of(self->holder_b);
    GT_LOCAL(u32, slot_a, 4u);
    GT_LOCAL(u32, slot_b, 8u);
    gt_libc_page_heap_heap_lock(game, holder_a);
    construct_fixed_string(game, address_of(slot_a));
    resolve_relative_path(game, address_of(slot_b), address_of(slot_a), arg);
    String_assign(game, holder_b, &slot_b);
    {
        const u32 head = slot_b;
        const u32 node = head - 0xCu;
        if (node != sentinel) {
            const s32 r = static_cast<s32>(exchange_and_add(game, head - 4u, 0xFFFFFFFFu));
            if (r <= 0) {
                String_free_block(game, node);
            }
        }
    }
    {
        const u32 head = slot_a;
        const u32 node = head - 0xCu;
        if (node != sentinel) {
            const s32 r = static_cast<s32>(exchange_and_add(game, head - 4u, 0xFFFFFFFFu));
            if (r <= 0) {
                String_free_block(game, node);
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, holder_a);
}

// Splits the name along its last '/' (0x08BFD224) and '.', keeps the directory and the part before the dot in one frame string
// and the extension in another, and resolves that path through 08A9C7B8 / 08A5BAD8 into a holder; when it has entries,
// 08A9C1C0 consumes them. Returns 1 when the name was already accepted (0x08A9C778) or the entry list was consumed, else 0.
// Every string temporary is released where the original releases it (empty representation 0x08D74FD0, free through 08B8542C).
GT_FUNCTION(0x08A9D2D8u, require_script_file, Word, (Game &game, Ptr<Object_08A9BED4> self, Ptr<u32> name, Ptr<Object_08A9C1C0_3> context)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, consume_argument, 0x10u);
    GT_LOCAL(u32, consume_result, 0x14u);
    GT_LOCAL(u32, resolved_object, 0x18u);
    GT_LOCAL(Object_08A9D2D8_slot_release_temp, dot_suffix, 0x1Cu);
    GT_LOCAL(Object_08A9D2D8_slot_release_temp, stem, 0x20u);
    GT_LOCAL(Object_08A5CC14, directory, 0x24u);
    GT_LOCAL(Object_08A9D2D8_slot_release_temp, prefixed_name, 0x28u);
    GT_LOCAL(Object_08A5CC14, empty_copy, 0x2Cu);
    GT_LOCAL(Object_08B8D8B4_1, path, 0x30u);
    GT_LOCAL(Object_08B89054, stem_path, 0x34u);
    GT_LOCAL(Object_08B8D8B4_1, base_name, 0x38u);
    GT_LOCAL(Object_08A9D2D8_slot_release_temp, extension, 0x3Cu);
    GT_LOCAL(Object_08A5BAD8, holder, 0x40u);
    GT_LOCAL(Object_08A9D2D8_slot_release_temp, candidate, 0x4Cu);
    const u32 empty_rep = &g_empty_string_sentinel;
    auto release_temp = [&](Ptr<Object_08A9D2D8_slot_release_temp> slot) {
        const u32 data = slot->f0;
        const u32 header = data - 0xCu;
        if (header == empty_rep) return;
        if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
        String_free_block(game, header);
    };

    const u32 object = context->f0;  // read before the null check, which only reports
    if (object == 0u) gt_core_null_object_check(game);
    if (get_live_attached_object(game, object) == 0u) {
        const u32 current = context->f0;
        if (current == 0u) gt_core_null_object_check(game);
        set_attached_object(game, current, self->attached_object);
    }
    if (call_method_by_key(game, self, name, context) != 0u) {
        return 1u;
    }

    // a copy of the "empty" name and one of the caller's name
    const Ptr<u32> empty_value = get_thread_object_data(game);
    String_copy(game, pointer_cast<Object_08B88F44>(&empty_copy), empty_value);
    String_copy(game, pointer_cast<Object_08B88F44>(&path), name);
    if (is_absolute_path(game, name) == 0u) {
        const Ptr<u32> prefix = get_thread_object_data(game);
        concatenate_strings(game, address_of(prefixed_name), prefix, name);
        String_assign(game, &path.f0, &prefixed_name.f0);
        release_temp(&prefixed_name);
    }

    // The last '/' (0xFFFFFFFF when absent) splits directory from base name.
    const u32 slash = find_last_char_2(game, &path.f0, 0x2Fu, 0xFFFFFFFFu);
    u32 start = 0u;
    if (slash != 0xFFFFFFFFu) {
        start = slash + 1u;
        construct_substring(game, pointer_cast<Object_08B8D96C>(&directory), &path, 0u, start);
        set_current_thread_directory(game, &directory);
        release_temp(pointer_cast<Object_08A9D2D8_slot_release_temp>(&directory));
    }
    construct_substring(game, pointer_cast<Object_08B8D96C>(&stem_path), &path, 0u, start);
    if (word(game, path.f0 - 0xCu) < start) {
        throw_out_of_range(game, text_08CB2680);  // std::__throw_out_of_range: does not return
        return 0u;
    }

    // The first '.' of the base name splits it from the extension.
    construct_substring(game, pointer_cast<Object_08B8D96C>(&base_name), &path, start, 0xFFFFFFFFu);
    extension.f0 = empty_rep + 0xCu;
    const u32 dot = find_last_char_2(game, &base_name.f0, 0x2Eu, 0xFFFFFFFFu);
    if (dot == 0xFFFFFFFFu) {
        append_byte_string_in_place(game, &stem_path, pointer_cast<Object_08B89054_1>(&base_name));
    } else {
        construct_substring(game, pointer_cast<Object_08B8D96C>(&stem), &base_name, 0u, dot);
        append_byte_string_in_place(game, &stem_path, pointer_cast<Object_08B89054_1>(&stem));
        release_temp(&stem);
        if (word(game, base_name.f0 - 0xCu) < dot) {
            throw_out_of_range(game, text_08CB2680);  // does not return
            return 0u;
        }
        construct_substring(game, pointer_cast<Object_08B8D96C>(&dot_suffix), &base_name, dot, 0xFFFFFFFFu);
        String_assign(game, &extension.f0, &dot_suffix.f0);
        release_temp(&dot_suffix);
    }

    func_08A90470(game, &holder.core, &g_empty_holder);

    // With an extension, compare it with the text at 08CB2698; a non-zero answer skips the second name.
    u32 comparison = 0u;
    bool compared = false;
    if (word(game, extension.f0 - 0xCu) != 0u) {
        String_from_text(game, frame.at(0xCu), text_08CB2698, frame.at(7u));
        const Ptr<Object_08838DA8_1> extension_text = extension.f0;
        const Ptr<Object_08838DA8_1> expected_text = word(game, frame.at(0xCu));
        const u32 extension_length = word(game, extension_text - 0xCu);
        put(game, frame.at(0x44u), extension_length);
        const u32 expected_length = word(game, expected_text - 0xCu);
        put(game, frame.at(0x48u), expected_length);
        // the shorter of the two lengths, read back from the frame
        const Ptr<Object_08A9D2D8_pick> shorter = expected_length < extension_length ? frame.at(0x48u) : frame.at(0x44u);
        const u32 length_difference = extension_length - expected_length;
        const u32 order = gt_libc_memcmp(game, extension_text, expected_text, shorter->length);
        comparison = order != 0u ? order : length_difference;
        compared = true;
        if (expected_text - 0xCu != empty_rep) {
            if (static_cast<s32>(exchange_and_add(game, expected_text - 4u, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, expected_text - 0xCu);
        }
    }

    if (!compared || comparison == 0u) {
        String_copy(game, pointer_cast<Object_08B88F44>(&candidate), pointer_cast<u32>(&stem_path));
        String_append_text(game, pointer_cast<Object_08BEED1C>(&candidate), text_08CB2698, 4u);
        load_code_from_file(game, &resolved_object, self, &candidate.f0);
        gt_core_holder_reset(game, &holder, resolved_object);
        gt_core_holder_destroy(game, &resolved_object);
        release_temp(&candidate);
    }

    u32 consumed = 0u;
    const Ptr<Object_08A9D2D8_resolved> resolved = holder.core;
    if (resolved != 0u) {
        const Ptr<Object_08A9D2D8_entries> entries = resolved->entries;
        if (entries == 0u) gt_core_null_object_check(game);
        if ((static_cast<s32>(entries->f20 - entries->begin) >> 2) != 0) {
            Holder_make_empty(game, address_of(consume_argument));
            run_function_with_receiver(game, address_of(consume_result), self, &holder.core, context, address_of(consume_argument), 0u, 0u);
            gt_core_holder_destroy(game, &consume_result);
            gt_core_holder_destroy(game, &consume_argument);
            consumed = 1u;
        }
    }
    gt_core_holder_destroy(game, &holder.core);
    release_temp(&extension);
    release_temp(pointer_cast<Object_08A9D2D8_slot_release_temp>(&base_name));
    release_temp(pointer_cast<Object_08A9D2D8_slot_release_temp>(&stem_path));
    release_temp(pointer_cast<Object_08A9D2D8_slot_release_temp>(&path));
    set_current_thread_directory(game, &empty_copy);
    release_temp(pointer_cast<Object_08A9D2D8_slot_release_temp>(&empty_copy));
    return consumed;
}

GT_FUNCTION(0x08A9D890u, require_script, Word, (Game &game, Ptr<Object_08A9BED4> self, Ptr<u32> name, Ptr<Object_08A9C1C0_3> context)) {
    GT_FRAME(0x10u);
    return require_script_file(game, self, name, context);
}

// 0x08A9D8AC (a0 = the key, a1 = the object, a2 = the value): under the object's +0x4C lock, 0x08A76AB4(key,
// 0x08CF6ED8) and 0x08A7BFD0(object's word at +0x38, key, value) (asserted at 0x08CB2570); v0 = the key after the lock
// releases.
GT_FUNCTION(0x08A9D8ACu, get_value_by_key_locked, Void, (Game &game, Ptr<u32> key, Ptr<Object_08A9BED4> object, u32 value)) {
    GT_FRAME(0x20u);
    const u32 lock = object + 0x4Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    Holder_copy(game, key, &g_empty_holder);
    const Ptr<Object_08808D54> member = object->named_values;
    if (member == 0u) gt_core_null_object_check(game);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(member), key, value);
    gt_libc_page_heap_heap_unlock(game, lock);
}

// import_module_by_key(self, key, target): looks key up (get_value_by_key_locked(&found, self, name) over a fresh name); a hit is handed
// to add_missing_entries_from_value(target object, &found, 0x08CF6FA0, 0x08CF6FDC) and returns 1. Otherwise creates a 0x38-byte entry
// (allocate_memory / hModule_construct), and if require_script(self, key, &found) accepts it, registers it (set_value_by_object_name),
// collects its members into a stack tree (insert_entries_under_lock) and passes each node's +0x10 / +0x14 to target->slot 0x110;
// returns 1 then, 0 when not accepted. Null objects go to gt_core_null_object_check(0x08CB2570) first.
GT_FUNCTION(0x08A9D93Cu, import_module_by_key, Word, (Game &game, Ptr<Object_08A9BED4> self, u32 key, Ptr<Object_08A9D93C_2> target)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69654, name, 8u);
    GT_LOCAL(Object_08A5BAD8, found, 0xCu);
    const auto checked = [&](u32 object) {
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    set_interned_name(game, &name, key);
    get_value_by_key_locked(game, &found.core, self, address_of(name));
    u32 result = 1u;
    if (found.core != 0u) {
        const Ptr<Object_08808D54> object = checked(target->f0);
        add_missing_entries_from_value(game, object, pointer_cast<Object_08A7E99C_1>(&found), &g_all_marker_symbol, &g_empty_symbol);
    } else {
        const Ptr<hModule> entry = allocate_memory(game, 0x38u, 4u);
        hModule_construct(game, entry, &name.name);
        local_0 = entry;
        Holder_copy(game, &local_4, address_of(local_0));
        gt_core_holder_reset(game, &found, local_4);
        gt_core_holder_destroy(game, &local_4);
        result = 0u;
        if (require_script(game, self, key, pointer_cast<Object_08A9C1C0_3>(&found)) != 0u) {
            set_value_by_object_name(game, self, pointer_cast<Object_08A9BED4_2>(&found));
            const u32 owner = found.core;
            const u32 tree = frame.at(0x10u);
            const u32 header = frame.at(0x14u);
            put(game, frame.at(0x24u), 0u);
            put(game, header, 0u);
            put(game, frame.at(0x18u), 0u);
            put(game, frame.at(0x1Cu), header);
            put(game, frame.at(0x20u), header);
            insert_entries_under_lock(game, checked(owner), tree);
            for (u32 node = word(game, frame.at(0x1Cu)); node != header; node = tree_increment(game, node)) {
                const u32 object = checked(target->f0);
                call_virtual(game, object, 0x110u, {object, node + 0x10u, node + 0x14u});
            }
            erase_subtree(game, tree, word(game, frame.at(0x18u)));
            result = 1u;
        }
    }
    gt_core_holder_destroy(game, &found.core);
    Symbol_release(game, &name.name);
    return result;
}

// 0x08A9DD14 (a0 = an argument): 0x08A9DCB0(0) gives a word that goes to the frame, 0x08A5BAB8(a0, frame); when the byte
// at +0x7C of a second 0x08A9DCB0(0) is zero, 0x08A9C340(that object).
GT_FUNCTION(0x08A9DD14u, acquire_initialized_instance, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    local_0.f0 = get_or_forget_instance(game, 0u);
    gt_core_holder_copy_2(game, self, &local_0);
    const Ptr<Object_08A9DD14_object> object = get_or_forget_instance(game, 0u);
    if (object->is_initialized != 0u) return;
    initialize_once(game, get_or_forget_instance(game, 0u));
}

// 0x08AEED10 (a0, a1, a2, a3, t0, t1, t2): under the semaphore at global +0x4F4 (locked with (sema, 1, 0)) the seven
// arguments are stored at entry `global +0x500 + (index << 5)` of a 32-byte record ring whose length is the word at +0x504,
// with a zero closing word; the index (+0x508) wraps, the counter at +0x510 is bumped, the semaphore at +0x4F8 is signalled
// and the one at +0x4F0 last, whose result is v0. A zero ring length makes the original break (div by zero).
// 0x08A9DFEC (a0 = this): stores the vtable at 0, tells 0x08A9DCB0(1), releases +0x78, +0x74, +0x4C, then the allocator
// blocks at +0x48 and +0x44 (each unless it is the empty sentinel 0x08D74FD0; 0x08B8542C takes the block with sp+1 or sp as
// its second argument), the handles at +0x40, +0x3C, +0x38, +0x34, then +0x2C and +0x24, the pair at +0xC (+0x14 as the
// second argument), and finally this to 0x08A5BB5C.
GT_FUNCTION(0x08A9DFECu, destroy_object_with_mutex_and_lists, Word, (Game &game, Ptr<Object_08A9CEFC> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD48C0;
    get_or_forget_instance(game, 1u);
    gt_core_holder_destroy(game, self + 0x78u);
    gt_core_holder_destroy(game, self + 0x74u);
    LightMutex_delete_mutex(game, self + 0x4Cu);
    const u32 first = word(game, self + 0x48u);
    if (first - 0xCu != &g_empty_string_sentinel) {
        const u32 answer = exchange_and_add(game, first - 4u, 0xFFFFFFFFu);
          // set in the branch's delay slot, taken or not
        if (static_cast<s32>(answer) <= 0)
            String_free_block(game, first - 0xCu);
    }
    const u32 second = word(game, self + 0x44u);
    if (second - 0xCu != &g_empty_string_sentinel) {
        const u32 answer_2 = exchange_and_add(game, second - 4u, 0xFFFFFFFFu);
          // set in the branch's delay slot, taken or not
        if (static_cast<s32>(answer_2) <= 0)
            String_free_block(game, second - 0xCu);
    }
    gt_core_holder_destroy(game, self + 0x40u);
    gt_core_holder_destroy(game, self + 0x3Cu);
    gt_core_holder_destroy(game, self + 0x38u);
    gt_core_holder_destroy(game, address_of(self->core_holder));
    destroy_list_nodes(game, self + 0x2Cu);
    free_list_nodes_3(game, address_of(self->list_head));
    destroy_string_subtree(game, address_of(self->string_tree), self->string_tree.subtree);
    return func_08A5BB5C(game, address_of(self->method_table));
}

// Constructor: the base constructor with the same argument, then the vtable at +0, the given value at +0x20 and +0x24 cleared.
GT_FUNCTION(0x08A9E138u, Class_08CD48E0_construct_2, Void, (Game &game, Ptr<Object_08A9E0F4> self, Ptr<u32> value)) {
    {
        GT_FRAME(0x10u);
        func_08A9E820(game, pointer_cast<Object_08A9E820>(self));
        self->method_table = methods_08CD48E0;
        self->text_buffer = value;
        self->cursor = 0u;
    }
}

// Reads the next word of the cursor at +0x24 and advances it.
GT_FUNCTION(0x08A9E17Cu, func_08A9E17C, Word, (Game &game, Ptr<Object_08A9E0F4> self)) {
    const Ptr<Object_08A9E17C_cursor> cursor = self->cursor;
    self->cursor = cursor + 0x4u;
    return cursor->f0;
}

// va_arg of a 64-bit value: aligns the cursor at +0x24 to 8 and reads it.
GT_FUNCTION(0x08A9E190u, Class_08CD48E0_read_next_double_word, DoubleWord, (Game &game, Ptr<Object_08A9E0F4> self)) {
    const Ptr<Object_08A9E190_cursor> cursor = (self->cursor + 7u) & ~7u;
    self->cursor = address_of(cursor->next_cursor);
    return pair(cursor->low, cursor->high);
}

// Class_08CD48E0_read_next_double_word with other constants:
GT_FUNCTION(0x08A9E1E4u, Class_08CD48E0_read_next_double_word_2, DoubleWord, (Game &game, Ptr<Object_08A9E0F4> self)) {
    const Ptr<Object_08A9E1E4_cursor> cursor = (self->cursor + 7u) & ~7u;
    self->cursor = address_of(cursor->f8);
    return pair(cursor->low, cursor->high);
}

GT_FUNCTION(0x08A9E204u, func_08A9E204, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08A9E2A4u, append_formatted_value, Word, (Game &game, Ptr<Object_08A9E2A4> self, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB26FC, value);
    const u32 owner = self->owner;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    String_append_text(game, owner, &temp, measured);
    return self;
}

// 0x08A9E358 (a0 = self, a1 = byte): appends the byte to the string object at self+0x20 (its data pointer at +0,
// size at -0xC, capacity at -8): grown through 0x08B864EC to size+1 when the capacity is short or the word at -4 is
// positive; the byte goes at the old end and a zero-like byte from 0x08CB7430 at the new end. v0 = self.
GT_FUNCTION(0x08A9E358u, append_byte_3, Word, (Game &game, Ptr<Object_08A9E358> self, u32 byte)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A9E358_string> string = self->string_object;
    Ptr<u8> data = string->f0;
    u32 size = word(game, data - 0xCu);
    const u32 need = size + 1u;
    const u32 capacity = word(game, data - 8u);
    if (capacity < need || static_cast<s32>(word(game, data - 4u)) > 0) {
        reserve_byte_string_capacity(game, pointer_cast<u32>(string), need);
        data = string->f0;
        size = word(game, data - 0xCu);
    }
    data[size] = byte;
    put(game, data - 4u, 0u);
    put(game, data - 0xCu, need);
    data[need] = g_narrow_string_terminator;
    return self;
}

GT_FUNCTION(0x08A9E428u, append_formatted_signed_byte, Word, (Game &game, Ptr<Object_08A9E428> self, u32 input_value, u32, u32, u32, u32, u32, u32)) {
    u32 value = static_cast<u32>(static_cast<s8>(input_value));
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2700, value);
    const u32 owner = self->owner;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    String_append_text(game, owner, &temp, measured);
    return self;
}

GT_FUNCTION(0x08A9E484u, append_uint8, Word, (Game &game, Ptr<Object_08A9E484> self, u32 value_word, u32, u32, u32, u32, u32, u32)) {
    u32 value = value_word & 0xFFu;
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2704, value);
    const u32 owner = self->f20;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    String_append_text(game, owner, &temp, measured);
    return self;
}

GT_FUNCTION(0x08A9E4E0u, append_int16, Word, (Game &game, Ptr<Object_08A9E4E0> self, u32 input_value, u32, u32, u32, u32, u32, u32)) {
    u32 value = static_cast<u32>(static_cast<s16>(input_value));
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2700, value);
    const u32 owner = self->owner;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    String_append_text(game, owner, &temp, measured);
    return self;
}

GT_FUNCTION(0x08A9E53Cu, append_uint16, Word, (Game &game, Ptr<Object_08A9E53C> self, u32 value_word, u32, u32, u32, u32, u32, u32)) {
    u32 value = value_word & 0xFFFFu;
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2704, value);
    const u32 owner = self->f20;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    String_append_text(game, owner, &temp, measured);
    return self;
}

GT_FUNCTION(0x08A9E598u, append_int32, Word, (Game &game, Ptr<Object_08A9E598> self, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2700, value);
    const u32 owner = self->owner;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    String_append_text(game, owner, &temp, measured);
    return self;
}

GT_FUNCTION(0x08A9E5F4u, append_uint32, Word, (Game &game, Ptr<Object_08A9E5F4> self, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2704, value);
    const u32 owner = self->owner;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    String_append_text(game, owner, &temp, measured);
    return self;
}

// 0x08A9E650 (a0 = object): formats the constant string 0x08CB2708 into a 0x30-byte frame buffer, then
// 0x08BEED1C(word(a0 + 0x20), buffer, length). v0 = a0.
GT_FUNCTION(0x08A9E650u, append_first_fixed_text, Word, (Game &game, Ptr<Object_08A9E650> self, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    gt_libc_sprintf(game, address_of(local_0), text_08CB2708);
    const u32 member = self->member;
    const u32 length = gt_libc_strlen(game, address_of(local_0));
    String_append_text(game, member, &local_0, length);
    return self;
}

// 0x08A9E6A8: the same shape as 0x08A9E650 with the constant string 0x08CB2710.
GT_FUNCTION(0x08A9E6A8u, append_second_fixed_text, Word, (Game &game, Ptr<Object_08A9E6A8> self, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    gt_libc_sprintf(game, address_of(local_0), text_08CB2710);
    const u32 member = self->member;
    const u32 length = gt_libc_strlen(game, address_of(local_0));
    String_append_text(game, member, &local_0, length);
    return self;
}

// 0x08A9E700 (a0 = this): 0x08B70F28(this) answers a pair (v0, v1) handed to 0x08B3767C(sp, 0x20, 0x08CB2718, a3, v0, v1);
// the text 0x08B35F60 formats from sp goes to the member at +0x20 through 0x08BEED1C(member, sp, text). v0 = this.
GT_FUNCTION(0x08A9E700u, append_formatted_float, Word, (Game &game, Ptr<Object_08A9E700> self, float value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    const u64 pair = float_to_double(game, value);
    gt_libc_snprintf(game, address_of(local_0), 0x20u, text_08CB2718, 0u, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    const u32 member = self->member;
    const u32 text = gt_libc_strlen(game, address_of(local_0));
    String_append_text(game, member, &local_0, text);
    return self;
}

// 0x08A9E768: format into a 0x40-byte local (fmt 0x08CB2720, with format_value/repeated_value passed on), read this->+0x20 as the
// object, get the result of 0x08B35F60 on the local, then pass both to 0x08BEED1C; v0 = this.
GT_FUNCTION(0x08A9E768u, append_formatted_words, Word, (Game &game, Ptr<Object_08A9E768> self, u32, u32 format_value, u32 repeated_value, u32, u32, u32, u32)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u8, local_0, 0u);
    gt_libc_snprintf(game, address_of(local_0), 0x40u, text_08CB2720, repeated_value, format_value, repeated_value);
    const u32 object = self->f20;
    const u32 value = gt_libc_strlen(game, address_of(local_0));
    String_append_text(game, object, &local_0, value);
    return self;
}

// 0x08A9E7CC (a0 = object, a1 = text): length = strlen(a1); then 0x08BEED1C(word(a0 + 0x20), a1, length). v0 = a0.
GT_FUNCTION(0x08A9E7CCu, append_c_string_2, Word, (Game &game, Ptr<Object_08A9E7CC> self, Ptr<u8> text)) {
    GT_FRAME(0x10u);
    const u32 member = self->member;
    const u32 length = gt_libc_strlen(game, text);
    String_append_text(game, member, text, length);
    return self;
}

GT_FUNCTION(0x08A9E820u, func_08A9E820, Void, (Game &game, Ptr<Object_08A9E820> self)) {
    constexpr u32 kVtable4918 = methods_08CD4918;
    {
        self->method_table = kVtable4918;
    }
    self->f1C = 0u;
}

GT_FUNCTION(0x08A9E834u, func_08A9E834, Word, (Game &game, Ptr<Object_08A9E834> self)) {
    self->method_table = methods_08CD4918;
    self->f1C = 0u;
    return methods_08CD4918;
}

// func_08A9E848 / func_08A9E820(this): the vtable (and, for the second, a cleared word at +0x1C).
GT_FUNCTION(0x08A9E848u, func_08A9E848, Word, (Game &game, Ptr<u32> self)) {
    constexpr u32 kVtable4918 = methods_08CD4918;
    *self = kVtable4918;
    return kVtable4918;
}

// func_08A9E848 with other constants:
GT_FUNCTION(0x08A9E858u, Class_08CD4918_destroy, Word, (Game &game, Ptr<Object_08A9E834> self)) {
    constexpr u32 kVtable4918 = methods_08CD4918;
    self->method_table = kVtable4918;
    return kVtable4918;
}

GT_FUNCTION(0x08A9E868u, Class_08CD4918_destroy_and_free, Void, (Game &game, Ptr<Object_08A9E834> self)) {
    self->method_table = methods_08CD4918;
    operator_delete(game, self);
}

// func_08B52814 with other constants:
GT_FUNCTION(0x08A9E878u, func_08A9E878, Word, (Game &, Ptr<Object_08A9E834>, Ptr<Object_08A9E834>, u32 returned_value)) {
    return returned_value;
}

GT_FUNCTION(0x08A9E880u, parse_decimal_number_2, Word, (Game &game, Ptr<Object_08A9E880> cursor_slot)) {
    u32 cursor = cursor_slot->cursor;
    u32 digit = (static_cast<u32>(static_cast<s8>(*Ptr<u8>{cursor})) - 0x30u) & 0xFFu;
    u32 value = 0u;
    if (digit < 10u) {
        ++cursor;
        for (;;) {
            const u32 next = (static_cast<u32>(static_cast<s8>(*Ptr<u8>{cursor})) - 0x30u) & 0xFFu;
            value = digit + value * 10u;
            digit = next;
            if (!(digit < 10u)) break;
            ++cursor;
        }
    }
    const u32 result = value;
    cursor_slot->cursor = cursor;
    return result;
}

// Copies the word at +8 to +4 and returns 0.
GT_FUNCTION(0x08A9E8D8u, func_08A9E8D8, Word, (Game &game, Ptr<Object_08A9E8D8> self)) {
    const u32 value = self->f8;
    self->f4 = value;
    return 0u;
}

// parse_prefixed_uint64(const char *text, char **end) -> the 64-bit number in text (parse_uint64), its base from the
// prefix: 0x / 0X hex, 0b / 0B binary, 0 octal, else decimal; 0 for the marker byte 2.
GT_FUNCTION(0x08A9F9CCu, parse_prefixed_uint64, DoubleWord, (Game &game, Ptr<Object_08838DA8_1> text, Ptr<u32> end)) {
    const auto at = [&](u32 i) { return s8_at(game, text + i); };
    const s32 first = at(0u);
    if (first == 2) {
        return pair(0u, 0u);
    }
    Ptr<Object_08838DA8_1> from = text;
    u32 base = 10u;
    if (first == '0') {
        const s32 second = at(1u);
        const auto digit = static_cast<u32>(at(2u));
        if (second == 'x' || second == 'X') {
            if (digit - 48u < 10u || digit - 65u < 6u || digit - 97u < 6u) from = text + 2u, base = 16u;
        } else if (second == 'b' || second == 'B') {
            if (digit - 48u < 2u) from = text + 2u, base = 2u;
        } else if (static_cast<u32>(second - 48) < 8u) {
            from = text + 1u, base = 8u;
        }
    }
    return parse_uint64(game, pointer_cast<s8>(from), end, base);
}

// 0x08A9FB90 (a0 = a string, a1 = the output of 0x08B7E4CC): 0 for a null string; 1 when the string does not start with the
// prefix at 0x08CB278C; 0 when it does not start with the prefix at 0x08CB2794; otherwise the number after the prefix is
// read by 0x08B7E4CC in the base the text gives (0x, 0X hex; 0b, 0B binary; a leading 0 octal; else decimal), and the result is
// whether that read succeeded.
GT_FUNCTION(0x08A9FB90u, parse_prefixed_number, Word, (Game &game, Ptr<Object_08838DA8_1> text, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (text != 0u) {
        if (compare_string_prefix(game, pointer_cast<u8>(text), text_08CB278C, 4u) == 0u) {
            result = 1u;
        } else if (compare_string_prefix(game, pointer_cast<u8>(text), text_08CB2794, 4u) != 0u) {
            u32 base = 10u;
            Ptr<Object_08838DA8_1> digits = text;
            if (static_cast<u32>(s8_at(game, text)) == 0x30u) {
                const u32 second = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (text + 1u)))));
                digits = text + 1u;
                if (second == 0x78u || second == 0x58u) {
                    const u32 third = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (text + 2u)))));
                    const bool hex_digit = (third - 0x30u) < 10u || (third - 0x41u) < 6u || (third - 0x61u) < 6u;
                    digits = hex_digit ? Ptr<Object_08838DA8_1>(text + 2u) : text;
                    if (hex_digit) base = 16u;
                } else if (second == 0x62u || second == 0x42u) {
                    const u32 third = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (text + 2u)))));
                    if ((third - 0x30u) < 2u) {
                        digits = text + 2u;
                        base = 2u;
                    } else {
                        digits = text;
                    }
                } else if ((second - 0x30u) < 8u) {
                    base = 8u;
                } else {
                    digits = text;
                }
            }
            result = parse_unsigned_current_thread(game, pointer_cast<s8>(digits), out, base) != 0u ? 1u : 0u;
        }
    }
    return result;
}

// parse_unsigned_with_radix(text, char **end) -> the integer parse_unsigned_current_thread parses with the base its prefix gives: "0x"/"0X"
// + hex digit (16), "0b"/"0B" + binary digit (2), "0" + octal digit (8), else 10; 0 for an empty text.
GT_FUNCTION(0x08A9FCD8u, parse_unsigned_with_radix, Word, (Game &game, Ptr<Object_08838DA8_1> text, Ptr<u32> end)) {
    auto at = [&](u32 i) { return static_cast<u32>(s8_at(game, text + i)); };
    const u32 first = at(0u);
    if (first == 0u) {
        return 0u;
    }
    Ptr<Object_08838DA8_1> start = text;
    u32 base = 10u;
    if (first == '0') {
        const u32 second = at(1u);
        if (second == 'x' || second == 'X') {
            const u32 d = at(2u);
            if (d - '0' < 10u || d - 'A' < 6u || d - 'a' < 6u) start = text + 2u, base = 16u;
        } else if (second == 'b' || second == 'B') {
            if (at(2u) - '0' < 2u) start = text + 2u, base = 2u;
        } else if (second - '0' < 8u) {
            start = text + 1u, base = 8u;
        }
    }
    return parse_unsigned_current_thread(game, pointer_cast<s8>(start), end, base);
}

} // namespace gt::game
