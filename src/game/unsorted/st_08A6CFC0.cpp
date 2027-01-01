// Structured rewrites of functions from 08A6CFC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6CFC0 {

using namespace gt::game::structured;

namespace {

// Appends each of the `count` words at `items` to the vector at +0x14 of the object in `holder`.
static void append_words_097(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 count, u32 items) {
    for (u32 index = 0u; index != count; ++index) {
        const u32 item = items + index * 4u;
        const u32 object = word(rt, holder);
        give(ctx, object);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CB0774});
        const u32 vector = object + 0x14u;
        u32 end = word(rt, vector + 4u);
        const u32 capacity = word(rt, vector + 8u);
        give(ctx, capacity);
        if (end == capacity) {
            call(rt, ctx, 0x08B8A03Cu, {vector, end, item});
        } else {
            if (end != 0u) {
                call(rt, ctx, 0x08A76ABCu, {end, item, item});
                end = word(rt, vector + 4u);
            }
            put(rt, vector + 4u, end + 4u);
        }
    }
}

// Drops one use of the string whose characters start at `data` (the shared empty string is left alone).
static void release_string_097(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Compares the string at self+0x14 with the one the member's virtual +0xC returns and stores in `out` the boolean
// `difference > 0` (greater) or `difference < 1` (otherwise).
static void compare_strings_097(Runtime &rt, AllegrexContext &ctx, bool greater) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 result = frame.at(8u);
    const u32 member = word(rt, args);
    if (member == 0u) call(rt, ctx, guest::null_object_check, {text_08CB06B8});
    call_virtual(rt, ctx, member, 0xCu, {frame.at(4u), member});
    const u32 own = word(rt, self + 0x14u);
    const u32 other = word(rt, frame.at(4u));
    const u32 own_length = word(rt, own - 0xCu);
    put(rt, frame.at(0xCu), own_length);
    const u32 other_length = word(rt, other - 0xCu);
    const u32 shorter = other_length < own_length ? frame.at(0x10u) : frame.at(0xCu);
    put(rt, frame.at(0x10u), other_length);
    s32 difference = signed_of(own_length - other_length);
    const u32 order = call(rt, ctx, guest::memcmp, {own, other, word(rt, shorter), shorter});
    if (order != 0u) difference = signed_of(order);
    const bool answer = greater ? difference > 0 : difference < 1;
    // holder_destroy gets the a1 the previous callee left.
    u32 leftover = call_full(rt, ctx, guest::new_bool_object, {result, answer ? 1u : 0u}).a1;
    if (out != result) leftover = call_full(rt, ctx, guest::holder_reset, {out, word(rt, result)}).a1;
    call(rt, ctx, guest::holder_destroy, {result, leftover});
    release_string_097(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
}

} // namespace

} // namespace st_08A6CFC0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A6CFC0;

// Mode 3: calls virtual +0xE0 of the copy of `args` with the values of its second and third objects and what
// `value`'s virtual +0x110 makes of them, and stores that result in `out` as an integer object.
static u32 invoke_with_text_097(Game &game, u32 out, u32 value, u32 mode, u32 args, u32 args_name, u32 value_name) {
    GT_FRAME(0x40u);
    if (mode != 3u) return 3u;
    GT_LOCAL(u32, copy, 8u);
    Holder_copy_3(game, address_of(copy), args);
    const u32 key_object = word(game, args + 4u);
    if (key_object == 0u) gt_core_null_object_check(game);
    const u32 key = call_virtual(game, key_object, 0x3Cu, {key_object}).v0;
    const u32 source_object = word(game, args + 8u);
    if (source_object == 0u) gt_core_null_object_check(game);
    const u32 source = call_virtual(game, source_object, 0x3Cu, {source_object}).v0;
    u32 made = 0u;
    if (source != 0u) {
        const u32 text = static_cast<u32>(operator_new_array(game, source));
        GT_LOCAL(u32, holder, 4u);
        hStream_holder_from_2(game, &holder, value);
        const u32 maker = holder;
        if (maker == 0u) gt_core_null_object_check(game);
        made = call_virtual(game, maker, 0x110u, {maker, text, source}).v0;
        gt_core_holder_destroy(game, &holder);
        const u32 target = copy;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, target);
        low_word_before(game, table);
        call_address(game, word(game, table + 0xE0u), {target, key, text, made});
        if (text != 0u) operator_delete_array(game, text);
    }
    GT_LOCAL(u32, result, 0u);
    adhoc_new_integer_object(game, address_of(result), made);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
    return gt_core_holder_destroy(game, &copy);
}

// Appends `count` words of `items` to one object's vector, then stores in `out` what 0x08AB37F0 builds from another.
// Arguments: out, unused, count, items.
GT_FUNCTION(0x08A6CFC0u, adhoc_init_26B010_format, Void, (Game &game, u32 out, Ptr<u32> source, u32 count, Ptr<u32> items)) {
    GT_FRAME(0x40u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, result, 0u);
    GT_LOCAL(u32, target, 4u);
    GT_LOCAL(u32, list, 8u);
    convert_to_string(game, &target, source);
    hArray_new_object(game, &list);
    append_words_097(game.rt, game.ctx, address_of(list), count, items);
    const Ptr<hString> object = target;
    if (object == 0u) gt_core_null_object_check(game);
    make_formatted_string(game, address_of(result), object, count, items);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, &list);
    gt_core_holder_destroy(game, &target);
}

// Like 0x08A6CFC0, but the result comes from 0x08AB398C, which takes the list itself. Arguments: out, unused, count, items.
GT_FUNCTION(0x08A6D10Cu, adhoc_init_26B010_build, Void, (Game &game, u32 out, Ptr<u32> source, u32 count, u32 items)) {
    GT_FRAME(0x40u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, result, 0u);
    GT_LOCAL(u32, target, 4u);
    GT_LOCAL(Object_08AB398C_2, list, 8u);
    convert_to_string(game, &target, source);
    hArray_new_object(game, pointer_cast<u32>(&list));
    append_words_097(game.rt, game.ctx, address_of(list), count, items);
    const Ptr<Object_08A6BFFC> object = target;
    if (object == 0u) gt_core_null_object_check(game);
    build_keyed_string_from_holder(game, address_of(result), object, &list);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, pointer_cast<u32>(&list));
    gt_core_holder_destroy(game, &target);
}

// Character access (out, text holder, mode, args): in mode 1, stores the character of the text at the index given by
// args[0] as an integer object; an index out of range or another mode stores what 0x08A76AA0 builds.
GT_FUNCTION(0x08A6DF48u, adhoc_init_26B010_at, Void, (Game &game, u32 out, Ptr<Object_08A6DF48_1> text_holder, u32 mode, Ptr<Object_08A6DF48_3> args)) {
    GT_FRAME(0x30u);
    if (mode == 1u) {
        const u32 index_object = args->f0;
        if (index_object == 0u) gt_core_null_object_check(game);
        const u32 index = call_virtual(game, index_object, 0x3Cu, {index_object}).v0;
        const u32 source = text_holder->f0;
        if (source == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 0xCu);
        call_virtual(game, source, 0xCu, {address_of(text), source});
        u32 data = text;
        const u32 length = word(game, data - 0xCu);
        if (index < length) {
            const s32 uses = s32_at(game, data - 0xCu + 8u);
            if (uses >= 0) {
                String_leak_hard(game, &text);
                data = text;
            }
            const u32 character = u8_at(game, data + index);
            GT_LOCAL(u32, result, 8u);
            adhoc_new_integer_object(game, address_of(result), character);
            if (out != address_of(result)) gt_core_holder_reset(game, out, result);
            gt_core_holder_destroy(game, &result);
            release_string_097(game.rt, game.ctx, text, frame.at(0u));
            return;
        }
        release_string_097(game.rt, game.ctx, data, frame.at(0u));
    }
    GT_LOCAL(u32, nothing, 4u);
    Holder_make_empty(game, address_of(nothing));
    if (out != address_of(nothing)) gt_core_holder_reset(game, out, nothing);
    gt_core_holder_destroy(game, &nothing);
}

// (out, item, mode, args): mode 1 stores in `out` what 0x08A6F4D8 builds from args[0]; any other mode appends `item` to
// the vector at +0x14 of a new list object and stores that object in `out`.
GT_FUNCTION(0x08A6F704u, adhoc_init_26B010_split, Word, (Game &game, u32 out, Ptr<u32> item, u32 mode, Ptr<Object_08A6F704_3> args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 0xCu);
    if (mode == 1u) {
        convert_to_string(game, &holder, item);
        const Ptr<Object_08A6BFFC> unit = holder;
        if (unit == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A6F704_object> object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A6F704_table> table = object->f0;
        const u32 text = frame.at(4u);
        GT_LOCAL(u32, result, 8u);
        low_word_before(game, table);
        call_address(game, table->split_function, {text, object});
        split_string(game, &result, unit, text);
        if (out != address_of(result)) gt_core_holder_reset(game, out, result);
        gt_core_holder_destroy(game, &result);
        release_string_097(game.rt, game.ctx, word(game, text), frame.at(0u));
    } else {
        hArray_new_object(game, &holder);
        const Ptr<Object_08A6F704_object_v2> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08B8A03C> vector = address_of(object->f14);
        Ptr<Object_08B859C4_1> end = vector->end;
        const u32 capacity = vector->capacity;
        if (end == capacity) {
            insert_into_holder_vector(game, vector, end, item);
        } else {
            if (end != 0u) {
                Holder_copy_3(game, end, item);
                end = vector->end;
            }
            vector->end = end + 4u;
        }
        if (out != address_of(holder)) gt_core_holder_reset(game, out, holder);
    }
    return gt_core_holder_destroy(game, &holder);
}

// Initialises the object `self`: takes a new object for +0x38 (weak reference) and registers three named entries.
GT_FUNCTION(0x08A70820u, hStreamWriter_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 name = frame.at(4u);
    const u32 method = table->registration_method;
    String_from_text(game, name, text_08CB0964, frame.at(1u));
    call_address(game, method, {self, name});
    release_string_097(game.rt, game.ctx, word(game, name), frame.at(0u));
    const Ptr<Object_08808D54> created = hObject_the_class(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, created);
    register_native_method(game, self, text_08CB0974, 0x08A705F8u);
    register_native_method(game, self, text_08CB097C, 0x08A704C8u);
    return register_attribute(game, self, text_08CB0984, 0x08A7051Cu, 0x08A7051Cu);
}

// Script method (out, value, mode, args), mode 3 only: see invoke_with_text_097.
GT_FUNCTION(0x08A71370u, adhoc_init_26D844_read, Word, (Game &game, u32 out, u32 value, u32 mode, Ptr<Object_08A71370_3> args)) {
    return invoke_with_text_097(game, out, value, mode, args, text_08CB098C, text_08CB09F4);
}

// The same method as 0x08A71370 for another class (other class names for the null checks).
GT_FUNCTION(0x08A71F70u, adhoc_init_26E364_read, Word, (Game &game, u32 out, u32 value, u32 mode, Ptr<Object_08A71370_3> args)) {
    return invoke_with_text_097(game, out, value, mode, args, text_08CB0A60, text_08CB0A94);
}

} // namespace gt::game
