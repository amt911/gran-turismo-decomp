// Functions from 08AE0000 on, in address order.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// steer_sound_phase(x; f12): steers the phase s[0x38] of the object s = get_available_entry(index, 0x08C91158) (nothing, v0 = 0, when it answers 0) towards the phase of x. With wrap(v) = v - trunc(v) for v >= 0 and C1 - (-v - trunc(-v)) otherwise (C1 = [0x08CB6084], C2 = [0x08CB6088], C3 = [0x08CB608C], the constants of the phase circle): p = wrap(x) * C2; q = wrap(s[0x38]); d1 = |q - wrap(p + C2)| and d2 = |q - wrap(p)|, each folded as C1 - d when it is above C2; when d1 is below d2 the phase p moves on to p + C2. set_sound_parameter(s + 0x3C, 5, trunc(2 * p * C3)) and s[0x38] = p.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (s == 0u) return;`; `const float a = (0.0f <= v) ? v : -v;`.
GT_FUNCTION(0x08AE0244u, steer_sound_phase, Word, (Game &game, u32 index, u32, u32, u32, u32, u32, u32, u32, float x)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ADDF88> s = get_available_entry(game, index, text_08C91158);
    if (s == 0u) return s;
    const auto whole = [&](float v) { return static_cast<float>(static_cast<s32>(truncated_word(v))); };
    const auto wrap = [&](float v) {
        if (v < 0.0f) {
            const float a = (0.0f <= v) ? v : -v;
            const float frac = a - whole(a);
            return g_steer_sound_phase_max - frac;
        }
        return v - whole(v);
    };
    const auto fold = [&](float a, float b) {
        float d = a - b;
        d = (0.0f <= d) ? d : -d;
        if (g_steer_sound_phase_scale < d) d = g_steer_sound_phase_max - d;
        return d;
    };
    float p = hot::psp_mul(wrap(x), g_steer_sound_phase_scale);
    const float shifted = p + g_steer_sound_phase_scale;
    const float phase = s->phase;
    const float d1 = fold(wrap(phase), wrap(shifted));
    const float d2 = fold(wrap(phase), wrap(p));
    if (d1 < d2) p = p + g_steer_sound_phase_scale;
    const float twice = hot::psp_mul(p, g_steer_phase_twice_factor);
    const float doubled = twice + twice;
    const u32 result = set_sound_parameter(game, address_of(s->sound_parameters[0u].f0), 5u, truncated_word(doubled));
    s->phase = p;
    return result;
}

// set_clamped_sound_level with other constants:
GT_FUNCTION(0x08AE04B8u, set_clamped_sound_parameter, Word, (Game &game, u32 self, s32 requested, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> n = get_available_entry(game, self, text_08C91164);
    if (n == 0u) return 0x80u;
    s32 clamped = requested < 0x80 ? requested : 0x80;
    if (requested < -0x80) clamped = -0x80;
    const u32 answer = func_08ADFC5C(game, static_cast<u32>(clamped));
    return set_sound_parameter(game, address_of(n->sound_parameters[0u].f0), 6u, answer);
}

GT_FUNCTION(0x08AE0520u, set_sound_parameter_from_float, Void, (Game &game, u32 index, float x)) {
    float low = g_sound_parameter_low;
    GT_FRAME(0x20u);
    const Ptr<Object_08ADDF88> record = get_available_entry(game, index, text_08C91164);
    if (record == 0u) return;
    const float hi = g_sound_parameter_high;
    float value;
    if (!(x < hi)) value = hi;
    else if (x < low) value = low;
    else value = x;
    const float scaled = hot::psp_mul(value, g_sound_parameter_scale);
    set_sound_parameter(game, address_of(record->sound_parameters[0u].f0), 6u, static_cast<u32>(gt::trunc_word(scaled)));
}

// 0x08AE05B8 (a0 = object, a1 = count): n = 0x08ADDCD4(a0, 0x08C9116C); v0 = 0x80 (set before the test); when n != 0 the count
// clamped to [-0x80, 0x80] (signed) goes to 0x08ADFC5C, then 0x08AD8CB0(n + 0x3C, 7, that answer).
GT_FUNCTION(0x08AE05B8u, set_clamped_sound_level, Word, (Game &game, u32 self, s32 requested, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> n = get_available_entry(game, self, text_08C9116C);
    if (n == 0u) return 0x80u;
    s32 clamped = requested < 0x80 ? requested : 0x80;
    if (requested < -0x80) clamped = -0x80;
    const u32 answer = func_08ADFC5C(game, static_cast<u32>(clamped));
    return set_sound_parameter(game, address_of(n->sound_parameters[0u].f0), 7u, answer);
}

// (index = index, f12 = x): clamps x between the floats at 0x08CB60A0 and 0x08CB609C, scales it by 0x08CB60A4 and stores it in the record
// that 0x08ADDCD4 finds. The three floats are read after that call.
GT_FUNCTION(0x08AE0620u, set_sound_gain_from_float, Void, (Game &game, u32 index, float x)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ADDF88> record = get_available_entry(game, index, text_08C9116C);
    if (record == 0u) return;
    const float hi = g_sound_gain_high;
    float value;
    if (!(x < hi)) {
        value = hi;
    } else {
        const float low = g_sound_gain_low;
        value = x < low ? low : x;
    }
    const float scaled = hot::psp_mul(value, g_sound_gain_scale);
    set_sound_parameter(game, address_of(record->sound_parameters[0u].f0), 7u, static_cast<u32>(gt::trunc_word(scaled)));
}

// Scaled settings (set_sound_parameter ids 9 / 7 / 6): set_sound_setting_from_float (0 .. 0x08CB60A8, scale 0x08CB60AC),
// set_sound_gain_from_float (0x08CB60A0 .. 0x08CB609C, scale 0x08CB60A4), set_sound_parameter_from_float (0x08CB6094 .. 0x08CB6090,
// scale 0x08CB6098).
GT_FUNCTION(0x08AE06B8u, set_sound_setting_from_float, Void, (Game &game, u32 index, float x)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ADDF88> record = get_available_entry(game, index, text_08C91174);
    if (record == 0u) return;
    const float hi = g_sound_setting_high;
    float value;
    if (!(x < hi)) value = hi;
    else if (x < 0.0f) value = 0.0f;
    else value = x;
    const float scaled = hot::psp_mul(value, g_sound_setting_scale);
    set_sound_parameter(game, address_of(record->sound_parameters[0u].f0), 9u, static_cast<u32>(gt::trunc_word(scaled)));
}

// 0x08AE07E0: lookup 0x08ADDCD4(index, 0x08C9118C); when found, clears bit 0 of the byte at +0x11 (v0 = the new byte); null leaves v0 = 0.
GT_FUNCTION(0x08AE07E0u, clear_entry_flag_bit, Word, (Game &game, u32 index, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, index, text_08C9118C);
    if (found == 0u) return found;
    const u32 cleared = found->entry_flags & ~1u;
    found->entry_flags = static_cast<u8>(cleared);
    return cleared;
}

// Looks a method up by name and calls it by its id.
GT_FUNCTION(0x08AE08FCu, set_named_entry_callback, Word, (Game &game, u32 self, u32 first, u32 second, u32 third, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, self, text_08C911A4);
    Ptr<Object_08ADDF88> result = found;
    if (found != 0u) {
        const s32 id = found->named_entry_id;
        result = static_cast<u32>(id);
        if (id >= 0) return set_threshold_callback(game, static_cast<u32>(id), first, found->f8, second, third);
    }
    return result;
}

// get_entry_word_2(key) -> the word at +0xC of the entry get_available_entry(key, 0) finds, 0 when none.
GT_FUNCTION(0x08AE0968u, get_entry_word_2, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> entry = get_available_entry(game, index, 0u);
    return entry != 0u ? u32(entry->flags) : 0u;
}

// The word at +0xB0 + 4 * index, for an index below 8.
GT_FUNCTION(0x08AE0A24u, get_indexed_entry_word, Word, (Game &game, u32 self, u32 index, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> object = get_available_entry(game, self, text_08C911D8);
    u32 result = 0u;
    if (object != 0u) {
        if (index < 0x8u) {
            result = object->entry_words[index];
        } else {
            if ((g_log_flags->flags & 1u) != 0u)
                log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0x87Eu, text_08C911BC, index);
            result = 0xFFFFFFFFu;
        }
    }
    return result;
}

// Changes the mode halfword at +0x20 (below 32) and applies it when it differs.
GT_FUNCTION(0x08AE0AB4u, set_entry_mode, Void, (Game &game, u32 self, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> object = get_available_entry(game, self, text_08C911E0);
    const bool valid = value < 0x20u;
    if (object == 0u) return;
    if (valid) {
        const u32 current = static_cast<u32>(object->mode);
        if (current == value) return;
        object->mode = static_cast<u16>(value);
        store_scaled_sine_values(game, object, 1u);
        return;
    }
    if ((g_log_flags->flags & 1u) == 0u) return;
    log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0x88Fu, text_08C911EC, value);
}

// Signed half at +0x20 of the object found by name, or 0.
GT_FUNCTION(0x08AE0B4Cu, get_entry_mode, Word, (Game &game, u32 index, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, index, text_08C91208);
    u32 result = 0u;
    if (found != 0u) result = static_cast<u32>(found->mode);
    return result;
}

// ---- 0x08AE0C68: r = 0x08ADDCD4(index, 0x08C91228); a null r gives v0 = 0, otherwise v0 = r->+0xD0 and r->+0xD0 = a1. ----
GT_FUNCTION(0x08AE0C68u, exchange_entry_word, Word, (Game &game, u32 index, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, index, text_08C91228);
    u32 result = 0u;
    if (found != 0u) {
        result = found->entry_word;
        found->entry_word = value;
    }
    return result;
}

// Looks the object up and stores the two bytes a1, a2 (both zero when either is negative).
GT_FUNCTION(0x08AE0D40u, set_entry_byte_pair, Word, (Game &game, u32 index, u32 low, u32 high, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> object = get_available_entry(game, index, text_08C91250);
    if (object != 0u) {
        if (static_cast<s32>(high | low) < 0) {
            high = 0u;
            low = 0u;
        }
        object->high_byte = static_cast<u8>(high);
        object->low_byte = static_cast<u8>(low);
    }
    return object;
}

// Looks up the entry `index` with 0x08ADDCD4; when found, +0xE7 gets `second` and +0xE6 gets `first`, both -1 when either is negative.
// Returns the found pointer.
GT_FUNCTION(0x08AE0DF8u, set_signed_byte_pair, Word, (Game &game, u32 index, u32 first, u32 second, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, index, text_08C91298);
    if (found != 0u) {
        u32 stored_first = first;
        if ((second | first) & 0x80000000u) {
            stored_first = 0xFFFFFFFFu;
            found->fE7 = 0xFFu;
        } else {
            found->fE7 = second;
        }
        found->first_signed_byte = stored_first;
    }
    return found;
}

// 0x08AE186C: lookup 0x08ADDCD4(index, 0x08C912FC); 0 when null, else the halfword at +0x2A shifted right (arithmetic) by 5.
GT_FUNCTION(0x08AE186Cu, get_entry_half_shifted, Word, (Game &game, u32 index, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, index, text_08C912FC);
    const u32 value = found != 0u ? static_cast<u32>(s16(found->current_level) >> 5) : 0u;
    return value;
}

// 0x08AE18A0 (index passed on): looks the name 0x08C912FC up (0x08ADDCD4); f0 = 0 when nothing is found, else the halfword at +0x2A of the
// object scaled by the float at 0x08CB6100.
GT_FUNCTION(0x08AE18A0u, get_entry_half_scaled, Float, (Game &game, u32 index, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, index, text_08C912FC);
    if (found == 0u) return 0.0f;
    const s32 value = s16(found->current_level);
    return hot::psp_mul(static_cast<float>(value), g_entry_half_scale);
}

// 0x08AE18E0 (index passed on): looks the name 0x08C9130C up; f0 = 0 when nothing is found, else the float at 0x08CB6104 when the object's
// float at +0x34 is zero, otherwise the object's float at +0x30 divided by it.
GT_FUNCTION(0x08AE18E0u, get_entry_float_ratio, Float, (Game &game, u32 index, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, index, text_08C9130C);
    if (found == 0u) return 0.0f;
    const float divisor = found->duration;
    if (divisor == 0.0f) {
        return g_entry_float_ratio;
    }
    return found->elapsed / divisor;
}

// get_record_slot_value_2 with other constants:
GT_FUNCTION(0x08AE19C0u, get_slot_halfword, Word, (Game &game, u32 self, u32 index, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> object = get_available_entry(game, self, text_08C91320);
    u32 result = 0xFFFFFFFFu;
    if (object != 0u) {
        if (index < 0x4u) {
            result = static_cast<u32>(static_cast<s16>(object->slot_ids[index]));
        } else if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0xA3Au, text_08C911BC, index);
        }
    }
    return result;
}

// Sets a slot's volume-like byte (0..0x80) and updates it; asserts on a slot number of 16 or more.
GT_FUNCTION(0x08AE1A50u, set_slot_level, Word, (Game &game, u32 owner, u32 slot, s32 level, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, owner, text_08C91328);
    if (found == 0) return found;
    if (slot >= 0x10u) {
        if ((g_log_flags->flags & 1u) == 0) {
            return 0x08CE0000u;
        }
        return log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0xA4Bu, text_08C9133C, slot);
    }
    u32 value = 0;
    if (level >= 0) value = level < 0x80 ? static_cast<u32>(level) : 0x80u;
    found->slot_levels[slot] = static_cast<u8>(value);
    return mark_parameter_changed(game, found + 0x3Cu, 4u);
}

// The byte at +0xD4 + index of the object, for an index below 16.
GT_FUNCTION(0x08AE1B00u, get_slot_level, Word, (Game &game, u32 self, u32 index, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> object = get_available_entry(game, self, text_08C91358);
    u32 result = 0u;
    if (object != 0u) {
        if (index < 0x10u) {
            result = object->slot_levels[index];
        } else if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0xA5Eu, text_08C9133C, index);
        }
    }
    return result;
}

// Looks a method up by name and calls it by its id.
GT_FUNCTION(0x08AE1B8Cu, write_to_entry_ring_buffer, Word, (Game &game, u32 self, u32 first, u32 second, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, self, text_08C9136C);
    u32 result = 0u;
    if (found != 0u) {
        const s32 id = found->named_entry_id;
        if (id >= 0) result = write_to_ring_buffer_2(game, static_cast<u32>(id), first, second);
    }
    return result;
}

// --- lookups that act on a field of the object found -------------------------------------------------------------------------------
// 0x08AE1BF0: looks the name 0x08C9137C up (0x08ADDCD4(object, name)); an object whose halfword at +0x22 is not negative is passed on
// (0x08ADAEBC); v0 = the last value computed (the lookup's answer, the halfword, or the call's result).
GT_FUNCTION(0x08AE1BF0u, set_named_entry_flag, Word, (Game &game, u32 object, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, object, text_08C9137C);
    if (found == 0u) return found;
    const s32 index = found->named_entry_id;
    if (index < 0) return static_cast<u32>(index);
    return set_entry_flag_2(game, static_cast<u32>(index));
}

GT_FUNCTION(0x08AE1C2Cu, get_named_entry_free_size, Word, (Game &game, u32 object, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, object, text_08C9138C);
    u32 result = 0xFFFFFFFFu;
    if (found != 0u) {
        const s32 index = found->named_entry_id;
        result = 0u;
        if (index >= 0) result = get_free_size(game, static_cast<u32>(index));
    }
    return result;
}

GT_FUNCTION(0x08AE1C74u, get_named_entry_filled_size, Word, (Game &game, u32 object, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, object, text_08C9139C);
    u32 result = 0xFFFFFFFFu;
    if (found != 0u) {
        const s32 index = found->named_entry_id;
        result = 0u;
        if (index >= 0) result = get_filled_size(game, static_cast<u32>(index));
    }
    return result;
}

GT_FUNCTION(0x08AE1D20u, get_entry_value_2, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08ADDF88> found = get_available_entry(game, index, text_08C913CC);
        u32 value = 0u;
        if (found != 0u) value = found->tick_count;
        return value;
    }
}

// 0x08AE1D50: 0x08AE1D20 with the caller's argument registers untouched.
GT_FUNCTION(0x08AE1D50u, get_entry_value_by_index, Word, (Game &game, u32 index, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    return get_entry_value_2(game, index);
}

// 0x08AE1EE4 (a0 / a1 = two signed limits): both are clamped to [-0x1000, 0x1000] (the Allegrex signed min for the upper bound, -0x1000 when
// below the lower one) and compared with the words at 0x08D40674 + 0x2C and + 0x30: when either differs both are stored (+0x30 first, then +0x2C)
// and 0x08AE2088(0, the second limit) is called.
GT_FUNCTION(0x08AE1EE4u, set_clamped_value_pair, Word, (Game &game, s32 first, s32 second)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE1EE4_state> state = pointer_cast<Object_08AE1EE4_state>(&g_settings_pool);
    const u32 clamped_first = first < -0x1000 ? 0xFFFFF000u : static_cast<u32>(first < 0x1000 ? first : 0x1000);
    const u32 clamped_second = second < -0x1000 ? 0xFFFFF000u : static_cast<u32>(second < 0x1000 ? second : 0x1000);
    const u32 stored_first = state->f2C;
    const u32 stored_second = state->f30;
    if (stored_first == clamped_first && stored_second == clamped_second) {
        // the asm leaves the stored second limit in v0 on this exit
        return stored_second;
    }
    state->f30 = clamped_second;
    state->f2C = clamped_first;
    return update_all_chain_entries(game, 0u);
}

// 0x08AE1F58 (a0 and a1 = two signed values): both are clamped to [-128, 128], each one goes through 0x08ADFC5C and the two
// answers are combined by 0x08AE1EE4(first answer, second answer).
GT_FUNCTION(0x08AE1F58u, set_value_pair_from_integers, Void, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    const u32 clamped_first =
        static_cast<s32>(first) < -0x80 ? 0xFFFFFF80u : (static_cast<s32>(first) < 0x80 ? first : 0x80u);
    const u32 clamped_second =
        static_cast<s32>(second) < -0x80 ? 0xFFFFFF80u : (static_cast<s32>(second) < 0x80 ? second : 0x80u);
    const u32 first_answer = func_08ADFC5C(game, clamped_first);
    const u32 second_answer = func_08ADFC5C(game, clamped_second);
    set_clamped_value_pair(game, first_answer, second_answer);
}

// 0x08AE2088
GT_FUNCTION(0x08AE2088u, update_all_chain_entries, Word, (Game &game, u32 flag)) {
    GT_FRAME(0x30u);
    call_enter_hook(game);
    Frame list(game, (((g_entry_capacity << 2) + 0xFu) & ~0xFu));
    const u32 count = copy_chain_to_array_2(game, list.at(0x0u));
    u32 result = call_leave_hook(game);
    if (static_cast<s32>(count) <= 0) return result;
    u32 cursor = list.at(0x0u);
    for (u32 left = count; left != 0u; --left, cursor += 4u) {
        const Ptr<Object_08ADDF88> entry = word(game, cursor);
        if (flag != 0u && entry->id >= 0) {
            const Ptr<u8> name = entry->name;
            if (name != 0u && static_cast<s8>(*name) != 0)
                entry->name_value = find_byte_value_by_name(game, static_cast<u32>(entry->id), name);
        }
        result = store_scaled_sine_values(game, entry, 1u);
    }
    return result;
}

// mark_all_entries_changed(): call_enter_hook(), then a list of D_08D4069C words on the stack (the frame grows by (4 * n + 15) & ~15 bytes) is filled by copy_chain_to_array_2(list), which answers the count c of entries (kept in s0 by the delay slot of the next jal); call_leave_hook() is called, and each of the first c entries gets mark_parameter_changed(entry + 0x3C, 4). v0 is the last call's answer.
// Branches the routes do not take (checked against the asm by hand): the loop (copy_chain_to_array_2 answers a count of 0 or less in every compared case, so no entry gets mark_parameter_changed).
GT_FUNCTION(0x08AE2160u, mark_all_entries_changed, Void, (Game &game)) {
    GT_FRAME(0x20u);
    call_enter_hook(game);
    const u32 capacity = g_entry_capacity;
    Frame list(game, ((capacity << 2) + 0xFu) & ~0xFu);
    const u32 count = copy_chain_to_array_2(game, list.at(0u));  // s0 = v0 sits in the delay slot of the next jal
    call_leave_hook(game);
    if (signed_of(count) <= 0) return;
    u32 cursor = list.at(0u);
    u32 remaining = count;
    do {
        const Ptr<Object_08AE2160_entry> entry = word(game, cursor);
        --remaining;
        mark_parameter_changed(game, address_of(entry->f3C), 4u);
        cursor += 4u;
    } while (remaining != 0u);
}

// 0x08AE21E8 (a0 = an index below 0x20, a1 / a2 = two signed values): the pair is stored at 0x08D40674 + 8 * index (the first at +0x134, the second at
// +0x138) when 0 <= a2 <= a1 <= word(0x08D40674 + 0x28) - 1; otherwise, with bit 0 of 0x08CDFB3C set, 0x08AD83B8(word(0x08CDFB40), 0x08C90FE4,
// 0xC8D, 0x08C913E0) logs it (t0-t3 hold a0, a1, a2 and a1 there, as the asm copies them).
GT_FUNCTION(0x08AE21E8u, set_category_index_range, Void, (Game &game, u32 index, u32 first, u32 second)) {
    GT_SHARED_FRAME(0x10u);
    bool bad = true;
    if (index < 0x20u) {
        const Ptr<Object_08AE21E8_state> state = pointer_cast<Object_08AE21E8_state>(&g_settings_pool);
        const u32 last = state->category_count - 0x1u;
        if (static_cast<s32>(first) >= 0 && !(static_cast<s32>(last) < static_cast<s32>(first))
            && static_cast<s32>(second) >= 0 && !(static_cast<s32>(last) < static_cast<s32>(second))
            && !(static_cast<s32>(second) < static_cast<s32>(first))) {
            state->categories[index].f4 = second;
            state->categories[index].f0 = first;
            // the asm leaves the entry in v0 on this exit
            bad = false;
        }
    }
    if (bad && (g_log_flags->flags & 0x1u) != 0u) {
        log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0xC8Du, text_08C913E0, index, first, second, first);
    } else if (bad) {
        // the asm's `lui v0` half still holds 0x08CDFB3C's high half
    }
}

// A word of a 32-entry table, -1 outside it.
GT_FUNCTION(0x08AE2298u, get_slot_first_word, Word, (Game &game, u32 index)) {
    u32 value = 0xFFFFFFFFu;
    if (index < 0x20u) value = word(game, &g_settings_pool + (index << 3) + 0x134u);
    return value;
}

// get_slot_first_word with other constants:
GT_FUNCTION(0x08AE22C0u, get_slot_second_word, Word, (Game &game, u32 index)) {
    u32 value = 0xFFFFFFFFu;
    if (index < 0x20u) value = word(game, &g_settings_pool + (index << 3) + 0x138u);
    return value;
}

GT_FUNCTION(0x08AE2574u, func_08AE2574, Word, (Game &game)) {
    return g_entry_capacity;
}

GT_FUNCTION(0x08AE2580u, func_08AE2580, Word, (Game &game)) {
    GT_FRAME(0x10u);
    call_enter_hook(game);
    const u32 result = collect_node_values(game, pointer_cast<Object_08AD8C5C>(&g_08D40688), 0u);
    call_leave_hook(game);
    return result;
}

// 0x08AE25BC: counts the live entries of the list headed at word(0x08D4067C) that 0x08ADDCD4 accepts; when a0 is set
// the accepted entries are written to it. v0 = the count.
GT_FUNCTION(0x08AE25BCu, collect_available_entries, Word, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    u32 count = 0u;
    call_enter_hook(game);
    const Ptr<Object_08AE25BC_head> head = g_record_chain_head;
    Ptr<Object_08AE25BC_head> node = static_cast<s32>(head->is_valid) < 0 ? nullptr : head;
    Ptr<u32> cursor = out;
    while (node != 0u) {
        if (get_available_entry(game, node->is_valid, 0u) != 0u) {
            ++count;
            if (out != 0u) *cursor = node->is_valid;
            ++cursor;
        }
        node = node->next;
        if (static_cast<s32>(node->is_valid) < 0) node = 0u;
    }
    call_leave_hook(game);
    return count;
}

GT_FUNCTION(0x08AE2668u, func_08AE2668, Void, (Game &)) {
}

// start_voice_with_pitch(this) -> whether a voice could be opened: +0x98 = the handle acquire_free_slot(0, this) gives
// (-1 when none), prepared by func_08AE2668 and started with dispatch_record_message(handle, {1, 0, pitch +0x12,
// +0x14, 4096, -1, 0, 0, 0}).
GT_FUNCTION(0x08AE2670u, start_voice_with_pitch, Word, (Game &game, Ptr<Object_08AE2670> self, u32, u32, u32, u32, u32, u32, u32)) {
    self->f98 = 0xFFFFFFFFu;
    GT_FRAME(0x50u);
    const u32 handle = acquire_free_slot(game, 0u, self);
    if (static_cast<s32>(handle) < 0) {
        return 0u;
    }
    (void)func_08AE2668(game);
    const u32 params = frame.at(0u);
    const u32 values[9] = {
        1u, 0u, static_cast<u32>(self->pan),
        self->range, 4096u, 0xFFFFFFFFu, 0u, 0u, 0u};
    for (u32 i = 0; i < 9u; ++i) put(game, params + 4u * i, values[i]);
    (void)dispatch_record_message(game, handle, params);
    self->f98 = handle;
    return 1u;
}

GT_FUNCTION(0x08AE2820u, start_voice_with_pan, Word, (Game &game, Ptr<Object_08AE2670> self, u32, u32, u32, u32, u32, u32, u32)) {
    // Allocates a voice and starts it with the object's parameters; returns whether it started.
    GT_FRAME(0x50);
    self->f98 = 0xFFFFFFFFu;
    const u32 voice = acquire_free_slot(game, 0, self);
    u32 started = 0;
    if (static_cast<s32>(voice) >= 0) {
        const u32 pan = static_cast<u32>(self->pan);
        const u32 second = self->range;
        const u32 third = self->f18;
        put(game, frame.at(0x14), 0x1000);
        put(game, frame.at(0x0), 0);
        put(game, frame.at(0x4), 0);
        put(game, frame.at(0x8), pan);
        put(game, frame.at(0xC), second);
        put(game, frame.at(0x10), third);
        dispatch_record_message(game, voice, frame.at(0));
        started = 1;
        self->f98 = voice;
    }
    return started;
}

GT_FUNCTION(0x08AE28A4u, release_record_and_clear_handle, Word, (Game &game, Ptr<Object_08AE28A4> self, u32, u32, u32, u32, u32, u32, u32)) {
    const u32 handle = self->f98;
    if (static_cast<s32>(handle) < 0) return handle;
    {
        GT_FRAME(0x10u);
        (void)release_record_and_fades(game, handle);
    }
    self->f98 = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

// send_command_6(this, x) -> dispatch_record_message(the handle at +0x98, &{6, 0, x}).
GT_FUNCTION(0x08AE29B0u, send_command_6, Word, (Game &game, Ptr<Object_08AE29B0> self, u32 x, u32, u32, u32, u32, u32, u32)) {
    const u32 handle = self->handle;
    GT_FRAME(0x50u);
    put(game, frame.at(0x0u), 6u);
    put(game, frame.at(0x8u), x);
    put(game, frame.at(0x4u), 0u);
    return dispatch_record_message(game, handle, frame.at(0u));
}

// Allocates a voice id and, when one is free, starts it with the object's four parameters.
GT_FUNCTION(0x08AE2A6Cu, start_node_with_three_params, Word, (Game &game, Ptr<Object_08AE2A6C> self, u32 argument_1, u32 argument_2, u32 argument_3, u32 argument_4, u32 argument_5, u32 argument_6, u32 argument_7)) {
    self->f98 = 0xFFFFFFFFu;
    GT_FRAME(0x30u);
    const u32 id = acquire_free_node(game, self, argument_1, argument_2, argument_3, argument_4, argument_5, argument_6, argument_7);
    if (static_cast<s32>(id) < 0) return 0u;
    const u32 field_18 = self->f18;
    self->f98 = id;
    const u32 field_14 = self->f14;
    const u32 pan = static_cast<u32>(self->pan);
    put(game, frame.at(0x10u), field_18);
    put(game, frame.at(0x0u), 0u);
    put(game, frame.at(0x8u), pan);
    put(game, frame.at(0xCu), field_14);
    put(game, frame.at(0x4u), 0u);
    dispatch_message_by_code(game, id, frame.at(0x0u));
    return 1u;
}

// Allocates a voice id and, when one is free, starts it with the object's two parameters.
GT_FUNCTION(0x08AE2AD8u, start_node_with_two_params, Word, (Game &game, Ptr<Object_08AE2A6C> self, u32 argument_1, u32 argument_2, u32 argument_3, u32 argument_4, u32 argument_5, u32 argument_6, u32 argument_7)) {
    self->f98 = 0xFFFFFFFFu;
    GT_FRAME(0x30u);
    const u32 id = acquire_free_node(game, self, argument_1, argument_2, argument_3, argument_4, argument_5, argument_6, argument_7);
    u32 started = 0u;
    if (static_cast<s32>(id) >= 0) {
        self->f98 = id;
        const u32 field_14 = self->f14;
        const u32 field_18 = self->f18;
        put(game, frame.at(0x0u), 1u);
        put(game, frame.at(0x8u), field_14);
        put(game, frame.at(0x4u), 0u);
        put(game, frame.at(0xCu), field_18);
        dispatch_message_by_code(game, id, frame.at(0x0u));
        started = 1u;
    }
    return started;
}

// release_active_record_handle / release_record_and_clear_handle(this): release the handle at +0x98 through release_active_record / release_record_and_fades.
GT_FUNCTION(0x08AE2B40u, release_active_record_handle, Word, (Game &game, Ptr<Object_08AE2B40> self, u32 argument_1, u32 argument_2, u32 argument_3, u32 argument_4, u32 argument_5, u32 argument_6, u32 argument_7)) {
    const u32 handle = self->f98;
    if (static_cast<s32>(handle) < 0) return handle;
    {
        GT_FRAME(0x10u);
        (void)release_active_record(game, handle, argument_1, argument_2, argument_3, argument_4, argument_5, argument_6, argument_7);
    }
    self->f98 = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

// refresh_status_bits(this): refreshes the status bits at +0xC from get_record_word_2(the handle at +0x98), inside
// call_enter_hook / call_leave_hook; nothing for a negative handle.
GT_FUNCTION(0x08AE2B7Cu, refresh_status_bits, Void, (Game &game, Ptr<Object_08AE2B7C> self)) {
    const u32 handle = self->handle;
    if (static_cast<s32>(handle) < 0) return;
    GT_FRAME(0x10u);
    (void)call_enter_hook(game);
    u32 status = self->fC;
    const u32 bits = get_record_word_2(game, handle);
    status = (status & ~0x142u) | (bits & 0x142u);
    status |= 32u;
    if ((bits & 4u) != 0u) status &= ~0x42u;
    if ((bits & 2u) == 0u) status = (status & ~2u) | 16u;
    self->fC = status;
    call_leave_hook(game);
}

GT_FUNCTION(0x08AE2C08u, send_code_6, Word, (Game &game, Ptr<Object_08AE2C08> self, u32 stored_value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    {
        u32 slot = frame.at(0x0u);
        const u32 value = stored_value;
        put(game, slot, 6u);
        put(game, slot + 4u, value);
        return dispatch_message_by_code(game, self->f98, slot);
    }
}

GT_FUNCTION(0x08AE2C38u, send_code_7, Word, (Game &game, Ptr<Object_08AE2C38> self, u32 stored_value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    {
        u32 slot = frame.at(0x0u);
        const u32 value = stored_value;
        put(game, slot, 7u);
        put(game, slot + 4u, value);
        return dispatch_message_by_code(game, self->handle, slot);
    }
}

// send_code_3(this, x) -> dispatch_message_by_code(the handle at +0x98, &{3, x}).
GT_FUNCTION(0x08AE2C68u, send_code_3, Word, (Game &game, Ptr<Object_08AE2C68> self, u32 x, u32, u32, u32, u32, u32, u32)) {
    const u32 handle = self->handle;
    GT_FRAME(0x30u);
    put(game, frame.at(0x0u), 3u);
    put(game, frame.at(0x4u), x);
    return dispatch_message_by_code(game, handle, frame.at(0u));
}

// 0x08AE2F08 (a0 = a value): the node after the head at 0x08D40944 is taken if its word +8 is not negative (else the node
// is 0). A node is moved out of its list, its record at node+0x14 gets word +8 = -1, +0xC = 0, its +0x10 = a0, and the record
// is linked at the head 0x08D40934; the result is the node's word +8. With no node, 0x08AD83B8 is called when 0x08CDFB3C has bit 1
// set (a debug trace), and the result is -1.
GT_FUNCTION(0x08AE2F08u, acquire_free_node, Word, (Game &game, Ptr<Object_08AE2A6C> value, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    constexpr Ptr<Object_08AE2F08_source_head> source_head = pointer_cast<Object_08AE2F08_source_head>(&g_active_record_head);
    constexpr Ptr<Object_08AE2F08_back> target_head = &g_free_node_target_head;
    const Ptr<Object_08AE2F08_back> first = source_head->f4;
    const Ptr<Object_08AE2F08_back> node = static_cast<s32>(first->is_valid) < 0 ? nullptr : first;
    u32 result = 0xFFFFFFFFu;
    if (node != 0u) {
        const Ptr<Object_08AE2F08_record> record = address_of(node->f14);
        const Ptr<Object_08AE2F08_back> next = node->next;
        record->f8 = 0xFFFFFFFFu;
        record->fC = 0u;
        record->f4 = record;
        node->f14.f0 = record;
        node->f10 = value;
        node->in_use = 1u;
        if (next != node) {
            next->prev = node->prev;
            const Ptr<Object_08AE2F08_back> previous = node->prev;
            node->prev = node;
            previous->next = next;
            node->next = node;
        }
        const Ptr<Object_08AE2F08_back> old_first = target_head->next;
        node->prev = target_head;
        old_first->prev = node;
        const Ptr<Object_08AE2F08_back> back = node->prev;
        node->next = old_first;
        result = node->is_valid;
        back->next = node;
    } else {
        const u32 trace = g_log_flags->flags & 2u;
        if (trace != 0u) log_formatted_message(game, g_log_target, text_08C9145C, 0x10Cu, text_08C914A4);
    }
    return result;
}

GT_FUNCTION(0x08AE3078u, func_08AE3078, Word, (Game &game, Ptr<Object_08AE3078> self)) {
    const Ptr<u8> inner = self->f48;
    return *inner;
}

// Byte of the array at +0x48.
GT_FUNCTION(0x08AE3084u, func_08AE3084, Word, (Game &game, Ptr<Object_08AE3084> self, u32 index)) {
    const Ptr<u8> entry = self->base_offset + index;
    return *entry;
}

// Reads the next byte of the cursor at +0x48 and advances it.
GT_FUNCTION(0x08AE3094u, func_08AE3094, Word, (Game &game, Ptr<Object_08AE3094> self)) {
    const Ptr<Object_08AE3094_cursor> cursor = self->f48;
    const u32 result = cursor->f0;
    self->f48 = cursor + 0x1u;
    return result;
}

// 0x08A1C0FC: 0x08B2D584(), then v0 = 0.
// 0x08AE30C0 (self = object, a1 = second argument): 0x08ADA9A0(signed half at self+0x1C, a1), then
// v0 = the unsigned byte at the record it answers.
GT_FUNCTION(0x08AE30C0u, get_record_first_byte, Word, (Game &game, Ptr<Object_08AE30C0> self, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const s16 index = self->record_index;
    const Ptr<u8> record = get_read_pointer(game, static_cast<u32>(static_cast<s32>(index)));
    return *record;
}

// 0x08ADEACC: an index below 0x20 returns the word at 0x08D40674 + index*4 + 0x234; a larger one runs the assert
// 0x08AD83B8(0x08CDFB40's word, 0x08C90FE4, 0x2D4, 0x08C9101C) when 0x08CDFB3C's low bit is set and returns 0 either way.
// 0x08AE3604: walks the list from self's root word (+0x18); a node is kept only while its +8 word is non-negative, its next link is at +4.
// Each node whose key (+8) equals a1 is passed to 0x08AE34A8 with (node, key). v0 is the last link read, or 1 when the root is negative.
GT_FUNCTION(0x08AE3604u, free_voices_by_key, Word, (Game &game, Ptr<Object_08AE3158> self, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE34A8> root = pointer_cast<Object_08AE34A8>(self->owner_list.next);
    const Ptr<Object_08AE34A8> answer = static_cast<s32>(root->f8) < 0 ? 1u : 0u;
    Ptr<Object_08AE34A8> result = answer;
    Ptr<Object_08AE34A8> node = answer == 0u ? root : nullptr;
    while (node != 0u) {
        const Ptr<Object_08AE34A8> link = node->link;
        result = link;
        const u32 node_key = node->f8;
        const Ptr<Object_08AE34A8> next = static_cast<s32>(link->f8) < 0 ? nullptr : link;
        if (node_key == key) result = static_cast<u32>(free_voice(game, node));
        node = next;
    }
    return result;
}

GT_FUNCTION(0x08AE3678u, push_loop_point, Void, (Game &game, Ptr<Object_08AE3678> self, s32 value)) {
    GT_FRAME(0x10u);
    const u32 count = self->loop_count;
    if (static_cast<s32>(count) < 3) {
        const u32 entry = count + 1u;
        const u32 handle = self->current_position;
        self->loop_count = entry;
        self->f74[entry] = handle;
        self->loop_counts[entry] = value <= 0 ? 0xFFFFFFFFu : static_cast<u32>(value);
    } else {
        if ((g_log_flags->flags & 1u) != 0u) log_formatted_message(game, g_logger->log_handle, text_08C9145C, 0x265u, text_08C914F8);
    }
}

// start_requested_voice(this, const request *r): free_voices_by_key(this, r's +0x4), then for a valid handle (try_add_record_reference on
// +0x8) the sound get_nested_table_entry(handle, +0xC, +0x10) finds is voiced (allocate_linked_voice_node) and the voice filled in;
// the handle is released (release_record_reference) when that fails.
GT_FUNCTION(0x08AE3828u, start_requested_voice, Void, (Game &game, Ptr<Object_08AE3158> self, Ptr<Object_08AE3828_1> request)) {
    const u32 owner = request->owner;
    const u32 handle = request->handle;
    const u32 b = request->f10;
    const u32 a = request->fC;
    GT_FRAME(0x20u);
    (void)free_voices_by_key(game, self, owner);
    const u32 answer = try_add_record_reference(game, handle);
    if (answer == 0u) return;
    if (const Ptr<Object_08AE3828_sound> sound = get_nested_table_entry(game, handle, a, b); sound != 0u) {
        const auto half_at = [&](Ptr<s16> at) { return static_cast<u32>(*at); };
        if (const Ptr<Object_08AE3158_result> voice = allocate_linked_voice_node(game, self, owner, 0u, half_at(address_of(sound->f8)), half_at(address_of(sound->fA))); voice != 0u) {
            voice->handle = static_cast<u16>(handle);
            voice->f1E = static_cast<u16>(a);
            voice->f20 = static_cast<u16>(b);
            voice->sound = sound;
            voice->f40 = sound + 20u;
            const u32 length = sound->length;  // read before the next store, as the original does
            voice->f48 = sound + 20u;
            voice->length = length;
            return;
        }
    }
    if (static_cast<s32>(handle) >= 0) release_record_reference(game, handle);
}

GT_FUNCTION(0x08AE3A64u, send_command_8_to_all_voices, Word, (Game &game, Ptr<Object_08AE3A64> self, Ptr<Object_08AE3A64_1> object, u32, u32, u32, u32, u32, u32)) {
    // Visits the chain of nodes from self+0x18, handing each an {8, value} record and marking it.
    const Ptr<Object_08AE3A64_head> head = self->head;
    u32 flag = static_cast<u32>(static_cast<s32>(head->flags) < 0);
    Ptr<Object_08AE3A64_head> node = flag == 0u ? head : nullptr;
    const u32 value = object->f4;
    u32 result = flag;
    if (node == 0u) return result;
    GT_FRAME(0x60u);
    while (node != 0u) {
        put(game, frame.at(0u), 8u);
        put(game, frame.at(4u), value);
        dispatch_record_message(game, static_cast<u32>(node->record_id), frame.at(0u));
        Ptr<Object_08AE3A64_head> next = node->f4;
        node->f55 = 1u;
        flag = static_cast<u32>(static_cast<s32>(next->flags) < 0);
        if (flag != 0u) next = 0u;
        result = flag;
        node = next;
    }
    return result;
}

GT_FUNCTION(0x08AE3B08u, forward_free_all_voices, DoubleWord, (Game &game, Ptr<Object_08AE3568> object, u32 argument_1, u32 argument_2, u32 argument_3, u32 argument_4, u32 argument_5, u32 argument_6, u32 argument_7)) {
    GT_FRAME(0x10u);
    return free_all_voices(game, object, argument_1, argument_2, argument_3, argument_4, argument_5, argument_6, argument_7);
}

// Sets or clears bit 9 of the flags at +0xC, as the word at object+4 says.
GT_FUNCTION(0x08AE3BBCu, update_enable_flag, Word, (Game &game, Ptr<Object_08AE3BBC> self, Ptr<Object_08AE3BBC_1> object)) {
    const u32 enable = object->enable_flag;
    const u32 flags = self->flags;
    const u32 updated = enable != 0u ? (flags | 0x200u) : (flags & ~0x200u);
    if (flags != updated) self->flags = updated;
    return updated;
}

// Calls 0x08AE2C98(index, 0x08C91518) for the code at *a1; for a code below 0x16 calls the handler at table 0x08CDFCA0 +
// 4 * code with (result, a1).
GT_FUNCTION(0x08AE3BE8u, dispatch_message_by_code, Word, (Game &game, u32 index, Ptr<Object_08AE3BE8_1> code_pointer)) {
    GT_FRAME(0x10u);
    const u32 code = code_pointer->code;
    const u32 found = get_active_record(game, index, text_08C91518);
    const bool in_range = code < 0x16u;
    if (found == 0u) return found;
    const Ptr<u32> entry = methods_08CDFCA0 + (code << 2);
    if (in_range) return call_pointer(game, *entry, {found, code_pointer, code << 2}).v0;
    return entry;
}

GT_FUNCTION(0x08AE3C58u, get_record_word_2, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE3C58_found> found = get_active_record(game, index, 0u);
    u32 value = 0u;
    if (found != 0u) value = found->fC;
    return value;
}

// Calls 0x08ADFCEC once per word from message on, with that word as message and a2 as a1, a1 times (nothing when a1 <= 0).
// Once the word at 0x08D40930 is set: calls 0x08AD85C8 on the words at +0x24 and +0x3C of that object, then 0x08B36018 on the
// object (a1 = 0, a2 = 0x48). When it is zero, nothing is called and v0 is the high half of the object's address.
// Walks the list whose head is the word at message+0x18 (no walk when the head's +8 word is negative) and calls 0x08AE34A8 on each
// node. A node whose successor's +8 word is negative is the last one called. v0 is the head test, then the last call's result.
// 0x08AE3C84: an index setter — an index of 0x28 or more does nothing (v0 = 0); below 0x20 the pair goes to
// 0x08ADEA5C(index, value); in between the value is stored at +0x30 of the entry `index` words into the table reached
// through message's +0x10 (twice), and v0 keeps that entry's address.
GT_FUNCTION(0x08AE3C84u, set_indexed_variable, Void, (Game &game, Ptr<Object_08AE3678> message, u32 index, u32 value)) {
    GT_FRAME(0x10u);
    if (index >= 0x28u) {
        return;
    }
    if (static_cast<s32>(index) < 0x20) {
        set_table_word(game, index, value);
        return;
    }
    const u32 entry = message->current_entry->slots + (index << 2);
    put(game, entry + 0x30u, value);
}

GT_FUNCTION(0x08AE3CD8u, get_indexed_variable, Word, (Game &game, Ptr<Object_08AE3678> table, u32 index)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (index < 0x28u) {
        result = index;
        if (static_cast<s32>(index) < 0x20) result = get_table_word(game, index);
        else result = table->current_entry->slots->f30[index];
    }
    return result;
}

// a0 = self, a1 = a count. The count times, the virtual +0x34 of self answers a byte v and the total becomes
// total * 100 + 10 * (v >> 4) + (v & 15) (arithmetic shift). Answers the total (0 for a count <= 0).
GT_FUNCTION(0x08AE3D30u, read_bcd_number, Word, (Game &game, Ptr<Object_08AE3678> self, s32 count)) {
    GT_FRAME(0x20u);
    u32 total = 0u;
    for (s32 remaining = count; remaining > 0; --remaining) {
        const u32 value = call_pointer(game, self->handler, {self}).v0;
        total = total * 100u + 10u * static_cast<u32>(static_cast<s32>(value) >> 4u) + (value & 0xFu);
    }
    return total;
}

// Evaluates a value node: self->fn_2C gives the tag (kind = tag & 0xF0, argument = tag & 0xF). Kinds from 0xA0 on give `fallback`.
// 0x00 / 0x10: an operand and its negation; 0x20: a random pick in [low, high] by step; 0x30 / 0x40: lookups of the operand;
// 0x50: a random pick among `count` values by the absolute weights that follow them; any other kind: 0, reported when debugging.
GT_FUNCTION(0x08AE3DB4u, evaluate_value_node, Word, (Game &game, Ptr<Object_08AE3678> self, u32 fallback)) {
    gt::GuestVarFrame frame(game.ctx, 0x40u);
    const u32 tag = call_pointer(game, self->read_method, {self}).v0;
    const u32 kind = tag & 0xF0u;
    const s32 operand = static_cast<s32>(tag & 0xFu);
    if (kind >= 0xA0u) return fallback;
    call_pointer(game, self->handler, {self});
    u32 result = 0u;
    switch (kind) {
    case 0x00u:
    case 0x10u:
        result = read_bcd_number(game, self, operand);
        if (kind == 0x10u) result = 0u - result;
        break;
    case 0x30u: {
        const u32 index = read_bcd_number(game, self, operand);
        result = get_table_word(game, index);
        break;
    }
    case 0x40u: {
        const u32 index = read_bcd_number(game, self, operand);
        result = get_indexed_variable(game, self, index);
        break;
    }
    case 0x50u: {
        const u32 count = read_bcd_number(game, self, operand);
        if (signed_of(count) <= 0) return fallback;
        const Ptr<u32> values = frame.alloca_bytes(count * 4u, 0xFu, 4u);  // two lists of `count` words on the stack
        const Ptr<u32> weights = frame.alloca_bytes(count * 4u, 0xFu, 4u);
        u32 total = 0u;
        for (u32 index = 0u; index < count; ++index) {
            put(game, values + index * 4u, evaluate_value_node(game, self, 0u));
            const u32 weight = evaluate_value_node(game, self, 0u);
            const u32 negated = 0u - weight;
            const u32 magnitude = signed_of(weight) > signed_of(negated) ? weight : negated;
            weights[index] = magnitude;
            total += magnitude;
        }
        if (signed_of(total) <= 0) {
            for (u32 index = 0u; index < count; ++index) weights[index] = 1u;
            total = count;
        }
        const u32 random = get_random_number(game);
        const s32 pick = remainder(signed_of(random), signed_of(total));
        u32 base = 0u;
        for (u32 index = 0u; index < count; ++index) {
            const u32 weight = weights[index];
            if (signed_of(weight) <= 0) continue;
            if (pick >= signed_of(base) && pick < signed_of(base + weight)) return values[index];
            base += weight;
        }
        break;
    }
    case 0x20u: {
        u32 low = evaluate_value_node(game, self, 0u);
        u32 high = evaluate_value_node(game, self, 0u);
        const u32 step = evaluate_value_node(game, self, 0u);
        if (signed_of(high) < signed_of(low)) std::swap(low, high);
        result = low;
        if (low == high) break;
        const u32 random = get_random_number(game);
        if (signed_of(step) < 2) {
            result = low + static_cast<u32>(remainder(signed_of(random), signed_of(high - low + 1u)));
        } else {
            const u32 slots = static_cast<u32>(quotient(signed_of(high - low), signed_of(step))) + 1u;
            result = low + static_cast<u32>(remainder(signed_of(random), signed_of(slots))) * step;
        }
        break;
    }
    default:
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C9145C, 0x45Du, text_08C91520, tag);
        }
        break;
    }
    return result;
}

} // namespace gt::game
