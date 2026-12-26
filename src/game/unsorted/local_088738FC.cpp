// Functions that share the helpers of this file.
#include "gt/functions/0887.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds the static record at `object` once, under the one-time `guard`. Returns the object, with v1 as the high word.
u64 static_object_record(Game &game, u32 guard, u32 object, u32 pointer, u32 class_pointer) {
    Frame frame(game, 0x10u);
    if (s8_at(game, guard) != 0) return pair(object, 0x08D70000u);
    const u64 acquired = func_08B6441C(game, guard);
    if (static_cast<u32>(acquired) == 0u) return pair(object, static_cast<u32>(acquired >> 32));
    put(game, object + 8u, pointer);
    put(game, object + 4u, 0u);
    put(game, object + 12u, 0u);
    put(game, object + 20u, 0u);
    put(game, object + 36u, 0u);
    put(game, object + 16u, 0u);
    put(game, object + 32u, 0u);
    put(game, object + 28u, 0u);
    put(game, object + 44u, 0u);
    put(game, object, class_pointer);
    put(game, object + 48u, 0u);
    (void)func_08B64494(game, guard);
    return pair(object, object + 0x1Cu);  // v1 still holds the second list of the object
}

// The current entry of a table: the index is the byte at +0x25, the entries are 8 bytes from +0x14.
u32 current_entry_024(Game &game, u32 table) {
    return word(game, table + u8_at(game, table + 0x25u) * 8u + 0x14u);
}

} // namespace

// If the object or its current entry at +0x14 is busy, calls 0x08AF7CB8. Otherwise passes to 0x08AF7C8C up to four square
// slices of the buffer (the object's, or the one of the entry at +0xC), or four empty ones when there is nothing to show.
GT_FUNCTION(0x088738FCu, func_088738FC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    u32 busy = word(game, self + 8u);
    if (busy == 0u) {
        const u32 entry = current_entry_024(game, word(game, self + 0x14u));
        if (entry != 0u) busy = word(game, entry + 8u);
    }
    if (busy != 0u) return func_08AF7CB8(game, busy);

    u32 size = 0u;
    const u32 sized = current_entry_024(game, word(game, self + 0xCu));
    if (sized != 0u && u8_at(game, sized + 0x2Cu) != 0u) size = word(game, word(game, sized + 8u) + 0x10u);

    const u32 table = word(game, self + 0xCu);
    u32 extent = 0u;
    const u32 entry = current_entry_024(game, table);
    if (entry != 0u && u8_at(game, entry + 0x2Cu) != 0u) extent = word(game, word(game, entry + 8u) + 0xCu);

    u32 buffer = word(game, self + 4u);
    if (buffer == 0u) {
        const u32 source = current_entry_024(game, table);
        if (source != 0u && u8_at(game, source + 0x2Cu) != 0u) buffer = word(game, source + 0x10u);
    }

    if (buffer != 0u && signed_of(size) > 0 && signed_of(extent) > 0) {
        const s32 slices = signed_of(extent) / signed_of(size);
        const s32 count = slices < 4 ? slices : 4;
        u32 row = 0u;
        for (s32 index = 0;; ++index) {
            // The minimum is picked in the frame on every test.
            put(game, frame.at(4u), 4u);
            put(game, frame.at(0u), static_cast<u32>(slices));
            if (index >= count) break;
            const s32 area = signed_of(size * row);
            row += size;
            func_08AF7C8C(game, static_cast<u32>(index), buffer + static_cast<u32>(area / 2), size, size, 8u);
        }
        return 0u;
    }
    u32 last = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        last = func_08AF7C8C(game, index, 0u, 0u, 0u, 8u);
    }
    return last;
}

// Static record at 0x08D75884, built once.
GT_FUNCTION(0x08B9BCB8u, func_08B9BCB8, DoubleWord, (Game &game)) {
    return static_object_record(game, 0x08D75440u, 0x08D75884u, 0x08C89848u, 0x08CBFF28u);
}

// Static record at 0x08D758F4, built once.
GT_FUNCTION(0x08B9CEBCu, func_08B9CEBC, DoubleWord, (Game &game)) {
    return static_object_record(game, 0x08D757A0u, 0x08D758F4u, 0x08C89848u, 0x08CC0E88u);
}

// Static record at 0x08D75A78, built once.
GT_FUNCTION(0x08B9DDB0u, func_08B9DDB0, DoubleWord, (Game &game)) {
    return static_object_record(game, 0x08D757A8u, 0x08D75A78u, 0x08C89848u, 0x08CC0290u);
}

// Static record at 0x08D75B58, built once.
GT_FUNCTION(0x08B9E8D4u, func_08B9E8D4, DoubleWord, (Game &game)) {
    return static_object_record(game, 0x08D757B0u, 0x08D75B58u, 0x08C89848u, 0x08CBFFE0u);
}

} // namespace gt::game
