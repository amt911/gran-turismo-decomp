// Functions from 0881C000 on, in address order.
#include "gt/globals/08CE2.hpp"
#include "gt/types/0881.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// mCarCollection_serialize_to_new_holder(this, x) -> this: func_0881BBF4(x) -> v; make_holder_from_source(&local, 0, car_collection::compute_data_size(v), 16); serialize_record(v, the
// local object's +0x14); Holder_copy_3(this, &local); the local released.
GT_FUNCTION(0x0881C240u, mCarCollection_serialize_to_new_holder, Word, (Game &game, u32 self, Ptr<Object_0881BBF4> x)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_0881AA44> value = func_0881BBF4(game, x);
    const u32 size = compute_data_size(game, value);
    (void)make_holder_from_source(game, address_of(local_0), 0u, size, 16u);
    (void)serialize_record(game, value, word(game, local_0 + 20u));
    (void)Holder_copy_3(game, self, &local_0);
    (void)gt_core_holder_destroy(game, &local_0);
    return self;
}

GT_FUNCTION(0x0881CCE4u, mCarCollection_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0881CAEC> object = allocate_memory(game, 0x1Cu, 0x4u);
    mCarCollection_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x0881CD34u, mCarCollection_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0881CAEC> block = allocate_memory(game, 0x1Cu, 4u);
    mCarCollection_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x0881CD84u, mCarCollection_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mCarCollection_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x0881D2EC (a0 = the destination string slot, source = unused here, a2 = the argument count, a3 = the argument array): fewer than 3 arguments return 1. Otherwise 0x0881BD98(frame + 4)
// fills a holder whose object (null: 0x08A5BB7C(0x08C98F48)) gives a handle through 0x0881B068, the holder is released with 0x08A5B9EC, and 0x0881BF5C(handle, count, array,
// frame + 0x10, frame + 8) answers an index; when both of its outputs (frame +0x10, +0x14) are -1 the destination gets 0x08A97A6C(frame, 0) (assigned with 0x08A5BAD8(destination, frame
// word) unless it is the frame itself) and the frame is released; otherwise the two array entries at 4 * index (null: 0x08A5BB7C(0x08C98EFC)) answer their virtual +0x3C (first) and +0x30
// (second) and 0x0881AA10(handle, count, first output, second output, frame + 8 word, +0x3C answer, +0x30 answer) runs. v0 = the last callee's.
GT_FUNCTION(0x0881D2ECu, MCarCollection_setFlg, Word, (Game &game, u32 destination, u32 source, s32 count, Ptr<u32> array)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_0881BF5C_4, local_8, 8u);
    GT_LOCAL(Object_0881BF5C_3, local_10, 0x10u);
    if (count < 3) return count < 3 ? 1u : 0u;
    GT_LOCAL(u32, holder, 4u);
    mCarCollection_holder_from(game, &holder, source);
    const Ptr<Object_0881B068> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A880> handle = func_0881B068(game, object);
    gt_core_holder_destroy(game, &holder);
    const u32 index = parse_car_argument(game, address_of(handle->row_count), static_cast<u32>(count), pointer_cast<Object_0881BF5C_2>(array), &local_10, &local_8);
    const u32 first_output = local_10.code_low;
    const u32 second_output = local_10.code_high;
    if (first_output == 0xFFFFFFFFu && second_output == 0xFFFFFFFFu) {
        adhoc_new_bool_object(game, address_of(local_0), 0u);
        if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
        return gt_core_holder_destroy(game, &local_0);
    }
    Ptr<Object_0881D2EC_first> first = array[index];
    if (first == 0u) gt_core_null_object_check(game);
    call_pointer(game, first->method_table->f3C, {first});
    Ptr<Object_0881D2EC_second> second = array[index + 1u];
    if (second == 0u) gt_core_null_object_check(game);
    call_pointer(game, second->method_table->f30, {second});
    return func_0881AA10(game, handle, static_cast<u32>(count), first_output, second_output);
}

// MCarCollection_getNewlyGainedCars(this) — like car_collection::MCarCollection_getMyAllCarCount (0x0881D7F0): a holder made by mCarCollection_holder_from (gt_core_null_object_check(message) when null), v = func_0881B068(object),
// released; a local from list_newly_gained_cars(&local, v) assigned to this and released.
GT_FUNCTION(0x0881DCA8u, MCarCollection_getNewlyGainedCars, Void, (Game &game, u32 self, u32 receiver)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mCarCollection_holder_from(game, &local_4, receiver);
    const Ptr<Object_0881B068> object = local_4;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0881ACB0> value = func_0881B068(game, object);
    (void)gt_core_holder_destroy(game, &local_4);
    (void)list_newly_gained_cars(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

// Releases two handles built from a0/a3 and a frame slot. With a2 <= 0 it returns at once (v0 unchanged). Otherwise 0x0881BD98
// fills sp+8 (its handle goes through 0x0881B068 and is released; an empty handle reports 0x08C98F48 first); the same is done
// for sp+4 with a3 as the second argument. 0x0881B820 combines the two results, 0x08A85B1C fills sp+0 from it, and sp+0 is
// released (0x08A5BAD8 for a0 when it differs from sp+0 first). v0 is that of the last call.
GT_FUNCTION(0x0881E35Cu, MCarCollection_addFrom, Void, (Game &game, u32 owner, u32 source, u32 count, u32 arg3)) {
    GT_FRAME(0x30u);
    if (static_cast<s32>(count) <= 0) return;

    GT_LOCAL(u32, out, 0u);
    GT_LOCAL(u32, slot_a, 8u);
    GT_LOCAL(u32, slot_b, 4u);

    mCarCollection_holder_from(game, &slot_a, source);
    const Ptr<Object_0881B068> first = slot_a;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A880> first_value = func_0881B068(game, first);
    gt_core_holder_destroy(game, &slot_a);

    mCarCollection_holder_from(game, &slot_b, arg3);
    const Ptr<Object_0881B068> second = slot_b;
    if (second == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A880> second_value = func_0881B068(game, second);
    gt_core_holder_destroy(game, &slot_b);

    const u32 combined = add_unowned_car_colors(game, first_value, second_value, 0u);
    adhoc_new_integer_object(game, address_of(out), combined);
    if (owner != address_of(out)) gt_core_holder_reset(game, owner, out);
    gt_core_holder_destroy(game, &out);
}

// holder-core getter rows (0x0881ECEC / 0x0881ED80 are MCarCollection::getFavoriteSize / getCarCountFavorite in config/symbol_addrs.txt)
GT_FUNCTION(0x0881ECECu, MCarCollection_getFavoriteSize, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, result, 0u);
    (void)mCarCollection_holder_from(game, &holder, source);
    const Ptr<Object_0881B068> object = holder;
    if (object == 0u) (void)gt_core_null_object_check(game);
    func_0881B068(game, object);
    (void)gt_core_holder_destroy(game, &holder);
    const u32 value = CarCollection_get_favorite_size(game);
    (void)adhoc_new_integer_object(game, address_of(result), value);
    if (out != address_of(result)) (void)gt_core_holder_reset(game, out, result);
    return gt_core_holder_destroy(game, &result);
}

GT_FUNCTION(0x0881ED80u, MCarCollection_getCarCountFavorite, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, result, 0u);
    (void)mCarCollection_holder_from(game, &holder, source);
    const Ptr<Object_0881B068> object = holder;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 core = func_0881B068(game, object);
    (void)gt_core_holder_destroy(game, &holder);
    const u32 value = CarCollection_get_car_count_favorite(game, core);
    (void)adhoc_new_integer_object(game, address_of(result), value);
    if (out != address_of(result)) (void)gt_core_holder_reset(game, out, result);
    return gt_core_holder_destroy(game, &result);
}

// 0x0881EF0C (a0 = the output holder, source = a source the first callee keeps): 0x0881BD98 builds a handle at sp
// (checked against 0x08C98F48), 0x0881B068 resolves it, 0x0881AA7C reads a value, 0x08A950D0 builds a 0x10-byte
// record at sp+4 from that value, and 0x0881B324 takes the resolved object with the record's word at +0x14. The
// output is released (0x08A5BAD8) when it is not sp+4, then the record (0x08A5B9EC): v0 = that release's answer.
// `lw s0, 0x0(sp)` (tools.sp_loads) is the frame slot the first callee filled, not a register reload: it is the
// `word(rt, handle)` below.
GT_FUNCTION(0x0881EF0Cu, MCarCollection_serializeForTransferring, Word, (Game &game, u32 output, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, handle, 0u);
    GT_LOCAL(u32, record, 4u);
    mCarCollection_holder_from(game, &handle, source);
    const Ptr<Object_0881B068> object = handle;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881AA7C> resolved = func_0881B068(game, object);
    gt_core_holder_destroy(game, &handle);
    const u32 value = func_0881AA7C(game, resolved);
    make_holder_from_source(game, address_of(record), 0u, value, 0x10u);
    const Ptr<Object_0881EF0C_inner> inner = record;
    serialize_header_and_entries(game, resolved, inner->f14);
    if (output != address_of(record)) gt_core_holder_reset(game, output, record);
    return gt_core_holder_destroy(game, &record);
}

// 0x0881F048 (a0 = the destination): a temporary at sp + 4 (0x0881BD98), the object it holds converted by
// 0x0881B068, 0x0881C89C(sp, converted, 0) assigning into *a0 (when it is not sp), then the temporaries destroyed.
GT_FUNCTION(0x0881F048u, MCarCollection_getMyCarCountEachMaker, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0881C89C, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    mCarCollection_holder_from(game, &temporary, source);
    const Ptr<Object_0881B068> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881C89C_1> converted = func_0881B068(game, object);
    gt_core_holder_destroy(game, &temporary);
    count_cars_per_maker(game, &local_0, converted, 0u);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0.f0);
    return gt_core_holder_destroy(game, &local_0.f0);
}

// Accessor of a two-word attribute of the object held by `source`. With a positive count, asks `holder`'s object (virtual 0x50) for the
// value and stores it at +0x18/+0x1C; otherwise builds a long from those two words and leaves it in `out`.
GT_FUNCTION(0x0881F0D8u, mCarCollection_money, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_0881F0D8_3> holder)) {
    GT_FRAME(0x30u);
    if (static_cast<s32>(count) > 0) {
        GT_LOCAL(u32, handle, 8u);
        mCarCollection_holder_from(game, &handle, source);
        const Ptr<Object_0881B068> owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0881F0D8_object> object = func_0881B068(game, owner);
        gt_core_holder_destroy(game, &handle);
        const u32 subject = holder->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const GuestResult value = call_virtual(game, subject, 0x50u, {subject});
        object->f18 = value.v0;
        object->f1C = value.v1;
        return value.v0;
    }
    GT_LOCAL(u32, handle, 4u);
    mCarCollection_holder_from(game, &handle, source);
    const Ptr<Object_0881B068> owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881F0D8_object_v2> object = func_0881B068(game, owner);
    gt_core_holder_destroy(game, &handle);
    GT_LOCAL(u32, result, 0u);
    adhoc_new_long_object(game, &result, 0u, object->f18, object->f1C);
    const u32 appended = result;
    if (out != address_of(result)) gt_core_holder_reset(game, out, appended);
    return gt_core_holder_destroy(game, &result);
}

// 0x0881F1DC (a0 = the text, count = 0 to read and > 0 to write, a3 = a pointer to the holder of the object, field +0x20).
// Written out here rather than through `member_accessor`, which the sibling accessors share: this one's calls pass $source
// on as the previous callee left it.
GT_FUNCTION(0x0881F1DCu, mCarCollection_days, Word, (Game &game, u32 text, u32 source, u32 count, Ptr<Object_0881F1DC_3> holder)) {
    GT_FRAME(0x30u);
    if (static_cast<s32>(count) > 0) {
        const u32 handle = frame.at(0u) + 8u;
        mCarCollection_holder_from(game, handle, source);
        const Ptr<Object_0881B068> owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0881F1DC_object> object = func_0881B068(game, owner);
        gt_core_holder_destroy(game, handle);
        const Ptr<Object_0881F1DC_subject> subject = holder->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 loaded = subject->days;
        const u32 value = call_pointer(game, word(game, loaded + 0x3Cu), {subject}).v0;
        object->f20 = value;
        return value;
    }
    const u32 handle = frame.at(0u) + 4u;
    mCarCollection_holder_from(game, handle, source);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881F1DC_object_v2> object = func_0881B068(game, owner);
    gt_core_holder_destroy(game, handle);
    adhoc_new_integer_object(game, frame.at(0u), object->f20);
    const u32 appended = word(game, frame.at(0u));
    // the beq's delay slot (lw $source) runs whether or not the branch is taken
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, appended);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// --- the word-field accessors ---
// 0x0881F2D8: `member_accessor` with field 0x24, written out here because the shape reads source across its calls. source is
// caller-saved, so every call below that does not set it runs with the previous callee's source (`call_keeping_a1` hands it
// back), and the exit's v0 / v1 / f0 are the last callee's. In the read path the `beq`'s delay slot (0881F3A4) loads
// source = word(sp) before either outcome, so the fall-through's final 0x08A5B9EC (0881F3B0) sees that word; on the taken
// path 0x08A5BAD8 (0881F3A8) runs in between and the final call sees its source instead.
GT_FUNCTION(0x0881F2D8u, mCarCollection_give_car_num, Word, (Game &game, u32 text, u32 source, u32 count, Ptr<Object_0881F2D8_3> holder)) {
    GT_FRAME(0x30u);
    if (static_cast<s32>(count) > 0) {
        const u32 handle = frame.at(0u) + 8u;
        mCarCollection_holder_from(game, handle, source);
        const Ptr<Object_0881B068> owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0881F2D8_object> object = func_0881B068(game, owner);  // s1 = its v0, in the next call's delay slot
        gt_core_holder_destroy(game, handle);
        const Ptr<Object_0881F2D8_subject> subject = holder->f0;
        // `bnel`: with a subject the delay slot loads v1 = word(subject) and the error call is skipped; with none the
        // error call runs first and v1 is loaded afterwards, from address 0.
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 loaded = subject->car_num;
        const u32 value = call_pointer(game, word(game, loaded + 0x3Cu), {subject}).v0;
        object->f24 = value;
        return value;
    }
    const u32 handle = frame.at(0u) + 4u;
    mCarCollection_holder_from(game, handle, source);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881F2D8_object_v2> object = func_0881B068(game, owner);
    gt_core_holder_destroy(game, handle);
    adhoc_new_integer_object(game, frame.at(0u), object->f24);
    const u32 appended = word(game, frame.at(0u));
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, appended);  // the delay slot's source, for the case the beq skips 0x08A5BAD8
    return gt_core_holder_destroy(game, frame.at(0u));
}

// MCarCollection_getListupCount(target, key, count, args): with x = args->+0's and y = args->+4's virtual slot 0x30 (0 when count is below 1
// / 2; gt_core_null_object_check(0x08C98EFC) first for a null object) and r = func_0881B068(w) for the word w of the value object
// mCarCollection_holder_from(temp, key) fills (gt_core_null_object_check(0x08C98F48) when 0; destroyed after): adhoc_new_integer_object(temp,
// list_filtered_cars(r, 0, x, y)) builds a value object that goes to target.
GT_FUNCTION(0x0881F8A8u, MCarCollection_getListupCount, Word, (Game &game, u32 target, u32 key, u32 count, Ptr<Object_0881F8A8_3> args)) {
    GT_FRAME(0x30u);
    const auto slot = [&](Ptr<Object_0881F8A8_3> address) {
        const u32 object = address->f0;
        if (object == 0u) gt_core_null_object_check(game);
        return call_virtual(game, object, 0x30u, {object}).v0;
    };
    const u32 first = signed_of(count) > 0 ? slot(args) : 0u;
    const u32 second = signed_of(count) < 2 ? 0u : slot(args + 4u);
    GT_LOCAL(u32, source, 4u);
    mCarCollection_holder_from(game, &source, key);
    const Ptr<Object_0881B068> value = source;
    if (value == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881F5CC> found = func_0881B068(game, value);
    gt_core_holder_destroy(game, &source);
    const u32 result = list_filtered_cars(game, found, 0u, first, second);
    GT_LOCAL(u32, temporary, 0u);
    adhoc_new_integer_object(game, address_of(temporary), result);
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        return gt_core_holder_destroy(game, &temporary);
    }
}

GT_FUNCTION(0x0881FAF8u, allocate_entry_array, Void, (Game &game, u32 count)) {
    GT_FRAME(0x10u);
    const u32 answer = count;
    const u32 byte_size = count << 4;
    g_entry_array_count = answer;
    const u32 answer_2 = static_cast<u32>(operator_new_array(game, byte_size));
    g_entry_array = answer_2;
}

// 0x0881FB28 (index = index, a1 = source of four words): the four words go to entry `index` of the 16-byte table at
// 0x08CE2ACC, the word from +0xC first; v0 = that word.
GT_FUNCTION(0x0881FB28u, set_entry_at_index, Void, (Game &game, u32 index, Ptr<Object_0881FB28_1> source)) {
    const Ptr<Object_0881FB28_dest> dest = g_entry_array + (index << 4);
    const u32 first = source->f0;
    const u32 fourth = source->fC;
    const u32 second = source->f4;
    const u32 third = source->f8;
    dest->fC = fourth;
    dest->f0 = first;
    dest->f4 = second;
    dest->f8 = third;
}

// Compares the floats at +8 of self and object: -1, 0 or 1.
GT_FUNCTION(0x0881FB5Cu, compare_by_float_field, Word, (Game &game, Ptr<Object_0881FB5C> self, Ptr<Object_0881FB5C_1> object)) {
    const float left = self->float_field;
    const float right = object->float_field;
    s32 order = 0;
    if (!(left == right)) order = left < right ? -1 : 1;
    return static_cast<u32>(order);
}

// free_entry_array(): operator_delete_array(the object at 0x08CE2ACC) when set; both words 0x08CE2ACC and 0x08CE2AD0 cleared.
GT_FUNCTION(0x0881FC80u, free_entry_array, Void, (Game &game)) {
    const u32 object = g_entry_array;
    {
        GT_FRAME(0x10u);
        if (object != 0u) (void)operator_delete_array(game, object);
    }
    g_entry_array_count = 0u;
    g_entry_array = 0u;
}

} // namespace gt::game
