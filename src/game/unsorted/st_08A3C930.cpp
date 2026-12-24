// Structured rewrites of functions from 08A3C930 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Builds a value object from a1 (holder) and reports it for a script (a2 = argc, a3 = argv): optional float from argv[2]
// (argc 3), byte from argv[1] (argc 2 or 3), and the text from argv[0] stored with 0x08A3A520; releases both.
void func_08A3C930(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self_ref = argument(ctx, 1);
    const u32 argc = argument(ctx, 2);
    const u32 argv = argument(ctx, 3);
    const u32 cast_out = frame.at(0xCu);
    const u32 text_out = frame.at(0x4u);
    const u32 text_copy = frame.at(0x8u);
    put(rt, text_copy, 0x08D74FDCu);
    call(rt, ctx, 0x08A3A9D0u, {cast_out, self_ref});
    u32 object = word(rt, cast_out);
    const u32 first_object = object;
    if (object == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CAD544u});
        object = word(rt, cast_out);
    }
    u32 flag = call(rt, ctx, 0x08A3A318u, {first_object});
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
    float value = call_float(rt, ctx, 0x08A3A320u, {object});
    if (argc == 3u) {
        const u32 arg2 = word(rt, argv + 8u);
        if (arg2 == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
        value = call_float(rt, ctx, word(rt, word(rt, arg2) + 0x54u), {arg2});
    }
    if (argc == 2u || argc == 3u) {
        const u32 arg1 = word(rt, argv + 4u);
        if (arg1 == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
        flag = call(rt, ctx, word(rt, word(rt, arg1) + 0x30u), {arg1}) & 0xFFu;
    }
    if (argc == 1u || argc == 2u || argc == 3u) {
        const u32 text = word(rt, argv);
        if (text == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
        const u32 method = word(rt, word(rt, text) + 0xCu);
        call(rt, ctx, method, {text_out, text});
        call(rt, ctx, 0x08B855E0u, {text_copy, text_out});
        release_string_r395(rt, ctx, word(rt, text_out), frame.at(0x1u));
        const u32 target = word(rt, cast_out);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
        call(rt, ctx, 0x08A3A520u, {target, word(rt, text_copy), flag}, {value});
    }
    call(rt, ctx, guest::holder_destroy, {cast_out});
    release_string_r395(rt, ctx, word(rt, text_copy), frame.at(0x0u));
}

// With a positive count (a1), takes the object from the holder a2 (0x08A5BB7C checks it for null with 0x08CADA48), asks its
// virtual +0x3C and tail-calls 0x08B21404 with the answer. Otherwise nothing happens and v0 is unchanged.
void func_08A3F258(Runtime &rt, AllegrexContext &ctx) {
    if (signed_of(argument(ctx, 1)) > 0) {
        const u32 holder = argument(ctx, 2);
        u32 result;
        {
            GuestFrame frame(ctx, 0x10u);
            const u32 object = word(rt, holder);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADA48u});
            result = call_virtual(rt, ctx, object, 0x3Cu, {object});
        }
        tail_call(ctx, 0x08B21404u, {result});
    }
}

// With a positive count (a1), takes the object in the holder a2 (0x08A5BB7C checks it with 0x08CAED38), asks its virtual
// +0x3C and tail-calls 0x08B49858(0x08D69524, answer). Otherwise v0 is unchanged.
void func_08A4A2EC(Runtime &rt, AllegrexContext &ctx) {
    if (signed_of(argument(ctx, 1)) > 0) {
        const u32 holder = argument(ctx, 2);
        u32 result;
        {
            GuestFrame frame(ctx, 0x10u);
            const u32 object = word(rt, holder);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
            result = call_virtual(rt, ctx, object, 0x3Cu, {object});
        }
        tail_call(ctx, 0x08B49858u, {0x08D69524u, result});
    }
}

// Builds a list with one object per string that 0x08B36284 lists (0x08B36278 gives their number) and stores it in the
// holder `output`.
void func_08A4A960(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 output_slot = frame.at(0x10u);
    put(rt, output_slot, argument(ctx, 0));
    const u32 scratch = frame.at(0u), parser_scratch = frame.at(1u), text = frame.at(4u);
    const u32 item = frame.at(8u), list = frame.at(0xCu);
    const u32 count = call(rt, ctx, 0x08B36278u);
    const u32 names = call(rt, ctx, 0x08B36284u);
    call(rt, ctx, 0x08A98C1Cu, {list, count});
    if (signed_of(count) > 0) {
        u32 index = 0u;
        do {
            const u32 elements = word(rt, word(rt, list) + 0x14u);
            const u32 name = word(rt, names + index * 4u);
            const u32 destination = elements + index * 4u;
            call(rt, ctx, 0x08B85EB8u, {text, name, parser_scratch});
            call(rt, ctx, 0x08A6D2D4u, {item, text});
            ++index;
            if (destination != item) call(rt, ctx, guest::holder_reset, {destination, word(rt, item)});
            call(rt, ctx, guest::holder_destroy, {item});
            release_string_r395(rt, ctx, word(rt, text), scratch);
        } while (count != index);
    }
    const u32 output = word(rt, output_slot);
    give(ctx, output);
    if (output != list) call(rt, ctx, guest::holder_reset, {output, word(rt, list)});
    call(rt, ctx, guest::holder_destroy, {list});
}

// Builds one record per item of the list that the source object (*holder_slot) provides: a header text, a label chosen by
// the item's kind, and its two numbers; each record is pushed into a vector, then stored in `destination`. (count <= 0: nothing.)
void func_08A4BCF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 holder_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    if (count <= 0) return;
    const u32 destination_slot = frame.at(0x58u);
    const u32 total_slot = frame.at(0x54u);
    const u32 entries_slot = frame.at(0x50u);
    put(rt, destination_slot, destination);

    const u32 source = word(rt, holder_slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    const u32 list = frame.at(0x40u);
    call_virtual(rt, ctx, source, 0x0Cu, {list, source});

    const u32 total = call(rt, ctx, 0x08B0F82Cu, {word(rt, list)});
    put(rt, total_slot, total);
    if (signed_of(total) > 0) {
        // The size is read back from the stack slot where the count was just stored.
        const u32 entries = call(rt, ctx, 0x08B6461Cu, {word(rt, total_slot) * 0x40u});
        const u32 source_list = word(rt, list);
        const u32 entry_count = word(rt, total_slot);
        put(rt, entries_slot, entries);
        call(rt, ctx, 0x08B0F838u, {source_list, entries, entry_count});
        const u32 result = frame.at(0x44u);
        call(rt, ctx, 0x08A98A70u, {result});

        const u32 record = frame.at(0x48u);
        const u32 label = frame.at(0x4Cu);
        u32 entry = word(rt, entries_slot);
        u32 index = 0u;
        do {
            call(rt, ctx, 0x08A6BA44u, {record});
            const u32 name_field = call(rt, ctx, 0x08A6BBE8u, {record, 0x08CAF034u});
            const u32 name_text = frame.at(0x38u);
            call(rt, ctx, 0x08B85EB8u, {name_text, entry + 0x0Cu, frame.at(0x0Au)});
            const u32 name = frame.at(0x3Cu);
            call(rt, ctx, 0x08A6D2D4u, {name, name_text});
            if (name_field != name) call(rt, ctx, guest::holder_reset, {name_field, word(rt, name)});
            call(rt, ctx, guest::holder_destroy, {name});
            release_string_r395(rt, ctx, word(rt, name_text), frame.at(0x05u));

            call(rt, ctx, 0x08A6D2D4u, {label, 0x08CFF348u});
            u32 kind_string, literal_allocator, text, value, allocator;
            switch (word(rt, entry)) {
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
            call(rt, ctx, 0x08B85EB8u, {text, kind_string, literal_allocator});
            call(rt, ctx, 0x08A6D2D4u, {value, text});
            call(rt, ctx, guest::holder_reset, {label, word(rt, value)});
            call(rt, ctx, guest::holder_destroy, {value});
            release_string_r395(rt, ctx, word(rt, text), allocator);

            const u32 label_field = call(rt, ctx, 0x08A6BBE8u, {record, 0x08CAEFE0u});
            if (label_field != label) call(rt, ctx, guest::holder_reset, {label_field, word(rt, label)});

            // 0x08A83160 takes its 64-bit number in a2:a3.
            const u32 second_field = call(rt, ctx, 0x08A6BBE8u, {record, 0x08CAF004u});
            const u32 second_number = frame.at(0x14u);
            call(rt, ctx, 0x08A83160u, {second_number, 0u, word(rt, entry + 8u), 0u});
            if (second_field != second_number) {
                call(rt, ctx, guest::holder_reset, {second_field, word(rt, second_number)});
            }
            call(rt, ctx, guest::holder_destroy, {second_number});

            const u32 first_field = call(rt, ctx, 0x08A6BBE8u, {record, 0x08CAEFF4u});
            const u32 first_number = frame.at(0x10u);
            call(rt, ctx, 0x08A83160u, {first_number, 0u, word(rt, entry + 4u), 0u});
            if (first_field != first_number) {
                call(rt, ctx, guest::holder_reset, {first_field, word(rt, first_number)});
            }
            call(rt, ctx, guest::holder_destroy, {first_number});

            // Push a copy of the record into the vector at holder + 0x14 (end at +4, capacity at +8).
            const u32 holder = word(rt, result);
            if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF064u});
            const u32 vector = holder + 0x14u;
            const u32 element = frame.at(0x0Cu);
            call(rt, ctx, 0x08A76ABCu, {element, record});
            const u32 end = word(rt, vector + 4u);
            if (end == word(rt, vector + 8u)) {
                call(rt, ctx, 0x08B8A03Cu, {vector, word(rt, holder + 0x18u), element});
            } else if (end != 0u) {
                call(rt, ctx, 0x08A76ABCu, {end, element});
                put(rt, vector + 4u, word(rt, vector + 4u) + 4u);
            } else {
                put(rt, vector + 4u, 4u);
            }
            call(rt, ctx, guest::holder_destroy, {element});
            call(rt, ctx, guest::holder_destroy, {label});
            call(rt, ctx, guest::holder_destroy, {record});
            ++index;
            entry += 0x40u;
        } while (word(rt, total_slot) != index);

        const u32 buffer = word(rt, entries_slot);
        if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
        const u32 output = word(rt, destination_slot);
        give(ctx, result);
        if (output != result) call(rt, ctx, guest::holder_reset, {output, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {result});
    }
    release_string_r395(rt, ctx, word(rt, list), frame.at(0x00u));
}

} // namespace st_08A3C930
} // namespace gt::game

GT_DECOMP(0x08A3C930u, gt::game::st_08A3C930::func_08A3C930, gt::ReturnKind::Word);
GT_DECOMP(0x08A3F258u, gt::game::st_08A3C930::func_08A3F258, gt::ReturnKind::Word);
GT_DECOMP(0x08A4A2ECu, gt::game::st_08A3C930::func_08A4A2EC, gt::ReturnKind::Word);
GT_DECOMP(0x08A4A960u, gt::game::st_08A3C930::func_08A4A960, gt::ReturnKind::Word);
GT_DECOMP(0x08A4BCF0u, gt::game::st_08A3C930::func_08A4BCF0, gt::ReturnKind::Word);
