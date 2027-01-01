// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CE3.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 stride_280(u32 i) {
    const u32 times_40 = (i << 3) + (i << 5);
    return (times_40 << 3) - times_40;
}

void init_static_float(Game &game, u32 guard, u32 value_address, u32 value_bits) {
    if (s8_at(game, guard) != 0) return;
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    put(game, value_address, value_bits);
    cxa_guard_release(game, guard);
}

void add_reference(Game &game, u32 control) {
    if (control != 0u) put(game, control + 4u, word(game, control + 4u) + 1u);
}

u32 release_reference(Game &game, u32 control) {
    const u32 uses = word(game, control + 4u);
    put(game, control + 4u, uses - 1u);
    if (uses != 1u) return 1u;
    call_pointer(game, word(game, word(game, control) + 8u), {control});
    const u32 weak = word(game, control + 8u);
    put(game, control + 8u, weak - 1u);
    if (weak != 1u) return 1u;
    return call_pointer(game, word(game, word(game, control) + 0xCu), {control}).v0;
}

void assign_reference(Game &game, u32 slot, u32 control) {
    if (word(game, slot) == control) return;
    add_reference(game, control);
    const u32 old = word(game, slot);
    if (old != 0u) release_reference(game, old);
    put(game, slot, control);
}

} // namespace

// A clamped steering-like value from the wheel set (object +4 -> pair of objects at +0/+4), the input's floats (+0, +4, +8, +0xC) and local-static
// limits; the result is clamped to +-the float at +0x78 of the first object of the pair. Stores a 0..1 ratio through `out` when it saturates.
GT_FUNCTION(0x088BE248u, compute_steering_angle, Float, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Vector4> input, Ptr<float> out)) {
    GT_FRAME(0x60u);
    const u32 stack = frame.at(0u);
    init_static_float(game, data_steering_angle_init_3, &g_steering_limit, 0x3F490FDBu);
    init_static_float(game, data_steering_angle_init_2, &g_08CE30B4, 0x3F060A92u);
    const Ptr<Object_088BC9A8> pair = address_of(self->f4);
    const Ptr<Object_088BB57C> extra = self->state;
    const float lean = pair->scale_object->limit;
    s32 sign = 1;
    float value = 0.0f;
    bool skip_all = false; // |lean| small: the result is the clamp of 0
    if (float_of(0x3F0E38E4u) < lean) {
        sign = 1;
    } else if (!(lean < float_of(0xBF0E38E4u))) {
        skip_all = true;
    } else {
        sign = -1;
    }
    if (!skip_all) {
        if (bits(input->w) == 1u) {
            float average_fB8 = 0.0f;
            u32 entries = 0;
            for (u32 i = 0; i < 4u; ++i) {
                if (i >= 2u) continue;
                const Ptr<Object_088BC31C_scale_object> second = pair->scale_object;
                const u32 kind = u8_at(game, second + stride_280(i) + 0x159u);
                const Ptr<Object_088BE248_r> entry = get_slot_by_row_and_column(game, pair->car_record, i, kind);
                ++entries;
                average_fB8 = average_fB8 + entry->steering_angle;
            }
            if (entries != 0u) average_fB8 = average_fB8 / static_cast<float>(static_cast<s32>(entries));
            const Ptr<Object_088BC31C_scale_object> second = pair->scale_object;
            float sum = 0.0f;
            u32 counted = 0;
            for (u32 i = 0; i < 4u; ++i) {
                if (i >= 2u) continue;
                sum = sum + float_at(game, second + stride_280(i) + 0x98u);
                ++counted;
            }
            float offset = 0.0f;
            if (counted != 0u) offset = sum / static_cast<float>(static_cast<s32>(counted)) + offset;
            float amount = 0.0f;
            if (extra->mode != 0u || extra->f6D != 0u) {
                const float steer = input->z;
                amount = average_fB8;
                if (!(float_of(0x3FB2B8C2u) < steer)) {
                    if (steer < float_of(0xBFB2B8C2u)) amount = -average_fB8;
                    else amount = 0.0f;
                }
            }
            if (amount != 0.0f) {
                value = amount + offset;
            } else {
                const float second_y = second->second_y, second_x = second->second_x;
                const float input_x = input->x, input_y = input->y;
                const float second_squared = hot::psp_mul(second_x, second_x) + hot::psp_mul(second_y, second_y);
                const float input_squared = hot::psp_mul(input_x, input_x) + hot::psp_mul(input_y, input_y);
                const float second_length = sqrt_or_zero(game, second_squared);
                const Ptr<Object_088BC31C_scale_object> after_length = pair->scale_object;
                float minus_sine;
                if (second_length < float_of(0x3FB1C71Du)) {
                    compute_sine_cosine(game, stack + 8u, stack + 0xCu, after_length->angle);
                    const float sine = float_at(game, stack + 8u);
                    const float cosine = float_at(game, stack + 0xCu);
                    minus_sine = -sine;
                    put_float(game, stack + 4u, cosine);
                    put_float(game, stack, minus_sine);
                } else {
                    const float minus_x = -after_length->second_x;
                    const float y = after_length->second_y;
                    const float angle = compute_arctangent2(game, minus_x, y);
                    compute_sine_cosine(game, stack, stack + 4u, angle);
                    minus_sine = -float_at(game, stack);
                    put_float(game, stack, minus_sine);
                }
                const float y_part = hot::psp_mul(input->y, minus_sine);
                const float raw_x = input->x;
                const Ptr<Object_088BC31C_scale_object> current = pair->scale_object;
                const float minus_twice_length = hot::psp_mul(second_length, float_of(0xC0000000u));
                const float x_part = hot::psp_mul(raw_x, float_at(game, stack + 4u));
                const float lean_now = current->limit;
                const float across = x_part - y_part;
                float rate = hot::psp_mul(across, minus_twice_length) / input_squared;
                if (lean_now < 0.0f) rate = -rate;
                const Ptr<Object_088BB4B8_1> switch_object = self->settings;
                const Ptr<Object_088BB664_1> gain_object = self->point;
                const float threshold = current->vector_y;
                float gain = gain_object->gain;
                if (switch_object->f2 != 0u) {
                    const float difference = current->steering_angle - average_fB8;
                    float share = -difference / average_fB8;
                    bool check_direction = true;
                    if (1.0f < share) {
                        share = 1.0f;
                        gain = hot::psp_mul(gain, share);
                        check_direction = false;
                    } else if (share < -1.0f) {
                        share = -1.0f;
                    } else if (!(share < 0.0f)) {
                        gain = hot::psp_mul(gain, share);
                        check_direction = false;
                    }
                    if (check_direction) {
                        const float direction = hot::psp_mul(across, extra->direction);
                        if (!(0.0f <= direction)) {
                            gain = hot::psp_mul(gain, share);
                        } else {
                            share = 1.0f;
                            gain = hot::psp_mul(gain, share);
                        }
                    }
                }
                value = amount + offset; // the value the paths that leave early use
                if (0.0f < rate) {
                    if (threshold < rate) {
                        const float excess = rate - threshold;
                        amount = amount + hot::psp_mul(gain, excess);
                        value = amount + offset;
                        if (average_fB8 < amount) {
                            *out = amount / average_fB8;
                            const u32 kind = func_088B1A0C(game, self->f0);
                            if (!(kind - 2u < 2u)) amount = average_fB8;
                            value = amount + offset;
                        }
                    }
                } else if (rate < 0.0f && rate < threshold) {
                    const float shortfall = threshold - rate;
                    const float lowest = -average_fB8;
                    amount = amount - hot::psp_mul(gain, shortfall);
                    value = amount + offset;
                    if (amount < lowest) {
                        *out = (-amount) / average_fB8;
                        const u32 kind = func_088B1A0C(game, self->f0);
                        if (!(kind - 2u < 2u)) amount = lowest;
                        value = amount + offset;
                    }
                }
            }
            const float limit = g_steering_limit;
            if (limit < value) {
                value = limit;
            } else {
                const float negative_limit = -limit;
                if (value < negative_limit) value = negative_limit;
            }
        } else {
            init_static_float(game, data_steering_angle_init_1, &g_steering_full_input, 0x3EB2B8C2u);
            const float full_input = g_steering_full_input;
            value = input->z;
            if (value < -full_input) {
                value = -g_08CE30B4;
            } else if (full_input < value) {
                value = g_08CE30B4;
            } else {
                const float ratio = g_08CE30B4 / full_input;
                value = hot::psp_mul(value, ratio);
            }
        }
        if (sign == -1) value = -value;
    }
    const float bound = pair->car_record->max_steering_angle;
    float result = bound;
    if (!(bound < value)) {
        result = -bound;
        if (!(value < result)) result = value;
    }
    return result;
}

// 0x08B8F81C (a0 = vector of 16-byte records {raw, shared, raw, shared}, a1 = position, a2 = record): insert one record at
// the position. With room left the tail moves up one record (copy-assign, shifting from the end) and the new record is
// assigned in; when full a new buffer of twice the size is allocated and the ranges copied around the new record.
GT_FUNCTION(0x08B8F81Cu, insert_shared_record, Void, (Game &game, Ptr<Object_08B8F81C> vector, Ptr<Object_08B8F81C_1> position, Ptr<Object_08B8F81C_2> value)) {
    constexpr u32 kMaxRecords = (0x0FFFu << 16) | 0xFFFFu;
    GT_FRAME(0x60u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08B8F81C_end> end = vector->end;
    if (end == vector->capacity) {
        // Full: grow.
        const Ptr<Object_08B8F680> begin = vector->f0;
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
        if (size == kMaxRecords) throw_length_error(game, text_08C9F5E8);
        u32 capacity = 1u;
        Ptr<Object_08B8F680> buffer = 0u;
        bool allocate = true;
        if (size != 0u) {
            capacity = size * 2u;
            if (!(capacity < size)) {
                if (capacity == 0u) allocate = false;
            } else {
                capacity = kMaxRecords;
            }
        }
        u32 bytes = 0u;
        if (allocate) {
            bytes = capacity << 4;
            buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        Ptr<Object_08B8F81C_first> first = uninitialized_copy_shared_entries(game, vector->f0, position, buffer);
        if (first != 0u) {
            first->f0 = value->f0;
            const u32 shared_a = value->shared_a;
            first->shared_a = shared_a;
            add_reference(game, shared_a);
            first->f8 = value->f8;
            const u32 shared_b = value->shared_b;
            first->shared_b = shared_b;
            add_reference(game, shared_b);
        }
        const Ptr<Object_08B8F81C_end> tail_end = uninitialized_copy_shared_entries(game, position, vector->end, address_of(first->f10));
        const Ptr<Object_08B8F680> old_begin = vector->f0;
        destroy_shared_entry_range(game, old_begin, vector->end, sp);
        if (vector->f0 != 0u) gt_libc_free(game, vector->f0);
        vector->capacity = buffer + bytes;
        vector->end = tail_end;
        vector->f0 = buffer;
        return;
    }
    if (end != 0u) {
        const Ptr<Object_08B8F81C_last> last = end - 0x10u;
        end->f0 = last->f0;
        const u32 shared_a = last->shared_a;
        end->shared_a = shared_a;
        add_reference(game, shared_a);
        end->f8 = last->f8;
        const u32 shared_b = last->shared_b;
        end->shared_b = shared_b;
        add_reference(game, shared_b);
    }
    vector->end = vector->end + 0x10u;
    // The temporary copy of the record (a use taken of each shared part).
    const u32 temp_raw_a = value->f0;
    const u32 temp_shared_a = value->shared_a;
    put(game, sp + 0x14u, temp_shared_a);
    put(game, sp + 0x10u, temp_raw_a);
    add_reference(game, temp_shared_a);
    const u32 temp_shared_b = value->shared_b;
    put(game, sp + 0x1Cu, temp_shared_b);
    const u32 temp_raw_b = value->f8;
    put(game, sp + 0x18u, temp_raw_b);
    add_reference(game, temp_shared_b);
    const Ptr<Object_08B8F81C_end> new_end = vector->end;
    Ptr<Object_08B8F81C_source> source_end = new_end - 0x20u; // s5
    const s32 count = static_cast<s32>(source_end - position) >> 4;
    put(game, sp + 0x20u, static_cast<u32>(count));
    if (count > 0) {
        u32 destination = new_end - 0x10u;
        Ptr<Object_08B8F81C_source> source = source_end - 0x10u;
        for (s32 done = 0; done != count; ++done) {
            const u32 raw = source->raw_value;
            destination -= 0x10u;
            Ptr<Object_08B8F81C_destination>(destination)->f0 = raw;
            source_end = source;
            assign_reference(game, destination + 4u, source->shared_a);
            Ptr<Object_08B8F81C_destination>(destination)->f8 = source->f8;
            assign_reference(game, destination + 0xCu, source->shared_b);
            source = source_end - 0x10u;
        }
    }
    position->f0 = word(game, sp + 0x10u);
    assign_reference(game, position + 4u, word(game, sp + 0x14u));
    position->f8 = word(game, sp + 0x18u);
    assign_reference(game, position + 0xCu, word(game, sp + 0x1Cu));
    const Ptr<Object_08B8F81C_shared_a_v3> shared_b = word(game, sp + 0x1Cu);
    if (shared_b != 0u) release_reference(game, shared_b);
    const Ptr<Object_08B8F81C_shared_a_v3> shared_a = word(game, sp + 0x14u);
    if (shared_a != 0u) release_reference(game, shared_a);
}

} // namespace gt::game
