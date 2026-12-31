// Functions from 0892C000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Releases the four pointers at +4, +8, +0xC, +0x10 and clears the byte at +0. v0 ends as the last loaded pointer (or the
// release's result when it was non-null), as the original leaves it.
GT_FUNCTION(0x0892C034u, free_buffers, Void, (Game &game, Ptr<u8> self)) {
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u}) {
        const u32 pointer = word(game, self + offset);
        if (pointer != 0u) {
            operator_delete_array(game, pointer);
            put(game, self + offset, 0u);
        }
    }
    *self = 0u;
}

GT_FUNCTION(0x0892C0B8u, func_0892C0B8, Void, (Game &game, Ptr<u8> self)) {
    free_buffers(game, self);
}

GT_FUNCTION(0x0892C0C0u, func_0892C0C0, Void, (Game &game, Ptr<u8> self)) {
    free_buffers(game, self);
}

GT_FUNCTION(0x0892C778u, func_0892C778, Word, (Game &game, Ptr<Object_0892C778> entry, u32 code)) {
    return entry->f4 + code * 576u;
}

GT_FUNCTION(0x0892C790u, func_0892C790, Word, (Game &game, Ptr<Object_0892C790> self, u32 index)) {
    return self->f8 + index * 576u;
}

// Byte `index` of the array at +0xC.
GT_FUNCTION(0x0892C7A8u, func_0892C7A8, Word, (Game &game, Ptr<Object_0892C7A8> self, u32 index)) {
    const Ptr<s8> element = self->fC + index;
    return static_cast<u32>(*element);
}

// Signed byte at *(self+0x10) + index.
GT_FUNCTION(0x0892C7B8u, func_0892C7B8, Word, (Game &game, Ptr<Object_0892C7B8> self, u32 index)) {
    const u32 base = self->f10;
    const Ptr<s8> element = base + index;
    return static_cast<u32>(*element);
}

// get_record_byte_by_key(first, second) -> the byte at +0x16 of the record load_record_by_key(SpecDB_instance(), a1, first, second, record)
// fills in the frame.
GT_FUNCTION(0x0892C7C8u, get_record_byte_by_key, Word, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> object = SpecDB_instance(game);
    load_record_by_key(game, object, second, first, second, frame.at(0u));
    return u8_at(game, frame.at(0x16u));
}

// is_record_flag_set(this, _, long long key): is_named_flag_set(this, the byte +0x16 of the record keyed by key in the
// table SpecDB_instance gives, load_record_by_key).
GT_FUNCTION(0x0892C810u, is_record_flag_set, Word, (Game &game, Ptr<u8> self, Ptr<Object_0892C810_1> name, u32 low, u32 high)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> table = SpecDB_instance(game);
    (void)load_record_by_key(game, table, name, low, high, frame.at(0u));
    return is_named_flag_set(game, self, u8_at(game, frame.at(22u)));
}

// SpecDB_get_tuner_id with other constants:
GT_FUNCTION(0x0892C86Cu, func_0892C86C, Word, (Game &game, Ptr<u8> name)) {
    return get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_keyed_value_entry_list), name, 0xFFFFFFFFu);
}

GT_FUNCTION(0x0892C880u, func_0892C880, Word, (Game &game, u32 key)) {
    return find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_keyed_value_entry_list), key);
}

GT_FUNCTION(0x0892C890u, SpecDB_get_maker_size, Word, (Game &game, Ptr<u32> size)) {
    *size = 0x60u;
    return data_maker_size;
}

// 0x0892C8A4 (name): tail call get_value_or_default(0x08CF2958, name, -1).
GT_FUNCTION(0x0892C8A4u, SpecDB_get_tuner_id, Word, (Game &game, Ptr<u8> name)) {
    return get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_tuner_id_entry_list), name, 0xFFFFFFFFu);
}

GT_FUNCTION(0x0892C8C8u, SpecDB_get_tuner_size, Word, (Game &game, Ptr<u32> size)) {
    *size = 0x72u;
    return data_tuner_size;
}

GT_FUNCTION(0x0892C950u, func_0892C950, Word, (Game &game, Ptr<u8> name)) {
    return get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_named_key_entry_list), name, 0xFFFFFFFFu);
}

GT_FUNCTION(0x0892C964u, func_0892C964, Word, (Game &game, u32 key)) {
    return find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_named_key_entry_list), key);
}

// Static constructor: registers three static objects.
GT_FUNCTION(0x0892C974u, init_static_entry_lists, Word, (Game &game, u32 initialize, u32 priority)) {
    {
        GT_FRAME(0x10u);
        if (initialize != 1u) return 1u;
        if (priority != 0xFFFFu) return 0xFFFFu;
        set_entries_and_count_2(game, &g_keyed_value_entry_list, data_maker_size);
        set_entries_and_count_2(game, &g_tuner_id_entry_list, data_tuner_size);
    }
    return set_entries_and_count_2(game, &g_named_key_entry_list, data_named_key_entries);
}

// copy_three_section_bytes(source, out, buffer): one of build_parameters_from_spec's section parsers: copies 3 fields of the loaded section into `out` (a leaf).
GT_FUNCTION(0x0892C9F0u, copy_three_section_bytes, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> out, Ptr<Object_0892C9F0_2> buffer)) {
    out->f178 = buffer->f3;
    out->f179 = buffer->f4;
    out->f17A = buffer->f5;
}

// copy_section_byte_fields(source, out, buffer): one of build_parameters_from_spec's section parsers: copies 40 fields of the loaded section into `out` (a leaf).
GT_FUNCTION(0x0892CA0Cu, copy_section_byte_fields, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<Object_0892CA0C_2> buffer)) {
    out->f182 = 0x6u;
    out->f28 = u8_at(game, source + 0x155u);
    out->f19C = buffer->fD;
    out->f19D = buffer->fE;
    out->f19E = buffer->fF;
    out->f19F = buffer->f10;
    out->f1A0 = buffer->f11;
    out->f1A1 = buffer->f12;
    out->f1A2 = buffer->f13;
    out->f1A3 = buffer->f14;
    out->f1A4 = buffer->f15;
    out->f1A5 = buffer->f16;
    out->f1A6 = buffer->f17;
    out->f180 = 0x6u;
    out->f1A7 = buffer->f18;
    out->f184 = buffer->f1;
    out->f185 = buffer->f2;
    out->f186 = buffer->f3;
    out->f187 = buffer->f4;
    out->f188 = buffer->f5;
    out->f189 = buffer->f6;
    out->f18A = buffer->f7;
    out->f18B = buffer->f8;
    out->f18C = buffer->f9;
    out->f18D = buffer->fA;
    out->f18E = buffer->fB;
    out->f181 = 0x6u;
    out->f18F = buffer->fC;
    out->f190 = buffer->f19;
    out->f191 = buffer->f1A;
    out->f192 = buffer->f1B;
    out->f193 = buffer->f1C;
    out->f194 = buffer->f1D;
    out->f195 = buffer->f1E;
    out->f196 = buffer->f1F;
    out->f197 = buffer->f20;
    out->f198 = buffer->f21;
    out->f199 = buffer->f22;
    out->f19A = buffer->f23;
    out->f19B = buffer->f24;
}

// copy_section_levels(source, out, buffer): the section's 24 halfwords +0x24.. to out+0xD8.., its 24 bytes +0x5A.. to the
// levels out+0xC0.., its byte +0x74 times 10 to out+0x108, and single fields to out+0x160, +0x120, +0xBD..+0xBF, +0x110,
// +0x111.
GT_FUNCTION(0x0892CB48u, copy_section_levels, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> out, Ptr<Object_0892CB48_2> buffer)) {
    for (u32 index = 0u; index < 24u; ++index) out->fD8[index] = buffer->f24[index];
    for (u32 index = 0u; index < 24u; ++index) out->fC0[index] = buffer->f5A[index];
    out->f108 = buffer->f74 * 10u;
    out->f160 = buffer->f58;
    out->f120 = buffer->f22;
    out->bonus_a = buffer->f57;
    out->bonus_b = buffer->bonus_b;
    out->level_count = buffer->level_count;
    out->f110 = buffer->f72;
    out->f111 = buffer->f73;
}

// copy_eleven_section_fields(source, out, buffer): one of build_parameters_from_spec's section parsers: copies 11 fields of the loaded section into `out` (a leaf).
GT_FUNCTION(0x0892CD18u, copy_eleven_section_fields, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<Object_0892CD18_2> buffer)) {
    out->f12C = buffer->f12;
    out->f12D = buffer->f13;
    out->f12A = u8_at(game, source + 0x126u);
    put8(game, out + 0x128u, buffer->f10);
    put8(game, out + 0x129u, buffer->f11);
    out->handling_b = buffer->handling_b;
    out->f174 = buffer->f4;
    out->f176 = buffer->f6;
    out->f164 = buffer->f8;
    out->f166 = buffer->fA;
    out->handling_a = buffer->handling_a;
}

// copy_section_and_source_halves(source, out, buffer): copies the section's halfword +0x1E and byte +0x29, source's 12 halfwords at
// +0x108 to out+0x138.., its +0x120 / +0x122 and the section's bytes +0x24 / +0x23 (out+0x156 cleared).
GT_FUNCTION(0x0892CD74u, copy_section_and_source_halves, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<Object_0892CD74_2> buffer)) {
    out->f152 = buffer->f1E;
    out->f154 = buffer->f29;
    for (u32 index = 0u; index < 12u; ++index) out->source_halves[index] = u16_at(game, source + 0x108u + index * 2u);
    out->f150 = u16_at(game, source + 0x120u);
    out->f157 = u8_at(game, source + 0x122u);
    out->f156 = 0u;
    out->last_valid_index = buffer->last_valid_index;
    out->f158 = buffer->f23;
}

// copy_eight_section_bytes(source, out, buffer): one of build_parameters_from_spec's section parsers: copies 8 fields of the loaded section into `out` (a leaf).
GT_FUNCTION(0x0892CDD4u, copy_eight_section_bytes, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<Object_0892CDD4_2> buffer)) {
    out->f168 = buffer->f3;
    out->f169 = buffer->fF;
    out->f16A = u8_at(game, source + 0x148u);
    out->f16B = u8_at(game, source + 0x149u);
    out->f16C = u8_at(game, source + 0x14Au);
    out->f16D = u8_at(game, source + 0x14Bu);
    out->f16E = u8_at(game, source + 0x14Cu);
    out->f16F = u8_at(game, source + 0x14Du);
}

GT_FUNCTION(0x0892CF9Cu, add_bonuses_and_scale, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> sums, Ptr<Object_0892CF9C_2> source)) {
    for (u32 offset = 0xC0u; offset < 0xD0u; ++offset)
        put8(game, sums + offset, static_cast<u8>(u8_at(game, (sums + offset))) + static_cast<u8>(source->f7));
    sums->bonus_a = static_cast<u8>(sums->bonus_a) + static_cast<u8>(source->bonus_a);
    const u32 first_old = (sums->f10A);
    const u32 second_old = (sums->f10C);
    const u32 first = static_cast<u32>((static_cast<s32>(first_old * (source->f0)) / 100));
    sums->f10A = first;
    const u32 second = static_cast<u32>((static_cast<s32>(second_old * (source->f2)) / 100));
    sums->f10C = second;
}

GT_FUNCTION(0x0892D1C0u, add_bonuses_and_scale_2, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> sums, Ptr<Object_0892D1C0_2> source)) {
    for (u32 offset = 0xC0u; offset < 0xD0u; ++offset)
        put8(game, sums + offset, static_cast<u8>(u8_at(game, (sums + offset))) + static_cast<u8>(source->f9));
    sums->bonus_a = static_cast<u8>(sums->bonus_a) + static_cast<u8>(source->bonus_a);
    const u32 first_old = (sums->f10A);
    const u32 second_old = (sums->f10C);
    const u32 first = static_cast<u32>((static_cast<s32>(first_old * (source->f4)) / 100));
    sums->f10A = first;
    const u32 second = static_cast<u32>((static_cast<s32>(second_old * (source->f6)) / 100));
    sums->f10C = second;
}

// 0x0892D3E0 (a1 = an object, a2 = four percentages as bytes at +3..+6): scales the halfwords at +0xB8 / +0xBA (unsigned) and
// +0x174 / +0x176 (signed) by the percentages (a division by 100 through the reciprocal multiply); v0 = the last quotient.
GT_FUNCTION(0x0892D3E0u, scale_handling_by_percent, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> object, Ptr<Object_0892D3E0_2> percent)) {
    const s32 scaled_ba = static_cast<s32>(object->handling_b * percent->handling_b_percent);
    const s32 scaled_b8 = static_cast<s32>(object->handling_a * percent->handling_a_percent);
    const s32 scaled_174 = static_cast<s32>(static_cast<u32>(static_cast<s16>(object->f174)) * percent->f5);
    const s32 scaled_176 = static_cast<s32>(static_cast<u32>(static_cast<s16>(object->f176)) * percent->f6);
    object->handling_b = static_cast<u32>(static_cast<s32>((static_cast<s64>(scaled_ba) * 0x51EB851FLL) >> 32)) >> 5;
    object->handling_a = static_cast<u32>(static_cast<s32>((static_cast<s64>(scaled_b8) * 0x51EB851FLL) >> 32)) >> 5;
    const s32 quotient_174 = (static_cast<s32>((static_cast<s64>(scaled_174) * 0x51EB851FLL) >> 32) >> 5) - (scaled_174 >> 31);
    object->f174 = static_cast<u32>(quotient_174);
    const s32 quotient_176 = (static_cast<s32>((static_cast<s64>(scaled_176) * 0x51EB851FLL) >> 32) >> 5) - (scaled_176 >> 31);
    object->f176 = static_cast<u32>(quotient_176);
}

// ---- 0x0892D520 ----
// a0 = unused, a1 = a state whose 16-bit fields are scaled by the bytes at a2 + 3..7, a2 = the byte source. Each field
// is multiplied by its byte and divided by 100 (`0x51EB851F` magic, the 16-bit word at +0xBA unsigned, the signed
// halves at +0x174 / +0x176 / +0x164 / +0x166 signed) and stored back truncated. v0 = the last value written (+0x164).
GT_FUNCTION(0x0892D520u, scale_five_fields_by_percent, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> state, Ptr<Object_0892D520_2> source)) {
    const u32 first = (state->handling_b * source->first_percent) / 100u;
    state->handling_b = first;
    const s32 second = (s16(state->f174) * static_cast<s32>(source->second_percent)) / 100;
    state->f174 = static_cast<u32>(second);
    const s32 third = (s16(state->f176) * static_cast<s32>(source->third_percent)) / 100;
    state->f176 = static_cast<u32>(third);
    const s32 fourth = (state->f164 * static_cast<s32>(source->f6)) / 100;
    state->f164 = static_cast<u32>(fourth);
    state->f166 = static_cast<u32>((state->f166 *
                                          static_cast<s32>(source->fifth_percent)) / 100);
}

// func_0892D700(source, out, buffer): one of build_parameters_from_spec's section parsers: copies 2 fields of `source` into `out` (a leaf).
GT_FUNCTION(0x0892D700u, func_0892D700, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out)) {
    out->f5 = u8_at(game, source + 0x153u);
    out->f6 = u8_at(game, source + 0x154u);
}

GT_FUNCTION(0x0892D714u, func_0892D714, Void, (Game &)) {
}

// 0x0892D71C (a0 = source, a1 = destination, source_halfword = a halfword): copies the byte at a0 + 0x15D to a1 + 0x11D and the
// halfword at source_halfword to a1 + 0x11E; v0 = the byte.
GT_FUNCTION(0x0892D71Cu, func_0892D71C, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<u16> source_halfword)) {
    const u32 value = u8_at(game, source + 0x15Du);
    out->f11D = static_cast<u8>(value);
    const u32 half = *source_halfword;
    out->f11E = static_cast<u16>(half);
}

// apply_four_byte_settings(source, out, buffer): the section's byte +5 to out+0x1C2, out+0x1C0 from interpolate_by_step(source, +9, +0xA,
// +8, source+0x14E or 1 when that is 0), its bytes +4 / +6 to out+0x1C1 / +0x1C3.
GT_FUNCTION(0x0892D730u, apply_four_byte_settings, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<Object_0892D730_2> buffer)) {
    GT_FRAME(0x10u);
    out->f1C2 = buffer->f5;
    const u32 rank = u8_at(game, source + 0x14Eu);
    out->f1C0 = interpolate_by_step(game, source, buffer->interpolation_start, buffer->interpolation_end, buffer->f8, rank != 0u ? rank : 1u);
    out->f1C1 = buffer->f4;
    out->f1C3 = buffer->f6;
}

// apply_packed_interpolated_settings(source, out, buffer): out+0x1BA..+0x1BF from four interpolate_by_step(source, b, c, a, d) answers and two
// copied bytes (d = source+0x14F or 1, +0x150, +0x151 or 1, +0x152), and out+0x1B8 packing the low two bits of the
// section's bytes +3, +9, +0xE, +0x14.
GT_FUNCTION(0x0892D794u, apply_packed_interpolated_settings, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<u8> buffer)) {
    GT_FRAME(0x20u);
    const auto b = [&](u32 offset) { return u32(buffer[offset]); };
    const auto or_one = [](u32 value) { return value != 0u ? value : 1u; };
    out->f1BA = interpolate_by_step(game, source, b(5u), b(6u), b(4u), or_one(u8_at(game, source + 0x14Fu)));
    out->f1BB = b(8u);
    out->f1BC = interpolate_by_step(game, source, b(0xBu), b(0xCu), b(0xAu), u8_at(game, source + 0x150u));
    out->f1BD = interpolate_by_step(game, source, b(0x10u), b(0x11u), b(0xFu), or_one(u8_at(game, source + 0x151u)));
    out->f1BE = b(0x13u);
    out->f1BF = interpolate_by_step(game, source, b(0x16u), b(0x17u), b(0x15u), u8_at(game, source + 0x152u));
    out->packed_settings = ((b(0x14u) & 3u) << 6) | ((b(0xEu) & 3u) << 4) | ((b(9u) & 3u) << 2) | (b(3u) & 3u);
}

// apply_corner_settings(source, out, buffer): the per-corner settings: 44 fields copied from the section and from source+0x131..
// +0x13D, ten interpolate_by_step(source, b, c, a, d) answers (the first eight in pairs sharing `a`,
// read once before the pair; d = source+0x13E .. +0x147), the
// section's byte +0x7A, source's halfwords +0x134 / +0x136 unless the section's byte +0x7D is set and its bytes +0x13A /
// +0x13B (widened) unless its byte +0x7B is set, then the byte +0x90 and source's halfwords +0x164 / +0x166.
GT_FUNCTION(0x0892D898u, apply_corner_settings, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<u8> buffer)) {
    GT_FRAME(0x20u);
    out->f92 = buffer[57u];
    out->f93 = buffer[58u];
    out->f94 = buffer[61u];
    out->f95 = buffer[62u];
    out->f5A = buffer[72u];
    out->f72 = buffer[73u];
    out->f1D0 = buffer[35u];
    out->f1D1 = buffer[36u];
    out->f1D2 = buffer[37u];
    out->f1D3 = buffer[38u];
    out->f1D8 = buffer[39u];
    out->f1D9 = buffer[40u];
    out->f1DA = buffer[41u];
    out->f1DB = buffer[42u];
    out->f1D4 = buffer[43u];
    out->f1D5 = buffer[44u];
    out->f1D6 = buffer[45u];
    out->f1D7 = buffer[46u];
    out->f1DC = buffer[47u];
    out->f1DD = buffer[48u];
    out->f1DE = buffer[49u];
    out->f1DF = buffer[50u];
    out->f90 = buffer[33u];
    out->f91 = buffer[34u];
    out->f5B = buffer[112u];
    out->f73 = buffer[113u];
    out->f5C = buffer[76u];
    out->f5E = buffer[78u];
    out->f60 = buffer[80u];
    out->f62 = buffer[82u];
    out->f74 = buffer[77u];
    out->f76 = buffer[79u];
    out->f78 = buffer[81u];
    out->f7A = buffer[83u];
    out->f66 = buffer[59u];
    out->f7E = buffer[60u];
    out->f65 = buffer[74u];
    out->f7D = buffer[75u];
    out->f88 = u8_at(game, source + 0x131u);
    out->f89 = u8_at(game, source + 0x132u);
    out->f8E = u8_at(game, source + 0x138u);
    out->f8F = u8_at(game, source + 0x139u);
    out->f8C = u8_at(game, source + 0x13Cu);
    out->f8D = u8_at(game, source + 0x13Du);
    const auto b = [&](u32 offset) { return u32(buffer[offset]); };
    const auto rate = [&](u32 target, u32 first, u32 second, u32 shared, u32 own) {
        put8(game, out + target, interpolate_by_step(game, source, b(first), b(second), shared, u8_at(game, source + own)));
    };
    const u32 first_shared = b(0x54u);
    rate(0x5Du, 0x55u, 0x56u, first_shared, 0x13Eu);
    rate(0x5Fu, 0x58u, 0x59u, first_shared, 0x13Fu);
    const u32 second_shared = b(0x5Bu);
    rate(0x61u, 0x5Cu, 0x5Du, second_shared, 0x13Eu);
    rate(0x63u, 0x5Fu, 0x60u, second_shared, 0x13Fu);
    const u32 third_shared = b(0x62u);
    rate(0x75u, 0x63u, 0x64u, third_shared, 0x142u);
    rate(0x77u, 0x66u, 0x67u, third_shared, 0x143u);
    const u32 fourth_shared = b(0x69u);
    rate(0x79u, 0x6Au, 0x6Bu, fourth_shared, 0x144u);
    rate(0x7Bu, 0x6Du, 0x6Eu, fourth_shared, 0x145u);
    rate(0x59u, 0x73u, 0x74u, b(0x72u), 0x146u);
    rate(0x71u, 0x77u, 0x78u, b(0x76u), 0x147u);
    out->fA8 = b(0x7Au);
    if (b(0x7Du) == 0u) {
        out->f9A = u16_at(game, source + 0x134u);
        out->f9C = u16_at(game, source + 0x136u);
    }
    if (b(0x7Bu) == 0u) {
        out->f68 = u8_at(game, source + 0x13Au);
        out->f80 = u8_at(game, source + 0x13Bu);
    }
    out->f29 = b(0x90u);
    out->f6A = u16_at(game, source + 0x164u);
    out->f82 = u16_at(game, source + 0x166u);
}

// apply_two_interpolated_settings(source, out, buffer): out+0x1A8 / +0x1A9 from interpolate_by_step(source, b, c, a, d) with the section's bytes
// +4, +5, +3 and source+0x127, then +8, +9, +7 and source+0x128.
GT_FUNCTION(0x0892DBB4u, apply_two_interpolated_settings, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<Object_0892DBB4_2> buffer)) {
    GT_FRAME(0x10u);
    out->f1A8 = interpolate_by_step(game, source, buffer->first_interpolation_start, buffer->first_interpolation_end, buffer->first_interpolation_step, u8_at(game, source + 0x127u));
    out->f1A9 = interpolate_by_step(game, source, buffer->second_interpolation_start, buffer->second_interpolation_end, buffer->second_interpolation_step, u8_at(game, source + 0x128u));
}

GT_FUNCTION(0x0892E41Cu, func_0892E41C, Void, (Game &)) {
}

// Fills the 0x690-byte record `out` from the sections of `source`, whose 64-bit offsets sit at source+0x18..+0x104: each section is
// loaded into a frame buffer and parsed by its own function; optional ones are skipped when their offset is -1 (both words).
// Then the header (offset 0) gives out+1 / +4, the unused slots are reset and single fields are copied from `source`.
GT_FUNCTION(0x0892E51Cu, build_parameters_from_spec, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(Object_0892CB48_2, buffer, 0x20u);
    gt_libc_memset(game, address_of(out->f0), 0u, 0x690u);
    out->f10A = 1000u;
    out->f10C = 100u;
    out->f113 = 0u;
    const auto load = [&](u32 offset, Ptr<Object_0880D054_2> into) {
        const Ptr<Object_089364AC> handle = SpecDB_instance(game);
        load_record_by_key(game, handle, 0u, word(game, source + offset), word(game, source + offset + 4u), into);
    };
    const auto present = [&](u32 offset) {
        return word(game, source + offset) != 0xFFFFFFFFu || word(game, source + offset + 4u) != 0xFFFFFFFFu;
    };
    load(0x18u, pointer_cast<Object_0880D054_2>(&buffer));
    copy_three_section_bytes(game, source, out, pointer_cast<Object_0892C9F0_2>(&buffer));
    load(0x20u, pointer_cast<Object_0880D054_2>(&buffer));
    apply_two_interpolated_settings(game, source, out, pointer_cast<Object_0892DBB4_2>(&buffer));
    load(0x68u, pointer_cast<Object_0880D054_2>(&buffer));
    copy_section_byte_fields(game, source, out, pointer_cast<Object_0892CA0C_2>(&buffer));
    load(0x28u, pointer_cast<Object_0880D054_2>(&buffer));
    copy_record_fields_2(game, source, out, pointer_cast<Object_0892DC20_2>(&buffer));
    load(0x30u, pointer_cast<Object_0880D054_2>(&buffer));
    copy_section_levels(game, source, out, &buffer);
    load(0x38u, pointer_cast<Object_0880D054_2>(&buffer));
    copy_eleven_section_fields(game, source, out, pointer_cast<Object_0892CD18_2>(&buffer));
    load(0x40u, pointer_cast<Object_0880D054_2>(&buffer));
    copy_section_and_source_halves(game, source, out, pointer_cast<Object_0892CD74_2>(&buffer));
    load(0x48u, pointer_cast<Object_0880D054_2>(&buffer));
    apply_corner_settings(game, source, out, pointer_cast<u8>(&buffer));
    load(0x50u, pointer_cast<Object_0880D054_2>(&buffer));
    copy_eight_section_bytes(game, source, out, pointer_cast<Object_0892CDD4_2>(&buffer));
    load(0x58u, pointer_cast<Object_0880D054_2>(&buffer));
    load_lower_blocks(game, source, out, address_of(buffer));
    load(0x60u, pointer_cast<Object_0880D054_2>(&buffer));
    load_upper_blocks(game, source, out, address_of(buffer));
    if (present(0x70u)) {
        load(0x70u, pointer_cast<Object_0880D054_2>(&buffer));
        scale_two_fields_by_factors(game, source, out, pointer_cast<Object_0892CE18_2>(&buffer));
    }
    load(0x78u, pointer_cast<Object_0880D054_2>(&buffer));
    scale_and_copy_fields(game, source, out, pointer_cast<Object_0892CE74_2>(&buffer));
    if (present(0x80u)) {
        load(0x80u, pointer_cast<Object_0880D054_2>(&buffer));
        scale_two_fields_by_percent(game, source, out, pointer_cast<Object_0892CF40_2>(&buffer));
    }
    if (present(0x88u)) {
        load(0x88u, pointer_cast<Object_0880D054_2>(&buffer));
        add_bonuses_and_scale(game, source, out, pointer_cast<Object_0892CF9C_2>(&buffer));
    }
    if (present(0x90u)) {
        load(0x90u, pointer_cast<Object_0880D054_2>(&buffer));
        scale_two_fields_by_percent_2(game, source, out, pointer_cast<Object_0892D108_2>(&buffer));
    }
    if (present(0x98u)) {
        load(0x98u, pointer_cast<Object_0880D054_2>(&buffer));
        scale_two_fields_by_percent_3(game, source, out, pointer_cast<Object_0892D164_2>(&buffer));
    }
    if (present(0xA0u)) {
        load(0xA0u, pointer_cast<Object_0880D054_2>(&buffer));
        add_bonuses_and_scale_2(game, source, out, pointer_cast<Object_0892D1C0_2>(&buffer));
    }
    load(0xA8u, pointer_cast<Object_0880D054_2>(&buffer));
    scale_limits_and_add_bonuses(game, source, out, pointer_cast<Object_0892D32C_2>(&buffer));
    if (present(0xB0u)) {
        load(0xB0u, pointer_cast<Object_0880D054_2>(&buffer));
        scale_handling_by_percent(game, source, out, pointer_cast<Object_0892D3E0_2>(&buffer));
    }
    if (present(0xB8u)) {
        load(0xB8u, pointer_cast<Object_0880D054_2>(&buffer));
        scale_handling_and_set_byte(game, source, out, pointer_cast<Object_0892D47C_2>(&buffer));
    }
    if (present(0xC0u)) {
        load(0xC0u, pointer_cast<Object_0880D054_2>(&buffer));
        scale_five_fields_by_percent(game, source, out, pointer_cast<Object_0892D520_2>(&buffer));
    }
    if (present(0xC8u)) {
        load(0xC8u, pointer_cast<Object_0880D054_2>(&buffer));
        scale_limits_2(game, source, out, address_of(buffer));
    }
    if (present(0xD0u)) {
        load(0xD0u, pointer_cast<Object_0880D054_2>(&buffer));
        func_0892D648(game, source, out, pointer_cast<Object_0892D648_2>(&buffer));
    }
    if (present(0x100u)) {
        load(0x100u, pointer_cast<Object_0880D054_2>(&buffer));
        func_0892D6A4(game, source, out, pointer_cast<Object_0892D6A4_2>(&buffer));
    }
    load(0xD8u, pointer_cast<Object_0880D054_2>(&buffer));
    apply_packed_interpolated_settings(game, source, out, pointer_cast<u8>(&buffer));
    load(0xE0u, pointer_cast<Object_0880D054_2>(&buffer));
    apply_four_byte_settings(game, source, out, pointer_cast<Object_0892D730_2>(&buffer));
    func_0892D700(game, source, out);
    if (present(0xF8u)) load(0xF8u, pointer_cast<Object_0880D054_2>(&buffer));
    if (present(0xF0u)) {
        load(0xF0u, pointer_cast<Object_0880D054_2>(&buffer));
        func_0892D71C(game, source, out, pointer_cast<u16>(&buffer));
    }
    load_selected_model_record(game, source, pointer_cast<Object_0880D054_2>(&buffer));
    convert_section_floats(game, source, out, pointer_cast<Object_0892E424_2>(&buffer));
    const u32 flags = out->f24;
    out->f25 = flags;
    out->f26 = (flags >> 1) & 0x7Fu;
    out->record_kind_level = get_record_kind_level(game, source);
    load(0u, frame.at(0u));
    out->f1 = u8_at(game, frame.at(0x17u));
    out->f4 = u8_at(game, frame.at(0x18u));
    for (u32 index = out->last_valid_index + 1u; signed_of(index) < 12; ++index) out->source_halves[index] = 0xFFFFu;
    for (u32 index = out->level_count; signed_of(index) < 16; ++index) {
        out->fC0[index] = 0xFFu;
        out->fD8[index] = 0u;
    }
    out->fB = u16_at(game, source + 0x15Au);
    out->f8 = u16_at(game, source + 0x158u);
    out->fC = 0u;
    const u32 level = u8_at(game, source + 0x160u);
    out->level = level == 0u ? 100u : level;
    if (is_record_flag_set_2(game, source) != 0u) out->fC = 1u;
    if (has_secondary_id(game, source) != 0u) out->fC = 2u;
    if (u16_at(game, source + 0x156u) != 0u) out->f108 = u16_at(game, source + 0x156u);
    out->f15A = get_record_byte_thirty_four(game, source) != 0u ? 1u : 0u;
    const u32 rank = u8_at(game, source + 0x14Eu);
    out->balance_value_1 = rank != 0u ? 11u - rank : 0u;
    out->balance_value_5 = u8_at(game, source + 0x161u);
    out->balance_value_6 = u8_at(game, source + 0x162u);
    out->balance_value_4 = u8_at(game, source + 0x163u);
}

GT_FUNCTION(0x0892EE4Cu, func_0892EE4C, Word, (Game &game)) {
    return destroy_global_object(game);
}

// 0x0892EEC0: clears a struct (three memset calls, zeros around them); v0 is the last memset's answer.
GT_FUNCTION(0x0892EEC0u, clear_fields, Word, (Game &game, Ptr<Object_0892EEC0> self)) {
    GT_FRAME(0x10u);
    self->f0 = 0u;
    for (u32 offset = 0x4u; offset <= 0x34u; offset += 4u) put(game, self + offset, 0u);
    gt_libc_memset(game, address_of(self->f38), 0u, 0x1B0u);
    gt_libc_memset(game, address_of(self->f1E8), 0u, 0x60u);
    const Ptr<Object_0892EEC0_block258> block258 = address_of(self->f258);
    const Ptr<Object_0892EEC0_block248> block248 = address_of(self->f248);
    self->f258.f0 = 0u;
    self->f248.f0 = 0u;
    block258->f34 = 0u;
    for (u32 offset = 0x4u; offset <= 0x30u; offset += 4u) put(game, block258 + offset, 0u);
    block248->fC = 0u;
    block248->f4 = 0u;
    block248->f8 = 0u;
    const u32 result = gt_libc_memset(game, address_of(self->f290), 0u, 0x70u);
    const Ptr<Object_0892EEC0_block300> block300 = address_of(self->f300);
    self->f300.f0 = 0u;
    block300->f14 = 0u;
    for (u32 offset = 0x4u; offset <= 0x10u; offset += 4u) put(game, block300 + offset, 0u);
    return result;
}

// clear_allocated_object_fields(object = a0): clears object[0] .. [0x34] (fourteen words), memsets (gt_libc_memset) [0x38, +0x1B0) and [0x1E8, +0x60) to zero, clears the words [0x248], [0x24C], [0x250], [0x254], [0x258], [0x25C] .. [0x28C], memsets [0x290, +0x70), clears [0x300], [0x304] .. [0x314]. v0 is the last memset's answer.
GT_FUNCTION(0x0892EFB4u, clear_allocated_object_fields, Void, (Game &game, Ptr<Object_0892EFB4> object)) {
    GT_FRAME(0x10u);
    for (u32 offset = 0u; offset <= 0x34u; offset += 4u) put(game, object + offset, 0u);
    gt_libc_memset(game, address_of(object->f38), 0u, 0x1B0u);
    gt_libc_memset(game, address_of(object->f1E8), 0u, 0x60u);
    object->f258 = 0u;
    object->f248 = 0u;
    for (u32 offset = 0x25Cu; offset <= 0x28Cu; offset += 4u) put(game, object + offset, 0u);
    object->f254 = 0u;
    object->f24C = 0u;
    object->f250 = 0u;
    gt_libc_memset(game, address_of(object->f290), 0u, 0x70u);
    object->f300 = 0u;
    object->f314 = 0u;
    object->f304 = 0u;
    object->f308 = 0u;
    object->f30C = 0u;
    object->f310 = 0u;
}

// unpack_record_sections(out, source): unpacks seven sections of `source` (64-bit offsets at source+0, +0x48, +0x78, +0x68,
// +0x38, +0x40 and optional +0xF8; loaded into a frame buffer by load_record_by_key) into `out`, every field widened to a word.
// The +0xF8 section, when present, sets byte out+0x300 to 1; absent (offset -1), out+0x300 and out+0x304..+0x314 are zeroed.
GT_FUNCTION(0x0892F0A8u, unpack_record_sections, Void, (Game &game, Ptr<Object_0892EFB4> out, Ptr<Object_0892F0A8_1> source)) {
    enum class Width { kWord, kSigned16, kUnsigned16, kSigned8, kUnsigned8 };
    struct Field {
        Width width;
        u32 from;  // in the loaded section
        u32 to;    // in `out`
    };
    static constexpr Field kSection0[] = {
        {Width::kWord, 0x4u, 0x4u}, {Width::kSigned16, 0xCu, 0xCu}, {Width::kUnsigned8, 0x13u, 0x1Cu},
        {Width::kUnsigned8, 0x14u, 0x20u}, {Width::kUnsigned8, 0x15u, 0x24u}, {Width::kUnsigned8, 0x16u, 0x28u},
        {Width::kUnsigned8, 0x17u, 0x2Cu}, {Width::kUnsigned8, 0x18u, 0x30u}, {Width::kWord, 0x8u, 0x8u},
        {Width::kSigned16, 0xEu, 0x10u}, {Width::kSigned16, 0x10u, 0x14u}, {Width::kUnsigned8, 0x12u, 0x18u},
        {Width::kWord, 0x0u, 0x0u},
    };
    static constexpr Field kSection48[] = {
        {Width::kSigned16, 0x0u, 0x38u}, {Width::kSigned16, 0x2u, 0x3Cu}, {Width::kSigned16, 0x4u, 0x40u},
        {Width::kSigned16, 0x6u, 0x44u}, {Width::kSigned16, 0x8u, 0x48u}, {Width::kSigned16, 0xAu, 0x4Cu},
        {Width::kUnsigned16, 0xCu, 0x50u}, {Width::kSigned8, 0x1Au, 0x54u}, {Width::kUnsigned8, 0x1Bu, 0x58u},
        {Width::kUnsigned8, 0x1Cu, 0x5Cu}, {Width::kUnsigned8, 0x1Du, 0x60u}, {Width::kUnsigned8, 0x1Eu, 0x64u},
        {Width::kUnsigned8, 0x1Fu, 0x68u}, {Width::kUnsigned8, 0x20u, 0x6Cu}, {Width::kSigned8, 0x21u, 0x70u},
        {Width::kSigned8, 0x22u, 0x74u}, {Width::kUnsigned8, 0x23u, 0x78u}, {Width::kUnsigned8, 0x24u, 0x7Cu},
        {Width::kUnsigned8, 0x25u, 0x80u}, {Width::kUnsigned8, 0x26u, 0x84u}, {Width::kUnsigned8, 0x27u, 0x88u},
        {Width::kUnsigned8, 0x28u, 0x8Cu}, {Width::kUnsigned8, 0x29u, 0x90u}, {Width::kUnsigned8, 0x2Au, 0x94u},
        {Width::kUnsigned8, 0x2Bu, 0x98u}, {Width::kUnsigned8, 0x2Cu, 0x9Cu}, {Width::kUnsigned8, 0x2Du, 0xA0u},
        {Width::kUnsigned8, 0x2Eu, 0xA4u}, {Width::kUnsigned8, 0x2Fu, 0xA8u}, {Width::kUnsigned8, 0x30u, 0xACu},
        {Width::kUnsigned8, 0x31u, 0xB0u}, {Width::kUnsigned8, 0x32u, 0xB4u}, {Width::kSigned8, 0x33u, 0xB8u},
        {Width::kSigned8, 0x34u, 0xBCu}, {Width::kSigned8, 0x35u, 0xC0u}, {Width::kSigned8, 0x36u, 0xC4u},
        {Width::kSigned8, 0x37u, 0xC8u}, {Width::kSigned8, 0x38u, 0xCCu}, {Width::kUnsigned8, 0x39u, 0xD0u},
        {Width::kUnsigned8, 0x3Au, 0xD4u}, {Width::kUnsigned8, 0x3Bu, 0xD8u}, {Width::kUnsigned8, 0x3Cu, 0xDCu},
        {Width::kUnsigned8, 0x3Du, 0xE0u}, {Width::kUnsigned8, 0x3Eu, 0xE4u}, {Width::kUnsigned8, 0x3Fu, 0xE8u},
        {Width::kUnsigned8, 0x40u, 0xECu}, {Width::kUnsigned8, 0x41u, 0xF0u}, {Width::kUnsigned8, 0x42u, 0xF4u},
        {Width::kUnsigned8, 0x43u, 0xF8u}, {Width::kUnsigned8, 0x44u, 0xFCu}, {Width::kUnsigned8, 0x45u, 0x100u},
        {Width::kUnsigned8, 0x46u, 0x104u}, {Width::kUnsigned8, 0x47u, 0x108u}, {Width::kUnsigned8, 0x48u, 0x10Cu},
        {Width::kUnsigned8, 0x49u, 0x110u}, {Width::kUnsigned8, 0x4Au, 0x114u}, {Width::kUnsigned8, 0x4Bu, 0x118u},
        {Width::kUnsigned8, 0x4Cu, 0x11Cu}, {Width::kUnsigned8, 0x4Du, 0x120u}, {Width::kUnsigned8, 0x4Eu, 0x124u},
        {Width::kUnsigned8, 0x4Fu, 0x128u}, {Width::kUnsigned8, 0x50u, 0x12Cu}, {Width::kUnsigned8, 0x51u, 0x130u},
        {Width::kUnsigned8, 0x52u, 0x134u}, {Width::kUnsigned8, 0x53u, 0x138u}, {Width::kUnsigned8, 0x54u, 0x13Cu},
        {Width::kUnsigned8, 0x55u, 0x140u}, {Width::kUnsigned8, 0x56u, 0x144u}, {Width::kUnsigned8, 0x57u, 0x148u},
        {Width::kUnsigned8, 0x58u, 0x14Cu}, {Width::kUnsigned8, 0x59u, 0x150u}, {Width::kUnsigned8, 0x5Au, 0x154u},
        {Width::kUnsigned8, 0x5Bu, 0x158u}, {Width::kUnsigned8, 0x5Cu, 0x15Cu}, {Width::kUnsigned8, 0x5Du, 0x160u},
        {Width::kUnsigned8, 0x5Eu, 0x164u}, {Width::kUnsigned8, 0x5Fu, 0x168u}, {Width::kUnsigned8, 0x60u, 0x16Cu},
        {Width::kUnsigned8, 0x61u, 0x170u}, {Width::kUnsigned8, 0x62u, 0x174u}, {Width::kUnsigned8, 0x63u, 0x178u},
        {Width::kUnsigned8, 0x64u, 0x17Cu}, {Width::kUnsigned8, 0x65u, 0x180u}, {Width::kUnsigned8, 0x66u, 0x184u},
        {Width::kUnsigned8, 0x67u, 0x188u}, {Width::kUnsigned8, 0x6Fu, 0x1A8u}, {Width::kUnsigned8, 0x70u, 0x1ACu},
        {Width::kUnsigned8, 0x71u, 0x1B0u}, {Width::kUnsigned8, 0x72u, 0x1B4u}, {Width::kUnsigned8, 0x73u, 0x1B8u},
        {Width::kUnsigned8, 0x74u, 0x1BCu}, {Width::kUnsigned8, 0x75u, 0x1C0u}, {Width::kUnsigned8, 0x6Eu, 0x1A4u},
        {Width::kUnsigned8, 0x68u, 0x18Cu}, {Width::kUnsigned8, 0x69u, 0x190u}, {Width::kUnsigned8, 0x6Au, 0x194u},
        {Width::kUnsigned8, 0x6Bu, 0x198u}, {Width::kUnsigned8, 0x6Cu, 0x19Cu}, {Width::kUnsigned8, 0x6Du, 0x1A0u},
        {Width::kUnsigned8, 0x76u, 0x1C4u}, {Width::kUnsigned8, 0x77u, 0x1C8u}, {Width::kUnsigned8, 0x78u, 0x1CCu},
        {Width::kUnsigned8, 0x7Au, 0x1D4u}, {Width::kUnsigned8, 0x7Cu, 0x1DCu}, {Width::kUnsigned8, 0x7Bu, 0x1D8u},
        {Width::kUnsigned8, 0x7Du, 0x1E0u}, {Width::kUnsigned8, 0x7Eu, 0x1E4u}, {Width::kUnsigned8, 0x79u, 0x1D0u},
    };
    static constexpr Field kSection78[] = {
        {Width::kUnsigned8, 0xCu, 0x204u}, {Width::kUnsigned8, 0xDu, 0x208u}, {Width::kUnsigned8, 0xEu, 0x20Cu},
        {Width::kUnsigned8, 0xFu, 0x210u}, {Width::kUnsigned8, 0x10u, 0x214u}, {Width::kUnsigned8, 0x11u, 0x218u},
        {Width::kUnsigned8, 0x12u, 0x21Cu}, {Width::kUnsigned16, 0x0u, 0x1E8u}, {Width::kUnsigned16, 0x2u, 0x1ECu},
        {Width::kUnsigned16, 0x4u, 0x1F0u}, {Width::kUnsigned16, 0x6u, 0x1F4u}, {Width::kUnsigned16, 0x8u, 0x1F8u},
        {Width::kUnsigned8, 0xAu, 0x1FCu}, {Width::kUnsigned8, 0xBu, 0x200u}, {Width::kSigned8, 0x13u, 0x220u},
        {Width::kSigned8, 0x14u, 0x224u}, {Width::kUnsigned8, 0x15u, 0x228u}, {Width::kUnsigned8, 0x17u, 0x230u},
        {Width::kUnsigned8, 0x19u, 0x238u}, {Width::kUnsigned8, 0x18u, 0x234u}, {Width::kUnsigned8, 0x1Au, 0x23Cu},
        {Width::kUnsigned8, 0x1Bu, 0x240u}, {Width::kUnsigned8, 0x1Cu, 0x244u}, {Width::kUnsigned8, 0x16u, 0x22Cu},
    };
    static constexpr Field kSection68[] = {
        {Width::kUnsigned8, 0x0u, 0x248u}, {Width::kUnsigned8, 0x27u, 0x254u}, {Width::kUnsigned8, 0x26u, 0x250u},
        {Width::kUnsigned8, 0x25u, 0x24Cu},
    };
    static constexpr Field kSection38[] = {
        {Width::kUnsigned16, 0x0u, 0x258u}, {Width::kUnsigned16, 0x6u, 0x264u}, {Width::kUnsigned8, 0xEu, 0x274u},
        {Width::kUnsigned8, 0xFu, 0x278u}, {Width::kUnsigned8, 0x10u, 0x27Cu}, {Width::kUnsigned8, 0x11u, 0x280u},
        {Width::kUnsigned8, 0x12u, 0x284u}, {Width::kUnsigned8, 0x13u, 0x288u}, {Width::kUnsigned8, 0x14u, 0x28Cu},
        {Width::kUnsigned16, 0x4u, 0x260u}, {Width::kUnsigned16, 0x8u, 0x268u}, {Width::kUnsigned16, 0xAu, 0x26Cu},
        {Width::kUnsigned16, 0xCu, 0x270u}, {Width::kUnsigned16, 0x2u, 0x25Cu},
    };
    static constexpr Field kSection40[] = {
        {Width::kUnsigned16, 0x0u, 0x290u}, {Width::kUnsigned16, 0x2u, 0x294u}, {Width::kUnsigned16, 0x4u, 0x298u},
        {Width::kUnsigned16, 0x6u, 0x29Cu}, {Width::kUnsigned16, 0x8u, 0x2A0u}, {Width::kUnsigned16, 0xAu, 0x2A4u},
        {Width::kUnsigned16, 0xCu, 0x2A8u}, {Width::kUnsigned16, 0xEu, 0x2ACu}, {Width::kUnsigned16, 0x10u, 0x2B0u},
        {Width::kUnsigned16, 0x12u, 0x2B4u}, {Width::kUnsigned16, 0x14u, 0x2B8u}, {Width::kUnsigned16, 0x16u, 0x2BCu},
        {Width::kUnsigned16, 0x18u, 0x2C0u}, {Width::kUnsigned16, 0x1Au, 0x2C4u}, {Width::kUnsigned16, 0x1Cu, 0x2C8u},
        {Width::kUnsigned16, 0x1Eu, 0x2CCu}, {Width::kUnsigned16, 0x20u, 0x2D0u}, {Width::kUnsigned8, 0x22u, 0x2D4u},
        {Width::kUnsigned8, 0x23u, 0x2D8u}, {Width::kUnsigned8, 0x24u, 0x2DCu}, {Width::kUnsigned8, 0x25u, 0x2E0u},
        {Width::kUnsigned8, 0x26u, 0x2E4u}, {Width::kUnsigned8, 0x27u, 0x2E8u}, {Width::kUnsigned8, 0x28u, 0x2ECu},
        {Width::kUnsigned8, 0x29u, 0x2F0u}, {Width::kSigned8, 0x2Au, 0x2F4u}, {Width::kSigned8, 0x2Bu, 0x2F8u},
        {Width::kUnsigned8, 0x2Cu, 0x2FCu},
    };
    static constexpr Field kSectionF8[] = {
        {Width::kUnsigned8, 0x5u, 0x314u}, {Width::kUnsigned16, 0x0u, 0x304u}, {Width::kUnsigned8, 0x2u, 0x308u},
        {Width::kUnsigned8, 0x3u, 0x30Cu}, {Width::kUnsigned8, 0x4u, 0x310u},
    };
    GT_FRAME(0xC0u);
    const u32 buffer = frame.at(0u);
    const auto read = [&](const Field &field) -> u32 {
        const Ptr<Object_0892F0A8_at_> at = buffer + field.from;
        switch (field.width) {
        case Width::kWord: return word(game, at);
        case Width::kSigned16: return static_cast<u32>(s16(at->signed_value));
        case Width::kUnsigned16: return at->signed_value;
        case Width::kSigned8: return static_cast<u32>(s8_at(game, at));
        case Width::kUnsigned8: return u8_at(game, at);
        }
        return 0u;
    };
    const auto unpack = [&](u32 offset, const Field *fields, std::size_t count) {
        const Ptr<Object_089364AC> handle = SpecDB_instance(game);
        (void)load_record_by_key(game, handle, source, word(game, source + offset), word(game, source + offset + 4u), buffer);
        u32 values[128];
        for (std::size_t index = 0u; index < count; ++index) values[index] = read(fields[index]);
        for (std::size_t index = 0u; index < count; ++index) put(game, out + fields[index].to, values[index]);
    };
    unpack(0x0u, kSection0, std::size(kSection0));
    unpack(0x48u, kSection48, std::size(kSection48));
    unpack(0x78u, kSection78, std::size(kSection78));
    unpack(0x68u, kSection68, std::size(kSection68));
    unpack(0x38u, kSection38, std::size(kSection38));
    unpack(0x40u, kSection40, std::size(kSection40));
    if (source->fF8 == 0xFFFFFFFFu && source->fFC == 0xFFFFFFFFu) {
        out->f300 = 0u;
        for (const u32 at : {0x314u, 0x304u, 0x308u, 0x30Cu, 0x310u}) put(game, out + at, 0u);
        return;
    }
    const Ptr<Object_089364AC> handle = SpecDB_instance(game);
    (void)load_record_by_key(game, handle, source, source->fF8, source->fFC, buffer);
    u32 values[std::size(kSectionF8)];
    for (std::size_t index = 0u; index < std::size(kSectionF8); ++index) values[index] = read(kSectionF8[index]);
    put8(game, out + 0x300u, 1u);
    for (std::size_t index = 0u; index < std::size(kSectionF8); ++index) put(game, out + kSectionF8[index].to, values[index]);
}

// 0x0892FA50 (a0, a1): first = 0x0892F8A4(a0, a1); 0 gives 0; not 1 gives 1; else g = 0x0892F95C(a0, a1, 0); g != -1 gives g, -1 gives 0.
GT_FUNCTION(0x0892FA50u, has_alternative_rank_entry, Word, (Game &game, Ptr<Object_0892C4B8_1> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    const u32 first = count_entries_with_rank(game, self, argument_value);
    if (first == 0u) {
        return 0u;
    }
    if (first != 1u) {
        return 1u;
    }
    return find_entry_by_rank_and_value(game, self, argument_value, 0u) == ~u64{0} ? 1u : 0u;
}

// The pair find_entry_by_rank_and_value(object, key, value) gives: 1 unless both of its words are 0xFFFFFFFF (then 0).
GT_FUNCTION(0x0892FABCu, has_entry_by_rank_and_value, Word, (Game &game, Ptr<Object_0892C4B8_1> object, u32 key, u32 value)) {
    GT_FRAME(0x10u);
    const u64 pair = find_entry_by_rank_and_value(game, object, key, value);
    return (static_cast<u32>(pair) != 0xFFFFFFFFu || static_cast<u32>(pair >> 32) != 0xFFFFFFFFu) ? 1u : 0u;
}

// Whether a byte of a 32-entry table indexed from one is set.
GT_FUNCTION(0x0892FAF4u, is_table_entry_set, Word, (Game &game, u32 number)) {
    const u32 index = number - 1u;
    u32 value = 0u;
    if (index < 0x20u) value = table_08C8B1BC[index] != 0u ? 1u : 0u;
    return value;
}

// A byte of a 32-entry table indexed from one.
GT_FUNCTION(0x0892FB20u, get_table_byte, Word, (Game &game, u32 number)) {
    const u32 index = number - 1u;
    u32 value = 0u;
    if (index < 0x20u) value = table_08C8B19C[index];
    return value;
}

// Is the argument 8?
GT_FUNCTION(0x0892FB48u, func_0892FB48, Word, (Game &, u32 value)) {
    return value == 0x8u ? 1u : 0u;
}

// True when the id is below 29 and in the set 0x1FFC6C3E.
GT_FUNCTION(0x0892FB54u, is_id_in_first_set, Word, (Game &, u32 id)) {
    const u32 member = (1u << (id & 31u)) & 0x1FFC6C3Eu;
    return (id < 0x1Du && member != 0u) ? 1u : 0u;
}

// is_id_in_first_set with other constants:
GT_FUNCTION(0x0892FB88u, is_id_in_second_set, Word, (Game &, u32 id)) {
    const u32 member = (1u << (id & 31u)) & 0x18DC2000u;
    return (id < 0x1Du && member != 0u) ? 1u : 0u;
}

// 1 for the values 0x14 and 0x16.
GT_FUNCTION(0x0892FBBCu, is_twenty_or_twenty_two, DoubleWord, (Game &, u32 value)) {
    const u32 found = (value == 0x14u || value == 0x16u) ? 1u : 0u;
    return pair(found, found);
}

// release_and_reset(this): +0x8 / +0xC = -1, func_08937B04(the object at +0x10), then clears +0x10 / +0x14.
GT_FUNCTION(0x0892FBE0u, release_and_reset, Void, (Game &game, Ptr<Object_0892C4B8_1> self)) {
    const Ptr<Object_0892F868_target> object = self->target;
    self->key_first = 0xFFFFFFFFu;
    self->fC = 0xFFFFFFFFu;
      // what the original returns when func_08937B04 leaves v0 alone
    {
        GT_FRAME(0x10u);
        func_08937B04(game, object);
    }
    self->f14 = 0u;
    self->target = 0u;
}

// 0x0892FC20 (a0 = dst, a1 = src): 0x0892FBE0(dst, src); dst +8 = src +8 and dst +0xC = src +0xC; when src +0x10 is set,
// dst +0x10 = 0x08937AF4(src +0x14) and 0x08B79A88(that, src +0x10, src +0x14), then dst +0x14 = src +0x14.
GT_FUNCTION(0x0892FC20u, copy_from_4, Word, (Game &game, Ptr<Object_0892C4B8_1> dst, Ptr<Object_0892FC20_1> src)) {
    GT_FRAME(0x10u);
    release_and_reset(game, dst);
    const u32 answer = src->f8;
    u32 result = answer;
    const u32 source_field = src->source_field;
    const Ptr<u8> guard = src->guard;
    dst->key_first = answer;
    dst->fC = source_field;
    if (guard == 0u) return result;
    const Ptr<Object_0880D054_2> g = func_08937AF4(game, src->f14);
    dst->target = pointer_cast<Object_0892F868_target>(g);
    const Ptr<u8> middle = src->guard;
    const u32 last = src->f14;
    result = gt_libc_memcpy(game, g, middle, last);
    dst->f14 = src->f14;
    return result;
}

GT_FUNCTION(0x0892FC8Cu, Class_08CC6798_destroy_and_free, Void, (Game &game, Ptr<Object_0892C4B8_1> self)) {
    self->method_table = pointer_cast<Object_088A5748_table>(methods_08CC6798);
    {
        GT_FRAME(0x10u);
        release_and_reset(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x0892FCC0u, Class_08CC6798_destroy, Void, (Game &game, Ptr<Object_0892C4B8_1> self)) {
    self->method_table = pointer_cast<Object_088A5748_table>(methods_08CC6798);
    release_and_reset(game, self);
}

GT_FUNCTION(0x0892FCD0u, func_0892FCD0, Void, (Game &game, Ptr<Object_0892C4B8_1> self)) {
    self->method_table = pointer_cast<Object_088A5748_table>(methods_08CC6798);
    release_and_reset(game, self);
}

// 0x0892FCE0 (a0 = a map, a2 / a3 = a key pair): the table's answer 0x26 or a map already holding that key answers 0;
// else the map is reset, the slot looked up and stored at +0x10 / +0x14 with the key at +8 / +0xC.
GT_FUNCTION(0x0892FCE0u, load_record_data_by_key, Word, (Game &game, Ptr<Object_0892C4B8_1> map, u32, u32 key_first, u32 key_second)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08937918_4, local_0, 0u);
    const u32 table = SpecDB_instance(game);
    if (func_0893656C(game, table, 0u, key_first, key_second) == 0x26u) {
        return 0u;
    }
    if (map->key_first == key_first && map->fC == key_second) {
        return 1u;
    }
    release_and_reset(game, map);
    const Ptr<Object_08937918> again = SpecDB_instance(game);
    const Ptr<Object_0880D054_2> slot = read_record_data_from_file(game, again, 1u, key_first, key_second, &local_0);
    if (slot == 0u) {
        return 0u;
    }
    map->target = pointer_cast<Object_0892F868_target>(slot);
    map->f14 = local_0.f0;
    map->key_first = key_first;
    map->fC = key_second;
    return 1u;
}

// load_record_data_for_value (a0 = object, a1 = value): the singleton from SpecDB_instance (it ignores a0) is asked through
// find_value_in_slot(singleton, a1, 0), which answers a pair in v0 / v1 (and leaves the same high half in a1, every exit of
// that callee copies a1 into v1), handed on to load_record_data_by_key(object, a1, pair_lo, pair_hi).
GT_FUNCTION(0x0892FF50u, load_record_data_for_value, Word, (Game &game, Ptr<Object_0892C4B8_1> self, Ptr<Object_08838DA8_1> value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089364AC> singleton = SpecDB_instance(game);
    const u64 pair = find_value_in_slot(game, singleton, value, 0u);
    high_word_before(game, static_cast<u32>(pair >> 32));
    return load_record_data_by_key(game, self, static_cast<u32>(pair >> 32), static_cast<u32>(pair), static_cast<u32>(pair >> 32));
}

GT_FUNCTION(0x0892FFA0u, has_key_for_ids_2, Word, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089364AC> object = SpecDB_instance(game);
    return has_key_for_ids(game, object, second, first, second);
}

// copy_string_by_ids(a, b, out, size) -> 1 and libc_strncpy(out, key, size) when find_string_by_ids(SpecDB_instance(), ., a, b) gives a key, else 0; byte *out = 0
// first; (-1, -1) is rejected.
GT_FUNCTION(0x0892FFE0u, copy_string_by_ids, Word, (Game &game, u32 a, u32 b, Ptr<u8> out, u32 size)) {
    GT_FRAME(0x20u);
    *out = 0u;
    if (a == 0xFFFFFFFFu && b == 0xFFFFFFFFu) return 0u;
    const Ptr<Object_089364AC> registry = SpecDB_instance(game);
    const Ptr<u8> key = find_string_by_ids(game, registry, 0u, a, b);
    if (key == 0u) return 0u;
    (void)libc_strncpy(game, out, key, size);
    return 1u;
}

} // namespace gt::game
