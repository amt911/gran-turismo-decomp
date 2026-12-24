// Structured rewrites of functions from 08876188 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08876188 {

using namespace gt::game::structured;

// Script command (a0 = the object, its word +0 the target; a1 = the script arguments; a2, a3 = two bytes): reads five values
// from the arguments and, when there are any, makes a 0x7C-byte object from them and attaches it to the target.
void func_08876188(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const u32 mode = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), mode);
    const u32 values = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 second = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 third = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 third_item = call(rt, ctx, 0x088755B4u, {object, third});
    const u32 fourth = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 fourth_item = call(rt, ctx, 0x08875584u, {object, fourth});
    const u32 fifth = call(rt, ctx, 0x08AB856Cu, {values});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 target = word(rt, object);
        const u32 made = call(rt, ctx, 0x08B62344u, {0x7Cu});
        call(rt, ctx, 0x0887F4FCu, {made, second, target});
        call(rt, ctx, 0x08875418u, {object, made, third_item, fourth_item, fifth});
        call(rt, ctx, 0x0887EE40u, {made, first, flag, word(rt, frame.at(0x20u))});
        call(rt, ctx, 0x0886ADECu, {made, 1u});
        call(rt, ctx, 0x0886B2E8u, {word(rt, object), made});
    }
    const u32 holder = word(rt, values);
    give(ctx, 0x08D75298u);  // the shared empty text
    if (holder - 0xCu != 0x08D75298u) {
        if (call(rt, ctx, 0x08B60804u, {holder - 0x4u, 0xFFFFFFFFu}) <= 0) {
            call(rt, ctx, 0x08B93554u, {holder - 0xCu, frame.at(0x0u)});
        }
    }
}

// Destructor of the object at self (a0): first calls 0x08882854(word(self+0xC), word(self+8)), then, when the object
// at self+0x10 is set, calls its vtable slot 0 with (object, word(self+0xC)); clears self+0xC and self+0x10 and stores
// the base vtable 0x08CBF428 at self. Leaves v0 = 0x08CBF428.
void func_08882DC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {31u, 8u}});
    const u32 first = word(rt, self + 0xCu);
    const u32 second = word(rt, self + 8u);
    put(rt, self, 0x08CC1460u);
    give(ctx, 0x08CC1460u);
    call(rt, ctx, 0x08882854u, {first, second});
    const u32 object = word(rt, self + 0x10u);
    if (object != 0u) {
        call_virtual(rt, ctx, object, 0u, {object, word(rt, self + 0xCu)});
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
    }
    put(rt, self, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
}

// Builds a 0x13 record in the frame with a 64-bit tick count (low, high) and the millisecond duration (milliseconds /
// 1000.0f), passes it to 0x088D9C70(self+4, low, high, milliseconds, extra), converts the ticks to seconds through
// 0x08B6EF68 (halving first when 0x08B6EE4C says they are not positive) and posts it to 0x088936A4(word(self+0x18)).
void func_0888B980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 low = argument(ctx, 1);
    const u32 high = argument(ctx, 2);
    const s32 milliseconds = signed_of(argument(ctx, 3));
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    const Saved saved(rt, ctx, frame, {{16u, 0xA0u}, {17u, 0xA4u}, {18u, 0xA8u}, {31u, 0xACu}});
    const float length = static_cast<float>(milliseconds) / 1000.0f;
    const u32 source = word(rt, self + 4u);
    put(rt, frame.at(0x10u), extra);
    put(rt, frame.at(0xCu), high);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0u), 0x13u);
    put_float(rt, frame.at(0x14u), length);
    const GuestResult count = call_full(rt, ctx, 0x088D9C70u, {source, low, high, static_cast<u32>(milliseconds), extra});
    float ticks;
    if (static_cast<s32>(call(rt, ctx, 0x08B6EE4Cu, {count.v0, count.v1, 0u, 0u})) > 0) {
        ticks = call_float(rt, ctx, 0x08B6EF68u, {count.v0, count.v1});
    } else {
        // Unsigned 64-bit to float: convert half (keeping the low bit for rounding) and double it.
        const u32 shifted = count.v0 >> 1 | count.v1 << 31;
        const u32 half_high = count.v1 >> 1;
        const u32 low_bit = count.v0 & 1u;
        const float half = call_float(rt, ctx, 0x08B6EF68u, {low_bit | shifted, half_high, shifted, half_high, low_bit, 0u});
        ticks = half + half;
    }
    const float seconds = ticks / 1000.0f;
    const u32 sink = word(rt, self + 0x18u);
    put_float(rt, frame.at(0x18u), seconds);
    call(rt, ctx, 0x088936A4u, {sink, frame.at(0u)});
}

// Validates a replay header (a0 = record, or 0; big-endian words, magic "RPLY"): 1 when its stored values match the
// ones the game computes now, 0 otherwise or for a null record.
void func_0888FC28(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                      {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 stored_key = word(rt, record + 0xD8u);
    const u32 value_98 = call(rt, ctx, 0x088D4800u);
    const u32 value_9C = call(rt, ctx, 0x0888F390u);
    const u32 value_A8 = call(rt, ctx, 0x08894020u);
    const u32 value_B8 = call(rt, ctx, 0x088A1978u);
    const u32 value_C0 = call(rt, ctx, 0x088A6C78u);
    const u32 value_C4 = call(rt, ctx, 0x088A1954u);
    const u32 value_E4 = call(rt, ctx, 0x088D06A4u);
    const u32 value_C8 = call(rt, ctx, 0x08898874u, {__builtin_bswap32(stored_key)});
    const u32 value_D0 = call(rt, ctx, 0x088975C8u);
    put(rt, frame.at(4u), value_D0);
    const u32 value_D4 = call(rt, ctx, 0x08898230u);
    put(rt, frame.at(0u), value_D4);
    const auto field = [&](u32 offset) { return __builtin_bswap32(word(rt, record + offset)); };
    u32 valid = 0u;
    if (field(0u) == 0x52504C59u && call(rt, ctx, 0x0888FC14u, {record, 0u}) != 0u &&
        signed_of(call(rt, ctx, 0x088A364Cu, {argument(ctx, 0), 0u})) >= signed_of(field(0x10u)) &&
        value_98 == field(0x98u) && value_9C == field(0x9Cu) && value_A8 == field(0xA8u) &&
        value_B8 == field(0xB8u) && value_C0 == field(0xC0u) && value_C4 == field(0xC4u)) {
        const u32 optional = field(0xE4u);
        if ((optional == 0u || value_E4 == optional) && value_C8 == field(0xC8u) && word(rt, frame.at(4u)) == field(0xD0u) &&
            word(rt, frame.at(0u)) == field(0xD4u)) {
            valid = 1u;
        }
    }
    give(ctx, valid);
}

// Per-frame pass over the list self[0x58][0x10] (a0 = self, a1 = flag byte): virtual 0xA8 of self[0xB04] fills four 0x10-byte entries;
// when some entry's first float is above 0, links a stack record into self[0xB88][0x68] and draws each element whose entry is lit.
void func_0889B810(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0xA0u);
    const u32 holder = word(rt, self + 0x58u);
    put(rt, frame.at(0x50u), flag);
    give(ctx, holder);
    if (holder == 0u) return;
    const u32 list = word(rt, holder + 0x10u);
    if (list == 0u) return;
    const u32 objects = word(rt, self + 0xB88u);
    give(ctx, objects);
    if (objects == 0u) return;
    const u32 entries = frame.at(0xCu);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 entry = entries + index * 0x10u;
        put(rt, entry, 0u);
        put_float(rt, entry + 4u, 1.0f);
        put(rt, entry + 8u, 0u);
        put8(rt, entry + 0xCu, 0u);
    }
    u32 lit = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 object = word(rt, self + 0xB04u);
        call_virtual(rt, ctx, object, 0xA8u, {object, entries + index * 0x10u, index});
        if (0.0f < float_at(rt, entries + index * 0x10u)) lit = 1u;
    }
    if (lit == 0u) return;
    const u32 owner = word(rt, word(rt, self + 0xB88u) + 0x68u);
    const u32 record = frame.at(0u);
    put(rt, record, 0x08CC2260u);
    put(rt, record + 4u, owner);
    put(rt, record + 8u, 0u);
    put(rt, owner + 4u, record);
    s32 count = s32_at(rt, list + 0x38u);
    // The flag is read back from the frame: the calls above can write over it.
    const u32 flag_slot = count > 0 ? self + word(rt, frame.at(0x50u)) * 4u : self;
    u32 offset = 0u;
    for (s32 index = 0; index < count; ++index, offset += 0x18u) {
        const u32 entry = entries + (static_cast<u32>(index) & 3u) * 0x10u;
        const float height = float_at(rt, entry);
        if (height <= 0.0f) continue;
        const u32 element = word(rt, list + 0x3Cu) + offset;
        call(rt, ctx, 0x08B569A0u);
        call_float(rt, ctx, 0x08B56364u, {}, {float_at(rt, element), float_at(rt, element + 4u), float_at(rt, element + 8u)});
        const float raw = call_float(rt, ctx, 0x08B66D54u, {}, {float_at(rt, element + 0x10u)});
        const float angle = psp_mul(raw, 180.0f) / float_of(0x40490FDBu) - 90.0f;
        const float other = call_float(rt, ctx, 0x08B66FBCu, {}, {float_at(rt, element + 0xCu), float_at(rt, element + 0x14u)});
        call_float(rt, ctx, 0x08B5606Cu, {}, {psp_mul(other, 180.0f) / float_of(0x40490FDBu)});
        float scale;
        if (word(rt, frame.at(0x50u)) == 0u) {
            call_float(rt, ctx, 0x08B56128u, {}, {angle});
            call_float(rt, ctx, 0x08B55FB0u, {}, {float_at(rt, entry + 8u)});
            scale = float_at(rt, 0x08CE2FE0u + 8u);
        } else {
            scale = float_at(rt, 0x08CE2FE0u + 0xCu);
        }
        const float size = psp_mul(scale, float_at(rt, entry + 4u));
        call_float(rt, ctx, 0x08B562E0u, {}, {size, size, size});
        put_float(rt, record + 8u, height);
        put_float(rt, owner + 0x1Cu, height);
        call(rt, ctx, 0x08B54FB8u, {0x6Du});
        call(rt, ctx, 0x08AFA170u, {word(rt, self + 0xB88u), word(rt, flag_slot + 0xB8Cu), 0u, 0u});
        call(rt, ctx, 0x08B58874u, {0x6Du});
        call(rt, ctx, 0x08B56940u);
        count = s32_at(rt, list + 0x38u);
    }
    put(rt, owner + 4u, 0u);
    put(rt, record, 0x08CC2260u);
    give(ctx, 0x08CC2260u);
    call(rt, ctx, 0x08AF86DCu, {record});
}

} // namespace st_08876188
} // namespace gt::game

GT_DECOMP(0x08876188u, gt::game::st_08876188::func_08876188, gt::ReturnKind::Word);
GT_DECOMP(0x08882DC0u, gt::game::st_08876188::func_08882DC0, gt::ReturnKind::Word);
GT_DECOMP(0x0888B980u, gt::game::st_08876188::func_0888B980, gt::ReturnKind::Word);
GT_DECOMP(0x0888FC28u, gt::game::st_08876188::func_0888FC28, gt::ReturnKind::Word);
GT_DECOMP(0x0889B810u, gt::game::st_08876188::func_0889B810, gt::ReturnKind::Word);
