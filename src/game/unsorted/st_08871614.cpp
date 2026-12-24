// Structured rewrites of functions from 08871614 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08871614 {

using namespace gt::game::structured;

// Passes three sums of floats of the object at self+0xC, each converted by 0x08B70F28, to 0x08B96B54 on the output (a1) under
// the keys 0x08C9F858, 0x08C9F868 and 0x08C9F878.
void func_08871614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    u32 low = 0u;
    u32 high = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{16u, 0u}, {31u, 4u}});
        const u32 source = word(rt, self + 0xCu);
        const float x = float_at(rt, source + 4u) + float_at(rt, source + 0x1Cu);
        const float y = float_at(rt, source + 0x28u) + float_at(rt, source + 0x40u);
        const float z = float_at(rt, source + 0x4Cu) + float_at(rt, source + 0x64u);
        const GuestResult first = call_full(rt, ctx, 0x08B70F28u, {}, {x});
        call(rt, ctx, 0x08B96B54u, {output, 0x08C9F858u, first.v0, first.v1});
        const GuestResult second = call_full(rt, ctx, 0x08B70F28u, {}, {y});
        call(rt, ctx, 0x08B96B54u, {output, 0x08C9F868u, second.v0, second.v1});
        const GuestResult third = call_full(rt, ctx, 0x08B70F28u, {}, {z});
        low = third.v0;
        high = third.v1;
    }
    tail_call(ctx, 0x08B96B54u, {output, 0x08C9F878u, low, high});
}

// Object method (a0 = self): unless bit 30 of +0x24 is set, copies +0x18/+0x1C/+0x20 to +0xC/+0x10/+0x14 and, for a
// positive count at +0xC, fills each 0x38-byte record at +0x2C with 0x0887B980 and sets the bit. With a positive
// count and no object at +0, builds one (0x08B62344(0x64), 0x088A31B4) and calls its virtual +8 and +0x68. Without
// an object at +4, builds one (0x08B62344(0x44), 0x088982C4, 0x08898664) and tail-calls its virtual +0x14.
void func_0887BB3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 count;
    u32 table = 0u;
    u32 target = 0u;
    u32 last = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 0xCu}});
        if (bit_field(word(rt, self + 0x24u), 30u, 1u) == 0u) {
            const u32 low = word(rt, self + 0x1Cu);
            const u32 high = word(rt, self + 0x20u);
            count = word(rt, self + 0x18u);
            put(rt, self + 0x10u, low);
            put(rt, self + 0x14u, high);
            put(rt, self + 0xCu, count);
            if (signed_of(count) > 0) {
                u32 slot = self + 0x2Cu;
                for (u32 index = 0u; signed_of(index) < signed_of(count); ++index) {
                    call(rt, ctx, 0x0887B980u, {slot, word(rt, self + 0x10u), word(rt, self + 0x14u)});
                    count = word(rt, self + 0xCu);
                    slot += 0x38u;
                }
                put(rt, self + 0x24u, word(rt, self + 0x24u) | 0x40000000u);
            }
        } else {
            count = word(rt, self + 0xCu);
        }
        if (signed_of(count) > 0 && word(rt, self) == 0u) {
            const u32 made = call(rt, ctx, 0x08B62344u, {0x64u});
            call(rt, ctx, 0x088A31B4u, {made, word(rt, self + 0xCu)});
            put(rt, self, made);
            call_virtual(rt, ctx, made, 8u, {made});
            const u32 owner = word(rt, self);
            call_virtual(rt, ctx, owner, 0x68u, {owner, 0u, 0u});
        }
        const u32 pending = word(rt, self + 4u);
        if (pending != 0u) {
            give(ctx, pending);
            return;
        }
        const u32 made = call(rt, ctx, 0x08B62344u, {0x44u});
        call(rt, ctx, 0x088982C4u, {made});
        const u32 owner = word(rt, self);
        put(rt, self + 4u, made);
        call(rt, ctx, 0x08898664u, {made, word(rt, owner + 0x54u)});
        last = word(rt, self + 4u);
        table = word(rt, last);
        target = word(rt, table + 0x14u);
        give(ctx, table);
    }
    tail_call(ctx, target, {last, 0u, 0u, 0u});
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
    call(rt, ctx, 0x08882854u, {first, second});
    put(rt, self, 0x08CC1460u);
    const u32 object = word(rt, self + 0x10u);
    if (object != 0u) {
        const u32 table = word(rt, object);
        call_pointer(rt, ctx, word(rt, table), {object, word(rt, self + 0xCu)});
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
        const u32 half_low = count.v0 >> 1 | count.v1 << 31;
        const u32 half_high = count.v1 >> 1;
        ticks = call_float(rt, ctx, 0x08B6EF68u, {half_low, half_high}) * 2.0f;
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
    const u32 value_D4 = call(rt, ctx, 0x08898230u);
    put(rt, frame.at(4u), value_D0);
    put(rt, frame.at(0u), value_D4);
    const auto field = [&](u32 offset) { return __builtin_bswap32(word(rt, record + offset)); };
    u32 valid = 0u;
    if (field(0u) == 0x52504C59u && call(rt, ctx, 0x0888FC14u, {record, 0u}) != 0u &&
        signed_of(call(rt, ctx, 0x088A364Cu, {record, 0u})) >= signed_of(field(0x10u)) &&
        value_98 == field(0x98u) && value_9C == field(0x9Cu) && value_A8 == field(0xA8u) &&
        value_B8 == field(0xB8u) && value_C0 == field(0xC0u) && value_C4 == field(0xC4u)) {
        const u32 optional = field(0xE4u);
        if ((optional == 0u || value_E4 == optional) && value_C8 == field(0xC8u) && value_D0 == field(0xD0u) &&
            value_D4 == field(0xD4u)) {
            valid = 1u;
        }
    }
    give(ctx, valid);
}

} // namespace st_08871614
} // namespace gt::game

GT_DECOMP(0x08871614u, gt::game::st_08871614::func_08871614, gt::ReturnKind::Word);
GT_DECOMP(0x0887BB3Cu, gt::game::st_08871614::func_0887BB3C, gt::ReturnKind::Word);
GT_DECOMP(0x08882DC0u, gt::game::st_08871614::func_08882DC0, gt::ReturnKind::Word);
GT_DECOMP(0x0888B980u, gt::game::st_08871614::func_0888B980, gt::ReturnKind::Word);
GT_DECOMP(0x0888FC28u, gt::game::st_08871614::func_0888FC28, gt::ReturnKind::Word);
