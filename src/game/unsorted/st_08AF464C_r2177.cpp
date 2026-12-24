// Structured rewrites of functions from 08AF464C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF464C_r2177 {

using namespace gt::game::structured;

// Initialises the object (a0): vtable 0x08CD72C0 at +0, constants at +4..+0x10, three calls (0x08AF42FC with
// f12=0, f13=1, f14=0; 0x08AF430C with f12=f13=f14=0; 0x08AF431C with f12=30, f13=10, f14=0), then constants at
// +0x38..+0x4C. v0 is left as the last call (0x08AF431C) returns it.
void func_08AF464C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const float one = 1.0f;
    put_float(rt, self + 4u, 60.0f);
    put_float(rt, self + 8u, float_of(0x3DCCCCCDu));
    put_float(rt, self + 0xCu, 5000.0f);
    put_float(rt, self + 0x10u, float_of(0x3FE38E39u));
    put(rt, self, 0x08CD72C0u);  // stored in the delay slot of the first jal
    give(ctx, 0x08CD72C0u);      // the three callees hand v0 back untouched
    call(rt, ctx, 0x08AF42FCu, {self}, {0.0f, one, 0.0f});
    call(rt, ctx, 0x08AF430Cu, {self}, {0.0f, 0.0f, 0.0f});
    call(rt, ctx, 0x08AF431Cu, {self}, {30.0f, 10.0f, 0.0f});
    put_float(rt, self + 0x4Cu, 5500.0f);
    put_float(rt, self + 0x38u, 10.0f);
    put_float(rt, self + 0x3Cu, 8.0f);
    put_float(rt, self + 0x40u, float_of(0x3A83126Fu));
    put_float(rt, self + 0x44u, float_of(0x3D0F5C29u));
    put_float(rt, self + 0x48u, 1.0f);
}

// Initialises the object (a0) like 0x08AF464C: vtable 0x08CD72C0 at +0, constants at +4..+0x10, the same three calls
// (0x08AF42FC, 0x08AF430C, 0x08AF431C), then constants at +0x38..+0x4C. v0 is left as the last call returns it.
void func_08AF474C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const float one = 1.0f;
    put_float(rt, self + 4u, 60.0f);
    put_float(rt, self + 8u, float_of(0x3DCCCCCDu));
    put_float(rt, self + 0xCu, 5000.0f);
    put_float(rt, self + 0x10u, float_of(0x3FE38E39u));
    put(rt, self, 0x08CD72C0u);  // stored in the delay slot of the first jal
    give(ctx, 0x08CD72C0u);      // the three callees hand v0 back untouched
    call(rt, ctx, 0x08AF42FCu, {self}, {0.0f, one, 0.0f});
    call(rt, ctx, 0x08AF430Cu, {self}, {0.0f, 0.0f, 0.0f});
    call(rt, ctx, 0x08AF431Cu, {self}, {30.0f, 10.0f, 0.0f});
    put_float(rt, self + 0x4Cu, 5500.0f);
    put_float(rt, self + 0x38u, 10.0f);
    put_float(rt, self + 0x3Cu, 8.0f);
    put_float(rt, self + 0x40u, float_of(0x3A83126Fu));
    put_float(rt, self + 0x44u, float_of(0x3D0F5C29u));
    put_float(rt, self + 0x48u, 1.0f);
}

// Fills the record `out` from `source` (triple, parts built from it, height, score, packed fields); `other` and `field_a` feed
// the scoring. Returns 1 if source+0x28 is zero; otherwise also builds the records at out+0x70 and out+0xE0 and returns 3.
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
    // The arguments the original spills in its frame before the first calls.
    put(rt, frame.at(0x94u), source + 0x0Cu);
    put(rt, out, x);
    put(rt, frame.at(0x98u), arg1);
    put(rt, out + 4u, y);
    put(rt, frame.at(0x9Cu), field_a);
    put(rt, out + 8u, z);
    put(rt, frame.at(0xA0u), field_b);
    put(rt, frame.at(0xA4u), field_c);
    put(rt, frame.at(0xA8u), field_d);
    // Builds base+0x18 and base+0x24 from the triple `triple`, through the frame slots given. A non-zero `third_part`
    // is the address the original prepares (and leaves in a1) while building the second record.
    const auto build_parts = [&](u32 base, u32 triple, u32 helper_slot, u32 packed_slot, u32 pointer_slot, u32 third_part) {
        const u32 helper = call(rt, ctx, 0x08C46D64u, {triple});
        put(rt, frame.at(helper_slot), helper);
        call(rt, ctx, 0x08BAE364u, {base + 0x18u, helper});
        const u64 mid = call_wide(rt, ctx, 0x08BAE264u, {source + 0x18u, triple});
        const u32 mid_low = static_cast<u32>(mid), mid_high = static_cast<u32>(mid >> 32);
        if (third_part != 0u) {
            put(rt, frame.at(0xACu), third_part - 0x0Cu);
            put(rt, frame.at(0xB0u), third_part);
        }
        put(rt, frame.at(packed_slot + 4u), mid_high);
        put(rt, frame.at(0x74u), mid_high);
        put(rt, frame.at(packed_slot), mid_low);
        put(rt, frame.at(0x70u), mid_low);
        const u32 pointer = call(rt, ctx, 0x08C4ACC8u, {frame.at(packed_slot), third_part});
        put(rt, frame.at(pointer_slot), pointer);
        const u32 low = word(rt, pointer), high = word(rt, pointer + 4u);
        call(rt, ctx, 0x08BAE2B0u, {frame.at(0x60u), low, high});
        call(rt, ctx, 0x08BAE364u, {base + 0x24u, frame.at(0x60u)});
    };
    const u64 first = call_wide(rt, ctx, 0x08BAE264u, {source + 0x0Cu, source, z, other});
    const u32 first_low = static_cast<u32>(first), first_high = static_cast<u32>(first >> 32);
    put(rt, frame.at(0x74u), first_high);
    put(rt, frame.at(0x44u), first_high);
    put(rt, frame.at(0x40u), first_low);
    put(rt, frame.at(0x90u), source + 0x18u);
    put(rt, frame.at(0x70u), first_low);
    call(rt, ctx, 0x08BAE2B0u, {out + 0x0Cu, first_low, first_high, first_low, first_high});
    build_parts(out, source, 0x14u, 0x38u, 0x10u, 0u);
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
    // Copies the triple `triple` into `base` and returns what 0x08BAE264 makes of it.
    const auto copy_triple = [&](u32 base, u32 triple) {
        const u32 low = word(rt, triple), high = word(rt, triple + 8u), middle = word(rt, triple + 4u);
        put(rt, base, low);
        put(rt, base + 8u, high);
        put(rt, base + 4u, middle);
        return call_wide(rt, ctx, 0x08BAE264u, {source + 0x0Cu, triple, high});
    };
    const u32 second = out + 0x70u;
    const u64 second_copy = copy_triple(second, triple_a);
    const u32 second_low = static_cast<u32>(second_copy), second_high = static_cast<u32>(second_copy >> 32);
    put(rt, frame.at(0x74u), second_high);
    put(rt, frame.at(0x70u), second_low);
    put(rt, frame.at(0x8Cu), other + 0x38u);
    put(rt, frame.at(0x88u), other + 0x50u);
    put(rt, frame.at(0x34u), second_high);
    put(rt, frame.at(0x30u), second_low);
    put(rt, frame.at(0x84u), field_a + 0x38u);
    put(rt, frame.at(0x80u), field_a + 0x50u);
    call(rt, ctx, 0x08BAE2B0u, {second + 0x0Cu, second_low, second_high, second_low, second_high});
    const u32 third = out + 0xE0u;
    build_parts(second, triple_a, 0x0Cu, 0x28u, 0x08u, third + 0x24u);
    finish(second, 0x38u);
    const u64 third_copy = copy_triple(third, triple_b);
    const u32 third_low = static_cast<u32>(third_copy), third_high = static_cast<u32>(third_copy >> 32);
    put(rt, frame.at(0x74u), third_high);
    put(rt, frame.at(0x24u), third_high);
    put(rt, frame.at(0x70u), third_low);
    put(rt, frame.at(0x20u), third_low);
    call(rt, ctx, 0x08BAE2B0u, {third + 0x0Cu, third_low, third_high});
    build_parts(third, triple_b, 0x04u, 0x18u, 0x00u, 0u);
    finish(third, 0x3Cu);
    give(ctx, 3u);
}

} // namespace st_08AF464C_r2177
} // namespace gt::game

GT_DECOMP(0x08AF464Cu, gt::game::st_08AF464C_r2177::func_08AF464C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF474Cu, gt::game::st_08AF464C_r2177::func_08AF474C, gt::ReturnKind::Word);
GT_DECOMP(0x08B07630u, gt::game::st_08AF464C_r2177::func_08B07630, gt::ReturnKind::Word);
