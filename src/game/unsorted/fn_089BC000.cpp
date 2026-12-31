// Functions from 089BC000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089BCC48u, func_089BCC48, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_mnode_map_root;
    StringTree_erase_subtree(game, &g_mnode_property_map, argument_value);
}

GT_FUNCTION(0x089BCC98u, func_089BCC98, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_mnode_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089BCE00u, func_089BCE00, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_mnode_property_map(game);
    }
    func_089BCCDC(game, object);
}

// 0x089BA9B4(self) builds a string at frame[4]; when it answered, 0x089BCE20(&frame[4], self, answer, 0x08CA5DA4) sets it,
// 0x089BAF40(self, &frame[4]) consumes it, and the string it left is released when it is not the shared empty body 0x08D74FD0
// (one reference dropped by 0x08B60804, the body freed by 0x08B8542C when that was the last).
GT_FUNCTION(0x089BCF5Cu, lookup_by_ancestor_path, Void, (Game &game, Ptr<Object_08808D54> self)) {
    {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_4, 4u);
        const Ptr<Object_08808D54> built = find_flagged_ancestor(game, self);
        if (built != 0u) {
            build_node_path(game, &local_4, self, built, table_08CA5DA4);
            mNode_set_alias_name(game, self, &local_4);
            const u32 value = local_4;
            const u32 body = value - 0xCu;
            if (body != &g_empty_string_sentinel) {
                const u32 references = exchange_and_add(game, value - 4u, 0xFFFFFFFFu);
                if (static_cast<s32>(references) <= 0) String_free_block(game, body);
            }
        }
    }
}

// 089BCFF0: with object's +0x3C object carrying a +4 word, one call on the object; else two calls, the second with the sp buffer.
GT_FUNCTION(0x089BCFF0u, make_path_or_name_string, Word, (Game &game, Ptr<u32> self, Ptr<Object_089BCFF0_1> object)) {
    constexpr u32 kTable = text_08CA5DA8;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08808D54> obj = object->f3C;
        if (obj != 0u && obj->f4 != 0u) {
            build_node_path(game, self, obj, 0u, kTable);
        } else {
            const u32 found = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(object));
            String_from_text(game, pointer_cast<Object_08B85EB8>(self), found, frame.at(0));
        }
    }
    return self;
}

GT_FUNCTION(0x089BD168u, mNode_clear_and_detach_object, Void, (Game &game, Ptr<Object_089675A0> self)) {
    u32 block;
    {
        GT_FRAME(0x10u);
        hModule_clear_and_detach_object(game, self);
        if (const u32 object = word(game, self + 0x40u); object != 0u) gt_core_object_release_weak(game, object);
        block = word(game, self + 0x5Cu);
        put(game, self + 0x40u, 0u);
        if (block == 0u) return;
        (void)destroy_tree_nodes(game, block, Ptr<Object_08BFEDA4>(block)->f8);
    }
    free_memory(game, block);
}

// Widget initialization with argument x: the first time (flag 0x80 of +0x60) releases the cached object +0x40 and runs virtual +0x148;
// every item runs virtual +0x160; then, the first time and with flag 4, fires the script event "onInitialize" with x.
GT_FUNCTION(0x089BD330u, mNode_run_initialize_event, Void, (Game &game, Ptr<Object_08968668> self, u32 x)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const bool initialized = ((self->flags >> 7) & 1u) != 0u;
    if (!initialized) {
        const u32 cached = self->f40;
        self->flags |= 0x80u;
        if (cached != 0u) gt_core_object_release_weak(game, cached);
        self->f40 = 0u;
        call_virtual(game, self, 0x148u, {self, x});
    }
    for (Ptr<Object_089BD330_group> group = self->group_list; group != 0u; group = group->next) {
        for (Ptr<Object_089BD330_item> item = group->item; item != 0u; item = item->next) {
            call_virtual(game, item, 0x160u, {item, x});
        }
    }
    if (initialized || (self->flags & 4u) == 0u) return;

    GT_LOCAL(u32, handler, 0xCu);
    GT_LOCAL(Object_08A69B3C, key, 8u);
    Holder_make_empty(game, address_of(handler));
    Symbol_from_text(game, &key, text_08CA5DAC);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), address_of(handler), address_of(key));
    Symbol_release(game, &key.symbol);
    if (handler != 0u) {
        GT_LOCAL(u32, result, 0x10u);
        GT_LOCAL(Object_08A5BAD8, values, 0x14u);
        GT_LOCAL(u32, made, 4u);
        Holder_make_empty(game, address_of(result));
        Holder_make_empty(game, address_of(values));
        local_0 = x;
        Holder_copy_2(game, address_of(made), address_of(local_0));
        gt_core_holder_reset(game, &values, made);
        gt_core_holder_destroy(game, &made);
        const Ptr<Object_089BD330_object> object = handler;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089BD330_table> table = object->table;
        const u32 method = table->method;
        low_word_before(game, table);
        high_word_before(game, method);
        call_address(game, method, {object, address_of(result), 1u, address_of(values)});
        gt_core_holder_destroy(game, &values.core);
        gt_core_holder_destroy(game, &result);
    }
    gt_core_holder_destroy(game, &handler);
}

// resolve_cached_live_target(this) -> the live object (its +0x4 set) this resolves to, cached in +0x40 (retained): none
// when virtual +0x184 says so; this itself when virtual +0x180 holds, else the parent's (+0x4C, recursively).
GT_FUNCTION(0x089BD4DCu, resolve_cached_live_target, Word, (Game &game, Ptr<Object_089BD4DC> self)) {
    GT_FRAME(0x10u);
    if (call_pointer(game, self->method_table->f184, {self}).v0 != 0u) {
        return 0u;
    }
    auto store_cached = [&](Ptr<Object_089BD4DC_cached> object) {
        if (object != 0u) (void)gt_core_object_retain_weak(game, object);
        if (const Ptr<Object_089BD4DC_cached> old = self->cached_target; old != 0u) (void)gt_core_object_release_weak(game, old);
        self->cached_target = object;
    };
    const Ptr<Object_089BD4DC_cached> cached = self->cached_target;
    if (cached == 0u || cached->f4 == 0u) {
        if (call_pointer(game, self->method_table->f180, {self}).v0 != 0u) {
            store_cached(pointer_cast<Object_089BD4DC_cached>(self));
        } else if (const u32 parent = self->parent; parent != 0u) {
            store_cached(resolve_cached_live_target(game, parent));
        }
    }
    const Ptr<Object_089BD4DC_cached> result = self->cached_target;
    return result != 0u && result->f4 != 0u ? result.address : 0u;
}

GT_FUNCTION(0x089BD5D4u, func_089BD5D4, Word, (Game &game, u32 self)) {
    return resolve_cached_live_target(game, self);
}

GT_FUNCTION(0x089BD5DCu, get_found_object_word, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089BD5DC_found> found = func_089BD5D4(game, self);
    return found != 0u ? u32(found->f14C) : 0u;
}

// resolve_translation_lookup_target(this) -> this when the virtual +0x184(this) is non-zero; else func_08965CE0(resolve_cached_live_target(this)) (tail call) or 0.
GT_FUNCTION(0x089BD608u, resolve_translation_lookup_target, Word, (Game &game, Ptr<Object_08968668> self)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        if (call_pointer(game, self->method_table->f184, {self}).v0 != 0u) {
            return self;
        }
        value = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
    }
    if (value == 0u) {
        return 0u;
    }
    return func_08965CE0(game, value);
}

GT_FUNCTION(0x089BD660u, func_089BD660, Word, (Game &game, Ptr<Object_08968668> self)) {
    return resolve_translation_lookup_target(game, self);
}

// Results of passed-through calls: get_live_target_word (the word at +0x14C of resolve_cached_live_target's result, 0 for
// null), get_entry_member_0c (func_0894CF40's result + 12).
GT_FUNCTION(0x089BD668u, get_live_target_word, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089BD668_found> found = resolve_cached_live_target(game, self);
    return found != 0u ? u32(found->target_word) : 0u;
}

// 0x089BD694 (a0 = the object; v0 from the last call, unchanged when there is nothing to do): with a node list at +0x5C whose first lookup 0x08BFE8D8 does not return the list's
// own head (+4), the entry (lookup + 0x14) is turned into a record (0x089FCC10 into frame +8) whose string +0x68 is copied (0x08A5D424) to frame +0xC; when that holds an object,
// its virtual +0x1C(object, frame + 0x10, frame + 4 string) fills a second record, which 0x089BA4D8(record, 0x089BD668(object)) and 0x089B8F38(record's +0x48, first record, record)
// complete; the first record's +0x68 string is then set to the constant 0x08CF6ED8 (0x08A5D414, copied back with 0x08A5BAD8 unless it is the same string). Every temporary
// string goes through 0x08A5B9EC; each null record is reported through 0x08A5BB7C and used anyway.
GT_FUNCTION(0x089BD694u, unload_external_node, Void, (Game &game, Ptr<Object_089BD694> object, u32 search_key)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const auto checked = [&](u32 pointer, u32 message) {
        if (pointer == 0u) gt_core_null_object_check(game);
    };
    const u32 list = object->list;
    if (list == 0u) return;
    const Ptr<Object_089BD694_lookup> lookup = find_entry_table_node_by_key(game, list, search_key);
    if (object->list + 4u == lookup) return;
    GT_LOCAL(u32, first_slot, 8u);
    GT_LOCAL(u32, text_slot, 0xCu);
    GT_LOCAL(u32, record_slot, 0x10u);
    func_089FCC10(game, address_of(first_slot), address_of(lookup->f14));
    const u32 first = first_slot;
    checked(first, text_08CA5CE4);
    func_08A5D424(game, &text_slot, first + 0x68u);
    if (text_slot != 0u) {
        func_089BAC14(game, address_of(record_slot));
        const Ptr<Object_089BD694_target> target = text_slot;
        checked(target, text_08CA5CA0);
        const u32 method = target->f0->f1C;
        GT_LOCAL(u32, string, 4u);
        Holder_make_empty(game, address_of(string));
        call_pointer(game, method, {target, address_of(record_slot), address_of(string)});
        gt_core_holder_destroy(game, &string);
        const u32 record = record_slot;
        checked(record, text_08CA5CB0);
        const Ptr<Object_08809BB0_1> key = get_live_target_word(game, object);
        handle_object_and_grandparent(game, record, key);
        Ptr<Object_08808D54> again = record_slot;
        const Ptr<Object_08808D54> owner = again;
        checked(again, text_08CA5CB0);
        if (again == 0u) again = record_slot;
        replace_node(game, owner->parent_container, first_slot, again);
        const u32 holder = first_slot;
        checked(holder, text_08CA5CE4);
        func_08A5D414(game, &local_0, &g_empty_holder);
        if (holder + 0x68u != address_of(local_0)) gt_core_holder_reset(game, holder + 0x68u, local_0);
        gt_core_holder_destroy(game, &local_0);
        gt_core_holder_destroy(game, &record_slot);
    }
    gt_core_holder_destroy(game, &text_slot);
    gt_core_holder_destroy(game, &first_slot);
}

// Writes into the string holder `out` the text of entry `key` in the table at self+0x5C (empty without table or entry).
// When the entry has no text yet, builds it through a temporary object and dialog, then stores it in the entry.
GT_FUNCTION(0x089BD8ECu, load_external_node, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_089BD8EC_1> out, Ptr<u32> key)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(Object_089C9CE4_1, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    const auto check_not_null = [&](u32 pointer) {
        if (pointer == 0u) gt_core_null_object_check(game);
    };
    const auto default_string_into = [&](Ptr<u32> slot) {
        func_08A5D414(game, slot, &g_empty_holder);
        if (out != slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), *slot);
        gt_core_holder_destroy(game, slot);
    };
    const auto string_release = [&](u32 data) {
        const u32 rep = data - 0xCu;
        if (rep == &g_empty_string_sentinel) return;
        const s32 old = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (old <= 0) String_free_block(game, rep);
    };
    const u32 table = self->table;
    if (table == 0u) {
        default_string_into(&local_4);
        return;
    }
    const Ptr<Object_089BD8EC_found> found = find_entry_table_node_by_key(game, table, pointer_cast<Object_08BFE8D8_1>(key));
    if (self->table + 4u == found) {
        default_string_into(&local_8);
        return;
    }
    GT_LOCAL(u32, entry_slot, 0x14u);
    func_089FCC10(game, address_of(entry_slot), address_of(found->f14));
    u32 entry = entry_slot;
    const Ptr<Object_089BD8EC_entry_v2> first_entry = entry;
    check_not_null(entry);
    entry = entry_slot;
    const Ptr<Object_089B8F38> info = first_entry->f48;
    check_not_null(entry);
    if (out != entry + 0x68u) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), Ptr<Object_089BD8EC_entry>(entry)->f68);
    if (out->found != 0u) {
        gt_core_holder_destroy(game, &entry_slot);
        return;
    }
    get_shared_manager_singleton(game, address_of(local_18));
    const Ptr<Object_089B3448> context = func_089BD660(game, self);
    func_089BAC14(game, address_of(local_1C));
    get_string_member(game, address_of(local_20), context);
    get_directory_part(game, address_of(local_10), &local_20);
    String_assign(game, &local_20, &local_10);
    string_release(local_10);
    String_append_text(game, pointer_cast<Object_08BEED1C>(&local_20), table_external_node_text, 1u);
    u32 object = entry_slot;
    check_not_null(object);
    const u32 name = func_089FC900(game, object);
    append_byte_string_in_place(game, pointer_cast<Object_08B89054>(&local_20), name);
    object = local_18;
    check_not_null(object);
    push_tree_pair(game, object);
    const Ptr<mManager> sink = local_18;
    check_not_null(sink);
    func_089B3484(game, address_of(local_C), context);
    register_children_by_path(game, sink, address_of(local_C));
    gt_core_holder_destroy(game, &local_C);
    if (load_object_from_file(game, &local_20, &local_1C) != 0u) {
        replace_node(game, info, local_1C.f0, entry_slot);
        find_value_through_cache(game, pointer_cast<Object_08808D54>(self), out, key);
        entry = entry_slot;
        check_not_null(entry);
        if (out != entry + 0x68u) gt_core_holder_reset(game, entry + 0x68u, out->found);
        u32 target = local_1C.f0;
        check_not_null(target);
        call_virtual(game, target, 0x12Cu, {target});
        target = local_1C.f0;
        check_not_null(target);
        call_virtual(game, target, 0x130u, {target});
        u32 flags = self->flags;
        if ((flags & 0x20u) != 0u) {
            const Ptr<Object_089BD8EC_receiver> receiver = local_1C.f0;
            check_not_null(receiver);
            target = local_1C.f0;
            const u32 handler = receiver->f0->f150;
            check_not_null(target);
            const u32 value = get_shared_manager_object_2(game);
            call_pointer(game, handler, {receiver, value});
            flags = self->flags;
        }
        if ((flags & 0x80u) != 0u) {
            const Ptr<Object_089BD8EC_receiver_v2> receiver = local_1C.f0;
            check_not_null(receiver);
            target = local_1C.f0;
            const u32 handler = receiver->f0->f160;
            check_not_null(target);
            const u32 value = get_live_target_word(game, target);
            call_pointer(game, handler, {receiver, value});
        }
    }
    object = local_18;
    check_not_null(object);
    pop_tree_pair(game, object);
    string_release(local_20);
    gt_core_holder_destroy(game, &local_1C.f0);
    gt_core_holder_destroy(game, &local_18);
    gt_core_holder_destroy(game, &entry_slot);
}

// Script registration of the node class on `object`: names itself (virtual +0x108), takes a weak reference to the class handle
// (kept at +0x38), then binds its properties, constants and methods.
GT_FUNCTION(0x089BE4BCu, mNode_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x60u);
    const u32 name = frame.at(0x4u);
    const u32 name_method = object->method_table->registration_method;
    String_from_text(game, name, text_08CA5CB0, frame.at(0x1u));
    call_address(game, name_method, {object, name});
    const u32 text = word(game, name);
    if (text - 0xCu != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, text - 0xCu);
    }
    const Ptr<Object_08808D54> handle = hModule_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    register_attribute(game, object, text_08CA5DC0, 0x089BBC34u, 0x089BBC34u);
    register_attribute_with_one_handler(game, object, text_08CA5DC8, 0x089BBD28u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA5DD0, 0x089BBDB0u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA5DD8, 0x089BBD28u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA5DE4, 0x089BBDB0u, 0u);

    // Copies a two-word constant into the frame and gives its address.
    const auto local = [&](u32 offset, Ptr<Object_089BE4BC_source_local> source) {
        const u32 first = source->f0;
        const u32 second = source->f4;
        put(game, frame.at(offset), first);
        put(game, frame.at(offset + 4u), second);
        return frame.at(offset);
    };
    register_mnode_bound_method(game, object, text_08CA5DF0, local(0x40u, pointer_cast<Object_089BE4BC_source_local>(method_08C8CAE0)), 0u);
    const u32 upper_first = local(0x38u, pointer_cast<Object_089BE4BC_source_local>(method_08C8CAD8));
    const u32 upper_second = local(0x30u, pointer_cast<Object_089BE4BC_source_local>(method_08C8CAD0));
    register_member_2(game, object, text_08CA5C70, upper_first, upper_second);
    const u32 middle_first = local(0x28u, pointer_cast<Object_089BE4BC_source_local>(method_08C8CAC8));
    const u32 middle_second = local(0x20u, pointer_cast<Object_089BE4BC_source_local>(method_08C8CAC0));
    register_void_member_2(game, object, text_08CA5C38, middle_first, middle_second);
    const u32 lower_first = local(0x18u, pointer_cast<Object_089BE4BC_source_local>(method_08C8CAB8));
    const u32 lower_second = local(0x10u, pointer_cast<Object_089BE4BC_source_local>(method_08C8CAB0));
    register_void_member_2(game, object, text_08CA5C50, lower_first, lower_second);

    register_attribute_with_one_handler(game, object, text_08CA5E00, 0x089BDF0Cu, 0u);
    register_method(game, object, text_08CA5E0C, 0u, 0x089BB504u);
    register_native_method(game, object, text_08CA5E20, 0x089BB440u);
    register_native_method(game, object, text_08CA5E30, 0x089BBE38u);
    register_native_method(game, object, text_08CA5E38, 0x089BD080u);
    register_native_method(game, object, text_08CA5E44, 0x089BDE34u);
    register_native_method(game, object, text_08CA5E58, 0x089BD844u);
    return register_mnode_bound_method(game, object, text_08CA5C44, local(0x8u, pointer_cast<Object_089BE4BC_source_local>(method_08C8CAA8)), 0u);
}

GT_FUNCTION(0x089BE7F0u, mMovieFace_the_class, Word, (Game &game)) {
    return g_movie_face_class;
}

GT_FUNCTION(0x089BE7FCu, mMovieFace_holder_class, Word, (Game &game)) {
    return mMovieFace_the_class(game);
}

GT_FUNCTION(0x089BE804u, mMovieFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_movie_face_class = result;
    return result;
}

GT_FUNCTION(0x089BE828u, mMovieFace_forget_class, Word, (Game &game)) {
    g_movie_face_class = 0u;
    return ((data_movie_face_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089BE834u, MMovieFace_initialize, Void, (Game &)) {
}

GT_FUNCTION(0x089BE83Cu, MMovieFace_terminate, Void, (Game &)) {
}

GT_FUNCTION(0x089BE844u, MMovieFace_preload, Void, (Game &)) {
}

GT_FUNCTION(0x089BE84Cu, MMovieFace_loadIpic, Void, (Game &)) {
}

GT_FUNCTION(0x089BE854u, MMovieFace_expandAlpha, Void, (Game &)) {
}

GT_FUNCTION(0x089BE85Cu, MMovieFace_asyncSound, Void, (Game &)) {
}

GT_FUNCTION(0x089BE864u, MMovieFace_setPause, Void, (Game &)) {
}

GT_FUNCTION(0x089BE86Cu, func_089BE86C, Void, (Game &)) {
}

GT_FUNCTION(0x089BE884u, mMovieFace_call_member, Word, (Game &game, Ptr<Object_089BE884> self, Ptr<Object_089BE884_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089BE884_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089BE884_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089BE8C0u, mMovieFace_dispatch_value_to_members, Word, (Game &game, Ptr<Object_089BE884> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    u32 accepted = 1u;
    if (dispatch_value_for_key(game, address_of(self->f38), first, second) == 0u &&
        dispatch_value_for_key(game, address_of(self->movie_data), first, second) == 0u) {
        accepted = 0u;
    }
    return accepted;
}

// mMovieFace_copy_from(this, other): mImageFace_copy_from(this, other), then assign_screen_descriptor(this + 0x22C, other + 0x22C) when
// other is set (tail call).
GT_FUNCTION(0x089BE928u, mMovieFace_copy_from, Void, (Game &game, Ptr<Object_089BE884> self, Ptr<Object_0896E9F4_1> other)) {
    {
        GT_FRAME(0x10u);
        (void)mImageFace_copy_from(game, pointer_cast<Object_089E1F4C>(self), other);
    }
    if (other == 0u) return;
    assign_screen_descriptor(game, address_of(self->movie_data), address_of(other->movie_data));
}

// 0x089BEBDC (a0 = this): the vtables at +0 and +0x38, the three sub-objects, and the zeroed flags.
GT_FUNCTION(0x089BEBDCu, mMovieFace_construct_2, Word, (Game &game, Ptr<Object_089BE884> self)) {
    GT_FRAME(0x10u);
    mImageFace_construct_2(game, pointer_cast<mImageFace>(self));
    self->method_table = methods_of_mMovieFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCA7A8);
    Class_08CD0658_construct_2(game, self + 0x22Cu);
    func_089C15FC(game, self + 0x264u, &g_empty_holder);
    put(game, self + 0x2A8u, 0xFFFFFFFFu);
    put8(game, self + 0x2ACu, 0u);
    const u32 result = LightMutex_create(game, self + 0x2B0u);
    put8(game, self + 0x268u, 0u);
    self->movie_data.fAC = 0u;
    self->movie_data.fB0 = 0u;
    return result;
}

GT_FUNCTION(0x089BECC4u, func_089BECC4, Word, (Game &game, u32 target, u32 source)) {
    return func_089E118C(game, target, source);
}

GT_FUNCTION(0x089BECCCu, func_089BECCC, Word, (Game &game, u32 target, u32 source)) {
    return func_089E118C(game, target, source);
}

GT_FUNCTION(0x089BECD4u, func_089BECD4, Word, (Game &game, u32 target, u32 source)) {
    return func_089E119C(game, target, source);
}

GT_FUNCTION(0x089BECDCu, func_089BECDC, Word, (Game &game, u32 target, u32 source)) {
    return func_089E119C(game, target, source);
}

GT_FUNCTION(0x089BECE4u, mMovieFace_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089BE884> object = allocate_memory(game, 0x2E0u, 0x4u);
    mMovieFace_construct(game, object);
    put(game, frame.at(0u), object);
    func_089E119C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089BEDA0u, mMovieFace_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089BEDA0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mMovieFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x089BEE4Cu, mMovieFace_holder_from, Void, (Game &game, u32 out, Ptr<Object_089BEDA0_1> source)) {
    func_089E119C(game, out, &g_empty_holder);  // a holder that holds nothing
    mMovieFace_take_or_empty(game, out, source);
}

// 0x089BEE8C (a1 = the key, a2 = the count, a3 = the source): with a positive count the object at *a3 decides the flag
// through its virtual slot 0x3C (non-zero answers 1; a null object trips 0x08CA5E6C); the record mMovieFace_holder_from(frame,
// key) then gets the flag at +0x2AC (a null one trips 0x08CA5EB4) and is destroyed.
GT_FUNCTION(0x089BEE8Cu, MMovieFace_setUnUpdate, Word, (Game &game, u32, u32 key, s32 count, Ptr<Object_089BEE8C_3> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    u32 flag = 1u;
    if (count > 0) {
        const u32 object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        flag = 0u < call_virtual(game, object, 0x3Cu, {object}).v0 ? 1u : 0u;
    }
    mMovieFace_holder_from(game, address_of(local_0), key);
    const Ptr<Object_089BEE8C_record> record = local_0;
    if (record == 0u) gt_core_null_object_check(game);
    record->unupdate_flag = static_cast<u8>(flag);
    return gt_core_holder_destroy(game, &local_0);
}

// Under the lock at self+0x2B0: when self[0x264] is null or its slot 0x18 answers 0, mImageFace_draw_image_and_borders(self, other). Otherwise builds
// the record (0, 0, f38, f3C, x, y, x + w, y + h) from that object and fit_picture_to_screen's rectangle and hands it to `other`.
GT_FUNCTION(0x089BEF60u, mMovieFace_draw_movie_frame, Word, (Game &game, Ptr<Object_089BE884> self, Ptr<Object_08809BB0_1> other)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(Vector4, local_10, 0x10u);
    GT_LOCAL(Vector4, local_20, 0x20u);
    const Ptr<Object_08ACD7F4_1> lock = self + 0x2B0u;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 owned = word(game, self + 0x264u);
    if (owned == 0u || call_virtual(game, owned, 0x18u, {owned}).v0 == 0u) {
        mImageFace_draw_image_and_borders(game, self, other);
        return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
    }
    // A null object is reported and then used all the same (its table is read from address 0).
    const auto current = [&]() {
        const u32 object = word(game, self + 0x264u);
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    u32 object = current();
    call_virtual(game, object, 0x2Cu, {object});
    object = current();
    call_virtual(game, object, 0x34u, {object});
    fit_picture_to_screen(game, self, &local_0, &local_4, &local_8, &local_C);
    object = current();
    const float first = call_virtual(game, object, 0x38u, {object}).f0;
    object = current();
    const float second = call_virtual(game, object, 0x3Cu, {object}).f0;
    const float x = local_0;
    const float y = local_4;
    const float width = local_8;
    const float height = local_C;
    // When both terms are not numbers, the corner's one comes through, as in the original: not left to the compiler.
    const float right = std::isnan(x) ? x + 0.0f : x + width;
    const float bottom = std::isnan(y) ? y + 0.0f : y + height;
    const Ptr<Object_08988F44_answer> table = other->method_table;
    local_10.w = second;
    local_20.z = right;
    local_20.w = bottom;
    local_10.z = first;
    other->drawn = 1u;
    local_20.x = x;
    local_20.y = y;
    bits(local_10.x) = 0u;
    bits(local_10.y) = 0u;
    high_word_before(game, table);
    call_pointer(game, table->draw_callback, {other});
    draw_rectangles_in_columns(game, other, &local_20, &local_10);
    call_virtual(game, other, 0x114u, {other});
    clear_state_fields(game, other);
    object = current();
    call_virtual(game, object, 0x30u, {object});
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// MMovieFace_pause(_, a, n, x): with n > 0: the virtual +0x3C of the object *x > 0 gives a flag; a holder made by mMovieFace_holder_from(&local, a)
// whose object goes to set_paused(object, flag); released.
GT_FUNCTION(0x089BF400u, MMovieFace_pause, Void, (Game &game, u32, u32 a, u32 n, Ptr<Object_089BF400_3> x)) {
    if (static_cast<s32>(n) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_089BF400_source> source = x->source_object;
    if (source == 0u) (void)gt_core_null_object_check(game);
    const u32 flag = call_pointer(game, source->method_table->f3C, {source}).v0 != 0u ? 1u : 0u;
    (void)mMovieFace_holder_from(game, address_of(local_0), a);
    const Ptr<Object_089BF39C> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)set_paused(game, object, flag);
    (void)gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x089BF490u, func_089BF490, Word, (Game &game, Ptr<Object_089BF490> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_089BF490> self = value;
        const u32 lock = self + 0x2B0u;
        gt_libc_page_heap_heap_lock(game, lock);
        const Ptr<Object_089BF490_object> object = self->target_object;
        u32 result = 1u;
        if (object == 0u) result = 0u;
        else if (call_pointer(game, object->method_table->f64, {object}).v0 == 0u) result = 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
        return result;
    }
}

GT_FUNCTION(0x089BF4FCu, func_089BF4FC, Word, (Game &game, Ptr<Object_089BF4FC> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_089BF4FC> self = value;
        const u32 lock = self + 0x2B0u;
        gt_libc_page_heap_heap_lock(game, lock);
        const Ptr<Object_089BF4FC_object> object = self->target_object;
        u32 result = 1u;
        if (object == 0u) result = 0u;
        else if (call_pointer(game, object->method_table->f68, {object}).v0 == 0u) result = 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
        return result;
    }
}

// Locks the member at self + 0x2B0 (0x08B344E0), runs 0x08A19688 on self + 0x22C, then tail-calls the unlock 0x08B3457C of the lock.
GT_FUNCTION(0x089BF8ECu, clear_key, Void, (Game &game, Ptr<Object_089BF8EC> self)) {
    const u32 lock = self + 0x2B0u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        func_08A19688(game, address_of(self->key_cache));
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// --- 0x089BF92C: MMovieFace::clearKey (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x089BF92Cu, MMovieFace_clearKey, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMovieFace_holder_from(game, address_of(holder), source);
                                    const Ptr<Object_089BF8EC> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    clear_key(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

GT_FUNCTION(0x089BFB20u, mMovieFace_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_089BE884> object = allocate_memory(game, 0x2E0u, 4u);
    mMovieFace_construct(game, object);
    put(game, block, object);
    return func_089E119C(game, out, block);
}

// mMovieFace_reset_value_and_destroy_tree(this): mImageFace_reset_value_and_destroy_tree(this); under the lock this + 0x2B0: the holder +0x264 takes a value func_089C15FC(&local,
// 0x08CF6ED8) makes; the lock released.
GT_FUNCTION(0x089BFBE4u, mMovieFace_reset_value_and_destroy_tree, Void, (Game &game, Ptr<Object_089BE884> self, u32 a1)) {
    GT_FRAME(0x20u);
    (void)mImageFace_reset_value_and_destroy_tree(game, pointer_cast<mImageFace>(self), a1);
    (void)gt_libc_page_heap_heap_lock(game, self + 688u);
    (void)func_089C15FC(game, frame.at(0u), &g_empty_holder);
    {
        Ptr<u32> self_given = self + 612u;
        u32 source = frame.at(0u);
        if (self_given != source) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self_given), word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
    (void)gt_libc_page_heap_heap_unlock(game, self + 688u);
}

GT_FUNCTION(0x089BFC50u, set_movie_face_held_object, Void, (Game &game, u32 object, Ptr<Object_089BFC50_1> source)) {
    u32 lock = object + 0x2B0u;
    u32 target = object + 0x264u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (target != source) gt_core_holder_reset(game, target, source->f0);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// 0x089BFD4C (a0 = object): *object = 0x08CCA568, +0x38 = 0x08CCA7A8; calls 0x08B28DC4(object + 0x2B0), 0x08A5B9EC(object + 0x264),
// 0x08A19DD4(object + 0x22C); tail call 0x089E2430(object).
GT_FUNCTION(0x089BFD4Cu, mMovieFace_destroy_2, Word, (Game &game, Ptr<Object_089BE884> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mMovieFace;
        self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCA7A8);
        LightMutex_delete_mutex(game, self + 0x2B0u);
        gt_core_holder_destroy(game, self + 0x264u);
        Class_08CD0658_destroy(game, self + 0x22Cu);
    }
    return mImageFace_destroy_2(game, pointer_cast<mImageFace>(self));
}

// 0x089BFDA0 (a0 = this): the vtable word at +0 and its second one at +0x38, 0x08B28DC4(this + 0x2B0),
// 0x08A5B9EC(this + 0x264), 0x08A19DD4(this + 0x22C), then the base destructor in a tail call.
GT_FUNCTION(0x089BFDA0u, mMovieFace_destroy, Word, (Game &game, Ptr<Object_089BE884> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_of_mMovieFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCA7A8);
    LightMutex_delete_mutex(game, self + 0x2B0u);
    gt_core_holder_destroy(game, self + 0x264u);
    Class_08CD0658_destroy(game, self + 0x22Cu);
    frame.close();
    return mImageFace_destroy_2(game, pointer_cast<mImageFace>(self));
}

// mMovieFace_destroy_and_free(this): vtables +0x0 = 0x08CCA568, +0x38 = 0x08CCA7A8, LightMutex_delete_mutex(+0x2B0), the holder +0x264
// released, Class_08CD0658_destroy(+0x22C), mImageFace_destroy_2(this), then free_memory(this, 736, 4) (tail call).
GT_FUNCTION(0x089BFDF4u, mMovieFace_destroy_and_free, Void, (Game &game, Ptr<Object_089BE884> self)) {
    self->method_table = methods_of_mMovieFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCA7A8);
    {
        GT_FRAME(0x10u);
        (void)LightMutex_delete_mutex(game, self + 688u);
        (void)gt_core_holder_destroy(game, self + 612u);
        (void)Class_08CD0658_destroy(game, self + 556u);
        (void)mImageFace_destroy_2(game, pointer_cast<mImageFace>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089BFE58u, get_movie_name, Void, (Game &game, u32 self, Ptr<Object_089BFE58_1> source)) {
    GT_FRAME(0x10u);
    const u32 lock = source + 0x2B0u;
    gt_libc_page_heap_heap_lock(game, lock);
    String_copy(game, self, address_of(source->movie_name));
    gt_libc_page_heap_heap_unlock(game, lock);
}

GT_FUNCTION(0x089BFEB0u, mMovieFace_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mMovieFace_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

} // namespace gt::game
