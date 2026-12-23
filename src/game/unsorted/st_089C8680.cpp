// Structured rewrites of functions from 089C8680 on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Sets the string of entry `key` (a1) to `value` (a2) in the map of the object's (a0) block at +0x2C, inserting an entry
// with an empty string first when the key is missing.
void func_089C8680(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x10u), argument(ctx, 1));
    const u32 block = word(rt, self + 0x2Cu);
    const u32 map = block + 0x18u;
    u32 entry = call(rt, ctx, 0x08C009CCu, {map, frame.at(0x10u)});
    const u32 end = block + 0x1Cu;
    const u32 key = word(rt, frame.at(0x10u));
    if (entry == end || key < word(rt, entry + 0x10u)) {
        constexpr u32 empty_header = 0x08D74FD0u;
        put(rt, frame.at(0x4u), empty_header + 0xCu);
        put(rt, frame.at(0x8u), key);
        call(rt, ctx, 0x08B88F44u, {frame.at(0xCu), frame.at(0x4u), key});
        entry = call(rt, ctx, 0x08C0154Cu, {map, entry, frame.at(0x8u)});
        release_string_071(rt, ctx, word(rt, frame.at(0xCu)), frame.at(0x1u));
        const u32 pair_text = word(rt, frame.at(0x4u));
        give(ctx, pair_text);
        release_string_071(rt, ctx, pair_text, frame.at(0u));
    } else {
        give(ctx, 0x08D70000u);  // the upper half of the empty header's address
    }
    call(rt, ctx, 0x08B855E0u, {entry + 0x14u, value});
}

// Builds into `out` (a0) from the strings *first (a1) and *second (a2): a copy of first is replaced by second when first
// is shorter or does not end with second. Returns out.
void func_089C8818(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 result = frame.at(0xCu);
    const s32 first_length = s32_at(rt, word(rt, first) - 0xCu);
    const s32 second_length = s32_at(rt, word(rt, second) - 0xCu);
    call(rt, ctx, 0x08B88F44u, {result, first});
    bool replace = true;
    if (first_length >= second_length) {
        const u32 start = static_cast<u32>(first_length - second_length);
        if (word(rt, word(rt, first) - 0xCu) < start) call(rt, ctx, 0x08B5AEDCu, {0x08CA663Cu, first, start});
        call(rt, ctx, 0x08B8D96Cu, {frame.at(0x8u), first, start, static_cast<u32>(second_length)});
        const u32 second_text = word(rt, second);
        const u32 tail_text = word(rt, frame.at(0x8u));
        const u32 length = word(rt, second_text - 0xCu);
        put(rt, frame.at(0x10u), length);
        const u32 tail_length = word(rt, tail_text - 0xCu);
        const u32 shorter = tail_length < length ? frame.at(0x14u) : frame.at(0x10u);
        put(rt, frame.at(0x14u), tail_length);
        const u32 difference = call(rt, ctx, guest::memcmp, {second_text, tail_text, word(rt, shorter), shorter});
        replace = difference != 0u || length != tail_length;
        release_string_071(rt, ctx, tail_text, frame.at(0x2u));
    }
    if (replace) call(rt, ctx, 0x08B89054u, {result, second});
    if (call(rt, ctx, 0x08AA43CCu, {result}) == 0u) {
        const u32 source = call(rt, ctx, 0x08A5CC40u, {out});
        call(rt, ctx, 0x08B89124u, {frame.at(0x4u), source, result});
        call(rt, ctx, 0x08B855E0u, {result, frame.at(0x4u)});
        release_string_071(rt, ctx, word(rt, frame.at(0x4u)), frame.at(0x1u));
    }
    call(rt, ctx, 0x08AA58D4u, {out, result});
    release_string_071(rt, ctx, word(rt, result), frame.at(0u));
    give(ctx, out);
}

// Looks up the object named by the string at 0x08CA6654 in `context` (a1), passes it `value` (a2) through its virtual
// +0x108, registers it with the object at context+0x3C and builds `out` (a0) from it. Returns out.
void func_089C8A00(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 name = frame.at(0x4u);
    const u32 holder = frame.at(0x8u);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08CA6654u, frame.at(0x1u)});
    call(rt, ctx, 0x089C7234u, {holder, context, name});
    release_string_071(rt, ctx, word(rt, name), frame.at(0u));
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA665Cu});
    call_virtual(rt, ctx, object, 0x108u, {object, value});
    const u32 registry = word(rt, context + 0x3Cu);
    if (registry == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6384u});
    call(rt, ctx, 0x08A7CE50u, {registry, holder});
    call(rt, ctx, 0x089B3840u, {out, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, out);
}

// Only for mode (a2) 2: gets the handle of a1, asks the two objects in the pair at a3 for their strings (virtual +0xC)
// and passes handle and strings to 0x089C8C70.
void func_089C8EE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode != 2u) {
        give(ctx, 2u);
        return;
    }
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, 0x089C5850u, {holder, argument(ctx, 1)});
    const u32 handle = word(rt, holder);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA63A0u});
    const u32 first = word(rt, pair);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6304u});
    const u32 first_string = frame.at(0x8u);
    call_virtual(rt, ctx, first, 0xCu, {first_string, first});
    const u32 second = word(rt, pair + 4u);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6304u});
    const u32 second_string = frame.at(0x4u);
    call_virtual(rt, ctx, second, 0xCu, {second_string, second});
    call(rt, ctx, 0x089C8C70u, {handle, first_string, second_string});
    const u32 second_text = word(rt, second_string);
    give(ctx, 0x08D70000u);  // the upper half of the empty header's address
    release_string_071(rt, ctx, second_text, frame.at(0x1u));
    release_string_071(rt, ctx, word(rt, first_string), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Constructor of the object at a0: base class, vtable 0x08CBB888, its empty lists, two new 0x38-byte members named by the
// strings at 0x08CA63AC / 0x08CA63BC, default settings, then runs every registered initialiser.
void func_089C99DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 first_name = frame.at(0x8u);
    call(rt, ctx, 0x08A76ACCu, {object});

    put(rt, object, 0x08CBB888u);
    const u32 map_header = object + 0x18u;
    put(rt, object + 0x24u, map_header);
    put(rt, object + 0x20u, map_header);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x18u, 0u);
    put(rt, object + 0x1Cu, 0u);
    const u32 list = object + 0x30u;
    put(rt, object + 0x30u, list);
    put(rt, object + 0x2Cu, 0u);
    put(rt, list + 4u, list);
    call(rt, ctx, 0x08977AE4u, {object + 0x38u, 0x08CF6ED8u, list, map_header});

    call(rt, ctx, 0x08A69B3Cu, {first_name, 0x08CA63ACu});
    const u32 first_block = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {first_block, first_name});
    put(rt, frame.at(0xCu), first_block);
    call(rt, ctx, 0x08A76AB4u, {object + 0x3Cu, frame.at(0xCu)});
    call(rt, ctx, 0x08A69D68u, {first_name});

    const u32 second_name = frame.at(0u);
    call(rt, ctx, 0x08A69B3Cu, {second_name, 0x08CA63BCu});
    const u32 second_block = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {second_block, second_name});
    put(rt, frame.at(0x4u), second_block);
    call(rt, ctx, 0x08A76AB4u, {object + 0x40u, frame.at(0x4u)});
    call(rt, ctx, 0x08A69D68u, {second_name});

    constexpr u32 defaults = 0x08C8CC74u;
    const u32 last_default = word(rt, defaults + 0x1Cu);
    u32 values[7];
    for (u32 i = 0u; i < 7u; ++i) values[i] = word(rt, defaults + i * 4u);
    put8(rt, object + 0x46u, 1u);
    put8(rt, object + 0x44u, 0u);
    put8(rt, object + 0x45u, 0u);
    put8(rt, object + 0x47u, 0u);
    const u32 second_map_header = object + 0x4Cu;
    put(rt, object + 0x58u, second_map_header);
    put(rt, object + 0x5Cu, 0u);
    put(rt, object + 0x4Cu, 0u);
    put(rt, object + 0x50u, 0u);
    put(rt, object + 0x54u, second_map_header);
    put(rt, object + 0x7Cu, last_default);
    for (u32 i = 0u; i < 7u; ++i) put(rt, object + 0x60u + i * 4u, values[i]);

    u32 node = call(rt, ctx, 0x0897D4ACu,
                    {0u, second_map_header, last_default, values[0], values[1], values[2], values[3], values[4]});
    if (node == 0u) return;
    // 0x0897D4AC leaves its guard's address in a0, which the first initialiser receives.
    call_pointer(rt, ctx, word(rt, node + 4u), {0x08CF4098u});
    for (node = word(rt, node + 0xCu); node != 0u; node = word(rt, node + 0xCu)) {
        call_pointer(rt, ctx, word(rt, node + 4u));
    }
}

// For a positive mode (a2): makes an object from the handle of `key` (a1) and the object in holder (a3), `count` times
// (1, or what the virtual +0x30 of holder[1] says for mode 2), and stores it in the smart pointer `destination` (a0).
void func_089CA118(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 mode = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 made = frame.at(0x8u);
    call(rt, ctx, 0x089B395Cu, {made, 0x08CF6ED8u});
    const u32 handle_holder = frame.at(0xCu);
    if (mode > 0) {
        call(rt, ctx, 0x089C5850u, {handle_holder, key});
        u32 count = 1u;
        if (mode == 2) {
            const u32 counted = word(rt, holder + 4u);
            if (counted == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6304u});
            count = call_virtual(rt, ctx, counted, 0x30u, {counted});
        }
        const u32 handle = word(rt, handle_holder);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA63A0u});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6304u});
        const u32 name = frame.at(0x4u);
        call_virtual(rt, ctx, object, 0xCu, {name, object});
        call(rt, ctx, 0x089C9F24u, {handle, made, name, count});
        const u32 name_text = word(rt, name);
        give(ctx, 0x08D74FD0u);
        release_string_071(rt, ctx, name_text, frame.at(0u));
        if (destination != made) call(rt, ctx, guest::holder_reset, {destination, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {handle_holder});
    }
    call(rt, ctx, guest::holder_destroy, {made});
}

// Copies into `destination` (a1) the characters of the string built from `source` (a0) that fill columns `start` (a3) to
// `end` (t0), if they are at most `limit` (a2) bytes. A character's byte length comes from the table at 0x08C9316C.
void func_089CC0E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const s32 limit = signed_of(argument(ctx, 2));
    const s32 start = signed_of(argument(ctx, 3));
    const u32 end = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    constexpr u32 character_lengths = 0x08C9316Cu;
    put8(rt, destination, 0u);
    call(rt, ctx, 0x089CC040u, {frame.at(0x4u), source});
    const u32 text = word(rt, frame.at(0x4u));
    const s32 length = s32_at(rt, text - 0xCu);

    u32 cursor = text;
    bool inside = true;
    s32 first_byte = 0;
    for (s32 column = 0; inside && column < start; ++column) {
        const s32 size = s8_at(rt, character_lengths + u8_at(rt, cursor));
        first_byte += size;
        inside = first_byte < length;
        cursor += static_cast<u32>(size);
    }
    s32 end_byte = first_byte;
    const s32 columns = signed_of(end - static_cast<u32>(start));
    for (s32 column = 0; inside && column < columns; ++column) {
        const s32 size = s8_at(rt, character_lengths + u8_at(rt, cursor));
        end_byte += size;
        inside = end_byte < length;
        cursor += static_cast<u32>(size);
    }
    if (inside && limit >= end_byte - first_byte) {
        const s32 bytes = end_byte - first_byte;
        for (s32 i = 0; i < bytes; ++i) {
            put8(rt, destination + static_cast<u32>(i), u8_at(rt, text + static_cast<u32>(first_byte + i)));
        }
    }
    release_string_071(rt, ctx, text, frame.at(0u));
}

// Under the heap lock, takes the smart pointer at object+0x154 (a0) and empties it, detaches `listener` (a1) from it,
// attaches the one in `next` (a2) and `listener` to that, then stores `next` in the object.
void func_089CDA4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 listener = argument(ctx, 1);
    const u32 next = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    constexpr u32 empty_holder = 0x08CF6ED8u;
    constexpr u32 mutex = 0x08CF5134u;
    const u32 previous = frame.at(0x4u);
    const u32 slot = object + 0x154u;
    call(rt, ctx, 0x08969188u, {previous, empty_holder});
    const u32 saved_state = word(rt, object + 0x198u);
    call(rt, ctx, guest::heap_lock, {mutex});
    if (previous != slot) call(rt, ctx, guest::holder_reset, {previous, word(rt, slot)});
    put(rt, object + 0x198u, 0xFFFFFFFFu);
    const u32 empty = frame.at(0u);
    call(rt, ctx, 0x08969188u, {empty, empty_holder});
    if (slot != empty) call(rt, ctx, guest::holder_reset, {slot, word(rt, empty)});
    call(rt, ctx, guest::holder_destroy, {empty});
    call(rt, ctx, guest::heap_unlock, {mutex});

    u32 old_object = word(rt, previous);
    if (old_object != 0u) {
        if (listener != 0u) {
            call(rt, ctx, 0x089BA4D8u, {old_object, listener});
            old_object = word(rt, previous);
        }
        if (old_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6984u});
        call(rt, ctx, 0x089BA6CCu, {old_object, 0u});
    }
    if (word(rt, next) != 0u) {
        const u32 added = frame.at(0x8u);
        call(rt, ctx, 0x08969178u, {added, next});
        u32 new_object = word(rt, added);
        if (new_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6984u});
        call(rt, ctx, 0x089BA6CCu, {new_object, object + 0xE8u});
        new_object = word(rt, added);
        if (listener != 0u) {
            if (new_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6984u});
            call(rt, ctx, 0x089BAA60u, {new_object, listener});
        }
        call(rt, ctx, guest::holder_destroy, {added});
    }
    call(rt, ctx, guest::heap_lock, {mutex});
    if (slot != next) call(rt, ctx, guest::holder_reset, {slot, word(rt, next)});
    give(ctx, 1u);
    put8(rt, object + 0x1C4u, 1u);
    put(rt, object + 0x198u, saved_state);
    call(rt, ctx, guest::heap_unlock, {mutex});
    call(rt, ctx, guest::holder_destroy, {previous});
}

} // namespace st_089C8680
} // namespace gt::game

GT_DECOMP(0x089C8680u, gt::game::st_089C8680::func_089C8680, gt::ReturnKind::Word);
GT_DECOMP(0x089C8818u, gt::game::st_089C8680::func_089C8818, gt::ReturnKind::Word);
GT_DECOMP(0x089C8A00u, gt::game::st_089C8680::func_089C8A00, gt::ReturnKind::Word);
GT_DECOMP(0x089C8EE0u, gt::game::st_089C8680::func_089C8EE0, gt::ReturnKind::Word);
GT_DECOMP(0x089C99DCu, gt::game::st_089C8680::func_089C99DC, gt::ReturnKind::Word);
GT_DECOMP(0x089CA118u, gt::game::st_089C8680::func_089CA118, gt::ReturnKind::Word);
GT_DECOMP(0x089CC0E0u, gt::game::st_089C8680::func_089CC0E0, gt::ReturnKind::Void);
GT_DECOMP(0x089CDA4Cu, gt::game::st_089C8680::func_089CDA4C, gt::ReturnKind::Word);
