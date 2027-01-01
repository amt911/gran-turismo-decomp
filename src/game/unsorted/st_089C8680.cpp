// Structured rewrites of functions from 089C8680 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C8680 {

using namespace gt::game::structured;

namespace {

// Releases the reference a string holds on its text (the header is 0xC bytes before it); the shared empty text is never
// released. `scratch` is the stack byte the deallocation is given.
static void release_string_071(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_089C8680
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089C8680;

// Sets the string of entry `key` (entry_key) to `value` (a2) in the map of the object's (a0) block at +0x2C, inserting an entry
// with an empty string first when the key is missing.
GT_FUNCTION(0x089C8680u, set_string_by_key, Void, (Game &game, Ptr<Object_089C8680> self, u32 entry_key, Ptr<u32> value)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_10, 0x10u);
    local_10 = entry_key;
    const Ptr<Object_089C8680_block> block = self->block;
    const Ptr<Object_089BA6E8_2> map = address_of(block->f18);
    Ptr<Object_08B5F174> entry = find_string_map_lower_bound(game, map, address_of(local_10));
    const u32 end = block + 0x1Cu;
    const u32 key = local_10;
    if (entry == end || key < entry->entry.f0) {
        constexpr u32 empty_header = &g_empty_string_sentinel;
        local_4 = empty_header + 0xCu;
        local_8 = key;
        String_copy(game, frame.at(0xCu), &local_4);
        entry = insert_string_map_entry(game, map, entry, address_of(local_8));
        release_string_071(game.rt, game.ctx, word(game, frame.at(0xCu)), frame.at(0x1u));
        const u32 pair_text = local_4;
        release_string_071(game.rt, game.ctx, pair_text, frame.at(0u));
    } else {
          // the upper half of the empty header's address
    }
    String_assign(game, entry + 0x14u, value);
}

// Builds into `out` (a0) from the strings *first (a1) and *second (a2): a copy of first is replaced by second when first
// is shorter or does not end with second. Returns out.
GT_FUNCTION(0x089C8818u, build_full_path_with_suffix, Void, (Game &game, u32 out, Ptr<u32> first, Ptr<Object_089C8818_2> second)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08B8D96C, local_8, 8u);
    GT_LOCAL(u32, result, 0xCu);
    const s32 first_length = s32_at(game, *first - 0xCu);
    const s32 second_length = s32_at(game, second->second_string - 0xCu);
    String_copy(game, pointer_cast<Object_08B88F44>(&result), first);
    bool replace = true;
    if (first_length >= second_length) {
        const u32 start = static_cast<u32>(first_length - second_length);
        if (word(game, *first - 0xCu) < start) func_08B5AEDC(game, text_08CA663C);
        construct_substring(game, &local_8, pointer_cast<Object_08B8D8B4_1>(first), start, static_cast<u32>(second_length));
        const Ptr<Object_08838DA8_1> second_text = second->second_string;
        const Ptr<Object_08838DA8_1> tail_text = local_8.string_data;
        const u32 length = word(game, second_text - 0xCu);
        put(game, frame.at(0x10u), length);
        const u32 tail_length = word(game, tail_text - 0xCu);
        const Ptr<Object_089C8818_shorter> shorter = tail_length < length ? frame.at(0x14u) : frame.at(0x10u);
        put(game, frame.at(0x14u), tail_length);
        const u32 difference = gt_libc_memcmp(game, second_text, tail_text, shorter->length);
        replace = difference != 0u || length != tail_length;
        release_string_071(game.rt, game.ctx, tail_text, frame.at(0x2u));
    }
    if (replace) append_byte_string_in_place(game, pointer_cast<Object_08B89054>(&result), pointer_cast<Object_08B89054_1>(second));
    if (is_absolute_path(game, &result) == 0u) {
        const Ptr<u32> source = get_thread_object_data(game);
        concatenate_strings(game, address_of(local_4), source, &result);
        String_assign(game, &result, &local_4);
        release_string_071(game.rt, game.ctx, local_4, frame.at(0x1u));
    }
    normalize_path_string(game, out, &result);
    release_string_071(game.rt, game.ctx, result, frame.at(0u));
}

// Only for mode (a2) 2: gets the handle of source, asks the two objects in the pair at a3 for their strings (virtual +0xC)
// and passes handle and strings to 0x089C8C70.
GT_FUNCTION(0x089C8EE0u, MManager_loadGpb, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_089C8EE0_3> pair)) {
    GT_FRAME(0x30u);
    if (mode != 2u) {
        return 2u;
    }
    GT_LOCAL(u32, holder, 0xCu);
    mManager_holder_from(game, &holder, source);
    const Ptr<Object_089C8C70> handle = holder;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 first = pair->f0;
    if (first == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, first_string, 8u);
    call_virtual(game, first, 0xCu, {address_of(first_string), first});
    const u32 second = pair->f4;
    if (second == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, second_string, 4u);
    call_virtual(game, second, 0xCu, {address_of(second_string), second});
    lookup_or_create_entry(game, handle, &first_string, &second_string);
    const u32 second_text = second_string;
      // the upper half of the empty header's address
    release_string_071(game.rt, game.ctx, second_text, frame.at(0x1u));
    release_string_071(game.rt, game.ctx, first_string, frame.at(0u));
    return gt_core_holder_destroy(game, &holder);
}

// Constructor of the object at a0: base class, vtable 0x08CBB888, its empty lists, two new 0x38-byte members named by the
// strings at 0x08CA63AC / 0x08CA63BC, default settings, then runs every registered initialiser.
GT_FUNCTION(0x089C99DCu, mManager_construct, Void, (Game &game, Ptr<mManager> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, first_name, 8u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));

    object->method_table = methods_of_mManager;
    const Ptr<Object_08B5F174> map_header = address_of(object->map.string_tree);
    object->map.string_tree.rightmost.f0 = map_header;
    object->map.string_tree.leftmost.leftmost = map_header;
    object->map.string_tree.entry.f0 = 0u;
    object->map.string_tree.node_colour = 0u;
    object->map.string_tree.parent.root = 0u;
    const Ptr<Object_08C00980> list = object + 0x30u;
    object->map.string_tree.entry.f8 = list;
    object->map.string_tree.entry.key = 0u;
    list->f4 = list;
    func_08977AE4(game, address_of(object->holder), &g_empty_holder);

    Symbol_from_text(game, &first_name, text_08CA63AC);
    const Ptr<hModule> first_block = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, first_block, &first_name.symbol);
    put(game, frame.at(0xCu), first_block);
    Holder_copy(game, object + 0x3Cu, frame.at(0xCu));
    Symbol_release(game, &first_name.symbol);

    GT_LOCAL(Object_08A69B3C, second_name, 0u);
    Symbol_from_text(game, &second_name, text_08CA63BC);
    const Ptr<hModule> second_block = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, second_block, &second_name.symbol);
    local_4 = second_block;
    Holder_copy(game, object + 0x40u, address_of(local_4));
    Symbol_release(game, &second_name.symbol);

    constexpr Ptr<Object_089C99DC_defaults> defaults = pointer_cast<Object_089C99DC_defaults>(&g_manager_defaults);
    const u32 last_default = defaults->f1C;
    u32 values[7];
    for (u32 i = 0u; i < 7u; ++i) values[i] = defaults->default_values[i];
    put8(game, object + 0x46u, 1u);
    put8(game, object + 0x44u, 0u);
    put8(game, object + 0x45u, 0u);
    put8(game, object + 0x47u, 0u);
    const Ptr<Object_089C946C_node> second_map_header = object + 0x4Cu;
    object->ring.tail = second_map_header;
    object->ring.f14 = 0u;
    object->ring.f4 = 0u;
    object->ring.f8 = 0u;
    object->ring.head = second_map_header;
    put(game, object + 0x7Cu, last_default);
    for (u32 i = 0u; i < 7u; ++i) put(game, object + 0x60u + i * 4u, values[i]);

    Ptr<Object_089C99DC_node> node = push_global_list_entry(game, 0u);
    if (node == 0u) return;
    // 0x0897D4AC leaves its guard's address in a0, which the first initialiser receives.
    call_pointer(game, node->callback, {&g_global_list_guard});
    for (node = node->next; node != 0u; node = node->next) {
        call_pointer(game, node->callback, {});
    }
}

// For a positive mode (a2): makes an object from the handle of `key` (a1) and the object in holder (a3), `count` times
// (1, or what the virtual +0x30 of holder[1] says for mode 2), and stores it in the smart pointer `destination` (a0).
GT_FUNCTION(0x089CA118u, MManager_loadProject, Word, (Game &game, u32 destination, u32 key, s32 mode, Ptr<Object_089CA118_3> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_089C9F24_1, made, 8u);
    func_089B395C(game, address_of(made), &g_empty_holder);
    GT_LOCAL(u32, handle_holder, 0xCu);
    if (mode > 0) {
        mManager_holder_from(game, &handle_holder, key);
        u32 count = 1u;
        if (mode == 2) {
            const u32 counted = holder->count;
            if (counted == 0u) gt_core_null_object_check(game);
            count = call_virtual(game, counted, 0x30u, {counted}).v0;
        }
        const Ptr<Object_089C4FD4> handle = handle_holder;
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, name, 4u);
        call_virtual(game, object, 0xCu, {address_of(name), object});
        load_project_from_file(game, handle, &made, address_of(name), count);
        const u32 name_text = name;
        release_string_071(game.rt, game.ctx, name_text, frame.at(0u));
        if (destination != address_of(made)) gt_core_holder_reset(game, destination, made.object_handle);
        gt_core_holder_destroy(game, &handle_holder);
    }
    return gt_core_holder_destroy(game, &made.object_handle);
}

// Copies into `destination` (a1) the characters of the string built from `source` (a0) that fill columns `start` (a3) to
// `end` (t0), if they are at most `limit` (a2) bytes. A character's byte length comes from the table at 0x08C9316C.
GT_FUNCTION(0x089CC0E0u, copy_source_columns_to_destination, Void, (Game &game, Ptr<Object_089CBF70> source, Ptr<u8> destination, s32 limit, s32 start, u32 end)) {
    GT_FRAME(0x30u);
    constexpr u32 character_lengths = table_utf8_character_lengths;
    *destination = 0u;
    copy_string_locked(game, frame.at(0x4u), source);
    const Ptr<u8> text = word(game, frame.at(0x4u));
    const s32 length = s32_at(game, text - 0xCu);

    Ptr<u8> cursor = text;
    bool inside = true;
    s32 first_byte = 0;
    for (s32 column = 0; inside && column < start; ++column) {
        const s32 size = s8_at(game, character_lengths + *cursor);
        first_byte += size;
        inside = first_byte < length;
        cursor += static_cast<u32>(size);
    }
    s32 end_byte = first_byte;
    const s32 columns = signed_of(end - static_cast<u32>(start));
    for (s32 column = 0; inside && column < columns; ++column) {
        const s32 size = s8_at(game, character_lengths + u32(*cursor));
        end_byte += size;
        inside = end_byte < length;
        cursor += static_cast<u32>(size);
    }
    if (inside && limit >= end_byte - first_byte) {
        const s32 bytes = end_byte - first_byte;
        for (s32 i = 0; i < bytes; ++i) {
            destination[i] = u8_at(game, text + static_cast<u32>(first_byte + i));
        }
    }
    release_string_071(game.rt, game.ctx, text, frame.at(0u));
}

// Under the heap lock, takes the smart pointer at object+0x154 (a0) and empties it, detaches `listener` (a1) from it,
// attaches the one in `next` (a2) and `listener` to that, then stores `next` in the object.
GT_FUNCTION(0x089CDA4Cu, replace_attached_object_2, Void, (Game &game, Ptr<Object_0896E9F4_1> object, Ptr<Object_08809BB0_1> listener, Ptr<u32> next)) {
    GT_FRAME(0x40u);
    constexpr u32 empty_holder = &g_empty_holder;
    constexpr u32 mutex = &g_m_list_box_selection_mutex;
    GT_LOCAL(Object_08A5BAD8, previous, 4u);
    const Ptr<u32> slot = object + 0x154u;
    func_08969188(game, &previous.core, empty_holder);
    const u32 saved_state = object->style.fA8;
    gt_libc_page_heap_heap_lock(game, mutex);
    if (address_of(previous) != slot) gt_core_holder_reset(game, &previous, *slot);
    object->style.fA8 = 0xFFFFFFFFu;
    GT_LOCAL(u32, empty, 0u);
    func_08969188(game, &empty, empty_holder);
    if (slot != address_of(empty)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), empty);
    gt_core_holder_destroy(game, &empty);
    gt_libc_page_heap_heap_unlock(game, mutex);

    Ptr<Object_08808D54> old_object = previous.core;
    if (old_object != 0u) {
        if (listener != 0u) {
            handle_object_and_grandparent(game, old_object, listener);
            old_object = previous.core;
        }
        if (old_object == 0u) gt_core_null_object_check(game);
        set_reference_and_cached_word(game, old_object, 0u);
    }
    if (*next != 0u) {
        GT_LOCAL(u32, added, 8u);
        func_08969178(game, address_of(added), next);
        Ptr<Object_08808D54> new_object = added;
        if (new_object == 0u) gt_core_null_object_check(game);
        set_reference_and_cached_word(game, new_object, object + 0xE8u);
        new_object = added;
        if (listener != 0u) {
            if (new_object == 0u) gt_core_null_object_check(game);
            notify_attached_listener(game, new_object, listener);
        }
        gt_core_holder_destroy(game, &added);
    }
    gt_libc_page_heap_heap_lock(game, mutex);
    if (slot != next) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), *next);
    object->style.fD4 = 1u;
    object->style.fA8 = saved_state;
    gt_libc_page_heap_heap_unlock(game, mutex);
    gt_core_holder_destroy(game, &previous.core);
}

} // namespace gt::game
