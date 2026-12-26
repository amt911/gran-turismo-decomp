// Structured rewrites of functions from 08890E8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08890E8C {

using namespace gt::game::structured;

namespace {

// The optional fields of a record: which header bit announces each, which reader decodes it and where it lands.
struct OptionalField_029 {
    u32 mask;
    u32 reader;
    u32 offset;
};

static constexpr OptionalField_029 optional_fields_029[] = {
    {0x800u, 0x08BABCBCu, 0x0u},  {0x1000u, 0x08BABCBCu, 0x1u},  {0x8u, 0x08BABCF4u, 0x2u},    {0x2u, 0x08BABD2Cu, 0x4u},
    {0x10u, 0x08BABCF4u, 0x6u},   {0x20u, 0x08BABCBCu, 0x7u},    {0x1u, 0x08BABD2Cu, 0x8u},    {0x4u, 0x08BABD2Cu, 0xAu},
    {0x80u, 0x08BABD2Cu, 0xCu},   {0x40u, 0x08BABD2Cu, 0xEu},    {0x2000u, 0x08BABCBCu, 0x14u}, {0x100u, 0x08BABD2Cu, 0x10u},
    {0x200u, 0x08BABCF4u, 0x12u}, {0x400u, 0x08BABCF4u, 0x13u},
};

} // namespace

} // namespace st_08890E8C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08890E8C;

// Fills the big-endian block of `object` from the car `source`: the flag byte, a pair of words, four entries and, when
// the flag is set, the value of the handle at source+0x628. Returns that last (swapped) value.
GT_FUNCTION(0x08890E8Cu, func_08890E8C, Void, (Game &game, u32 object, u32 source, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x20u);
    func_08890CC8(game, object);
    const u32 block = func_0888F548(game, object);
    put(game, block + 0x64u, __builtin_bswap32(flag));
    put(game, block + 0xE0u, __builtin_bswap32(word(game, source + 0x38u)));
    const u64 pair = func_08B2DEE4(game);
    put(game, block + 0x18u, __builtin_bswap32(static_cast<u32>(pair >> 32)));
    put(game, block + 0x1Cu, __builtin_bswap32(static_cast<u32>(pair)));
    for (u32 entry = 0u; entry != 4u; ++entry) {
        const u32 record = func_088DF13C(game, source, entry);
        put(game, block + 0x78u + entry * 4u, __builtin_bswap32(word(game, record + 0x70u)));
        put(game, block + 0x88u + entry * 4u, __builtin_bswap32(word(game, record + 0x7Cu)));
        const u32 half = func_088DA1C8(game, source, entry);
        put16(game, block + 0x70u + entry * 2u, __builtin_bswap16(static_cast<u16>(half)));
    }
    const u32 handle = word(game, source + 0x628u);
    u32 value = 0u;
    if (flag != 0u && handle != 0u) value = __builtin_bswap32(func_088CEF68(game, handle));
    put(game, block + 0x6Cu, value);
}

// When the byte at object+0xAC is set, moves the pending pair at +0xA4 / +0xA8 into the first two words and hands it to
// 0x0888F53C on object+8.
GT_FUNCTION(0x08891140u, func_08891140, Void, (Game &game, u32 object)) {
    const u32 pending = u8_at(game, object + 0xACu);
    if (pending == 0u) {
        return;
    }
    const u32 first = word(game, object + 0xA4u);
    const u32 second = word(game, object + 0xA8u);
    put(game, object + 0xA4u, 0u);
    put(game, object, first);
    put(game, object + 4u, second);
    put(game, object + 0xA8u, 0u);
    func_0888F53C(game, object + 8u, first, second);
}

// When 0x08891124 accepts the new pair (a1, a2), keeps the object's old pair at +0xA4 / +0xA8, installs the new one, calls
// 0x0888F53C on object+8 and sets the byte at +0xAC. Returns whether it did.
GT_FUNCTION(0x088917B4u, func_088917B4, Word, (Game &game, u32 object, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    if (func_08891124(game, first) == 0u) {
        return 0u;
    }
    const u32 old_first = word(game, object);
    const u32 old_second = word(game, object + 4u);
    put(game, object, first);
    put(game, object + 0xA4u, old_first);
    put(game, object + 0xA8u, old_second);
    put(game, object + 4u, second);
    func_0888F53C(game, object + 8u, first, second);
    put8(game, object + 0xACu, 1u);
    return 1u;
}

// When 0x08891488 accepts the object, rebuilds what hangs from it (fields +0xC, +0x20, +0x34, +0x40 and +0x4C) and
// returns 1; returns 0 otherwise.
GT_FUNCTION(0x08892474u, func_08892474, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    if (signed_of(func_08891488(game, object)) < 0) {
        return 0u;
    }
    func_088F8A84(game, word(game, object + 0xCu), word(game, object + 0x20u), 0u);
    const u32 parts = func_088984D4(game, word(game, object + 0xCu), word(game, object + 0x20u));
    const u32 field_40 = word(game, object + 0x40u);
    func_08890288(game, word(game, object + 0x4Cu), word(game, object + 0x34u), field_40);
    const u32 second = func_08890C5C(game, word(game, object + 0x4Cu), 0u);
    const u32 third = func_08890B20(game, word(game, object + 0x4Cu), 0u);
    func_08896070(game, parts, second, third);
    const u32 source = word(game, object + 0x4Cu);
    const u32 head = word(game, object);
    const u32 block = func_0888F548(game, source);
    const u32 field_c = word(game, object + 0xCu);
    const u32 field_4 = word(game, object + 0x4u);
    func_08892468(game, head, block, 0u, 2u, field_4, field_c);
    func_088963C4(game, parts);
    return 1u;
}

// When 0x08892474 did nothing but 0x08891290 applies to the object, rebuilds the entry selected by the slot at +0x74
// (0x481907FF at +0x50 + 4 * slot means none) and ends in 0x088963C4 on the parts kept at +0x28.
GT_FUNCTION(0x08892544u, func_08892544, Void, (Game &game, u32 object)) {
    u32 parts = 0u;
    {
        Frame frame(game, 0x10u);
        if (func_08892474(game, object) != 0u) return;
        if (func_08891290(game, object) == 0u) return;
        const u32 slot_address = object + word(game, object + 0x74u) * 4u;
        const u32 selected = word(game, slot_address + 0x50u);
        if (selected == 0x481907FFu) {
            return;
        }
        func_0889144C(game, object);
        const u32 built = func_088984D4(game, word(game, object + 0xCu), word(game, object + 0x1Cu));
        const u32 entry = object + word(game, object + 0x74u) * 4u;
        put(game, object + 0x28u, built);
        const u32 field_38 = word(game, entry + 0x38u);
        func_08890288(game, word(game, entry + 0x44u), word(game, entry + 0x2Cu), field_38);
        const u32 first_slot = word(game, object + 0x74u);
        const u32 kept = word(game, object + 0x28u);
        const u32 second = func_08890C5C(game, word(game, object + first_slot * 4u + 0x44u), 0u);
        const u32 third = func_08890B20(game, word(game, object + word(game, object + 0x74u) * 4u + 0x44u), 0u);
        func_08896070(game, kept, second, third);
        const u32 last_slot = word(game, object + 0x74u);
        const u32 head = word(game, object);
        const u32 block = func_0888F548(game, word(game, object + last_slot * 4u + 0x44u));
        const u32 field_1c = word(game, object + 0x1Cu);
        const u32 field_4 = word(game, object + 0x4u);
        const u32 field_c = word(game, object + 0xCu);
        func_08892468(game, head, block, 0u, field_1c, field_4, field_c);
        parts = word(game, object + 0x28u);
    }
    func_088963C4(game, parts);
}

// Clears the three counters at +0x8450 of the object and initialises four rows (0x3E8 apart) of its three tables at +0x38,
// +0x184 and +0x2D0.
GT_FUNCTION(0x088931A0u, func_088931A0, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object + 0x8458u, 0u);
    put(game, object + 0x8450u, 0u);
    put(game, object + 0x8454u, 0u);
    for (u32 row = 0u; row != 4u; ++row) {
        const u32 offset = row * 0x3E8u;
        func_08893AC8(game, object + 0x38u + offset);
        func_08893AC8(game, object + 0x184u + offset);
        func_08893AC8(game, object + 0x2D0u + offset);
    }
}

// Under the mutex at object+4 swaps the signed bytes at +1 and +2; then, if the flag at +0x2C is 1, clears it and sends
// message 0x1A to the object through 0x0889349C.
GT_FUNCTION(0x088937E0u, func_088937E0, Void, (Game &game, u32 object)) {
    Frame frame(game, 0xB0u);
    const u32 lock = object + 4u;
    gt_libc_page_heap_heap_lock(game, lock);
    const s32 first = s8_at(game, object + 1u);
    const s32 second = s8_at(game, object + 2u);
    put8(game, object + 2u, static_cast<u32>(first));
    put8(game, object + 1u, static_cast<u32>(second));
    gt_libc_page_heap_heap_unlock(game, lock);
    const u32 flag = word(game, object + 0x2Cu);
    if (flag != 1u) return;
    put(game, object + 0x2Cu, 0u);
    const u32 message = frame.at(0x0u);
    put(game, message, 0x1Au);
    put(game, message + 0x8u, 0u);
    put(game, message + 0xCu, 0u);
    put(game, message + 0x10u, 0u);
    put8(game, message + 0x14u, 0u);
    func_0889349C(game, object, message);
}

// Reads an array from the stream at a1 (a count, then 32-byte elements) into the record a0 points to, and returns the
// stream position after it.
GT_FUNCTION(0x08893E30u, func_08893E30, Void, (Game &game, u32 holder, u32 stream)) {
    Frame frame(game, 0x10u);
    const u32 elements = stream + 4u;
    const u32 count = word(game, stream);
    put(game, word(game, holder) + 4u, count);
    const u32 record = word(game, holder);
    const u32 bytes = word(game, record + 4u) * 32u;
    gt_libc_memcpy(game, word(game, record + 8u), elements, bytes);
}

// Splits item a1 - 1 of the object's series of doubling groups (1, 2, 4, ...) into group and position, and passes them to
// 0x08B1CA60 on object+0x28: the group as a run of ones, one more bit, then the position in `group` bits.
GT_FUNCTION(0x08894B70u, func_08894B70, Void, (Game &game, u32 object, u32 number)) {
    const u32 writer = object + 0x28u;
    u64 position = 0u;
    u32 group = 0u;
    {
        Frame frame(game, 0x20u);
        if (number > 1u) {
            position = number - 1u;
            u64 size = 1u;
            do {
                position -= size;
                ++group;
                size = u64{1} << (group & 63u);
            } while (position >= size);
        }
        func_08B1CA60(game, writer, number != 0u ? 1u : 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, group);
        func_08B1CA60(game, writer, 0u, 0u, 0u, 1u);
    }
    func_08B1CA60(game, writer, 0u, static_cast<u32>(position), static_cast<u32>(position >> 32), group);
}

// Produces the next record of the stream reader a0 into a1: decodes the optional fields it announces (or repeats the
// previous ones), advances the counters and returns 1; returns 0 when there is nothing to decode.
GT_FUNCTION(0x088951FCu, func_088951FC, Word, (Game &game, u32 reader, u32 destination)) {
    Frame frame(game, 0x40u);
    func_0892B440(game, destination);
    if (u8_at(game, reader + 0x18u) != 0u) {
        return 0u;
    }
    const u32 header = func_08894B60(game, word(game, reader));

    bool available = false;
    if (s32_at(game, reader + 8u) < signed_of(__builtin_bswap32(word(game, header + 0xCu)))) {
        const u32 room = __builtin_bswap32(word(game, header + 8u));
        const u32 used = word(game, reader + 0x2Cu) - word(game, reader + 0x28u);
        available = used < room;
    }

    u32 produced = 0u;
    if (available) {
        const u32 current = word(game, reader + 0x1Cu);
        const u32 decoded = frame.at(0x0u);
        func_0892B4B0(game, decoded, current);
        const s32 value = s16_at(game, current + 4u);
        put(game, current + 0x40u, static_cast<u32>(value));
        const s32 magnitude = value > -value ? value : -value;
        if (magnitude >= 0x10) {
            const s32 predicted = value * 2 - s16_at(game, current + 0x24u);
            const s32 limited = predicted >= 0x1001 ? 0x1000 : (predicted > -0x1000 ? predicted : -0x1000);
            put(game, current + 0x40u, static_cast<u32>(limited));
        }
        const u32 result = word(game, current + 0x40u);
        const s32 repeats = s32_at(game, reader + 0x24u);
        put16(game, frame.at(0x4u), result);
        if (repeats <= 0) {
            const u32 flags = func_08894C6C(game, reader) - 1u;
            for (const OptionalField_029 &field : optional_fields_029) {
                if ((flags & field.mask) != 0u) call_address(game, field.reader, {reader, frame.at(field.offset)});
            }
            if ((flags & 0x4000u) != 0u) {
                const s32 extra = signed_of(func_08894C6C(game, reader) - 1u);
                s32 index = 0;
                for (; index < extra; ++index) {
                    func_08BABCF4(game, reader, frame.at(0x16u) + static_cast<u32>(index));
                }
                if (extra < 10) {
                    do {
                        put8(game, frame.at(0x16u) + static_cast<u32>(index), 0u);
                        ++index;
                    } while (index != 10);
                }
                put8(game, frame.at(0x3u), static_cast<u32>(extra));
            }
            put(game, reader + 0x24u, func_08894C6C(game, reader));
        }
        func_0892B4B0(game, destination, decoded);
        produced = 1u;
    } else {
        func_08894E10(game, reader);
    }

    const u32 next_position = word(game, reader + 8u) + 1u;
    const u32 remaining = word(game, reader + 0x24u) - 1u;
    const u32 current = word(game, reader + 0x1Cu);
    put(game, reader + 0x24u, remaining);
    put(game, reader + 8u, next_position);
    func_0892B4B0(game, current + 0x20u, current);
    func_0892B4B0(game, current, destination);
    const s32 limit = signed_of(__builtin_bswap32(word(game, header + 0xCu)));
    if (s32_at(game, reader + 8u) >= limit) func_08894E10(game, reader);
    return produced;
}

} // namespace gt::game
