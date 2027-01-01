// Structured rewrites of functions from 0894F130 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894F130 {

using namespace gt::game::structured;

namespace {

// One half of a record's on/off pair at +0x30: whether each halfword of the four flag bytes at +flags is set while its float
// (first_value for the low one, the float at +second for the high one) is not zero.
static void put_active_pair_759(Game &game, u32 record, u32 flags, u32 second, u32 result, float first_value) {
    const u32 bytes = word(game, record + flags);
    put8(game, record + result, (bytes & 0xFFFFu) != 0u && !(first_value == 0.0f) ? 1u : 0u);
    put8(game, record + result + 1u, (bytes >> 16u) != 0u && !(float_at(game, record + second) == 0.0f) ? 1u : 0u);
}

} // namespace

} // namespace st_0894F130
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0894F130;

// The reciprocal of the signed integer divisor scaled by the constant 0x3E8E38E4.
GT_FUNCTION(0x0894F130u, invert_scaled_divisor, Float, (Game &, u32 divisor)) {
    const float scaled = static_cast<float>(signed_of(divisor)) * float_of(0x3E8E38E4u);
    return 1.0f / scaled;
}

// Entry follower_slot - 1 of the float table at 0x08CF2F2C; entry 9 when follower_slot - 1 is not below 10.
GT_FUNCTION(0x0894F1A0u, get_follower_slot_value, Float, (Game &game, u32 follower_slot)) {
    u32 index = follower_slot - 1u;
    if (!(index < 10u)) index = 9u;
    return table_inverse_divisors[index];
}

// Unpacks the byte record a1 into the float record a0. When 0x08945628 agrees and the low byte of keep_word is zero, the floats
// at +0x24 and +0x28 are computed again from source bytes 0 and 1.
GT_FUNCTION(0x0894F1C8u, unpack_byte_record, Void, (Game &game, Ptr<Object_08945630> record, Ptr<u8> source, u32 keep_word)) {
    const u32 keep = keep_word & 0xFFu;
    GT_FRAME(0x10u);
    const float hundredth = float_of(0x3C23D70Au);
    const float tenth = float_of(0x3DCCCCCDu);
    const auto number = [&](u32 offset) { return static_cast<float>(signed_of(source[offset])); };

    const u32 first_raw = source[8u];
    const u32 bits = source[5u];
    const float first = static_cast<float>(signed_of(first_raw)) * hundredth;
    record->drive_slip_gain = first;
    record->drive_slip_threshold = number(9u) * hundredth;
    const float third = number(0xAu) * hundredth;
    for (u32 i = 0u; i < 4u; ++i) record->drive_slip_flags[i] = bit_field(bits, i, 1u);
    // The flag word is read before the float at +8 is stored; the two do not overlap.
    record->drive_keep_factor = third;
    put_active_pair_759(game, record, 0xCu, 8u, 0x30u, first);

    const float second = number(0xCu) * hundredth;
    record->brake_slip_gain = second;
    record->brake_slip_threshold = number(0xDu) * hundredth;
    const float last = number(0xEu) * hundredth;
    for (u32 i = 0u; i < 4u; ++i) record->brake_slip_flags[i] = bit_field(bits, 4u + i, 1u);
    record->brake_keep_factor = last;
    put_active_pair_759(game, record, 0x1Cu, 0x18u, 0x32u, second);

    record->slip_scale_factor = number(0u) * tenth;
    record->slip_threshold = number(1u) * hundredth;
    record->traction_gain = number(2u) * tenth;
    record->tyre_factor = number(3u) * hundredth;

    if (func_08945628(game) == 0u || keep != 0u) return;
    const u32 divisor = *source;
    if (divisor != 0u) {
        record->slip_scale_factor = invert_scaled_divisor(game, divisor);
    } else {
        record->slip_scale_factor = 0.0f;
    }
    record->slip_threshold = number(1u) * float_of(0x3E8E38E4u);
}

// Classifies the floats x, y, z (f12, f13, f14) into 0-4; the low byte of flag_word is a flag that enables classes 4 and 2.
GT_FUNCTION(0x08952400u, classify_three_floats, Word, (Game &, u32 flag_word, float x, float y, float z)) {
    const u32 flag = flag_word & 0xFFu;
    const bool agrees = flag != 0u && 0.0f < x * z;
    if (y == 0.0f || (!(y * x <= 0.0f) && !(0.0f <= x * (y - x)))) {
        return agrees ? 4u : 1u;
    }
    bool span = false;
    bool upper = false;
    if (!(x <= 0.0f)) {
        span = y < x;
    } else if (!(0.0f <= x)) {
        span = x < y;
        upper = !span;
    }
    if (span) {
        return flag == 0u || y * z <= 0.0f ? 3u : 2u;
    } else if (!upper && !(y <= x)) {
        return x < z ? 2u : 0u;
    } else {
        return !(x <= y) && z < x ? 2u : 0u;
    }
}

// On the object at car+8: moves the halfword at +0x500 to +0x502, clears it and the bytes +0x50A, +0x50E, +0x50F.
GT_FUNCTION(0x089525A0u, save_and_clear_state, Void, (Game &game, Ptr<Car> car)) {
    const Ptr<CarState> object = car->state;
    const u32 previous = object->f500;
    object->new_bits = 0u;
    object->f500 = 0u;
    object->f502 = previous;
    object->previous_bits = 0u;
    object->f50A = 0u;
}

// The float at +0x10 of the 28-byte row of the table at 0x08CF334C picked by the state byte +0x778 of the object at self+8.
GT_FUNCTION(0x08954AB8u, get_state_row_value, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    const u32 state = u8_at(game, object + 0x778u);
    return float_at(game, &g_speed_state_table + state * 28u + 0x10u);
}

// Sets the state byte +0x778 (4, 2 or 0) of the object at self+8 from its float +0x6C4 and two thresholds, then copies
// four words of that state's row in the table at 0x08CF334C to +0x77C..+0x788.
GT_FUNCTION(0x08954AECu, init_state_from_speed, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<Object_08954AEC_table> table = pointer_cast<Object_08954AEC_table>(&g_speed_state_table);
    const Ptr<CarState> object = self->state;
    const Ptr<Object_08954AEC_record> record = object + 0x778u;
    const float upper_threshold = table->upper_threshold;
    const float value = object->speed;
    if (upper_threshold <= value) {
        record->f0 = 4u;
    } else if (table->f38 <= value) {
        record->f0 = 2u;
    } else {
        record->f0 = 0u;
    }
    const u32 state = record->f0;
    record->f1 = 0u;
    const Ptr<Object_08954AEC_row> row = address_of(table->state_rows[state]);
    record->f4 = row->f8;
    record->f8 = row->fC;
    record->fC = row->f14;
    record->f10 = row->f18;
}

// Float index of the array at +0x784 of the object at self+8.
GT_FUNCTION(0x08954F18u, func_08954F18, Float, (Game &game, Ptr<Car> self, u32 index)) {
    const Ptr<CarState> object = self->state;
    return float_at(game, object + 0x784u + index * 4u);
}

// The two words at +0x690 and +0x694 of the object at self+8.
GT_FUNCTION(0x08955324u, func_08955324, DoubleWord, (Game &game, Ptr<Object_08955324> self)) {
    const Ptr<Object_08955324_object> object = self->f8;
    return pair(object->f690, object->f694);
}

// Input value of the owner at self+8: with mode byte +3 equal to 2 or byte +0xE set, the float +0x758 scaled and clamped
// to +-1, else the signed halfword +0x508 / 8192. A non-null a1 receives the owner's byte +0x50C.
GT_FUNCTION(0x089558C8u, get_input_value, Float, (Game &game, Ptr<Car> self, Ptr<u8> gear)) {
    const Ptr<CarState> owner = self->state;
    if (gear != 0u) *gear = owner->gear_state;
    if (owner->balance_mode == 2 || owner->override_flag != 0u) {
        float value = owner->damped_x * float_of(0x3F12AD5Du);
        if (1.0f < value) {
            value = 1.0f;
        } else if (value < -1.0f) {
            value = -1.0f;
        }
        return value;
    }
    return static_cast<float>(owner->input_value) * float_of(0x39000000u);
}

// Forwards its integer arguments to 0x0895601C with the float argument 1.0.
GT_FUNCTION(0x08956088u, func_08956088, Float, (Game &game, Ptr<Car> self)) {
    // A call, not tail_call: the callee takes a float argument.
    return blend_key_vector_z(game, self, 1.0f);
}

// Float half_index / 2 of the array at +0x330 of the table at self+0xC.
GT_FUNCTION(0x08956740u, func_08956740, Float, (Game &game, Ptr<Car> self, u32 half_index)) {
    const Ptr<CarRecord> table = self->record;
    const u32 index = static_cast<u32>(signed_of(half_index) >> 1);
    return table->vehicle_state.fC0[index];
}

} // namespace gt::game
