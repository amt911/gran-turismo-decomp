// Structured rewrites of functions from 08B07630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08B07630u, build_two_body_constraints, Word,
            (Game &game, Ptr<Object_08B060E8> out, Ptr<Object_08AFEC54_1> arg1, Ptr<Object_08B014BC_1> source, Ptr<Object_08AFD524> other, Ptr<Object_08AFD524> field_a, u32 field_b, u32 field_c, u32 field_d, float weight_a, float weight_b)) {
    GT_FRAME(0x100u);
    // The original reads these back from its frame after the calls, so a callee that writes there is seen.
    const auto slot = [&](u32 offset) { return word(game, frame.at(offset)); };
    const u32 x = word(game, source);
    const u32 y = word(game, source + 4u);
    const u32 z = word(game, source + 8u);
    put(game, frame.at(0x94u), source + 0x0Cu);
    gt::bits(out->f0.x) = x;
    put(game, frame.at(0x98u), arg1);
    gt::bits(out->f0.y) = y;
    put(game, frame.at(0x9Cu), field_a);
    gt::bits(out->f0.z) = z;
    put(game, frame.at(0xA0u), field_b);
    put(game, frame.at(0xA4u), field_c);
    put(game, frame.at(0xA8u), field_d);

    // Converts a 64-bit value and keeps the copies the original leaves in its frame.
    const auto keep_pair = [&](u32 slot, u64 value) {
        const u32 low = static_cast<u32>(value);
        const u32 high = static_cast<u32>(value >> 32);
        put(game, frame.at(slot + 4u), high);
        put(game, frame.at(0x74u), high);
        put(game, frame.at(slot), low);
        put(game, frame.at(0x70u), low);
    };
    // Fills base+0x24 from the pair that 0x08C4ACC8 points at.
    const auto build_last = [&](u32 target, u32 pointer_slot, Ptr<Object_08B07630_pointer_build_last> pointer) {
        put(game, frame.at(pointer_slot), pointer);
        const Ptr<Vector3> high = pointer->f4;
        const Ptr<Vector3> low = pointer->f0;
        compute_cross_product(game, frame.at(0x60u), low, high);
        negate_vector3(game, target != 0u ? target : slot(0xB0u), frame.at(0x60u));
    };
    // Four heights, the packed fields and the score of one of the two extra records.
    const auto finish = [&](Ptr<Object_08B057F0_1> record, u32 top_offset, float scale, const auto &parts) {
        const float top = float_at(game, source + top_offset);
        record->f68 = scale;
        record->length = top;
        const float first_height = func_08BBBEC4(game, address_of(record->first_vector), slot(0x8Cu));
        const float second_height = func_08BBBEC4(game, address_of(record->second_vector), slot(0x88u));
        const Ptr<Object_08B07630_third_part> third_part = parts(0u);
        const Ptr<Object_08B07630_third_argument> third_argument = slot(0x84u);
        const float third_height = func_08BBBEC4(game, address_of(third_part->f0), address_of(third_argument->f0));
        const Ptr<Object_08B07630_fourth_part> fourth_part = parts(1u);
        const Ptr<Object_08B07630_fourth_argument> fourth_argument = slot(0x80u);
        const float fourth_height = func_08BBBEC4(game, address_of(fourth_part->f0), address_of(fourth_argument->f0));
        u32 fields = record->index;
        fields = with_bit_field(fields, slot(0xA8u), 0u, 12u);
        fields = with_bit_field(fields, slot(0xA0u), 12u, 10u);
        fields = with_bit_field(fields, slot(0xA4u), 22u, 10u);
        record->f64 = (first_height + second_height) + (third_height + fourth_height);
        record->index = fields;
        prepare_two_body_constraint(game, record, other, slot(0x9Cu), slot(0x98u));
    };

    const u64 first = func_08BAE264(game, slot(0x94u), source);
    const Ptr<Vector3> first_low = static_cast<u32>(first);
    const Ptr<Vector3> first_high = static_cast<u32>(first >> 32);
    put(game, frame.at(0x74u), first_high);
    put(game, frame.at(0x44u), first_high);
    put(game, frame.at(0x40u), first_low);
    put(game, frame.at(0x90u), source + 0x18u);
    put(game, frame.at(0x70u), first_low);
    compute_cross_product(game, address_of(out->fC), first_low, first_high);
    const Ptr<float> helper = func_08C46D64(game, source);
    put(game, frame.at(0x14u), helper);
    negate_vector3(game, address_of(out->f18.x), helper);
    keep_pair(0x38u, func_08BAE264(game, slot(0x90u), source));
    build_last(out + 0x24u, 0x10u, func_08C4ACC8(game, frame.at(0x38u)));

    const float initial = source->records[0u].f34[0u];
    out->f68 = 0u;
    out->f60 = initial;
    const float scored = compute_four_product_total(game, out, source, other, slot(0x9Cu), weight_a, weight_b);
    out->f64 = scored;
    u32 bits = out->f6C;
    bits = with_bit_field(bits, 0xFFFu, 0u, 12u);
    bits = with_bit_field(bits, slot(0xA0u), 12u, 10u);
    bits = with_bit_field(bits, slot(0xA4u), 22u, 10u);
    out->f6C = bits;
    prepare_two_body_constraint(game, pointer_cast<Object_08B057F0_1>(out), other, slot(0x9Cu), slot(0x98u));
    const float scale = source->records[0u].f28;
    if (scale == 0.0f) {
        return 1u;
    }

    GT_LOCAL(u32[3], triple_a, 0x48u);
    GT_LOCAL(u32[3], triple_b, 0x54u);
    build_basis_vector_2(game, pointer_cast<Object_08B0562C>(source), address_of(triple_a[0]), address_of(triple_b[0]));

    const Ptr<Object_08B057F0_1> second = address_of(out->f70);
    const u32 a_x = triple_a[0];
    const u32 a_z = triple_a[2];
    const u32 a_y = triple_a[1];
    gt::bits(second->first_vector.x) = a_x;
    gt::bits(second->first_vector.z) = a_z;
    gt::bits(second->first_vector.y) = a_y;
    const u64 second_copy = func_08BAE264(game, slot(0x94u), address_of(triple_a[0]));
    const Ptr<Vector3> second_low = static_cast<u32>(second_copy);
    const Ptr<Vector3> second_high = static_cast<u32>(second_copy >> 32);
    put(game, frame.at(0x74u), second_high);
    put(game, frame.at(0x70u), second_low);
    put(game, frame.at(0x8Cu), other + 0x38u);
    put(game, frame.at(0x88u), other + 0x50u);
    put(game, frame.at(0x34u), second_high);
    put(game, frame.at(0x30u), second_low);
    const u32 field_low = slot(0x9Cu) + 0x38u;
    const u32 field_high = slot(0x9Cu) + 0x50u;
    put(game, frame.at(0x84u), field_low);
    put(game, frame.at(0x80u), field_high);
    compute_cross_product(game, address_of(second->second_vector), second_low, second_high);
    const Ptr<float> second_helper = func_08C46D64(game, address_of(triple_a[0]));
    put(game, frame.at(0x0Cu), second_helper);
    negate_vector3(game, address_of(second->vector_array[0u].x), second_helper);
    const u64 second_mid = func_08BAE264(game, slot(0x90u), address_of(triple_a[0]));
    const Ptr<Object_08B057F0_1> third = address_of(out->fE0);
    put(game, frame.at(0xACu), third + 0x18u);
    put(game, frame.at(0xB0u), third + 0x24u);
    keep_pair(0x28u, second_mid);
    build_last(second + 0x24u, 0x08u, func_08C4ACC8(game, frame.at(0x28u)));
    finish(second, 0x38u, scale, [&](u32 part) { return second + 0x18u + part * 0x0Cu; });

    const u32 b_x = triple_b[0];
    const u32 b_z = triple_b[2];
    const u32 b_y = triple_b[1];
    gt::bits(third->first_vector.x) = b_x;
    gt::bits(third->first_vector.z) = b_z;
    gt::bits(third->first_vector.y) = b_y;
    const u64 third_copy = func_08BAE264(game, slot(0x94u), address_of(triple_b[0]));
    const Ptr<Vector3> third_low = static_cast<u32>(third_copy);
    const Ptr<Vector3> third_high = static_cast<u32>(third_copy >> 32);
    put(game, frame.at(0x74u), third_high);
    put(game, frame.at(0x24u), third_high);
    put(game, frame.at(0x70u), third_low);
    put(game, frame.at(0x20u), third_low);
    compute_cross_product(game, address_of(third->second_vector), third_low, third_high);
    const Ptr<float> third_helper = func_08C46D64(game, address_of(triple_b[0]));
    put(game, frame.at(0x04u), third_helper);
    negate_vector3(game, slot(0xACu), third_helper);
    keep_pair(0x18u, func_08BAE264(game, slot(0x90u), address_of(triple_b[0])));
    const u32 third_pointer = func_08C4ACC8(game, frame.at(0x18u));
    build_last(0u, 0x00u, third_pointer);
    finish(third, 0x3Cu, scale, [&](u32 part) { return slot(0xACu + part * 4u); });
    return 3u;
}

} // namespace gt::game
