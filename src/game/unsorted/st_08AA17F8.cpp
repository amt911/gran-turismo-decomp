// Structured rewrites of functions from 08AA17F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA17F8 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `data` and frees it on the last one; the shared empty
// string is left alone. `scratch` is the stack byte the deallocator is handed.
static void release_string_103(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08AA17F8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AA17F8;

// For kind 1 only: the object in `slot` makes a value through its virtual +0xC, `converter` and 0x08A6D2D4 turn it into
// a smart pointer that is stored in `target`, and the temporaries are released.
static void assign_converted_103(Game &game, u32 target, u32 kind, u32 slot, u32 converter) {
    GT_FRAME(0x20u);
    if (kind != 1u) {
        return;
    }
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, source, 4u);
    call_virtual(game, object, 0xCu, {address_of(source), object});
    GT_LOCAL(u32, converted, 8u);
    call_address(game, converter, {address_of(converted), address_of(source)});
    GT_LOCAL(u32, result, 0xCu);
    StringObject_make(game, &result, &converted);
    if (target != address_of(result)) gt_core_holder_reset(game, target, result);
    gt_core_holder_destroy(game, &result);
    const u32 converted_data = converted;
      // the upper half of the empty string's address
    release_string_103(game.rt, game.ctx, converted_data, frame.at(1u));
    release_string_103(game.rt, game.ctx, source, frame.at(0u));
}

// For kind 1 (argument 1): the object in the slot (argument 2) makes a string through its virtual +0xC, 0x08B85EB8 derives
// a second one from it, that one is passed to 0x08A5CEB8 with line 0xA3, and both strings are released.
GT_FUNCTION(0x08AA17F8u, adhoc_init_29CDAC_ErrorAbort, Void, (Game &game, u32, u32 kind, Ptr<Object_08AA17F8_2> slot)) {
    GT_FRAME(0x20u);
    if (kind != 1u) {
        return;
    }
    const u32 object = slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = frame.at(8u);
    call_virtual(game, object, 0xCu, {source, object});
    GT_LOCAL(u32, converted, 4u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&converted), word(game, source), frame.at(2u));
    emit_formatted_message(game, text_08CB2A14, text_08CB2A78, 0xA3u, text_08C8FBDC, &converted);
    release_string_103(game.rt, game.ctx, converted, frame.at(1u));
    const u32 source_data = word(game, source);
    release_string_103(game.rt, game.ctx, source_data, frame.at(0u));
}

// Makes a 0x18-byte object (vtable 0x08CB6B88) around the value the holder's object (argument 1) returns from its virtual
// +0x5C, assigns it to the handle in argument 0 and returns that handle.
GT_FUNCTION(0x08AA2178u, assign_symbol_from_holder, Void, (Game &game, u32 self, Ptr<Object_08A69A0C_1> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, source, 4u);
    const u32 object = holder->symbol;
    GT_LOCAL(u32, pointer, 8u);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x5Cu, {address_of(source), object});
    const Ptr<hSymbol> made = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(made));
    made->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(made->symbol_value), &source);
    local_0 = made;
    Holder_copy(game, &pointer, address_of(local_0));
    Holder_copy_3(game, self, &pointer);
    gt_core_holder_destroy(game, &pointer);
    Symbol_release(game, &source);
}

// Takes what the holder's object (argument 1) returns from its virtual +0x4C, wraps it in a temporary smart pointer,
// assigns it to the handle in argument 0 and returns that handle.
GT_FUNCTION(0x08AA2420u, assign_uint_from_holder, Void, (Game &game, u32 self, Ptr<Object_08A5F800_1> holder)) {
    GT_FRAME(0x20u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x4Cu, {object}).v0;
    GT_LOCAL(u32, pointer, 0u);
    hUInt_new_object_for_2(game, &pointer, value);
    Holder_copy_3(game, self, &pointer);
    gt_core_holder_destroy(game, &pointer);
}

// Assigns to the handle in argument 0 a float object holding the smallest result of virtual +0x54 over the `count`
// (argument 1) objects listed at argument 2; FLT_MAX when the list is empty.
GT_FUNCTION(0x08AA3850u, Math_min, Word, (Game &game, u32 target, s32 count, Ptr<u32> list)) {
    GT_FRAME(0x40u);
    float smallest = float_of(0x7F7FFFFFu);
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const Ptr<Object_08AA3850_object> object = list[index];
            if (object == 0u) gt_core_null_object_check(game);
            const float value = call_pointer(game, object->method_table->f54, {object}).f0;
            if (!(smallest < value)) smallest = value;
        }
    }
    GT_LOCAL(u32, made, 0u);
    adhoc_new_float_object(game, address_of(made), smallest);
    const u32 pointer = made;
    if (target != address_of(made)) gt_core_holder_reset(game, target, pointer);
    return gt_core_holder_destroy(game, &made);
}

// Assigns to the handle in argument 0 a float object holding the largest result of virtual +0x54 over the `count`
// (argument 1) objects listed at argument 2, starting from the smallest normal float.
GT_FUNCTION(0x08AA3928u, Math_max, Word, (Game &game, u32 target, s32 count, Ptr<u32> list)) {
    GT_FRAME(0x40u);
    float largest = float_of(0x00800000u);
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const Ptr<Object_08AA3928_object> object = list[index];
            if (object == 0u) gt_core_null_object_check(game);
            const float value = call_pointer(game, object->method_table->f54, {object}).f0;
            if (largest < value) largest = value;
        }
    }
    GT_LOCAL(u32, made, 0u);
    adhoc_new_float_object(game, address_of(made), largest);
    const u32 pointer = made;
    if (target != address_of(made)) gt_core_holder_reset(game, target, pointer);
    return gt_core_holder_destroy(game, &made);
}

// (target handle, kind, slot): for kind 1, assigns the slot object's value converted by 0x08AA4748 to the target.
GT_FUNCTION(0x08AA4A54u, adhoc_init_2A0468_GetDirName, Void, (Game &game, u32 target, u32 kind, u32 slot)) {
    assign_converted_103(game, target, kind, slot, 0x08AA4748u);
}

// (target handle, kind, slot): for kind 1, assigns the slot object's value converted by 0x08AA4850 to the target.
GT_FUNCTION(0x08AA4B5Cu, adhoc_init_2A0468_GetBaseName, Void, (Game &game, u32 target, u32 kind, u32 slot)) {
    assign_converted_103(game, target, kind, slot, 0x08AA4850u);
}

// Resizes the string vector at self + 0x1C to the count 0x08AA65E4 gives (nothing when it is 0), padding with empty
// strings, then fills each entry with the string 0x08AA6908 builds.
GT_FUNCTION(0x08AA6B80u, read_string_vector, Void, (Game &game, Ptr<Object_08AA6908_1> self)) {
    GT_FRAME(0x30u);
    const u32 count = read_variable_length_integer(game, self);
    if (count == 0u) return;
    const Ptr<Object_08C30F28> strings = address_of(self->string_vector);
    const Ptr<u32> end = strings->end;
    const Ptr<u32> begin = pointer_cast<u32>(self->string_vector.begin);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    GT_LOCAL(u32, filler, 4u);
    filler = &g_empty_string_table;
    if (count < size) {
        erase_string_range(game, strings, begin + count * 4u, self->string_vector.end);
    } else {
        fill_insert_strings(game, strings, self->string_vector.end, count - size, &filler);
    }
    release_string_103(game.rt, game.ctx, filler, frame.at(1u));
    GT_LOCAL(Object_08AA6908, text, 8u);
    u32 index = 0u;
    do {
        const Ptr<u32> entries = pointer_cast<u32>(self->string_vector.begin);
        func_08AA6908(game, &text, self);
        String_assign(game, entries + index * 4u, &text.string);
        const u32 text_data = text.string;
        ++index;
        release_string_103(game.rt, game.ctx, text_data, frame.at(0u));
    } while (count != index);
}

// (reverse flag, source holder, length or -1 for the object's own, string): grows the string with 0x08B86598 and copies
// `length` bytes of the object's buffer (virtual +0xDC) to the string's tail, backwards when the flag is set.
GT_FUNCTION(0x08AA71CCu, append_object_bytes, Void, (Game &game, u32 reversed, Ptr<u32> holder, u32 length, Ptr<Object_08AA71CC_3> string)) {
    const u32 reverse = reversed & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_0897783C_object> object = *holder;
    if (object == 0u) return;
    if (length == 0xFFFFFFFFu) length = call_virtual(game, object, 0xD8u, {object, object}).v0;
    if (length == 0u) return;
    append_repeated_char(game, string, length, 0u);
    u32 data = string->f0;
    if (s32_at(game, data - 4u) >= 0) {
        String_leak_hard(game, pointer_cast<u32>(string));
        data = string->f0;
    }
    const u32 size = word(game, data - 0xCu);
    const Ptr<Object_0897783C_object> source_object = *holder;
    const u32 tail = data + size - length;
    if (source_object == 0u) gt_core_null_object_check(game);
    const u32 source = call_virtual(game, source_object, 0xDCu, {source_object, 0u}).v0;
    u32 index = 0u;
    do {
        const u32 byte = u8_at(game, source + index);
        const u32 position = reverse != 0u ? length - 1u - index : index;
        put8(game, tail + position, byte);
        ++index;
    } while (length != index);
}

// (table, key string): finds the key in the map at table + 0x20 (first through 0x08C315C4, then by lower bound), inserting
// it when missing. A first-lookup hit returns its stamp; otherwise the entry gets the table's stamp (+0x34), returned.
GT_FUNCTION(0x08AA9BECu, get_or_assign_key_stamp, Word, (Game &game, Ptr<Object_08AA9BEC> self, Ptr<u32> key)) {
    GT_FRAME(0x50u);
    const Ptr<Object_0896BF44> map = address_of(self->key_stamp_map);
    const u32 end = self + 0x24u;
    const Ptr<Object_08A5D460> stamp = map->string_tree.entry.f0;
    const Ptr<Object_08BEE8B8_result> found = find_key_stamp_map_entry(game, map, key);
    if (end != found) {
        return found->key_stamp;
    }
    const Ptr<Object_08B5F174> node = get_lower_bound(game, map, key);
    const u32 copy = frame.at(0xCu);
    if (end != node) {
        const Ptr<Object_08838DA8_1> key_data = *key;
        const u32 key_length = word(game, key_data - 0xCu);
        put(game, frame.at(4u), key_length);
        const u32 node_length = word(game, node->entry.f0 - 0xCu);
        put(game, frame.at(8u), node_length);
        const Ptr<Object_08AA9BEC_shorter> shorter = node_length < key_length ? frame.at(8u) : frame.at(4u);
        s32 order = signed_of(key_length - node_length);
        const u32 compared = shorter->key_stamp;
        const s32 difference = signed_of(gt_libc_memcmp(game, key_data, node->entry.f0, compared));
        if (difference != 0) order = difference;
        if (order >= 0) {
            node->entry.key = stamp;
            return stamp;
        }
    }
    String_copy(game, copy, key);
    put(game, frame.at(0x10u), 0u);
    const Ptr<Object_08B5F174> inserted = insert_at_hint(game, map, node, copy);
    release_string_103(game.rt, game.ctx, word(game, copy), frame.at(0u));
    inserted->entry.key = stamp;
    return stamp;
}

} // namespace gt::game

