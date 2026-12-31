// Functions from 08830000 on, in address order.
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08830350u, MOrganizer_getSlotIDListOnGrid, Word, (Game &game, u32 result_slot, u32 holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, temp_ref, 0u);
    GT_LOCAL(u32, self_ref, 4u);
    GT_LOCAL(u32, list_ref, 8u);
    mOrganizer_holder_from(game, &self_ref, holder);  // cast of self into the Ref at sp+4
    const Ptr<Object_0881B068> self = self_ref;
    if (self == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> object = func_088294D0(game, self);
    gt_core_holder_destroy(game, &self_ref);
    const Ptr<Object_08830350_record> record = func_0885EDF8(game, object);
    const Ptr<Object_08861CB0_1> table_owner = address_of(record->table_owner);
    const s32 count = static_cast<s32>(func_0885EC1C(game, object));
    ArrayObject_make(game, &list_ref, static_cast<u32>(count));
    if (count > 0) {
        s32 i = 0;
        do {
            const u32 entry = find_key_in_first_four(game, table_owner, static_cast<u32>(i));
            const u32 slot = word(game, list_ref + 0x14u) + static_cast<u32>(i) * 4u;
            ++i;
            adhoc_new_integer_object(game, address_of(temp_ref), entry);
            if (slot != address_of(temp_ref)) gt_core_holder_reset(game, slot, temp_ref);
            gt_core_holder_destroy(game, &temp_ref);
        } while (count != i);
    }
    if (result_slot != address_of(list_ref)) gt_core_holder_reset(game, result_slot, list_ref);
    return gt_core_holder_destroy(game, &list_ref);
}

GT_FUNCTION(0x08830554u, MOrganizer_getEntriedCarParameters, Word, (Game &game, u32 result_slot, u32 self_ref, s32 argc, Ptr<Object_08830554_3> argv)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, box, 0u);      // the entry box Ref
    GT_LOCAL(u32, index_box, 4u);  // the boxed index Ref
    GT_LOCAL(u32, self, 8u);     // `self` cast
    GT_LOCAL(u32, result, 0xCu);   // the result Array
    GT_LOCAL(u32, pair_value, 0x10u);    // the pair_value Array

    mOrganizer_holder_from(game, &self, self_ref);
    if (self == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0885EC28> viewer = func_088294D0(game, self);
    gt_core_holder_destroy(game, &self);

    u32 flag = 0u;
    if (argc > 0) {
        const Ptr<Object_08830554_first> first = argv->f0;
        if (first == 0u) (void)gt_core_null_object_check(game);
        flag = call_pointer(game, first->method_table->f30, {first}).v0;
    }

    hArray_new_object(game, &result);
    for (s32 index = 0;; ++index) {
        const s32 count = static_cast<s32>(func_0885EC1C(game, viewer));
        if (!(index < count)) break;
        const Ptr<Object_08857B24_1> entry = get_entry_car_parameter(game, viewer, static_cast<u32>(index));
        if (entry == 0u) continue;

        ArrayObject_make(game, &pair_value, 2u);
        u32 slot = word(game, pair_value + 0x14u);
        adhoc_new_integer_object(game, address_of(index_box), static_cast<u32>(index));
        if (slot != address_of(index_box)) (void)gt_core_holder_reset(game, slot, index_box);
        gt_core_holder_destroy(game, &index_box);

        slot = word(game, pair_value + 0x14u) + 4u;
        make_car_parameter_holder(game, address_of(box), entry, flag);
        if (slot != address_of(box)) (void)gt_core_holder_reset(game, slot, box);
        gt_core_holder_destroy(game, &box);

        const Ptr<Object_08830554_array> array = result;
        if (array == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_08B8A03C> items = address_of(array->items);
        Ptr<Object_08B859C4_1> end = items->end;
        if (end == items->capacity) {
            insert_into_holder_vector(game, items, end, &pair_value);
        } else {
            if (end != 0u) {
                Holder_copy_3(game, end, &pair_value);
                end = items->end;
            }
            items->end = end + 4u;
        }
        gt_core_holder_destroy(game, &pair_value);
    }
    if (result_slot != address_of(result)) (void)gt_core_holder_reset(game, result_slot, result);
    return gt_core_holder_destroy(game, &result);
}

// MOrganizer_getEntriedCarParameter(target, receiver, count, args): nothing when count <= 0. With r = func_088294D0(w) for the word w of the value
// object mOrganizer_holder_from fills (gt_core_null_object_check(0x08C9A2F8) when 0; destroyed after) and i = args->+0's virtual slot 0x3C
// (nothing when negative): e = get_entry_car_parameter(r, i); when e is set make_car_parameter_holder(temp, e, count >= 2 ? args->+4's virtual
// slot 0x30 : 0) builds a value object that goes to target (gt_core_null_object_check(0x08C9A2B4) first for a null argument object).
GT_FUNCTION(0x0883074Cu, MOrganizer_getEntriedCarParameter, Void, (Game &game, u32 target, u32 receiver, u32 count, Ptr<Object_0883074C_3> args)) {
    if (signed_of(count) <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, temporary, 0u);
    GT_LOCAL(u32, source, 4u);
    mOrganizer_holder_from(game, &source, receiver);
    const Ptr<Object_0881B068> value = source;
    if (value == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885EC28> found = func_088294D0(game, value);
    gt_core_holder_destroy(game, &source);
    u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 index = call_virtual(game, object, 0x3Cu, {object}).v0;
    if (signed_of(index) < 0) return;
    u32 extra = 0u;
    if (!(signed_of(count) < 2)) {
        object = args->f4;
        if (object == 0u) gt_core_null_object_check(game);
        extra = call_virtual(game, object, 0x30u, {object}).v0;
    }
    const Ptr<Object_08857B24_1> entry = get_entry_car_parameter(game, found, index);
    if (entry == 0u) return;
    make_car_parameter_holder(game, address_of(temporary), entry, extra);
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
}

GT_FUNCTION(0x08830BA4u, MOrganizer_hasValidNetworkGameInformation, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const Ptr<Object_08B0980C> first = func_08B0979C(game);
    const Ptr<Object_08B089EC> second = func_08B0980C(game, first);
    adhoc_new_bool_object(game, address_of(slot), func_08B089EC(game, second));
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08830BFCu, MOrganizer_restartNetworkRace, Word, (Game &game, u32 result_slot, u32 self_ref, s32 argc, Ptr<Object_08830BFC_3> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, result, 0u);  // the boxed result
    GT_LOCAL(u32, holder, 4u);  // the first argument cast
    GT_LOCAL(u32, self, 8u);    // `self` cast

    mOrganizer_holder_from(game, &self, self_ref);
    const Ptr<Object_0881B068> organizer = self;  // read before the check, as the original keeps it
    if (organizer == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08860500> viewer = func_088294D0(game, organizer);
    gt_core_holder_destroy(game, &self);

    u32 count = 0u;
    if (argc >= 2) {
        const Ptr<Object_08830BFC_second> second = argv->f4;
        if (second == 0u) (void)gt_core_null_object_check(game);
        count = call_pointer(game, second->method_table->f3C, {second}).v0;
    }

    u32 answer;
    if (argc > 0 && argv->f0 != 0u) {
        mRaceParameter_holder_from(game, &holder, argv);
        const u32 first = holder;
        if (first == 0u) (void)gt_core_null_object_check(game);
        const u32 value = func_08846E50(game, first);
        answer = rebuild_flagged_list_and_apply(game, viewer, value, 0u, count != 0u ? 1u : 0u);
        gt_core_holder_destroy(game, &holder);
    } else {
        answer = rebuild_flagged_list_and_apply(game, viewer, 0u, 1u, count != 0u ? 1u : 0u);
    }

    adhoc_new_integer_object(game, address_of(result), answer != 0u ? 1u : 0u);
    if (result_slot != address_of(result)) (void)gt_core_holder_reset(game, result_slot, result);
    return gt_core_holder_destroy(game, &result);
}

// ---------------------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------------------------------
// 0x08830FCC (a0 = destination, a2 = count, a3 = spec): builds the float vectors the spec's components yield and runs 0x088E0984.
GT_FUNCTION(0x08830FCCu, MOrganizer_addCourseGadget, Word, (Game &game, u32 destination, u32 source, s32 count, Ptr<Object_08830FCC_3> spec)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Vector3, local_10, 0x10u);
    if (count < 2) {
        return 1u;
    }
    GT_LOCAL(u32, holder, 4u);
    mOrganizer_holder_from(game, &holder, source);
    const Ptr<Object_0881B068> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> first = func_088294D0(game, object);
    gt_core_holder_destroy(game, &holder);
    const Ptr<Object_08865F04_2> handle = func_0885EDF8(game, first);
    u32 node = spec->node;
    if (node == 0u) gt_core_null_object_check(game);
    const u32 kind = call_virtual(game, node, 0x3Cu, {node}).v0;
    GT_LOCAL(Object_08830FCC_slot_component, vec_a, 8u);
    hArray_holder_from(game, pointer_cast<u32>(&vec_a), address_of(spec->vec_a));
    // The k-th component node of the vector held at `slot`: its float, through the virtual at +0x54.
    auto component = [&](Ptr<Object_08830FCC_slot_component> slot, u32 k) {
        const Ptr<u32> table = slot->f0->f14;
        const u32 item = table[k];
        if (item == 0u) gt_core_null_object_check(game);
        return call_virtual(game, item, 0x54u, {item}).f0;
    };
    bits(local_10.x) = 0u;
    bits(local_10.y) = 0u;
    bits(local_10.z) = 0u;
    local_10.x = component(&vec_a, 0u);
    local_10.y = component(&vec_a, 1u);
    local_10.z = component(&vec_a, 2u);
    u32 built;
    if (count >= 3) {
        GT_LOCAL(Object_08830FCC_slot_component, vec_b, 0xCu);
        hArray_holder_from(game, pointer_cast<u32>(&vec_b), address_of(spec->vec_b));
        put(game, frame.at(0x1Cu), 0u);
        put(game, frame.at(0x20u), 0u);
        put(game, frame.at(0x24u), 0u);
        put(game, frame.at(0x28u), 0u);
        put_float(game, frame.at(0x1Cu), component(&vec_b, 0u));
        put_float(game, frame.at(0x20u), component(&vec_b, 1u));
        put_float(game, frame.at(0x24u), component(&vec_b, 2u));
        put_float(game, frame.at(0x28u), component(&vec_b, 3u));
        built = add_item_for_key(game, handle, kind, &local_10, frame.at(0x1Cu), 0u, 0u);
        gt_core_holder_destroy(game, pointer_cast<u32>(&vec_b));
    } else {
        built = add_item_for_key(game, handle, kind, &local_10, 0u, 0u, 0u);
    }
    adhoc_new_integer_object(game, address_of(local_0), built);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, pointer_cast<u32>(&vec_a));
}

// Sends a game event (type at event+0, fields from +8) to the script side; returns 1 when sent. The target and source objects are the live
// ones behind 0x08CE2B60 / 0x08CE2B5C (read under the lock 0x08CE2B64). Each field becomes a script value assigned into the next element of
// an 8-value argument array. Types 30-32 and 40+ send nothing.
GT_FUNCTION(0x08831648u, send_event_to_script, Word, (Game &game, u32, Ptr<Object_08831648_1> event)) {
    GT_FRAME(0x180u);
    constexpr u32 guard = &g_organizer_callback_mutex;
    const auto live = [&](Ptr<Object_08831648_global_live> global) {
        gt_libc_page_heap_heap_lock(game, guard);
        const Ptr<Object_08831648_object> object = global->f0;
        const Ptr<Object_08831648_object> result = (object != 0u && object->f4 != 0u) ? object : nullptr;
        gt_libc_page_heap_heap_unlock(game, guard);
        return result;
    };
    const Ptr<Object_08809BB0_1> target = pointer_cast<Object_08809BB0_1>(live(pointer_cast<Object_08831648_global_live>(&g_first_event_callback_2)));
    if (target == 0u) return 0u;
    const u32 source = live(pointer_cast<Object_08831648_global_live>(&g_second_event_callback_2));
    if (source == 0u) return 0u;
    GT_LOCAL(u32, args, 0x130u);
    // The second argument register, as the last call left it: the 64-bit conversions are handed it unchanged.
    u32 spare = call_address(game, 0x08A98C1Cu, {address_of(args), 8u}).a1;
    u32 next = 0u;
    // Where the next value goes. The original reads the array's storage before it makes the conversion.
    const auto storage = [&] { return word(game, args + 0x14u); };
    // The converted value in `slot_at` goes into the next element of the array.
    const auto store = [&](u32 elements, Ptr<Object_08831648_slot_at_store> slot_at) {
        const u32 element = elements + next * 4u;
        ++next;
        if (element != slot_at) gt_core_holder_reset(game, element, slot_at->f0);
        spare = call_address(game, 0x08A5B9ECu, {slot_at}).a1;
    };
    const auto field = [&](u32 offset) { return word(game, event + offset); };
    const auto byte_field = [&](u32 offset) { return u32(event->event_data[offset]); };
    const auto byte_value = [&](u32 offset, u32 value) {
        const u32 slot_at = frame.at(offset);
        const u32 elements = storage();
        adhoc_new_bool_object(game, slot_at, value);
        store(elements, slot_at);
    };
    const auto word_value = [&](u32 offset, u32 value) {
        const u32 slot_at = frame.at(offset);
        const u32 elements = storage();
        adhoc_new_integer_object(game, slot_at, value);
        store(elements, slot_at);
    };
    const auto long_value = [&](u32 offset, u32 low, u32 high) {
        const u32 slot_at = frame.at(offset);
        const u32 elements = storage();
        adhoc_new_long_object(game, slot_at, spare, low, high);
        store(elements, slot_at);
    };
    const auto ulong_value = [&](u32 offset, u32 value) {
        const u32 slot_at = frame.at(offset);
        const u32 elements = storage();
        new_long_holder_from_words(game, slot_at, spare, value, 0u);
        store(elements, slot_at);
    };
    const auto float_value = [&](u32 offset, float value) {
        const u32 slot_at = frame.at(offset);
        const u32 elements = storage();
        adhoc_new_float_object(game, slot_at, value);
        store(elements, slot_at);
    };
    const auto string_value = [&](u32 text_offset, u32 offset, u32 tag) {
        const u32 text = frame.at(text_offset);
        const u32 slot_at = frame.at(offset);
        const u32 elements = storage();
        String_from_text(game, text, event + 0x18u, frame.at(tag));
        StringObject_make(game, slot_at, text);
        store(elements, slot_at);
        const u32 characters = word(game, text);
        const u32 rep = characters - 0xCu;
        if (rep == &g_empty_string_sentinel) return;
        if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) > 0) return;
        String_free_block(game, rep);
    };
    const auto sext = [](u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 31); };
    u32 name = 0u;
    switch (field(0u) < 40u ? field(0u) : 30u) {
    case 0: {
        const u32 first = byte_field(8u);
        const u32 second = byte_field(9u);
        byte_value(0x12Cu, first); byte_value(0x128u, second); name = text_08C9B200; break;
    }
    case 1: name = text_08C9B20C; break;
    case 2:
        word_value(0x124u, field(8u)); byte_value(0x120u, byte_field(0xCu)); long_value(0x11Cu, field(0x10u), field(0x14u));
        string_value(0x114u, 0x118u, 3u); name = text_08C9B220; break;
    case 3:
        word_value(0x110u, field(8u)); byte_value(0x10Cu, byte_field(0xCu)); long_value(0x108u, field(0x10u), field(0x14u));
        string_value(0x100u, 0x104u, 2u); name = text_08C9B22C; break;
    case 4: name = text_08C9B238; break;
    case 5: name = text_08C9B248; break;
    case 6: {
        const u32 value = field(8u);
        float converted = static_cast<float>(static_cast<s32>(value));
        if (static_cast<s32>(value) < 0) {
            const float half = static_cast<float>(static_cast<s32>((value >> 1) | (value & 1u)));
            converted = half + half;
        }
        float_value(0xFCu, converted / 1000.0f);
        name = text_08C9B258;
        break;
    }
    case 7: word_value(0xF8u, field(8u)); name = text_08C9B26C; break;
    case 8: word_value(0xF4u, field(8u)); name = text_08C9B278; break;
    case 9: word_value(0xECu, field(8u)); name = text_08C9B298; break;
    case 10: long_value(0xF0u, field(8u), field(0xCu)); name = text_08C9B28C; break;
    case 11: byte_value(0xE8u, byte_field(8u)); word_value(0xE4u, field(0xCu)); name = text_08C9B2A8; break;
    case 12: {
        const u32 first = field(8u);
        const u32 second = field(0x10u);
        const u32 third = field(0xCu);
        const u32 flag = byte_field(0x14u);
        word_value(0xE0u, first); word_value(0xDCu, second); word_value(0xD8u, third); byte_value(0xD4u, flag);
        name = text_08C9B2B8; break;
    }
    case 13: {
        const u32 first = field(8u);
        const u32 second = field(0xCu);
        const u32 third = byte_field(0x10u);
        const u32 fourth = byte_field(0x11u);
        word_value(0xD0u, first); word_value(0xCCu, second); byte_value(0xC8u, third); byte_value(0xC4u, fourth);
        name = text_08C9B2C4; break;
    }
    case 14: {
        const u32 first = field(8u);
        const u32 second = field(0xCu);
        const u32 third = field(0x10u);
        word_value(0xC0u, first); word_value(0xBCu, second); word_value(0xB8u, third); name = text_08C9B2D0; break;
    }
    case 15: {
        const u32 first = field(8u);
        const u32 second = field(0xCu);
        word_value(0xB4u, first); word_value(0xB0u, second); name = text_08C9B2DC; break;
    }
    case 16: word_value(0xACu, field(8u)); name = text_08C9B2F0; break;
    case 17: word_value(0xA8u, field(8u)); name = text_08C9B304; break;
    case 18: word_value(0xA4u, field(8u)); word_value(0xA0u, field(0xCu)); word_value(0x9Cu, field(0x10u)); word_value(0x98u, field(0x14u));
        name = text_08C9B31C; break;
    case 19: {
        const u32 first = field(8u);
        const u32 second = field(0xCu);
        const u32 third = field(0x10u);
        const float fourth = event->f14;
        const float fifth = event->f18;
        word_value(0x94u, first); word_value(0x90u, second); word_value(0x8Cu, third);
        float_value(0x88u, fourth); float_value(0x84u, fifth); name = text_08C9B32C; break;
    }
    case 20: {
        const u32 first = field(8u);
        const u32 second = field(0xCu);
        word_value(0x80u, first); word_value(0x7Cu, second); name = text_08C9B340; break;
    }
    case 21: ulong_value(0x78u, field(8u)); ulong_value(0x74u, field(0xCu)); name = text_08C9B35C; break;
    case 22: ulong_value(0x70u, field(8u)); ulong_value(0x6Cu, field(0xCu)); name = text_08C9B368; break;
    case 23: word_value(0x68u, field(0x10u)); word_value(0x64u, field(8u)); word_value(0x60u, field(0xCu)); name = text_08C9B378; break;
    case 24: word_value(0x5Cu, field(8u)); word_value(0x58u, field(0xCu)); name = text_08C9B390; break;
    case 25: name = text_08C9B3A4; break;
    case 26: name = text_08C9B41C; break;
    case 27: name = text_08C9B3B8; break;
    case 28: word_value(0x54u, field(8u)); word_value(0x50u, field(0xCu)); name = text_08C9B3CC; break;
    case 29: word_value(0x18u, field(8u)); word_value(0x14u, field(0xCu)); word_value(0x10u, field(0x10u)); name = text_08C9B440; break;
    case 33: word_value(0x34u, field(8u)); name = text_08C9B3EC; break;
    case 34: word_value(0x30u, field(8u)); name = text_08C9B3F4; break;
    case 35: word_value(0x2Cu, field(8u)); name = text_08C9B400; break;
    case 36:
        word_value(0x4Cu, field(8u)); word_value(0x48u, field(0xCu)); word_value(0x44u, field(0x10u)); word_value(0x40u, field(0x14u));
        word_value(0x3Cu, field(0x18u)); word_value(0x38u, field(0x1Cu)); name = text_08C9B3DC; break;
    case 37: {
        const u32 first = field(8u);
        const u32 second = field(0xCu);
        const u32 third = byte_field(0x10u);
        const u32 fourth = byte_field(0x11u);
        word_value(0x28u, first); word_value(0x24u, second); byte_value(0x20u, third); byte_value(0x1Cu, fourth);
        name = text_08C9B40C; break;
    }
    case 38:
        long_value(0xCu, field(8u), field(0xCu)); long_value(8u, field(0x10u), sext(field(0x10u)));
        long_value(4u, field(0x14u), sext(field(0x14u))); name = text_08C9B450; break;
    case 39: name = text_08C9B430; break;
    default: break;  // 30-32 (and 40+): nothing to send
    }
    u32 sent = 0u;
    if (name != 0u) {
        post_script_event(game, target, source, name, address_of(args));
        sent = 1u;
    }
    gt_core_holder_destroy(game, &args);
    return sent;
}

// MOrganizer_getRaceDisplayReport(result, source, count, values): copies the 0x26D0-byte block get_current_block_address of the object found
// through mOrganizer_holder_from / func_088294D0 / func_0885EE58 into a fresh zeroed allocation; with count > 0 and a non-zero
// values[0]->slot 0x3C, format_report_times(copy, values[1]->slot 0x3C, values[2]->slot 0x3C) adjusts it. Then
// result = make_record_object(..., create_race_display_report's object, copy, -1, 0x08829348, 0). Null objects go to gt_core_null_object_check first.
GT_FUNCTION(0x08832C48u, MOrganizer_getRaceDisplayReport, Word, (Game &game, u32 result, u32 source, u32 count, Ptr<u32> values)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const auto checked = [&](u32 object, u32 message) {
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    GT_LOCAL(u32, found, 4u);
    mOrganizer_holder_from(game, &found, source);
    const u32 owner = func_088294D0(game, checked(found, text_08C9A2F8));
    gt_core_holder_destroy(game, &found);
    const Ptr<Object_088936D4> model = func_0885EE58(game, owner);
    const Ptr<Object_08892C28> copy = static_cast<u32>(operator_new(game, 0x26D0u));
    gt_libc_memset(game, address_of(copy->f0), 0u, 0x26D0u);
    const u32 block = get_current_block_address(game, model);
    for (u32 offset = 0u; offset < 0x26D0u; offset += 4u) put(game, copy + offset, word(game, block + offset));
    const auto value_of = [&](u32 index) {
        const u32 object = checked(values[index], text_08C9A2B4);
        return call_virtual(game, object, 0x3Cu, {object}).v0;
    };
    if (signed_of(count) > 0 && value_of(0u) != 0u) {
        const u32 first = value_of(1u);
        const u32 second = value_of(2u);
        format_report_times(game, copy, first, second);
    }
    GT_LOCAL(u32, made, 8u);
    create_race_display_report(game, address_of(made));
    const u32 maker = checked(made, text_08C9B1D4);
    make_record_object(game, &local_0, maker, address_of(copy->f0), 0xFFFFFFFFu, 0x08829348u, 0u);
    gt_core_holder_reset(game, result, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08832E2Cu, MOrganizer_getRaceDisplayState, Word, (Game &game, u32 result_slot, u32 self_ref, s32 argc, Ptr<Object_08832E2C_3> argv)) {
    constexpr u32 kRecordSize = 0x14Cu;
    constexpr u32 kCallback = 0x08829350u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, wrapped, 0u);  // the Ref 0x08A52AB8 fills
    GT_LOCAL(u32, self, 4u);     // `self` cast
    GT_LOCAL(u32, loaded, 8u);   // the Ref 0x088221F4 loads

    u32 number = 0u;
    if (argc > 0) {
        const Ptr<Object_08832E2C_first> first = argv->f0;
        if (first == 0u) (void)gt_core_null_object_check(game);
        number = call_pointer(game, first->method_table->f3C, {first}).v0;
    }

    mOrganizer_holder_from(game, &self, self_ref);
    if (self == 0u) (void)gt_core_null_object_check(game);
    const u32 viewer = func_088294D0(game, self);
    gt_core_holder_destroy(game, &self);
    const Ptr<Object_088936F8> table = func_0885EE58(game, viewer);

    const Ptr<u8> block = static_cast<u32>(operator_new(game, kRecordSize));
    gt_libc_memset(game, block, 0u, kRecordSize);
    const u32 record = get_race_display_record(game, table, number);
    for (u32 offset = 0u; offset < kRecordSize; offset += 4u) put(game, block + offset, word(game, record + offset));

    create_race_display_state(game, address_of(loaded));
    const u32 holder = loaded;
    if (holder == 0u) (void)gt_core_null_object_check(game);
    make_record_object(game, &wrapped, holder, block, 0xFFFFFFFFu, kCallback, 0u);
    if (result_slot != address_of(wrapped)) (void)gt_core_holder_reset(game, result_slot, wrapped);
    gt_core_holder_destroy(game, &wrapped);
    return gt_core_holder_destroy(game, &loaded);
}

// MOrganizer_getCarOrderList(target): e = get_current_block_address(func_0885EE58(func_088294D0(w))) for the word w of the value object
// mOrganizer_holder_from fills (gt_core_null_object_check(0x08C9A2F8) when 0; destroyed after); an array value object of n = e->+4 (signed
// halfword) elements is made by ArrayObject_make in the frame, element i set from adhoc_new_integer_object(temp, the signed halfword
// e->+(0x558 + 2i)); the array goes to target.
GT_FUNCTION(0x08832FC4u, MOrganizer_getCarOrderList, Word, (Game &game, u32 target, u32 receiver)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, temporary, 0u);
    GT_LOCAL(u32, source, 4u);
    GT_LOCAL(u32, array, 8u);
    mOrganizer_holder_from(game, &source, receiver);
    const Ptr<Object_0881B068> value = source;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 found = func_088294D0(game, value);
    gt_core_holder_destroy(game, &source);
    const Ptr<Object_088936D4> owner = func_0885EE58(game, found);
    const Ptr<Object_08832FC4_entry> entry = get_current_block_address(game, owner);
    const u32 count = static_cast<u32>(static_cast<s32>(static_cast<s16>(entry->count)));
    ArrayObject_make(game, &array, count);
    for (u32 index = 0u; signed_of(index) < signed_of(count); ++index) {
        const u32 element = word(game, array + 0x14u) + index * 4u;
        adhoc_new_integer_object(game, address_of(temporary), static_cast<u32>(static_cast<s32>(static_cast<s16>(entry->car_order_list[index]))));
        {
            if (element != address_of(temporary)) gt_core_holder_reset(game, element, temporary);
            gt_core_holder_destroy(game, &temporary);
        }
    }
    {
        if (target != address_of(array)) gt_core_holder_reset(game, target, array);
        return gt_core_holder_destroy(game, &array);
    }
}

// 0x088333C0: create(frame+4) → lookup → destroy(frame+4) → 0x0885EDF8, whose result plus 0xC is the value.
GT_FUNCTION(0x088333C0u, MOrganizer_getBackRaceParameter, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    mOrganizer_holder_from(game, &temporary, source);
    const Ptr<Object_0881B068> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> found = func_088294D0(game, object);
    gt_core_holder_destroy(game, &temporary);
    const u32 converted = func_0885EDF8(game, found);
    mRaceParameter_new_object_for(game, address_of(local_0), converted + 0xCu);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08833574 (a0 = output): resolves an object through three lookups, and for a positive count builds and copies a
// range of that many entries into the output through 0x08A44D9C.
GT_FUNCTION(0x08833574u, MOrganizer_getSaveGhostBuffer, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], sp, 0u);
    mOrganizer_holder_from(game, &sp[1], source);
    const Ptr<Object_0881B068> object = sp[1];
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = func_088294D0(game, object);
    gt_core_holder_destroy(game, &sp[1]);
    const u32 second = func_0885EE70(game, first);
    const Ptr<Object_088914A0> third = func_08891644(game, second);
    const u32 count = pack_current_slot_data(game, third);
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_0880D054_2> buffer = allocate_with_retry(game, count);
        const Ptr<u8> range = func_088914A0(game, third);
        gt_libc_memcpy(game, buffer, range, count);
        create_blob_holder_2(game, &sp[0], buffer, count, 1u);
        if (out != address_of(sp[0])) gt_core_holder_reset(game, out, sp[0]);
        gt_core_holder_destroy(game, &sp[0]);
    }
}

// 0x0883365C (a0 = the output string): converts a looked-up object (0x088297A8/0x088294D0, asserted non-null) through
// 0x0885EE70, asks 0x08891608 whether there is anything, allocates 0x08892138's size with 0x08B2B5E0, fills it with
// 0x08B79A88 from 0x088915E0's count and formats it with 0x08A44D9C. v0 = 0 when there was nothing, else the release.
GT_FUNCTION(0x0883365Cu, MOrganizer_getReplayBuffer, Word, (Game &game, u32 out, u32 source)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, handle, 4u);
    mOrganizer_holder_from(game, &handle, source);
    const Ptr<Object_0881B068> holder = handle;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 converted = func_088294D0(game, holder);
    gt_core_holder_destroy(game, &handle);
    const Ptr<Object_088915E0> object = func_0885EE70(game, converted);
    if ((result = has_valid_replay_header_2(game, pointer_cast<Object_08891608>(object))) == 0u) return result;  // v0 = 0, as the test leaves it
    func_088915F0(game, object);
    func_08891600(game, object);
    const u32 size = func_08892138(game, object);
    const Ptr<Object_0880D054_2> buffer = allocate_with_retry(game, size);
    const Ptr<u8> count = func_088915E0(game, object);
    gt_libc_memcpy(game, buffer, count, size);
    create_blob_holder_2(game, &local_0, buffer, size, 0x1u);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Releases handles built in a frame: sp+4 comes from 0x088297A8 (empty reports 0x08C9A2F8) and is passed to 0x088294D0 (its
// result is kept) and released; sp+8 goes to 0x08A449B8 with a3, then its word X (empty reports 0x08C9A304, and the word is read
// again) gives the next word Y at +0x14 (read as the second argument) and the handle Y (empty reports 0x08C9A304 again), whose
// +0x18 word is the third argument of 0x0885E144(kept result, word(X+0x14), word(Y+0x18)). Its result goes to 0x08A97A6C(sp, r),
// sp is released (0x08A5BAD8 for a0 when different), then sp and sp+8 are released. A zero a2 returns at once (v0 unchanged).
GT_FUNCTION(0x08833754u, MOrganizer_checkReplayBuffer, Void, (Game &game, u32 owner, u32 source, u32 count, u32 arg3)) {
    GT_FRAME(0x30u);
    if (static_cast<s32>(count) <= 0) return;

    GT_LOCAL(u32, slot0, 0u);
    GT_LOCAL(u32, slot4, 4u);
    GT_LOCAL(u32, slot8, 8u);

    mOrganizer_holder_from(game, &slot4, source);
    const Ptr<Object_0881B068> first = slot4;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 kept = func_088294D0(game, first);
    gt_core_holder_destroy(game, &slot4);

    mBlob_holder_from_2(game, &slot8, arg3);
    const Ptr<Object_08833754_handle> x = slot8;
    Ptr<Object_08833754_handle> handle = x;
    if (x == 0u) {
        gt_core_null_object_check(game);
        handle = slot8;
    }
    const u32 next = x->next;
    if (handle == 0u) gt_core_null_object_check(game);

    const u32 r = is_replay_data_valid_2(game, kept, next, handle->f18);
    adhoc_new_bool_object(game, address_of(slot0), r);
    if (owner != address_of(slot0)) gt_core_holder_reset(game, owner, slot0);
    gt_core_holder_destroy(game, &slot0);
    gt_core_holder_destroy(game, &slot8);
}

// 0x08833954 (a0 = destination, a2 = out slot): unwrap the handle at sp+4, pass the result and sp+8 to 0x0885EE7C, and
// when non-null build the result at sp through 0x08A44D9C and store it.
GT_FUNCTION(0x08833954u, MOrganizer_getPreparedReplayBuffer, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_0885EE7C_1, local_8, 8u);
    mOrganizer_holder_from(game, &local_4, source);
    const Ptr<Object_0881B068> handle = local_4;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885EE7C> inner = func_088294D0(game, handle);
    gt_core_holder_destroy(game, &local_4);
    const Ptr<Object_0880D054_2> value = get_prepared_replay_buffer(game, inner, &local_8);
    if (value == 0u) return value;
    create_blob_holder_2(game, frame.at(0), value, local_8.prepared_replay_buffer, 0u);
    {
        u32 temporary = frame.at(0);
        if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// 0x08833D44 (a0 = output, a1): a temporary at sp+4 comes from 0x08A2DA98, 0x088297A8 turns a1 into sp, 0x088294D0 /
// 0x0885EDF8 reduce it, then the first temporary's +0x14 through 0x08A2D1B8 is combined by 0x088D9F2C; the value is
// assigned to a0 when it is not sp+4. Both temporaries are destroyed; v0 = the last destroy's.
GT_FUNCTION(0x08833D44u, MOrganizer_getHostId, Word, (Game &game, u32 out, u32 arg1)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mPDINetworkUserId_new_object(game, &local_4);
    mOrganizer_holder_from(game, &local_0, arg1);
    const Ptr<Object_0881B068> first = local_0;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> reduced = func_088294D0(game, first);
    const Ptr<Object_088D9F2C> value = func_0885EDF8(game, reduced);
    const Ptr<Object_08A2D1B8> second = local_4;
    if (second == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088D4768_1> inner = func_08A2D1B8(game, second);
    const u32 result = copy_member_current_item_record(game, value, inner);
    gt_core_holder_destroy(game, &local_0);
    if (result != 0u && out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    return gt_core_holder_destroy(game, &local_4);
}

} // namespace gt::game
