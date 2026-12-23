// Structured rewrites of functions from 08B03F10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B03F10 {

using namespace gt::game::structured;

// (self, f12): walks the chain of 6-byte records starting at the signed halfword index self+0x98 into the table *(self+0xA0)
// (negative: none); each record whose halfword +2 is non-negative with bit 14 clear goes to 0x08B07F6C(self+0xC8, self, record,
// f12); the next record is the signed halfword +4 index (negative ends the walk).
void func_08B03F10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 list = word(rt, self + 0xA0u);
    const s32 first_index = s16_at(rt, self + 0x98u);
    u32 record = 0u;
    if (first_index >= 0) record = word(rt, list) + static_cast<u32>(first_index) * 6u;
    const u32 stale = word(rt, frame.at(0u));
    give(ctx, stale);
    put(rt, frame.at(0x10u), stale);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(8u), record);
    put(rt, frame.at(4u), list);
    put(rt, frame.at(0x14u), list);
    put(rt, frame.at(0x18u), record);
    put(rt, frame.at(0x1Cu), 0u);
    while (record != 0u) {
        const s32 flags = s16_at(rt, record + 2u);
        if (flags >= 0 && bit_field(static_cast<u32>(flags), 14u, 1u) == 0u) {
            give(ctx, static_cast<u32>(flags));
            call(rt, ctx, 0x08B07F6Cu, {self + 0xC8u, self, record}, {value});
        }
        const s32 next_index = s16_at(rt, record + 4u);
        give(ctx, static_cast<u32>(next_index));
        if (next_index < 0) break;
        const u32 table = word(rt, list);
        give(ctx, table);
        record = table + static_cast<u32>(next_index) * 6u;
    }
}

// (owner, object, extra): walks the 8-byte-record list at owner+0x44 starting from the signed halfword slot object+0xEC
// (negative: none); a record whose halfword +2 is non-negative goes to 0x08B047D0(owner, object, that, record, extra), any
// other to 0x08B046C0(owner, object, record, extra, extra); the next record is the signed halfword link +6.
void func_08B04A40(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const s32 first = s16_at(rt, object + 0xECu);
    if (first < 0) return;
    const u32 links = owner + 0x44u;
    u32 record = word(rt, links) + static_cast<u32>(first) * 8u;
    give(ctx, record);
    const u32 garbage = word(rt, frame.at(0x10u));
    put(rt, frame.at(0x30u), garbage);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x18u), record);
    put(rt, frame.at(0x14u), links);
    put(rt, frame.at(0x20u), garbage);
    put(rt, frame.at(0x24u), links);
    put(rt, frame.at(0x28u), record);
    put(rt, frame.at(0x2Cu), 0u);
    put(rt, frame.at(0x0u), garbage);
    put(rt, frame.at(0x4u), links);
    put(rt, frame.at(0x8u), record);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x34u), links);
    put(rt, frame.at(0x38u), record);
    put(rt, frame.at(0x3Cu), 0u);
    while (record != 0u) {
        const s32 link = s16_at(rt, record + 2u);
        give(ctx, static_cast<u32>(link));
        if (link >= 0) {
            call(rt, ctx, 0x08B047D0u, {owner, object, static_cast<u32>(link), record, extra});
        } else {
            call(rt, ctx, 0x08B046C0u, {owner, object, record, extra, extra});
        }
        const s32 next_index = s16_at(rt, record + 6u);
        give(ctx, static_cast<u32>(next_index));
        if (next_index < 0) break;
        const u32 table = word(rt, links);
        give(ctx, table);
        record = table + static_cast<u32>(next_index) * 8u;
    }
}

// Finishes the transform `self`: converts the float at word(source+0xD8)+0x60 with 0x08C45E40 into the record at self+0x30,
// packs source+0x5C with 0x08C4AC84 into self+0xC, sums the two heights from 0x08BBBEC4, stores 1/total into both through
// 0x08C4ACD0, scales self+0x64 by it and calls 0x08B057F0 on the array entry (word(self+0x6C) >> 12) & 0x3FF.
void func_08B062BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 array = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const GuestResult converted =
        call_full(rt, ctx, 0x08C45E40u, {self}, {float_at(rt, word(rt, source + 0xD8u) + 0x60u)});
    const u32 converted_low = converted.v0, converted_high = converted.v1;
    put(rt, frame.at(0xCu), converted_low);
    put(rt, frame.at(0x10u), converted_high);
    put(rt, frame.at(0x20u), converted_low);
    put(rt, frame.at(0x24u), converted_high);
    call(rt, ctx, 0x08C46718u, {self + 0x30u, frame.at(0xCu), converted_high});
    const u64 packed = call_wide(rt, ctx, 0x08C4AC84u, {self + 0xCu, source + 0x5Cu});
    const u32 packed_low = static_cast<u32>(packed), packed_high = static_cast<u32>(packed >> 32);
    put(rt, frame.at(0x20u), packed_low);
    put(rt, frame.at(0x24u), packed_high);
    put(rt, frame.at(4u), packed_low);
    put(rt, frame.at(8u), packed_high);
    call(rt, ctx, 0x08C4B5C8u, {self + 0x3Cu, packed_low, packed_high});
    float total = call_float(rt, ctx, 0x08BBBEC4u, {self + 0x30u, self});
    total = total + call_float(rt, ctx, 0x08BBBEC4u, {self + 0x3Cu, self + 0xCu});
    const float scale = 1.0f / total;
    put_float(rt, frame.at(0u), scale);
    call(rt, ctx, 0x08C4ACD0u, {self + 0x30u, frame.at(0u)});
    put_float(rt, frame.at(0u), scale);
    call(rt, ctx, 0x08C4ACD0u, {self + 0x3Cu, frame.at(0u)});
    const float scaled = psp_mul(scale, float_at(rt, self + 0x64u));
    const u32 index = bit_field(word(rt, self + 0x6Cu), 12u, 10u);
    put_float(rt, self + 0x64u, scaled);
    call(rt, ctx, 0x08B057F0u, {array + index * 24u, self}, {float_at(rt, self + 0x60u)});
}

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

// Takes the flag at [object]->0x1A8 when it is clear (sets it to 1), stores the low byte of `value` at [object]+0, then clears
// the flag again when it is 1. The ll/sc pairs are plain loads and stores.
void func_08B09040(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1) & 0xFFu;
    const u32 flag = word(rt, object) + 0x1A8u;
    const u32 locked = word(rt, flag);
    give(ctx, 1u);
    if (locked != 0u) return;
    put(rt, flag, 1u);
    put(rt, word(rt, object), value);
    const u32 flag_again = word(rt, object) + 0x1A8u;
    if (word(rt, flag_again) != 1u) return;  // v0 stays 1, the result of the comparison
    put(rt, flag_again, 0u);
    give(ctx, 1u);  // the successful sc
}

} // namespace st_08B03F10
} // namespace gt::game

GT_DECOMP(0x08B03F10u, gt::game::st_08B03F10::func_08B03F10, gt::ReturnKind::Word);
GT_DECOMP(0x08B04A40u, gt::game::st_08B03F10::func_08B04A40, gt::ReturnKind::Word);
GT_DECOMP(0x08B062BCu, gt::game::st_08B03F10::func_08B062BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B07630u, gt::game::st_08B03F10::func_08B07630, gt::ReturnKind::Word);
GT_DECOMP(0x08B09040u, gt::game::st_08B03F10::func_08B09040, gt::ReturnKind::Word);
