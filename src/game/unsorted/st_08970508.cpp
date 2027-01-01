// Structured rewrites of functions from 08970508 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08970508 {

using namespace gt::game::structured;

namespace {

// Builds the descriptor a stream's virtual +8 reads through: its type, a name (the static empty string), no limit and
// where the value goes.
static void make_reader_055(Runtime &rt, u32 reader, u32 type, u32 destination) {
    put(rt, reader + 4u, &g_empty_string_table);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader + 0xCu, destination);
    put(rt, reader, type);
}

// Destroys such a descriptor: drops its reference to the name, freeing it unless it is the static empty string.
static void destroy_reader_055(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 scratch) {
    const u32 name = word(rt, reader + 4u);
    const u32 header = name - 0xCu;
    put(rt, reader, methods_08CCD990);
    give(ctx, methods_08CCD990);
    if (header == &g_empty_string_sentinel) return;
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {name - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08970508
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08970508;

// When bit 2 of object+0x60 is set: formats `value` as text and hands it to the object's virtual +0xCC.
static u32 show_value_text_055(Game &game, u32 object, u32 value, u32 format) {
    GT_FRAME(0x40u);
    const u32 enabled = word(game, object + 0x60u) & 4u;
    if (enabled == 0u) return enabled;
    GT_LOCAL(u32, name, 0xCu);
    GT_LOCAL(Object_08A69B3C, pattern, 8u);
    Holder_make_empty(game, address_of(name));
    Symbol_from_text(game, &pattern, format);
    lookup_named_value_by_key(game, object, address_of(name), address_of(pattern));
    Symbol_release(game, &pattern.symbol);
    const u32 found = name;
    if (found != 0u) {
        GT_LOCAL(u32, label, 0x10u);
        GT_LOCAL(Object_08A5BAD8, text, 0x14u);
        GT_LOCAL(u32, formatted, 4u);
        GT_LOCAL(u32, number, 0u);
        Holder_make_empty(game, address_of(label));
        Holder_make_empty(game, address_of(text));
        number = value;
        Holder_copy_2(game, address_of(formatted), address_of(number));
        gt_core_holder_reset(game, &text, formatted);
        gt_core_holder_destroy(game, &formatted);
        const u32 target = name;
        if (target == 0u) gt_core_null_object_check(game);
        call_virtual(game, target, 0xCCu, {target, address_of(label), 1u, address_of(text)});
        gt_core_holder_destroy(game, &text.core);
        gt_core_holder_destroy(game, &label);
    }
    return gt_core_holder_destroy(game, &name);
}

// Puts a 0x30-byte record into the vector at self+0xA8 (end at +4, capacity at +8): below the count virtual +0x1C8
// reports, 0x08BED6FC works at slot `index`; otherwise a new record is appended.
static u32 add_record_055(Game &game, u32 self, s32 index, u32 source_offset) {
    GT_FRAME(0x40u);
    const u32 records = self + 0xA8u;
    if (index >= 0 && index < signed_of(call_virtual(game, self, 0x1C8u, {self}).v0)) {
        const u32 element = word(game, records) + static_cast<u32>(index) * 0x30u;
        return insert_vector_element(game, records, element + source_offset, element);
    }
    const u32 record = frame.at(0u);
    Class_08CCF440_construct_2(game, record);
    const u32 end = word(game, records + 4u);
    const u32 capacity = word(game, records + 8u);
    put(game, record, methods_08CCDE00);
    for (u32 offset = 0x20u; offset <= 0x2Cu; offset += 4u) put(game, record + offset, 0u);
    if (end != capacity) {
        if (end != 0u) {
            for (u32 offset = 0u; offset <= 0x2Cu; offset += 4u) put(game, end + offset, word(game, record + offset));
        }
        put(game, records + 4u, (end != 0u ? word(game, records + 4u) : 0u) + 0x30u);
    } else {
        insert_30byte_element_at_position(game, records, end, record);
    }
    put(game, record, methods_08CCDE00);
    return func_089D6684(game, record);
}

// Shows the value (a1) as text on the object (a0) when its flag 4 is set, using the format at 0x08CA2B74.
GT_FUNCTION(0x08970508u, mWidget_show_value_with_first_format, Word, (Game &game, Ptr<mWidget> object, u32 value)) {
    return show_value_text_055(game, object, value, text_08CA2B74);
}

// Shows the value (a1) as text on the object (a0) when its flag 4 is set, using the format at 0x08CA2B84.
GT_FUNCTION(0x08970630u, mWidget_show_value_with_second_format, Word, (Game &game, Ptr<mWidget> object, u32 value)) {
    return show_value_text_055(game, object, value, text_08CA2B84);
}

// Loads a word from the stream (a1) and calls 0x089664D4(self, word).
GT_FUNCTION(0x08971294u, mWidget_load_pack_type_y, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08971294_1> stream)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08971294_table> table = stream->table;
    const u32 reader = frame.at(0x8u);
    make_reader_055(game, reader, methods_08CCD978, address_of(local_4));
    call_pointer(game, table->callback, {stream, reader, table});
    destroy_reader_055(game.rt, game.ctx, reader, frame.at(0u));
    return apply_vertical_scale_preset(game, self, local_4);
}

// Loads a byte from the stream (a1) and calls 0x089666F8(self, 3), or (self, 0) when the byte is zero.
GT_FUNCTION(0x08971F10u, mWidget_load_pack_end, Word, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08971F10_1> stream)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08971F10_table> table = stream->table;
    const u32 reader = frame.at(0x4u);
    make_reader_055(game, reader, methods_08CCD9C0, frame.at(0x1u));
    call_pointer(game, table->callback, {stream, reader, table});
    destroy_reader_055(game.rt, game.ctx, reader, frame.at(0u));
    const u32 enabled = u8_at(game, frame.at(0x1u));
    return mWidget_set_pack_side(game, self, enabled != 0u ? 3u : 0u);
}

// Loads a string from the stream (a1) and calls 0x08966E24(self, string, 0).
GT_FUNCTION(0x08972E2Cu, mWidget_load_minimum_width, Word, (Game &game, Ptr<Object_08808D54> self, u32 stream)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, text, 4u);
    const u32 reader = frame.at(0x8u);
    make_reader_055(game, reader, methods_08CCD9F0, address_of(text));
    call_virtual(game, stream, 8u, {stream, reader});
    destroy_reader_055(game.rt, game.ctx, reader, frame.at(0u));
    return set_size_2(game, self, &text, 0u);
}

// Loads a string from the stream (a1) and calls 0x08966E24(self, 0, string).
GT_FUNCTION(0x08972EF0u, mWidget_load_minimum_height, Word, (Game &game, Ptr<Object_08808D54> self, u32 stream)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, text, 4u);
    const u32 reader = frame.at(0x8u);
    make_reader_055(game, reader, methods_08CCD9F0, address_of(text));
    call_virtual(game, stream, 8u, {stream, reader});
    destroy_reader_055(game.rt, game.ctx, reader, frame.at(0u));
    return set_size_2(game, self, 0u, &text);
}

// Puts a record into the vector of self (a0) at position a1, or appends one when a1 is out of range.
GT_FUNCTION(0x08975C10u, mVectorInterpolator_add_record, Word, (Game &game, Ptr<mVectorInterpolator> self, s32 index)) {
    return add_record_055(game, self, index, 0u);
}

// As 0x08975C10, but in range 0x08BED6FC gets the following element (slot + 0x30) as its second argument.
GT_FUNCTION(0x08975D44u, mVectorInterpolator_add_record_with_next, Word, (Game &game, Ptr<mVectorInterpolator> self, s32 index)) {
    return add_record_055(game, self, index, 0x30u);
}

// Builds in a0 an object from the two floats at a1: 0x08A98C1C makes a container of 2, each float is boxed and stored
// in it, and 0x08A76ABC converts it into the result. Returns a0.
GT_FUNCTION(0x089762F4u, make_float_pair_array, Void, (Game &game, u32 result, Ptr<Object_089762F4_1> pair)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, container, 8u);
    GT_LOCAL(u32, first_box, 4u);
    GT_LOCAL(u32, second_box, 0u);
    ArrayObject_make(game, &container, 2u);

    const u32 first_slot = word(game, container + 0x14u);
    adhoc_new_float_object(game, address_of(first_box), pair->x);
    if (first_slot != address_of(first_box)) gt_core_holder_reset(game, first_slot, first_box);
    gt_core_holder_destroy(game, &first_box);

    const u32 elements = word(game, container + 0x14u);
    adhoc_new_float_object(game, address_of(second_box), pair->y);
    const u32 second_slot = elements + 4u;
    if (second_slot != address_of(second_box)) gt_core_holder_reset(game, second_slot, second_box);
    gt_core_holder_destroy(game, &second_box);

    Holder_copy_3(game, result, &container);
    gt_core_holder_destroy(game, &container);
}

// With `count` (a2) > 0: takes up to two numbers from the virtual +0x54 of objects[1] and objects[2] (a3; defaults
// 1.0 and 0.0) and passes them with a looked-up handle to 0x089772C0.
GT_FUNCTION(0x089780E0u, MUpdateContext_setNarrowingMode, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_089780E0_3> objects)) {
    GT_FRAME(0x40u);
    if (count <= 0) return;
    GT_LOCAL(u32, target_holder, 0u);
    GT_LOCAL(u32, name_holder, 4u);
    GT_LOCAL(Object_08B20920, lookup, 8u);
    mUpdateContext_holder_from(game, &target_holder, source);
    convert_to_string(game, &name_holder, address_of(objects->f0));
    set_entries_and_count_2(game, &lookup, data_narrowing_mode_names);
    const Ptr<Object_08A6BFFC> name = name_holder;
    if (name == 0u) gt_core_null_object_check(game);
    const Ptr<u8> key = func_08A6BFFC(game, name);
    const u32 handle = get_value_or_default(game, pointer_cast<Object_08B209C4>(&lookup), key, 0u);

    float first_value = 1.0f;
    float second_value = 0.0f;
    if (count < 2) {
    } else {
        const u32 second = objects->f4;
        if (second == 0u) gt_core_null_object_check(game);
        first_value = call_slot(game, second, 0x54u, {second}).f0;
        if (count < 3) {
        } else {
            const Ptr<Object_089780E0_third> third = objects->f8;
            if (third == 0u) gt_core_null_object_check(game);
            const u32 method = third->method_table->f54;
            low_word_before(game, method);
            second_value = call_pointer(game, method, {third}).f0;
        }
    }

    const Ptr<Object_089772C0> target = target_holder;
    if (target == 0u) gt_core_null_object_check(game);
    func_089772C0(game, target, handle, first_value, second_value);
    gt_core_holder_destroy(game, &name_holder);
    gt_core_holder_destroy(game, &target_holder);
}

} // namespace gt::game
