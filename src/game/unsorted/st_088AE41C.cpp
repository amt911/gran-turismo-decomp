// Structured rewrites of functions from 088AE41C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks the key a2 up in the map of the container a1 (under its lock) and copies the entry's {value, counted pointer} into the
// pair a0, adding a use; a missing or dead entry gives {0, 0}. Returns a0.
GT_FUNCTION(0x088B0638u, func_088B0638, Void, (Game &game, u32 pair, u32 container, u32 key)) {
    Frame frame(game, 0x30u);
    const u32 lock = container + 0x20u;
    const u32 key_slot = frame.at(0x4u);
    func_08B34888(game, lock);
    func_08B93CD8(game, key_slot, key, frame.at(0x1u));
    const u32 node = func_08BAED18(game, container + 8u, key_slot);

    u32 counted = 0u;
    bool alive = false;
    if (container + 0xCu != node) {
        counted = word(game, node + 0x18u);
        alive = counted != 0u && word(game, counted + 4u) != 0u;
    }
    if (alive) {
        put(game, pair + 4u, counted);
        // read again: the store above may overlap the count
        if (word(game, counted + 4u) != 0u) count_up(game, counted + 4u);
        put(game, pair, word(game, node + 0x14u));
    } else {
        put(game, pair, 0u);
        put(game, pair + 4u, 0u);
    }

    const u32 data = word(game, key_slot);
    const u32 holder = data - 0xCu;
    if (holder != 0x08D75298u) {
        const u32 references = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (signed_of(references) <= 0) func_08B93554(game, holder);
    }
    func_08B34B24(game, lock);
}

// For an active object (a0: +8 set, byte +0x328 set), runs element number 0x088B16A4(a1) of the table at +0x2CC with the count a2
// and the scale f12; returns that result times 3.6 as an integer, or 0 when there is nothing to run.
GT_FUNCTION(0x088B17A8u, func_088B17A8, Word, (Game &game, u32 object, u32 source, u32 count, float scale)) {
    Frame frame(game, 0x100u);
    if (word(game, object + 8u) == 0u || u8_at(game, object + 0x328u) == 0u) {
        return 0u;
    }
    const u32 matrix = object + 0x10u;
    const u32 index = func_088B16A4(game, source);
    const u32 element = word(game, object + index * 4u + 0x2CCu);
    if (element == 0u) {
        return 0u;
    }
    const u32 request = frame.at(0x0u);
    const u32 result = frame.at(0x10u);
    put(game, request + 0xCu, 0xFFFFFFFFu);
    put(game, request, count);
    put(game, request + 0x4u, 0u);
    put(game, request + 0x8u, 0u);
    func_088BB44C(game, result, element, request, matrix, index);
    const float speed = func_088BDA50(game, word(game, object + 8u), result, matrix, request, scale);
    return static_cast<u32>(gt::trunc_word(psp_mul(speed, float_of(0x40666666u))));
}

// Loads two settings of the object a0 from the source a1: the bytes at +0x329 and +0x32A, the 64-bit word at +0x308 and the
// block at +0x310.
GT_FUNCTION(0x088B1A24u, func_088B1A24, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 reader = frame.at(0x0u);
    const u32 value = frame.at(0x8u);
    put(game, reader, source);
    func_08BB0EA4(game, reader, object + 0x329u);
    func_08BB0ED0(game, reader, value);
    const u32 low = word(game, value);
    const u32 high = word(game, value + 4u);
    put(game, object + 0x308u, low);
    put(game, object + 0x30Cu, high);
    func_088B4178(game, object + 0x310u, reader);
    return func_08BB0EFC(game, reader, object + 0x32Au);
}

// Saves the settings of the object a0 into the buffer a1: clears it, then writes the byte +0x329, the 64-bit word +0x308, the
// block +0x310 and the byte +0x32A.
GT_FUNCTION(0x088B1C04u, func_088B1C04, Word, (Game &game, u32 object, u32 buffer)) {
    Frame frame(game, 0x20u);
    const u32 size = func_088B1888(game, word(game, object + 0x2E0u));
    gt_libc_memset(game, buffer, 0u, size);
    const u32 writer = frame.at(0x0u);
    const u32 value = frame.at(0x8u);
    put(game, writer, buffer);
    func_08BB0E20(game, writer, object + 0x329u);
    const u32 high = word(game, object + 0x30Cu);
    const u32 low = word(game, object + 0x308u);
    put(game, value + 4u, high);
    put(game, value, low);
    func_08BB0E4C(game, writer, value);
    func_088B3D38(game, object + 0x310u, writer);
    return func_08BB0E78(game, writer, object + 0x32Au);
}

// Init of the object a0 with the parent a1 from the source record a2: its owner, table of four elements, 64-bit seed, block +0x310
// (filled through three iterators over the 0x400-byte records at +0x2DC) and the flag bytes +0x328..+0x32A.
GT_FUNCTION(0x088B1F60u, func_088B1F60, Word, (Game &game, u32 object, u32 parent, u32 source)) {
    u32 result = 0u;
    Frame frame(game, 0xC0u);

    const u32 entry = word(game, source);
    put(game, object + 8u, entry);
    const bool accepted = entry != 0u && call_virtual(game, entry, 8u, {entry}).v0 != 0u;
    put8(game, object + 0x328u, accepted ? 1u : 0u);
    put8(game, object + 0x329u, 2u);

    put(game, object + 0xCu, word(game, source + 4u));
    const u32 made = func_088BA61C(game);
    func_088BADB4(game, object + 0x10u, made, 1u);
    for (u32 i = 0u; i != 4u; ++i) put(game, object + 0x2CCu + i * 4u, word(game, source + 0x14u + i * 4u));

    const u32 first_value = word(game, source + 0xCu);
    const u32 old_low = word(game, object + 0x300u);
    const u32 old_high = word(game, object + 0x304u);
    put(game, object + 0x2F8u, first_value);
    const u32 packed = word(game, source + 0x10u);
    u32 seed_low = (packed << 16) | 0x330Eu;
    u32 seed_high = packed >> 16;
    put(game, object + 0x2FCu, packed);
    if ((old_low | old_high) != 0u) {
        const u64 joined = func_08B708C4(game, seed_low, seed_high, old_low, old_high);
        seed_low = static_cast<u32>(joined);
        seed_high = static_cast<u32>(joined >> 32);
    }
    put(game, object + 0x308u, seed_low);
    put(game, object + 0x30Cu, seed_high);

    // Each iterator is {table, 0, owner, three result words}.
    u32 count = word(game, object + 0x2E0u);
    u32 begin = word(game, object + 0x2DCu);
    put(game, frame.at(0x30u), 0x088B448Cu);
    put(game, frame.at(0x38u), parent);
    put(game, frame.at(0x68u), parent);
    put(game, frame.at(0x60u), 0x088B448Cu);
    put(game, frame.at(0x64u), 0u);
    put(game, frame.at(0x34u), 0u);
    func_08BB0F28(game, frame.at(0x70u), begin, begin + (count << 10), frame.at(0x30u));

    count = word(game, object + 0x2E0u);
    begin = word(game, object + 0x2DCu);
    const u32 element = word(game, object + 8u);
    for (u32 i = 0u; i != 3u; ++i) put(game, frame.at(0x3Cu) + i * 4u, word(game, frame.at(0x70u) + i * 4u));
    put(game, frame.at(0x18u), 0x088B4494u);
    put(game, frame.at(0x20u), element);
    put(game, frame.at(0x5Cu), element);
    put(game, frame.at(0x54u), 0x088B4494u);
    put(game, frame.at(0x58u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    func_08BB0FF0(game, frame.at(0x80u), begin, begin + (count << 10), frame.at(0x18u));

    count = word(game, object + 0x2E0u);
    begin = word(game, object + 0x2DCu);
    const u32 owner = word(game, object + 0xCu);
    for (u32 i = 0u; i != 3u; ++i) put(game, frame.at(0x24u) + i * 4u, word(game, frame.at(0x80u) + i * 4u));
    put(game, frame.at(0x0u), 0x088B449Cu);
    put(game, frame.at(0x8u), owner);
    put(game, frame.at(0x50u), owner);
    put(game, frame.at(0x48u), 0x088B449Cu);
    put(game, frame.at(0x4Cu), 0u);
    put(game, frame.at(0x4u), 0u);
    func_08BB10B8(game, frame.at(0x90u), begin, begin + (count << 10), frame.at(0x0u));

    for (u32 i = 0u; i != 3u; ++i) put(game, frame.at(0xCu) + i * 4u, word(game, frame.at(0x90u) + i * 4u));
    func_088B4100(game, object + 0x310u);
    put8(game, object + 0x32Au, 0u);
    const u32 source_value = word(game, source + 8u);
    put8(game, object + 0x32Au, (result = func_088B1C94(game, word(game, object + 8u), source_value)));
    return result;
}

// When the object a0 is pending (byte +0x328): starts a timing with 0x08BB0C98, redraws the text with the scale its element's
// virtual +0x14 answers, and times again. Returns the last 0x08BB0C98 result, or 0.
GT_FUNCTION(0x088B260Cu, func_088B260C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x40u);
    if (u8_at(game, object + 0x328u) == 0u) {
        return 0u;
    }
    const u32 first_x = word(game, object + 0x2E4u);
    const u32 first_y = word(game, object + 0x2ECu);
    put(game, frame.at(0x10u), 0x088B46A8u);
    put(game, frame.at(0x14u), 0u);
    const u64 before = func_08BB0C98(game, first_x, first_y, frame.at(0x10u));
    put(game, frame.at(0x18u), static_cast<u32>(before));
    put(game, frame.at(0x1Cu), static_cast<u32>(before >> 32));
    put(game, frame.at(0x20u), static_cast<u32>(before));
    put(game, frame.at(0x24u), static_cast<u32>(before >> 32));

    const u32 element = word(game, object + 8u);
    const u32 method = word(game, word(game, element) + 0x14u);
    call_address(game, method, {element, element});
    func_088B243C(game, object);

    const u32 second_y = word(game, object + 0x2ECu);
    const u32 second_x = word(game, object + 0x2E4u);
    put(game, frame.at(0x0u), 0x088B4640u);
    put(game, frame.at(0x4u), 0u);
    const u64 after = func_08BB0C98(game, second_x, second_y, frame.at(0x0u));
    put(game, frame.at(0x8u), static_cast<u32>(after));
    put(game, frame.at(0xCu), static_cast<u32>(after >> 32));
    put(game, frame.at(0x20u), static_cast<u32>(after));
    put(game, frame.at(0x24u), static_cast<u32>(after >> 32));
    return static_cast<u32>(after);
}

// Destructor of the object a0: frees its four buffers, destroys the array of 0x400-byte elements at +0x2DC from the last to the
// first (element count in the word before it), destroys the base at +4 and leaves the base vtable.
GT_FUNCTION(0x088B32FCu, func_088B32FC, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    u32 buffer = word(game, object + 0x318u);
    put(game, object, 0x08CC30A0u);
    put(game, object + 4u, 0x08CC30B8u);
    if (buffer != 0u) func_08B61FC0(game, buffer);
    put(game, object + 0x31Cu, 0u);

    buffer = word(game, object + 0x310u);
    put(game, object + 0x318u, 0u);
    if (buffer != 0u) func_08B61FC0(game, buffer);
    put(game, object + 0x314u, 0u);

    buffer = word(game, object + 0x2F0u);
    put(game, object + 0x310u, 0u);
    if (buffer != 0u) func_08B61FC0(game, buffer);
    put(game, object + 0x2F4u, 0u);

    buffer = word(game, object + 0x2E4u);
    put(game, object + 0x2F0u, 0u);
    if (buffer != 0u) func_08B61FC0(game, buffer);
    put(game, object + 0x2E8u, 0u);

    const u32 array = word(game, object + 0x2DCu);
    put(game, object + 0x2E4u, 0u);
    if (array != 0u) {
        u32 element = array + (word(game, array - 4u) << 10);
        if (array != element) {
            do {
                element -= 0x400u;
                call_virtual(game, element, 0u, {element});
            } while (word(game, object + 0x2DCu) != element);
        }
        func_08B61FC0(game, element - 4u);
    }
    put(game, object + 0x2E0u, 0u);
    put(game, object + 0x2DCu, 0u);
    func_08AF20E8(game, object + 4u);
    put(game, object, 0x08CC31A0u);
    return 0x08CC31A0u;
}

} // namespace gt::game
