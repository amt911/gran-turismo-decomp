// Structured rewrites of functions from 088BF82C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BF82C {

using namespace gt::game::structured;

// Picks the entry of the list built by 0x088C50B8 for `self` (a0): the first whose float at +0x14 exceeds the scale sets the
// selection at owner+0x11, then the entry at (count + selection - 1) mod count is applied to the owner record.
void func_088BF82C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 list = frame.at(0u);
    const u32 owner = word(rt, self + 0x24u);
    call(rt, ctx, 0x088C50B8u, {list, word(rt, self + 0x1Cu), u8_at(rt, owner + 0x10u)});
    const u32 first_field = word(rt, self + 0xCu);
    const u32 second_field = word(rt, self + 0x10u);
    const s32 count = s32_at(rt, list);
    const float scale = float_at(rt, call(rt, ctx, 0x088DF13Cu, {first_field, second_field}));
    put8(rt, owner + 0x11u, static_cast<u32>(count));
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const u32 candidate = call(rt, ctx, 0x088C50C4u, {list, static_cast<u32>(index)});
            if (scale < float_at(rt, candidate + 0x14u)) {
                put8(rt, owner + 0x11u, static_cast<u32>(index));
                break;
            }
        }
    }
    s32 position = signed_of(static_cast<u32>(count) + u8_at(rt, owner + 0x11u) - 1u);
    while (position >= count) position = signed_of(static_cast<u32>(position) - static_cast<u32>(count));
    const u32 entry = call(rt, ctx, 0x088C52A0u, {list, static_cast<u32>(position)});
    const u32 item = call(rt, ctx, 0x088C50C4u, {list, entry});
    const u32 kind = u8_at(rt, item);
    put8(rt, owner + 0x13u, kind);
    if (kind == 0u) {
        const u32 holder = word(rt, self + 4u);
        put_float(rt, owner + 0x1Cu, float_at(rt, holder + 0x1360u));
        give(ctx, holder);
    } else {
        put_float(rt, owner + 0x1Cu, call_float(rt, ctx, 0x088BDEE0u, {self, entry}));
    }
    call(rt, ctx, 0x088BE160u, {self});
}

// For the argument pair (a0, a1) == (1, 0xFFFF): counts a call in the 64-bit counter at 0x08D75F48 and, on the first one, fills
// the record at 0x08D75F5C under the guard byte at 0x08D75F50 and tail-calls 0x08B77B1C with 0x088C3548.
void func_088C35F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (key != 1u) {
            give(ctx, 1u);
            return;
        }
        if (priority != 0xFFFFu) {
            give(ctx, 0xFFFFu);
            return;
        }
        const u32 old_low = word(rt, 0x08D75F48u);
        const u32 old_high = word(rt, 0x08D75F4Cu);
        const u32 low = old_low + 1u;
        put(rt, 0x08CE304Cu, 0x3F0E38E4u);  // a float
        const u32 carry = low < old_low ? 1u : 0u;
        const u32 high = carry + old_high;
        put(rt, 0x08D75F48u, low);
        put(rt, 0x08D75F4Cu, high);
        if (low != key || high != 0u) {
            give(ctx, carry);
            return;
        }
        const u32 guard = 0x08D75F50u;
        const s32 initialised = s8_at(rt, guard);
        if (initialised != 0) {
            give(ctx, static_cast<u32>(initialised));
            return;
        }
        if (call(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
        const u32 record = 0x08D75F5Cu;
        const u32 buffer = 0x08D75F68u;
        put(rt, record + 0x18u, 0x1001u);
        put(rt, record + 0xCu, buffer);
        put(rt, record + 0x10u, 0u);
        put(rt, record + 4u, 0u);
        put(rt, record + 8u, 0u);
        put(rt, record + 0x14u, buffer);
        put(rt, record + 0x1Cu, 0u);
        put(rt, record + 0x20u, 0u);
        put(rt, record + 0x24u, 0u);
        put(rt, record, 0u);
        call(rt, ctx, 0x08B64494u, {guard});
    }
    tail_call(ctx, 0x08B77B1Cu, {0x088C3548u});
}

// Calls virtual +8 of `object` (a0) on a frame query built from (f12, f14, -f13) and the two words at a1; stores the flag byte
// it leaves to a2 and, when clear, writes the two words back to a1. Returns the frame float at +0xC, or 0 when the flag is set.
void func_088C5834(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 pair = argument(ctx, 1);
    const u32 flag_out = argument(ctx, 2);
    const float x = float_argument(ctx, 0);
    const float y = -float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const u32 query = frame.at(0u);
    call(rt, ctx, 0x089545BCu, {query});
    const u32 first = word(rt, pair);
    const u32 second = word(rt, pair + 4u);
    const u32 table = word(rt, object);
    put_float(rt, query, x);
    put(rt, frame.at(0x34u), second);
    put_float(rt, query + 4u, z);
    put_float(rt, query + 8u, y);
    put(rt, frame.at(0x30u), first);
    call_virtual(rt, ctx, object, 8u, {object, query, table});
    const u32 flag = u8_at(rt, frame.at(0x2Cu));
    float height = 0.0f;
    put(rt, flag_out, flag);
    if (flag == 0u) {
        const u32 new_first = word(rt, frame.at(0x30u));
        const u32 new_second = word(rt, frame.at(0x34u));
        height = float_at(rt, frame.at(0xCu));
        put(rt, pair, new_first);
        put(rt, pair + 4u, new_second);
    }
    give_float(ctx, height);
}

// Stores the four values 0x088D6218(source a1, i) as floats in the four 0x84-byte blocks of `object` (a0), feeding the first one
// (when not negative) to 0x088C85E4; then hands values 0 and 1 to 0x088C8AE8, or only value 0 to 0x088C9088, when not negative.
void func_088C93C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 target = 0u;
    float first = 0.0f;
    float second = 0.0f;
    {
        GuestFrame frame(ctx, 0x30u);
        for (u32 index = 0u; index != 4u; ++index) {
            const s32 value = signed_of(call(rt, ctx, 0x088D6218u, {source, index}));
            put_float(rt, object + 0xC4u + index * 0x84u, static_cast<float>(value));
            if (index != 0u) continue;
            const float level = float_at(rt, object + 0xC4u);
            if (0.0f <= level) {
                call(rt, ctx, 0x088C85E4u, {object, object + 0x44u, 1u}, {level});
                call(rt, ctx, 0x088C85E4u, {object, object + 0x84u, 0u}, {float_at(rt, object + 0xC4u)});
            }
        }
        if (signed_of(call(rt, ctx, 0x088D6218u, {source, 0u})) >= 0 &&
            signed_of(call(rt, ctx, 0x088D6218u, {source, 1u})) >= 0) {
            const s32 first_value = signed_of(call(rt, ctx, 0x088D6218u, {source, 0u}));
            const s32 second_value = signed_of(call(rt, ctx, 0x088D6218u, {source, 1u}));
            first = static_cast<float>(first_value);
            second = static_cast<float>(second_value);
            target = 0x088C8AE8u;
        } else if (signed_of(call(rt, ctx, 0x088D6218u, {source, 0u})) >= 0) {
            first = static_cast<float>(signed_of(call(rt, ctx, 0x088D6218u, {source, 0u})));
            target = 0x088C9088u;
        }
    }
    // Calls after the frame is closed, not tail_call: the callees take float arguments.
    if (target == 0x088C8AE8u) {
        call(rt, ctx, target, {object}, {first, second});
    } else if (target != 0u) {
        call(rt, ctx, target, {object}, {first});
    }
}

// Stores a1 at object+4; unless the ready byte at object+8 is set, runs 0x088C93C4(object, a2) under the lock at object+0x1C
// and sets the byte.
void func_088C9544(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 mutex = object + 0x1Cu;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 ready = u8_at(rt, object + 8u);
        put(rt, object + 4u, value);
        if (ready != 0u) {
            give(ctx, ready);
            return;
        }
        call(rt, ctx, guest::heap_lock, {mutex});
        call(rt, ctx, 0x088C93C4u, {object, source});
        give(ctx, 1u);
        put8(rt, object + 8u, 1u);
    }
    tail_call(ctx, guest::heap_unlock, {mutex});
}

// Queries from the point at t0 raised by 200, through virtual +0x18 of the object at self+0x14 (self = a0) when there is one.
// If the flag it leaves is clear, the point's y takes the query height and the pair (a2, a3) is replaced; returns the pair.
void func_088C969C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 first = argument(ctx, 2);
    u32 second = argument(ctx, 3);
    const u32 point = argument(ctx, 4);
    GuestFrame frame(ctx, 0x70u);
    const u32 query = frame.at(0u);
    float y = float_at(rt, point + 4u);
    const float x = float_at(rt, point);
    const float z = float_at(rt, point + 8u);
    y = y + 200.0f;
    call(rt, ctx, 0x089545BCu, {query});
    const u32 target = word(rt, self + 0x14u);
    put8(rt, frame.at(0x2Cu), 1u);
    put_float(rt, query, x);
    put_float(rt, query + 4u, y);
    put_float(rt, query + 8u, z);
    put(rt, frame.at(0x30u), first);
    put(rt, frame.at(0x34u), second);
    if (target != 0u) call_virtual(rt, ctx, target, 0x18u, {target, query});
    const u32 refused = u8_at(rt, frame.at(0x2Cu));
    const float height = float_at(rt, frame.at(0xCu));
    if (refused == 0u) {
        first = word(rt, frame.at(0x30u));
        second = word(rt, frame.at(0x34u));
        put_float(rt, point + 4u, height);
    }
    give_pair(ctx, first, second);
}

// For each of the self+0x28 entries (self = a0): takes two values of the object at self+0x10, applies each to two of the four
// 0x108-stride tables through 0x088CA740, and records them at +0x160 / +0x164 of the entry.
void func_088CAB30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const s32 count = s32_at(rt, self + 0x28u);
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    s32 index = 0;
    u32 offset = 0u;
    do {
        const float first = call_float(rt, ctx, 0x088FDC78u, {word(rt, self + 0x10u), static_cast<u32>(index)});
        const float second = call_float(rt, ctx, 0x088FDB9Cu, {word(rt, self + 0x10u), static_cast<u32>(index)});
        ++index;
        call(rt, ctx, 0x088CA740u, {self, self + 0x60u + offset, 1u}, {first});
        call(rt, ctx, 0x088CA740u, {self, self + 0xA0u + offset, 0u}, {first});
        call(rt, ctx, 0x088CA740u, {self, self + 0xE0u + offset, 1u}, {second});
        call(rt, ctx, 0x088CA740u, {self, self + 0x120u + offset, 0u}, {second});
        put_float(rt, self + offset + 0x160u, first);
        put_float(rt, self + offset + 0x164u, second);
        offset += 0x108u;
    } while (index < s32_at(rt, self + 0x28u));
    give(ctx, 0u);
}

// For each of the self+0x28 entries (self = a0): takes two values of the object at self+0x10 and hands them to 0x088CAC4C
// as channels 0 and 1 of that entry.
void func_088CB1CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const s32 count = s32_at(rt, self + 0x28u);
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    s32 index = 0;
    do {
        const u32 entry = static_cast<u32>(index);
        const float first = call_float(rt, ctx, 0x088FDC78u, {word(rt, self + 0x10u), entry});
        const float second = call_float(rt, ctx, 0x088FDB9Cu, {word(rt, self + 0x10u), entry});
        call(rt, ctx, 0x088CAC4Cu, {self, entry, 0u}, {first});
        call(rt, ctx, 0x088CAC4Cu, {self, entry, 1u}, {second});
        ++index;
    } while (index < s32_at(rt, self + 0x28u));
    give(ctx, 0u);
}

// Normalises the four-float vector at a1 in a local copy (0x08B4A744 gives its squared length), then passes a copy of it
// scaled by 0.3 with the output (a2) to 0x08B4A890.
void func_088CC058(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const u32 output = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 direction = frame.at(0x10u);
    const u32 offset = frame.at(0u);
    for (u32 i = 0u; i < 4u; ++i) put(rt, direction + i * 4u, word(rt, source + i * 4u));
    call(rt, ctx, 0x08B4A8D4u, {direction, direction});
    const float length = std::sqrt(call_float(rt, ctx, 0x08B4A744u, {direction}));
    call(rt, ctx, 0x08B4A6A0u, {direction}, {1.0f / length});
    for (u32 i = 0u; i < 4u; ++i) put(rt, offset + i * 4u, word(rt, direction + i * 4u));
    call(rt, ctx, 0x08B4A6A0u, {offset}, {0.3f});
    call(rt, ctx, 0x08B4A890u, {output, output, offset});
}

// Returns the word at +0x38 of the object held at a0+4, or 0 when there is none (the second result word is 0).
void func_088CE544(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    u32 value = 0u;
    if (object != 0u) value = word(rt, object + 0x38u);
    give_pair(ctx, value, 0u);
}

// Fills two three-float records from the block at (*self)+0x61C (self = a0) with 0x088D390C (f13 = its float argument), then
// returns the magnitude of 0x088D2DE0(block, f12 - second record's middle float).
void func_088CFA9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float target = float_argument(ctx, 0);
    const float other = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 block = word(rt, word(rt, self) + 0x61Cu);
    call(rt, ctx, 0x088D390Cu, {block, frame.at(0u), frame.at(0xCu), 6u}, {other, 0.0f});
    float result = call_float(rt, ctx, 0x088D2DE0u, {block}, {target - float_at(rt, frame.at(0x10u))});
    if (result < 0.0f) result = -result;
    give_float(ctx, result);
}

// For self (a0): looks up an entry with 0x088DA788; when its words +0x14 and +0x18 agree and its float +0 is not below +0xC,
// returns whether 0x088FB144 on it gives a positive value. Returns 0 otherwise.
void func_088CFC48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 key = word(rt, self + 0x10u);
    const u32 entry = call(rt, ctx, 0x088DA788u, {word(rt, self), key});
    u32 result = 0u;
    if (word(rt, entry + 0x14u) == word(rt, entry + 0x18u)) {
        const float limit = float_at(rt, entry + 0xCu);
        const float value = float_at(rt, entry);
        if (!(value < limit)) {
            const u32 found = call(rt, ctx, 0x088FE518u, {word(rt, self + 0xCu)});
            const float scale = float_at(rt, self + 0x138u);
            const float along = float_at(rt, entry);
            const float across = float_at(rt, entry + 4u);
            result = signed_of(call(rt, ctx, 0x088FB144u, {found}, {scale, across, along})) > 0 ? 1u : 0u;
        }
    }
    give(ctx, result);
}

} // namespace st_088BF82C
} // namespace gt::game

GT_DECOMP(0x088BF82Cu, gt::game::st_088BF82C::func_088BF82C, gt::ReturnKind::Word);
GT_DECOMP(0x088C35F0u, gt::game::st_088BF82C::func_088C35F0, gt::ReturnKind::Word);
GT_DECOMP(0x088C5834u, gt::game::st_088BF82C::func_088C5834, gt::ReturnKind::Float);
GT_DECOMP(0x088C93C4u, gt::game::st_088BF82C::func_088C93C4, gt::ReturnKind::Word);
GT_DECOMP(0x088C9544u, gt::game::st_088BF82C::func_088C9544, gt::ReturnKind::Word);
GT_DECOMP(0x088C969Cu, gt::game::st_088BF82C::func_088C969C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088CAB30u, gt::game::st_088BF82C::func_088CAB30, gt::ReturnKind::Word);
GT_DECOMP(0x088CB1CCu, gt::game::st_088BF82C::func_088CB1CC, gt::ReturnKind::Word);
GT_DECOMP(0x088CC058u, gt::game::st_088BF82C::func_088CC058, gt::ReturnKind::Word);
GT_DECOMP(0x088CE544u, gt::game::st_088BF82C::func_088CE544, gt::ReturnKind::Word);
GT_DECOMP(0x088CFA9Cu, gt::game::st_088BF82C::func_088CFA9C, gt::ReturnKind::Float);
GT_DECOMP(0x088CFC48u, gt::game::st_088BF82C::func_088CFC48, gt::ReturnKind::Word);
