// Functions that share the helpers of this file.
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void put_half(Game &game, u32 address, u32 value) {
    put16(game, address, value);
}

u32 trunc_unsigned(float value) {
    constexpr float kTwoTo31 = std::bit_cast<float>(0x4F000000u);
    if (value >= kTwoTo31) return static_cast<u32>(gt::trunc_word(value - kTwoTo31)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(value));
}

} // namespace

// writes a command of 0x13 words for each entry of the list that passes the tests, then one for the selected element
GT_FUNCTION(0x088F4C70u, write_list_entry_commands, Void, (Game &game, Ptr<Object_088F4AB8> self, Ptr<Car> car, Ptr<Object_088A4218> selector, Ptr<Object_088AA698> list)) {
    constexpr u32 kCarVector = 0x6Cu;
    constexpr u32 kCarCopy = 0x18u;
    constexpr u32 kFirstTriple = 0x24u;
    constexpr u32 kSecondTriple = 0x30u;
    constexpr u32 kAngleMatrix = 0x7Cu;
    constexpr u32 kUpAxis = 0x3Cu;
    constexpr float kDurationScale = std::bit_cast<float>(0x40666666u);
    constexpr u32 kPoint = 0x60u;
    constexpr u32 kMoved = 0x54u;
    constexpr u32 kVector = 0x48u;
    constexpr u32 kAimMatrix = 0x8Cu;
    constexpr float kJitterStart = std::bit_cast<float>(0xBD4CCCCDu);
    constexpr float kJitterEnd = std::bit_cast<float>(0x3D4CCCCDu);
    constexpr float kSampleScale = std::bit_cast<float>(0x447A0000u);
    constexpr u32 kElementMatrix = 0x9Cu;
    constexpr u32 kScaled = 0x00u;
    constexpr u32 kCombined = 0x0Cu;
    constexpr float kHalf = std::bit_cast<float>(0x3F000000u);
    constexpr float kLift = std::bit_cast<float>(0x3E84816Fu);
    constexpr float kAdvancePerSample = std::bit_cast<float>(0x40A00000u);
    constexpr float kSideLength = std::bit_cast<float>(0x3DCCCCCDu);
    constexpr float kClockUnit = std::bit_cast<float>(0x4B189680u);
    GT_FRAME(0x110u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const auto loadf = [&](u32 offset) { return float_at(game, at(offset)); };
    const auto storef = [&](u32 offset, float value) { put_float(game, at(offset), value); };

    if (self->f10 == 3u) {
        return;
    }

    // func_08955334 answers the length; get_reordered_vector fills three floats of the car, which are copied.
    const float duration = func_08955334(game, car);
    get_reordered_vector(game, car, at(kCarVector));
    storef(kCarCopy, loadf(kCarVector));
    storef(kCarCopy + 4u, loadf(kCarVector + 4u));
    storef(kCarCopy + 8u, loadf(kCarVector + 8u));

    // Nine getters, each with a bias of 0: two triples, then the three angles of the first matrix.
    const float first_x = blend_key_vector_x(game, car, 0.0f);
    const float first_y = blend_key_vector_y(game, car, 0.0f);
    const float first_z = blend_key_vector_z(game, car, 0.0f);
    const float second_x = blend_first_progress_value(game, car, 0.0f);
    const float second_y = blend_second_progress_value(game, car, 0.0f);
    const float second_z = blend_third_progress_value(game, car, 0.0f);
    const float angle_x = blend_base_vector_x(game, car, 0.0f);
    const float angle_y = blend_base_vector_z(game, car, 0.0f);
    const float angle_z = blend_base_vector_y(game, car, 0.0f);
    storef(kFirstTriple, first_x);
    storef(kFirstTriple + 4u, first_y);
    storef(kFirstTriple + 8u, first_z);
    storef(kSecondTriple, second_x);
    storef(kSecondTriple + 4u, second_y);
    storef(kSecondTriple + 8u, second_z);
    quaternion_from_euler_add_w(game, at(kAngleMatrix), angle_x, angle_y, -angle_z);
    put(game, at(kUpAxis), 0u);
    put_float(game, at(kUpAxis + 4u), 1.0f);
    put(game, at(kUpAxis + 8u), 0u);
    func_08B4BAA8(game, at(kAngleMatrix), at(kUpAxis));

    const Ptr<Object_088F4C70_entries> entries = get_nested_member_word(game, list);
    const u32 count = entries->count;
    if (static_cast<s32>(count) > 0) {
        const float reach = std::fabs(hot::psp_mul(duration, kDurationScale));
        const Ptr<Object_08B1ED60> random_state = address_of(self->random_state);
        for (u32 index = 0; index != count;) {
            const Ptr<Vector4> item = entries->items + (index << 4);
            if (static_cast<s32>(bits(item->w)) >= 3) {
                ++index;
                continue;
            }
            storef(kPoint + 8u, item->z);
            storef(kPoint, item->x);
            storef(kPoint + 4u, item->y);
            func_08B4BAA8(game, at(kAngleMatrix), at(kPoint));
            add_vector3(game, at(kPoint), at(kPoint), at(kFirstTriple));
            storef(kMoved, loadf(kPoint));
            storef(kMoved + 4u, loadf(kPoint + 4u));
            storef(kMoved + 8u, loadf(kPoint + 8u));
            subtract_vector3(game, at(kMoved), at(kMoved), at(kSecondTriple));
            const float side = dot_vector3(game, at(kUpAxis), at(kMoved));
            if (!(side < 0.0f)) {
                ++index;
                continue;
            }
            // Only the entries with a negative side get a command; the write offset must leave 0x13 words of room.
            const Ptr<Object_088F4C70_buffer> buffer = self->buffer;
            const u32 offset = buffer->offset;
            if (static_cast<u32>(offset + 0x13u) >= 0x101u) {
                ++index;
                continue;
            }
            const u32 command = buffer + (offset << 2);
            const u32 params = command + 8u;
            buffer->command_code[offset] = 0x13u;
            if (params == 0u) {
                ++index;
                continue;
            }
            put(game, at(kVector), 0u);
            put_float(game, at(kVector + 4u), 1.0f);
            put(game, at(kVector + 8u), 0u);
            set_rotation_between_vectors(game, at(kAimMatrix), at(kPoint), at(kVector));
            func_08B4BAA8(game, at(kAimMatrix), at(kPoint));
            // get_random_float_in_range jitters x and z by up to 0.05 either way.
            const float base_x = loadf(kPoint);
            const float delta_x = get_random_float_in_range(game, random_state, kJitterStart, kJitterEnd);
            storef(kPoint, base_x + delta_x);
            const float base_z = loadf(kPoint + 8u);
            const float delta_z = get_random_float_in_range(game, random_state, kJitterStart, kJitterEnd);
            storef(kPoint + 8u, base_z + delta_z);
            invert_quaternion(game, at(kAimMatrix));
            func_08B4BAA8(game, at(kAimMatrix), at(kPoint));

            buffer->point[offset] = loadf(kPoint);
            put_float(game, params + 4u, loadf(kPoint + 4u));
            put_float(game, params + 8u, loadf(kPoint + 8u));
            buffer->up_axis_first[offset + 1u] = loadf(kUpAxis);
            buffer->f18[offset] = loadf(kUpAxis + 4u);
            buffer->f18[offset + 1u] = loadf(kUpAxis + 8u);
            const float up_dot_second = dot_vector3(game, at(kUpAxis), at(kSecondTriple));
            buffer->up_dot[offset] = -up_dot_second;
            buffer->up_dot[offset + 1u] = loadf(kCarCopy);
            buffer->car_copy_second[offset] = loadf(kCarCopy + 4u);
            buffer->car_copy_second[offset + 1u] = loadf(kCarCopy + 8u);
            buffer->f30[offset] = 0.0f;
            buffer->f30[offset + 1u] = 0.0f;
            buffer->f38[offset] = 0.0f;
            buffer->f38[offset + 1u] = 0.0f;
            buffer->f40[offset] = 0.0f;
            buffer->f40[offset + 1u] = 0.0f;
            put8(game, params + 0x42u, 0x80u);
            put8(game, params + 0x41u, 0x1Eu);
            const u32 word = step_random_state(game, random_state);
            const float sample = convert_bits_to_unit_float(game, word);
            put8(game, params + 0x40u, 1u);
            put_half(game, params + 0x44u, trunc_unsigned(hot::psp_mul(sample, kSampleScale)) + 0x708u);
            put_half(game, params + 0x46u, trunc_unsigned(reach));
            const Ptr<Object_088F4C70_buffer> buffer_after = self->buffer;
            const u32 used = buffer_after->offset;
            const u32 next = buffer_after + (used << 2);
            buffer_after->offset = used + u16_at(game, next + 4u);
            ++index;
        }
    }

    // The second entry: get_enabled_member_data answers the position, which goes into the command with its clock.
    const Ptr<Vector3> position = get_enabled_member_data(game, selector);
    if (position == 0u) {
        return;
    }
    const Ptr<Object_088F4C70_buffer> buffer = self->buffer;
    const u32 offset = buffer->offset;
    if (static_cast<u32>(offset + 0x13u) >= 0x101u) {
        return;
    }
    const u32 command = buffer + (offset << 2);
    buffer->command_code[offset] = 0x13u;
    if (command == (0u - 8u)) {
        return;
    }
    const u32 params = command + 8u;

    buffer->up_axis_first[offset + 1u] = loadf(kUpAxis);
    buffer->f18[offset] = loadf(kUpAxis + 4u);
    buffer->f18[offset + 1u] = loadf(kUpAxis + 8u);
    const float up_dot_second = dot_vector3(game, at(kUpAxis), at(kSecondTriple));
    buffer->up_dot[offset] = -up_dot_second;
    const Ptr<Vector3> direction = func_088A429C(game, selector);
    storef(kMoved, direction->x);
    storef(kMoved + 4u, direction->y);
    storef(kMoved + 8u, direction->z);
    const float dot = dot_vector3(game, at(kMoved), at(kCarCopy));
    const float twice_dot = dot + dot;
    storef(kScaled, loadf(kMoved));
    storef(kScaled + 4u, loadf(kMoved + 4u));
    storef(kScaled + 8u, loadf(kMoved + 8u));
    scale_vector3(game, at(kScaled), twice_dot);
    storef(kCombined, loadf(kScaled));
    storef(kCombined + 4u, loadf(kScaled + 4u));
    storef(kCombined + 8u, loadf(kScaled + 8u));
    subtract_vector3(game, at(kCombined), at(kCombined), at(kCarCopy));
    put_float(game, at(kVector + 4u), -loadf(kCombined + 4u));
    put_float(game, at(kVector), -loadf(kCombined));
    put_float(game, at(kVector + 8u), -loadf(kCombined + 8u));
    put(game, at(kPoint), 0u);
    put_float(game, at(kPoint + 4u), 1.0f);
    put(game, at(kPoint + 8u), 0u);
    set_rotation_between_vectors(game, at(kElementMatrix), at(kMoved), at(kPoint));
    func_08B4BAA8(game, at(kElementMatrix), at(kVector));
    // y is made positive and cut to half, or to the length of (x, z) if that is less
    float up = loadf(kVector + 4u);
    const float x = loadf(kVector);
    if (up < 0.0f) {
        up = -up;
        put_float(game, at(kVector + 4u), up);
    }
    const float across = std::sqrt(hot::psp_mul(x, x) + hot::psp_mul(loadf(kVector + 8u), loadf(kVector + 8u)));
    const float half_up = hot::psp_mul(up, kHalf);
    put_float(game, at(kVector + 4u), half_up);
    if (across < half_up) put_float(game, at(kVector + 4u), across);
    // made unit length, lifted a little, made unit length again
    const float length = std::sqrt(get_squared_length_vector3(game, at(kVector)));
    scale_vector3(game, at(kVector), 1.0f / length);
    const float lifted = loadf(kVector + 4u) + kLift;
    put_float(game, at(kVector + 4u), lifted);
    const float lifted_length = std::sqrt(get_squared_length_vector3(game, at(kVector)));
    scale_vector3(game, at(kVector), 1.0f / lifted_length);
    invert_quaternion(game, at(kElementMatrix));
    func_08B4BAA8(game, at(kElementMatrix), at(kVector));
    const float car_length_squared = dot_vector3(game, at(kCarCopy), at(kCarCopy));
    scale_vector3(game, at(kVector), hot::psp_mul(std::sqrt(car_length_squared), kHalf));

    const float base_y = loadf(kVector + 4u);
    const u32 word = step_random_state(game, address_of(self->random_state));
    const float sample = convert_bits_to_unit_float(game, word);
    const float advance = base_y + hot::psp_mul(sample, kAdvancePerSample);
    put_float(game, at(kVector + 4u), advance);
    buffer->up_dot[offset + 1u] = loadf(kVector);
    buffer->car_copy_second[offset] = advance;
    buffer->car_copy_second[offset + 1u] = loadf(kVector + 8u);

    // two short vectors, along z and then along x, turned by the element's matrix
    put_float(game, at(kAimMatrix + 8u), kJitterEnd);
    put_float(game, at(kAimMatrix), 0.0f);
    put_float(game, at(kAimMatrix + 4u), 0.0f);
    func_08B4BAA8(game, at(kElementMatrix), at(kAimMatrix));
    buffer->f30[offset] = loadf(kAimMatrix);
    buffer->f30[offset + 1u] = loadf(kAimMatrix + 4u);
    buffer->f38[offset] = loadf(kAimMatrix + 8u);
    put_float(game, at(kAimMatrix), kSideLength);
    put_float(game, at(kAimMatrix + 8u), 0.0f);
    put_float(game, at(kAimMatrix + 4u), 0.0f);
    func_08B4BAA8(game, at(kElementMatrix), at(kAimMatrix));
    buffer->f38[offset + 1u] = loadf(kAimMatrix);
    buffer->f40[offset] = loadf(kAimMatrix + 4u);
    buffer->f40[offset + 1u] = loadf(kAimMatrix + 8u);

    buffer->point[offset] = position->x;
    buffer->point[offset + 1u] = position->y;
    const float position_z = position->z;
    buffer->up_axis_first[offset] = position_z;
    const float clock_now = func_088A42A8(game, selector);

    // The clock in units of ten million gives the two bytes and the term added to the second half word.
    const s32 units_past_first = gt::trunc_word(((clock_now - kClockUnit) / kClockUnit));
    u32 first_byte;
    if (units_past_first > 0) {
        const u32 low_byte = static_cast<u32>(units_past_first) & 0xFFu;
        first_byte = 0x18u;
        if (units_past_first < 0x19) first_byte = low_byte;
    } else {
        first_byte = 1u;
    }
    const s32 units = gt::trunc_word((clock_now / kClockUnit));
    u32 squared_term = 0x640u;
    u32 capped_units = 0x28u;
    if (units < 0x29) {
        const u32 units_squared = static_cast<u32>(units) * static_cast<u32>(units);
        capped_units = static_cast<u32>(static_cast<s32>(static_cast<s8>(units)));  // the low byte of `units`, not of its square
        squared_term = units_squared;
    }
    put8(game, params + 0x40u, first_byte);
    put8(game, params + 0x41u, capped_units + 0x1Eu);

    put8(game, params + 0x42u, 0x80u);
    const u32 last_word = step_random_state(game, address_of(self->random_state));
    const float last_sample = convert_bits_to_unit_float(game, last_word);
    put_half(game, params + 0x44u, trunc_unsigned(hot::psp_mul(last_sample, kSampleScale)) + 0x7D0u);
    put_half(game, params + 0x46u, trunc_unsigned(std::fabs(hot::psp_mul(duration, kDurationScale))) + squared_term);

    const Ptr<Object_088F4C70_buffer> buffer_after = self->buffer;
    const u32 used = buffer_after->offset;
    const u32 next = buffer_after + (used << 2);
    buffer_after->offset = used + u16_at(game, next + 4u);
}

} // namespace gt::game
