// Structured rewrites of functions from 08A74FB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A74FB4 {

using namespace gt::game::structured;

namespace {

// Drops one use of the copy-on-write string whose characters are at `characters` (header 0xC bytes before them, count at
// characters - 4) and frees it after the last one. The shared empty string is left alone.
static void release_string_098(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 allocator) {
    const u32 header = characters - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

// The release build's null check: reports the class name and goes on.
static void check_object_098(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
}

// Gives the object of a temporary holder to `destination` and destroys the temporary.
static void hand_over_098(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    if (destination != temporary) call(rt, ctx, guest::holder_reset, {destination, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

} // namespace st_08A74FB4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A74FB4;

// Builds a text from the name of `source` between two fixed pieces (0x08CB0CF8, 0x08CB0D0C) and copies it into `object`.
// Returns `object`.
GT_FUNCTION(0x08A74FB4u, Class_08CD3AA0_build_text_around_name, Word, (Game &game, Ptr<Object_08A74E6C> object, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 4u);
    func_08AAB5DC(game, &text);
    const u32 stream = append_c_string_3(game, address_of(text), text_08CB0CF8);
    const u32 name = func_08A5D454(game, source);
    const u32 after_name = append_c_string_3(game, stream, name);
    append_c_string_3(game, after_name, table_after_name_text);
    const Ptr<u32> characters = func_08AAB540(game, &text);
    String_copy(game, pointer_cast<Object_08B88F44>(object), characters);
    release_string_098(game.rt, game.ctx, text, frame.at(0u));
    return object;
}

// Streams the names of all elements but the last of a vector of pointers (begin at +0, end at +4), with the separator at
// 0x08CB0DD0 between them, and applies that text to the last element. Does nothing with fewer than two elements.
GT_FUNCTION(0x08A75DB8u, join_leading_names_into_last, Void, (Game &game, Ptr<Object_089E8408_current> vector)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
    const s32 count = signed_of(end - vector->f0[0u]) >> 2;
    if (count < 2) {
        return;
    }
    GT_LOCAL(u32, stream, 8u);
    stream = &g_empty_string_table;  // the empty string
    const s32 joined = count - 1;
    for (s32 index = 0;;) {
        const Ptr<Object_08A75DB8_element> element = word(game, vector->f0[0u] + index * 4u);
        append_byte_string_in_place(game, pointer_cast<Object_08B89054>(&stream), address_of(element->name_string));
        if (++index == joined) break;
        String_append_text(game, pointer_cast<Object_08BEED1C>(&stream), text_08CB0DD0, 2u);
    }
    const Ptr<Object_08BF0C9C_1> last_end = vector->f0[1u];
    GT_LOCAL(Object_08A69654, result, 4u);
    set_interned_name(game, &result, address_of(stream));  // a2 still holds the separator's length
    assign_reference_2(game, last_end - 4u, pointer_cast<Object_08A6A23C_1>(&result));
    Symbol_release(game, &result.name);
    release_string_098(game.rt, game.ctx, stream, frame.at(0u));
}

// Builds in `out` a holder of the object at +0x20 of what a lookup of `key` (through two temporaries) finds. Returns `out`.
GT_FUNCTION(0x08A777CCu, hObject_serialize, Word, (Game &game, u32 out, u32 key)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, key_slot, 0u);
    GT_LOCAL(u32, found, 4u);
    GT_LOCAL(u32, key_holder, 8u);
    GT_LOCAL(Object_08AA961C, lookup, 0xCu);
    hByteStream_new_object_2(game, address_of(found));
    Class_08CD5358_construct_2(game, &lookup, address_of(found));
    key_slot = key;
    Holder_copy_2(game, address_of(key_holder), address_of(key_slot));
    serialize_to_stream(game, pointer_cast<Object_08AA8F38>(&lookup), &key_holder);
    const Ptr<Object_08A777CC_object> object = found;
    check_object_098(game.rt, game.ctx, object, text_08CB0E7C);
    Holder_copy_3(game, out, address_of(object->f20));
    gt_core_holder_destroy(game, &key_holder);
    Class_08CD5358_destroy(game, &lookup);
    gt_core_holder_destroy(game, &found);
    return out;
}

// Looks `key` up in the object's cache (map at +0x10) and puts the cached value into the holder `result`. When there is
// none, makes it from the object in `source` and stores it in the cache, creating the map and the entry as needed.
GT_FUNCTION(0x08A79DD4u, get_or_create_cached_value, Word, (Game &game, Ptr<Object_08A79DD4> self, Ptr<Object_08A75410_1> result, Ptr<u32> key, Ptr<u32> source)) {
    u32 returned = 0u;
    GT_FRAME(0x40u);
    const Ptr<Object_089BA6E8_2> map = self->map;
    if (map == 0u) {
        const u32 temporary = frame.at(8u);
        Holder_make_empty(game, temporary);
        hand_over_098(game.rt, game.ctx, result, temporary);
    } else {
        const Ptr<Object_08B5F174> node = find_exact_tree_node(game, map, key);
        if (self->map + 4u == node) {
            const u32 temporary = frame.at(0xCu);
            Holder_make_empty(game, temporary);
            hand_over_098(game.rt, game.ctx, result, temporary);
        } else {
            bool needs_copy = false;
            if (node->entry.key != 0u) {
                const Ptr<Object_08A5D460> cached = node->entry.key;
                check_object_098(game.rt, game.ctx, cached, text_08CB0E38);
                needs_copy = call_virtual(game, cached, 0x28u, {cached}).v0 != 0u;
            }
            if (needs_copy) {
                const Ptr<Object_08A5D460> cached = node->entry.key;
                check_object_098(game.rt, game.ctx, cached, text_08CB0E38);
                const u32 temporary = frame.at(0x10u);
                call_virtual(game, cached, 0x60u, {temporary, cached});
                hand_over_098(game.rt, game.ctx, result, temporary);
            } else if (result != node + 0x14u) {
                gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(result), node->entry.key);
            }
        }
    }
    const u32 found = result->cached_value;
    if (found != 0u) return found;
    Ptr<Object_08838DA8_1> item = *source;
    if (item == 0u) return found;
    if (self->map == 0u) {
        const Ptr<Object_089BA6E8_2> header = allocate_memory(game, 0x240u, 4u);
        const Ptr<Object_08B5F174> end_node = header + 4u;
        header->member_list.fC = pointer_cast<Object_08B93AE8_result>(end_node);
        header->member_list.key = 0u;
        header->member_list.f0 = 0u;
        header->member_list.f4 = 0u;
        header->member_list.f8 = pointer_cast<Object_08B93AE8_result>(end_node);
        self->map = header;
        item = *source;
    }
    check_object_098(game.rt, game.ctx, item, text_08CB0E38);
    const u32 fills_result = call_virtual(game, item, 0xC8u, {item}).v0;
    item = *source;
    check_object_098(game.rt, game.ctx, item, text_08CB0E38);
    if (fills_result != 0u) {
        call_virtual(game, item, 0xCCu, {item, result, 0u, 0u});
    } else {
        const u32 temporary = frame.at(4u);
        call_virtual(game, item, 0x60u, {temporary, item});
        hand_over_098(game.rt, game.ctx, result, temporary);
    }
    const Ptr<Object_089BA6E8_2> cache = self->map;
    const Ptr<Object_08B5F174> hint = find_tree_lower_bound(game, cache, key);
    Ptr<Object_08B5F174> node = hint;
    if (hint == cache + 4u || *key < hint->entry.f0) {
        GT_LOCAL(u32, empty, 0u);
        GT_LOCAL(u32, entry, 0x14u);
        GT_LOCAL(u32, entry_value, 0x18u);
        Holder_make_empty(game, address_of(empty));
        Symbol_copy(game, &entry, key);
        Holder_copy_3(game, address_of(entry_value), &empty);
        node = insert_hinted_tree_value(game, cache, hint, &entry);
        gt_core_holder_destroy(game, &entry_value);
        Symbol_release(game, &entry);
        returned = gt_core_holder_destroy(game, &empty);
    } else {
        returned = 0u;  // the failed key comparison
    }
    if (node + 0x14u != result) return gt_core_holder_reset(game, node + 0x14u, result->cached_value);
    return returned;
}

// Builds a description text of `object` (its name, then "none" or what virtual +0xC of its member at +0x14 returns) and
// copies it into `result`. Returns `result`.
GT_FUNCTION(0x08A7B770u, Class_08CD40C8_build_description_text, Word, (Game &game, Ptr<Object_08A7B42C> result, Ptr<Object_08A7B770_1> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 8u);
    GT_LOCAL(u32, member_text, 4u);
    func_08AAB5DC(game, &text);
    append_c_string_3(game, address_of(text), text_08CB12E0);
    const u32 name = func_08A5D454(game, pointer_cast<Object_08A5D454>(object));
    const u32 stream = append_c_string_3(game, address_of(text), name);
    append_c_string_3(game, stream, table_build_description_stream_text_2);
    const u32 member = object->member;
    if (member == 0u) {
        append_c_string_3(game, address_of(text), text_08CB12F4);
    } else {
        call_virtual(game, member, 0xCu, {address_of(member_text), member});
        append_text_3(game, address_of(text), address_of(member_text));
        release_string_098(game.rt, game.ctx, member_text, frame.at(1u));
    }
    append_c_string_3(game, address_of(text), table_build_description_local_text_2);
    const Ptr<u32> characters = func_08AAB540(game, &text);
    String_copy(game, pointer_cast<Object_08B88F44>(result), characters);
    release_string_098(game.rt, game.ctx, text, frame.at(0u));
    return result;
}

// Resolves a target (0x08A7C3A4) and sends it a pair through 0x08C2045C: mode 1 takes the first part from virtual +0x5C
// of the object in `source` and an empty second part; mode 2 takes the second part from `source` + 4.
GT_FUNCTION(0x08A7C6D4u, Module_defineStatic, Word, (Game &game, u32, u32 target_reference, u32 mode, Ptr<Object_08A7C6D4_3> source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, target_holder, 0x10u);
    hModule_holder_from(game, &target_holder, target_reference);
    if (mode == 1u) {
        const Ptr<Object_08808D54> target = target_holder;
        check_object_098(game.rt, game.ctx, target, text_08CB1360);
        const u32 object = source->f0;
        check_object_098(game.rt, game.ctx, object, text_08CB1350);
        GT_LOCAL(u32, name, 0xCu);
        GT_LOCAL(u32, value, 8u);
        call_virtual(game, object, 0x5Cu, {address_of(name), object});
        Holder_make_empty(game, address_of(value));
        define_value_under_key_2(game, target, address_of(name), &value);
        gt_core_holder_destroy(game, &value);
        Symbol_release(game, &name);
    } else {
          // the constant of the mode test
        if (mode == 2u) {
            const Ptr<Object_08808D54> target = target_holder;
            check_object_098(game.rt, game.ctx, target, text_08CB1360);
            const u32 object = source->f0;
            check_object_098(game.rt, game.ctx, object, text_08CB1350);
            GT_LOCAL(u32, name, 4u);
            GT_LOCAL(u32, value, 0u);
            call_virtual(game, object, 0x5Cu, {address_of(name), object});
            Holder_copy_3(game, address_of(value), address_of(source->f4));
            define_value_under_key_2(game, target, address_of(name), &value);
            gt_core_holder_destroy(game, &value);
            Symbol_release(game, &name);
        }
    }
    return gt_core_holder_destroy(game, &target_holder);
}

// Resolves a target (0x08A7C3A4) and applies a value to it: mode 1 hands `source` itself to 0x08A7CCB8; mode 2 hands the
// name (virtual +0x5C) of the object in `source` and the value at `source` + 4 to 0x08A7CB20.
GT_FUNCTION(0x08A7CD30u, Module_defineClass, Word, (Game &game, u32, u32 target_reference, u32 mode, Ptr<Object_08A7CD30_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, target_holder, 0xCu);
    hModule_holder_from(game, &target_holder, target_reference);
    if (mode == 1u) {
        const Ptr<Object_08808D54> target = target_holder;
        GT_LOCAL(Object_08A7CCB8_1, value, 8u);
        check_object_098(game.rt, game.ctx, target, text_08CB1360);
        hClass_holder_from_2(game, address_of(value), source);
        define_held_by_name(game, target, &value);
        gt_core_holder_destroy(game, pointer_cast<u32>(&value));
    } else {
          // the constant of the mode test
        if (mode == 2u) {
            const Ptr<Object_08808D54> target = target_holder;
            check_object_098(game.rt, game.ctx, target, text_08CB1360);
            const u32 object = source->f0;
            check_object_098(game.rt, game.ctx, object, text_08CB1350);
            GT_LOCAL(u32, name, 4u);
            GT_LOCAL(u32, value, 0u);
            call_virtual(game, object, 0x5Cu, {address_of(name), object});
            hClass_holder_from_2(game, address_of(value), source + 4u);
            define_named_value(game, target, address_of(name), address_of(value));
            gt_core_holder_destroy(game, &value);
            Symbol_release(game, &name);
        }
    }
    return gt_core_holder_destroy(game, &target_holder);
}

} // namespace gt::game
