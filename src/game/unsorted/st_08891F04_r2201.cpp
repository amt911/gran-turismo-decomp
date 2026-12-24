// Structured rewrites of functions from 08891F04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08891F04_r2201 {

using namespace gt::game::structured;

// a0 = self. If word +0 is set: reads the entries of the object at +0x94 into a stack array, hands each with its two companions
// to 0x08896040, notifies the object (virtual +0x1C), sets byte +0xA0 and returns 1; else returns 0.
void func_08891F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame,
                      {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {30u, 0x2Cu},
                       {31u, 0x30u}});
    if (word(rt, self) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 count = call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), 0u, 0u});
    const u32 stream = self + 8u;
    call(rt, ctx, 0x0888F53Cu, {stream, word(rt, self), word(rt, self + 4u)});
    const u32 last = u8_at(rt, self + 0x10u) != 0u ? 0u : 0xFFFFFFFFu;
    call(rt, ctx, 0x0888FBF8u,
         {stream, word(rt, self + 0x8Cu), word(rt, self + 0x90u), word(rt, self + 0x94u), word(rt, self + 0x98u),
          word(rt, self + 0x9Cu), count, last});
    {
        GuestFrame array(ctx, (count * 4u + 0x1Eu) & ~0xFu);  // variable-size stack array, released on return
        const u32 entries = array.at(0u);
        call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), entries, count});
        if (signed_of(count) > 0) {
            u32 index = 0u;
            do {
                const u32 entry = word(rt, entries + index * 4u);
                const u32 first = call(rt, ctx, 0x08890C5Cu, {stream, index});
                const u32 second = call(rt, ctx, 0x08890B20u, {stream, index});
                call(rt, ctx, 0x08896040u, {entry, first, second});
                ++index;
            } while (index != count);
        }
    }
    const u32 object = word(rt, self + 0x94u);
    call_virtual(rt, ctx, object, 0x1Cu, {object});
    put8(rt, self + 0xA0u, 1u);
    call(rt, ctx, 0x088910B8u, {self + 0x14u});
    give(ctx, 1u);
}

// Draws the list item `index` of this with a state chosen from `forced` (low byte of a2) and the object `object`, calls
// 0x0894D9D0 with `record` (t0) passed as the extra argument, then calls 0x088A24D0 and tail-calls 0x088A258C.
void func_088A25A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 forced = argument(ctx, 2) & 0xFFu;
    const u32 object = argument(ctx, 3);
    const u32 first = argument(ctx, 4);
    const u32 second = argument(ctx, 5);
    {
        GuestFrame frame(ctx, 0x20u);
        u32 state = 0u;
        u32 extra = 0u;
        if (forced != 0u) {
            state = 4u;
            if (object != 0u) extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        } else if (object != 0u) {
            if (call_virtual(rt, ctx, object, 0x60u, {object}) != 0u) state = 2u;
            extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        }
        const s32 kind = s16_at(rt, word(rt, self + 0x10u) + index * 2u);
        const u32 record = word(rt, self + 0x4Cu) + static_cast<u32>(kind) * 0x7B0u;
        call(rt, ctx, 0x0894D9D0u, {word(rt, self + 0x54u), index, state, extra, record});
        if (u8_at(rt, self + 0x18u) == 0u) return;
        call(rt, ctx, 0x088A24D0u, {word(rt, self + 0x3Cu), index, first});
        if (second == 0u) return;
    }
    tail_call(ctx, 0x088A258Cu, {word(rt, self + 0x3Cu), first, second});
}

// Dispatches on the mode (a1): 0 calls 0x08B77D5C(0); 1 calls the object at *a2's vtable slot 0x3C and passes its
// result to 0x08B77D5C. v0 is 1 unless the last call left another value.
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (argument(ctx, 1) == 0u) call(rt, ctx, 0x08B77D5Cu, {0u});
    if (argument(ctx, 1) != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 object = word(rt, argument(ctx, 2));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB28D0u});
    const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08B77D5Cu, {result});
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

// Handles an owner record (kind at +4) for arg: kind 1 calls 0x08B0980C and, when the text at +0x14 matches 0x08B089D4, 0x08B08D30;
// kind 2 resolves arg through 0x08B0980C/0x08B08898 and posts 0x08B30660; other kinds skip straight to the post. In all cases
// 0x08B09538 is called with a 0x20-byte record on the stack. v0 is left by the last call (or by the 0x14 load on a mismatch).
void func_08B0A1F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 kind = word(rt, owner + 0x4u);
    bool post = false;
    if (kind == 1u) {
        const u32 q = call(rt, ctx, 0x08B0980Cu, {arg});
        const u32 text = word(rt, owner + 0x14u);
        give(ctx, text);
        if (text != 0u) {
            const u32 expected = word(rt, owner + 0x10u);
            const u32 r = call(rt, ctx, 0x08B089D4u, {q});
            if (expected == r) {
                call(rt, ctx, 0x08B08D30u, {q, text});
                post = true;
            }
        }
    } else if (kind == 2u) {
        const u32 q = call(rt, ctx, 0x08B0980Cu, {arg});
        const u32 found = call(rt, ctx, 0x08B08898u, {q});
        if (found != 0u) {
            const u32 service = call(rt, ctx, 0x08B09A04u, {arg});
            const u32 f2 = word(rt, owner + 0x8u);
            const u32 f3 = word(rt, owner + 0xCu);
            const u32 f1 = word(rt, found);
            const u32 r = call(rt, ctx, 0x08B089D4u, {found});
            put(rt, frame.at(0x0u), 0u);
            put(rt, frame.at(0x4u), 0u);
            call(rt, ctx, 0x08B30660u, {service, arg, f2, f3, f1, r, 1u, 1u});
            post = true;
        }
    } else {
        post = true;
    }
    if (post) {
        put(rt, frame.at(0x20u), 0xFFFFFFFFu);
        put(rt, frame.at(0x24u), owner);
        put(rt, frame.at(0x10u), 0x20u);
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x18u), 0u);
        put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x2Cu), 0u);
        call(rt, ctx, 0x08B09538u, {frame.at(0x10u)});
    }
}

} // namespace st_08891F04_r2201
} // namespace gt::game

GT_DECOMP(0x08891F04u, gt::game::st_08891F04_r2201::func_08891F04, gt::ReturnKind::Word);
GT_DECOMP(0x088A25A8u, gt::game::st_08891F04_r2201::func_088A25A8, gt::ReturnKind::Word);
GT_DECOMP(0x08AA0CACu, gt::game::st_08891F04_r2201::func_08AA0CAC, gt::ReturnKind::Word);
GT_DECOMP(0x08B07630u, gt::game::st_08891F04_r2201::func_08B07630, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A1F0u, gt::game::st_08891F04_r2201::func_08B0A1F0, gt::ReturnKind::Word);
