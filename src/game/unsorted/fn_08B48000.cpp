// Functions from 08B48000 on, in address order.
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
GT_FUNCTION(0x08B48078u, func_08B48078, Word, (Game &game, u32 a0, u32 key)) {
    u32 node = word(game, a0 + 0x10u);
    u32 found = 0u;
    while (node != 0u) {
        const u32 item = word(game, node + 0x0u);
        const u32 first = word(game, item + 0x0u);
        if (first == key) {
            found = item;
            break;
        }
        node = word(game, node + 0x8u);
    }
    return found;
}

GT_FUNCTION(0x08B480C0u, func_08B480C0, Word, (Game &game, u32 self, u32 name, u32 other, u32 raw_mode)) {
    constexpr u32 kCompareMode1 = 0x08B3F9E0u;
    constexpr u32 kCompareMode0 = 0x08B3F980u;
    Frame frame(game, 0x30u);
    const u32 mode = raw_mode & 0xFFu;
    call_virtual(game, self, 0x14u, {self, name, other, raw_mode});

    u32 found = 0xFFFFFFFFu;
    for (u32 node = word(game, self + 0x30u); node != 0u; node = word(game, node + 8u)) {
        const u32 entry = word(game, node);
        if (u8_at(game, entry + 0x30u) == 0u) continue;
        if (static_cast<s32>(word(game, entry)) < 0) continue;
        if (name == 0u && other == 0u) continue;
        const u32 compare = mode != 0u ? kCompareMode1 : kCompareMode0;
        if (name != 0u && call_address(game, compare, {name, entry + 4u}).v0 == 0u) continue;
        if (other != 0u && call_address(game, compare, {other, entry + 0x1Au}).v0 == 0u) continue;
        found = word(game, entry);
        break;
    }

    call_virtual(game, self, 0x18u, {self});
    return found;
}

// 0x08B48398 (a0 = an owner, a1 = text): a 0x44-byte block from the owner's +0x28 port (0x10 bytes) whose first half
// and +0x1A half-open out and whose +0x30..+0x40 words are cleared; non-null text becomes +0x40 through the same port.
GT_FUNCTION(0x08B48398u, func_08B48398, Word, (Game &game, u32 owner, u32 text)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08B2CB18(game, word(game, owner + 0x28u), 0x44u, 0x10u);
    if (block != 0u) {
        func_08B3FA98(game, block + 4u);
        func_08B3FA98(game, block + 0x1Au);
        put(game, block, 0u);
        func_08B3F838(game, block + 4u);
        func_08B3F838(game, block + 0x1Au);
        put8(game, block + 0x30u, 0u);
        put8(game, block + 0x31u, 0u);
        put8(game, block + 0x32u, 0u);
        put(game, block + 0x34u, 0u);
        put(game, block + 0x38u, 0u);
        put(game, block + 0x3Cu, 0u);
        put(game, block + 0x40u, 0u);
    }
    if (text != 0u) put(game, block + 0x40u, func_08B2CB18(game, word(game, owner + 0x28u), text, 0x10u));
    return block;
}

// 0x08B484CC (a0 = object with a vtable at +0, a1 = a key or -1): first virtual slot +0x14, then the list at
// +0x2C is walked (node -> item, item[0] is the key, node + 8 the next): each match (key -1 matches everything)
// gets virtual slot +0xAC, its member +0x40 and itself released through 0x08B2CE7C, the node unlinked with
// 0x08B1FC48 and released; a -1 key keeps walking, any other key stops. Tail call: virtual slot +0x18.
GT_FUNCTION(0x08B484CCu, func_08B484CC, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x20u);
    const u32 list = self + 0x2Cu;
    call_pointer(game, word(game, word(game, self) + 0x14u), {self});
    u32 node = word(game, list + 4u);
    while (node != 0u) {
        const u32 item = word(game, node);
        if (word(game, item) != key && key != 0xFFFFFFFFu) {
            node = word(game, node + 8u);
            continue;
        }
        call_pointer(game, word(game, word(game, self) + 0xACu), {self, item});
        const u32 extra = word(game, item + 0x40u);
        if (extra != 0u) func_08B2CE7C(game, word(game, self + 0x28u), extra);
        func_08B2CE7C(game, word(game, self + 0x28u), item);
        const u32 next = word(game, node + 8u);  // read in the unlink call's delay slot
        func_08B1FC48(game, list, node);
        func_08B2CE7C(game, word(game, self + 0x28u), node);
        node = next;
        if (key != 0xFFFFFFFFu) break;
    }
    frame.close();
    return call_address(game, word(game, word(game, self) + 0x18u), {self}).v0;
}

GT_FUNCTION(0x08B485C8u, func_08B485C8, Void, (Game &game, u32 self)) {
    // Constructor: installs the vtable at 0x08CDAB78, zeroes the fields and builds the two members at +0x0C and +0x2C.
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDAB78u);
        put(game, self + 4u, 0u);
        put(game, self + 8u, 0u);
        func_08C52464(game, self + 0xCu);
        put(game, self + 0x18u, 0u);
        put(game, self + 0x1Cu, 0u);
        put(game, self + 0x20u, 0u);
        put(game, self + 0x24u, 0u);
        put(game, self + 0x28u, 0u);
        func_08C52494(game, self + 0x2Cu);
        put(game, self + 0x40u, 0u);
        put(game, self + 0x44u, 0u);
        put(game, self + 0x38u, 0u);
        put8(game, self + 0x3Cu, 0u);
    }
}

// 0x08B48638 (a0 = object): writes the vtable 0x08CDAB78 and zeroes the fields, calls two member constructors, returns 0.
GT_FUNCTION(0x08B48638u, func_08B48638, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDAB78u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    func_08C52464(game, self + 0xCu);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    func_08C52494(game, self + 0x2Cu);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x38u, 0u);
    put8(game, self + 0x3Cu, 0);
    return 0u;
}

GT_FUNCTION(0x08B486A8u, func_08B486A8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            put(game, self, 0x08CDAB78u);
            put(game, self + 0x2Cu, 0x08CDAC38u);
            func_08B1FD74(game, self + 0x2Cu);
            put(game, self + 0xCu, 0x08CDAC48u);
        }
    }
    return func_08B1FD74(game, self + 0xCu);
}

GT_FUNCTION(0x08B486F8u, func_08B486F8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            put(game, self, 0x08CDAB78u);
            put(game, self + 0x2Cu, 0x08CDAC38u);
            func_08B1FD74(game, self + 0x2Cu);
            put(game, self + 0xCu, 0x08CDAC48u);
        }
    }
    return func_08B1FD74(game, self + 0xCu);
}

// func_08B61528 with other constants:
GT_FUNCTION(0x08B487A0u, func_08B487A0, Void, (Game &game, u32 a0)) {
    put8(game, a0 + 4u, 0u);
    put(game, a0, 0u);
}

GT_FUNCTION(0x08B487ACu, func_08B487AC, Void, (Game &game, u32 a0)) {
    put8(game, a0 + 4u, 0u);
    put(game, a0, 0u);
}

GT_FUNCTION(0x08B487FCu, func_08B487FC, Void, (Game &game, u32 a0)) {
    func_08B487B8(game, a0);
}

GT_FUNCTION(0x08B48804u, func_08B48804, Void, (Game &game, u32 a0)) {
    func_08B487B8(game, a0);
}

// Binary search of the name a1 in the table of this object; returns the found entry's value.
GT_FUNCTION(0x08B48848u, func_08B48848, Word, (Game &game, u32 self, u32 name)) {
    Frame frame(game, 0x10u);
    if (name == 0u || u8_at(game, name) == 0u) {
        return 0u;
    }
    const u32 count = word(game, self + 4u);
    const u32 entry = gt_libc_bsearch(game, name, word(game, self + 8u), count, 8u, 0x08B48840u);
    return entry != 0u ? word(game, entry + 4u) : 0u;
}

GT_FUNCTION(0x08B48A68u, func_08B48A68, Void, (Game &game, u32 first, u32 second)) {
    (void)first;
    (void)second;
    put(game, first, second);
    func_08B489D0(game, second, second);
}

GT_FUNCTION(0x08B48BE4u, func_08B48BE4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B48BECu, func_08B48BEC, Void, (Game &)) {
}

GT_FUNCTION(0x08B48BF4u, func_08B48BF4, Void, (Game &)) {
}

// 0x08B48BFC (a0 = pointer to a word): the word 0 gives 0x08CB5668, 1 gives 0x08CB5660, any other value 0x08CB5664; v0 = that.
GT_FUNCTION(0x08B48BFCu, UnitSystem_get_unit_of_velocity, Word, (Game &game, u32 a0)) {
    const u32 kind = word(game, a0);
    if (kind == 0u) {
        return 0x08CB5668u;
    } else if (kind == 1u) {
        return 0x08CB5660u;
    } else {
        return 0x08CB5664u;
    }
}

// ---- 0x08B48CB8: the word at this + 8 selects a string: 1 -> 0x08CB56A0, 2 -> 0x08CB5690,
// 0 -> 0x08CB5698, anything else -> 0x08CB5694. ----
GT_FUNCTION(0x08B48CB8u, UnitSystem_get_unit_of_torque, Word, (Game &game, u32 a0)) {
    switch (word(game, a0 + 8u)) {
    case 1u: return 0x08CB56A0u;
    case 2u: return 0x08CB5690u;
    case 0u: return 0x08CB5698u;
    default: return 0x08CB5694u;
    }
}

// --- 0x08B48CFC: a name string chosen by a state word -------------------------------------------------------------------------
GT_FUNCTION(0x08B48CFCu, UnitSystem_get_unit_of_rpm, Word, (Game &game, u32 a0)) {
    const u32 state = word(game, a0 + 0xCu);
    if (state == 1u) {
        return 0x08CB56B4u;
    } else if (state == 0u) {
        return 0x08CB56B0u;
    } else if (state == 2u) {
        return 0x08CB56BCu;
    } else if (state == 3u) {
        return 0x08CB56A8u;
    } else {
        return 0x08CB5694u;
    }
}

// 0x08B48D68 (a0 = the object; v0 = a rodata address): the object's code at +0x10 (0..4) indexes the five-entry table at 0x08C95448, whose
// handlers each return one rodata address: 0 -> 0x08CB56D4, 1 and 2 -> 0x08CB56DC, 3 -> 0x08CB56E0, 4 -> 0x08CB56C4; any other code returns 0x08CB56D0.
GT_FUNCTION(0x08B48D68u, func_08B48D68, Word, (Game &game, u32 a0)) {
    const u32 code = word(game, a0 + 0x10u);
    if (code >= 5u) {
        return 0x08CB56D0u;
    }
    // the same five entries the jump table at 0x08C95448 holds, in index order
    const u32 results[5] = {0x08CB56D4u, 0x08CB56DCu, 0x08CB56DCu, 0x08CB56E0u, 0x08CB56C4u};
    return results[code];
}

// ---- 0x08B48DCC: the same table read at this + 0x14: 1 -> 0x08CB56F4, 2 -> 0x08CB56E8, 0 -> 0x08CB56F0,
// anything else -> 0x08CB5694. ----
GT_FUNCTION(0x08B48DCCu, UnitSystem_get_unit_of_temperature, Word, (Game &game, u32 a0)) {
    switch (word(game, a0 + 0x14u)) {
    case 1u: return 0x08CB56F4u;
    case 2u: return 0x08CB56E8u;
    case 0u: return 0x08CB56F0u;
    default: return 0x08CB5694u;
    }
}

// Maps the state word read from *a0 to one of three constant addresses: 0 -> 0x08CB5708, 1 -> 0x08CB56FC, else 0x08CB5704.
GT_FUNCTION(0x08B48E10u, func_08B48E10, Word, (Game &game, u32 a0)) {
    const u32 state = word(game, a0);
    u32 result = 0x08CB5704u;
    if (state == 0u) result = 0x08CB5708u;
    else if (state == 1u) result = 0x08CB56FCu;
    return result;
}

// Maps the state word read from *a0 to one of three constant addresses: 0 -> 0x08CB5710, 1 -> 0x08CB570C, else 0x08CB5704.
GT_FUNCTION(0x08B48E44u, func_08B48E44, Word, (Game &game, u32 a0)) {
    const u32 state = word(game, a0);
    u32 result = 0x08CB5704u;
    if (state == 0u) result = 0x08CB5710u;
    else if (state == 1u) result = 0x08CB570Cu;
    return result;
}

// Maps the state word read from *a0 to one of three constant addresses: 0 -> 0x08CB5710, 1 -> 0x08CB56FC, else 0x08CB5704.
GT_FUNCTION(0x08B48E78u, func_08B48E78, Word, (Game &game, u32 a0)) {
    const u32 state = word(game, a0);
    u32 result = 0x08CB5704u;
    if (state == 0u) result = 0x08CB5710u;
    else if (state == 1u) result = 0x08CB56FCu;
    return result;
}

// 0x08B48EAC (a0 = pointer to a mode, f12 = a value): mode 0 scales by 0x40666666 (3.6), mode 1 also by 0x3F1F136A,
// anything else passes the value through; f0 (and f12) is the result, v0 = 1.
GT_FUNCTION(0x08B48EACu, UnitSystem_get_velocity_for_display, Float, (Game &game, u32 a0, float value)) {
    const u32 mode = word(game, a0);
    if (mode == 0u) {
        value = hot::psp_mul(value, float_of(0x40666666u));
    } else if (mode == 1u) {
        value = hot::psp_mul(hot::psp_mul(value, float_of(0x40666666u)), float_of(0x3F1F136Au));
    }
    return value;
}

// ---------------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------------------------
// 0x08B49014 (a0 = object, f12/f13 = floats): 0x08B48FA0(object, f13) answers a float; the object's mode at +0x10
// (1/2 -> one scale, 3/4 -> another, else a third) then picks a small integer through clamped float ranges.
GT_FUNCTION(0x08B49014u, func_08B49014, Word, (Game &game, u32 self, float f20, float f1_given)) {
    Frame frame(game, 0x20u);
    (void)frame;
    const float f1 = func_08B48FA0(game, self, f1_given);

    auto limit_c = [&](float f12) -> u32 {
        if (f12 < float_of(0x3C23D70Au)) return 0u;
        if (f1 < float_of(0x358637BDu)) return 0x3E7u;
        const float value = (f12 * float_of(0x3C23D70Au)) / f1;
        const s32 truncated = gt::trunc_word(value);
        if (float_of(0x4479C000u) < value) return 0x3E7u;
        return static_cast<u32>(truncated);
    };
    auto limit_b = [&]() -> u32 {
        if (f20 < float_of(0x3A83126Fu)) return 0x3E7u;
        const float value = hot::psp_mul(f1, float_of(0x49742400u)) / f20;
        const s32 truncated = gt::trunc_word(value);
        if (float_of(0x4479C000u) <= value) return 0x3E7u;
        return static_cast<u32>(truncated);
    };

    const s32 mode = static_cast<s32>(word(game, self + 0x10u));
    if (mode == 2 || mode == 1) {
        return limit_c(hot::psp_mul(f20, float_of(0x3F1F136Au)));
    } else if (mode < 3) {
        return limit_c(f20);
    } else if (mode < 5) {
        return limit_b();
    } else {
        return limit_c(f20);
    }
}

// func_08B193CC with other constants:
GT_FUNCTION(0x08B494D8u, func_08B494D8, Word, (Game &game, u32 object)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        value = func_08B48BE4(game);
    }
    return UnitSystem_set_unit_system(game, object, value);
}

GT_FUNCTION(0x08B49504u, func_08B49504, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) return func_08B494D8(game, 0x08D6950Cu);
    return 0xFFFFu;
}

// func_08B193CC with other constants:
GT_FUNCTION(0x08B49540u, func_08B49540, Word, (Game &game, u32 object)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        value = func_08B48BE4(game);
    }
    return UnitSystem_set_unit_system(game, object, value);
}

// Copies a global word into the object and continues.
GT_FUNCTION(0x08B495C8u, func_08B495C8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, 0x08D6959Cu);
    put(game, a0, value);
    return func_08B4956C(game);
}

// func_08B495C8 with other constants:
GT_FUNCTION(0x08B495D8u, func_08B495D8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, 0x08D6959Cu);
    put(game, a0, value);
    return func_08B4956C(game);
}

GT_FUNCTION(0x08B495E8u, func_08B495E8, Void, (Game &)) {
}

GT_FUNCTION(0x08B495F0u, func_08B495F0, Void, (Game &)) {
}

GT_FUNCTION(0x08B495F8u, func_08B495F8, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) return func_08B495C8(game, 0x08D69524u);
    return 0xFFFFu;
}

// func_08B49634(i) -> the word 8 * i bytes into the table at 0x08D69528 for i < 14, else the default 0x08CB574C.
GT_FUNCTION(0x08B49634u, func_08B49634, Word, (Game &game, u32 a0)) {
    return a0 < 14u ? word(game, 0x08D69528u + a0 * 8u) : 0x08CB574Cu;
}

GT_FUNCTION(0x08B49660u, func_08B49660, Word, (Game &game, u32 index)) {
    u32 value = 0xFFFFFFFFu;
    if (index < 0xEu) value = word(game, 0x08D69528u + (index << 3) + 0x4u);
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
GT_FUNCTION(0x08B496C0u, func_08B496C0, Word, (Game &, u32 n, s32 x)) {
    constexpr u32 kDefault = 0x08C955B4u;
    if (n != 1u && n != 2u) {
        return kDefault;
    }
    const s32 sign = x >> 31;
    const s32 hundreds = (static_cast<s32>((static_cast<s64>(x) * static_cast<s32>(0x51EB851Fu)) >> 32) >> 5) - sign;
    const s32 low_hundred = x - hundreds * 100;
    if (static_cast<u32>(low_hundred - 10) < 10u) {
        return 0x08CB5758u;
    }
    const s32 tens = (static_cast<s32>((static_cast<s64>(x) * static_cast<s32>(0x66666667u)) >> 32) >> 2) - sign;
    const s32 units = x - tens * 10;
    if (units == 1) return 0x08CB575Cu;
    else if (units == 2) return 0x08CB5760u;
    else if (units == 3) return 0x08CB5764u;
    else return 0x08CB5758u;
}

// Stores what 0x08B497A0 answers for `key` at +0 and answers 1 when that is below 0xE (unsigned); otherwise 0.
GT_FUNCTION(0x08B49814u, func_08B49814, Void, (Game &game, u32 self, u32 key)) {
    u32 found;
    {
        Frame frame(game, 0x10u);
        found = UnitSystem_get_language_index(game, key);
        if (found < 0xEu) {
            put(game, self, found);
        }
    }
}

// func_08B49858(this, value) -> 1 and this[0] = value when value < 14, else 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): value >= 14 (no store; v1 = 0 from the delay slot, v0 = v1 at the jr).
GT_FUNCTION(0x08B49858u, func_08B49858, Void, (Game &game, u32 a0, u32 a1)) {
    const bool ok = a1 < 14u;
    if (ok) put(game, a0, a1);
}

// 0x08B49874 (f12 = x): f0 = +0 for a zero magnitude, else copysign(1.0, x) built bit by bit as the asm does.
GT_FUNCTION(0x08B49874u, func_08B49874, Float, (Game &, float f0)) {
    const u32 bits = std::bit_cast<u32>(f0);
    if ((bits & 0x7FFFFFFFu) == 0u) {
        return 0.0f;
    } else {
        return std::bit_cast<float>((bits & 0x80000000u) | 0x3F800000u);
    }
}

// Fractional part of a float.
GT_FUNCTION(0x08B49944u, func_08B49944, Float, (Game &, float value)) {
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
GT_FUNCTION(0x08B49A68u, func_08B49A68, Float, (Game &, float value)) {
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
GT_FUNCTION(0x08B49B60u, func_08B49B60, Float, (Game &, float value)) {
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
GT_FUNCTION(0x08B49BCCu, func_08B49BCC, Float, (Game &, float value)) {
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
GT_FUNCTION(0x08B49C38u, func_08B49C38, Float, (Game &, float value)) {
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

// func_08B49D7C(x) -> 0 for x < 0, else sqrt(x).
GT_FUNCTION(0x08B49D7Cu, func_08B49D7C, Float, (Game &, float f0)) {
    return f0 < 0.0f ? 0.0f : std::sqrt(f0);
}

// func_08B49F3C(f12): f0 = 0x3FC90FDB (pi / 2 as a float) - func_08B49D98(...). v0 = that function's v0.
GT_FUNCTION(0x08B49F3Cu, func_08B49F3C, Float, (Game &game, float f0)) {
    const Frame original_frame(game, 0x10u);
    const float inner = func_08B49D98(game, f0);
    return std::bit_cast<float>(0x3FC90FDBu) - inner;
}

// func_08B49F68(f12 = x) -> f0: the tangent of x. x is first brought into [-pi/2, pi/2] (the reduction is done with trunc.w.s of (x + pi/2) * (1/pi), or of (pi/2 - x) * (1/pi) for x <= 0, times -pi (0xC0490FDB), then x - pi * n); then, with c1 = 0xBEE3AF08, c2 = 0xBDE41177, c3 = 0x3C82DAA2, c4 = 0x3A8CEC36 and the three arms of the asm:
// x > pi/4 (0x3F490FDB): u = pi/2 - x, f0 = ((u2 * c1 + 1) + u2 * u2 * c3) / ((u + u3 * c2) + u2 * u3 * c4); x < -pi/4: the same with u = -pi/2 - x (0xBFC90FDB); otherwise f0 = (x + (x2 * x3 * c4 + x3 * c2)) / ((x4 * c3 + x2 * c1) + 1) with x2 = x * x, x3 = x * x2, x4 = x2 * x2. The asm keeps the operand order of every add (float adds do not associate).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `const auto series = [&](float u) {`; `if (quarter_pi < x) {`; `} else if (x < -quarter_pi) {`
GT_FUNCTION(0x08B49F68u, func_08B49F68, Float, (Game &, float x)) {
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

// func_08B4A430(y = f12, x = f13): atan2 of two floats. Both below the smallest normal (0x00800000) in magnitude answer 0. Otherwise the signs are folded away (bit 2 = y negative, bit 1 = x negative) and the
// smaller magnitude is divided by the larger (bit 0 set when x is the smaller one: the quotient is x / y), r = func_08B4A198(quotient); then r is mirrored as pi/2 - r (bit 0), pi - r (bit 1) and negated
// (bit 2). Result in f0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): both magnitudes below the smallest normal (0x00800000): the answer is 0.0.
GT_FUNCTION(0x08B4A430u, func_08B4A430, Float, (Game &game, float a, float b)) {
    const float tiny = float_of(0x00800000u);
    Frame frame(game, 0x10u);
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
    float f1 = func_08B4A198(game, quotient);
    if ((sign & 1u) != 0u) f1 = float_of(0x3FC90FDBu) - f1;
    if ((sign & 2u) != 0u) f1 = float_of(0x40490FDBu) - f1;
    if ((sign & 4u) != 0u) f1 = -f1;
    return f1;
}

// Adds the scalar to both floats of the pair.
GT_FUNCTION(0x08B4A528u, func_08B4A528, Void, (Game &game, u32 pair_value, float f0)) {
    float kept_f0 = 0.0f;
    const float x = float_at(game, pair_value);
    const float y = float_at(game, pair_value + 4u);
    kept_f0 = x + f0;
    const float next_f0 = f0 + y;
    put_float(game, pair_value, kept_f0);
    put_float(game, pair_value + 4u, next_f0);
}

// Subtracts the scalar from both floats of the pair.
GT_FUNCTION(0x08B4A544u, func_08B4A544, Void, (Game &game, u32 pair_value, float f0)) {
    const float x = float_at(game, pair_value) - f0;
    const float y = float_at(game, pair_value + 4u) - f0;
    put_float(game, pair_value, x);
    put_float(game, pair_value + 4u, y);
}

// func_08B4A560(v2, s): v2 *= s.
GT_FUNCTION(0x08B4A560u, func_08B4A560, Void, (Game &game, u32 a0, float s)) {
    for (u32 i = 0; i < 2u; ++i) put_float(game, a0 + 4u * i, hot::psp_mul(float_at(game, a0 + 4u * i), s));
}

// Divides both floats of the pair by the scalar.
GT_FUNCTION(0x08B4A57Cu, func_08B4A57C, Void, (Game &game, u32 pair_value, float f0)) {
    const float x = float_at(game, pair_value) / f0;
    const float y = float_at(game, pair_value + 4u) / f0;
    put_float(game, pair_value, x);
    put_float(game, pair_value + 4u, y);
}

// Adds f12 to the three components.
GT_FUNCTION(0x08B4A598u, func_08B4A598, Void, (Game &game, u32 vector, float f0)) {
    const float x = float_at(game, vector);
    const float y = float_at(game, vector + 0x4u);
    const float z = float_at(game, vector + 0x8u);
    const float new_x = x + f0;
    const float new_y = f0 + y;
    const float new_z = f0 + z;
    put_float(game, vector, new_x);
    put_float(game, vector + 0x8u, new_z);
    put_float(game, vector + 0x4u, new_y);
}

// Subtracts f12 from the three components.
GT_FUNCTION(0x08B4A5C0u, func_08B4A5C0, Void, (Game &game, u32 vector, float f0)) {
    const float x = float_at(game, vector);
    const float y = float_at(game, vector + 0x4u);
    const float z = float_at(game, vector + 0x8u);
    const float new_x = x - f0;
    const float new_y = y - f0;
    const float new_z = z - f0;
    put_float(game, vector, new_x);
    put_float(game, vector + 0x8u, new_z);
    put_float(game, vector + 0x4u, new_y);
}

// func_08B4A5E8(v3, s): v3 *= s.
GT_FUNCTION(0x08B4A5E8u, func_08B4A5E8, Void, (Game &game, u32 a0, float s)) {
    for (u32 i = 0; i < 3u; ++i) put_float(game, a0 + 4u * i, hot::psp_mul(float_at(game, a0 + 4u * i), s));
}

GT_FUNCTION(0x08B4A610u, func_08B4A610, Void, (Game &game, u32 a0, float f0)) {
    float kept_f0 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0);
    kept_f2 = float_at(game, a0 + 4u);
    kept_f0 = float_at(game, a0 + 8u);
    kept_f1 = kept_f1 / f0;
    kept_f2 = kept_f2 / f0;
    kept_f0 = kept_f0 / f0;
    put(game, a0, bits_of(kept_f1));
    put(game, a0 + 8u, bits_of(kept_f0));
    put(game, a0 + 4u, bits_of(kept_f2));
}

// func_08B4A6A0(v4, s): v4 *= s, component by component.
GT_FUNCTION(0x08B4A6A0u, func_08B4A6A0, Void, (Game &game, u32 a0, float s)) {
    for (u32 i = 0; i < 4u; ++i) put_float(game, a0 + 4u * i, hot::psp_mul(float_at(game, a0 + 4u * i), s));
}

// func_08B4A6D4(v4, s): v4 /= s.
GT_FUNCTION(0x08B4A6D4u, func_08B4A6D4, Void, (Game &game, u32 a0, float s)) {
    for (u32 i = 0; i < 4u; ++i) put_float(game, a0 + 4u * i, float_at(game, a0 + 4u * i) / s);
}

// func_08B4A708(v2) -> x * x + y * y.
GT_FUNCTION(0x08B4A708u, func_08B4A708, Float, (Game &game, u32 a0)) {
    const float x = float_at(game, a0);
    const float y = float_at(game, a0 + 4u);
    return hot::psp_mul(x, x) + hot::psp_mul(y, y);
}

GT_FUNCTION(0x08B4A720u, func_08B4A720, Float, (Game &game, u32 a0)) {
    const float x = float_at(game, a0);
    const float y = float_at(game, a0 + 4u);
    const float z = float_at(game, a0 + 8u);
    const float sum = hot::psp_mul(x, x) + hot::psp_mul(y, y);
    return sum + hot::psp_mul(z, z);
}

// func_08B4A744(v4) / func_08B4A720(v3) -> the sum of the squares, left to right.
GT_FUNCTION(0x08B4A744u, func_08B4A744, Float, (Game &game, u32 a0)) {
    const float x = float_at(game, a0);
    const float y = float_at(game, a0 + 4u);
    const float z = float_at(game, a0 + 8u);
    const float w = float_at(game, a0 + 12u);
    float sum = hot::psp_mul(x, x) + hot::psp_mul(y, y);
    sum = sum + hot::psp_mul(z, z);
    return sum + hot::psp_mul(w, w);
}

// func_08B4A774(out, m, v): out = m x v for a 4x4 matrix and a 4-vector (vtfm4.q C010, E100, C000: m in M100, v in
// C000, the result in C010), stored with svl.q / svr.q (unaligned out).
GT_FUNCTION(0x08B4A774u, func_08B4A774, Void, (Game &game, u32 out, u32 m, u32 v)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, m + 0x10u * column);
    for (u32 row = 0u; row < 4u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, v + 4u * row);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, out + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, out);
}

// func_088CEF88 with other constants:
GT_FUNCTION(0x08B4A7A4u, func_08B4A7A4, Float, (Game &game, u32 a0)) {
    float answer = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0 + 0x4u);
    answer = float_at(game, a0 + 0x0u);
    return answer + kept_f1;
}

// Sum of three floats.
GT_FUNCTION(0x08B4A7B4u, func_08B4A7B4, Float, (Game &game, u32 values)) {
    return float_at(game, values) + float_at(game, values + 0x4u) + float_at(game, values + 0x8u);
}

// Sum of four floats.
GT_FUNCTION(0x08B4A7CCu, func_08B4A7CC, Float, (Game &game, u32 in)) {
    float sum = float_at(game, in) + float_at(game, in + 4u);
    sum = sum + float_at(game, in + 8u);
    return sum + float_at(game, in + 0xCu);
}

GT_FUNCTION(0x08B4A7ECu, func_08B4A7EC, Float, (Game &game, u32 a0, u32 a1)) {
    float sum = hot::psp_mul(float_at(game, a0), float_at(game, a1)) + hot::psp_mul(float_at(game, a0 + 4u), float_at(game, a1 + 4u));
    sum = sum + hot::psp_mul(float_at(game, a0 + 8u), float_at(game, a1 + 8u));
    return sum + hot::psp_mul(float_at(game, a0 + 12u), float_at(game, a1 + 12u));
}

// func_08B4A82C(d3, a3, b3): d = a x b (the cross product). Each component re-reads a and b after the previous one
// is stored, as the original does: an in-place call (d == a or d == b) sees the components already written.
GT_FUNCTION(0x08B4A82Cu, func_08B4A82C, Void, (Game &game, u32 d, u32 a, u32 b)) {
    auto ax = [&] { return float_at(game, a); };
    auto ay = [&] { return float_at(game, a + 4u); };
    auto az = [&] { return float_at(game, a + 8u); };
    auto bx = [&] { return float_at(game, b); };
    auto by = [&] { return float_at(game, b + 4u); };
    auto bz = [&] { return float_at(game, b + 8u); };
    put_float(game, d, hot::psp_mul(ay(), bz()) - hot::psp_mul(az(), by()));
    put_float(game, d + 4u, hot::psp_mul(az(), bx()) - hot::psp_mul(ax(), bz()));
    put_float(game, d + 8u, hot::psp_mul(ax(), by()) - hot::psp_mul(ay(), bx()));
}

GT_FUNCTION(0x08B4A890u, func_08B4A890, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 4u; ++i) put_float(game, a0 + 4u * i, float_at(game, a1 + 4u * i) + float_at(game, a2 + 4u * i));
}

GT_FUNCTION(0x08B4A8D4u, func_08B4A8D4, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 4u; ++i) put_float(game, a0 + 4u * i, float_at(game, a1 + 4u * i) - float_at(game, a2 + 4u * i));
}

// func_08B4A918(d4, a4, b4): d = a * b component by component.
GT_FUNCTION(0x08B4A918u, func_08B4A918, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 4u; ++i) put_float(game, a0 + 4u * i, hot::psp_mul(float_at(game, a1 + 4u * i), float_at(game, a2 + 4u * i)));
}

// Component-wise division of two 4-float vectors.
GT_FUNCTION(0x08B4A95Cu, func_08B4A95C, Void, (Game &game, u32 out, u32 a, u32 b)) {
    for (u32 offset = 0x0u; offset != 0x10u; offset += 0x4u) {
        const float divisor = float_at(game, b + offset);
        put_float(game, out + offset, float_at(game, a + offset) / divisor);
    }
}

// func_08B4A9A0(a3, b3) / func_08B4A7EC(a4, b4) -> the dot product, left to right.
GT_FUNCTION(0x08B4A9A0u, func_08B4A9A0, Float, (Game &game, u32 a0, u32 a1)) {
    float sum = hot::psp_mul(float_at(game, a0), float_at(game, a1)) + hot::psp_mul(float_at(game, a0 + 4u), float_at(game, a1 + 4u));
    return sum + hot::psp_mul(float_at(game, a0 + 8u), float_at(game, a1 + 8u));
}

// func_08B4A9D0(d3, a3, b3): d = a x b (the cross product); the loads and stores interleave as in the original (d may overlap a or b).
GT_FUNCTION(0x08B4A9D0u, func_08B4A9D0, Void, (Game &game, u32 d, u32 a, u32 b)) {
    {
        const float b2 = float_at(game, b + 8u), b1 = float_at(game, b + 4u), a1 = float_at(game, a + 4u), a2 = float_at(game, a + 8u);
        put_float(game, d, hot::psp_mul(a1, b2) - hot::psp_mul(a2, b1));
    }
    {
        const float b0 = float_at(game, b), b2 = float_at(game, b + 8u), a2 = float_at(game, a + 8u), a0 = float_at(game, a);
        put_float(game, d + 4u, hot::psp_mul(a2, b0) - hot::psp_mul(a0, b2));
    }
    {
        const float a1 = float_at(game, a + 4u), b0 = float_at(game, b), a0 = float_at(game, a), b1 = float_at(game, b + 4u);
        put_float(game, d + 8u, hot::psp_mul(a0, b1) - hot::psp_mul(a1, b0));
    }
}

GT_FUNCTION(0x08B4AA34u, func_08B4AA34, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 3u; ++i) put_float(game, a0 + 4u * i, float_at(game, a1 + 4u * i) + float_at(game, a2 + 4u * i));
}

GT_FUNCTION(0x08B4AA68u, func_08B4AA68, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 3u; ++i) put_float(game, a0 + 4u * i, float_at(game, a1 + 4u * i) - float_at(game, a2 + 4u * i));
}

// Component-wise product of two 3-vectors.
GT_FUNCTION(0x08B4AA9Cu, func_08B4AA9C, Void, (Game &game, u32 out, u32 left, u32 right)) {
    const float right_x = float_at(game, right);
    const float left_x = float_at(game, left);
    put_float(game, out, hot::psp_mul(left_x, right_x));
    const float right_y = float_at(game, right + 0x4u);
    const float left_y = float_at(game, left + 0x4u);
    put_float(game, out + 0x4u, hot::psp_mul(left_y, right_y));
    const float left_z = float_at(game, left + 0x8u);
    const float right_z = float_at(game, right + 0x8u);
    put_float(game, out + 0x8u, hot::psp_mul(left_z, right_z));
}

// Component-wise quotient of two 3-vectors. Plain division: the recompiled original keeps the host's NaN for 0/0.
GT_FUNCTION(0x08B4AAD0u, func_08B4AAD0, Void, (Game &game, u32 out, u32 left, u32 right)) {
    const float right_x = float_at(game, right);
    const float left_x = float_at(game, left);
    put_float(game, out, left_x / right_x);
    const float right_y = float_at(game, right + 0x4u);
    const float left_y = float_at(game, left + 0x4u);
    put_float(game, out + 0x4u, left_y / right_y);
    const float left_z = float_at(game, left + 0x8u);
    const float right_z = float_at(game, right + 0x8u);
    put_float(game, out + 0x8u, left_z / right_z);
}

GT_FUNCTION(0x08B4AB98u, func_08B4AB98, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    put(game, local, word(game, source));
    put(game, local + 0x4u, word(game, source + 0x4u));
    put(game, local + 0x8u, word(game, source + 0x8u));
    func_08B4AB04(game, a0, a1, local);
}

// func_08B4ABCC(a, b) -> a.x * b.x + a.y * b.y (two-component dot product, in f0).
GT_FUNCTION(0x08B4ABCCu, func_08B4ABCC, Float, (Game &game, u32 a, u32 b)) {
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f3 = float_at(game, b + 4u);
    kept_f2 = float_at(game, b);
    kept_f1 = hot::psp_mul(float_at(game, a + 4u), kept_f3);
    return hot::psp_mul(float_at(game, a), kept_f2) + kept_f1;
}

// func_08B4ABEC(a2, b2) -> a.x * b.y - a.y * b.x.
GT_FUNCTION(0x08B4ABECu, func_08B4ABEC, Float, (Game &game, u32 a0, u32 a1)) {
    const float ax = float_at(game, a0);
    const float ay = float_at(game, a0 + 4u);
    const float bx = float_at(game, a1);
    const float by = float_at(game, a1 + 4u);
    return hot::psp_mul(ax, by) - hot::psp_mul(ay, bx);
}

GT_FUNCTION(0x08B4AC0Cu, func_08B4AC0C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 2u; ++i) put_float(game, a0 + 4u * i, float_at(game, a1 + 4u * i) + float_at(game, a2 + 4u * i));
}

GT_FUNCTION(0x08B4AC30u, func_08B4AC30, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 2u; ++i) put_float(game, a0 + 4u * i, float_at(game, a1 + 4u * i) - float_at(game, a2 + 4u * i));
}

// func_08B4AC54(out, a, b): out = (a.x * b.x, a.y * b.y); each component is stored before the next is loaded.
GT_FUNCTION(0x08B4AC54u, func_08B4AC54, Void, (Game &game, u32 out, u32 a, u32 b)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    put_float(game, out, hot::psp_mul(float_at(game, a), float_at(game, b)));
    kept_f1 = float_at(game, b + 4u);
    kept_f0 = hot::psp_mul(float_at(game, a + 4u), kept_f1);
    put_float(game, out + 4u, kept_f0);
}

// Divides a pair by the pair at a2.
GT_FUNCTION(0x08B4AC78u, func_08B4AC78, Void, (Game &game, u32 out, u32 in, u32 divisor)) {
    float below = float_at(game, divisor);
    float above = float_at(game, in);
    put_float(game, out, above / below);
    above = float_at(game, in + 4u);
    below = float_at(game, divisor + 4u);
    put_float(game, out + 4u, above / below);
}

// Two dot products against a2: a1.x * a2.x + a1.z * a2.y at a0 + 0, a1.y * a2.x + a1.w * a2.y at a0 + 4.
GT_FUNCTION(0x08B4AC9Cu, func_08B4AC9C, Void, (Game &game, u32 out, u32 first, u32 second)) {
    const float a2x = float_at(game, second);
    const float a2y = float_at(game, second + 4u);
    const float sum_x = hot::psp_mul(float_at(game, first), a2x);
    const float sum_z = hot::psp_mul(float_at(game, first + 8u), a2y);
    put(game, out, bits_of(sum_x + sum_z));
    // The second row reads both vectors again, after the store above (out may be one of them).
    const float sum_w = hot::psp_mul(float_at(game, first + 0xCu), float_at(game, second + 4u));
    const float sum_y = hot::psp_mul(float_at(game, first + 4u), float_at(game, second));
    put(game, out + 4u, bits_of(sum_y + sum_w));
}

// func_08B4ACE0(out, m, p): out = m x (p, 1) for a 4x4 matrix and a point (vhtfm4.q C010, E100, C000); the first three
// lanes are stored (+8, +0, +4, in the original's order).
GT_FUNCTION(0x08B4ACE0u, func_08B4ACE0, Void, (Game &game, u32 out, u32 m, u32 p)) {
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
GT_FUNCTION(0x08B4AD10u, func_08B4AD10, Void, (Game &game, u32 out, u32 vec, u32 mat)) {
    float x = hot::psp_mul(float_at(game, vec), float_at(game, mat));
    x = x + hot::psp_mul(float_at(game, vec + 0xCu), float_at(game, mat + 4u));
    x = x + float_at(game, vec + 0x18u);
    put_float(game, out, x);
    float y = hot::psp_mul(float_at(game, vec + 4u), float_at(game, mat));
    y = y + hot::psp_mul(float_at(game, vec + 0x10u), float_at(game, mat + 4u));
    y = y + float_at(game, vec + 0x1Cu);
    put_float(game, out + 4u, y);
}

// func_08B4AD64(a0, a1, a2): copies the two floats at a2 to the stack and calls func_08B4AD10(a0, a1, the copy). v0 = its v0.
GT_FUNCTION(0x08B4AD64u, func_08B4AD64, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 second = word(game, a2 + 4u);
    const u32 first = word(game, a2);
    put(game, frame.at(4u), second);
    put(game, frame.at(0u), first);
    func_08B4AD10(game, a0, a1, frame.at(0u));
}

// func_08B4AD90(a0, a1, v): copies the two floats of v to a frame and calls func_08B4AC9C(a0, a1, frame).
GT_FUNCTION(0x08B4AD90u, func_08B4AD90, Void, (Game &game, u32 a0, u32 a1, u32 v)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    Frame frame(game, 0x20u);
    kept_f0 = float_at(game, v + 4u);
    kept_f1 = float_at(game, v);
    put_float(game, frame.at(4u), kept_f0);
    put_float(game, frame.at(0u), kept_f1);  // the jal's delay slot
    func_08B4AC9C(game, a0, a1, frame.at(0u));
}

// func_08B4ACE0 with other constants:
GT_FUNCTION(0x08B4ADBCu, func_08B4ADBC, Void, (Game &game, u32 out, u32 m, u32 p)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, m + 0x10u * column);
    for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, p + 4u * row);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 3u);
    vfpu::store_scalar(game.rt, game.ctx, 0x41u, out + 8u);
    vfpu::store_scalar(game.rt, game.ctx, 0x01u, out);
    vfpu::store_scalar(game.rt, game.ctx, 0x21u, out + 4u);
}

// func_08B4A774 with other constants:
GT_FUNCTION(0x08B4ADECu, func_08B4ADEC, Void, (Game &game, u32 out, u32 m, u32 v)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, m + 0x10u * column);
    for (u32 row = 0u; row < 4u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, v + 4u * row);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, out + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, out);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B4AF8C (a0 = destination quaternion, a1 / a2 = the two quaternions, f12 = the weight): the frame copies are
// scaled by 1 - weight (a1's) and weight (a2's), added by 0x08B4A890 and written to a0.
GT_FUNCTION(0x08B4AF8Cu, func_08B4AF8C, Void, (Game &game, u32 dest, u32 first, u32 second, float weight)) {
    Frame frame(game, 0x50u);
    for (unsigned i = 0; i < 4u; ++i) put_float(game, frame.at(0x10u + 4u * i), float_at(game, first + 4u * i));
    func_08B4A6A0(game, frame.at(0x10u), 1.0f - weight);
    for (unsigned i = 0; i < 4u; ++i) put_float(game, frame.at(4u * i), float_at(game, second + 4u * i));
    func_08B4A6A0(game, frame.at(0u), weight);
    for (unsigned i = 0; i < 4u; ++i) put_float(game, frame.at(0x20u + 4u * i), float_at(game, frame.at(0x10u + 4u * i)));
    func_08B4A890(game, frame.at(0x20u), frame.at(0x20u), frame.at(0u));
    for (unsigned i = 0; i < 4u; ++i) put_float(game, dest + 4u * i, float_at(game, frame.at(0x20u + 4u * i)));
}

// The 3x3 rotation matrix of a quaternion, written as nine packed floats.
GT_FUNCTION(0x08B4B074u, func_08B4B074, Void, (Game &game, u32 quaternion, u32 out)) {
    const float z = float_at(game, quaternion + 0x8u);
    const float y = float_at(game, quaternion + 0x4u);
    const float x = float_at(game, quaternion + 0x0u);
    const float z2 = z + z;
    const float y2 = y + y;
    const float x2 = x + x;
    const float w = float_at(game, quaternion + 0xCu);
    const float zz = hot::psp_mul(z, z2);
    const float yy = hot::psp_mul(y, y2);
    const float xx = hot::psp_mul(x, x2);
    const float wx = hot::psp_mul(x2, w);
    const float wz = hot::psp_mul(w, z2);
    const float xy = hot::psp_mul(x2, y);
    const float wy = hot::psp_mul(w, y2);
    const float xz = hot::psp_mul(x2, z);
    const float yz = hot::psp_mul(z, y2);
    put_float(game, out + 0x20u, (1.0f - xx) - yy);
    put_float(game, out + 0x0u, (1.0f - yy) - zz);
    put_float(game, out + 0xCu, xy - wz);
    put_float(game, out + 0x18u, xz + wy);
    put_float(game, out + 0x4u, xy + wz);
    put_float(game, out + 0x10u, (1.0f - zz) - xx);
    put_float(game, out + 0x1Cu, yz - wx);
    put_float(game, out + 0x8u, xz - wy);
    put_float(game, out + 0x14u, wx + yz);
}

// func_08B4B114(quaternion = a0, out = a1, t = f12-f14): the 4x4 matrix of the quaternion {x, y, z, w} (a0[0..3]) with the translation (f12, f13, f14) in the last row, written to out in the order of the
// original (the fourth column is 0, 0, 0, 1). The temporaries keep the asm's register names.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B4B114u, func_08B4B114, Void, (Game &game, u32 quaternion, u32 out, float f0_given, float f1_given, float f2_given)) {
    const float f2 = float_at(game, quaternion + 8u), f1 = float_at(game, quaternion + 4u);
    float f5 = float_at(game, quaternion);
    const float f7 = f2 + f2, f6 = f1 + f1;
    float f0 = f5 + f5;
    const float f3 = float_at(game, quaternion + 0xCu);
    const float f16 = hot::psp_mul(f2, f7);
    const float f11 = hot::psp_mul(f1, f6);
    f5 = hot::psp_mul(f5, f0);
    const float f8 = 1.0f;
    const float f15 = hot::psp_mul(f0, f3);
    const float f7b = hot::psp_mul(f3, f7);
    float f1b = hot::psp_mul(f0, f1);
    const float f3b = hot::psp_mul(f3, f6);
    f0 = hot::psp_mul(f0, f2);
    float f9 = f8 - f16;
    float f2b = hot::psp_mul(f2, f6);
    float f10 = f8 - f5;
    float f4 = f8 - f11;
    const float f6b = f1b + f7b;
    const float f17 = f0 - f3b;
    const float f18 = f15 + f2b;
    f10 = f10 - f11;
    f4 = f4 - f16;
    f9 = f9 - f5;
    f1b = f1b - f7b;
    f0 = f0 + f3b;
    f2b = f2b - f15;
    put_float(game, out + 0x3Cu, f8);
    put_float(game, out, f4);
    put_float(game, out + 0x10u, f1b);
    put_float(game, out + 0x20u, f0);
    put_float(game, out + 0x30u, f0_given);
    put_float(game, out + 4u, f6b);
    put_float(game, out + 0x14u, f9);
    put_float(game, out + 0x24u, f2b);
    put_float(game, out + 0x34u, f1_given);
    put_float(game, out + 8u, f17);
    put_float(game, out + 0x18u, f18);
    put_float(game, out + 0x28u, f10);
    put_float(game, out + 0x38u, f2_given);
    put(game, out + 0xCu, 0u);
    put(game, out + 0x1Cu, 0u);
    put(game, out + 0x2Cu, 0u);
}

// func_08B4B114 with other constants:
GT_FUNCTION(0x08B4B1D0u, func_08B4B1D0, Void, (Game &game, u32 quaternion, u32 out, float f0_given, float f1_given, float f2_given)) {
    const float f2 = float_at(game, quaternion + 8u), f1 = float_at(game, quaternion + 4u);
    float f5 = float_at(game, quaternion);
    const float f7 = f2 + f2, f6 = f1 + f1;
    float f0 = f5 + f5;
    const float f3 = float_at(game, quaternion + 0xCu);
    const float f16 = hot::psp_mul(f2, f7);
    const float f11 = hot::psp_mul(f1, f6);
    f5 = hot::psp_mul(f5, f0);
    const float f8 = 1.0f;
    const float f15 = hot::psp_mul(f0, f3);
    const float f7b = hot::psp_mul(f3, f7);
    float f1b = hot::psp_mul(f0, f1);
    const float f3b = hot::psp_mul(f3, f6);
    f0 = hot::psp_mul(f0, f2);
    float f9 = f8 - f16;
    float f2b = hot::psp_mul(f2, f6);
    float f10 = f8 - f5;
    float f4 = f8 - f11;
    const float f6b = f1b + f7b;
    const float f17 = f0 - f3b;
    const float f18 = f15 + f2b;
    f10 = f10 - f11;
    f4 = f4 - f16;
    f9 = f9 - f5;
    f1b = f1b - f7b;
    f0 = f0 + f3b;
    f2b = f2b - f15;
    put_float(game, out + 0x3Cu, f8);
    put_float(game, out, f4);
    put_float(game, out + 0x10u, f1b);
    put_float(game, out + 0x20u, f0);
    put_float(game, out + 0x30u, f0_given);
    put_float(game, out + 4u, f6b);
    put_float(game, out + 0x14u, f9);
    put_float(game, out + 0x24u, f2b);
    put_float(game, out + 0x34u, f1_given);
    put_float(game, out + 8u, f17);
    put_float(game, out + 0x18u, f18);
    put_float(game, out + 0x28u, f10);
    put_float(game, out + 0x38u, f2_given);
    put(game, out + 0xCu, 0u);
    put(game, out + 0x1Cu, 0u);
    put(game, out + 0x2Cu, 0u);
}

// Quaternion to a 4x4 matrix whose fourth row is (0, 0, 0, 1).
GT_FUNCTION(0x08B4B28Cu, func_08B4B28C, Void, (Game &game, u32 quaternion, u32 out, float f0, float f1, float f2)) {
    const float z = float_at(game, quaternion + 0x8u), y = float_at(game, quaternion + 0x4u), x = float_at(game, quaternion + 0x0u);
    const float z2 = z + z, y2 = y + y, x2 = x + x;
    const float w = float_at(game, quaternion + 0xCu);
    const float zz = hot::psp_mul(z, z2), yy = hot::psp_mul(y, y2), xx = hot::psp_mul(x, x2);
    const float xw = hot::psp_mul(x2, w), zw = hot::psp_mul(w, z2), xy = hot::psp_mul(x2, y);
    const float yw = hot::psp_mul(w, y2), xz = hot::psp_mul(x2, z), yz = hot::psp_mul(z, y2);
    put_float(game, out + 0x3Cu, 1.0f);
    put_float(game, out + 0x0u, (1.0f - yy) - zz);
    put_float(game, out + 0x4u, xy - zw);
    put_float(game, out + 0x8u, xz + yw);
    put_float(game, out + 0xCu, f0);
    put_float(game, out + 0x10u, xy + zw);
    put_float(game, out + 0x14u, (1.0f - zz) - xx);
    put_float(game, out + 0x18u, yz - xw);
    put_float(game, out + 0x1Cu, f1);
    put_float(game, out + 0x20u, xz - yw);
    put_float(game, out + 0x24u, xw + yz);
    put_float(game, out + 0x28u, (1.0f - xx) - yy);
    put_float(game, out + 0x2Cu, f2);
    put(game, out + 0x30u, 0u);
    put(game, out + 0x34u, 0u);
    put(game, out + 0x38u, 0u);
}

// Quaternion to a 3x3 rotation with the translation in the fourth words.
GT_FUNCTION(0x08B4B348u, func_08B4B348, Void, (Game &game, u32 quaternion, u32 out, float f0, float f1, float f2)) {
    const float z = float_at(game, quaternion + 0x8u), y = float_at(game, quaternion + 0x4u), x = float_at(game, quaternion + 0x0u);
    const float z2 = z + z, y2 = y + y, x2 = x + x;
    const float w = float_at(game, quaternion + 0xCu);
    const float zz = hot::psp_mul(z, z2), yy = hot::psp_mul(y, y2), xx = hot::psp_mul(x, x2);
    const float xw = hot::psp_mul(x2, w), zw = hot::psp_mul(w, z2), xy = hot::psp_mul(x2, y);
    const float yw = hot::psp_mul(w, y2), xz = hot::psp_mul(x2, z), yz = hot::psp_mul(z, y2);
    put_float(game, out + 0x2Cu, f2);
    put_float(game, out + 0x0u, (1.0f - yy) - zz);
    put_float(game, out + 0xCu, xy - zw);
    put_float(game, out + 0x18u, xz + yw);
    put_float(game, out + 0x24u, f0);
    put_float(game, out + 0x4u, xy + zw);
    put_float(game, out + 0x10u, (1.0f - zz) - xx);
    put_float(game, out + 0x1Cu, yz - xw);
    put_float(game, out + 0x28u, f1);
    put_float(game, out + 0x8u, xz - yw);
    put_float(game, out + 0x14u, xw + yz);
    put_float(game, out + 0x20u, (1.0f - xx) - yy);
}

// Writes a 4x4 matrix derived from a quaternion (x, y, z, w) to the output.
GT_FUNCTION(0x08B4B3F4u, func_08B4B3F4, Void, (Game &game, u32 q, u32 out, float f0, float f1, float f2)) {
    const float x = float_at(game, q + 0x0u);
    const float y = float_at(game, q + 0x4u);
    const float z = float_at(game, q + 0x8u);
    const float w = float_at(game, q + 0xCu);
    const float x2 = x + x;
    const float y2 = y + y;
    const float z2 = z + z;
    const float xx = hot::psp_mul(x, x2);
    const float yy = hot::psp_mul(y, y2);
    const float zz = hot::psp_mul(z, z2);
    const float xw = hot::psp_mul(x2, w);
    const float wy = hot::psp_mul(w, y2);
    const float xy = hot::psp_mul(x2, y);
    const float wz = hot::psp_mul(w, z2);
    const float xz = hot::psp_mul(x2, z);
    const float yz = hot::psp_mul(z, y2);
    const float one = std::bit_cast<float>(0x3F800000u);
    put_float(game, out + 0x2Cu, f2);
    put_float(game, out + 0x0u, one - yy - zz);
    put_float(game, out + 0x4u, xy - wz);
    put_float(game, out + 0x8u, xz + wy);
    put_float(game, out + 0xCu, f0);
    put_float(game, out + 0x10u, xy + wz);
    put_float(game, out + 0x14u, one - zz - xx);
    put_float(game, out + 0x18u, yz - xw);
    put_float(game, out + 0x1Cu, f1);
    put_float(game, out + 0x20u, xz - wy);
    put_float(game, out + 0x24u, xw + yz);
    put_float(game, out + 0x28u, one - xx - yy);
}

// A row of the rotation matrix of a quaternion, fourth element given.
GT_FUNCTION(0x08B4B590u, func_08B4B590, Void, (Game &game, u32 quat, u32 out, float last)) {
    const float y = float_at(game, quat + 0x4u);
    const float z = float_at(game, quat + 0x8u);
    const float w = float_at(game, quat + 0xCu);
    const float x = float_at(game, quat);
    const float a = (0.5f - hot::psp_mul(y, y)) - hot::psp_mul(z, z);
    const float b = hot::psp_mul(y, x) + hot::psp_mul(z, w);
    const float c = hot::psp_mul(z, x) - hot::psp_mul(y, w);
    put_float(game, out + 0xCu, last);
    put_float(game, out + 0x8u, c + c);
    put_float(game, out, a + a);
    put_float(game, out + 0x4u, b + b);
}

// A row of the rotation matrix of a quaternion, fourth element given.
GT_FUNCTION(0x08B4B5F0u, func_08B4B5F0, Void, (Game &game, u32 quat, u32 out, float last)) {
    const float z = float_at(game, quat + 0x8u);
    const float x = float_at(game, quat);
    const float w = float_at(game, quat + 0xCu);
    const float y = float_at(game, quat + 0x4u);
    const float a = hot::psp_mul(x, y) - hot::psp_mul(z, w);
    const float b = (0.5f - hot::psp_mul(z, z)) - hot::psp_mul(x, x);
    const float c = hot::psp_mul(y, z) + hot::psp_mul(x, w);
    put_float(game, out + 0xCu, last);
    put_float(game, out + 0x8u, c + c);
    put_float(game, out, a + a);
    put_float(game, out + 0x4u, b + b);
}

// A row of the rotation matrix of a quaternion, fourth element given.
GT_FUNCTION(0x08B4B650u, func_08B4B650, Void, (Game &game, u32 quat, u32 out, float last)) {
    const float x = float_at(game, quat);
    const float y = float_at(game, quat + 0x4u);
    const float w = float_at(game, quat + 0xCu);
    const float z = float_at(game, quat + 0x8u);
    const float a = hot::psp_mul(x, z) + hot::psp_mul(y, w);
    const float b = hot::psp_mul(z, y) - hot::psp_mul(x, w);
    const float c = (0.5f - hot::psp_mul(x, x)) - hot::psp_mul(y, y);
    put_float(game, out + 0xCu, last);
    put_float(game, out + 0x4u, b + b);
    put_float(game, out, a + a);
    put_float(game, out + 0x8u, c + c);
}

// 0x08B4B6B0 (a0 = out, a1 = A, a2 = B; four floats each at +0/+4/+8/+C): the quaternion product out = A * B, component
// by component (x, y, z, w). Every component rereads its inputs, as the asm does, so an out that aliases A or B behaves the same.
GT_FUNCTION(0x08B4B6B0u, func_08B4B6B0, Void, (Game &game, u32 out, u32 a, u32 b)) {
    const auto fa = [&](u32 k) { return float_at(game, a + k); };
    const auto fb = [&](u32 k) { return float_at(game, b + k); };
    put_float(game, out, ((fb(0xCu) * fa(0x0u) + fa(0xCu) * fb(0x0u)) - fb(0x4u) * fa(0x8u)) + fa(0x4u) * fb(0x8u));
    put_float(game, out + 0x4u, ((fb(0xCu) * fa(0x4u) + fa(0xCu) * fb(0x4u)) + fb(0x0u) * fa(0x8u)) - fa(0x0u) * fb(0x8u));
    put_float(game, out + 0x8u, ((fa(0x0u) * fb(0x4u) - fb(0x0u) * fa(0x4u)) + fb(0xCu) * fa(0x8u)) + fa(0xCu) * fb(0x8u));
    put_float(game, out + 0xCu, ((fa(0xCu) * fb(0xCu) - fa(0x0u) * fb(0x0u)) - fa(0x4u) * fb(0x4u)) - fa(0x8u) * fb(0x8u));
}

GT_FUNCTION(0x08B4B858u, func_08B4B858, Void, (Game &game, u32 first, u32 second)) {
    (void)first;
    (void)second;
    func_08B4B7B4(game, first, first, second);
}

// A column of the rotation matrix of the quaternion at a0, written to a1.
GT_FUNCTION(0x08B4B954u, func_08B4B954, Void, (Game &game, u32 q, u32 out)) {
    const float y = float_at(game, q + 4u);
    const float z = float_at(game, q + 8u);
    const float w = float_at(game, q + 0xCu);
    const float x = float_at(game, q);
    float a = 0.5f - hot::psp_mul(y, y);
    const float yw = hot::psp_mul(y, w);
    float b = hot::psp_mul(z, x) - yw;
    a = a - hot::psp_mul(z, z);
    const float c = hot::psp_mul(y, x) + hot::psp_mul(z, w);
    b = b + b;
    a = a + a;
    put_float(game, out + 8u, b);
    put_float(game, out, a);
    put_float(game, out + 4u, c + c);
}

// Another column of the quaternion's rotation matrix.
GT_FUNCTION(0x08B4B9B0u, func_08B4B9B0, Void, (Game &game, u32 q, u32 out)) {
    const float z = float_at(game, q + 8u);
    const float x = float_at(game, q);
    const float w = float_at(game, q + 0xCu);
    const float zz = hot::psp_mul(z, z);
    const float y = float_at(game, q + 4u);
    const float xw = hot::psp_mul(x, w);
    float a = hot::psp_mul(y, z);
    float c = 0.5f - zz;
    float b = hot::psp_mul(x, y);
    const float zw = hot::psp_mul(z, w);
    const float xx = hot::psp_mul(x, x);
    a = a + xw;
    b = b - zw;
    c = c - xx;
    put_float(game, out + 8u, a + a);
    put_float(game, out, b + b);
    put_float(game, out + 4u, c + c);
}

// The third column of the quaternion's rotation matrix.
GT_FUNCTION(0x08B4BA0Cu, func_08B4BA0C, Void, (Game &game, u32 q, u32 out)) {
    const float x = float_at(game, q);
    const float y = float_at(game, q + 4u);
    const float w = float_at(game, q + 0xCu);
    const float z = float_at(game, q + 8u);
    float a = 0.5f - hot::psp_mul(x, x);
    const float xw = hot::psp_mul(x, w);
    float b = hot::psp_mul(z, y) - xw;
    a = a - hot::psp_mul(y, y);
    const float c = hot::psp_mul(x, z) + hot::psp_mul(y, w);
    b = b + b;
    a = a + a;
    put_float(game, out + 4u, b);
    put_float(game, out + 8u, a);
    put_float(game, out, c + c);
}

// func_08B4BA68(a0, a1): func_08B4B86C(a0, &tmp) fills three floats, copied to a1[0..2]. v0 = its v0.
GT_FUNCTION(0x08B4BA68u, func_08B4BA68, Void, (Game &game, u32 a0, u32 out, u32 a2)) {
    Frame frame(game, 0x20u);
    func_08B4B86C(game, a0, frame.at(0u), a2);
    const u32 y = word(game, frame.at(4u)), z = word(game, frame.at(8u)), x = word(game, frame.at(0u));
    put(game, out + 4u, y);
    put(game, out, x);
    put(game, out + 8u, z);
}

// Copies the four floats that 0x08B4B4A0 answers to a1.
GT_FUNCTION(0x08B4BAB0u, func_08B4BAB0, Void, (Game &game, u32 self, u32 out, u32 a2)) {
    Frame frame(game, 0x20u);
    func_08B4B4A0(game, self, frame.at(0x0u), a2);
    const u32 b = word(game, frame.at(0x4u));
    const u32 c = word(game, frame.at(0x8u));
    const u32 d = word(game, frame.at(0xCu));
    const u32 a = word(game, frame.at(0x0u));
    put(game, out + 0x4u, b);
    put(game, out + 0x0u, a);
    put(game, out + 0xCu, d);
    put(game, out + 0x8u, c);
}

// func_08B4BB00(out, axis, f12 = angle): func_08B498AC(&s, &c) with angle * 0.5 gives s and c (in a frame);
// out = (axis.x * s, axis.y * s, axis.z * s, c), stored in the original's order.
GT_FUNCTION(0x08B4BB00u, func_08B4BB00, Void, (Game &game, u32 out, u32 axis, float f0)) {
    float kept_f0 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f0 = 0.5f;
    const float next_f0 = hot::psp_mul(f0, 0.5f);
    Frame frame(game, 0x20u);
    func_08B498AC(game, frame.at(0u), frame.at(4u), next_f0);
    kept_f2 = float_at(game, frame.at(0u));
    kept_f3 = float_at(game, frame.at(4u));
    put_float(game, out, hot::psp_mul(float_at(game, axis), kept_f2));
    kept_f0 = hot::psp_mul(float_at(game, axis + 4u), kept_f2);
    put_float(game, out + 4u, kept_f0);
    kept_f1 = float_at(game, axis + 8u);
    put_float(game, out + 12u, kept_f3);
    kept_f1 = hot::psp_mul(kept_f1, kept_f2);
    put_float(game, out + 8u, kept_f1);
}

GT_FUNCTION(0x08B4BC24u, func_08B4BC24, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4BB74(game, local, a1);
    func_08B4B858(game, self, local);
}

GT_FUNCTION(0x08B4BC58u, func_08B4BC58, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4BB74(game, local, a1);
    func_08B4B864(game, self, local);
}

GT_FUNCTION(0x08B4BC8Cu, func_08B4BC8C, Void, (Game &game, u32 self, u32 a1, float f0)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08B4BB00(game, local, a1, f0);
    func_08B4B858(game, self, local);
}

// Rotates a quaternion about one axis by the given angle.
GT_FUNCTION(0x08B4BE38u, func_08B4BE38, Void, (Game &game, u32 quaternion, float f0)) {
    const float half = hot::psp_mul(f0, 0.5f);
    const Frame frame(game, 0x20u);
    func_08B498AC(game, frame.at(0x0u), frame.at(0x4u), half);
    const float s = float_at(game, frame.at(0x0u));
    const float c = float_at(game, frame.at(0x4u));
    const float x = float_at(game, quaternion + 0x0u);
    const float y = float_at(game, quaternion + 0x4u);
    const float z = float_at(game, quaternion + 0x8u);
    const float w = float_at(game, quaternion + 0xCu);
    const float new_z = hot::psp_mul(s, y) + hot::psp_mul(c, z);
    const float new_x = hot::psp_mul(w, s) + hot::psp_mul(x, c);
    const float new_w = hot::psp_mul(w, c) - hot::psp_mul(s, x);
    const float new_y = hot::psp_mul(c, y) - hot::psp_mul(s, z);
    put_float(game, quaternion + 0x8u, new_z);
    put_float(game, quaternion + 0xCu, new_w);
    put_float(game, quaternion + 0x0u, new_x);
    put_float(game, quaternion + 0x4u, new_y);
}

// Rotates a quaternion about one axis by the given angle.
GT_FUNCTION(0x08B4BF50u, func_08B4BF50, Void, (Game &game, u32 quaternion, float f0)) {
    const float half = hot::psp_mul(f0, 0.5f);
    const Frame frame(game, 0x20u);
    func_08B498AC(game, frame.at(0x0u), frame.at(0x4u), half);
    const float s = float_at(game, frame.at(0x0u));
    const float c = float_at(game, frame.at(0x4u));
    const float x = float_at(game, quaternion + 0x0u);
    const float y = float_at(game, quaternion + 0x4u);
    const float z = float_at(game, quaternion + 0x8u);
    const float w = float_at(game, quaternion + 0xCu);
    const float new_z = hot::psp_mul(c, z) - hot::psp_mul(s, x);
    const float new_x = hot::psp_mul(x, c) + hot::psp_mul(z, s);
    const float new_w = hot::psp_mul(c, w) - hot::psp_mul(s, y);
    const float new_y = hot::psp_mul(s, w) + hot::psp_mul(c, y);
    put_float(game, quaternion + 0x8u, new_z);
    put_float(game, quaternion + 0xCu, new_w);
    put_float(game, quaternion + 0x0u, new_x);
    put_float(game, quaternion + 0x4u, new_y);
}

} // namespace gt::game
