// Functions from 08B48000 on, in address order.
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// Finds in the list at +0x10 the item whose first word is a1; 0 without one.
GT_FUNCTION(0x08B48078u, find_item_by_key_2, Word, (Game &game, Ptr<Object_08B48078> self, u32 key)) {
    Ptr<Object_08B48078_node> node = self->head;
    Ptr<Object_08B48078_result> found = 0u;
    while (node != 0u) {
        const Ptr<Object_08B48078_result> item = node->item;
        const u32 first = item->f0;
        if (first == key) {
            found = item;
            break;
        }
        node = node->next;
    }
    return found;
}

GT_FUNCTION(0x08B480C0u, find_entry_id_by_name, Word, (Game &game, Ptr<Object_08B480C0> self, u32 name, u32 other, u32 raw_mode)) {
    constexpr u32 kCompareMode1 = 0x08B3F9E0u;
    constexpr u32 kCompareMode0 = 0x08B3F980u;
    GT_FRAME(0x30u);
    const u32 mode = raw_mode & 0xFFu;
    call_virtual(game, self, 0x14u, {self, name, other, raw_mode});

    u32 found = 0xFFFFFFFFu;
    for (Ptr<Object_08B480C0_node> node = self->head; node != 0u; node = node->next) {
        const Ptr<Object_08B480C0_entry> entry = node->entry;
        if (entry->f30 == 0u) continue;
        if (static_cast<s32>(entry->id) < 0) continue;
        if (name == 0u && other == 0u) continue;
        const u32 compare = mode != 0u ? kCompareMode1 : kCompareMode0;
        if (name != 0u && call_pointer(game, compare, {name, entry + 4u}).v0 == 0u) continue;
        if (other != 0u && call_pointer(game, compare, {other, entry + 0x1Au}).v0 == 0u) continue;
        found = entry->id;
        break;
    }

    call_virtual(game, self, 0x18u, {self});
    return found;
}

// 0x08B48398 (a0 = an owner, a1 = text): a 0x44-byte block from the owner's +0x28 port (0x10 bytes) whose first half
// and +0x1A half-open out and whose +0x30..+0x40 words are cleared; non-null text becomes +0x40 through the same port.
GT_FUNCTION(0x08B48398u, create_record_with_buffer, Word, (Game &game, Ptr<Object_08B48398> owner, u32 text)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B48398_result> block = allocate_aligned_block_3(game, owner->f28, 0x44u, 0x10u);
    if (block != 0u) {
        reset_record_2(game, address_of(block->f4));
        reset_record_2(game, address_of(block->f1A));
        block->f0 = 0u;
        clear_record_words_and_bytes(game, block + 4u);
        clear_record_words_and_bytes(game, block + 0x1Au);
        put8(game, block + 0x30u, 0u);
        put8(game, block + 0x31u, 0u);
        put8(game, block + 0x32u, 0u);
        put(game, block + 0x34u, 0u);
        put(game, block + 0x38u, 0u);
        put(game, block + 0x3Cu, 0u);
        put(game, block + 0x40u, 0u);
    }
    if (text != 0u) put(game, block + 0x40u, allocate_aligned_block_3(game, owner->f28, text, 0x10u));
    return block;
}

// 0x08B484CC (a0 = object with a vtable at +0, a1 = a key or -1): first virtual slot +0x14, then the list at
// +0x2C is walked (node -> item, item[0] is the key, node + 8 the next): each match (key -1 matches everything)
// gets virtual slot +0xAC, its member +0x40 and itself released through 0x08B2CE7C, the node unlinked with
// 0x08B1FC48 and released; a -1 key keeps walking, any other key stops. Tail call: virtual slot +0x18.
GT_FUNCTION(0x08B484CCu, remove_entries_by_key, Word, (Game &game, Ptr<Object_08B484CC> self, u32 key)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B484CC_list> list = address_of(self->list);
    call_pointer(game, self->method_table->f14, {self});
    Ptr<Object_08B484CC_next> node = list->f4;
    while (node != 0u) {
        const Ptr<Object_08B484CC_item> item = node->item;
        if (item->key != key && key != 0xFFFFFFFFu) {
            node = node->next;
            continue;
        }
        call_pointer(game, self->method_table->fAC, {self, item});
        const u32 extra = item->extra;
        if (extra != 0u) free_block_3(game, self->f28, extra);
        free_block_3(game, self->f28, item);
        const Ptr<Object_08B484CC_next> next = node->next;  // read in the unlink call's delay slot
        remove_node(game, pointer_cast<Object_08B1FC48>(list), pointer_cast<Object_08B1FC48_1>(node));
        free_block_3(game, self->f28, node);
        node = next;
        if (key != 0xFFFFFFFFu) break;
    }
    frame.close();
    return call_slot(game, self, 0x18u, {self}).v0;
}

GT_FUNCTION(0x08B485C8u, Class_08CDAB78_construct, Void, (Game &game, Ptr<Object_08B47C50> self)) {
    // Constructor: installs the vtable at 0x08CDAB78, zeroes the fields and builds the two members at +0x0C and +0x2C.
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDAB78;
        self->f4 = 0u;
        self->f8 = 0u;
        Class_08CDAC48_construct(game, address_of(self->fC.method_table));
        self->f18 = 0u;
        self->f1C = 0u;
        self->callback = 0u;
        self->callback_arg = 0u;
        self->f28 = 0u;
        Class_08CDAC38_construct(game, address_of(self->f2C.method_table));
        self->f40 = 0u;
        self->f44 = 0u;
        self->f38 = 0u;
        self->f3C = 0u;
    }
}

// 0x08B48638 (a0 = object): writes the vtable 0x08CDAB78 and zeroes the fields, calls two member constructors, returns 0.
GT_FUNCTION(0x08B48638u, Class_08CDAB78_construct_2, Word, (Game &game, Ptr<Object_08B47C50> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDAB78;
    self->f4 = 0u;
    self->f8 = 0u;
    Class_08CDAC48_construct(game, address_of(self->fC.method_table));
    self->f18 = 0u;
    self->f1C = 0u;
    self->callback = 0u;
    self->callback_arg = 0u;
    self->f28 = 0u;
    Class_08CDAC38_construct(game, address_of(self->f2C.method_table));
    self->f40 = 0u;
    self->f44 = 0u;
    self->f38 = 0u;
    self->f3C = 0;
    return 0u;
}

GT_FUNCTION(0x08B486A8u, teardown_embedded_members, Word, (Game &game, Ptr<Object_08B47C50> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CDAB78;
            self->f2C.method_table = methods_08CDAC38;
            func_08B1FD74(game, address_of(self->f2C));
            self->fC.method_table = methods_08CDAC48;
        }
    }
    return func_08B1FD74(game, address_of(self->fC));
}

GT_FUNCTION(0x08B486F8u, Class_08CDAB78_destroy, Word, (Game &game, Ptr<Object_08B47C50> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CDAB78;
            self->f2C.method_table = methods_08CDAC38;
            func_08B1FD74(game, address_of(self->f2C));
            self->fC.method_table = methods_08CDAC48;
        }
    }
    return func_08B1FD74(game, address_of(self->fC));
}

// func_08B61528 with other constants:
GT_FUNCTION(0x08B487A0u, func_08B487A0, Void, (Game &game, Ptr<Object_08B487A0> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08B487ACu, func_08B487AC, Void, (Game &game, Ptr<Object_08B487AC> self)) {
    self->is_loaded = 0u;
    self->owned_buffer = 0u;
}

GT_FUNCTION(0x08B487FCu, func_08B487FC, Void, (Game &game, u32 self)) {
    release_owned_buffer_2(game, self);
}

GT_FUNCTION(0x08B48804u, func_08B48804, Void, (Game &game, Ptr<Object_08B487AC> self)) {
    release_owned_buffer_2(game, self);
}

// Binary search of the name a1 in the table of this object; returns the found entry's value.
GT_FUNCTION(0x08B48848u, lookup_named_table_value, Word, (Game &game, Ptr<Object_08B48848> self, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    if (name == 0u || *name == 0u) {
        return 0u;
    }
    const u32 count = self->count;
    const Ptr<Object_08B48848_entry> entry = gt_libc_bsearch(game, name, self->entries, count, 8u, 0x08B48840u);
    return entry != 0u ? u32(entry->f4) : 0u;
}

GT_FUNCTION(0x08B48A68u, func_08B48A68, Void, (Game &game, Ptr<Object_08B487AC> first, Ptr<Object_08B489D0> second)) {
    (void)first;
    (void)second;
    first->owned_buffer = second;
    relocate_block_2(game, second, second);
}

GT_FUNCTION(0x08B48BE4u, func_08B48BE4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B48BECu, func_08B48BEC, Void, (Game &)) {
}

GT_FUNCTION(0x08B48BF4u, func_08B48BF4, Void, (Game &)) {
}

// 0x08B48BFC (self = pointer to a word): the word 0 gives 0x08CB5668, 1 gives 0x08CB5660, any other value 0x08CB5664; v0 = that.
GT_FUNCTION(0x08B48BFCu, UnitSystem_get_unit_of_velocity, Word, (Game &game, Ptr<Object_08B48BFC> self)) {
    const u32 kind = self->f0;
    if (kind == 0u) {
        return text_08CB5668;
    } else if (kind == 1u) {
        return text_08CB5660;
    } else {
        return text_08CB5664;
    }
}

// ---- 0x08B48CB8: the word at this + 8 selects a string: 1 -> 0x08CB56A0, 2 -> 0x08CB5690,
// 0 -> 0x08CB5698, anything else -> 0x08CB5694. ----
GT_FUNCTION(0x08B48CB8u, UnitSystem_get_unit_of_torque, Word, (Game &game, Ptr<Object_08B48CB8> self)) {
    switch (self->torque_unit) {
    case 1u: return text_08CB56A0;
    case 2u: return text_08CB5690;
    case 0u: return text_08CB5698;
    default: return text_08CB5694;
    }
}

// --- 0x08B48CFC: a name string chosen by a state word -------------------------------------------------------------------------
GT_FUNCTION(0x08B48CFCu, UnitSystem_get_unit_of_rpm, Word, (Game &game, Ptr<Object_08B48C30> self)) {
    const u32 state = self->state;
    if (state == 1u) {
        return text_08CB56B4;
    } else if (state == 0u) {
        return text_08CB56B0;
    } else if (state == 2u) {
        return text_08CB56BC;
    } else if (state == 3u) {
        return text_08CB56A8;
    } else {
        return text_08CB5694;
    }
}

// 0x08B48D68 (kUnitSettings = the object; v0 = a rodata address): the object's code at +0x10 (0..4) indexes the five-entry table at 0x08C95448, whose
// handlers each return one rodata address: 0 -> 0x08CB56D4, 1 and 2 -> 0x08CB56DC, 3 -> 0x08CB56E0, 4 -> 0x08CB56C4; any other code returns 0x08CB56D0.
GT_FUNCTION(0x08B48D68u, get_fuel_unit_text, Word, (Game &game, Ptr<Object_08B48D68> kUnitSettings)) {
    const u32 code = kUnitSettings->fuel_unit_code;
    if (code >= 5u) {
        return text_08CB56D0;
    }
    // the same five entries the jump table at 0x08C95448 holds, in index order
    const u32 results[5] = {text_08CB56D4, text_08CB56DC, text_08CB56DC, text_08CB56E0, text_08CB56C4};
    return results[code];
}

// ---- 0x08B48DCC: the same table read at this + 0x14: 1 -> 0x08CB56F4, 2 -> 0x08CB56E8, 0 -> 0x08CB56F0,
// anything else -> 0x08CB5694. ----
GT_FUNCTION(0x08B48DCCu, UnitSystem_get_unit_of_temperature, Word, (Game &game, Ptr<Object_08B48DCC> self)) {
    switch (self->temperature_unit) {
    case 1u: return text_08CB56F4;
    case 2u: return text_08CB56E8;
    case 0u: return data_temperature_unit_0;
    default: return text_08CB5694;
    }
}

// Maps the state word read from *kUnitSettings to one of three constant addresses: 0 -> 0x08CB5708, 1 -> 0x08CB56FC, else 0x08CB5704.
GT_FUNCTION(0x08B48E10u, func_08B48E10, Word, (Game &game, Ptr<Object_08B48E10> kUnitSettings)) {
    const u32 state = kUnitSettings->f0;
    u32 result = text_08CB5704;
    if (state == 0u) result = text_08CB5708;
    else if (state == 1u) result = text_08CB56FC;
    return result;
}

// Maps the state word read from *kUnitSettings to one of three constant addresses: 0 -> 0x08CB5710, 1 -> 0x08CB570C, else 0x08CB5704.
GT_FUNCTION(0x08B48E44u, func_08B48E44, Word, (Game &game, Ptr<Object_08B48E44> kUnitSettings)) {
    const u32 state = kUnitSettings->state;
    u32 result = text_08CB5704;
    if (state == 0u) result = data_08CB5710;
    else if (state == 1u) result = text_08CB570C;
    return result;
}

// Maps the state word read from *self to one of three constant addresses: 0 -> 0x08CB5710, 1 -> 0x08CB56FC, else 0x08CB5704.
GT_FUNCTION(0x08B48E78u, func_08B48E78, Word, (Game &game, Ptr<Object_08B48E78> self)) {
    const u32 state = self->state;
    u32 result = text_08CB5704;
    if (state == 0u) result = data_08CB5710;
    else if (state == 1u) result = text_08CB56FC;
    return result;
}

// 0x08B48EAC (self = pointer to a mode, f12 = a value): mode 0 scales by 0x40666666 (3.6), mode 1 also by 0x3F1F136A,
// anything else passes the value through; f0 (and f12) is the result, v0 = 1.
GT_FUNCTION(0x08B48EACu, UnitSystem_get_velocity_for_display, Float, (Game &game, Ptr<Object_08B48EAC> self, float value)) {
    const u32 mode = self->unit_mode;
    if (mode == 0u) {
        value = hot::psp_mul(value, float_of(0x40666666u));
    } else if (mode == 1u) {
        value = hot::psp_mul(hot::psp_mul(value, float_of(0x40666666u)), float_of(0x3F1F136Au));
    }
    return value;
}

// convert_fuel_value(self, input) answers a float, the reference. The mode at self + 0x10 then picks how a whole number up to 999 is
// made: modes 3 and 4 from a million times the reference over `amount`, the others from a hundredth of `amount` over the
// reference (modes 1 and 2 scale `amount` first).
GT_FUNCTION(0x08B49014u, compute_fuel_economy_figure, Word, (Game &game, Ptr<Object_08B48FA0> self, float amount, float input)) {
    GT_FRAME(0x20u);
    const float reference = convert_fuel_value(game, self, input);

    auto amount_over_reference = [&](float scaled_amount) -> u32 {
        if (scaled_amount < float_of(0x3C23D70Au)) return 0u;
        if (reference < float_of(0x358637BDu)) return 0x3E7u;
        const float quotient = (scaled_amount * float_of(0x3C23D70Au)) / reference;
        const s32 whole = gt::trunc_word(quotient);
        if (float_of(0x4479C000u) < quotient) return 0x3E7u;
        return static_cast<u32>(whole);
    };
    auto reference_over_amount = [&]() -> u32 {
        if (amount < float_of(0x3A83126Fu)) return 0x3E7u;
        const float quotient = hot::psp_mul(reference, float_of(0x49742400u)) / amount;
        const s32 whole = gt::trunc_word(quotient);
        if (float_of(0x4479C000u) <= quotient) return 0x3E7u;
        return static_cast<u32>(whole);
    };

    const s32 mode = static_cast<s32>(self->mode);
    if (mode == 2 || mode == 1) {
        return amount_over_reference(hot::psp_mul(amount, float_of(0x3F1F136Au)));
    } else if (mode < 3) {
        return amount_over_reference(amount);
    } else if (mode < 5) {
        return reference_over_amount();
    } else {
        return amount_over_reference(amount);
    }
}

// find_and_pass_value with other constants:
GT_FUNCTION(0x08B494D8u, apply_default_unit_system, Word, (Game &game, u32 object)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = func_08B48BE4(game);
    }
    return UnitSystem_set_unit_system(game, object, value);
}

GT_FUNCTION(0x08B49504u, apply_default_units_on_init, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) return apply_default_unit_system(game, &g_unit_system);
    return 0xFFFFu;
}

// find_and_pass_value with other constants:
GT_FUNCTION(0x08B49540u, apply_default_unit_system_2, Word, (Game &game, u32 object)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = func_08B48BE4(game);
    }
    return UnitSystem_set_unit_system(game, object, value);
}

// Copies a global word into the object and continues.
GT_FUNCTION(0x08B495C8u, func_08B495C8, Word, (Game &game, Ptr<Object_08B495C8> self)) {
    const u32 value = g_08D6959C;
    self->f0 = value;
    return build_language_table(game);
}

// func_08B495C8 with other constants:
GT_FUNCTION(0x08B495D8u, func_08B495D8, Word, (Game &game, Ptr<Object_08B495D8> self)) {
    const u32 value = g_08D6959C;
    self->f0 = value;
    return build_language_table(game);
}

GT_FUNCTION(0x08B495E8u, func_08B495E8, Void, (Game &)) {
}

GT_FUNCTION(0x08B495F0u, func_08B495F0, Void, (Game &)) {
}

GT_FUNCTION(0x08B495F8u, run_static_initializer_3, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) return func_08B495C8(game, pointer_cast<Object_08B495C8>(&g_language_setting));
    return 0xFFFFu;
}

// get_language_code(i) -> the word 8 * i bytes into the table at 0x08D69528 for i < 14, else the default 0x08CB574C.
GT_FUNCTION(0x08B49634u, get_language_code, Word, (Game &game, u32 index)) {
    return index < 14u ? word(game, data_language_table + index * 8u) : text_08CB574C.address;
}

GT_FUNCTION(0x08B49660u, get_language_second_value, Word, (Game &game, u32 index)) {
    u32 value = 0xFFFFFFFFu;
    if (index < 0xEu) value = word(game, data_language_table + (index << 3) + 0x4u);
    return value;
}

// 0x08B49688 (a0 = a category): 2 for 14 and above, 0 for the categories 0, 10, 11 and 12 (the mask 0x1C01), 1 otherwise.
GT_FUNCTION(0x08B49688u, func_08B49688, Word, (Game &, u32 category)) {
    u32 result = 2u;
    if (category < 14u) result = (category < 13u && ((1u << category) & 0x1C01u) != 0u) ? 0u : 1u;
    return result;
}

// Wipes and initialises a large object: a byte flag at +6 and one at +5/+7/+8 cleared, -1 into the +0xC and
// +0x12A8 sentinels, eight words zeroed, six regions inside the object cleared through the block-fill
// helper, its own constructor-helper called, and a last 3-field group at +0x9640 cleared off a +0x10000 base.
// 0x08B496C0 (a0 = n, a1 = x): for n = 1 or 2, classifies x: a remainder of x mod 100 in [10, 19] gives 0x08CB5758,
// otherwise x mod 10 of 1, 2, 3 gives 0x08CB575C, 0x08CB5760, 0x08CB5764 and any other remainder 0x08CB5758. For any
// other n the result is 0x08C955B4. v0 = the result (the remainders are signed, from multiply-high by reciprocals).
GT_FUNCTION(0x08B496C0u, get_ordinal_suffix, Word, (Game &, u32 n, s32 x)) {
    constexpr u32 kDefault = data_default_ordinal_suffix;
    if (n != 1u && n != 2u) {
        return kDefault;
    }
    const s32 sign = x >> 31;
    const s32 hundreds = (static_cast<s32>((static_cast<s64>(x) * static_cast<s32>(0x51EB851Fu)) >> 32) >> 5) - sign;
    const s32 low_hundred = x - hundreds * 100;
    if (static_cast<u32>(low_hundred - 10) < 10u) {
        return text_08CB5758;
    }
    const s32 tens = (static_cast<s32>((static_cast<s64>(x) * static_cast<s32>(0x66666667u)) >> 32) >> 2) - sign;
    const s32 units = x - tens * 10;
    if (units == 1) return text_08CB575C;
    else if (units == 2) return text_08CB5760;
    else if (units == 3) return text_08CB5764;
    else return text_08CB5758;
}

// Stores what 0x08B497A0 answers for `key` at +0 and answers 1 when that is below 0xE (unsigned); otherwise 0.
GT_FUNCTION(0x08B49814u, set_language_by_name, Void, (Game &game, Ptr<Object_08B49814> self, Ptr<u8> key)) {
    u32 found;
    {
        GT_FRAME(0x10u);
        found = UnitSystem_get_language_index(game, key);
        if (found < 0xEu) {
            self->language_index = found;
        }
    }
}

// set_language_index(this, value) -> 1 and this[0] = value when value < 14, else 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): value >= 14 (no store; v1 = 0 from the delay slot, v0 = v1 at the jr).
GT_FUNCTION(0x08B49858u, set_language_index, Void, (Game &game, Ptr<Object_08B49858> self, u32 value)) {
    const bool ok = value < 14u;
    if (ok) self->language_index = value;
}

// 0x08B49874 (f12 = x): value = +0 for a zero magnitude, else copysign(1.0, x) built bit by bit as the asm does.
GT_FUNCTION(0x08B49874u, get_sign, Float, (Game &, float value)) {
    const u32 bits = std::bit_cast<u32>(value);
    if ((bits & 0x7FFFFFFFu) == 0u) {
        return 0.0f;
    } else {
        return std::bit_cast<float>((bits & 0x80000000u) | 0x3F800000u);
    }
}

// Fractional part of a float.
GT_FUNCTION(0x08B49944u, get_fractional_part, Float, (Game &, float value)) {
    const s32 exponent = static_cast<s32>((std::bit_cast<u32>(value) >> 23) & 0xFFu) - 0x7F;
    if (exponent >= 0) {
        if (exponent < 0x17) {
            const s32 truncated = gt::trunc_word(value);
            const bool negative = value < 0.0f;
            float whole = static_cast<float>(truncated);
            if (negative) {
                if (whole < value) whole = static_cast<float>(truncated + 1);
            } else {
                if (value < whole) whole = static_cast<float>(truncated - 1);
            }
            value -= whole;
        } else {
            value = 0.0f;
        }
    }
    return value;
}

// An inverse square root by two Newton steps from a linear guess; zero for a number not above zero.
GT_FUNCTION(0x08B49A68u, compute_inverse_sqrt, Float, (Game &, float value)) {
    const u32 bits = std::bit_cast<u32>(value);
    if (value <= 0.0f) {
        return 0.0f;
    }
    const u32 biased = (bits >> 23) & 0xFFu;
    s32 exponent = static_cast<s32>(biased) - 0x7F;
    float mantissa = std::bit_cast<float>((bits & 0x007FFFFFu) | 0x3F800000u);
    float guess;
    if ((exponent & 1) != 0) {
        mantissa = hot::psp_mul(mantissa, 0.5f);
        guess = hot::psp_mul(mantissa, std::bit_cast<float>(0xBF4F5B4Fu)) + std::bit_cast<float>(0x3FE4D456u);
        exponent = static_cast<s32>(biased) - 0x7E;
    } else {
        guess = hot::psp_mul(mantissa, std::bit_cast<float>(0xBE929F9Du)) + std::bit_cast<float>(0x3FA1CE5Bu);
    }
    float estimate = hot::psp_mul(mantissa, guess);
    const u32 scale_bits = static_cast<u32>(0x7F - (exponent >> 1)) << 23;
    estimate = hot::psp_mul(guess, estimate);
    estimate = 3.0f - estimate;
    estimate = hot::psp_mul(guess, estimate);
    estimate = hot::psp_mul(estimate, 0.5f);
    for (int step = 0; step != 2; ++step) {
        float product = hot::psp_mul(mantissa, estimate);
        product = hot::psp_mul(estimate, product);
        product = 3.0f - product;
        estimate = hot::psp_mul(estimate, product);
        estimate = hot::psp_mul(estimate, 0.5f);
    }
    return hot::psp_mul(estimate, std::bit_cast<float>(scale_bits));
}

// floorf.
GT_FUNCTION(0x08B49B60u, floor_float, Float, (Game &, float value)) {
    const s32 exponent = static_cast<s32>((std::bit_cast<u32>(value) >> 23) & 0xFFu) - 0x7F;
    if (exponent < 0) {
        value = 0.0f <= value ? 0.0f : -1.0f;
    } else if (exponent < 0x17) {
        const s32 truncated = gt::trunc_word(value);
        float whole = static_cast<float>(truncated);
        if (value < whole) whole = static_cast<float>(truncated - 1);
        value = whole;
    }
    return value;
}

// ceilf.
GT_FUNCTION(0x08B49BCCu, ceil_float, Float, (Game &, float value)) {
    const s32 exponent = static_cast<s32>((std::bit_cast<u32>(value) >> 23) & 0xFFu) - 0x7F;
    if (exponent < 0) {
        value = value <= 0.0f ? 0.0f : 1.0f;
    } else if (exponent < 0x17) {
        const s32 truncated = gt::trunc_word(value);
        float whole = static_cast<float>(truncated);
        if (whole < value) whole = static_cast<float>(truncated + 1);
        value = whole;
    }
    return value;
}

// Rounds a float to a whole number (zero below 1 in magnitude, unchanged from 2^23 up).
GT_FUNCTION(0x08B49C38u, truncate_float, Float, (Game &, float value)) {
    const s32 exponent = static_cast<s32>((std::bit_cast<u32>(value) >> 23) & 0xFFu) - 0x7F;
    if (exponent < 0) {
        value = 0.0f;
    } else if (exponent < 0x17) {
        const s32 whole = static_cast<s32>(truncated_word(value));
        const float rounded = static_cast<float>(whole);
        if (value < 0.0f) {
            value = rounded < value ? static_cast<float>(whole + 1) : rounded;
        } else {
            value = value < rounded ? static_cast<float>(whole - 1) : rounded;
        }
    }
    return value;
}

// sqrt_or_zero(x) -> 0 for x < 0, else sqrt(x).
GT_FUNCTION(0x08B49D7Cu, sqrt_or_zero, Float, (Game &, float radicand)) {
    return radicand < 0.0f ? 0.0f : std::sqrt(radicand);
}

// compute_arccosine(f12): cosine = 0x3FC90FDB (pi / 2 as a float) - compute_arcsine(...). v0 = that function's v0.
GT_FUNCTION(0x08B49F3Cu, compute_arccosine, Float, (Game &game, float cosine)) {
    GT_FRAME(0x10u);
    const float inner = compute_arcsine(game, cosine);
    return std::bit_cast<float>(0x3FC90FDBu) - inner;
}

// compute_tangent(f12 = x) -> f0: the tangent of x. x is first brought into [-pi/2, pi/2] (the reduction is done with trunc.w.s of (x + pi/2) * (1/pi), or of (pi/2 - x) * (1/pi) for x <= 0, times -pi (0xC0490FDB), then x - pi * n); then, with c1 = 0xBEE3AF08, c2 = 0xBDE41177, c3 = 0x3C82DAA2, c4 = 0x3A8CEC36 and the three arms of the asm:
// x > pi/4 (0x3F490FDB): u = pi/2 - x, f0 = ((u2 * c1 + 1) + u2 * u2 * c3) / ((u + u3 * c2) + u2 * u3 * c4); x < -pi/4: the same with u = -pi/2 - x (0xBFC90FDB); otherwise f0 = (x + (x2 * x3 * c4 + x3 * c2)) / ((x4 * c3 + x2 * c1) + 1) with x2 = x * x, x3 = x * x2, x4 = x2 * x2. The asm keeps the operand order of every add (float adds do not associate).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `const auto series = [&](float u) {`; `if (quarter_pi < x) {`; `} else if (x < -quarter_pi) {`
GT_FUNCTION(0x08B49F68u, compute_tangent, Float, (Game &, float x)) {
    const float half_pi = std::bit_cast<float>(0x3FC90FDBu), minus_pi = std::bit_cast<float>(0xC0490FDBu), inv_pi = std::bit_cast<float>(0x3EA2F983u);
    const float quarter_pi = std::bit_cast<float>(0x3F490FDBu);
    const float c1 = std::bit_cast<float>(0xBEE3AF08u), c2 = std::bit_cast<float>(0xBDE41177u), c3 = std::bit_cast<float>(0x3C82DAA2u), c4 = std::bit_cast<float>(0x3A8CEC36u);
    const float negated = -x;
    const float plus = x + half_pi;
    const float minus = negated + half_pi;
    const auto whole = [&](float value) { return static_cast<float>(static_cast<s32>(truncated_word(value))); };
    if (0.0f < x) {
        x = x + hot::psp_mul(whole(hot::psp_mul(plus, inv_pi)), minus_pi);
    } else {
        x = -(negated + hot::psp_mul(whole(hot::psp_mul(minus, inv_pi)), minus_pi));
    }
    const auto series = [&](float u) {
        const float u2 = hot::psp_mul(u, u), u3 = hot::psp_mul(u, u2), u4 = hot::psp_mul(u2, u2), u5 = hot::psp_mul(u2, u3);
        const float numerator = (hot::psp_mul(u2, c1) + 1.0f) + hot::psp_mul(u4, c3);
        const float denominator = (u + hot::psp_mul(u3, c2)) + hot::psp_mul(u5, c4);
        return numerator / denominator;
    };
    if (quarter_pi < x) {
        return series(half_pi - x);
    } else if (x < -quarter_pi) {
        return series(std::bit_cast<float>(0xBFC90FDBu) - x);
    } else {
        const float x2 = hot::psp_mul(x, x), x3 = hot::psp_mul(x, x2), x4 = hot::psp_mul(x2, x2), x5 = hot::psp_mul(x2, x3);
        const float denominator = (hot::psp_mul(x4, c3) + hot::psp_mul(x2, c1)) + 1.0f;
        const float numerator = x + (hot::psp_mul(x5, c4) + hot::psp_mul(x3, c2));
        return numerator / denominator;
    }
}

// compute_arctangent2(y = f12, x = f13): atan2 of two floats. Both below the smallest normal (0x00800000) in magnitude answer 0. Otherwise the signs are folded away (bit 2 = y negative, bit 1 = x negative) and the
// smaller magnitude is divided by the larger (bit 0 set when x is the smaller one: the quotient is x / y), r = compute_arctangent(quotient); then r is mirrored as pi/2 - r (bit 0), pi - r (bit 1) and negated
// (bit 2). Result in f0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): both magnitudes below the smallest normal (0x00800000): the answer is 0.0.
GT_FUNCTION(0x08B4A430u, compute_arctangent2, Float, (Game &game, float a, float b)) {
    const float tiny = float_of(0x00800000u);
    GT_FRAME(0x10u);
    if (!(tiny <= std::bit_cast<float>(std::bit_cast<u32>(b) & 0x7FFFFFFFu)) && !(tiny <= std::bit_cast<float>(std::bit_cast<u32>(a) & 0x7FFFFFFFu))) {
        return 0.0f;
    }
    u32 sign = 0u;
    if (a < 0.0f) {
        sign = 4u;
        a = -a;
    }
    if (b < 0.0f) {
        b = -b;
        sign |= 2u;
    }
    float quotient;
    if (a < b) {
        quotient = a / b;
    } else {
        quotient = b / a;
        sign |= 1u;
    }
    float angle = compute_arctangent(game, quotient);
    if ((sign & 1u) != 0u) angle = float_of(0x3FC90FDBu) - angle;
    if ((sign & 2u) != 0u) angle = float_of(0x40490FDBu) - angle;
    if ((sign & 4u) != 0u) angle = -angle;
    return angle;
}

// Adds the scalar to both floats of the pair.
GT_FUNCTION(0x08B4A528u, add_scalar_to_vector2, Void, (Game &game, Ptr<Object_08B4A528> pair_value, float scalar)) {
    const float x = pair_value->x;
    const float y = pair_value->y;
    const float new_x = x + scalar;
    const float new_y = scalar + y;
    pair_value->x = new_x;
    pair_value->y = new_y;
}

// Subtracts the scalar from both floats of the pair.
GT_FUNCTION(0x08B4A544u, subtract_scalar_from_vector2, Void, (Game &game, Ptr<Object_08B4A544> pair_value, float scalar)) {
    const float x = pair_value->x - scalar;
    const float y = pair_value->y - scalar;
    pair_value->x = x;
    pair_value->y = y;
}

// scale_vector2(v2, s): v2 *= s.
GT_FUNCTION(0x08B4A560u, scale_vector2, Void, (Game &game, Ptr<float> vector, float s)) {
    for (u32 i = 0; i < 2u; ++i) vector[i] = hot::psp_mul(vector[i], s);
}

// Divides both floats of the pair by the scalar.
GT_FUNCTION(0x08B4A57Cu, divide_vector2_by_scalar, Void, (Game &game, Ptr<Object_08B4A57C> pair_value, float divisor)) {
    const float x = pair_value->x / divisor;
    const float y = pair_value->y / divisor;
    pair_value->x = x;
    pair_value->y = y;
}

// Adds f12 to the three components.
GT_FUNCTION(0x08B4A598u, add_scalar_to_vector3, Void, (Game &game, Ptr<Vector3> vector, float scalar)) {
    const float x = vector->x;
    const float y = vector->y;
    const float z = vector->z;
    const float new_x = x + scalar;
    const float new_y = scalar + y;
    const float new_z = scalar + z;
    vector->x = new_x;
    vector->z = new_z;
    vector->y = new_y;
}

// Subtracts f12 from the three components.
GT_FUNCTION(0x08B4A5C0u, subtract_scalar_from_vector3, Void, (Game &game, Ptr<Vector3> vector, float offset)) {
    const float x = vector->x;
    const float y = vector->y;
    const float z = vector->z;
    const float new_x = x - offset;
    const float new_y = y - offset;
    const float new_z = z - offset;
    vector->x = new_x;
    vector->z = new_z;
    vector->y = new_y;
}

// scale_vector3(v3, s): v3 *= s.
GT_FUNCTION(0x08B4A5E8u, scale_vector3, Void, (Game &game, Ptr<float> vector, float s)) {
    for (u32 i = 0; i < 3u; ++i) vector[i] = hot::psp_mul(vector[i], s);
}

GT_FUNCTION(0x08B4A610u, divide_vector3_by_scalar, Void, (Game &game, Ptr<Vector3> self, float divisor)) {
    float divided_x = self->x;
    float divided_y = self->y;
    float divided_z = self->z;
    divided_x = divided_x / divisor;
    divided_y = divided_y / divisor;
    divided_z = divided_z / divisor;
    bits(self->x) = bits_of(divided_x);
    bits(self->z) = bits_of(divided_z);
    bits(self->y) = bits_of(divided_y);
}

// scale_vector4(v4, s): v4 *= s, component by component.
GT_FUNCTION(0x08B4A6A0u, scale_vector4, Void, (Game &game, Ptr<float> vector, float s)) {
    for (u32 i = 0; i < 4u; ++i) vector[i] = hot::psp_mul(vector[i], s);
}

// divide_vector4_by_scalar(v4, s): v4 /= s.
GT_FUNCTION(0x08B4A6D4u, divide_vector4_by_scalar, Void, (Game &game, Ptr<float> vector, float s)) {
    for (u32 i = 0; i < 4u; ++i) vector[i] = vector[i] / s;
}

// func_08B4A708(v2) -> x * x + y * y.
GT_FUNCTION(0x08B4A708u, func_08B4A708, Float, (Game &game, Ptr<Object_088AB868_2> self)) {
    const float x = self->x;
    const float y = self->y;
    return hot::psp_mul(x, x) + hot::psp_mul(y, y);
}

GT_FUNCTION(0x08B4A720u, get_squared_length_vector3, Float, (Game &game, Ptr<Vector3> self)) {
    const float x = self->x;
    const float y = self->y;
    const float z = self->z;
    const float sum = hot::psp_mul(x, x) + hot::psp_mul(y, y);
    return sum + hot::psp_mul(z, z);
}

// get_squared_length_vector4(v4) / get_squared_length_vector3(v3) -> the sum of the squares, left to right.
GT_FUNCTION(0x08B4A744u, get_squared_length_vector4, Float, (Game &game, Ptr<Vector4> self)) {
    const float x = self->x;
    const float y = self->y;
    const float z = self->z;
    const float w = self->w;
    float sum = hot::psp_mul(x, x) + hot::psp_mul(y, y);
    sum = sum + hot::psp_mul(z, z);
    return sum + hot::psp_mul(w, w);
}

// transform_vector4_by_matrix(out, m, v): out = m x v for a 4x4 matrix and a 4-vector (vtfm4.q C010, E100, C000: m in M100, v in
// C000, the result in C010), stored with svl.q / svr.q (unaligned out).
GT_FUNCTION(0x08B4A774u, transform_vector4_by_matrix, Void, (Game &game, u32 out, u32 m, u32 v)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, m + 0x10u * column);
    for (u32 row = 0u; row < 4u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, v + 4u * row);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, out + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, out);
}

// func_088CEF88 with other constants:
GT_FUNCTION(0x08B4A7A4u, func_08B4A7A4, Float, (Game &game, Ptr<Object_08B4A7A4> self)) {
    const float addend = self->f4;
    const float answer = self->f0;
    return answer + addend;
}

// Sum of three floats.
GT_FUNCTION(0x08B4A7B4u, func_08B4A7B4, Float, (Game &game, Ptr<Vector3> values)) {
    return values->x + values->y + values->z;
}

// Sum of four floats.
GT_FUNCTION(0x08B4A7CCu, sum_vector4_components, Float, (Game &game, Ptr<Vector4> in)) {
    float sum = in->x + in->y;
    sum = sum + in->z;
    return sum + in->w;
}

GT_FUNCTION(0x08B4A7ECu, dot_vector4, Float, (Game &game, Ptr<Vector4> self, Ptr<Vector4> object)) {
    float sum = hot::psp_mul(self->x, object->x) + hot::psp_mul(self->y, object->y);
    sum = sum + hot::psp_mul(self->z, object->z);
    return sum + hot::psp_mul(self->w, object->w);
}

// cross_vector3(d3, a3, b3): d = a x b (the cross product). Each component re-reads a and b after the previous one
// is stored, as the original does: an in-place call (d == a or d == b) sees the components already written.
GT_FUNCTION(0x08B4A82Cu, cross_vector3, Void, (Game &game, Ptr<Vector3> d, Ptr<Vector3> a, Ptr<Vector3> b)) {
    auto ax = [&] { return float(a->x); };
    auto ay = [&] { return float(a->y); };
    auto az = [&] { return float(a->z); };
    auto bx = [&] { return float(b->x); };
    auto by = [&] { return float(b->y); };
    auto bz = [&] { return float(b->z); };
    d->x = hot::psp_mul(ay(), bz()) - hot::psp_mul(az(), by());
    d->y = hot::psp_mul(az(), bx()) - hot::psp_mul(ax(), bz());
    d->z = hot::psp_mul(ax(), by()) - hot::psp_mul(ay(), bx());
}

// out = first + second, four floats component by component
GT_FUNCTION(0x08B4A890u, add_vector4, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 4u; ++i) out[i] = first[i] + second[i];
}

// out = first - second, four floats component by component
GT_FUNCTION(0x08B4A8D4u, subtract_vector4, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 4u; ++i) out[i] = first[i] - second[i];
}

// out = first * second, four floats component by component
GT_FUNCTION(0x08B4A918u, multiply_vector4_componentwise, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 4u; ++i) out[i] = hot::psp_mul(first[i], second[i]);
}

// Component-wise division of two 4-float vectors.
GT_FUNCTION(0x08B4A95Cu, divide_vector4_componentwise, Void, (Game &game, u32 out, u32 a, u32 b)) {
    for (u32 offset = 0x0u; offset != 0x10u; offset += 0x4u) {
        const float divisor = float_at(game, b + offset);
        put_float(game, out + offset, float_at(game, a + offset) / divisor);
    }
}

// dot_vector3(a3, b3) / dot_vector4(a4, b4) -> the dot product, left to right.
GT_FUNCTION(0x08B4A9A0u, dot_vector3, Float, (Game &game, Ptr<Vector3> self, Ptr<Vector3> object)) {
    float sum = hot::psp_mul(self->x, object->x) + hot::psp_mul(self->y, object->y);
    return sum + hot::psp_mul(self->z, object->z);
}

// d = a x b (the cross product); the loads and stores interleave as in the original (d may overlap a or b).
GT_FUNCTION(0x08B4A9D0u, cross_vector3_interleaved, Void, (Game &game, Ptr<Vector3> d, Ptr<Vector3> a, Ptr<Vector3> b)) {
    {
        const float bz = b->z, by = b->y, ay = a->y, az = a->z;
        d->x = hot::psp_mul(ay, bz) - hot::psp_mul(az, by);
    }
    {
        const float bx = b->x, bz = b->z, az = a->z, ax = a->x;
        d->y = hot::psp_mul(az, bx) - hot::psp_mul(ax, bz);
    }
    {
        const float ay = a->y, bx = b->x, ax = a->x, by = b->y;
        d->z = hot::psp_mul(ax, by) - hot::psp_mul(ay, bx);
    }
}

// out = first + second, for three components
GT_FUNCTION(0x08B4AA34u, add_vector3, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 3u; ++i) out[i] = first[i] + second[i];
}

// out = first - second, for three components
GT_FUNCTION(0x08B4AA68u, subtract_vector3, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 3u; ++i) out[i] = first[i] - second[i];
}

// Component-wise product of two 3-vectors.
GT_FUNCTION(0x08B4AA9Cu, multiply_vector3_componentwise, Void, (Game &game, Ptr<Vector3> out, Ptr<Vector3> left, Ptr<Vector3> right)) {
    const float right_x = right->x;
    const float left_x = left->x;
    out->x = hot::psp_mul(left_x, right_x);
    const float right_y = right->y;
    const float left_y = left->y;
    out->y = hot::psp_mul(left_y, right_y);
    const float left_z = left->z;
    const float right_z = right->z;
    out->z = hot::psp_mul(left_z, right_z);
}

// Component-wise quotient of two 3-vectors. Plain division: the recompiled original keeps the host's NaN for 0/0.
GT_FUNCTION(0x08B4AAD0u, divide_vector3_componentwise, Void, (Game &game, Ptr<Vector3> out, Ptr<Vector3> left, Ptr<Vector3> right)) {
    const float right_x = right->x;
    const float left_x = left->x;
    out->x = left_x / right_x;
    const float right_y = right->y;
    const float left_y = left->y;
    out->y = left_y / right_y;
    const float left_z = left->z;
    const float right_z = right->z;
    out->z = left_z / right_z;
}

GT_FUNCTION(0x08B4AB98u, transform_vector3_copy, Void, (Game &game, u32 a0, u32 matrix, Ptr<Object_08B4AB98_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector3, local, 0u);
    bits(local.x) = source->x;
    bits(local.y) = source->y;
    bits(local.z) = source->z;
    multiply_matrix3_by_vector3(game, a0, matrix, &local);
}

// dot_vector2(a, b) -> a.x * b.x + a.y * b.y (two-component dot product, in f0).
GT_FUNCTION(0x08B4ABCCu, dot_vector2, Float, (Game &game, Ptr<Object_08B4ABCC> a, Ptr<Object_08B4ABCC_1> b)) {
    const float other_y = b->y;
    const float other_x = b->x;
    const float y_product = hot::psp_mul(a->y, other_y);
    return hot::psp_mul(a->x, other_x) + y_product;
}

// cross_vector2(a2, b2) -> a.x * b.y - a.y * b.x.
GT_FUNCTION(0x08B4ABECu, cross_vector2, Float, (Game &game, Ptr<Object_088AB868_2> self, Ptr<Object_088AB868_2> object)) {
    const float ax = self->x;
    const float ay = self->y;
    const float bx = object->x;
    const float by = object->y;
    return hot::psp_mul(ax, by) - hot::psp_mul(ay, bx);
}

// out = first + second, for two components
GT_FUNCTION(0x08B4AC0Cu, add_vector2, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 2u; ++i) out[i] = first[i] + second[i];
}

// out = first - second, for two components
GT_FUNCTION(0x08B4AC30u, subtract_vector2, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 2u; ++i) out[i] = first[i] - second[i];
}

// multiply_vector2_componentwise(out, a, b): out = (a.x * b.x, a.y * b.y); each component is stored before the next is loaded.
GT_FUNCTION(0x08B4AC54u, multiply_vector2_componentwise, Void, (Game &game, Ptr<Object_08B4AC54> out, Ptr<Object_08B4AC54_1> a, Ptr<Object_08B4AC54_2> b)) {
    out->f0 = hot::psp_mul(a->x, b->f0);
    const float y_multiplier = b->y;
    const float y_product = hot::psp_mul(a->y, y_multiplier);
    out->y = y_product;
}

// Divides a pair by the pair at a2.
GT_FUNCTION(0x08B4AC78u, divide_vector2_componentwise, Void, (Game &game, Ptr<Object_08B4AC78> out, Ptr<Object_08B4AC78_1> in, Ptr<Object_08B4AC78_2> divisor)) {
    float below = divisor->x;
    float above = in->x;
    out->x = above / below;
    above = in->f4;
    below = divisor->f4;
    out->y = above / below;
}

// Two dot products against a2: a1.x * a2.x + a1.z * a2.y at a0 + 0, a1.y * a2.x + a1.w * a2.y at a0 + 4.
GT_FUNCTION(0x08B4AC9Cu, multiply_matrix2_by_vector2, Void, (Game &game, Ptr<Object_088AB868> out, Ptr<Vector4> first, Ptr<Object_08B4AC9C_2> second)) {
    const float a2x = second->x;
    const float a2y = second->y;
    const float sum_x = hot::psp_mul(first->x, a2x);
    const float sum_z = hot::psp_mul(first->z, a2y);
    out->x = bits_of(sum_x + sum_z);
    // The second row reads both vectors again, after the store above (out may be one of them).
    const float sum_w = hot::psp_mul(first->w, second->y);
    const float sum_y = hot::psp_mul(first->y, second->x);
    out->y = bits_of(sum_y + sum_w);
}

// transform_point_by_matrix4(out, m, p): out = m x (p, 1) for a 4x4 matrix and a point (vhtfm4.q C010, E100, C000); the first three
// lanes are stored (+8, +0, +4, in the original's order).
GT_FUNCTION(0x08B4ACE0u, transform_point_by_matrix4, Void, (Game &game, u32 out, Ptr<Object_08AD1518> m, u32 p)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, m + 0x10u * column);
    for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, p + 4u * row);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 3u);
    vfpu::store_scalar(game.rt, game.ctx, 0x41u, out + 8u);
    vfpu::store_scalar(game.rt, game.ctx, 0x01u, out);
    vfpu::store_scalar(game.rt, game.ctx, 0x21u, out + 4u);
}

// Two dot products written as floats to a0 and a0+4, with the vector at a1 and the pair of floats at a2:
// x = a1[0]*a2[0] + a1[0xC]*a2[4] + a1[0x18], then y = a1[4]*a2[0] + a1[0x10]*a2[4] + a1[0x1C] (the second is read after x
// is stored, as the original does). f0 = y.
GT_FUNCTION(0x08B4AD10u, transform_point2_by_matrix3, Void, (Game &game, Ptr<Object_08B4AD10> out, Ptr<Object_08B4AD10_1> vec, Ptr<Object_08B4AD10_2> mat)) {
    float x = hot::psp_mul(vec->f0, mat->x);
    x = x + hot::psp_mul(vec->m01, mat->y);
    x = x + vec->m02;
    out->x = x;
    float y = hot::psp_mul(vec->m10, mat->x);
    y = y + hot::psp_mul(vec->m11, mat->y);
    y = y + vec->m12;
    out->y = y;
}

// Calls transform_point2_by_matrix3 with a copy, on the stack, of the two floats at `pair`.
GT_FUNCTION(0x08B4AD64u, transform_point2_copy, Void, (Game &game, Ptr<Object_08B4AD10> out, Ptr<Object_08B4AD10_1> vec, Ptr<Object_089C5148_3> pair)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B4AD10_2, local_0, 0u);
    const u32 second = bits(pair->y);
    const u32 first = bits(pair->x);
    bits(local_0.y) = second;
    bits(local_0.x) = first;
    transform_point2_by_matrix3(game, out, vec, &local_0);
}

// multiply_matrix2_by_vector_copy(out, a1, v): copies the two floats of v to a frame and calls multiply_matrix2_by_vector2(out, a1, frame).
GT_FUNCTION(0x08B4AD90u, multiply_matrix2_by_vector_copy, Void, (Game &game, Ptr<Object_088AB868> out, Ptr<Vector4> a1, Ptr<Object_088AB868_2> v)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B4AC9C_2, local_0, 0u);
    const float source_y = v->y;
    const float source_x = v->x;
    local_0.y = source_y;
    local_0.x = source_x;  // the jal's delay slot
    multiply_matrix2_by_vector2(game, out, a1, &local_0);
}

// transform_point_by_matrix4 with other constants:
GT_FUNCTION(0x08B4ADBCu, transform_point_by_matrix4_alt, Void, (Game &game, u32 out, u32 m, u32 p)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, m + 0x10u * column);
    for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, p + 4u * row);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 3u);
    vfpu::store_scalar(game.rt, game.ctx, 0x41u, out + 8u);
    vfpu::store_scalar(game.rt, game.ctx, 0x01u, out);
    vfpu::store_scalar(game.rt, game.ctx, 0x21u, out + 4u);
}

// transform_vector4_by_matrix with other constants:
GT_FUNCTION(0x08B4ADECu, transform_vector4_by_matrix_alt, Void, (Game &game, u32 out, u32 m, u32 v)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, m + 0x10u * column);
    for (u32 row = 0u; row < 4u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, v + 4u * row);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, out + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, out);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4AF8C (a0 = destination quaternion, a1 / a2 = the two quaternions, f12 = the weight): the frame copies are
// scaled by 1 - weight (a1's) and weight (a2's), added by 0x08B4A890 and written to a0.
GT_FUNCTION(0x08B4AF8Cu, lerp_quaternion, Void, (Game &game, Ptr<float> dest, Ptr<float> first, Ptr<float> second, float weight)) {
    GT_FRAME(0x50u);
    for (unsigned i = 0; i < 4u; ++i) put_float(game, frame.at(0x10u + 4u * i), first[i]);
    scale_vector4(game, frame.at(0x10u), 1.0f - weight);
    for (unsigned i = 0; i < 4u; ++i) put_float(game, frame.at(4u * i), second[i]);
    scale_vector4(game, frame.at(0u), weight);
    for (unsigned i = 0; i < 4u; ++i) put_float(game, frame.at(0x20u + 4u * i), float_at(game, frame.at(0x10u + 4u * i)));
    add_vector4(game, frame.at(0x20u), frame.at(0x20u), frame.at(0u));
    for (unsigned i = 0; i < 4u; ++i) dest[i] = float_at(game, frame.at(0x20u + 4u * i));
}

// The 3x3 rotation matrix of a quaternion, written as nine packed floats.
GT_FUNCTION(0x08B4B074u, convert_quaternion_to_matrix3, Void, (Game &game, Ptr<Vector4> quaternion, Ptr<Object_08B4B074_1> out)) {
    const float z = quaternion->z;
    const float y = quaternion->y;
    const float x = quaternion->x;
    const float z2 = z + z;
    const float y2 = y + y;
    const float x2 = x + x;
    const float w = quaternion->w;
    const float zz = hot::psp_mul(z, z2);
    const float yy = hot::psp_mul(y, y2);
    const float xx = hot::psp_mul(x, x2);
    const float wx = hot::psp_mul(x2, w);
    const float wz = hot::psp_mul(w, z2);
    const float xy = hot::psp_mul(x2, y);
    const float wy = hot::psp_mul(w, y2);
    const float xz = hot::psp_mul(x2, z);
    const float yz = hot::psp_mul(z, y2);
    out->m22 = (1.0f - xx) - yy;
    out->f0 = (1.0f - yy) - zz;
    out->m10 = xy - wz;
    out->m20 = xz + wy;
    out->m01 = xy + wz;
    out->m11 = (1.0f - zz) - xx;
    out->m21 = yz - wx;
    out->m02 = xz - wy;
    out->m12 = wx + yz;
}

// The 4x4 matrix of the quaternion {x, y, z, w} with the translation in the last row, written to `out` (the fourth column is 0, 0, 0, 1).
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B4B114u, build_matrix4_from_quaternion_translation, Void, (Game &game, Ptr<Object_0888233C_1> quaternion, Ptr<Object_08B4B114_1> out, float translation_x, float translation_y, float translation_z)) {
    const float qz = quaternion->quaternion_z, qy = quaternion->quaternion_y, qx = quaternion->quaternion_x;
    const float z2 = qz + qz, y2 = qy + qy, x2 = qx + qx;
    const float qw = quaternion->quaternion_w;
    // the doubled products of the components
    const float zz = hot::psp_mul(qz, z2), yy = hot::psp_mul(qy, y2), xx = hot::psp_mul(qx, x2);
    const float one = 1.0f;
    const float xw = hot::psp_mul(x2, qw), zw = hot::psp_mul(qw, z2), xy = hot::psp_mul(x2, qy);
    const float yw = hot::psp_mul(qw, y2), xz = hot::psp_mul(x2, qz);
    const float one_zz = one - zz;
    const float yz = hot::psp_mul(qz, y2);
    const float one_xx = one - xx, one_yy = one - yy;
    // the elements of the rotation, by row and column of `out`
    const float m01 = xy + zw, m02 = xz - yw, m12 = xw + yz;
    const float m22 = one_xx - yy, m00 = one_yy - zz, m11 = one_zz - xx;
    const float m10 = xy - zw, m20 = xz + yw, m21 = yz - xw;
    out->m33 = one;
    out->m00 = m00;
    out->m10 = m10;
    out->m20 = m20;
    out->translation_x = translation_x;
    out->m01 = m01;
    out->m11 = m11;
    out->f24 = m21;
    out->f34 = translation_y;
    out->m02 = m02;
    out->m12 = m12;
    out->f28 = m22;
    out->translation_z = translation_z;
    out->fC = 0u;
    out->m13 = 0u;
    out->f2C = 0u;
}

// The 4x4 matrix of a quaternion with a translation in the last row, as build_matrix4_from_quaternion_translation makes it, for other types.
GT_FUNCTION(0x08B4B1D0u, build_matrix4_from_quaternion_translation_alt, Void, (Game &game, Ptr<Vector4> quaternion, Ptr<Object_08B4B1D0_1> out, float translation_x, float translation_y, float translation_z)) {
    const float qz = quaternion->z, qy = quaternion->y, qx = quaternion->x;
    const float z2 = qz + qz, y2 = qy + qy, x2 = qx + qx;
    const float qw = quaternion->w;
    // the doubled products of the components
    const float zz = hot::psp_mul(qz, z2), yy = hot::psp_mul(qy, y2), xx = hot::psp_mul(qx, x2);
    const float one = 1.0f;
    const float xw = hot::psp_mul(x2, qw), zw = hot::psp_mul(qw, z2), xy = hot::psp_mul(x2, qy);
    const float yw = hot::psp_mul(qw, y2), xz = hot::psp_mul(x2, qz);
    const float one_zz = one - zz;
    const float yz = hot::psp_mul(qz, y2);
    const float one_xx = one - xx, one_yy = one - yy;
    // the elements of the rotation, by row and column of `out`
    const float m01 = xy + zw, m02 = xz - yw, m12 = xw + yz;
    const float m22 = one_xx - yy, m00 = one_yy - zz, m11 = one_zz - xx;
    const float m10 = xy - zw, m20 = xz + yw, m21 = yz - xw;
    out->m33 = one;
    out->m00 = m00;
    out->m10 = m10;
    out->m20 = m20;
    out->translation_x = translation_x;
    out->m01 = m01;
    out->m11 = m11;
    out->m21 = m21;
    out->f34 = translation_y;
    out->f8 = m02;
    out->m12 = m12;
    out->m22 = m22;
    out->translation_z = translation_z;
    out->m03 = 0u;
    out->m13 = 0u;
    out->m23 = 0u;
}

// Quaternion to a 4x4 matrix whose fourth row is (0, 0, 0, 1).
GT_FUNCTION(0x08B4B28Cu, build_matrix4_with_translation_column, Void, (Game &game, Ptr<Vector4> quaternion, Ptr<Object_08B4B28C_1> out, float fourth_x, float fourth_y, float fourth_z)) {
    const float z = quaternion->z, y = quaternion->y, x = quaternion->x;
    const float two_z = z + z, two_y = y + y, two_x = x + x;
    const float w = quaternion->w;
    const float zz = hot::psp_mul(z, two_z), yy = hot::psp_mul(y, two_y), xx = hot::psp_mul(x, two_x);
    const float xw = hot::psp_mul(two_x, w), zw = hot::psp_mul(w, two_z), xy = hot::psp_mul(two_x, y);
    const float yw = hot::psp_mul(w, two_y), xz = hot::psp_mul(two_x, z), yz = hot::psp_mul(z, two_y);
    out->m33 = 1.0f;
    out->m00 = (1.0f - yy) - zz;
    out->m01 = xy - zw;
    out->m02 = xz + yw;
    out->translation_x = fourth_x;
    out->m10 = xy + zw;
    out->m11 = (1.0f - zz) - xx;
    out->m12 = yz - xw;
    out->f1C = fourth_y;
    out->m20 = xz - yw;
    out->m21 = xw + yz;
    out->m22 = (1.0f - xx) - yy;
    out->translation_z = fourth_z;
    out->m30 = 0u;
    out->m31 = 0u;
    out->m32 = 0u;
}

// Quaternion to a 3x3 rotation with the translation in the fourth words.
GT_FUNCTION(0x08B4B348u, build_matrix4x3_from_quaternion_translation, Void, (Game &game, Ptr<Vector4> quaternion, Ptr<Object_08B4B348_1> out, float translation_x, float translation_y, float translation_z)) {
    const float z = quaternion->z, y = quaternion->y, x = quaternion->x;
    const float two_z = z + z, two_y = y + y, two_x = x + x;
    const float w = quaternion->w;
    const float zz = hot::psp_mul(z, two_z), yy = hot::psp_mul(y, two_y), xx = hot::psp_mul(x, two_x);
    const float xw = hot::psp_mul(two_x, w), zw = hot::psp_mul(w, two_z), xy = hot::psp_mul(two_x, y);
    const float yw = hot::psp_mul(w, two_y), xz = hot::psp_mul(two_x, z), yz = hot::psp_mul(z, two_y);
    out->translation_z = translation_z;
    out->m00 = (1.0f - yy) - zz;
    out->fC = xy - zw;
    out->m20 = xz + yw;
    out->translation_x = translation_x;
    out->m01 = xy + zw;
    out->m11 = (1.0f - zz) - xx;
    out->m21 = yz - xw;
    out->f28 = translation_y;
    out->m02 = xz - yw;
    out->f14 = xw + yz;
    out->m22 = (1.0f - xx) - yy;
}

// Writes a 4x4 matrix derived from a quaternion (x, y, z, w) to the output.
GT_FUNCTION(0x08B4B3F4u, build_matrix3x4_from_quaternion_translation, Void, (Game &game, Ptr<Vector4> q, Ptr<Object_08B4B3F4_1> out, float fourth_x, float fourth_y, float fourth_z)) {
    const float x = q->x, y = q->y, z = q->z, w = q->w;
    const float two_x = x + x, two_y = y + y, two_z = z + z;
    const float xx = hot::psp_mul(x, two_x), yy = hot::psp_mul(y, two_y), zz = hot::psp_mul(z, two_z);
    const float xw = hot::psp_mul(two_x, w), yw = hot::psp_mul(w, two_y), xy = hot::psp_mul(two_x, y);
    const float zw = hot::psp_mul(w, two_z), xz = hot::psp_mul(two_x, z), yz = hot::psp_mul(z, two_y);
    const float one = std::bit_cast<float>(0x3F800000u);
    out->translation_z = fourth_z;
    out->m00 = one - yy - zz;
    out->f4 = xy - zw;
    out->m02 = xz + yw;
    out->translation_x = fourth_x;
    out->f10 = xy + zw;
    out->m11 = one - zz - xx;
    out->m12 = yz - xw;
    out->translation_y = fourth_y;
    out->m20 = xz - yw;
    out->m21 = xw + yz;
    out->m22 = one - xx - yy;
}

// A row of the rotation matrix of a quaternion, fourth element given.
GT_FUNCTION(0x08B4B590u, get_quaternion_x_axis_vector4, Void, (Game &game, Ptr<Vector4> quat, Ptr<Vector4> out, float last)) {
    const float y = quat->y;
    const float z = quat->z;
    const float w = quat->w;
    const float x = quat->x;
    const float a = (0.5f - hot::psp_mul(y, y)) - hot::psp_mul(z, z);
    const float b = hot::psp_mul(y, x) + hot::psp_mul(z, w);
    const float c = hot::psp_mul(z, x) - hot::psp_mul(y, w);
    out->w = last;
    out->z = c + c;
    out->x = a + a;
    out->y = b + b;
}

// A row of the rotation matrix of a quaternion, fourth element given.
GT_FUNCTION(0x08B4B5F0u, get_quaternion_y_axis_vector4, Void, (Game &game, Ptr<Vector4> quat, Ptr<Vector4> out, float last)) {
    const float z = quat->z;
    const float x = quat->x;
    const float w = quat->w;
    const float y = quat->y;
    const float a = hot::psp_mul(x, y) - hot::psp_mul(z, w);
    const float b = (0.5f - hot::psp_mul(z, z)) - hot::psp_mul(x, x);
    const float c = hot::psp_mul(y, z) + hot::psp_mul(x, w);
    out->w = last;
    out->z = c + c;
    out->x = a + a;
    out->y = b + b;
}

// A row of the rotation matrix of a quaternion, fourth element given.
GT_FUNCTION(0x08B4B650u, get_quaternion_z_axis_vector4, Void, (Game &game, Ptr<Vector4> quat, Ptr<Vector4> out, float last)) {
    const float x = quat->x;
    const float y = quat->y;
    const float w = quat->w;
    const float z = quat->z;
    const float a = hot::psp_mul(x, z) + hot::psp_mul(y, w);
    const float b = hot::psp_mul(z, y) - hot::psp_mul(x, w);
    const float c = (0.5f - hot::psp_mul(x, x)) - hot::psp_mul(y, y);
    out->w = last;
    out->y = b + b;
    out->x = a + a;
    out->z = c + c;
}

// 0x08B4B6B0 (a0 = out, a1 = A, a2 = B; four floats each at +0/+4/+8/+C): the quaternion product out = A * B, component
// by component (x, y, z, w). Every component rereads its inputs, as the asm does, so an out that aliases A or B behaves the same.
GT_FUNCTION(0x08B4B6B0u, multiply_quaternions, Void, (Game &game, Ptr<Vector4> out, u32 a, u32 b)) {
    const auto fa = [&](u32 k) { return float_at(game, a + k); };
    const auto fb = [&](u32 k) { return float_at(game, b + k); };
    out->x = ((fb(0xCu) * fa(0x0u) + fa(0xCu) * fb(0x0u)) - fb(0x4u) * fa(0x8u)) + fa(0x4u) * fb(0x8u);
    out->y = ((fb(0xCu) * fa(0x4u) + fa(0xCu) * fb(0x4u)) + fb(0x0u) * fa(0x8u)) - fa(0x0u) * fb(0x8u);
    out->z = ((fa(0x0u) * fb(0x4u) - fb(0x0u) * fa(0x4u)) + fb(0xCu) * fa(0x8u)) + fa(0xCu) * fb(0x8u);
    out->w = ((fa(0xCu) * fb(0xCu) - fa(0x0u) * fb(0x0u)) - fa(0x4u) * fb(0x4u)) - fa(0x8u) * fb(0x8u);
}

GT_FUNCTION(0x08B4B858u, func_08B4B858, Void, (Game &game, Ptr<Vector4> first, Ptr<Vector4> second)) {
    (void)first;
    (void)second;
    multiply_quaternions_preloaded(game, first, first, second);
}

// A column of the rotation matrix of the quaternion at a0, written to a1.
GT_FUNCTION(0x08B4B954u, get_quaternion_x_axis, Void, (Game &game, Ptr<Vector4> q, Ptr<Vector3> out)) {
    const float y = q->y;
    const float z = q->z;
    const float w = q->w;
    const float x = q->x;
    float a = 0.5f - hot::psp_mul(y, y);
    const float yw = hot::psp_mul(y, w);
    float b = hot::psp_mul(z, x) - yw;
    a = a - hot::psp_mul(z, z);
    const float c = hot::psp_mul(y, x) + hot::psp_mul(z, w);
    b = b + b;
    a = a + a;
    out->z = b;
    out->x = a;
    out->y = c + c;
}

// Another column of the quaternion's rotation matrix.
GT_FUNCTION(0x08B4B9B0u, get_quaternion_y_axis, Void, (Game &game, Ptr<Vector4> q, Ptr<Vector3> out)) {
    const float z = q->z;
    const float x = q->x;
    const float w = q->w;
    const float zz = hot::psp_mul(z, z);
    const float y = q->y;
    const float xw = hot::psp_mul(x, w);
    float a = hot::psp_mul(y, z);
    float c = 0.5f - zz;
    float b = hot::psp_mul(x, y);
    const float zw = hot::psp_mul(z, w);
    const float xx = hot::psp_mul(x, x);
    a = a + xw;
    b = b - zw;
    c = c - xx;
    out->z = a + a;
    out->x = b + b;
    out->y = c + c;
}

// The third column of the quaternion's rotation matrix.
GT_FUNCTION(0x08B4BA0Cu, get_quaternion_z_axis, Void, (Game &game, Ptr<Vector4> q, Ptr<Vector3> out)) {
    const float x = q->x;
    const float y = q->y;
    const float w = q->w;
    const float z = q->z;
    float a = 0.5f - hot::psp_mul(x, x);
    const float xw = hot::psp_mul(x, w);
    float b = hot::psp_mul(z, y) - xw;
    a = a - hot::psp_mul(y, y);
    const float c = hot::psp_mul(x, z) + hot::psp_mul(y, w);
    b = b + b;
    a = a + a;
    out->y = b;
    out->z = a;
    out->x = c + c;
}

// rotate_vector3(quaternion, a1): rotate_vector3_by_quaternion(quaternion, &tmp) fills three floats, copied to a1[0..2]. v0 = its v0.
GT_FUNCTION(0x08B4BA68u, rotate_vector3, Void, (Game &game, Ptr<Vector4> quaternion, Ptr<Object_08B4BA68_1> out, Ptr<Vector3> a2)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector3, local_0, 0u);
    rotate_vector3_by_quaternion(game, quaternion, &local_0, a2);
    const u32 y = bits(local_0.y);
    const u32 z = bits(local_0.z);
    const u32 x = bits(local_0.x);
    bits(out->vector.y) = y;
    bits(out->vector.x) = x;
    bits(out->vector.z) = z;
}

// Copies the four floats that 0x08B4B4A0 answers to a1.
GT_FUNCTION(0x08B4BAB0u, rotate_vector4, Void, (Game &game, Ptr<Vector4> self, Ptr<Object_08B4BAB0_1> out, Ptr<Vector4> a2)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local_0, 0u);
    rotate_vector4_by_quaternion(game, self, &local_0, a2);
    const u32 b = bits(local_0.y);
    const u32 c = bits(local_0.z);
    const u32 d = bits(local_0.w);
    const u32 a = bits(local_0.x);
    bits(out->position.y) = b;
    bits(out->position.x) = a;
    bits(out->position.w) = d;
    bits(out->position.z) = c;
}

// set_from_axis_angle(out, axis, f12 = angle): compute_sine_cosine(&s, &c) with angle * 0.5 gives s and c (in a frame);
// out = (axis.x * s, axis.y * s, axis.z * s, c), stored in the original's order.
GT_FUNCTION(0x08B4BB00u, set_from_axis_angle, Void, (Game &game, Ptr<Vector4> out, Ptr<Vector3> axis, float angle)) {
    float y_component = 0.5f;
    const float half_angle = hot::psp_mul(angle, 0.5f);
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    compute_sine_cosine(game, address_of(local_0), &local_4, half_angle);
    const float sine = local_0;
    const float cosine = local_4;
    out->x = hot::psp_mul(axis->x, sine);
    y_component = hot::psp_mul(axis->y, sine);
    out->y = y_component;
    float z_component = axis->z;
    out->w = cosine;
    z_component = hot::psp_mul(z_component, sine);
    out->z = z_component;
}

GT_FUNCTION(0x08B4BC24u, set_from_rotation_vector_2, Void, (Game &game, Ptr<Vector4> self, Ptr<Vector3> vector)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_rotation_vector(game, &local, vector);
    func_08B4B858(game, self, &local);
}

GT_FUNCTION(0x08B4BC58u, premultiply_by_rotation_vector, Void, (Game &game, Ptr<Vector4> self, Ptr<Vector3> vector)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_rotation_vector(game, &local, vector);
    func_08B4B864(game, self, &local);
}

GT_FUNCTION(0x08B4BC8Cu, rotate_by_axis_angle, Void, (Game &game, Ptr<Vector4> self, Ptr<Vector3> axis, float angle)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local, 0u);
    set_from_axis_angle(game, &local, axis, angle);
    func_08B4B858(game, self, &local);
}

// Rotates a quaternion about one axis by the given angle.
GT_FUNCTION(0x08B4BE38u, rotate_about_x_2, Void, (Game &game, Ptr<Vector4> quaternion, float angle)) {
    const float half = hot::psp_mul(angle, 0.5f);
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    compute_sine_cosine(game, address_of(local_0), &local_4, half);
    const float s = local_0;
    const float c = local_4;
    const float x = quaternion->x;
    const float y = quaternion->y;
    const float z = quaternion->z;
    const float w = quaternion->w;
    const float new_z = hot::psp_mul(s, y) + hot::psp_mul(c, z);
    const float new_x = hot::psp_mul(w, s) + hot::psp_mul(x, c);
    const float new_w = hot::psp_mul(w, c) - hot::psp_mul(s, x);
    const float new_y = hot::psp_mul(c, y) - hot::psp_mul(s, z);
    quaternion->z = new_z;
    quaternion->w = new_w;
    quaternion->x = new_x;
    quaternion->y = new_y;
}

// Rotates a quaternion about one axis by the given angle.
GT_FUNCTION(0x08B4BF50u, rotate_about_y_2, Void, (Game &game, Ptr<Vector4> quaternion, float angle)) {
    const float half = hot::psp_mul(angle, 0.5f);
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    compute_sine_cosine(game, address_of(local_0), &local_4, half);
    const float s = local_0;
    const float c = local_4;
    const float x = quaternion->x;
    const float y = quaternion->y;
    const float z = quaternion->z;
    const float w = quaternion->w;
    const float new_z = hot::psp_mul(c, z) - hot::psp_mul(s, x);
    const float new_x = hot::psp_mul(x, c) + hot::psp_mul(z, s);
    const float new_w = hot::psp_mul(c, w) - hot::psp_mul(s, y);
    const float new_y = hot::psp_mul(s, w) + hot::psp_mul(c, y);
    quaternion->z = new_z;
    quaternion->w = new_w;
    quaternion->x = new_x;
    quaternion->y = new_y;
}

} // namespace gt::game
