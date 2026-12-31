// Adhoc natives that return text: spec-database labels, the system's nickname and language, unit
// keywords, money strings, Object.toString. Each builds a std::string (from a C string or a buffer the
// engine fills on the guest stack) and returns it as an Adhoc string (src/game/adhoc/value.cpp).
#include "gt/globals/08C88.hpp"
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A7.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared helpers and constants for the Adhoc text natives.

[[maybe_unused]] constexpr u32 kMemset = 0x08B36018u;
[[maybe_unused]] constexpr u32 kSnprintf = 0x08B3767Cu;
constexpr u32 kHolderReset = 0x08A5BAD8u;
constexpr u32 kHolderDestroy = 0x08A5B9ECu;

constexpr u32 kLabelBytes = 0x100u;
constexpr u32 kNullObjectCheck = 0x08A5BB7Cu;
constexpr u32 kStringFromCString = 0x08B85EB8u;
constexpr u32 kNoSuchCar = &g_08C8821C;         // "no such car" (MSpecDB)
constexpr u32 kNoSuchCarParameter = text_08C88F94; // "no such car" (MCarParameter's copy)
constexpr u32 kNoSuchCourse = text_08C88440;       // "no such course"
[[maybe_unused]] constexpr u32 kLabelOfCode = 0x0892FFE0u;      // (u64 code, char *buffer, size): car/course label
[[maybe_unused]] constexpr u32 kShortNameOfCode = 0x08930A9Cu;  // (u64 code, char *buffer, size): car short name
[[maybe_unused]] constexpr u32 kCarCode = 0x0883B848u;          // (argv) -> 64-bit car code
constexpr u32 kStringClass = 0x08A6BF34u;      // () -> Adhoc's string class
[[maybe_unused]] constexpr u32 kIsInstanceOf = 0x08A76F20u;     // (object *, class *) -> bool
[[maybe_unused]] constexpr u32 kSelfAsCarParameter = 0x088547C4u;
[[maybe_unused]] constexpr u32 kCarParameterCore = 0x08854678u;
[[maybe_unused]] constexpr u32 kCarParameterCarCode = 0x088A5EE0u;  // (engine object) -> 64-bit car code
[[maybe_unused]] constexpr u32 kTunerName = 0x0883B7F8u;        // (argc, argv) -> const char *
constexpr u32 kTunerFormat = text_08C9C49C;      // "tuner_%s"
constexpr u32 kTunerLabelFormat = text_08C9C478; // "%s"
[[maybe_unused]] constexpr u32 kLanguageName = 0x08B49634u;     // (language) -> const char *
constexpr u32 kCurrentLanguage = &g_language_setting;
[[maybe_unused]] constexpr u32 kSystemParamString = 0x08B2ED6Cu;  // thunk to sceUtilityGetSystemParamString(id, buf, size)
constexpr u32 kNicknameParam = 1u;
constexpr u32 kDefaultNickname = data_08C8E644;
[[maybe_unused]] constexpr u32 kVersionBranch = 0x08ABD9B8u;    // () -> const char *
[[maybe_unused]] constexpr u32 kProductNumberShort = 0x08ABDC6Cu;  // () -> const char *
constexpr u32 kLengthUnit = &g_unit_system;       // the chosen length unit (index)
constexpr u32 kPowerUnit = data_08D69510;        // the chosen power unit (index)
constexpr u32 kCourseLengthKeywords = data_08CDEBBC;  // const char *[unit]
constexpr u32 kCourseHeightKeywords = data_08CDEBB0;
constexpr u32 kPowerKeywords = data_08CDEBD8;
[[maybe_unused]] constexpr u32 kMoneyString = 0x08ABE53Cu;      // (u64 amount, char *buffer, size)
constexpr u32 kToLongSlot = 0x40u;            // u64 toLong(this)
constexpr u32 kToULongSlot = 0x50u;            // u64 toULong(this)

// The label buffer: the default text, then zeros to kLabelBytes (as the originals fill it).
void fill_label(Game &game, u32 buffer, u32 text, u32 text_bytes) {
    for (u32 i = 0u; i < text_bytes; ++i) put8(game, buffer + i, u8_at(game, text + i));
    gt_libc_memset(game, buffer + text_bytes, 0u, kLabelBytes - text_bytes);
}

GuestResult to_ulong(Game &game, u32 object) {
    high_word_before(game, word(game, object));
    return call_virtual(game, object, kToULongSlot, {object});
}

void return_c_string(Game &game, u32 result, u32 text, u32 string, u32 holder, u32 allocator) {
    call_address(game, kStringFromCString, {string, text, allocator});
    natives::return_string(game, result, holder, string);
    natives::release_string(game, word(game, string));
}

void return_keyword(Game &game, u32 result, u32 table, u32 unit) {
    GT_FRAME(0x20u);
    const u32 text = word(game, table + 4u * word(game, unit));
    return_c_string(game, result, text, frame.at(4u), frame.at(8u), frame.at(1u));
}

} // namespace

// MSpecDB.getCarLabel(code) -> label ("no such car" when unknown). Module function: (result, argc, argv).
GT_FUNCTION(0x0883BBD8u, MSpecDB_getCarLabel, Void, (Game &game, u32 result, u32 argc, Ptr<Object_0883BBD8_2> argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x130u);
    GT_LOCAL(u8, buffer, 0xCu);
    fill_label(game, address_of(buffer), kNoSuchCar, 12u);
    const Ptr<u32> object = argv->f0;
    if (object == 0u) call_address(game, kNullObjectCheck, {});
    const GuestResult code = to_ulong(game, object);
    copy_string_by_ids(game, code.v0, code.v1, &buffer, kLabelBytes);
    return_c_string(game, result, address_of(buffer), frame.at(4u), frame.at(8u), frame.at(1u));
}

// MSpecDB.getCourseLabel(course) -> label; a string argument is returned as it is.
GT_FUNCTION(0x0883E534u, MSpecDB_getCourseLabel, Void, (Game &game, u32 result, u32 argc, Ptr<Object_0883E534_2> argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x130u);
    const Ptr<u32> course = argv->course;
    if (course == 0u) call_address(game, kNullObjectCheck, {});
    const u32 string_class = call_address(game, kStringClass, {}).v0;
    if (gt_game_isInstanceOf(game, course, string_class) != 0u) {
        if (argv != result) call_address(game, kHolderReset, {result, argv->course});
        return;
    }
    GT_LOCAL(u8, buffer, 0xCu);
    fill_label(game, address_of(buffer), kNoSuchCourse, 15u);
    const Ptr<u32> target = argv->course;
    if (target == 0u) call_address(game, kNullObjectCheck, {});
    const GuestResult code = to_ulong(game, target);
    copy_string_by_ids(game, code.v0, code.v1, &buffer, kLabelBytes);
    return_c_string(game, result, address_of(buffer), frame.at(4u), frame.at(8u), frame.at(1u));
}

// MSpecDB.getCarShortName(car) -> short name.
GT_FUNCTION(0x0883C1C8u, MSpecDB_getCarShortName, Void, (Game &game, u32 result, u32 argc, Ptr<Object_0883C1C8_2> argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x130u);
    GT_LOCAL(u8, buffer, 0xCu);
    fill_label(game, address_of(buffer), kNoSuchCar, 12u);
    get_code_from_value(game, pointer_cast<Object_0883B848>(argv));
    const Ptr<u32> object = argv->f0;
    if (object == 0u) call_address(game, kNullObjectCheck, {});
    const GuestResult code = to_ulong(game, object);
    copy_car_short_name(game, code.v0, code.v1, &buffer, kLabelBytes);
    return_c_string(game, result, address_of(buffer), frame.at(4u), frame.at(8u), frame.at(1u));
}

// MCarParameter.getCarLabel() -> the label of the parameter's car.
GT_FUNCTION(0x088557B4u, MCarParameter_getCarLabel, Void, (Game &game, u32 result, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x130u);
    GT_LOCAL(u32, local_C, 0xCu);
    mCarParameter_holder_from(game, &local_C, source);
    const Ptr<Object_0881B068> holder = local_C;
    if (holder == 0u) call_address(game, kNullObjectCheck, {});
    const u32 core = func_08854678(game, holder);
    call_address(game, kHolderDestroy, {address_of(local_C)});
    GT_LOCAL(u8, buffer, 0x10u);
    fill_label(game, address_of(buffer), kNoSuchCarParameter, 12u);
    const u64 code = CarParameter_car_code(game, core);
    copy_string_by_ids(game, static_cast<u32>(code), static_cast<u32>(code >> 32), &buffer, kLabelBytes);
    return_c_string(game, result, address_of(buffer), frame.at(4u), frame.at(8u), frame.at(1u));
}

// MSpecDB.getTunerCode(tuner...) -> "tuner_<name>".
GT_FUNCTION(0x0883DE98u, MSpecDB_getTunerCode, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x130u);
    const u32 name = get_tuner_for_slot(game, argc, argv);
    gt_libc_snprintf(game, frame.at(0xCu), kLabelBytes, kTunerFormat, name);
    return_c_string(game, result, frame.at(0xCu), frame.at(4u), frame.at(8u), frame.at(1u));
}

// MSpecDB.getTunerLabel(tuner...) -> the tuner's name (formatted with "%s").
GT_FUNCTION(0x0883DF78u, MSpecDB_getTunerLabel, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x130u);
    const u32 name = get_tuner_for_slot(game, argc, argv);
    gt_libc_snprintf(game, frame.at(0xCu), kLabelBytes, kTunerLabelFormat, name);
    return_c_string(game, result, frame.at(0xCu), frame.at(4u), frame.at(8u), frame.at(1u));
}

// MLocale.getLanguage() -> the current language's name.
GT_FUNCTION(0x08A3D61Cu, MLocale_getLanguage, Void, (Game &game, u32 result)) {
    GT_FRAME(0x20u);
    const u32 name = get_language_code(game, word(game, kCurrentLanguage));
    return_c_string(game, result, name, frame.at(4u), frame.at(8u), frame.at(1u));
}

// MSystemUtility.getNickname() -> the system nickname, or a default when it can't be read.
GT_FUNCTION(0x08A2B928u, MSystemUtility_getNickname, Void, (Game &game, u32 result)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u8, buffer, 0x14u);
    gt_libc_memset(game, &buffer, 0u, 0x80u);
    const u32 status = func_08B2ED6C(game, kNicknameParam, address_of(buffer), 0x80u);
    if (status == 0u) {
        return_c_string(game, result, address_of(buffer), frame.at(4u), frame.at(8u), frame.at(2u));
        return;
    }
    return_c_string(game, result, kDefaultNickname, frame.at(0xCu), frame.at(0x10u), frame.at(3u));
}

// MProductInformation.GetVersionBranch().
GT_FUNCTION(0x08A2868Cu, MProductInformation_GetVersionBranch, Void, (Game &game, u32 result)) {
    GT_FRAME(0x20u);
    const u32 name = get_version_branch(game);
    return_c_string(game, result, name, frame.at(4u), frame.at(8u), frame.at(1u));
}

// MProductInformation.GetGameProductNumberShort().
GT_FUNCTION(0x08A28E18u, MProductInformation_GetGameProductNumberShort, Void, (Game &game, u32 result)) {
    GT_FRAME(0x20u);
    const u32 name = get_product_number_short(game);
    return_c_string(game, result, name, frame.at(4u), frame.at(8u), frame.at(1u));
}

// MUnit.GetUnitKeywordOfCourseLength(): the chosen length unit's keyword.
GT_FUNCTION(0x08A25EF0u, MUnit_GetUnitKeywordOfCourseLength, Void, (Game &game, u32 result)) {
    return_keyword(game, result, kCourseLengthKeywords, kLengthUnit);
}

// MUnit.GetUnitKeywordOfCourseHeight(): the chosen length unit's keyword.
GT_FUNCTION(0x08A25E34u, MUnit_GetUnitKeywordOfCourseHeight, Void, (Game &game, u32 result)) {
    return_keyword(game, result, kCourseHeightKeywords, kLengthUnit);
}

// MUnit.GetUnitKeywordOfPower(): the chosen power unit's keyword.
GT_FUNCTION(0x08A26068u, MUnit_GetUnitKeywordOfPower, Void, (Game &game, u32 result)) {
    return_keyword(game, result, kPowerKeywords, kPowerUnit);
}

// MMisc.GetMoneyString(amount) -> the amount formatted as money.
GT_FUNCTION(0x08A26C38u, MMisc_GetMoneyString, Void, (Game &game, u32 result, u32 argc, Ptr<Object_08A26C38_2> argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x70u);
    GT_LOCAL(u8, local_C, 0xCu);
    const Ptr<u32> amount = argv->amount;
    if (amount == 0u) call_address(game, kNullObjectCheck, {});
    high_word_before(game, *amount);
    const GuestResult value = call_virtual(game, amount, kToLongSlot, {amount});
    format_money_string(game, value.v0, value.v1, &local_C, 0x40u);
    return_c_string(game, result, address_of(local_C), frame.at(4u), frame.at(8u), frame.at(1u));
}

// Object.toString() -> self as a string.
GT_FUNCTION(0x08A7928Cu, Object_toString, Void, (Game &game, u32 result, Ptr<Object_08A7928C_1> self_slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<u32> self = self_slot->f0;
    if (self == 0u) call_address(game, kNullObjectCheck, {});
    high_word_before(game, *self);
    natives::to_string(game, self, address_of(local_4));
    natives::return_string(game, result, frame.at(8u), address_of(local_4));
    natives::release_string(game, local_4);
}

} // namespace gt::game
