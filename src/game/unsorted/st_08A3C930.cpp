// Structured rewrites of functions from 08A3C930 on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (header == 0x08D74FD0u) return;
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
    Frame frame(game, 0x40u);
    const u32 cast_out = frame.at(0xCu);
    const u32 text_out = frame.at(0x4u);
    const u32 text_copy = frame.at(0x8u);
    put(game, text_copy, 0x08D74FDCu);
    func_08A3A9D0(game, cast_out, self_ref);
    Ptr<Object_08A3A310> object = word(game, cast_out);
    const Ptr<Object_08A3A310> first_object = object;
    if (object == 0u) {
        gt_core_null_object_check(game);
        object = word(game, cast_out);
    }
    u32 flag = func_08A3A318(game, first_object);
    if (object == 0u) gt_core_null_object_check(game);
    float value = func_08A3A320(game, object);
    if (argc == 3u) {
        const Ptr<Object_08A3C930_arg2> arg2 = argv->f8;
        if (arg2 == 0u) gt_core_null_object_check(game);
        value = call_pointer(game, arg2->f0->f54, {arg2}).f0;
    }
    if (argc == 2u || argc == 3u) {
        const Ptr<Object_08A3C930_arg1> arg1 = argv->f4;
        if (arg1 == 0u) gt_core_null_object_check(game);
        flag = call_pointer(game, arg1->f0->f30, {arg1}).v0 & 0xFFu;
    }
    if (argc == 1u || argc == 2u || argc == 3u) {
        const Ptr<Object_08A3C930_text> text = argv->f0;
        if (text == 0u) gt_core_null_object_check(game);
        const u32 method = text->f0->fC;
        call_address(game, method, {text_out, text});
        func_08B855E0(game, text_copy, text_out);
        release_string_r395(game.rt, game.ctx, word(game, text_out), frame.at(0x1u));
        const Ptr<Object_08A3A480> target = word(game, cast_out);
        if (target == 0u) gt_core_null_object_check(game);
        func_08A3A520(game, target, word(game, text_copy), flag, value);
    }
    gt_core_holder_destroy(game, cast_out);
    release_string_r395(game.rt, game.ctx, word(game, text_copy), frame.at(0x0u));
}

// With a positive count (a1), takes the object from the holder a2 (0x08A5BB7C checks it for null with 0x08CADA48), asks its
// virtual +0x3C and tail-calls 0x08B21404 with the answer. Otherwise nothing happens and v0 is unchanged.
GT_FUNCTION(0x08A3F258u, MGamePort_SetLogitechAssignMode, Void, (Game &game, u32, u32 a1, Ptr<Object_08A3F258_2> a2)) {
    if (signed_of(a1) > 0) {
        const Ptr<Object_08A3F258_2> holder = a2;
        u32 result;
        {
            Frame frame(game, 0x10u);
            const u32 object = holder->f0;
            if (object == 0u) gt_core_null_object_check(game);
            result = call_virtual(game, object, 0x3Cu, {object}).v0;
        }
        func_08B21404(game, result);
    }
}

// With a positive count (a1), takes the object in the holder a2 (0x08A5BB7C checks it with 0x08CAED38), asks its virtual
// +0x3C and tail-calls 0x08B49858(0x08D69524, answer). Otherwise v0 is unchanged.
GT_FUNCTION(0x08A4A2ECu, pdistd_SetLanguage, Void, (Game &game, u32, u32 a1, Ptr<Object_08A4A2EC_2> a2)) {
    if (signed_of(a1) > 0) {
        const Ptr<Object_08A4A2EC_2> holder = a2;
        u32 result;
        {
            Frame frame(game, 0x10u);
            const u32 object = holder->f0;
            if (object == 0u) gt_core_null_object_check(game);
            result = call_virtual(game, object, 0x3Cu, {object}).v0;
        }
        func_08B49858(game, 0x08D69524u, result);
    }
}

// Builds a list with one object per string that 0x08B36284 lists (0x08B36278 gives their number) and stores it in the
// holder `output`.
GT_FUNCTION(0x08A4A960u, pdistd_GetArgs, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x50u);
    const u32 output_slot = frame.at(0x10u);
    put(game, output_slot, a0);
    const u32 scratch = frame.at(0u);
    const u32 parser_scratch = frame.at(1u);
    const u32 text = frame.at(4u);
    const u32 item = frame.at(8u);
    const u32 list = frame.at(0xCu);
    const u32 count = func_08B36278(game);
    const Ptr<u32> names = func_08B36284(game);
    func_08A98C1C(game, list, count);
    if (signed_of(count) > 0) {
        u32 index = 0u;
        do {
            const u32 elements = word(game, word(game, list) + 0x14u);
            const Ptr<u8> name = names[index];
            const u32 destination = elements + index * 4u;
            func_08B85EB8(game, text, name, parser_scratch);
            func_08A6D2D4(game, item, text);
            ++index;
            if (destination != item) gt_core_holder_reset(game, destination, word(game, item));
            gt_core_holder_destroy(game, item);
            release_string_r395(game.rt, game.ctx, word(game, text), scratch);
        } while (count != index);
    }
    const u32 output = word(game, output_slot);
    if (output != list) gt_core_holder_reset(game, output, word(game, list));
    return gt_core_holder_destroy(game, list);
}

// Builds one record per item of the list that the source object (*holder_slot) provides: a header text, a label chosen by
// the item's kind, and its two numbers; each record is pushed into a vector, then stored in `destination`. (count <= 0: nothing.)
GT_FUNCTION(0x08A4BCF0u, pdistd_GetFileEntries, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08A4BCF0_2> holder_slot)) {
    Frame frame(game, 0x90u);
    if (count <= 0) return;
    const u32 destination_slot = frame.at(0x58u);
    const u32 total_slot = frame.at(0x54u);
    const u32 entries_slot = frame.at(0x50u);
    put(game, destination_slot, destination);

    const u32 source = holder_slot->f0;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 list = frame.at(0x40u);
    call_virtual(game, source, 0x0Cu, {list, source});

    const u32 total = func_08B0F82C(game, word(game, list));
    put(game, total_slot, total);
    if (signed_of(total) > 0) {
        // The size is read back from the stack slot where the count was just stored.
        const u32 entries = static_cast<u32>(func_08B6461C(game, word(game, total_slot) * 0x40u));
        const u32 source_list = word(game, list);
        const u32 entry_count = word(game, total_slot);
        put(game, entries_slot, entries);
        func_08B0F838(game, source_list, entries, entry_count);
        const u32 result = frame.at(0x44u);
        func_08A98A70(game, result);

        const u32 record = frame.at(0x48u);
        const u32 label = frame.at(0x4Cu);
        Ptr<Object_08A4BCF0_entry> entry = word(game, entries_slot);
        u32 index = 0u;
        do {
            func_08A6BA44(game, record);
            const u32 name_field = func_08A6BBE8(game, record, 0x08CAF034u);
            const u32 name_text = frame.at(0x38u);
            func_08B85EB8(game, name_text, address_of(entry->fC), frame.at(0x0Au));
            const u32 name = frame.at(0x3Cu);
            func_08A6D2D4(game, name, name_text);
            if (name_field != name) gt_core_holder_reset(game, name_field, word(game, name));
            gt_core_holder_destroy(game, name);
            release_string_r395(game.rt, game.ctx, word(game, name_text), frame.at(0x05u));

            func_08A6D2D4(game, label, 0x08CFF348u);
            u32 kind_string;
            u32 literal_allocator;
            u32 text;
            u32 value;
            u32 allocator;
            switch (entry->f0) {
            case 2u:
                kind_string = 0x08CAF044u;
                literal_allocator = frame.at(0x08u);
                text = frame.at(0x28u);
                value = frame.at(0x2Cu);
                allocator = frame.at(0x03u);
                break;
            case 3u:
                kind_string = 0x08CAF050u;
                literal_allocator = frame.at(0x07u);
                text = frame.at(0x20u);
                value = frame.at(0x24u);
                allocator = frame.at(0x02u);
                break;
            case 1u:
                kind_string = 0x08CAF03Cu;
                literal_allocator = frame.at(0x09u);
                text = frame.at(0x30u);
                value = frame.at(0x34u);
                allocator = frame.at(0x04u);
                break;
            default:
                kind_string = 0x08CAF05Cu;
                literal_allocator = frame.at(0x06u);
                text = frame.at(0x18u);
                value = frame.at(0x1Cu);
                allocator = frame.at(0x01u);
                break;
            }
            func_08B85EB8(game, pointer_cast<Object_08B85EB8>(Ptr<u32>(text)), kind_string, literal_allocator);
            func_08A6D2D4(game, value, pointer_cast<Object_08808608>(Ptr<u32>(text)));
            gt_core_holder_reset(game, label, Ptr<Object_08808608>(value)->f0[0u]);
            gt_core_holder_destroy(game, value);
            release_string_r395(game.rt, game.ctx, *Ptr<u32>{text}, allocator);

            const u32 label_field = func_08A6BBE8(game, record, 0x08CAEFE0u);
            if (label_field != label) gt_core_holder_reset(game, label_field, word(game, label));

            // 0x08A83160 takes its 64-bit number in a2:a3.
            const u32 second_field = func_08A6BBE8(game, record, 0x08CAF004u);
            const u32 second_number = frame.at(0x14u);
            func_08A83160(game, second_number, 0u, entry->f8, 0u);
            if (second_field != second_number) {
                gt_core_holder_reset(game, second_field, word(game, second_number));
            }
            gt_core_holder_destroy(game, second_number);

            const u32 first_field = func_08A6BBE8(game, record, 0x08CAEFF4u);
            const u32 first_number = frame.at(0x10u);
            func_08A83160(game, first_number, 0u, entry->f4, 0u);
            if (first_field != first_number) {
                gt_core_holder_reset(game, first_field, word(game, first_number));
            }
            gt_core_holder_destroy(game, first_number);

            // Push a copy of the record into the vector at holder + 0x14 (end at +4, capacity at +8).
            const Ptr<Object_08A4BCF0_holder> holder = word(game, result);
            if (holder == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08B8A03C> vector = address_of(holder->f14);
            const u32 element = frame.at(0x0Cu);
            func_08A76ABC(game, element, record);
            const Ptr<Object_08B859C4_1> end = vector->f4;
            if (end == vector->f8) {
                func_08B8A03C(game, vector, holder->f14.f4, element);
            } else if (end != 0u) {
                func_08A76ABC(game, end, element);
                vector->f4 = vector->f4 + 4u;
            } else {
                vector->f4 = 4u;
            }
            gt_core_holder_destroy(game, element);
            gt_core_holder_destroy(game, label);
            gt_core_holder_destroy(game, record);
            ++index;
            ++entry;
        } while (word(game, total_slot) != index);

        const u32 buffer = word(game, entries_slot);
        if (buffer != 0u) func_08B61FC0(game, buffer);
        const u32 output = word(game, destination_slot);
        if (output != result) gt_core_holder_reset(game, output, word(game, result));
        gt_core_holder_destroy(game, result);
    }
    release_string_r395(game.rt, game.ctx, word(game, list), frame.at(0x00u));
}

} // namespace gt::game
