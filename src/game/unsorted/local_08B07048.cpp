// Functions that share the helpers of this file.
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
    const u32 x = word(game, point), y = word(game, point + 4u), z = word(game, point + 8u);
    put(game, record, x);
    put(game, record + 8u, z);
    put(game, record + 4u, y);
    const u64 near_pair = func_08BAE264(game, near_side, point);
    func_08BAE2B0(game, record + 0xCu, static_cast<u32>(near_pair), static_cast<u32>(near_pair >> 32));
    const u32 joined = func_08C46D64(game, point);
    func_08BAE364(game, record + 0x18u, joined);
    const u64 far_pair = func_08BAE264(game, far_side, point);
    put(game, pair + 4u, static_cast<u32>(far_pair >> 32));
    put(game, pair, static_cast<u32>(far_pair));
    const u32 box = func_08C4ACC8(game, pair);
    func_08BAE2B0(game, spare, word(game, box), word(game, box + 4u));
    func_08BAE364(game, record + 0x24u, spare);
}
// Computes the record's offset, packs its fields and registers it with 0x08B06978.
static void finish_record_625(Game &game, u32 record, u32 first_other, u32 second_other, u32 value, u32 field_low,
                              u32 field_high, float scale, float bound, float offset) {
    const float amount = func_08B061D8(game, record, first_other, second_other, scale, bound, offset);
    put_float(game, record + 0x64u, amount);
    u32 packed = with_bit_field(word(game, record + 0x6Cu), 0xFFFu, 0u, 12u);
    packed = with_bit_field(packed, field_low, 12u, 10u);
    packed = with_bit_field(packed, field_high, 22u, 10u);
    put(game, record + 0x6Cu, packed);
    func_08B06978(game, record, first_other, second_other, value);
}

} // namespace

// Appends up to three 0x70-byte records to the table, shaped by shape; returns the old count plus 3, or plus 2 when
// the reach at shape+0x30 is zero. value, the other pair, the packed fields and scale/bound shape each record.
GT_FUNCTION(0x08B07048u, func_08B07048, Word, (Game &game, u32 table, u32 value, u32 shape, u32 first_other,
                                               u32 second_other, u32 field_low, u32 field_high, float scale,
                                               float bound)) {
    const float lowest = float_of(0xFF7FFFFFu);
    Frame frame(game, 0x160u);
    const u32 start_point = frame.at(0x7Cu), end_point = frame.at(0x88u);
    const u32 near_side = frame.at(0x94u), far_side = frame.at(0xA0u);
    const u32 direction = frame.at(0xACu), spare = frame.at(0xDCu);

    const u32 carried = func_08C4AC68(game, shape + 0x24u);
    const u32 count = func_08B06C10(game, table, value, shape, first_other, second_other, field_low, field_high, scale,
                                    bound);
    const u32 appended = table + count * 0x70u;
    func_08B0562C(game, shape, start_point, end_point);

    const u64 near_edge = func_08BDCCB8(game, shape + 0xCu, shape);
    const u32 indexed = shape + count * 4u;
    func_08BAE2FC(game, near_side, static_cast<u32>(near_edge), static_cast<u32>(near_edge >> 32));
    const u64 far_edge = func_08BDCCB8(game, shape + 0x18u, carried);
    func_08BAE2FC(game, far_side, static_cast<u32>(far_edge), static_cast<u32>(far_edge >> 32));

    const u64 first_delta = func_08BDCCB8(game, far_side, second_other + 0x20u);
    put(game, frame.at(0x54u), static_cast<u32>(first_delta));
    put(game, frame.at(0x58u), static_cast<u32>(first_delta >> 32));
    const u64 second_delta = func_08C4AC70(game, frame.at(0x54u), first_other + 0x20u);
    put(game, frame.at(0x5Cu), static_cast<u32>(second_delta));
    put(game, frame.at(0x60u), static_cast<u32>(second_delta >> 32));
    const u64 boxed = func_08C4ACAC(game, frame.at(0x5Cu), near_side);
    const u32 boxed_low = static_cast<u32>(boxed);
    const u32 behind = word(game, boxed_low);
    func_08BAE2FC(game, spare, word(game, behind), word(game, behind + 4u));
    func_08BAC428(game, frame.at(0xD0u), spare, word(game, boxed_low + 4u));
    func_08BAC428(game, direction, frame.at(0xD0u), static_cast<u32>(boxed >> 32));

    write_record_geometry_625(game, appended, start_point, near_side, far_side, frame.at(0x44u), spare);
    float colour = float_at(game, indexed + 0x34u);
    put_float(game, appended + 0x68u, lowest);
    put_float(game, appended + 0x60u, colour);
    float offset = func_08BBBEC4(game, direction, start_point);
    finish_record_625(game, appended, first_other, second_other, value, field_low, field_high, scale, bound, offset);

    const u32 second = appended + 0x70u;
    write_record_geometry_625(game, second, end_point, near_side, far_side, frame.at(0x34u), spare);
    colour = float_at(game, indexed + 0x38u);
    put_float(game, second + 0x68u, lowest);
    put_float(game, second + 0x60u, colour);
    offset = func_08BBBEC4(game, direction, end_point);
    finish_record_625(game, second, first_other, second_other, value, field_low, field_high, scale, bound, offset);

    float reach = float_at(game, shape + 0x30u);
    if (reach == 0.0f) {
        put_float(game, shape + (count + 2u) * 4u + 0x34u, 0.0f);
        return count + 2u;
    }
    const u32 side = frame.at(0xB8u), third_point = frame.at(0xC4u);
    const u64 edge = func_08BDCCB8(game, shape + 0x18u, end_point);
    func_08BAE2FC(game, side, static_cast<u32>(edge), static_cast<u32>(edge >> 32));
    if (reach < 0.0f) {
        const u32 mirrored = func_08C46D64(game, start_point);
        reach = -reach;
        func_08BAE364(game, third_point, mirrored);
    } else {
        const u32 x = word(game, start_point), z = word(game, start_point + 8u);
        put(game, third_point, x);
        const u32 y = word(game, start_point + 4u);
        put(game, third_point + 8u, z);
        put(game, third_point + 4u, y);
    }
    const u32 third = appended + 0xE0u;
    write_record_geometry_625(game, third, third_point, side, side, frame.at(0x1Cu), spare);
    colour = float_at(game, indexed + 0x3Cu);
    put_float(game, third + 0x60u, colour);
    put(game, third + 0x68u, 0u);
    finish_record_625(game, third, first_other, second_other, value, field_low, field_high, scale, bound, reach);
    return count + 3u;
}

} // namespace gt::game
