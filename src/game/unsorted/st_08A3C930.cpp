// Structured rewrites of functions from 08A3C930 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A3C930 {

using namespace gt::game::structured;

namespace {

// Drops one use of the string whose characters start at `data` (the header sits 0xC bytes before them); the last use frees it.
static void release_string_r395(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

} // namespace

} // namespace st_08A3C930
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A3C930;

// Builds a value object from a1 (holder) and reports it for a script (a2 = argc, a3 = argv): optional float from argv[2]
// (argc 3), byte from argv[1] (argc 2 or 3), and the text from argv[0] stored with 0x08A3A520; releases both.
GT_FUNCTION(0x08A3C930u, MMusic_playDirect, Void, (Game &game, u32, u32 self_ref, u32 argc, Ptr<Object_08A3C930_3> argv)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, cast_out, 0xCu);
    GT_LOCAL(u32, text_out, 4u);
    GT_LOCAL(u32, text_copy, 8u);
    text_copy = &g_empty_string_table;
    mMusic_holder_from(game, &cast_out, self_ref);
    Ptr<Object_08A3A310> object = cast_out;
    const Ptr<Object_08A3A310> first_object = object;
    if (object == 0u) {
        gt_core_null_object_check(game);
        object = cast_out;
    }
    u32 flag = func_08A3A318(game, first_object);
    if (object == 0u) gt_core_null_object_check(game);
    float value = func_08A3A320(game, object);
    if (argc == 3u) {
        const Ptr<Object_08A3C930_arg2> arg2 = argv->arg2;
        if (arg2 == 0u) gt_core_null_object_check(game);
        value = call_pointer(game, arg2->method_table->f54, {arg2}).f0;
    }
    if (argc == 2u || argc == 3u) {
        const Ptr<Object_08A3C930_arg1> arg1 = argv->arg1;
        if (arg1 == 0u) gt_core_null_object_check(game);
        flag = call_pointer(game, arg1->method_table->f30, {arg1}).v0 & 0xFFu;
    }
    if (argc == 1u || argc == 2u || argc == 3u) {
        const Ptr<Object_08A3C930_text> text = argv->f0;
        if (text == 0u) gt_core_null_object_check(game);
        const u32 method = text->method_table->fC;
        call_address(game, method, {address_of(text_out), text});
        String_assign(game, &text_copy, &text_out);
        release_string_r395(game.rt, game.ctx, text_out, frame.at(0x1u));
        const Ptr<mMusic> target = cast_out;
        if (target == 0u) gt_core_null_object_check(game);
        restart_playback(game, target, text_copy, flag, value);
    }
    gt_core_holder_destroy(game, &cast_out);
    release_string_r395(game.rt, game.ctx, text_copy, frame.at(0x0u));
}

// With a positive count (count), takes the object from the holder value (0x08A5BB7C checks it for null with 0x08CADA48), asks its
// virtual +0x3C and tail-calls 0x08B21404 with the answer. Otherwise nothing happens and v0 is unchanged.
GT_FUNCTION(0x08A3F258u, MGamePort_SetLogitechAssignMode, Void, (Game &game, u32, u32 count, Ptr<Object_08A3F258_2> value)) {
    if (signed_of(count) > 0) {
        const Ptr<Object_08A3F258_2> holder = value;
        u32 result;
        {
            GT_FRAME(0x10u);
            const u32 object = holder->f0;
            if (object == 0u) gt_core_null_object_check(game);
            result = call_virtual(game, object, 0x3Cu, {object}).v0;
        }
        func_08B21404(game, result);
    }
}

// With a positive count (count), takes the object in the holder value (0x08A5BB7C checks it with 0x08CAED38), asks its virtual
// +0x3C and tail-calls 0x08B49858(0x08D69524, answer). Otherwise v0 is unchanged.
GT_FUNCTION(0x08A4A2ECu, pdistd_SetLanguage, Void, (Game &game, u32, u32 count, Ptr<Object_08A4A2EC_2> value)) {
    if (signed_of(count) > 0) {
        const Ptr<Object_08A4A2EC_2> holder = value;
        u32 result;
        {
            GT_FRAME(0x10u);
            const u32 object = holder->f0;
            if (object == 0u) gt_core_null_object_check(game);
            result = call_virtual(game, object, 0x3Cu, {object}).v0;
        }
        set_language_index(game, &g_language_setting, result);
    }
}

// Builds a list with one object per string that 0x08B36284 lists (0x08B36278 gives their number) and stores it in the
// holder `output`.
GT_FUNCTION(0x08A4A960u, pdistd_GetArgs, Word, (Game &game, u32 output_holder)) {
    GT_FRAME(0x50u);
    const u32 output_slot = frame.at(0x10u);
    put(game, output_slot, output_holder);
    const u32 scratch = frame.at(0u);
    const u32 parser_scratch = frame.at(1u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, item, 8u);
    const u32 list = frame.at(0xCu);
    const u32 count = func_08B36278(game);
    const Ptr<u32> names = func_08B36284(game);
    ArrayObject_make(game, list, count);
    if (signed_of(count) > 0) {
        u32 index = 0u;
        do {
            const u32 elements = word(game, word(game, list) + 0x14u);
            const u32 name = names[index];
            const u32 destination = elements + index * 4u;
            String_from_text(game, pointer_cast<Object_08B85EB8>(&text), name, parser_scratch);
            StringObject_make(game, &item, &text);
            ++index;
            if (destination != address_of(item)) gt_core_holder_reset(game, destination, item);
            gt_core_holder_destroy(game, &item);
            release_string_r395(game.rt, game.ctx, text, scratch);
        } while (count != index);
    }
    const u32 output = word(game, output_slot);
    if (output != list) gt_core_holder_reset(game, output, word(game, list));
    return gt_core_holder_destroy(game, list);
}

// Builds one record per item of the list that the source object (*holder_slot) provides: a header text, a label chosen by
// the item's kind, and its two numbers; each record is pushed into a vector, then stored in `destination`. (count <= 0: nothing.)
GT_FUNCTION(0x08A4BCF0u, pdistd_GetFileEntries, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08A4BCF0_2> holder_slot)) {
    GT_FRAME(0x90u);
    if (count <= 0) return;
    GT_LOCAL(u32, destination_slot, 0x58u);
    GT_LOCAL(u32, total_slot, 0x54u);
    GT_LOCAL(u32, entries_slot, 0x50u);
    destination_slot = destination;

    const u32 source = holder_slot->f0;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 list = frame.at(0x40u);
    call_virtual(game, source, 0x0Cu, {list, source});

    const u32 total = func_08B0F82C(game, word(game, list));
    total_slot = total;
    if (signed_of(total) > 0) {
        // The size is read back from the stack slot where the count was just stored.
        const u32 entries = static_cast<u32>(operator_new_array(game, total_slot * 0x40u));
        const u32 source_list = word(game, list);
        const u32 entry_count = total_slot;
        entries_slot = entries;
        func_08B0F838(game, source_list, entries, entry_count);
        GT_LOCAL(u32, result, 0x44u);
        hArray_new_object(game, &result);

        GT_LOCAL(u32, record, 0x48u);
        GT_LOCAL(Object_08A5BAD8, label, 0x4Cu);
        Ptr<Object_08A4BCF0_entry> entry = entries_slot;
        u32 index = 0u;
        do {
            func_08A6BA44(game, &record);
            const u32 name_field = get_or_insert_value_by_text(game, &record, text_08CAF034);
            GT_LOCAL(u32, name_text, 0x38u);
            String_from_text(game, pointer_cast<Object_08B85EB8>(&name_text), entry + 0x0Cu, frame.at(0x0Au));
            GT_LOCAL(u32, name, 0x3Cu);
            StringObject_make(game, &name, &name_text);
            if (name_field != address_of(name)) gt_core_holder_reset(game, name_field, name);
            gt_core_holder_destroy(game, &name);
            release_string_r395(game.rt, game.ctx, name_text, frame.at(0x05u));

            StringObject_make(game, &label.core, &g_global_string_object);
            u32 kind_string;
            u32 literal_allocator;
            u32 text;
            u32 value;
            u32 allocator;
            switch (entry->f0) {
            case 2u:
                kind_string = text_08CAF044;
                literal_allocator = frame.at(0x08u);
                text = frame.at(0x28u);
                value = frame.at(0x2Cu);
                allocator = frame.at(0x03u);
                break;
            case 3u:
                kind_string = text_08CAF050;
                literal_allocator = frame.at(0x07u);
                text = frame.at(0x20u);
                value = frame.at(0x24u);
                allocator = frame.at(0x02u);
                break;
            case 1u:
                kind_string = text_08CAF03C;
                literal_allocator = frame.at(0x09u);
                text = frame.at(0x30u);
                value = frame.at(0x34u);
                allocator = frame.at(0x04u);
                break;
            default:
                kind_string = text_08CAF05C;
                literal_allocator = frame.at(0x06u);
                text = frame.at(0x18u);
                value = frame.at(0x1Cu);
                allocator = frame.at(0x01u);
                break;
            }
            String_from_text(game, pointer_cast<Object_08B85EB8>(Ptr<u32>(text)), kind_string, literal_allocator);
            StringObject_make(game, value, pointer_cast<u32>(Ptr<u32>(text)));
            gt_core_holder_reset(game, &label, word(game, value));
            gt_core_holder_destroy(game, value);
            release_string_r395(game.rt, game.ctx, *Ptr<u32>{text}, allocator);

            const u32 label_field = get_or_insert_value_by_text(game, &record, text_08CAEFE0);
            if (label_field != address_of(label)) gt_core_holder_reset(game, label_field, label.core);

            // 0x08A83160 takes its 64-bit number in a2:a3.
            const u32 second_field = get_or_insert_value_by_text(game, &record, text_08CAF004);
            GT_LOCAL(u32, second_number, 0x14u);
            new_long_holder_from_words(game, &second_number, 0u, entry->f8, 0u);
            if (second_field != address_of(second_number)) {
                gt_core_holder_reset(game, second_field, second_number);
            }
            gt_core_holder_destroy(game, &second_number);

            const u32 first_field = get_or_insert_value_by_text(game, &record, text_08CAEFF4);
            GT_LOCAL(u32, first_number, 0x10u);
            new_long_holder_from_words(game, &first_number, 0u, entry->first_number, 0u);
            if (first_field != address_of(first_number)) {
                gt_core_holder_reset(game, first_field, first_number);
            }
            gt_core_holder_destroy(game, &first_number);

            // Push a copy of the record into the vector at holder + 0x14 (end at +4, capacity at +8).
            const Ptr<Object_08A4BCF0_holder> holder = result;
            if (holder == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08B8A03C> vector = address_of(holder->f14);
            GT_LOCAL(u32, element, 0xCu);
            Holder_copy_3(game, address_of(element), &record);
            const Ptr<Object_08B859C4_1> end = vector->end;
            if (end == vector->capacity) {
                insert_into_holder_vector(game, vector, holder->f14.end, &element);
            } else if (end != 0u) {
                Holder_copy_3(game, end, &element);
                vector->end = vector->end + 4u;
            } else {
                vector->end = 4u;
            }
            gt_core_holder_destroy(game, &element);
            gt_core_holder_destroy(game, &label.core);
            gt_core_holder_destroy(game, &record);
            ++index;
            ++entry;
        } while (total_slot != index);

        const u32 buffer = entries_slot;
        if (buffer != 0u) operator_delete_array(game, buffer);
        const u32 output = destination_slot;
        if (output != address_of(result)) gt_core_holder_reset(game, output, result);
        gt_core_holder_destroy(game, &result);
    }
    release_string_r395(game.rt, game.ctx, word(game, list), frame.at(0x00u));
}

} // namespace gt::game
