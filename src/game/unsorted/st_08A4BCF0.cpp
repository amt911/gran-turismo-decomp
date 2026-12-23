// Structured rewrites of functions from 08A4BCF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4BCF0 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the counted string whose characters are at `data` (header 0xC bytes before, count at data - 4);
// the shared empty string is never counted. `allocator` is the stack byte handed to the deallocation.
static void release_string_093(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

} // namespace

// Builds one record per item of the list that the source object (*holder_slot) provides: a header text, a label chosen by
// the item's kind, and its two numbers; each record is pushed into a vector, then stored in `destination`. (count <= 0: nothing.)
void func_08A4BCF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 holder_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    if (count <= 0) return;

    const u32 source = word(rt, holder_slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    const u32 list = frame.at(0x40u);
    call_virtual(rt, ctx, source, 0x0Cu, {list, source});

    const s32 total = signed_of(call(rt, ctx, 0x08B0F82Cu, {word(rt, list)}));
    if (total > 0) {
        const u32 entries = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(total) * 0x40u});
        call(rt, ctx, 0x08B0F838u, {word(rt, list), entries, static_cast<u32>(total)});
        const u32 result = frame.at(0x44u);
        call(rt, ctx, 0x08A98A70u, {result});

        const u32 record = frame.at(0x48u);
        const u32 label = frame.at(0x4Cu);
        u32 entry = entries;
        for (s32 index = 0; index != total; ++index, entry += 0x40u) {
            call(rt, ctx, 0x08A6BA44u, {record});
            const u32 name_field = call(rt, ctx, 0x08A6BBE8u, {record, 0x08CAF034u});
            const u32 name_text = frame.at(0x38u);
            call(rt, ctx, 0x08B85EB8u, {name_text, entry + 0x0Cu, frame.at(0x0Au)});
            const u32 name = frame.at(0x3Cu);
            call(rt, ctx, 0x08A6D2D4u, {name, name_text});
            if (name_field != name) call(rt, ctx, guest::holder_reset, {name_field, word(rt, name)});
            call(rt, ctx, guest::holder_destroy, {name});
            release_string_093(rt, ctx, word(rt, name_text), frame.at(0x05u));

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
            release_string_093(rt, ctx, word(rt, text), allocator);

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
        }

        if (entries != 0u) call(rt, ctx, 0x08B61FC0u, {entries});
        give(ctx, result);
        if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {result});
    }
    release_string_093(rt, ctx, word(rt, list), frame.at(0x00u));
}

// With count > 0, asks the source object (*holder_slot) for a string, turns the 64-bit value 0x08B0EA60 reads from it into
// a new object and stores that in `destination`.
void func_08A4C1E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 holder_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;

    const u32 source = word(rt, holder_slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    const u32 text = frame.at(8u);
    call_virtual(rt, ctx, source, 0x0Cu, {text, source});
    const u64 number = call_wide(rt, ctx, 0x08B0EA60u, {word(rt, text)});
    const u32 made = frame.at(4u);
    call(rt, ctx, 0x08A83160u, {made, 0u, static_cast<u32>(number), static_cast<u32>(number >> 32)});
    if (destination != made) call(rt, ctx, guest::holder_reset, {destination, word(rt, made)});
    call(rt, ctx, guest::holder_destroy, {made});
    give(ctx, 0x08D74FD0u);  // the empty string it is compared with
    release_string_093(rt, ctx, word(rt, text), frame.at(0u));
}

// With count > 0, asks the source object (*holder_slot) for a string, decodes it with 0x08C1CA2C into a temporary buffer
// and, if that succeeds, builds an object from a copy of the bytes and stores it in `destination`.
void func_08A4C40C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 holder_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;

    const u32 source = word(rt, holder_slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    const u32 text = frame.at(8u);
    call_virtual(rt, ctx, source, 0x0Cu, {text, source});

    const u32 characters = word(rt, text);
    const u32 length = word(rt, characters - 0xCu);
    const u32 buffer = call(rt, ctx, 0x08B2B5E0u, {length});
    const s32 size = signed_of(call(rt, ctx, 0x08C1CA2Cu, {frame.at(1u), buffer, characters, length}));
    if (size >= 0) {
        const u32 copy = call(rt, ctx, 0x08B2B5E0u, {static_cast<u32>(size)});
        call(rt, ctx, guest::memcpy, {copy, buffer, static_cast<u32>(size)});
        const u32 made = frame.at(4u);
        call(rt, ctx, 0x08A44D9Cu, {made, copy, static_cast<u32>(size), 1u});
        if (destination != made) call(rt, ctx, guest::holder_reset, {destination, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
    }
    call(rt, ctx, guest::free, {buffer});
    give(ctx, 0x08D74FD0u);  // the empty string it is compared with
    release_string_093(rt, ctx, word(rt, text), frame.at(0u));
}

// Runs a state object fed from the source objects in `sources` (one value for count 1; Y/N option letters and a text for
// count >= 2), waits for its answer and stores the fixed string for that answer in `destination`.
void func_08A4C9A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 sources = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 state = frame.at(0x14u);
    call(rt, ctx, 0x08ACCAB4u, {state});

    if (count == 1) {
        const u32 source = word(rt, sources);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF090u});
        const u32 value = call_virtual(rt, ctx, source, 0x3Cu, {source});
        call(rt, ctx, 0x08ACC8C0u, {state, 0u, value});
    } else if (count >= 2) {
        const u32 first = word(rt, sources);
        if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF090u});
        const u32 letters = frame.at(0x0Cu);
        call_virtual(rt, ctx, first, 0x0Cu, {letters, first});

        const s32 length = s32_at(rt, word(rt, letters) - 0xCu);
        // A string whose count (data - 4) is not negative is made private before a letter is read.
        const auto letter = [&](u32 index) {
            if (s32_at(rt, word(rt, letters) - 4u) >= 0) call(rt, ctx, 0x08B88FF8u, {letters});
            return s8_at(rt, word(rt, letters) + index);
        };
        u32 flags = 0u;
        if (length > 0 && letter(0u) == 'N') flags = 1u;
        if (length >= 2 && letter(1u) == 'Y') flags |= 0x10u;
        if (length >= 3 && letter(2u) == 'N') flags |= 0x100u;

        const u32 second = word(rt, sources + 4u);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF090u});
        const u32 text = frame.at(0x10u);
        call_virtual(rt, ctx, second, 0x0Cu, {text, second});
        call(rt, ctx, 0x08ACC8D8u, {state, flags, word(rt, text)});
        release_string_093(rt, ctx, word(rt, text), frame.at(2u));
        release_string_093(rt, ctx, word(rt, letters), frame.at(1u));
    }

    // -1 means no answer yet.
    while (call(rt, ctx, 0x08ACC93Cu, {state}) == 0xFFFFFFFFu) {
        call(rt, ctx, 0x08B2E2B8u, {0x3E8u});
        if (call(rt, ctx, 0x08B1A844u) != 0u) {
            call(rt, ctx, 0x08ACC624u, {state});
            break;
        }
    }

    u32 answer_string;
    switch (call(rt, ctx, 0x08ACC93Cu, {state})) {
    case 0u: answer_string = 0x08CAF0ECu; break;
    case 1u: answer_string = 0x08CAF0F4u; break;
    case 2u: answer_string = 0x08CAF0F8u; break;
    case 3u: answer_string = 0x08CAF0DCu; break;
    default: answer_string = 0x08CAF0E4u; break;
    }
    const u32 literal = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {literal, answer_string, frame.at(3u)});
    const u32 made = frame.at(8u);
    call(rt, ctx, 0x08A6D2D4u, {made, literal});
    if (destination != made) call(rt, ctx, guest::holder_reset, {destination, word(rt, made)});
    call(rt, ctx, guest::holder_destroy, {made});
    give(ctx, 0x08D74FD0u);  // the empty string it is compared with
    release_string_093(rt, ctx, word(rt, literal), frame.at(0u));
    call(rt, ctx, 0x08ACC6BCu, {state});
}

// Calls 0x08A4D79C on the object with `setting`, then copies the object's floats at +0x34 / +0x38 to *out_x / *out_y.
void func_08A4D9EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out_x = argument(ctx, 1);
    const u32 out_y = argument(ctx, 2);
    const u32 setting = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A4D79Cu, {object, setting, 0u, 0u, 1u});
    // One at a time: an output may alias the second field.
    put_float(rt, out_x, float_at(rt, object + 0x34u));
    put_float(rt, out_y, float_at(rt, object + 0x38u));
}

// Reloads the object's handle at +0xA4 from `source`: releases the old one (0x08A4DD4C), reads a record with 0x08B10204
// and, if its handle is not zero, opens it (0x08A4DD6C) and stores it. Returns 0.
void func_08A4DDB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x90u);
    if (word(rt, object + 0xA4u) != 0u) call(rt, ctx, 0x08A4DD4Cu, {object, source});

    const u32 loaded = frame.at(0x40u);
    call(rt, ctx, 0x08B10204u, {loaded, source, 1u});
    const u32 record = frame.at(0u);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, record + offset, word(rt, loaded + offset));

    const u32 handle = word(rt, record + 0x20u);
    if (handle != 0u) {
        call(rt, ctx, 0x08A4DD6Cu, {handle});
        put(rt, object + 0xA4u, handle);
    }
    give(ctx, 0u);
}

// Builds a scratch context for `object`, makes an item from the string `text` (by 0x08A4E198 when the object's flag 0x1000 is
// set, else by 0x08A4E084 with its length), hands the object to 0x08A4E6F4 and returns the item.
void func_08A4E58C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 inverted = (argument(ctx, 2) & 0xFFu) ^ 1u;
    GuestFrame frame(ctx, 0x40u);
    const u32 scratch = frame.at(0u);
    call(rt, ctx, 0x08A4DEC8u, {scratch, object, inverted});
    u32 item;
    if ((word(rt, object + 0x58u) & 0x1000u) != 0u) {
        item = call(rt, ctx, 0x08A4E198u, {scratch, text});
    } else {
        const u32 length = call(rt, ctx, guest::strlen, {text});
        item = call(rt, ctx, 0x08A4E084u, {scratch, text, length});
    }
    call(rt, ctx, 0x08A4E6F4u, {object, 0u, inverted});
    call(rt, ctx, 0x08A4DF28u, {scratch});
    give(ctx, item);
}

} // namespace st_08A4BCF0
} // namespace gt::game

GT_DECOMP(0x08A4BCF0u, gt::game::st_08A4BCF0::func_08A4BCF0, gt::ReturnKind::Word);
GT_DECOMP(0x08A4C1E0u, gt::game::st_08A4BCF0::func_08A4C1E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A4C40Cu, gt::game::st_08A4BCF0::func_08A4C40C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4C9A4u, gt::game::st_08A4BCF0::func_08A4C9A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A4D9ECu, gt::game::st_08A4BCF0::func_08A4D9EC, gt::ReturnKind::Word);
GT_DECOMP(0x08A4DDB8u, gt::game::st_08A4BCF0::func_08A4DDB8, gt::ReturnKind::Word);
GT_DECOMP(0x08A4E58Cu, gt::game::st_08A4BCF0::func_08A4E58C, gt::ReturnKind::Word);
