// Functions that share the helpers of this file.
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;      // the shared empty rep
constexpr u32 kEmptyStringChars = &g_empty_string_table;    // its characters (rep + 0xC)
constexpr u32 kSnprintf = 0x08B3767Cu;

// The Adhoc value helpers.
constexpr u32 kToStringSlot = 0x0Cu;              // std::string toString(this) (into *out)
constexpr u32 kToFloatSlot = 0x54u;               
// The text and unit helpers.
constexpr u32 kUnitSettings = &g_unit_system;        
// The .rodata texts (tools.disasm resolves the lui/addiu pairs to these addresses).
constexpr u32 kTextSpace = table_08CAEC4C;           // " "
constexpr u32 kTextPsLower = text_08CAEC50;         // "ps"
constexpr u32 kTextPs = text_08CAEC54;              // "PS"
constexpr u32 kTextPercentD = text_08CAEC60;        // "%d"
constexpr u32 kTextKgmUpper = text_08CAEC64;        // "KGM"
constexpr u32 kTextKgm = text_08CAED2C;             // "kgm" (the tag's input unit)
constexpr u32 kTextKgfm = text_08CAEC68;            // "kgfm" (the display torque unit)
constexpr u32 kTextPercent1f = text_08CAEC70;       // "%.1f"
constexpr u32 kTextKmLUpper = text_08CAEC78;        // "km/l"
constexpr u32 kTextKmL = text_08CAEC80;             // "km/L"
constexpr u32 kTextKmhUpper = text_08CAEC88;        // "KM/H"
constexpr u32 kTextKmh = text_08CAEC90;             // "km/h"
constexpr u32 kTextKgPsUpper = text_08CAEC98;       // "KG/PS"
constexpr u32 kTextHp = text_08CAECA0;              // "HP"
constexpr u32 kTextPercent2f = text_08CAECA4;       // "%.2f"
constexpr u32 kTextHpPerKg = text_08CAECAC;         // "HP/kg"
constexpr u32 kTextBhp = text_08CAECB4;             // "BHP"
constexpr u32 kTextBhpPerKg = text_08CAECB8;        // "BHP/kg"
constexpr u32 kTextCh = text_08CAECC0;              // "ch"
constexpr u32 kTextChPerKg = text_08CAECC4;         // "ch/kg"
constexpr u32 kTextCv = text_08CAECCC;              // "CV"
constexpr u32 kTextCvPerKg = text_08CAECD0;         // "CV/kg"
constexpr u32 kTextKw = text_08CAECD8;              // "kW"
constexpr u32 kTextKwPerKg = text_08CAECDC;         // "kW/kg"
constexpr u32 kTextPf = text_08CAECE4;              // "PF"
constexpr u32 kTextPfPerKg = text_08CAECE8;         // "PF/kg"
constexpr u32 kTextRpmUpper = text_08CAECF0;        // "RPM"
constexpr u32 kTextRpm = text_08CAECF4;             // "rpm"
constexpr u32 kTextKmUpper = text_08CAECF8;         // "KM"
constexpr u32 kTextKm = text_08CAECFC;              // "km"
constexpr u32 kTextMUpper = table_08CAED00;          // "M"
constexpr u32 kTextM = table_08CAED04;               // "m"
constexpr u32 kTextFt = text_08CAED0C;              // "ft"
constexpr u32 kTextInches = text_08CAED10;          // "inches"
constexpr u32 kTextCm = text_08CAED18;              // "cm"
constexpr u32 kTextMmUpper = text_08CAED1C;         // "MM"
constexpr u32 kTextMm = text_08CAED20;              // "mm"
constexpr u32 kTextOpen = table_08CAED24;            // "("
constexpr u32 kTextClose = table_08CAED28;           // ")"
constexpr u32 kTextKgPs = text_08CAED30;            // "kg/ps"
constexpr u32 kTextCmUpper = text_08CAED08;         // "CM"
constexpr u32 kTextSubstrWhat = text_08CAEC34;      
constexpr float kHorsepowerPerPs = std::bit_cast<float>(0x3F7C76F3u);  // 0.98619
constexpr float kKilowattPerPs = std::bit_cast<float>(0x3F3C49BAu);    // 0.7355
constexpr float kThousand = std::bit_cast<float>(0x447A0000u);         // 1000
constexpr float kSecondsPerHour = std::bit_cast<float>(0x45610000u);   // 3600
constexpr float kCmPerInch = std::bit_cast<float>(0x40228F5Cu);        // 2.54
constexpr float kMmPerInch = std::bit_cast<float>(0x41CB3333u);        // 25.4
constexpr u32 kDoubleHalfHigh = 0x3FE00000u;                            // 0.5, high word
constexpr u32 kNpos = 0xFFFFFFFFu;

// The frame slots of the original (offsets into its 0x2E0-byte frame).
constexpr u32 kInputSlot = 0x22Cu;      // the input text
constexpr u32 kOutputSlot = 0x230u;     // the accumulated result
constexpr u32 kTagSlot = 0x234u;        // the tag body
constexpr u32 kNumberSlot = 0x238u;     // its number text
constexpr u32 kUnitSlot = 0x23Cu;       // its unit text
constexpr u32 kSpaceSlot = 0x240u;      // " "
constexpr u32 kConvertedSlot = 0x244u;  // the converted tag
constexpr u32 kMarkerSlot = 0x290u;     // the leading '#' flag
constexpr u32 kBufferSlot = 0x248u;

// std::string::_M_leak when the characters are still shared (count >= 0), as every non-const
// operator[] of the original does.
void unshare(Game &game, u32 string) {
    const u32 data = word(game, string);
    if (signed_of(word(game, data - 4u)) >= 0) String_leak_hard(game, string);
}

// ~std::string: drop the rep's count and destroy it with the last reference (the shared empty rep is never counted).
void release_string(Game &game, u32 string) {
    const u32 chars = word(game, string);
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (signed_of(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// std::string::push_back for one byte (the copy-on-write layout above): grow when the capacity is short
// or the characters are shared, then store the byte, the unshared count and the new length.
void push_char(Game &game, const Frame &frame, u32 string, u32 value) {
    u32 data = word(game, string);
    const u32 size = word(game, data - 0xCu);
    const u32 grown = size + 1u;
    if (word(game, data - 8u) < grown || signed_of(word(game, data - 4u)) > 0) {
        reserve_byte_string_capacity(game, string, grown);
        data = word(game, string);
    }
    // The byte goes at the length the (possibly regrown) string reports now; the unshared count, the new length
    // and the terminator go through a fresh read of the string's pointer (0x08A47AD8 reloads it).
    put8(game, data + word(game, data - 0xCu), value);
    const u32 final_data = word(game, string);
    put(game, final_data - 4u, 0u);
    put(game, final_data - 0xCu, grown);
    put8(game, final_data + grown, 0u);
}

void make_c_string(Game &game, const Frame &frame, u32 out, u32 text, u32 allocator) {
    String_from_text(game, out, text, frame.at(allocator));
}
void append_c_string(Game &game, u32 out, u32 text) {
    String_append_text(game, out, text, gt_libc_strlen(game, text));
}
bool same_text(Game &game, u32 text, u32 literal) {
    return static_cast<u32>(gt_libc_strcmp(game, text, literal)) == 0u;
}

// A std::string's char through its non-const operator[]: unshare first, then read.
s32 string_char(Game &game, u32 string, u32 index) {
    unshare(game, string);
    return s8_at(game, word(game, string) + index);
}

// text = std::string(number's characters); holder = a new Adhoc string; its toFloat is returned. The holder and the text are left
// for the caller to destroy and release at the original's points.
float number_to_float(Game &game, const Frame &frame, u32 text, u32 allocator, u32 holder) {
    make_c_string(game, frame, frame.at(text), word(game, frame.at(kNumberSlot)), allocator);
    StringObject_make(game, frame.at(holder), frame.at(text));
    const u32 object = word(game, frame.at(holder));
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = word(game, word(game, object) + kToFloatSlot);
    return call_pointer(game, method, {object}).f0;
}

// (double)value + 0.5 -> int: the rounding the "%d" handlers use.
u32 rounded_int(Game &game, float value) {
    const u64 wide = float_to_double(game, value);
    const u64 sum = double_add(game, static_cast<u32>(wide), static_cast<u32>(wide >> 32), 0u, kDoubleHalfHigh);
    return convert_double_to_int(game, static_cast<u32>(sum), static_cast<u32>(sum >> 32));
}
void print_number(Game &game, const Frame &frame, u32 number) {
    call_address(game, kSnprintf, {frame.at(kBufferSlot), 0x40u, kTextPercentD, number});
}
// A "%.1f" / "%.2f" of a float: the double goes in t0:t1.
void print_decimal(Game &game, const Frame &frame, u32 format, float value) {
    const u64 wide = float_to_double(game, value);
    call_address(game, kSnprintf, {frame.at(kBufferSlot), 0x40u, format, 0u, static_cast<u32>(wide), static_cast<u32>(wide >> 32)});
}
// converted = normalize(std::string(buffer)) + " ", through three temporary strings.
void store_decimal(Game &game, const Frame &frame, u32 characters, u32 allocator, u32 normalized, u32 joined) {
    make_c_string(game, frame, frame.at(characters), frame.at(kBufferSlot), allocator);
    copy_with_decimal_comma(game, frame.at(normalized), frame.at(characters));
    concatenate_strings(game, frame.at(joined), frame.at(normalized), frame.at(kSpaceSlot));
    String_assign(game, frame.at(kConvertedSlot), frame.at(joined));
    release_string(game, frame.at(joined));
    release_string(game, frame.at(normalized));
    release_string(game, frame.at(characters));
}

// 0x08A49F28: append the converted tag to the result and release the per-tag strings.
void append_converted(Game &game, const Frame &frame) {
    const u32 temporary = frame.at(0x21Cu);
    make_c_string(game, frame, temporary, word(game, frame.at(kConvertedSlot)), 0x5Eu);
    release_string(game, frame.at(kConvertedSlot));
    release_string(game, frame.at(kSpaceSlot));
    append_byte_string_in_place(game, frame.at(kOutputSlot), temporary);
    release_string(game, temporary);
    release_string(game, frame.at(kUnitSlot));
    release_string(game, frame.at(kNumberSlot));
    release_string(game, frame.at(kTagSlot));
}

// 0x08A49D5C: with the '#' flag, wrap the converted value as "<number> <unit>(<converted>)" first.
void finish_conversion(Game &game, const Frame &frame, u32 marker) {
    if (marker != 0u) {
        const u32 number = frame.at(0x84u);
        const u32 with_space = frame.at(0x88u);
        const u32 with_unit = frame.at(0x8Cu);
        const u32 opened = frame.at(0x90u);
        const u32 with_value = frame.at(0x94u);
        const u32 closed = frame.at(0x98u);
        copy_with_decimal_comma(game, number, frame.at(kNumberSlot));
        concatenate_strings(game, with_space, number, frame.at(kSpaceSlot));
        concatenate_strings(game, with_unit, with_space, frame.at(kUnitSlot));
        String_copy(game, opened, with_unit);
        String_append_text(game, opened, kTextOpen, 1u);
        concatenate_strings(game, with_value, opened, frame.at(kConvertedSlot));
        String_copy(game, closed, with_value);
        String_append_text(game, closed, kTextClose, 1u);
        String_assign(game, frame.at(kConvertedSlot), closed);
        release_string(game, closed);
        release_string(game, with_value);
        release_string(game, opened);
        release_string(game, with_unit);
        release_string(game, with_space);
        release_string(game, number);
    }
    append_converted(game, frame);
}

// --- the unit handlers -----------------------------------------------------------------------------

// ps / PS (0x08A47B58): the power in the display unit, rounded to whole numbers, with its text.
void convert_ps(Game &game, const Frame &frame) {
    const bool unit_matches = same_text(game, UnitSystem_get_unit_of_power(game, kUnitSettings), kTextPs);
    u32 marker = word(game, frame.at(kMarkerSlot));  // lw s3 after the strcmp, then movz on its result
    if (unit_matches) marker = 0u;
    const u32 text = frame.at(0x20Cu);
    const u32 holder = frame.at(0x210u);
    const float raw = number_to_float(game, frame, 0x20Cu, 0x7Cu, 0x210u);
    const float value = UnitSystem_get_power_for_display(game, kUnitSettings, raw);
    const u32 number = rounded_int(game, value);
    gt_core_holder_destroy(game, holder);
    release_string(game, text);
    print_number(game, frame, number);
    make_c_string(game, frame, frame.at(0x204u), frame.at(kBufferSlot), 0x7Bu);
    concatenate_strings(game, frame.at(0x208u), frame.at(0x204u), frame.at(kSpaceSlot));
    String_assign(game, frame.at(kConvertedSlot), frame.at(0x208u));
    release_string(game, frame.at(0x208u));
    release_string(game, frame.at(0x204u));
    append_c_string(game, frame.at(kConvertedSlot), UnitSystem_get_unit_of_power(game, kUnitSettings));
    finish_conversion(game, frame, marker);
}

// kgm / KGM (0x08A47D20): torque, "%.1f", or the number itself when the display already shows kgfm.
void convert_torque(Game &game, const Frame &frame) {
    const u32 unit_text = UnitSystem_get_unit_of_torque(game, kUnitSettings);
    if (same_text(game, unit_text, kTextKgfm)) {
        copy_with_decimal_comma(game, frame.at(0x1F8u), frame.at(kNumberSlot));
        concatenate_strings(game, frame.at(0x1FCu), frame.at(0x1F8u), frame.at(kSpaceSlot));
        const u32 shown = UnitSystem_get_unit_of_torque(game, kUnitSettings);
        String_copy(game, frame.at(0x200u), frame.at(0x1FCu));  // 08A47D78: a1 = s2 (the number + space), not the unit text
        append_c_string(game, frame.at(0x200u), shown);
        String_assign(game, frame.at(kConvertedSlot), frame.at(0x200u));
        release_string(game, frame.at(0x200u));
        release_string(game, frame.at(0x1FCu));
        release_string(game, frame.at(0x1F8u));
        append_converted(game, frame);
        return;
    }
    const u32 text = frame.at(0x1F0u);
    const u32 holder = frame.at(0x1F4u);
    const float raw = number_to_float(game, frame, 0x1F0u, 0x7Au, 0x1F4u);
    const float value = UnitSystem_get_torque_for_display(game, kUnitSettings, raw);
    gt_core_holder_destroy(game, holder);
    release_string(game, text);
    print_decimal(game, frame, kTextPercent1f, value);
    store_decimal(game, frame, 0x1E4u, 0x79u, 0x1E8u, 0x1ECu);
    append_c_string(game, frame.at(kConvertedSlot), UnitSystem_get_unit_of_torque(game, kUnitSettings));
    finish_conversion(game, frame, word(game, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// km/L and km/l (0x08A47FFC): fuel consumption, "%.1f".
void convert_fuel(Game &game, const Frame &frame) {
    const bool unit_matches = same_text(game, get_fuel_unit_text(game, kUnitSettings), kTextKmL);
    u32 marker = word(game, frame.at(kMarkerSlot));  // lw s3 after the strcmp, then movz on its result
    if (unit_matches) marker = 0u;
    const u32 text = frame.at(0x1DCu);
    const u32 holder = frame.at(0x1E0u);
    const float raw = number_to_float(game, frame, 0x1DCu, 0x78u, 0x1E0u);
    const float value = convert_fuel_value(game, kUnitSettings, raw);
    gt_core_holder_destroy(game, holder);
    release_string(game, text);
    print_decimal(game, frame, kTextPercent1f, value);
    store_decimal(game, frame, 0x1D0u, 0x77u, 0x1D4u, 0x1D8u);
    append_c_string(game, frame.at(kConvertedSlot), get_fuel_unit_text(game, kUnitSettings));
    finish_conversion(game, frame, marker);
}

// km/h and KM/H (0x08A481E4): the tag is km/h, converted through m/s, rounded to whole numbers.
void convert_speed(Game &game, const Frame &frame) {
    const bool unit_matches = same_text(game, UnitSystem_get_unit_of_velocity(game, kUnitSettings), kTextKmh);
    u32 marker = word(game, frame.at(kMarkerSlot));  // lw s3 after the strcmp, then movz on its result
    if (unit_matches) marker = 0u;
    const u32 text = frame.at(0x1C8u);
    const u32 holder = frame.at(0x1CCu);
    const float raw = number_to_float(game, frame, 0x1C8u, 0x76u, 0x1CCu);
    const float metres_per_second = psp_mul(raw, kThousand) / kSecondsPerHour;
    const float value = UnitSystem_get_velocity_for_display(game, kUnitSettings, metres_per_second);
    const u32 number = rounded_int(game, value);
    gt_core_holder_destroy(game, holder);
    release_string(game, text);
    print_number(game, frame, number);
    store_decimal(game, frame, 0x1BCu, 0x75u, 0x1C0u, 0x1C4u);
    append_c_string(game, frame.at(kConvertedSlot), UnitSystem_get_unit_of_velocity(game, kUnitSettings));
    finish_conversion(game, frame, marker);
}

// One of the power-to-weight conversions (0x08A486C8..): 1 / (value * factor) or 1 / value, "%.2f".
void convert_per_kilogram(Game &game, const Frame &frame, bool scale, float factor,
                          u32 suffix, u32 suffix_length, u32 text_slot, u32 text_allocator, u32 holder_slot, u32 characters_slot,
                          u32 characters_allocator, u32 normalized_slot, u32 plus_slot) {
    const u32 text = frame.at(text_slot);
    const u32 holder = frame.at(holder_slot);
    const float raw = number_to_float(game, frame, text_slot, text_allocator, holder_slot);
    const float scaled = scale ? psp_mul(raw, factor) : raw;
    const float value = 1.0f / scaled;  // the original's div.s of 1.0 by the scaled value
    gt_core_holder_destroy(game, holder);
    release_string(game, text);
    print_decimal(game, frame, kTextPercent2f, value);
    store_decimal(game, frame, characters_slot, characters_allocator, normalized_slot, plus_slot);
    String_append_text(game, frame.at(kConvertedSlot), suffix, suffix_length);
}

// kg/ps and KG/PS (0x08A483FC): a power-to-weight ratio; the conversion depends on the display power
// unit (PS, HP, BHP, ch, CV, kW, PF), and an unknown one copies the tag through.
void convert_power_weight(Game &game, const Frame &frame) {
    const u32 power = UnitSystem_get_unit_of_power(game, kUnitSettings);
    if (same_text(game, power, kTextPs)) {
        copy_with_decimal_comma(game, frame.at(0x1B0u), frame.at(kNumberSlot));
        concatenate_strings(game, frame.at(0x1B4u), frame.at(0x1B0u), frame.at(kSpaceSlot));
        concatenate_strings(game, frame.at(0x1B8u), frame.at(0x1B4u), frame.at(kUnitSlot));
        String_assign(game, frame.at(kConvertedSlot), frame.at(0x1B8u));
        release_string(game, frame.at(0x1B8u));
        release_string(game, frame.at(0x1B4u));
        release_string(game, frame.at(0x1B0u));
        append_converted(game, frame);
        return;
    }
    const u32 next = UnitSystem_get_unit_of_power(game, kUnitSettings);
    if (same_text(game, next, kTextHp)) {
        convert_per_kilogram(game, frame, true, kHorsepowerPerPs, kTextHpPerKg, 5u, 0x1A8u, 0x74u, 0x1ACu, 0x19Cu, 0x73u,
                             0x1A0u, 0x1A4u);
    } else if (same_text(game, UnitSystem_get_unit_of_power(game, kUnitSettings), kTextBhp)) {
        convert_per_kilogram(game, frame, true, kHorsepowerPerPs, kTextBhpPerKg, 6u, 0x194u, 0x72u, 0x198u, 0x188u, 0x71u,
                             0x18Cu, 0x190u);
    } else if (same_text(game, UnitSystem_get_unit_of_power(game, kUnitSettings), kTextCh)) {
        convert_per_kilogram(game, frame, false, 1.0f, kTextChPerKg, 5u, 0x180u, 0x70u, 0x184u, 0x174u, 0x6Fu,
                             0x178u, 0x17Cu);
    } else if (same_text(game, UnitSystem_get_unit_of_power(game, kUnitSettings), kTextCv)) {
        convert_per_kilogram(game, frame, true, kHorsepowerPerPs, kTextCvPerKg, 5u, 0x16Cu, 0x6Eu, 0x170u, 0x160u, 0x6Du,
                             0x164u, 0x168u);
    } else if (same_text(game, UnitSystem_get_unit_of_power(game, kUnitSettings), kTextKw)) {
        convert_per_kilogram(game, frame, true, kKilowattPerPs, kTextKwPerKg, 5u, 0x158u, 0x6Cu, 0x15Cu, 0x14Cu, 0x6Bu,
                             0x150u, 0x154u);
    } else if (same_text(game, UnitSystem_get_unit_of_power(game, kUnitSettings), kTextPf)) {
        convert_per_kilogram(game, frame, false, 1.0f, kTextPfPerKg, 5u, 0x144u, 0x6Au, 0x148u, 0x138u, 0x69u,
                             0x13Cu, 0x140u);
    } else {
        concatenate_strings(game, frame.at(0xA0u), frame.at(kNumberSlot), frame.at(kSpaceSlot));
        concatenate_strings(game, frame.at(0xA4u), frame.at(0xA0u), frame.at(kUnitSlot));
        String_assign(game, frame.at(kConvertedSlot), frame.at(0xA4u));
        release_string(game, frame.at(0xA4u));
        release_string(game, frame.at(0xA0u));
        finish_conversion(game, frame, word(game, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
        return;
    }
    finish_conversion(game, frame, word(game, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// rpm and RPM (0x08A49080): the number itself when the display shows rpm, otherwise rounded whole.
void convert_rpm(Game &game, const Frame &frame) {
    if (same_text(game, UnitSystem_get_unit_of_rpm(game, kUnitSettings), kTextRpm)) {
        concatenate_strings(game, frame.at(0x128u), frame.at(kNumberSlot), frame.at(kSpaceSlot));
        const u32 shown = UnitSystem_get_unit_of_rpm(game, kUnitSettings);
        String_copy(game, frame.at(0x12Cu), frame.at(0x128u));  // a1 = the concat result, as at 08A47D78
        append_c_string(game, frame.at(0x12Cu), shown);
        String_assign(game, frame.at(kConvertedSlot), frame.at(0x12Cu));
        release_string(game, frame.at(0x12Cu));
        release_string(game, frame.at(0x128u));
        append_converted(game, frame);
        return;
    }
    const u32 text = frame.at(0x120u);
    const u32 holder = frame.at(0x124u);
    const float raw = number_to_float(game, frame, 0x120u, 0x68u, 0x124u);
    const u32 number = rounded_int(game, raw);
    print_number(game, frame, number);
    gt_core_holder_destroy(game, holder);
    release_string(game, text);
    make_c_string(game, frame, frame.at(0x118u), frame.at(kBufferSlot), 0x67u);
    concatenate_strings(game, frame.at(0x11Cu), frame.at(0x118u), frame.at(kSpaceSlot));
    String_assign(game, frame.at(kConvertedSlot), frame.at(0x11Cu));
    release_string(game, frame.at(0x11Cu));
    release_string(game, frame.at(0x118u));
    append_c_string(game, frame.at(kConvertedSlot), UnitSystem_get_unit_of_rpm(game, kUnitSettings));
    finish_conversion(game, frame, word(game, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// km and KM (0x08A492EC): kilometres through metres, then "%.1f" of the display length.
void convert_kilometre(Game &game, const Frame &frame) {
    const bool unit_matches = same_text(game, func_08B48E10(game, kUnitSettings), kTextKm);
    u32 marker = word(game, frame.at(kMarkerSlot));  // lw s3 after the strcmp, then movz on its result
    if (unit_matches) marker = 0u;
    const u32 text = frame.at(0x110u);
    const u32 holder = frame.at(0x114u);
    const float raw = number_to_float(game, frame, 0x110u, 0x66u, 0x114u);
    const float metres = psp_mul(raw, kThousand);
    const float value = convert_metres_to_distance_unit(game, kUnitSettings, metres);
    gt_core_holder_destroy(game, holder);
    release_string(game, text);
    print_decimal(game, frame, kTextPercent1f, value);
    store_decimal(game, frame, 0x104u, 0x65u, 0x108u, 0x10Cu);
    append_c_string(game, frame.at(kConvertedSlot), func_08B48E10(game, kUnitSettings));
    finish_conversion(game, frame, marker);
}

// m and M (0x08A494DC): metres, "%.1f" when the display distance is feet.
void convert_metre(Game &game, const Frame &frame) {
    if (same_text(game, func_08B48E44(game, kUnitSettings), kTextM)) {
        copy_with_decimal_comma(game, frame.at(0xF8u), frame.at(kNumberSlot));
        concatenate_strings(game, frame.at(0xFCu), frame.at(0xF8u), frame.at(kSpaceSlot));
        const u32 shown = func_08B48E44(game, kUnitSettings);
        String_copy(game, frame.at(0x100u), frame.at(0xFCu));
        append_c_string(game, frame.at(0x100u), shown);
        String_assign(game, frame.at(kConvertedSlot), frame.at(0x100u));
        release_string(game, frame.at(0x100u));
        release_string(game, frame.at(0xFCu));
        release_string(game, frame.at(0xF8u));
        append_converted(game, frame);
        return;
    }
    const u32 text = frame.at(0xF0u);
    const u32 holder = frame.at(0xF4u);
    const float raw = number_to_float(game, frame, 0xF0u, 0x64u, 0xF4u);
    const float value = UnitSystem_get_course_height_for_display(game, kUnitSettings, raw);
    gt_core_holder_destroy(game, holder);
    release_string(game, text);
    print_decimal(game, frame, kTextPercent1f, value);
    store_decimal(game, frame, 0xE4u, 0x63u, 0xE8u, 0xECu);
    append_c_string(game, frame.at(kConvertedSlot), func_08B48E44(game, kUnitSettings));
    finish_conversion(game, frame, word(game, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// cm and CM (0x08A497B4): the tag text when the display distance is not feet, inches otherwise.
void convert_centimetre(Game &game, const Frame &frame) {
    if (!same_text(game, func_08B48E44(game, kUnitSettings), kTextFt)) {
        concatenate_strings(game, frame.at(0xC8u), frame.at(kNumberSlot), frame.at(kSpaceSlot));
        String_copy(game, frame.at(0xCCu), frame.at(0xC8u));
        String_append_text(game, frame.at(0xCCu), kTextCm, 2u);
        String_assign(game, frame.at(kConvertedSlot), frame.at(0xCCu));
        release_string(game, frame.at(0xCCu));
        release_string(game, frame.at(0xC8u));
        append_converted(game, frame);
        return;
    }
    const u32 text = frame.at(0xDCu);
    const u32 holder = frame.at(0xE0u);
    const float raw = number_to_float(game, frame, 0xDCu, 0x62u, 0xE0u);
    const float value = raw / kCmPerInch;
    gt_core_holder_destroy(game, holder);
    release_string(game, text);
    print_decimal(game, frame, kTextPercent1f, value);
    store_decimal(game, frame, 0xD0u, 0x61u, 0xD4u, 0xD8u);
    String_append_text(game, frame.at(kConvertedSlot), kTextInches, 6u);
    finish_conversion(game, frame, word(game, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// mm and MM (0x08A49A28): the normalized tag text when the display distance is not feet, inches otherwise.
void convert_millimetre(Game &game, const Frame &frame) {
    if (!same_text(game, func_08B48E44(game, kUnitSettings), kTextFt)) {
        copy_with_decimal_comma(game, frame.at(0xA8u), frame.at(kNumberSlot));
        concatenate_strings(game, frame.at(0xACu), frame.at(0xA8u), frame.at(kSpaceSlot));
        String_copy(game, frame.at(0xB0u), frame.at(0xACu));
        String_append_text(game, frame.at(0xB0u), kTextMm, 2u);
        String_assign(game, frame.at(kConvertedSlot), frame.at(0xB0u));
        release_string(game, frame.at(0xB0u));
        release_string(game, frame.at(0xACu));
        release_string(game, frame.at(0xA8u));
        append_converted(game, frame);
        return;
    }
    const u32 text = frame.at(0xC0u);
    const u32 holder = frame.at(0xC4u);
    const float raw = number_to_float(game, frame, 0xC0u, 0x60u, 0xC4u);
    const float value = raw / kMmPerInch;
    gt_core_holder_destroy(game, holder);
    release_string(game, text);
    print_decimal(game, frame, kTextPercent1f, value);
    store_decimal(game, frame, 0xB4u, 0x5Fu, 0xB8u, 0xBCu);
    String_append_text(game, frame.at(kConvertedSlot), kTextInches, 6u);
    finish_conversion(game, frame, word(game, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// Any other unit text: number + " " + the unit text, no conversion (0x08A4A24C).
void convert_default(Game &game, const Frame &frame) {
    copy_with_decimal_comma(game, frame.at(0x9Cu), frame.at(kNumberSlot));
    concatenate_strings(game, frame.at(0xA0u), frame.at(0x9Cu), frame.at(kSpaceSlot));
    concatenate_strings(game, frame.at(0xA4u), frame.at(0xA0u), frame.at(kUnitSlot));
    String_assign(game, frame.at(kConvertedSlot), frame.at(0xA4u));
    release_string(game, frame.at(0xA4u));
    release_string(game, frame.at(0xA0u));
    release_string(game, frame.at(0x9Cu));
    append_converted(game, frame);
}

// The dispatch chain of 0x08A47B34..0x08A4A24C.
void convert_tag(Game &game, const Frame &frame) {
    // 0x08A47B04: the " " used between the number and its unit text, and the empty converted tag.
    make_c_string(game, frame, frame.at(kSpaceSlot), kTextSpace, 0x7Du);
    put(game, frame.at(kConvertedSlot), kEmptyStringChars);
    const u32 unit = word(game, frame.at(kUnitSlot));
    if (same_text(game, unit, kTextPsLower) || same_text(game, unit, kTextPs)) {
        convert_ps(game, frame);
    } else if (same_text(game, unit, kTextKgm) || same_text(game, unit, kTextKgmUpper)) {
        convert_torque(game, frame);
    } else if (same_text(game, unit, kTextKmL) || same_text(game, unit, kTextKmLUpper)) {
        convert_fuel(game, frame);
    } else if (same_text(game, unit, kTextKmh) || same_text(game, unit, kTextKmhUpper)) {
        convert_speed(game, frame);
    } else if (same_text(game, unit, kTextKgPs) || same_text(game, unit, kTextKgPsUpper)) {
        convert_power_weight(game, frame);
    } else if (same_text(game, unit, kTextRpm) || same_text(game, unit, kTextRpmUpper)) {
        convert_rpm(game, frame);
    } else if (same_text(game, unit, kTextKm) || same_text(game, unit, kTextKmUpper)) {
        convert_kilometre(game, frame);
    } else if (same_text(game, unit, kTextM) || same_text(game, unit, kTextMUpper)) {
        convert_metre(game, frame);
    } else if (same_text(game, unit, kTextCm) || same_text(game, unit, kTextCmUpper)) {
        convert_centimetre(game, frame);
    } else if (same_text(game, unit, kTextMm) || same_text(game, unit, kTextMmUpper)) {
        convert_millimetre(game, frame);
    } else {
        convert_default(game, frame);
    }
}

// The tag body split into number and unit text (0x08A47838..0x08A47B00).
void parse_tag(Game &game, const Frame &frame) {
    const u32 tag = frame.at(kTagSlot);
    if (word(game, word(game, tag) - 0xCu) == 0u) return;
    for (u32 index = 0u;; ++index) {
        bool skip_character = false;
        if (index == 0u) {
            unshare(game, tag);
            const s32 first = s8_at(game, word(game, tag));
            put(game, frame.at(kMarkerSlot), 1u);
            if (first == 0x23) {
                skip_character = true;  // '#' sets the flag and is skipped; the split goes on (0x08A4789C -> 0x08A47AF4)
            } else {
                put(game, frame.at(kMarkerSlot), 0u);
            }
        }
        if (!skip_character) {
            const s32 character = string_char(game, tag, index);
            bool in_number = false;
            if (character >= 0x30) {
                // 0x08A478D4: a second read, then digits fall through to the number branch.
                if (string_char(game, tag, index) < 0x3A) in_number = true;
            }
            if (!in_number) {
                // 0x08A478FC: '.', ',' and ' ' are number characters too; anything else goes to the unit.
                if (string_char(game, tag, index) == 0x2E) {
                    in_number = true;
                } else if (string_char(game, tag, index) == 0x2C) {
                    in_number = true;
                } else if (string_char(game, tag, index) == 0x20) {
                    in_number = true;
                }
            }
            if (in_number) {
                // A space is skipped (0x08A479F8 -> 0x08A47AF4); ',' is stored as '.'.
                if (string_char(game, tag, index) != 0x20) {
                    if (string_char(game, tag, index) == 0x2C) {
                        push_char(game, frame, frame.at(kNumberSlot), 0x2E);
                    } else {
                        push_char(game, frame, frame.at(kNumberSlot),
                                  static_cast<u32>(string_char(game, tag, index)));
                    }
                }
            } else {
                push_char(game, frame, frame.at(kUnitSlot), static_cast<u32>(string_char(game, tag, index)));
            }
        }
        if (!(index + 1u < word(game, word(game, tag) - 0xCu))) return;
    }
}

} // namespace

// The Adhoc TextConv native: every "<number unit>" tag of the text in arguments[0] is converted to the unit the UnitSystem shows and
// the new string goes to the result holder. A leading '#' in a tag keeps "<number> <unit>(<converted>)".
GT_FUNCTION(0x08A47638u, adhoc_init_243388_TextConv, Void, (Game &game, u32 result, u32, Ptr<Object_08A47638_2> arguments)) {
    Frame frame(game, 0x2E0u);
    put(game, frame.at(0x294u), result);
    const u32 input = frame.at(kInputSlot);
    const u32 output = frame.at(kOutputSlot);

    const Ptr<Object_08A47638_object> object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 to_string = object->f0->fC;
    call_address(game, to_string, {input, object});
    put(game, frame.at(kMarkerSlot), 0u);
    put(game, output, kEmptyStringChars);

    Ptr<u8> position = 0u;
    while (position < word(game, word(game, input) - 0xCu)) {
        const Ptr<Object_08A47638_less> less = find_character(game, input, 0x3Cu, position);
        const Ptr<Object_08A47638_greater> greater = find_character(game, input, 0x3Eu, address_of(less->f0));
        if (less == kNpos || greater == kNpos) {
            // No tag: the rest of the text, then the result is built.
            const u32 rest_length = word(game, word(game, input) - 0xCu);
            if (rest_length < position) func_08B5AEDC(game, kTextSubstrWhat);
            const u32 rest = frame.at(0x228u);
            construct_substring(game, rest, input, position, rest_length - position);
            append_byte_string_in_place(game, output, rest);
            release_string(game, rest);
            break;
        }
        // The text before '<'.
        const u32 before_length = word(game, word(game, input) - 0xCu);
        if (before_length < position) func_08B5AEDC(game, kTextSubstrWhat);
        const u32 before = frame.at(0x224u);
        construct_substring(game, before, input, position, less - position);
        append_byte_string_in_place(game, output, before);
        release_string(game, before);
        // The tag body inside the brackets.
        const u32 after_less = less + 1u;
        const u32 inner_length = word(game, word(game, input) - 0xCu);
        if (inner_length < after_less) func_08B5AEDC(game, kTextSubstrWhat);
        const u32 inner = frame.at(0x220u);
        construct_substring(game, inner, input, after_less, greater - less - 1u);
        make_c_string(game, frame, frame.at(kTagSlot), word(game, inner), 0x82u);
        release_string(game, inner);
        put(game, frame.at(kNumberSlot), kEmptyStringChars);
        put(game, frame.at(kUnitSlot), kEmptyStringChars);
        parse_tag(game, frame);
        convert_tag(game, frame);
        position = address_of(greater->f1);
    }

    // The output text as a new Adhoc string in the result holder, then release.
    const u32 text = frame.at(0x214u);
    make_c_string(game, frame, text, word(game, output), 0x81u);
    const u32 holder = frame.at(0x218u);
    StringObject_make(game, holder, text);
    const u32 saved_result = word(game, frame.at(0x294u));
    if (saved_result != holder) gt_core_holder_reset(game, saved_result, word(game, holder));
    gt_core_holder_destroy(game, holder);
    release_string(game, text);
    release_string(game, output);
    release_string(game, input);
}

} // namespace gt::game
