// Structured rewrites of functions from 08890E8C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Fills the big-endian block of `object` from the car `source`: the flag byte, a pair of words, four entries and, when
// the flag is set, the value of the handle at source+0x628. Returns that last (swapped) value.
void func_08890E8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08890CC8u, {object});
    const u32 block = call(rt, ctx, 0x0888F548u, {object});
    put(rt, block + 0x64u, __builtin_bswap32(flag));
    put(rt, block + 0xE0u, __builtin_bswap32(word(rt, source + 0x38u)));
    const u64 pair = call_wide(rt, ctx, 0x08B2DEE4u);
    put(rt, block + 0x18u, __builtin_bswap32(static_cast<u32>(pair >> 32)));
    put(rt, block + 0x1Cu, __builtin_bswap32(static_cast<u32>(pair)));
    for (u32 entry = 0u; entry != 4u; ++entry) {
        const u32 record = call(rt, ctx, 0x088DF13Cu, {source, entry});
        put(rt, block + 0x78u + entry * 4u, __builtin_bswap32(word(rt, record + 0x70u)));
        put(rt, block + 0x88u + entry * 4u, __builtin_bswap32(word(rt, record + 0x7Cu)));
        const u32 half = call(rt, ctx, 0x088DA1C8u, {source, entry});
        put16(rt, block + 0x70u + entry * 2u, __builtin_bswap16(static_cast<u16>(half)));
    }
    const u32 handle = word(rt, source + 0x628u);
    u32 value = 0u;
    if (flag != 0u && handle != 0u) value = __builtin_bswap32(call(rt, ctx, 0x088CEF68u, {handle}));
    put(rt, block + 0x6Cu, value);
    give(ctx, value);
}

// When the byte at object+0xAC is set, moves the pending pair at +0xA4 / +0xA8 into the first two words and hands it to
// 0x0888F53C on object+8.
void func_08891140(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 pending = u8_at(rt, object + 0xACu);
    if (pending == 0u) {
        give(ctx, pending);
        return;
    }
    const u32 first = word(rt, object + 0xA4u);
    const u32 second = word(rt, object + 0xA8u);
    put(rt, object + 0xA4u, 0u);
    put(rt, object, first);
    put(rt, object + 4u, second);
    put(rt, object + 0xA8u, 0u);
    give(ctx, first);
    tail_call(ctx, 0x0888F53Cu, {object + 8u, first, second, object});
}

// When 0x08891124 accepts the new pair (a1, a2), keeps the object's old pair at +0xA4 / +0xA8, installs the new one, calls
// 0x0888F53C on object+8 and sets the byte at +0xAC. Returns whether it did.
void func_088917B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x08891124u, {first, second, second}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 old_first = word(rt, object);
    const u32 old_second = word(rt, object + 4u);
    put(rt, object, first);
    put(rt, object + 0xA4u, old_first);
    put(rt, object + 0xA8u, old_second);
    put(rt, object + 4u, second);
    give(ctx, old_first);
    call(rt, ctx, 0x0888F53Cu, {object + 8u, first, second});
    put8(rt, object + 0xACu, 1u);
    give(ctx, 1u);
}

// Builds the car of entry a2 of the data a1 for the object a0 (a3 = context for the callees, t0 = car table, t1 = owner of
// the parts, t2 = mode): sets up its parameter, fills one part per 16-byte item of the entry, then applies the item values.
void func_088921E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 header = argument(ctx, 1);
    const u32 entry_offset = argument(ctx, 2) * 32u;
    const u32 context = argument(ctx, 3);
    const u32 table = argument(ctx, 4);
    const u32 owner = argument(ctx, 5);
    const u32 mode = argument(ctx, 6) & 0xFFu;
    GuestFrame frame(ctx, 0x90u);
    const u32 parameter = frame.at(0x0u);
    const u32 item = frame.at(0x8u);
    const u32 entry = __builtin_bswap32(word(rt, header + 0xDCu)) + entry_offset;

    call(rt, ctx, 0x088A79ACu, {parameter, 0u, entry_offset});
    const u32 found = call(rt, ctx, 0x088DCD28u, {table, context});
    call(rt, ctx, 0x088A6DE4u, {parameter, __builtin_bswap32(word(rt, entry + 4u))});
    if (mode != 0u) {
        call(rt, ctx, guest::deep_copy, {found + 8u, parameter});
        call(rt, ctx, 0x088A1A3Cu, {word(rt, object + 0x90u), context, parameter, 0u});
    } else {
        call(rt, ctx, 0x088A4068u, {found, parameter});
    }

    const u32 items = __builtin_bswap32(word(rt, entry + 0x14u));
    u32 source = items;
    for (s32 index = 0; index < signed_of(__builtin_bswap32(word(rt, entry + 0x10u))); ++index) {
        const u32 part = call(rt, ctx, 0x088984C4u, {owner, context, static_cast<u32>(index)});
        call(rt, ctx, 0x08897B8Cu, {item});
        const u32 value = word(rt, source);
        const u64 code = call_wide(rt, ctx, guest::car_code, {parameter});
        call(rt, ctx, 0x08897F60u, {item, __builtin_bswap32(value), static_cast<u32>(code), static_cast<u32>(code >> 32)});
        if (mode != 0u) {
            call(rt, ctx, 0x08897470u, {part + 0x20u, item});
        } else {
            call(rt, ctx, 0x088981E0u, {part, item});
        }
        call(rt, ctx, 0x088978B4u, {item});
        source += 0x10u;
    }

    if (mode == 1u) {
        const u32 value = __builtin_bswap32(word(rt, entry + 8u));
        call(rt, ctx, 0x088A13F4u, {word(rt, object + 0x90u), context, value});
        call(rt, ctx, 0x088DD714u, {table, context, context});
    }
    call(rt, ctx, 0x088A2240u, {word(rt, object + 0x90u), context, __builtin_bswap32(word(rt, entry + 8u))});
    if (word(rt, header + 0xE4u) != 0u) {
        const u32 flag = word(rt, header + 0x68u);
        const u32 value = __builtin_bswap32(word(rt, entry + 0xCu));
        call(rt, ctx, 0x088DA7ACu, {word(rt, object + 0x8Cu), context, value, flag != 0u ? 1u : 0u});
    }

    u32 record = items;
    s32 index = 0;
    for (; index < signed_of(__builtin_bswap32(word(rt, entry + 0x10u))); ++index) {
        const u32 part = call(rt, ctx, 0x088984C4u, {owner, context, static_cast<u32>(index)});
        call_virtual(rt, ctx, part, 0x70u, {part, context, __builtin_bswap32(word(rt, record + 4u))});
        record += 0x10u;
    }
    give(ctx, 0u);
    call(rt, ctx, 0x088A7548u, {parameter, context, static_cast<u32>(index)});
}

// When 0x08891488 accepts the object, rebuilds what hangs from it (fields +0xC, +0x20, +0x34, +0x40 and +0x4C) and
// returns 1; returns 0 otherwise.
void func_08892474(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (signed_of(call(rt, ctx, 0x08891488u, {object})) < 0) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x088F8A84u, {word(rt, object + 0xCu), word(rt, object + 0x20u), 0u});
    const u32 parts = call(rt, ctx, 0x088984D4u, {word(rt, object + 0xCu), word(rt, object + 0x20u)});
    const u32 field_40 = word(rt, object + 0x40u);
    call(rt, ctx, 0x08890288u, {word(rt, object + 0x4Cu), word(rt, object + 0x34u), field_40});
    const u32 second = call(rt, ctx, 0x08890C5Cu, {word(rt, object + 0x4Cu), 0u});
    const u32 third = call(rt, ctx, 0x08890B20u, {word(rt, object + 0x4Cu), 0u});
    call(rt, ctx, 0x08896070u, {parts, second, third});
    const u32 source = word(rt, object + 0x4Cu);
    const u32 head = word(rt, object);
    const u32 block = call(rt, ctx, 0x0888F548u, {source});
    const u32 field_c = word(rt, object + 0xCu);
    const u32 field_4 = word(rt, object + 0x4u);
    call(rt, ctx, 0x08892468u, {head, block, 0u, 2u, field_4, field_c});
    call(rt, ctx, 0x088963C4u, {parts});
    give(ctx, 1u);
}

// When 0x08892474 did nothing but 0x08891290 applies to the object, rebuilds the entry selected by the slot at +0x74
// (0x481907FF at +0x50 + 4 * slot means none) and ends in 0x088963C4 on the parts kept at +0x28.
void func_08892544(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 parts = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x08892474u, {object}) != 0u) return;
        if (call(rt, ctx, 0x08891290u, {object}) == 0u) return;
        const u32 slot_address = object + word(rt, object + 0x74u) * 4u;
        const u32 selected = word(rt, slot_address + 0x50u);
        if (selected == 0x481907FFu) {
            give(ctx, slot_address);
            return;
        }
        call(rt, ctx, 0x0889144Cu, {object, selected});
        const u32 built = call(rt, ctx, 0x088984D4u, {word(rt, object + 0xCu), word(rt, object + 0x1Cu)});
        const u32 entry = object + word(rt, object + 0x74u) * 4u;
        put(rt, object + 0x28u, built);
        const u32 field_38 = word(rt, entry + 0x38u);
        call(rt, ctx, 0x08890288u, {word(rt, entry + 0x44u), word(rt, entry + 0x2Cu), field_38});
        const u32 first_slot = word(rt, object + 0x74u);
        const u32 kept = word(rt, object + 0x28u);
        const u32 second = call(rt, ctx, 0x08890C5Cu, {word(rt, object + first_slot * 4u + 0x44u), 0u});
        const u32 third = call(rt, ctx, 0x08890B20u, {word(rt, object + word(rt, object + 0x74u) * 4u + 0x44u), 0u});
        call(rt, ctx, 0x08896070u, {kept, second, third});
        const u32 last_slot = word(rt, object + 0x74u);
        const u32 head = word(rt, object);
        const u32 block = call(rt, ctx, 0x0888F548u, {word(rt, object + last_slot * 4u + 0x44u)});
        const u32 field_1c = word(rt, object + 0x1Cu);
        const u32 field_4 = word(rt, object + 0x4u);
        const u32 field_c = word(rt, object + 0xCu);
        call(rt, ctx, 0x08892468u, {head, block, 0u, field_1c, field_4, field_c});
        parts = word(rt, object + 0x28u);
    }
    tail_call(ctx, 0x088963C4u, {parts});
}

// Clears the three counters at +0x8450 of the object and initialises four rows (0x3E8 apart) of its three tables at +0x38,
// +0x184 and +0x2D0.
void func_088931A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object + 0x8458u, 0u);
    put(rt, object + 0x8450u, 0u);
    put(rt, object + 0x8454u, 0u);
    give(ctx, object + 0x10000u);
    for (u32 row = 0u; row != 4u; ++row) {
        const u32 offset = row * 0x3E8u;
        call(rt, ctx, 0x08893AC8u, {object + 0x38u + offset});
        call(rt, ctx, 0x08893AC8u, {object + 0x184u + offset});
        call(rt, ctx, 0x08893AC8u, {object + 0x2D0u + offset});
    }
}

// Under the mutex at object+4 swaps the signed bytes at +1 and +2; then, if the flag at +0x2C is 1, clears it and sends
// message 0x1A to the object through 0x0889349C.
void func_088937E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0xB0u);
    const u32 lock = object + 4u;
    call(rt, ctx, guest::heap_lock, {lock});
    const s32 first = s8_at(rt, object + 1u);
    const s32 second = s8_at(rt, object + 2u);
    put8(rt, object + 2u, static_cast<u32>(first));
    put8(rt, object + 1u, static_cast<u32>(second));
    call(rt, ctx, guest::heap_unlock, {lock});
    const u32 flag = word(rt, object + 0x2Cu);
    give(ctx, 1u);
    if (flag != 1u) return;
    put(rt, object + 0x2Cu, 0u);
    const u32 message = frame.at(0x0u);
    put(rt, message, 0x1Au);
    put(rt, message + 0x8u, 0u);
    put(rt, message + 0xCu, 0u);
    put(rt, message + 0x10u, 0u);
    put8(rt, message + 0x14u, 0u);
    give(ctx, 0x1Au);
    call(rt, ctx, 0x0889349Cu, {object, message});
}

// Reads an array from the stream at a1 (a count, then 32-byte elements) into the record a0 points to, and returns the
// stream position after it.
void func_08893E30(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 elements = stream + 4u;
    const u32 count = word(rt, stream);
    put(rt, word(rt, holder) + 4u, count);
    const u32 record = word(rt, holder);
    const u32 bytes = word(rt, record + 4u) * 32u;
    call(rt, ctx, guest::memcpy, {word(rt, record + 8u), elements, bytes});
    give(ctx, elements + word(rt, word(rt, holder) + 4u) * 32u);
}

// Splits item a1 - 1 of the object's series of doubling groups (1, 2, 4, ...) into group and position, and passes them to
// 0x08B1CA60 on object+0x28: the group as a run of ones, one more bit, then the position in `group` bits.
void func_08894B70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 number = argument(ctx, 1);
    const u32 writer = object + 0x28u;
    u64 position = 0u;
    u32 group = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        if (number > 1u) {
            position = number - 1u;
            u64 size = 1u;
            do {
                position -= size;
                ++group;
                size = u64{1} << (group & 63u);
            } while (position >= size);
        }
        call(rt, ctx, 0x08B1CA60u, {writer, number != 0u ? 1u : 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, group});
        call(rt, ctx, 0x08B1CA60u, {writer, 0u, 0u, 0u, 1u});
    }
    tail_call(ctx, 0x08B1CA60u, {writer, 0u, static_cast<u32>(position), static_cast<u32>(position >> 32), group});
}

// Produces the next record of the stream reader a0 into a1: decodes the optional fields it announces (or repeats the
// previous ones), advances the counters and returns 1; returns 0 when there is nothing to decode.
void func_088951FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 reader = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x0892B440u, {destination, destination});
    if (u8_at(rt, reader + 0x18u) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 header = call(rt, ctx, 0x08894B60u, {word(rt, reader)});

    bool available = false;
    if (s32_at(rt, reader + 8u) < signed_of(__builtin_bswap32(word(rt, header + 0xCu)))) {
        const u32 room = __builtin_bswap32(word(rt, header + 8u));
        const u32 used = word(rt, reader + 0x2Cu) - word(rt, reader + 0x28u);
        available = used < room;
    }

    u32 produced = 0u;
    if (available) {
        const u32 current = word(rt, reader + 0x1Cu);
        const u32 decoded = frame.at(0x0u);
        call(rt, ctx, 0x0892B4B0u, {decoded, current});
        const s32 value = s16_at(rt, current + 4u);
        put(rt, current + 0x40u, static_cast<u32>(value));
        const s32 magnitude = value > -value ? value : -value;
        if (magnitude >= 0x10) {
            const s32 predicted = value * 2 - s16_at(rt, current + 0x24u);
            const s32 limited = predicted >= 0x1001 ? 0x1000 : (predicted > -0x1000 ? predicted : -0x1000);
            put(rt, current + 0x40u, static_cast<u32>(limited));
        }
        const u32 result = word(rt, current + 0x40u);
        const s32 repeats = s32_at(rt, reader + 0x24u);
        put16(rt, frame.at(0x4u), result);
        if (repeats <= 0) {
            const u32 flags = call(rt, ctx, 0x08894C6Cu, {reader}) - 1u;
            for (const OptionalField_029 &field : optional_fields_029) {
                if ((flags & field.mask) != 0u) call(rt, ctx, field.reader, {reader, frame.at(field.offset)});
            }
            if ((flags & 0x4000u) != 0u) {
                const s32 extra = signed_of(call(rt, ctx, 0x08894C6Cu, {reader}) - 1u);
                s32 index = 0;
                for (; index < extra; ++index) {
                    call(rt, ctx, 0x08BABCF4u, {reader, frame.at(0x16u) + static_cast<u32>(index)});
                }
                if (extra < 10) {
                    do {
                        put8(rt, frame.at(0x16u) + static_cast<u32>(index), 0u);
                        ++index;
                    } while (index != 10);
                }
                put8(rt, frame.at(0x3u), static_cast<u32>(extra));
            }
            put(rt, reader + 0x24u, call(rt, ctx, 0x08894C6Cu, {reader}));
        }
        call(rt, ctx, 0x0892B4B0u, {destination, decoded});
        produced = 1u;
    } else {
        call(rt, ctx, 0x08894E10u, {reader});
    }

    const u32 next_position = word(rt, reader + 8u) + 1u;
    const u32 remaining = word(rt, reader + 0x24u) - 1u;
    const u32 current = word(rt, reader + 0x1Cu);
    put(rt, reader + 0x24u, remaining);
    put(rt, reader + 8u, next_position);
    call(rt, ctx, 0x0892B4B0u, {current + 0x20u, current});
    call(rt, ctx, 0x0892B4B0u, {current, destination});
    const s32 limit = signed_of(__builtin_bswap32(word(rt, header + 0xCu)));
    if (s32_at(rt, reader + 8u) >= limit) call(rt, ctx, 0x08894E10u, {reader});
    give(ctx, produced);
}

} // namespace st_08890E8C
} // namespace gt::game

GT_DECOMP(0x08890E8Cu, gt::game::st_08890E8C::func_08890E8C, gt::ReturnKind::Word);
GT_DECOMP(0x08891140u, gt::game::st_08890E8C::func_08891140, gt::ReturnKind::Word);
GT_DECOMP(0x088917B4u, gt::game::st_08890E8C::func_088917B4, gt::ReturnKind::Word);
GT_DECOMP(0x088921E0u, gt::game::st_08890E8C::func_088921E0, gt::ReturnKind::Word);
GT_DECOMP(0x08892474u, gt::game::st_08890E8C::func_08892474, gt::ReturnKind::Word);
GT_DECOMP(0x08892544u, gt::game::st_08890E8C::func_08892544, gt::ReturnKind::Word);
GT_DECOMP(0x088931A0u, gt::game::st_08890E8C::func_088931A0, gt::ReturnKind::Word);
GT_DECOMP(0x088937E0u, gt::game::st_08890E8C::func_088937E0, gt::ReturnKind::Word);
GT_DECOMP(0x08893E30u, gt::game::st_08890E8C::func_08893E30, gt::ReturnKind::Word);
GT_DECOMP(0x08894B70u, gt::game::st_08890E8C::func_08894B70, gt::ReturnKind::Word);
GT_DECOMP(0x088951FCu, gt::game::st_08890E8C::func_088951FC, gt::ReturnKind::Word);
