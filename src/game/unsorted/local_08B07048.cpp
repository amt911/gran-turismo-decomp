// Functions that share the helpers of this file.
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Writes a point, its near and far boxes and the joined point into the 0x70-byte record.
static void write_record_geometry_625(Game &game, u32 record, u32 point, u32 near_side, u32 far_side, u32 pair,
                                      u32 spare) {
    const u32 x = word(game, point);
    const u32 y = word(game, point + 4u);
    const u32 z = word(game, point + 8u);
    put(game, record, x);
    put(game, record + 8u, z);
    put(game, record + 4u, y);
    const u64 near_pair = func_08BAE264(game, near_side, point);
    compute_cross_product(game, record + 0xCu, static_cast<u32>(near_pair), static_cast<u32>(near_pair >> 32));
    const u32 joined = func_08C46D64(game, point);
    negate_vector3(game, record + 0x18u, joined);
    const u64 far_pair = func_08BAE264(game, far_side, point);
    put(game, pair + 4u, static_cast<u32>(far_pair >> 32));
    put(game, pair, static_cast<u32>(far_pair));
    const u32 box = func_08C4ACC8(game, pair);
    compute_cross_product(game, spare, word(game, box), word(game, box + 4u));
    negate_vector3(game, record + 0x24u, spare);
}
// Computes the record's offset, packs its fields and registers it with 0x08B06978.
static void finish_record_625(Game &game, u32 record, u32 first_other, u32 second_other, u32 value, u32 field_low,
                              u32 field_high, float scale, float bound, float offset) {
    const float amount = sum_products_minus_offset(game, record, first_other, second_other, scale, bound, offset);
    put_float(game, record + 0x64u, amount);
    u32 packed = with_bit_field(word(game, record + 0x6Cu), 0xFFFu, 0u, 12u);
    packed = with_bit_field(packed, field_low, 12u, 10u);
    packed = with_bit_field(packed, field_high, 22u, 10u);
    put(game, record + 0x6Cu, packed);
    prepare_two_body_constraint(game, record, first_other, second_other, value);
}

} // namespace

// Appends up to three 0x70-byte records to the table, shaped by shape; returns the old count plus 3, or plus 2 when
// the reach at shape+0x30 is zero. value, the other pair, the packed fields and scale/bound shape each record.
GT_FUNCTION(0x08B07048u, append_shape_constraint_records, Word, (Game &game, Ptr<Object_08B06C10> table, Ptr<Object_08AFEC54_1> value, Ptr<Object_08B014BC_1> shape, Ptr<Object_08AFD524> first_other,
                                               Ptr<Object_08AFD524> second_other, u32 field_low, u32 field_high, float scale,
                                               float bound)) {
    const float lowest = float_of(0xFF7FFFFFu);
    GT_FRAME(0x160u);
    GT_LOCAL(u32[2], local_54, 0x54u);
    GT_LOCAL(float, local_D0, 0xD0u);
    GT_LOCAL(Object_08BAE2B0, start_point, 0x7Cu);
    GT_LOCAL(Object_08BAE2B0, end_point, 0x88u);
    GT_LOCAL(float, near_side, 0x94u);
    GT_LOCAL(float, far_side, 0xA0u);
    GT_LOCAL(Object_08BAE2B0, direction, 0xACu);
    GT_LOCAL(float, spare, 0xDCu);

    const u32 carried = func_08C4AC68(game, shape + 0x24u);
    const u32 count = build_two_body_axis_constraints(game, table, value, shape, first_other, second_other, field_low, field_high, scale, bound);
    const u32 appended = table + count * 0x70u;
    build_basis_vector_2(game, pointer_cast<Object_08B0562C>(shape), address_of(start_point), address_of(end_point));

    const u64 near_edge = func_08BDCCB8(game, shape + 0xCu, shape);
    add_vector3_2(game, &near_side, static_cast<u32>(near_edge), static_cast<u32>(near_edge >> 32));
    const u64 far_edge = func_08BDCCB8(game, shape + 0x18u, carried);
    add_vector3_2(game, &far_side, static_cast<u32>(far_edge), static_cast<u32>(far_edge >> 32));

    const u64 first_delta = func_08BDCCB8(game, address_of(far_side), second_other + 0x20u);
    local_54[0] = static_cast<u32>(first_delta);
    local_54[1] = static_cast<u32>(first_delta >> 32);
    const u64 second_delta = func_08C4AC70(game, address_of(local_54[0]), first_other + 0x20u);
    put(game, frame.at(0x5Cu), static_cast<u32>(second_delta));
    put(game, frame.at(0x60u), static_cast<u32>(second_delta >> 32));
    const u64 boxed = func_08C4ACAC(game, frame.at(0x5Cu), address_of(near_side));
    const Ptr<Object_08B07048_boxed_low> boxed_low = static_cast<u32>(boxed);
    const Ptr<Object_08B07048_behind> behind = boxed_low->f0;
    add_vector3_2(game, &spare, behind->f0, behind->f4);
    subtract_vectors(game, &local_D0, &spare, boxed_low->f4);
    subtract_vectors(game, &direction.x, &local_D0, static_cast<u32>(boxed >> 32));

    write_record_geometry_625(game, appended, address_of(start_point), address_of(near_side), address_of(far_side), frame.at(0x44u), address_of(spare));
    float colour = shape->records[0u].f34[count];
    table->f0[count].f68 = lowest;
    table->f0[count].length = colour;
    float offset = func_08BBBEC4(game, &direction, &start_point);
    finish_record_625(game, appended, first_other, second_other, value, field_low, field_high, scale, bound, offset);

    const Ptr<Object_08B057F0_1> second = address_of(table->f0[count + 1u]);
    write_record_geometry_625(game, second, address_of(end_point), address_of(near_side), address_of(far_side), frame.at(0x34u), address_of(spare));
    colour = shape->records[0u].f34[count + 1u];
    second->f68 = lowest;
    second->length = colour;
    offset = func_08BBBEC4(game, &direction, &end_point);
    finish_record_625(game, second, first_other, second_other, value, field_low, field_high, scale, bound, offset);

    float reach = shape->records[0u].f30;
    if (reach == 0.0f) {
        shape->records[0u].f34[count + 2u] = 0.0f;
        return count + 2u;
    }
    GT_LOCAL(float, side, 0xB8u);
    const u32 third_point = frame.at(0xC4u);
    const u64 edge = func_08BDCCB8(game, shape + 0x18u, address_of(end_point));
    add_vector3_2(game, &side, static_cast<u32>(edge), static_cast<u32>(edge >> 32));
    if (reach < 0.0f) {
        const Ptr<float> mirrored = func_08C46D64(game, address_of(start_point));
        reach = -reach;
        negate_vector3(game, third_point, mirrored);
    } else {
        const u32 x = bits(start_point.x);
        const u32 z = bits(start_point.z);
        put(game, third_point, x);
        const u32 y = bits(start_point.y);
        put(game, third_point + 8u, z);
        put(game, third_point + 4u, y);
    }
    const Ptr<Object_08B057F0_1> third = address_of(table->f0[count + 2u]);
    write_record_geometry_625(game, third, third_point, address_of(side), address_of(side), frame.at(0x1Cu), address_of(spare));
    colour = shape->records[0u].f34[count + 2u];
    third->length = colour;
    third->f68 = 0.0f;
    finish_record_625(game, third, first_other, second_other, value, field_low, field_high, scale, bound, reach);
    return count + 3u;
}

} // namespace gt::game
