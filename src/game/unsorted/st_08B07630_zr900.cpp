// Structured rewrites of functions from 08B07630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B07630_zr900 {

using namespace gt::game::structured;

// Fills the 0x70-byte record `out` from `source` (argument 2); `other`, `field_a` and `arg1` feed the scoring and t1-t3 are
// packed bit fields. Returns 1 if source+0x28 is zero; otherwise also builds the records at out+0x70 and out+0xE0, returns 3.
void func_08B07630(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    const u32 field_a = argument(ctx, 4);
    const u32 field_b = argument(ctx, 5);
    const u32 field_c = argument(ctx, 6);
    const u32 field_d = argument(ctx, 7);
    const float weight_a = float_argument(ctx, 0);
    const float weight_b = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x100u);
    // The original reads these back from its frame after the calls, so a callee that writes there is seen.
    const auto slot = [&](u32 offset) { return word(rt, frame.at(offset)); };
    const u32 x = word(rt, source), y = word(rt, source + 4u), z = word(rt, source + 8u);
    put(rt, frame.at(0x94u), source + 0x0Cu);
    put(rt, out, x);
    put(rt, frame.at(0x98u), arg1);
    put(rt, out + 4u, y);
    put(rt, frame.at(0x9Cu), field_a);
    put(rt, out + 8u, z);
    put(rt, frame.at(0xA0u), field_b);
    put(rt, frame.at(0xA4u), field_c);
    put(rt, frame.at(0xA8u), field_d);

    // Converts a 64-bit value and keeps the copies the original leaves in its frame.
    const auto keep_pair = [&](u32 slot, u64 value) {
        const u32 low = static_cast<u32>(value), high = static_cast<u32>(value >> 32);
        put(rt, frame.at(slot + 4u), high);
        put(rt, frame.at(0x74u), high);
        put(rt, frame.at(slot), low);
        put(rt, frame.at(0x70u), low);
    };
    // Fills base+0x24 from the pair that 0x08C4ACC8 points at.
    const auto build_last = [&](u32 target, u32 pointer_slot, u32 pointer) {
        put(rt, frame.at(pointer_slot), pointer);
        const u32 high = word(rt, pointer + 4u);
        const u32 low = word(rt, pointer);
        call(rt, ctx, 0x08BAE2B0u, {frame.at(0x60u), low, high});
        call(rt, ctx, 0x08BAE364u, {target != 0u ? target : slot(0xB0u), frame.at(0x60u)});
    };
    // Four heights, the packed fields and the score of one of the two extra records.
    const auto finish = [&](u32 record, u32 top_offset, float scale, const auto &parts) {
        const float top = float_at(rt, source + top_offset);
        put_float(rt, record + 0x68u, scale);
        put_float(rt, record + 0x60u, top);
        const float first_height = call_float(rt, ctx, 0x08BBBEC4u, {record, slot(0x8Cu)});
        const float second_height = call_float(rt, ctx, 0x08BBBEC4u, {record + 0x0Cu, slot(0x88u)});
        const u32 third_part = parts(0u);
        const u32 third_argument = slot(0x84u);
        const float third_height = call_float(rt, ctx, 0x08BBBEC4u, {third_part, third_argument});
        const u32 fourth_part = parts(1u);
        const u32 fourth_argument = slot(0x80u);
        const float fourth_height = call_float(rt, ctx, 0x08BBBEC4u, {fourth_part, fourth_argument});
        u32 fields = word(rt, record + 0x6Cu);
        fields = with_bit_field(fields, slot(0xA8u), 0u, 12u);
        fields = with_bit_field(fields, slot(0xA0u), 12u, 10u);
        fields = with_bit_field(fields, slot(0xA4u), 22u, 10u);
        put_float(rt, record + 0x64u, (first_height + second_height) + (third_height + fourth_height));
        put(rt, record + 0x6Cu, fields);
        call(rt, ctx, 0x08B06978u, {record, other, slot(0x9Cu), slot(0x98u)});
    };

    const u64 first = call_wide(rt, ctx, 0x08BAE264u, {slot(0x94u), source, z, other});
    const u32 first_low = static_cast<u32>(first), first_high = static_cast<u32>(first >> 32);
    put(rt, frame.at(0x74u), first_high);
    put(rt, frame.at(0x44u), first_high);
    put(rt, frame.at(0x40u), first_low);
    put(rt, frame.at(0x90u), source + 0x18u);
    put(rt, frame.at(0x70u), first_low);
    call(rt, ctx, 0x08BAE2B0u, {out + 0x0Cu, first_low, first_high, first_low, first_high});
    const u32 helper = call(rt, ctx, 0x08C46D64u, {source});
    put(rt, frame.at(0x14u), helper);
    call(rt, ctx, 0x08BAE364u, {out + 0x18u, helper});
    keep_pair(0x38u, call_wide(rt, ctx, 0x08BAE264u, {slot(0x90u), source}));
    build_last(out + 0x24u, 0x10u, call(rt, ctx, 0x08C4ACC8u, {frame.at(0x38u)}));

    const float initial = float_at(rt, source + 0x34u);
    put(rt, out + 0x68u, 0u);
    put_float(rt, out + 0x60u, initial);
    const float scored = call_float(rt, ctx, 0x08B060E8u, {out, source, other, slot(0x9Cu)}, {weight_a, weight_b});
    put_float(rt, out + 0x64u, scored);
    u32 bits = word(rt, out + 0x6Cu);
    bits = with_bit_field(bits, 0xFFFu, 0u, 12u);
    bits = with_bit_field(bits, slot(0xA0u), 12u, 10u);
    bits = with_bit_field(bits, slot(0xA4u), 22u, 10u);
    put(rt, out + 0x6Cu, bits);
    call(rt, ctx, 0x08B06978u, {out, other, slot(0x9Cu), slot(0x98u)});
    const float scale = float_at(rt, source + 0x28u);
    if (scale == 0.0f) {
        give(ctx, 1u);
        return;
    }

    const u32 triple_a = frame.at(0x48u), triple_b = frame.at(0x54u);
    call(rt, ctx, 0x08B0562Cu, {source, triple_a, triple_b});

    const u32 second = out + 0x70u;
    const u32 a_x = word(rt, triple_a), a_z = word(rt, triple_a + 8u), a_y = word(rt, triple_a + 4u);
    put(rt, second, a_x);
    put(rt, second + 8u, a_z);
    put(rt, second + 4u, a_y);
    const u64 second_copy = call_wide(rt, ctx, 0x08BAE264u, {slot(0x94u), triple_a, a_z});
    const u32 second_low = static_cast<u32>(second_copy), second_high = static_cast<u32>(second_copy >> 32);
    put(rt, frame.at(0x74u), second_high);
    put(rt, frame.at(0x70u), second_low);
    put(rt, frame.at(0x8Cu), other + 0x38u);
    put(rt, frame.at(0x88u), other + 0x50u);
    put(rt, frame.at(0x34u), second_high);
    put(rt, frame.at(0x30u), second_low);
    const u32 field_low = slot(0x9Cu) + 0x38u, field_high = slot(0x9Cu) + 0x50u;
    put(rt, frame.at(0x84u), field_low);
    put(rt, frame.at(0x80u), field_high);
    call(rt, ctx, 0x08BAE2B0u, {second + 0x0Cu, second_low, second_high, second_low, second_high});
    const u32 second_helper = call(rt, ctx, 0x08C46D64u, {triple_a});
    put(rt, frame.at(0x0Cu), second_helper);
    call(rt, ctx, 0x08BAE364u, {second + 0x18u, second_helper});
    const u64 second_mid = call_wide(rt, ctx, 0x08BAE264u, {slot(0x90u), triple_a});
    const u32 third = out + 0xE0u;
    put(rt, frame.at(0xACu), third + 0x18u);
    put(rt, frame.at(0xB0u), third + 0x24u);
    keep_pair(0x28u, second_mid);
    build_last(second + 0x24u, 0x08u, call(rt, ctx, 0x08C4ACC8u, {frame.at(0x28u), third + 0x24u}));
    finish(second, 0x38u, scale, [&](u32 part) { return second + 0x18u + part * 0x0Cu; });

    const u32 b_x = word(rt, triple_b), b_z = word(rt, triple_b + 8u), b_y = word(rt, triple_b + 4u);
    put(rt, third, b_x);
    put(rt, third + 8u, b_z);
    put(rt, third + 4u, b_y);
    const u64 third_copy = call_wide(rt, ctx, 0x08BAE264u, {slot(0x94u), triple_b, b_z});
    const u32 third_low = static_cast<u32>(third_copy), third_high = static_cast<u32>(third_copy >> 32);
    put(rt, frame.at(0x74u), third_high);
    put(rt, frame.at(0x24u), third_high);
    put(rt, frame.at(0x70u), third_low);
    put(rt, frame.at(0x20u), third_low);
    call(rt, ctx, 0x08BAE2B0u, {third + 0x0Cu, third_low, third_high});
    const u32 third_helper = call(rt, ctx, 0x08C46D64u, {triple_b});
    put(rt, frame.at(0x04u), third_helper);
    call(rt, ctx, 0x08BAE364u, {slot(0xACu), third_helper});
    keep_pair(0x18u, call_wide(rt, ctx, 0x08BAE264u, {slot(0x90u), triple_b}));
    const u32 third_pointer = call(rt, ctx, 0x08C4ACC8u, {frame.at(0x18u)});
    build_last(0u, 0x00u, third_pointer);
    finish(third, 0x3Cu, scale, [&](u32 part) { return slot(0xACu + part * 4u); });
    give(ctx, 3u);
}

} // namespace st_08B07630_zr900
} // namespace gt::game

GT_DECOMP(0x08B07630u, gt::game::st_08B07630_zr900::func_08B07630, gt::ReturnKind::Word);
