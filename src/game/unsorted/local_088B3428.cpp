// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void pool_construct_once(Game &game) {
    constexpr u32 kPoolGuard = &g_pool_state_is_ready;
    constexpr u32 kPool = &g_pool_state;
    if (u8_at(game, kPoolGuard) != 0u) return;
    if (static_cast<u32>(cxa_guard_acquire(game, kPoolGuard)) == 0u) return;
    put(game, kPool + 0x18u, 0x1001u);
    put(game, kPool + 0xCu, &g_pool_list_sentinel);
    put(game, kPool + 0x10u, 0u);
    put(game, kPool + 4u, 0u);
    put(game, kPool + 8u, 0u);
    put(game, kPool + 0x14u, &g_pool_list_sentinel);
    put(game, kPool + 0x1Cu, 0u);
    put(game, kPool + 0x20u, 0u);
    put(game, kPool + 0x24u, 0u);
    put(game, kPool, 0u);
    cxa_guard_release(game, kPoolGuard);
    libc_atexit(game, 0x088B276Cu);
}

void pool_free_block(Game &game, u32 block, u32 rover) {
    constexpr u32 kPool = &g_pool_state;
    u32 prev = rover;
    for (;;) {
        const u32 next = word(game, prev);
        if (prev < block && block < next) break;
        if (!(prev < next) && (prev < block || block < next)) break;
        prev = next;
    }
    put(game, kPool + 0x20u, word(game, kPool + 0x20u) - word(game, block + 4u));
    const u32 size = word(game, block + 4u);
    const u32 next = word(game, prev);
    if (block + (size << 3) != next) {
        put(game, block, next);
    } else {
        const u32 next_size = word(game, next + 4u);
        const u32 next_next = word(game, next);
        put(game, block + 4u, size + next_size);
        put(game, block, next_next);
    }
    const u32 prev_size = word(game, prev + 4u);
    if (block != prev + (prev_size << 3)) {
        put(game, prev, block);
    } else {
        const u32 block_size = word(game, block + 4u);
        const u32 block_next = word(game, block);
        put(game, prev + 4u, prev_size + block_size);
        put(game, prev, block_next);
    }
    put(game, kPool + 0x14u, prev);
}

void string_release(Game &game, u32 data) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    const u32 rep = data - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

float own_call_float(Game &game, u32 target, std::initializer_list<u32> arguments, float f12) {
    return call_address(game, target, arguments, {f12}).f0;
}

// --- the conditional copy assignment (0x08A5BAD8 / 0x08A76F20 / 0x08A76AA0 / 0x08A5B9EC) ---
// a0 = the destination holder, a1 = the source holder. The source word at +0 is the object: null moves null into the
// destination and answers 1. Otherwise `accessor(a0, 0)` builds a handle, 0x08A76F20(object, handle) answers whether
// the source's object can be adopted (non-zero: 0x08A5BAD8(destination, source word) and 1), and the fallback builds
// a temporary at sp (0x08A76AA0), moves its word into the destination when it is not null (answering 1) and releases
// it (0x08A5B9EC). v0 = the flag the original keeps in s3.
u32 assign_from_holder(Game &game, u32 destination, u32 source, u32 accessor) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, destination, 0u);
        low_word_before(game, 1u); return 1u;
    }
    const u32 handle = call_address(game, accessor, {destination, 0u}).v0;
    if (gt_game_isInstanceOf(game, object, handle) != 0u) {
        gt_core_holder_reset(game, destination, word(game, source));
        return 1u;
    }
    // 08A76AA0 sets its own a1 (lui a1, 0x08CF6ED8): the original leaves the previous callee's a1, which it ignores.
    Holder_make_empty(game, address_of(local_0));
    u32 moved = 0u;
    if (local_0 != 0u) {
        gt_core_holder_reset(game, destination, local_0);
        moved = 1u;
    }
    gt_core_holder_destroy(game, &local_0);
    return moved;
}

} // namespace

// 0x088B3428 (this = a0, x = a1, y = a2): this[0] = 0x08CC30D0, this[1] = 0; the pool (built once) lends and takes back one 16-byte unit
// (a first-fit search of its free list, growing it with a new chunk when nothing fits), then this[1] = a new 0x338-byte object
// built by construct_embedded_pool_object(object, x, y). v0 = that call's.
GT_FUNCTION(0x088B3428u, Class_08CC30D0_construct, Word, (Game &game, Ptr<Object_088984E4> self, u32 x, u32 y)) {
    constexpr u32 kPool = &g_pool_state;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB13D4_2, local_0, 0u);
    self->method_table = pointer_cast<Object_08898570_vtable>(methods_08CC30D0);
    self->member = 0u;
    pool_construct_once(game);
    u32 payload = 0u;
    Ptr<Object_088B3428_rover> rover = word(game, kPool + 0x14u);
    for (;;) {
        u32 block = rover->block;
        const u32 size = word(game, block + 4u);
        if (size >= 2u) {
            if (size == 2u) {
                rover->block = word(game, block);
            } else {
                put(game, block + 4u, size - 2u);
                block += (size - 2u) << 3;
                put(game, block + 4u, 2u);
            }
            put(game, kPool + 0x14u, rover);
            const u32 used = word(game, kPool + 0x20u) + 2u;
            const u32 peak = word(game, kPool + 0x24u);
            put(game, kPool + 0x20u, used);
            if (peak < used) put(game, kPool + 0x24u, used);
            payload = block + 8u;
            break;
        }
        if (word(game, kPool + 0x14u) != block) {
            rover = block;
            continue;
        }
        // Nothing fits after a whole turn of the free list: a new chunk, at least 2 units.
        u32 units = word(game, kPool + 0x18u);
        u32 bytes = units << 3;
        if (units < 3u) {
            units = 2u;
            bytes = 0x10u;
        }
        const u32 chunk = allocate_aligned_with_retry(game, 0x10u, bytes);
        local_0.f0 = chunk;
        if (chunk == 0u) {
            payload = 0u;
            break;
        }
        const u32 next_units = word(game, kPool + 0x18u);
        const Ptr<Object_088B3428_begin> begin = word(game, kPool + 4u);
        const u32 end = word(game, kPool + 8u);
        put(game, kPool + 0x18u, next_units + (next_units >> 1));
        if (begin == end) {
            insert_word_with_malloc_growth(game, kPool, pointer_cast<Object_08BB13D4_1>(begin), &local_0);
        } else {
            if (begin != 0u) begin->chunk = chunk;
            put(game, kPool + 4u, word(game, kPool + 4u) + 4u);
        }
        const Ptr<Object_088B3428_chunk_again> chunk_again = local_0.f0;
        put(game, kPool + 0x1Cu, units + word(game, kPool + 0x1Cu));
        chunk_again->units = units;
        put(game, kPool + 0x20u, units + word(game, kPool + 0x20u));
        if (chunk_again + 8u != 0u) pool_free_block(game, chunk_again, word(game, kPool + 0x14u));
        rover = word(game, kPool + 0x14u);
        payload = 0u;
        if (rover == 0u) break;
    }
    pool_construct_once(game);
    if (payload != 0u) pool_free_block(game, payload - 8u, word(game, kPool + 0x14u));
    const Ptr<Object_088B16E0> object = static_cast<u32>(operator_new(game, 0x338u));
    const u32 result = construct_embedded_pool_object(game, object, x, y);
    self->member = object;
    return result;
}

// A float score of the car `self`, from its state and params->f0 / params->f4: func_08949A08 / get_value_by_type give the time term, get_slot_by_row_and_column two records
// (kinds 0 and 2), func_08946C58 / evaluate_curve_at the curves of each record and sqrt_or_zero is a power-like function. Returns the score times 0.8.
GT_FUNCTION(0x08948D04u, compute_performance_score, Float, (Game &game, Ptr<CarRecord> self, Ptr<Object_08948D04_1> params)) {
    GT_FRAME(0x50u);
    const float base_time = params->base_time;
    func_08949A08(game, self);
    const float time_term = get_value_by_type(game, address_of(self->vehicle_state));
    const float raised_1400 = hot::psp_mul(self->drag_factor - float_of(0x3ECCCCCDu), float_of(0x3ECCCCCDu)) + float_of(0x3ECCCCCDu);
    const float average_1404 = hot::psp_mul(self->axle_drag[0u] + self->axle_drag[1u], 0.5f);
    const float below_limit = static_cast<float>(self->limit_value - 0x41A);
    const float average_1350 = hot::psp_mul(self->f1350[0u] + self->f1350[1u], 0.5f);
    const bool negative = below_limit < 0.0f;
    const float total_time = base_time + time_term;
    const float balance_factor = average_1404 - raised_1400 + 1.0f;
    float weight = average_1350;
    if (negative) {
        float boost = hot::psp_mul(below_limit, below_limit) / float_of(0x480D0400u) + float_of(0x3F59999Au);
        if (boost < 1.0f) boost = 1.0f;
        weight = hot::psp_mul(weight, boost);
    }
    if (self->aid_mode == 7u) {
        const float ratio_factor = self->ride_force / self->weight + 1.0f;
        weight = hot::psp_mul(weight, ratio_factor);
    }
    const Ptr<Object_08948D04_record_a> record_a = get_slot_by_row_and_column(game, self, 0u, 0u);
    const Ptr<Object_08948D04_record_b> record_b = get_slot_by_row_and_column(game, self, 2u, 0u);
    const float added_scale = float_of(0x451C4002u);
    const float first_sum = self->axle_track[0u] + hot::psp_mul(self->axle_drag[0u], added_scale);
    const float second_sum = self->axle_track[1u] + hot::psp_mul(self->axle_drag[1u], added_scale);
    const float first_factor = record_a->first_factor;
    const float second_factor = record_b->second_factor;
    const float first_load = hot::psp_mul(first_sum, 0.5f) + self->axles[0u].maximum;
    const float mixed = hot::psp_mul(first_factor, self->axle_shares[1u]) + hot::psp_mul(second_factor, self->axle_shares[0u]);
    const float second_load = hot::psp_mul(second_sum, 0.5f) + self->axles[1u].maximum;
    const float first_scaled = hot::psp_mul(first_factor, self->f1350[0u]);
    const float second_scaled = hot::psp_mul(second_factor, self->f1350[1u]);
    const float scaled_mixed = hot::psp_mul(mixed, float_of(0x3F308D3Du));
    const float first_curve_input = own_call_float(game, 0x08946C58u, {self, 0u}, first_load);
    const float second_curve_input = own_call_float(game, 0x08946C58u, {self, 2u}, second_load);
    const float first_curve = own_call_float(game, 0x089467ACu, {record_a + 0x224u}, first_curve_input);
    const float second_curve = own_call_float(game, 0x089467ACu, {record_b + 0x224u}, second_curve_input);
    const float second_gain = hot::psp_mul(second_scaled, second_curve);
    const float first_gain = hot::psp_mul(first_scaled, first_curve);
    const u32 mode = self->vehicle_state.drivetrain_type;
    const float second_product = hot::psp_mul(second_load, second_gain);
    const float first_product = hot::psp_mul(first_load, first_gain);
    const float second_capacity = second_product + second_product;
    const float first_capacity = first_product + first_product;
    const float speed_scale = float_of(0x40FAE148u);
    float first_demand;
    float second_demand;
    if (mode == 0u) {
        second_demand = hot::psp_mul(total_time, speed_scale);
        first_demand = 0.0f;
    } else if (mode == 1u) {
        first_demand = hot::psp_mul(total_time, speed_scale);
        second_demand = 0.0f;
    } else {
        second_demand = hot::psp_mul(hot::psp_mul(total_time, 0.5f), speed_scale);
        first_demand = second_demand;
    }
    float first_spare_squared = hot::psp_mul(first_capacity, first_capacity) - hot::psp_mul(first_demand, first_demand);
    float second_spare_squared = hot::psp_mul(second_capacity, second_capacity) - hot::psp_mul(second_demand, second_demand);
    if (first_spare_squared < 0.0f) first_spare_squared = 0.0f;
    if (second_spare_squared < 0.0f) second_spare_squared = 0.0f;
    const float first_spare = own_call_float(game, 0x08B49D7Cu, {}, first_spare_squared);
    const float second_spare = own_call_float(game, 0x08B49D7Cu, {}, second_spare_squared);
    float first_share = first_spare / first_capacity;
    const float least_share = float_of(0x3DCCCCCDu);
    float second_share = second_spare / second_capacity;
    if (first_share < least_share) first_share = least_share;
    if (second_share < least_share) second_share = least_share;
    const float grip = hot::psp_mul(hot::psp_mul(first_share, first_scaled) + hot::psp_mul(second_share, second_scaled), 0.5f);
    const float first_power = own_call_float(game, 0x08B49D7Cu, {}, float_of(0x3F866666u));
    const float second_power = own_call_float(game, 0x08B49D7Cu, {}, hot::psp_mul(first_power, float_of(0x3F8D1EB7u)));
    const float third_power = own_call_float(game, 0x08B49D7Cu, {}, second_power);
    const float power_excess = third_power - 1.0f;
    const float value_68 = self->mass;
    const float param_4 = params->f4;
    const float scaled_excess = hot::psp_mul(power_excess, float_of(0x41E80000u));
    const float mixed_excess = scaled_mixed - 1.0f;
    const float root_param = std::sqrt(param_4);
    const float root_68 = std::sqrt(value_68);
    const float correction = hot::psp_mul(scaled_excess, mixed_excess) + 1.0f;
    const float corrected_grip = hot::psp_mul(grip, correction);
    const float grip_squared = hot::psp_mul(corrected_grip, corrected_grip);
    const float timed = hot::psp_mul(total_time, hot::psp_mul(total_time, grip_squared));
    const float numerator = hot::psp_mul(timed, root_param);
    const float denominator = hot::psp_mul(value_68, root_68);
    const float balanced = hot::psp_mul(balance_factor, numerator / denominator);
    const float weighted = hot::psp_mul(weight, balanced);
    const float eighth_root = std::sqrt(std::sqrt(std::sqrt(weighted)));
    const float score = eighth_root / float_of(0x40200000u);
    return hot::psp_mul(score, float_of(0x3F4CCCCDu));
}

// 0x089861BC (this = a0, cursor = object: object[0] = the text pointer): parses `#<digits> "<text>"`. Leading white space is skipped, '#' must follow, then
// white space and a digit; the digits are collected in a string (sp + 8), converted with func_08B77BFC into this[3], white space is skipped again and a
// '"' must follow; the quoted text goes into the string again (an unterminated quote answers 0). A text equal (gt_libc_memcmp compare, length
// difference when equal prefixes) to the constant at 0x08CA3958 (built with String_from_text) is not copied into this[1]; the text always goes to this[2]
// (String_assign). v0 = 1 when the whole form parsed, else 0 (the string temporaries released on every path).
GT_FUNCTION(0x089861BCu, parse_numbered_quoted_text, Void, (Game &game, Ptr<Object_08970758_1> self, Ptr<Object_089861BC_1> object)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, holder, 8u);
    u32 cursor = object->cursor;
    s32 c;
    do {
        c = *Ptr<s8>{cursor};
        ++cursor;
    } while ((c == 0x20 || c == 0x0C || c == 0x0A || c == 0x0D || c == 0x09 || c == 0x0B));
    if (c != 0x23) {
        return;
    }
    do {
        c = *Ptr<s8>{cursor};
        ++cursor;
    } while ((c == 0x20 || c == 0x0C || c == 0x0A || c == 0x0D || c == 0x09 || c == 0x0B));
    if (static_cast<u32>(c - 0x30) >= 10u) {
        return;
    }
    holder = kEmptyStringRep + 0xCu;
    u32 next;  // s2: the address after the character at `cursor`
    for (;;) {
        {
            u32 ch = static_cast<u32>(c);
            const u32 data = holder;
            const Ptr<Object_089861BC_rep> rep = data - 0xCu;
            const u32 new_length = rep->f0 + 1u;
            if (rep->f4 < new_length || static_cast<s32>(rep->f8) > 0) {
                reserve_byte_string_capacity(game, &holder, new_length);
            }
            const u32 current = holder;
            put8(game, current + word(game, current - 0xCu), static_cast<u8>(ch));
            const Ptr<u8> settled = holder;
            put(game, settled - 4u, 0u);
            put(game, settled - 0xCu, new_length);
            settled[new_length] = 0u;
        }
        next = cursor + 1u;
        c = *Ptr<s8>{cursor};
        if (c == 0) {
            // The number ended the text: nothing to convert.
            string_release(game, holder);
            return;
        }
        if (static_cast<u32>(c - 0x30) >= 10u) break;
        cursor = next;
    }
    // A non-digit follows: the digits become the number this[3].
    const u32 number = func_08B77BFC(game, holder);
    self->line_number = number;
    const Ptr<Object_089861BC_digits_rep> digits_rep = holder - 0xCu;
    if (digits_rep != kEmptyStringRep) {
        if (static_cast<s32>(exchange_and_add(game, address_of(digits_rep->reference_count), 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, digits_rep);
        }
    }
    c = *Ptr<s8>{cursor};
    for (;;) {
        const bool space = (c == 0x20 || c == 0x0C || c == 0x0A || c == 0x0D || c == 0x09 || c == 0x0B);
        cursor = next;
        if (!space) break;
        ++next;
        c = *Ptr<s8>{cursor};
    }
    if (c != 0x22) {
        return;
    }
    holder = kEmptyStringRep + 0xCu;
    // `next` is the address of the first text byte, the loop reads on from the one after it.
    u32 text_cursor = next + 1u;
    s32 first = *Ptr<s8>{next};
    bool closed = false;
    if (first == 0) {
        // no text at all: the string (empty) is released below, answer 0
    } else {
        s32 ch = first;
        for (;;) {
            if (ch == 0x22) {
                closed = true;
                break;
            }
            {
                u32 ch_given = static_cast<u32>(ch);
                const u32 data = holder;
                const Ptr<Object_089861BC_rep_v2> rep = data - 0xCu;
                const u32 new_length = rep->f0 + 1u;
                if (rep->f4 < new_length || static_cast<s32>(rep->f8) > 0) {
                    reserve_byte_string_capacity(game, &holder, new_length);
                }
                const u32 current = holder;
                put8(game, current + word(game, current - 0xCu), static_cast<u8>(ch_given));
                const Ptr<u8> settled = holder;
                put(game, settled - 4u, 0u);
                put(game, settled - 0xCu, new_length);
                settled[new_length] = 0u;
            }
            ch = *Ptr<s8>{text_cursor};
            ++text_cursor;
            if (ch == 0) break;
        }
    }
    if (closed) {
        String_from_text(game, frame.at(4), text_08CA3958, frame.at(2));
        const Ptr<Object_08838DA8_1> parsed = holder;
        const Ptr<Object_08838DA8_1> constant = word(game, frame.at(4));
        const u32 parsed_length = word(game, parsed - 0xCu);
        const u32 constant_rep = constant - 0xCu;
        const u32 constant_length = word(game, constant - 0xCu);
        put(game, frame.at(0xC), parsed_length);
        const Ptr<Object_089861BC_limit_at_> limit_at = constant_length < parsed_length ? frame.at(0x10) : frame.at(0xC);
        put(game, frame.at(0x10), constant_length);
        u32 result = parsed_length - constant_length;
        const u32 compared = gt_libc_memcmp(game, parsed, constant, limit_at->length);
        if (compared != 0u) result = compared;
        if (constant_rep != kEmptyStringRep) {
            if (static_cast<s32>(exchange_and_add(game, constant - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, constant_rep);
            }
        }
        if (result == 0u) String_assign(game, &holder, address_of(self->directory));
        String_assign(game, self + 8u, &holder);
        result = 1u;
    }
    const u32 final_data = holder;
    const u32 final_rep = final_data - 0xCu;
    if (final_rep != kEmptyStringRep) {
        if (static_cast<s32>(exchange_and_add(game, final_data - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, final_rep);
        }
    }
}

// --- the conditional copy assignments, one per accessor ---
GT_FUNCTION(0x0899AEA0u, mScrollArea_take_or_empty, Word, (Game &game, u32 destination, Ptr<Object_0899AEA0_1> source)) {
    return assign_from_holder(game, destination, source, 0x0899A8F8u);
}

} // namespace gt::game
