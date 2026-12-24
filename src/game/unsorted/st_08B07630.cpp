// Structured rewrites of functions from 08B07630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B07630 {

using namespace gt::game::structured;

// Fills `out` from `source`: the triple, three sub-objects at out+0xC/+0x18/+0x24, the float source+0x34 at +0x60, the score
// from 0x08B060E8 (f12, f13) at +0x64 and packed fields at +0x6C, then 0x08B06978. Returns 1 if source+0x28 is zero; otherwise
// builds two more such records at out+0x70 and out+0xE0 from the triples of 0x08B0562C and returns 3.
void func_08B07630(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    const u32 field_a = argument(ctx, 4);
    const u32 field_b = argument(ctx, 5);
    const u32 field_c = argument(ctx, 6);
    const u32 field_d = argument(ctx, 7);
    const float f12 = float_argument(ctx, 0);
    const float f13 = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x100u);
    // The arguments the original spills in its frame before the first calls.
    put(rt, frame.at(0x94u), source + 0x0Cu);
    put(rt, frame.at(0x98u), arg1);
    put(rt, frame.at(0x9Cu), field_a);
    put(rt, frame.at(0xA0u), field_b);
    put(rt, frame.at(0xA4u), field_c);
    put(rt, frame.at(0xA8u), field_d);
    const u32 x = word(rt, source), y = word(rt, source + 4u), z = word(rt, source + 8u);
    put(rt, out, x);
    put(rt, out + 4u, y);
    put(rt, out + 8u, z);
    // The copies of the sub-objects, from the three words at `triple` into `base`.
    const auto build_parts = [&](u32 base, u32 triple, u32 packed_frame) {
        call(rt, ctx, 0x08BAE364u, {base + 0x18u, call(rt, ctx, 0x08C46D64u, {triple})});
        const u64 mid = call_wide(rt, ctx, 0x08BAE264u, {source + 0x18u, triple});
        put(rt, frame.at(packed_frame + 4u), static_cast<u32>(mid >> 32));
        put(rt, frame.at(packed_frame), static_cast<u32>(mid));
        const u32 pointer = call(rt, ctx, 0x08C4ACC8u, {frame.at(packed_frame)});
        call(rt, ctx, 0x08BAE2B0u, {frame.at(0x60u), word(rt, pointer), word(rt, pointer + 4u)});
        call(rt, ctx, 0x08BAE364u, {base + 0x24u, frame.at(0x60u)});
    };
    const u64 first = call_wide(rt, ctx, 0x08BAE264u, {source + 0xCu, source, z, other});
    const u32 first_low = static_cast<u32>(first), first_high = static_cast<u32>(first >> 32);
    call(rt, ctx, 0x08BAE2B0u, {out + 0x0Cu, first_low, first_high, first_low, first_high});
    build_parts(out, source, 0x38u);
    const float initial = float_at(rt, source + 0x34u);
    put(rt, out + 0x68u, 0u);
    put_float(rt, out + 0x60u, initial);
    const float scored = call_float(rt, ctx, 0x08B060E8u, {out, source, other, field_a}, {f12, f13});
    put_float(rt, out + 0x64u, scored);
    u32 bits = word(rt, out + 0x6Cu);
    bits = with_bit_field(bits, 0xFFFu, 0u, 12u);
    bits = with_bit_field(bits, field_b, 12u, 10u);
    bits = with_bit_field(bits, field_c, 22u, 10u);
    put(rt, out + 0x6Cu, bits);
    call(rt, ctx, 0x08B06978u, {out, other, field_a, arg1});
    const float scale = float_at(rt, source + 0x28u);
    if (scale == 0.0f) {
        give(ctx, 1u);
        return;
    }
    const u32 triple_a = frame.at(0x48u), triple_b = frame.at(0x54u);
    call(rt, ctx, 0x08B0562Cu, {source, triple_a, triple_b});
    const auto finish = [&](u32 base, u32 top_offset) {
        const float top = float_at(rt, source + top_offset);
        put_float(rt, base + 0x68u, scale);
        put_float(rt, base + 0x60u, top);
        const float first_height = call_float(rt, ctx, 0x08BBBEC4u, {base, other + 0x38u});
        const float second_height = call_float(rt, ctx, 0x08BBBEC4u, {base + 0x0Cu, other + 0x50u});
        const float third_height = call_float(rt, ctx, 0x08BBBEC4u, {base + 0x18u, field_a + 0x38u});
        const float fourth_height = call_float(rt, ctx, 0x08BBBEC4u, {base + 0x24u, field_a + 0x50u});
        u32 fields = word(rt, base + 0x6Cu);
        fields = with_bit_field(fields, field_d, 0u, 12u);
        fields = with_bit_field(fields, field_b, 12u, 10u);
        fields = with_bit_field(fields, field_c, 22u, 10u);
        put_float(rt, base + 0x64u, (first_height + second_height) + (third_height + fourth_height));
        put(rt, base + 0x6Cu, fields);
        call(rt, ctx, 0x08B06978u, {base, other, field_a, arg1});
    };
    const auto copy_triple = [&](u32 base, u32 triple) {
        const u32 low = word(rt, triple), high = word(rt, triple + 8u), middle = word(rt, triple + 4u);
        put(rt, base, low);
        put(rt, base + 8u, high);
        put(rt, base + 4u, middle);
        return call_wide(rt, ctx, 0x08BAE264u, {source + 0xCu, triple, high});
    };
    const u32 second = out + 0x70u;
    const u64 second_copy = copy_triple(second, triple_a);
    const u32 second_low = static_cast<u32>(second_copy), second_high = static_cast<u32>(second_copy >> 32);
    call(rt, ctx, 0x08BAE2B0u, {second + 0x0Cu, second_low, second_high, second_low, second_high});
    build_parts(second, triple_a, 0x28u);
    finish(second, 0x38u);
    const u32 third = out + 0xE0u;
    const u64 third_copy = copy_triple(third, triple_b);
    call(rt, ctx, 0x08BAE2B0u,
         {third + 0x0Cu, static_cast<u32>(third_copy), static_cast<u32>(third_copy >> 32)});
    build_parts(third, triple_b, 0x18u);
    finish(third, 0x3Cu);
    give(ctx, 3u);
}

// Calls 0x08B31AB4 with 0x08D69170 and stores whether it answered non-zero as the byte at self (a0)+0x11D; v0 is 0 or 1.
void func_08B09360(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08B31AB4u, {0x08D69170u});
    const u32 found = result != 0u ? 1u : 0u;
    put8(rt, self + 0x11Du, found);
    give(ctx, found);
}

// Under the heap lock on 0x08D473C0, reads the record at [a0]->0xD4: when byte +0x29 is set, asks 0x08B09530(record) and
// 0x08B09530(a1); if both answer the same, clears byte +0x28, unlocks and answers 1, else unlocks and answers 0. When byte
// +0x29 is clear, runs 0x08B09298(record, a1), sets +0x29 = 1, clears +0x28, unlocks and answers 1.
void func_08B09C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {0x08D473C0u});
    const u32 record = word(rt, self) + 0xD4u;
    if (u8_at(rt, record + 0x29u) != 0u) {
        const u32 first = call(rt, ctx, 0x08B09530u, {record});
        const u32 second = call(rt, ctx, 0x08B09530u, {key});
        if (first == second) {
            call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
            put8(rt, record + 0x28u, 0u);
            give(ctx, 1u);
        } else {
            call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
            give(ctx, 0u);
        }
        return;
    }
    call(rt, ctx, 0x08B09298u, {record, key});
    put8(rt, record + 0x29u, 1u);
    call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
    put8(rt, record + 0x28u, 0u);
    give(ctx, 1u);
}

// (record, callback): with a callback, calls it with each byte-swapped word at the start of the 0x10-byte entries from record+0x24;
// the count is the byte-swapped word at record+0xC. v0 is the raw count word unless a callback changes it.
void func_08B0B7DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 callback = argument(ctx, 1);
    if (callback == 0u) return;
    const u32 raw = word(rt, self + 0xCu);
    const s32 count = signed_of(__builtin_bswap32(raw));
    give(ctx, raw);
    if (count <= 0) return;
    u32 entry = self + 0x24u;
    s32 index = 0;
    do {
        const u32 value = __builtin_bswap32(word(rt, entry));
        ++index;
        entry += 0x10u;
        call(rt, ctx, callback, {value});
    } while (index != count);
}

// Calls virtual +0xA0 of self, passes the result to 0x08B17A98, then calls virtual +0xC0 when record+0x7C is 0xA else
// virtual +0xC4 (with that result as a1 and a2), stores its answer at record+0xA8 and tail-calls 0x08B17AA8 on the 0x08B17A98 result.
void func_08B16824(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    u32 second;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 handle = call_virtual(rt, ctx, self, 0xA0u, {self});
        second = call(rt, ctx, 0x08B17A98u, {handle});
        const u32 kind = word(rt, record + 0x7Cu);
        u32 answer;
        if (kind == 0xAu) {
            answer = call_virtual(rt, ctx, self, 0xC0u, {self, second, second});
        } else {
            answer = call_virtual(rt, ctx, self, 0xC4u, {self, second, second});
        }
        put(rt, record + 0xA8u, answer);
    }
    tail_call(ctx, 0x08B17AA8u, {second});
}

// Calls virtual +0xA0 of self, passes the result to 0x08B17A98, then calls virtual +0xB8 when record+0x7C is 8 else
// virtual +0xBC (with that result as a1 and a2), stores its answer at record+0xA8 and tail-calls 0x08B17AA8 on the 0x08B17A98 result.
void func_08B16B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    u32 second;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 handle = call_virtual(rt, ctx, self, 0xA0u, {self});
        second = call(rt, ctx, 0x08B17A98u, {handle});
        const u32 kind = word(rt, record + 0x7Cu);
        u32 answer;
        if (kind == 8u) {
            answer = call_virtual(rt, ctx, self, 0xB8u, {self, second, second});
        } else {
            answer = call_virtual(rt, ctx, self, 0xBCu, {self, second, second});
        }
        put(rt, record + 0xA8u, answer);
    }
    tail_call(ctx, 0x08B17AA8u, {second});
}

} // namespace st_08B07630
} // namespace gt::game

GT_DECOMP(0x08B07630u, gt::game::st_08B07630::func_08B07630, gt::ReturnKind::Word);
GT_DECOMP(0x08B09360u, gt::game::st_08B07630::func_08B09360, gt::ReturnKind::Word);
GT_DECOMP(0x08B09C78u, gt::game::st_08B07630::func_08B09C78, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B7DCu, gt::game::st_08B07630::func_08B0B7DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B16824u, gt::game::st_08B07630::func_08B16824, gt::ReturnKind::Word);
GT_DECOMP(0x08B16B1Cu, gt::game::st_08B07630::func_08B16B1C, gt::ReturnKind::Word);
