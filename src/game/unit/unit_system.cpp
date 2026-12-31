// UnitSystem: the engine side and the natives of MUnit, the display units (layout and evidence:
// include/gt/game/unit_system.hpp; names from GT's registration, config/symbol_addrs.txt).
//
// Engine functions take the address of the UnitSystem block (0x08D6950C) in a0. The `get_unit_of_*` ones
// answer the C string a unit prints as; the `get_*_for_display` ones scale a value the game keeps in its
// internal units (m/s, PS, kgfm, m) to the chosen unit; set_unit_system picks a whole set of units at once
// and set_unit_system_by_language picks the set for a language. Registered functions replace the recompiled
// originals; the ones commented out at the end were not compared in any fast or full run of the PR (the
// routes never print that unit), so the gate can't verify them.
//
// Modding: this is where a mod adds a unit (a new text and factor) or changes which units a language gets
// (the table behind set_unit_system_by_language). Keep the original behaviour for the differential gate and
// make such changes opt-in.
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/unit_system.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

using gt::guest::View;
using namespace gt::game::natives;

// UnitSystem: the engine side and the natives of MUnit, the display units (layout and evidence:
// include/gt/game/unit_system.hpp; names from GT's registration, config/symbol_addrs.txt).
//
// Engine functions take the address of the UnitSystem block (0x08D6950C) first. The `get_unit_of_*` ones
// answer the C string a unit prints as; the `get_*_for_display` ones scale a value the game keeps in its
// internal units (m/s, PS, kgfm, m) to the chosen unit; set_unit_system picks a whole set of units at once
// and set_unit_system_by_language picks the set for a language.
//
// Modding: this is where a mod adds a unit (a new text and factor) or changes which units a language gets
// (the table behind set_unit_system_by_language). Keep the original behaviour for the differential gate and
// make such changes opt-in.

constexpr u32 kLanguageToSystem = data_08C95494;       // 14 pairs (language, unit system), then (-1, 0)
constexpr u32 kLanguageNames = data_language_table;          // 14 pairs (name string, code), filled at startup
constexpr u32 kLanguageCount = 14u;

// The texts the units print as (.rodata).
constexpr u32 kTextPowerFallback = text_08CB5674;      // "PPP"
constexpr u32 kPowerTexts[7] = {
    text_08CB5678,  // "PS"
    text_08CB567C,  // "HP"
    text_08CB5680,  // "BHP"
    text_08CB5684,  // "ch"
    text_08CB568C,  // "kW"
    text_08CB5688,  // "CV"
    text_08CB5670,  // "PF"
};

// Conversion factors, as the PSP's float constants (the bits are what the originals load).
constexpr float kHorsepowerPerPs = float_of(0x3F7C76F3u);       // 0.98619 (HP, BHP)
constexpr float kKilowattPerPs = float_of(0x3F3C49BAu);         // 0.7355
constexpr float kFtLbPerKgfm = float_of(0x40E773EBu);           // 7.2329
constexpr float kNmPerKgfm = float_of(0x411CCCCDu);             // 9.8
constexpr float kFeetPerMetre = float_of(0x4051F8A1u);          // 3.2808

View<UnitSystem> global_units(Game &game) { return View<UnitSystem>(game.rt.memory(), kUnitSystemAddress); }

// Getter natives: *out = a new Adhoc integer.
void return_unit(Game &game, u32 out, u32 value) {
    GT_FRAME(0x20u);
    return_integer(game, out, frame.at(0u), value);
}

// The four setters: argv[0] null-checked, then the object's to-int. A synthetic case (circuit sweep, PR #356) whose object
// was garbage reached a callee that read the registers: it still gets the vtable in v1 and argc/argv after the object.
u32 set_argument(Game &game, u32 argc, u32 argv) {
    GT_FRAME(0x10u);
    const u32 object = word(game, argv);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 target = word(game, table + kToInt);
    high_word_before(game, table);
    return call_pointer(game, target, {object, argc, argv}).v0;
}

} // namespace

// MUnit::GetUnitOfPower (0x08A26498): the text of the power unit of `units`.
GT_FUNCTION(0x08B48C30u, UnitSystem_get_unit_of_power, Word, (Game &game, Ptr<Object_08B48C30> units)) {
    const u32 unit = View<UnitSystem>(game.rt.memory(), units).power();
    return unit < 7u ? kPowerTexts[unit] : kTextPowerFallback;
}

// MUnit::GetPowerForDisplay (0x08A25B9C): PS to HP/BHP (units 1, 2) or kW (unit 4); the others are metric
// horsepower and stay as they are.
GT_FUNCTION(0x08B48F04u, UnitSystem_get_power_for_display, Float, (Game &game, Ptr<Object_08B48C30> units, float power)) {
    const s32 unit = signed_of(View<UnitSystem>(game.rt.memory(), units).power());
    if (unit > 0 && unit < 3) return psp_mul(power, kHorsepowerPerPs);
    if (unit == 4) return psp_mul(power, kKilowattPerPs);
    return power;
}

// MUnit::GetTorqueForDisplay (0x08A25C7C) and GetTorqueForDisplayF (0x08A25D14): kgfm to ft-lb or Nm.
GT_FUNCTION(0x08B48F54u, UnitSystem_get_torque_for_display, Float, (Game &game, u32 units, float torque)) {
    const u32 unit = View<UnitSystem>(game.rt.memory(), units).torque();
    if (unit == 1u) return psp_mul(torque, kFtLbPerKgfm);
    if (unit == 2u) return psp_mul(torque, kNmPerKgfm);
    return torque;
}

// MUnit::GetCourseHeightString (0x08A26744): metres to feet when the velocity unit is mph.
GT_FUNCTION(0x08B491A8u, UnitSystem_get_course_height_for_display, Float, (Game &game, u32 units, float height)) {
    if (View<UnitSystem>(game.rt.memory(), units).velocity() == 1u) return psp_mul(height, kFeetPerMetre);
    return height;
}

// The set of units for a system number 0..13 (others behave as 0). The result is what each case of the original's
// jump table happens to leave in v0.
GT_FUNCTION(0x08B49238u, UnitSystem_set_unit_system, Word, (Game &game, u32 units_address, u32 system)) {
    // Per system: velocity, power, torque, rpm, unk_10, temperature, then the value left in v0.
    static constexpr u8 kRows[14][7] = {
        {0, 4, 2, 0, 0, 0, 4},  // 0, and everything >= 14
        {0, 0, 0, 0, 0, 1, 1},  // 1
        {1, 1, 1, 0, 1, 2, 2},  // 2
        {1, 2, 0, 0, 3, 1, 1},  // 3
        {0, 3, 2, 1, 3, 1, 3},  // 4
        {0, 0, 2, 3, 4, 1, 3},  // 5
        {0, 5, 2, 2, 3, 1, 3},  // 6
        {0, 5, 2, 0, 3, 1, 2},  // 7
        {0, 0, 0, 0, 0, 1, 1},  // 8
        {0, 0, 0, 0, 0, 1, 1},  // 9
        {0, 0, 0, 0, 0, 1, 1},  // 10
        {0, 5, 0, 0, 3, 1, 3},  // 11
        {0, 2, 2, 0, 4, 1, 2},  // 12
        {0, 0, 2, 0, 4, 1, 4},  // 13
    };
    const u8 *row = kRows[system < 14u ? system : 0u];
    View<UnitSystem> units(game.rt.memory(), units_address);
    units.velocity() = row[0];
    units.power() = row[1];
    units.torque() = row[2];
    units.rpm() = row[3];
    units.unk_10() = row[4];
    units.temperature() = row[5];
    return row[6];
}

// MUnit::SetUnitSystemByLanguage (0x08A25428): set_unit_system with the system the language maps to in the table at
// 0x08C95494, searched in a copy on the stack. A language not in it gets the answer of 0x08B48BE4 (system 1).
GT_FUNCTION(0x08B49414u, UnitSystem_set_unit_system_by_language, Void, (Game &game, u32 units, u32 language)) {
    GT_FRAME(0x90u);
    for (u32 offset = 0u; offset < 0x70u; offset += 0x10u) {
        const u32 first = word(game, kLanguageToSystem + offset);
        const u32 second = word(game, kLanguageToSystem + offset + 4u);
        const u32 third = word(game, kLanguageToSystem + offset + 8u);
        const u32 fourth = word(game, kLanguageToSystem + offset + 0xCu);
        put(game, frame.at(offset), first);
        put(game, frame.at(offset + 4u), second);
        put(game, frame.at(offset + 8u), third);
        put(game, frame.at(offset + 0xCu), fourth);
    }
    const u32 last_value = word(game, kLanguageToSystem + 0x74u);
    const u32 last_key = word(game, kLanguageToSystem + 0x70u);
    put(game, frame.at(0x74u), last_value);
    put(game, frame.at(0x70u), last_key);
    u32 system = func_08B48BE4(game);
    for (u32 i = 0u; i < kLanguageCount; ++i) {
        const u32 key = word(game, frame.at(8u * i));
        if (key == 0xFFFFFFFFu) break;
        if (key == language) {
            system = word(game, frame.at(8u * i + 4u));
            break;
        }
    }
    frame.close();
    UnitSystem_set_unit_system(game, units, system);
}

// The index of the language whose name is `name` (strcmp against the 14 names), or -1.
GT_FUNCTION(0x08B497A0u, UnitSystem_get_language_index, Word, (Game &game, Ptr<u8> name)) {
    GT_FRAME(0x20u);
    for (u32 i = 0u; i < kLanguageCount; ++i) {
        if (static_cast<u32>(gt_libc_strcmp(game, word(game, kLanguageNames + 8u * i), name)) == 0u) return i;
    }
    return 0xFFFFFFFFu;
}

// Native (context, argc, argv): with at least one argument, the velocity unit becomes argv[0]'s integer value.
GT_FUNCTION(0x08A252E8u, MUnit_SetUnitOfVelocity, Void, (Game &game, u32, u32 argc, u32 argv)) {
    if (signed_of(argc) > 0) global_units(game).velocity() = set_argument(game, argc, argv);
}

// Native (context, argc, argv): with at least one argument, the power unit becomes argv[0]'s integer value.
GT_FUNCTION(0x08A25338u, MUnit_SetUnitOfPower, Void, (Game &game, u32, u32 argc, u32 argv)) {
    if (signed_of(argc) > 0) global_units(game).power() = set_argument(game, argc, argv);
}

// Native (context, argc, argv): with at least one argument, the torque unit becomes argv[0]'s integer value.
GT_FUNCTION(0x08A25388u, MUnit_SetUnitOfTorque, Void, (Game &game, u32, u32 argc, u32 argv)) {
    if (signed_of(argc) > 0) global_units(game).torque() = set_argument(game, argc, argv);
}

// Native (context, argc, argv): with at least one argument, the temperature unit becomes argv[0]'s integer value.
GT_FUNCTION(0x08A253D8u, MUnit_SetUnitOfTemperature, Void, (Game &game, u32, u32 argc, u32 argv)) {
    if (signed_of(argc) > 0) global_units(game).temperature() = set_argument(game, argc, argv);
}

// Native: *out = the current velocity unit as a new Adhoc integer.
GT_FUNCTION(0x08A25B54u, MUnit_GetCurrentUnitOfVelocity, Void, (Game &game, u32 out)) {
    return_unit(game, out, global_units(game).velocity());
}

// Native: *out = the current power unit as a new Adhoc integer.
GT_FUNCTION(0x08A25C34u, MUnit_GetCurrentUnitOfPower, Void, (Game &game, u32 out)) {
    return_unit(game, out, global_units(game).power());
}

// Native: *out = the current torque unit as a new Adhoc integer.
GT_FUNCTION(0x08A25DA4u, MUnit_GetCurrentUnitOfTorque, Void, (Game &game, u32 out)) {
    return_unit(game, out, global_units(game).torque());
}

// Native: *out = the current temperature unit as a new Adhoc integer.
GT_FUNCTION(0x08A25DECu, MUnit_GetCurrentUnitOfTemperature, Void, (Game &game, u32 out)) {
    return_unit(game, out, global_units(game).temperature());
}

} // namespace gt::game
