// Structured rewrites of functions from 08AFB02C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFB02C {

using namespace gt::game::structured;

// Constructor: sets the vtable at self to 0x08CD76F8, runs 0x08AFAC58(self), then sets the vtable to 0x08CBF428.
void func_08AFB02C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD76F8u);
    call(rt, ctx, 0x08AFAC58u, {self});
    put(rt, self, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
}

// Same constructor body as 0x08AFB02C for the object self.
void func_08AFB2A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD76F8u);
    call(rt, ctx, 0x08AFAC58u, {self});
    put(rt, self, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
}

// For each bit pair (outer index done, inner index counter) clears a bit of the byte buffer and asks 0x08AFC230;
// when that returns zero the bit is set again. count is the number of pairs, table is passed through.
void func_08AFC360(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 table = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0u), buffer);
    if (static_cast<s32>(count) <= 0) return;
    u32 bit = 0u;
    u32 done = 0u;
    do {
        const u32 next = done + 1u;
        if (static_cast<s32>(next) < static_cast<s32>(count)) {
            u32 counter = next;
            do {
                const u32 base = word(rt, frame.at(0u));
                const u32 byte_addr = base + (bit >> 3);
                const u32 mask = static_cast<u32>(static_cast<s32>(static_cast<s8>(1u << (bit & 7u))));
                const u32 current = u8_at(rt, byte_addr);
                put8(rt, byte_addr, ~mask & current);
                const u32 kept = call(rt, ctx, 0x08AFC230u, {count, table, done, counter});
                ++counter;
                ++bit;
                if (kept == 0u) {
                    put8(rt, byte_addr, mask | u8_at(rt, byte_addr));
                }
            } while (counter != count);
        }
        done = next;
    } while (done != count);
    give(ctx, 0u);  // the failed `next < count` test of the last round
}

// Scales the ints of the object at [a0] (+0x18 by f13, +0x14 by f12), stores the truncated values at +8 and +4,
// and tail-calls the object's virtual +0x34 with (object, 0, 0, y, x). Does nothing when the object is null.
void func_08AFCF50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self);
    give(ctx, self);  // also what the virtual method finds in v0
    if (object == 0u) return;
    const float scaled_x = static_cast<float>(static_cast<s32>(bits_of(float_at(rt, self + 0x18u)))) * float_argument(ctx, 1);
    const float scaled_y = static_cast<float>(static_cast<s32>(bits_of(float_at(rt, self + 0x14u)))) * float_argument(ctx, 0);
    const u32 table = word(rt, object);
    const s32 x = gt::trunc_word(scaled_x);
    const s32 y = gt::trunc_word(scaled_y);
    put(rt, object + 8u, static_cast<u32>(x));
    put(rt, object + 4u, static_cast<u32>(y));
    call(rt, ctx, word(rt, table + 0x34u), {object, 0u, 0u, static_cast<u32>(y), static_cast<u32>(x)});
}

// (object): walks the chain of 6-byte records starting at the signed halfword index object+0x98 into the table at *(object+0xA0)
// (negative: none), keeping a 16-byte walk state at frame+0x10. A record whose halfword +2 has bit 14 set and is non-negative
// follows its signed halfword +4 index; any other record runs 0x08C47DFC(frame+0x20, object+0x98, state), copies that state
// back, stores the signed halfword object+0x88 into the record's +4 and appends the record index to the ring at object+0x88.
// v0 ends as the asm's last step left it (count, followed word, halfword or object+0xA0).
void func_08B020EC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 object = argument(ctx, 0);
    const u32 records = object + 0x98u;
    const u32 ring = object + 0x88u;
    const s32 index = s16_at(rt, records);
    u32 record = 0u;
    if (index >= 0) record = word(rt, word(rt, object + 0xA0u)) + static_cast<u32>(index) * 6u;
    const u32 table_pointer = word(rt, records + 8u);
    give(ctx, table_pointer);
    const u32 garbage = word(rt, frame.at(0u));
    put(rt, frame.at(0x14u), table_pointer);
    put(rt, frame.at(0x10u), garbage);
    put(rt, frame.at(0x18u), record);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(8u), record);
    put(rt, frame.at(4u), table_pointer);
    put(rt, frame.at(0x1Cu), 0u);
    while (record != 0u) {
        const u32 flags = u16_at(rt, record + 2u);
        if ((flags & 0x4000u) != 0u && s16_at(rt, record + 2u) >= 0) {
            put(rt, frame.at(0x1Cu), record);
            const u32 next = s16_at(rt, record + 4u);
            give(ctx, next);
            if (static_cast<s32>(next) >= 0) {
                const u32 base_pointer = word(rt, frame.at(0x14u));
                const u32 base = word(rt, base_pointer);
                give(ctx, base);
                record = base + next * 6u;
            } else {
                record = 0u;
            }
            put(rt, frame.at(0x18u), record);
            continue;
        }
        call(rt, ctx, 0x08C47DFCu, {frame.at(0x20u), records, frame.at(0x10u)});
        put(rt, frame.at(0x10u), word(rt, frame.at(0x20u)));
        put(rt, frame.at(0x14u), word(rt, frame.at(0x24u)));
        put(rt, frame.at(0x18u), word(rt, frame.at(0x28u)));
        put(rt, frame.at(0x1Cu), word(rt, frame.at(0x2Cu)));
        put16(rt, record + 4u, u16_at(rt, ring));
        const u32 table = word(rt, word(rt, object + 0x90u));
        const u32 ring_value = s16_at(rt, ring);
        const s32 ring_index = static_cast<s16>(static_cast<u32>(signed_of(record - table) >> 1) * 0xAAAAAAABu);
        if (ring_value == 0xFFFFFFFFu) put16(rt, ring + 2u, static_cast<u32>(ring_index));
        const u32 count = word(rt, ring + 4u);
        put16(rt, ring, static_cast<u32>(ring_index));
        give(ctx, count + 1u);
        put(rt, ring + 4u, count + 1u);
        record = word(rt, frame.at(0x18u));
    }
}

// (object, first, origin, second, out1, out2): builds the point at frame+8 from 0x08BAC270(object, origin) and 0x08BAC428, takes the
// dot products of first and second (0x08BBBEC4) and writes to out1/out2 the closest parameter pair on the segment.
void func_08B03448(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 origin = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 out1 = argument(ctx, 4);
    const u32 out2 = argument(ctx, 5);
    GuestFrame frame(ctx, 0x70u);
    const u32 point = frame.at(8u);
    const GuestResult pair = call_full(rt, ctx, 0x08BAC270u, {object, origin});
    put(rt, frame.at(0x20u), pair.v0);
    put(rt, frame.at(0x24u), pair.v1);
    put(rt, frame.at(0u), pair.v0);
    put(rt, frame.at(4u), pair.v1);
    call(rt, ctx, 0x08BAC428u, {point, pair.v0, pair.v1});
    const float first_len = call_float(rt, ctx, 0x08BBBEC4u, {first, first});
    const float second_len = call_float(rt, ctx, 0x08BBBEC4u, {second, second});
    const float first_point = call_float(rt, ctx, 0x08BBBEC4u, {first, point});
    const float second_point = call_float(rt, ctx, 0x08BBBEC4u, {second, point});
    auto clamp01 = [](float value) { return value < 0.0f ? 0.0f : (value < 1.0f ? value : 1.0f); };
    if (first_len == 0.0f) {
        put_float(rt, out1, 0.0f);
        if (second_len == 0.0f) {
            put_float(rt, out2, 0.0f);
            return;
        }
        put_float(rt, out2, clamp01(second_point / second_len));
        return;
    }
    if (second_len == 0.0f) {
        put_float(rt, out1, clamp01(-first_point / first_len));
        put(rt, out2, 0u);
        return;
    }
    const float cross = call_float(rt, ctx, 0x08BBBEC4u, {first, second});
    const float denominator = first_len * second_len - cross * cross;
    if (denominator == 0.0f) {
        put_float(rt, out1, 0.0f);
    } else {
        put_float(rt, out1, clamp01((second_point * cross - second_len * first_point) / denominator));
    }
    const float t = (second_point + psp_mul(cross, float_at(rt, out1))) / second_len;
    put_float(rt, out2, t);
    if (t < 0.0f) {
        const float u = -first_point / first_len;
        put_float(rt, out2, 0.0f);
        put_float(rt, out1, clamp01(u));
    } else if (1.0f < t) {
        const float u = (cross - first_point) / first_len;
        put_float(rt, out2, 1.0f);
        if (u < 0.0f) put_float(rt, out1, 0.0f);
        else if (u < 1.0f) put_float(rt, out1, u);
        else put_float(rt, out1, 1.0f);
    }
}

} // namespace st_08AFB02C
} // namespace gt::game

GT_DECOMP(0x08AFB02Cu, gt::game::st_08AFB02C::func_08AFB02C, gt::ReturnKind::Word);
GT_DECOMP(0x08AFB2A8u, gt::game::st_08AFB02C::func_08AFB2A8, gt::ReturnKind::Word);
GT_DECOMP(0x08AFC360u, gt::game::st_08AFB02C::func_08AFC360, gt::ReturnKind::Word);
GT_DECOMP(0x08AFCF50u, gt::game::st_08AFB02C::func_08AFCF50, gt::ReturnKind::Word);
GT_DECOMP(0x08B020ECu, gt::game::st_08AFB02C::func_08B020EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B03448u, gt::game::st_08AFB02C::func_08B03448, gt::ReturnKind::Word);
