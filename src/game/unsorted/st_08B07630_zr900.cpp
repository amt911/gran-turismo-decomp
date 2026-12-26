// Structured rewrites of functions from 08B07630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills the 0x70-byte record `out` from `source` (argument 2); `other`, `field_a` and `arg1` feed the scoring and t1-t3 are
// packed bit fields. Returns 1 if source+0x28 is zero; otherwise also builds the records at out+0x70 and out+0xE0, returns 3.
GT_FUNCTION(0x08B07630u, func_08B07630, Word,
            (Game &game, u32 out, u32 arg1, u32 source, u32 other, u32 field_a, u32 field_b, u32 field_c, u32 field_d, float weight_a, float weight_b)) {
    Frame frame(game, 0x100u);
    // The original reads these back from its frame after the calls, so a callee that writes there is seen.
    const auto slot = [&](u32 offset) { return word(game, frame.at(offset)); };
    const u32 x = word(game, source), y = word(game, source + 4u), z = word(game, source + 8u);
    put(game, frame.at(0x94u), source + 0x0Cu);
    put(game, out, x);
    put(game, frame.at(0x98u), arg1);
    put(game, out + 4u, y);
    put(game, frame.at(0x9Cu), field_a);
    put(game, out + 8u, z);
    put(game, frame.at(0xA0u), field_b);
    put(game, frame.at(0xA4u), field_c);
    put(game, frame.at(0xA8u), field_d);

    // Converts a 64-bit value and keeps the copies the original leaves in its frame.
    const auto keep_pair = [&](u32 slot, u64 value) {
        const u32 low = static_cast<u32>(value), high = static_cast<u32>(value >> 32);
        put(game, frame.at(slot + 4u), high);
        put(game, frame.at(0x74u), high);
        put(game, frame.at(slot), low);
        put(game, frame.at(0x70u), low);
    };
    // Fills base+0x24 from the pair that 0x08C4ACC8 points at.
    const auto build_last = [&](u32 target, u32 pointer_slot, u32 pointer) {
        put(game, frame.at(pointer_slot), pointer);
        const u32 high = word(game, pointer + 4u);
        const u32 low = word(game, pointer);
        func_08BAE2B0(game, frame.at(0x60u), low, high);
        func_08BAE364(game, target != 0u ? target : slot(0xB0u), frame.at(0x60u));
    };
    // Four heights, the packed fields and the score of one of the two extra records.
    const auto finish = [&](u32 record, u32 top_offset, float scale, const auto &parts) {
        const float top = float_at(game, source + top_offset);
        put_float(game, record + 0x68u, scale);
        put_float(game, record + 0x60u, top);
        const float first_height = func_08BBBEC4(game, record, slot(0x8Cu));
        const float second_height = func_08BBBEC4(game, record + 0x0Cu, slot(0x88u));
        const u32 third_part = parts(0u);
        const u32 third_argument = slot(0x84u);
        const float third_height = func_08BBBEC4(game, third_part, third_argument);
        const u32 fourth_part = parts(1u);
        const u32 fourth_argument = slot(0x80u);
        const float fourth_height = func_08BBBEC4(game, fourth_part, fourth_argument);
        u32 fields = word(game, record + 0x6Cu);
        fields = with_bit_field(fields, slot(0xA8u), 0u, 12u);
        fields = with_bit_field(fields, slot(0xA0u), 12u, 10u);
        fields = with_bit_field(fields, slot(0xA4u), 22u, 10u);
        put_float(game, record + 0x64u, (first_height + second_height) + (third_height + fourth_height));
        put(game, record + 0x6Cu, fields);
        func_08B06978(game, record, other, slot(0x9Cu), slot(0x98u));
    };

    const u64 first = func_08BAE264(game, slot(0x94u), source);
    const u32 first_low = static_cast<u32>(first), first_high = static_cast<u32>(first >> 32);
    put(game, frame.at(0x74u), first_high);
    put(game, frame.at(0x44u), first_high);
    put(game, frame.at(0x40u), first_low);
    put(game, frame.at(0x90u), source + 0x18u);
    put(game, frame.at(0x70u), first_low);
    func_08BAE2B0(game, out + 0x0Cu, first_low, first_high);
    const u32 helper = func_08C46D64(game, source);
    put(game, frame.at(0x14u), helper);
    func_08BAE364(game, out + 0x18u, helper);
    keep_pair(0x38u, func_08BAE264(game, slot(0x90u), source));
    build_last(out + 0x24u, 0x10u, func_08C4ACC8(game, frame.at(0x38u)));

    const float initial = float_at(game, source + 0x34u);
    put(game, out + 0x68u, 0u);
    put_float(game, out + 0x60u, initial);
    const float scored = func_08B060E8(game, out, source, other, slot(0x9Cu), weight_a, weight_b);
    put_float(game, out + 0x64u, scored);
    u32 bits = word(game, out + 0x6Cu);
    bits = with_bit_field(bits, 0xFFFu, 0u, 12u);
    bits = with_bit_field(bits, slot(0xA0u), 12u, 10u);
    bits = with_bit_field(bits, slot(0xA4u), 22u, 10u);
    put(game, out + 0x6Cu, bits);
    func_08B06978(game, out, other, slot(0x9Cu), slot(0x98u));
    const float scale = float_at(game, source + 0x28u);
    if (scale == 0.0f) {
        return 1u;
    }

    const u32 triple_a = frame.at(0x48u), triple_b = frame.at(0x54u);
    func_08B0562C(game, source, triple_a, triple_b);

    const u32 second = out + 0x70u;
    const u32 a_x = word(game, triple_a), a_z = word(game, triple_a + 8u), a_y = word(game, triple_a + 4u);
    put(game, second, a_x);
    put(game, second + 8u, a_z);
    put(game, second + 4u, a_y);
    const u64 second_copy = func_08BAE264(game, slot(0x94u), triple_a);
    const u32 second_low = static_cast<u32>(second_copy), second_high = static_cast<u32>(second_copy >> 32);
    put(game, frame.at(0x74u), second_high);
    put(game, frame.at(0x70u), second_low);
    put(game, frame.at(0x8Cu), other + 0x38u);
    put(game, frame.at(0x88u), other + 0x50u);
    put(game, frame.at(0x34u), second_high);
    put(game, frame.at(0x30u), second_low);
    const u32 field_low = slot(0x9Cu) + 0x38u, field_high = slot(0x9Cu) + 0x50u;
    put(game, frame.at(0x84u), field_low);
    put(game, frame.at(0x80u), field_high);
    func_08BAE2B0(game, second + 0x0Cu, second_low, second_high);
    const u32 second_helper = func_08C46D64(game, triple_a);
    put(game, frame.at(0x0Cu), second_helper);
    func_08BAE364(game, second + 0x18u, second_helper);
    const u64 second_mid = func_08BAE264(game, slot(0x90u), triple_a);
    const u32 third = out + 0xE0u;
    put(game, frame.at(0xACu), third + 0x18u);
    put(game, frame.at(0xB0u), third + 0x24u);
    keep_pair(0x28u, second_mid);
    build_last(second + 0x24u, 0x08u, func_08C4ACC8(game, frame.at(0x28u)));
    finish(second, 0x38u, scale, [&](u32 part) { return second + 0x18u + part * 0x0Cu; });

    const u32 b_x = word(game, triple_b), b_z = word(game, triple_b + 8u), b_y = word(game, triple_b + 4u);
    put(game, third, b_x);
    put(game, third + 8u, b_z);
    put(game, third + 4u, b_y);
    const u64 third_copy = func_08BAE264(game, slot(0x94u), triple_b);
    const u32 third_low = static_cast<u32>(third_copy), third_high = static_cast<u32>(third_copy >> 32);
    put(game, frame.at(0x74u), third_high);
    put(game, frame.at(0x24u), third_high);
    put(game, frame.at(0x70u), third_low);
    put(game, frame.at(0x20u), third_low);
    func_08BAE2B0(game, third + 0x0Cu, third_low, third_high);
    const u32 third_helper = func_08C46D64(game, triple_b);
    put(game, frame.at(0x04u), third_helper);
    func_08BAE364(game, slot(0xACu), third_helper);
    keep_pair(0x18u, func_08BAE264(game, slot(0x90u), triple_b));
    const u32 third_pointer = func_08C4ACC8(game, frame.at(0x18u));
    build_last(0u, 0x00u, third_pointer);
    finish(third, 0x3Cu, scale, [&](u32 part) { return slot(0xACu + part * 4u); });
    return 3u;
}

} // namespace gt::game
