// Structured rewrites of functions from 08941784 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0, a1, a2 are three float outputs; f12 = c, f13 = a, f14 = d, f15 = b. Zeroes the outputs, then when a, b, c, d are non-zero,
// d > c, b > a, A = a*d - b*c > 0 and N = d*a*a - c*b*b <= 0 writes a2 = H(q), a0 = -(p*p)/q and a1 = -H(q)*H(p*p/q)
// with p = N/(2A), q = a*b*(b-a)/A and H = 0x08B49D7C (f12 in, f0 out).
GT_FUNCTION(0x08941784u, solve_curve_coefficients, Void, (Game &game, Ptr<float> out0, Ptr<float> out1, Ptr<float> out2, float c, float a, float d, float b)) {
    GT_FRAME(0x20u);
    *out2 = 0.0f;
    *out1 = 0.0f;
    if (a == 0.0f) {
        *out0 = 0.0f;
        return;
    }
    *out0 = 0.0f;
    if (b == 0.0f || c == 0.0f || d == 0.0f) return;
    if (d <= c) return;
    const float determinant = psp_mul(a, d) - psp_mul(b, c);
    if (b <= a) return;
    if (determinant <= 0.0f) return;
    const float numerator = psp_mul(d, psp_mul(a, a)) - psp_mul(c, psp_mul(b, b));
    if (0.0f < numerator) return;
    const float twice = determinant + determinant;
    const float p = numerator / twice;
    const float q = psp_mul(psp_mul(a, b), b - a) / determinant;
    const float p2 = psp_mul(p, p);
    const float h_q = sqrt_or_zero(game, q);
    *out2 = h_q;
    const float first_out = (-p2) / q;
    *out0 = first_out;
    const float stored_h_q = *out2;  // read back before the call: out0 may be out2
    const float second = sqrt_or_zero(game, -first_out);
    *out1 = psp_mul(-stored_h_q, second);
}

// Fills ten floats at 0x08CF2AB0 with i * 0.01f for i = 5, 10, ..., 45 and 1.0f for 50.
GT_FUNCTION(0x08944304u, fill_percentage_ramp_table, Void, (Game &game)) {
    constexpr Ptr<float> table = table_level_percentage_ramp;
    u32 i = 5u;
    do {
        const float as_float = static_cast<float>(static_cast<s32>(i));
        const bool below = static_cast<s32>(i) < 50;
        const float value = below ? as_float * float_of(0x3C23D70Au) : 1.0f;
        table[(i - 5u) / 5u] = value;
        i += 5u;
    } while (i != 0x37u);
      // the sign of the last index
}

// Clears self through 0x0895E63C, then for a non-zero low byte of `mode` fills self from the 0x08CDE6xx tables while the
// flag 0x08CF35EE is set and, for a valid ordered 9-byte `record`, writes its scaled fields into self and answers 1.
// a0 = self, a1 = record, a2 = mode. Other exits leave 0x08CF0000 (mode 0 or b0 == 0 unflagged), the last table byte
// (b0 == 0 flagged) or 0 (failed order checks) in v0.
GT_FUNCTION(0x0895E6A8u, load_parameters_from_record, Word, (Game &game, Ptr<Object_0895E63C> self, Ptr<Object_0895E6A8_1> record, u32 mode)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    clear_world_record_members(game, self);
    if ((mode & 0xFFu) == 0u) {
        return 0x08CF0000u;
    }

    constexpr float kThousandth = 0.001f;
    constexpr float kHundredth = 0.01f;
    constexpr float kNegHundredth = -0.01f;
    const float tiny = float_of(0x38D5FEBFu);
    constexpr float kTenThousand = 10000.0f;
    constexpr float kNegTenThousand = -10000.0f;

    u32 result = 0x08CF0000u;
    if (g_parameters_loaded != 0u) {
        self->f30 = static_cast<float>(g_f30_thousandths) * kThousandth;
        self->f34 = static_cast<float>(g_f34_thousandths) * kThousandth;
        self->f38 = static_cast<float>(g_f38_thousandths) * kThousandth;
        self->f3C = static_cast<float>(g_f3c_thousandths) * kThousandth;
        self->f40 = static_cast<float>(g_f40_thousandths) * kThousandth;
        self->f44 = static_cast<float>(g_f44_thousandths) * kThousandth;
        self->f48 = static_cast<float>(g_f48_thousandths) * kThousandth;
        self->f4C = static_cast<float>(g_f4c_thousandths) * kThousandth * tiny;
        self->low_value = static_cast<float>(g_low_value_hundredths) * kNegHundredth;
        self->scaling_reduction = static_cast<float>(g_scaling_reduction_hundredths) * kHundredth;
        self->slip_start = static_cast<float>(g_slip_start_hundredths) * kHundredth;
        const u32 level = g_parameter_level;
        self->slip_end = 1.0f;
        self->base_factor = static_cast<float>(level) * kHundredth;
        result = g_parameter_load_result;
        self->f69 = 1u;
        self->end_factor = static_cast<float>(result) * kHundredth;
    }

    const u32 b0 = record->f0;
    if (b0 == 0u) {
        return result;
    }
    const u32 b7 = record->f7;
    if (!(b7 < b0)) {
        return 0u;
    }
    const u32 b8 = record->f8;
    const u32 b1 = record->f1;
    if (!(b8 < b1)) {
        return 0u;
    }
    if (!(u32(record->f5) < b7)) {
        return 0u;
    }
    if (!(u32(record->f6) < b8)) {
        return 0u;
    }
    if (!(u32(record->f2) < b1)) {
        return 0u;
    }

    const u32 fixed = self->f69;
    self->top_value = static_cast<float>(b0) * kTenThousand;
    self->f1C = static_cast<float>(record->f1) * kHundredth;
    self->f20 = static_cast<float>(signed_of(100u - record->f2)) * kHundredth;
    if (fixed == 0u) {
        self->negative_slip_threshold = static_cast<float>(record->negative_slip_threshold) * kNegTenThousand;
        self->reduction_factor = static_cast<float>(record->f4) * kHundredth;
    } else {
        self->negative_slip_threshold = 0.0f;
        self->reduction_factor = 0.0f;
    }
    self->upper_slip_threshold = static_cast<float>(record->f5) * kTenThousand;
    self->fC = static_cast<float>(record->f6) * kHundredth;
    self->lower_slip_threshold = static_cast<float>(record->f7) * kTenThousand;
    self->base_value_2 = static_cast<float>(record->f8) * kHundredth;
    const Ptr<Object_0895E6A8_table> table = pointer_cast<Object_0895E6A8_table>(&g_settings_table);
    self->f24 = static_cast<float>(table->f10A) / 100.0f;
    self->f68 = 1u;
    self->f28 = static_cast<float>(table->f10E) / 100.0f;
    self->f2C = static_cast<float>(table->f10F) / -100.0f;
    return 1u;
}

// Builds an integer object into the holder `out` (a1) from the catalog found by `key` (a2): a0 is passed on to the
// composer, a3 is the object count and t0 the objects (two names, and with three an optional list of names).
GT_FUNCTION(0x08A1E0BCu, run_delete_request, Word, (Game &game, u32 context, u32 out, u32 key, s32 count, Ptr<Object_08A1E0BC_4> objects)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_18, 0x18u);
    put(game, frame.at(0x40u), context);
    put(game, frame.at(0x44u), out);
    const u32 lookup = frame.at(0xCu);
    mSaveDataUtilPSP_holder_from(game, lookup, key);
    const Ptr<Object_08A1CB14> entry = word(game, lookup);
    if (entry == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A1CB1C> catalog = func_08A1CB14(game, entry);
    gt_core_holder_destroy(game, lookup);

    u32 composed;
    if (count < 2) {
        composed = run_named_request(game, catalog, word(game, frame.at(0x40u)), 0u, 0u);
    } else {
        for (u32 i = 0u; i < 2u; ++i) {
            const u32 object = objects->f0[i];
            if (object == 0u) gt_core_null_object_check(game);
            call_virtual(game, object, 0xCu, {frame.at(0x10u + i * 4u), object});
        }
        const u32 first_name = word(game, frame.at(0x10u));
        const u32 second_name = word(game, frame.at(0x14u));
        put(game, frame.at(0x1Cu), first_name);
        put(game, frame.at(0x20u), second_name);
        Ptr<Object_08A1CECC_3> records = 0u;
        const u32 name_list = objects->name_list;
        if (count == 3 && name_list != 0u) {
            GT_LOCAL(u32, list, 8u);
            const s32 name_count = static_cast<s32>(call_virtual(game, name_list, 0x7Cu, {name_list}).v0);
            const u32 bytes = static_cast<u32>(name_count + 1) * 0x14u;
            records = static_cast<u32>(operator_new_array(game, bytes));
            for (s32 i = 0; i < name_count; ++i) {
                const u32 item = objects->name_list;
                if (item == 0u) gt_core_null_object_check(game);
                call_virtual(game, item, 0x84u, {address_of(list), item, static_cast<u32>(i)});
                const u32 name = list;
                if (name == 0u) gt_core_null_object_check(game);
                call_virtual(game, name, 0xCu, {address_of(local_18), name});
                gt_core_holder_destroy(game, &list);
                libc_strncpy(game, address_of(records[i].f0), local_18, 0x14u);
                const u32 string = local_18;
                if (string - 0xCu != &g_empty_string_sentinel) {
                    if (signed_of(exchange_and_add(game, string - 4u, 0xFFFFFFFFu)) <= 0) {
                        String_free_block(game, string - 0xCu);
                    }
                }
            }
            records[name_count].f0 = 0u;
        }
        composed = run_named_request(game, catalog, word(game, frame.at(0x40u)), frame.at(0x1Cu), records);
        operator_delete(game, records);
        const u32 second = word(game, frame.at(0x14u));
        if (second - 0xCu != &g_empty_string_sentinel) {
            if (signed_of(exchange_and_add(game, second - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, second - 0xCu);
            }
        }
        const u32 first = word(game, frame.at(0x10u));
        if (first - 0xCu != &g_empty_string_sentinel) {
            if (signed_of(exchange_and_add(game, first - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, first - 0xCu);
            }
        }
    }
    GT_LOCAL(u32, result, 4u);
    adhoc_new_integer_object(game, address_of(result), composed);
    const u32 holder = word(game, frame.at(0x44u));
    if (holder != address_of(result)) gt_core_holder_reset(game, holder, result);
    return gt_core_holder_destroy(game, &result);
}

} // namespace gt::game
