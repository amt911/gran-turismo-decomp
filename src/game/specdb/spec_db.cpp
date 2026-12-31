// SpecDB: the engine and natives of MSpecDB's simple reads — a car's price, year and category, a course's
// condition and entry limit, table sizes, and the 64-bit code helpers (layout and evidence:
// include/gt/game/spec_db.hpp; names from GT's registration, config/symbol_addrs.txt).
//
// Engine functions are named after the MSpecDB native that calls them (`get_car_price` for the engine
// function of MSpecDB::getCarPrice); the natives themselves are `MSpecDB_<method>`. The functions with
// no script name keep func_XXXXXXXX. Registered functions replace the recompiled originals; the ones
// commented out at the end are never called by the pad routes, so the gate can't verify them.
//
// Modding: prices, years and course conditions come out of these readers; a mod that wants, say, every
// car cheaper or every course dry changes the reader (get_car_price, get_course_condition). Keep the
// original behaviour for the differential gate and make such changes opt-in.
#include "gt/globals/08C88.hpp"
#include "gt/globals/08C9C.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0884.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/spec_db.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

using ::gt::guest::View;
using namespace gt::game::natives;

// Strings of the natives below (addresses in the game's read-only data).
constexpr u32 kNoSuchCar = &g_08C8821C;       // "no such car" (12 bytes with its NUL)
constexpr u32 kNoSuchCarColor = text_08C9C434;  // "no such car ..." (colour-name fallback)
constexpr u32 kCatalogNone = table_car_spec_defaults;     // "---"
constexpr u32 kCatalogPlain = text_08C9C46C;    // "%d"
constexpr u32 kCatalogKg = text_08C9C47C;       // "%d kg"
constexpr u32 kCatalogMm = text_08C9C484;       // "%d mm"
constexpr u32 kCourseTable = 34u;             // CourseCode32ToCourseCode64 appends it
constexpr u32 kGenericCarTable = 38u;         // car codes of this table resolve through another code

// Copies `words` words from `from` to `to`: loads them all, then stores the last one first and the others in order.
void copy_record(Game &game, u32 from, u32 to, u32 words) {
    u32 values[8];
    for (u32 i = 0u; i != words; ++i) values[i] = word(game, from + 4u * i);
    put(game, to + 4u * (words - 1u), values[words - 1u]);
    for (u32 i = 0u; i + 1u < words; ++i) put(game, to + 4u * i, values[i]);
}

// MSpecDB.getCarCategory(car) / getCourseCondition(course) / isDirt(course) / getCarPrice(car): look the code up and
// return the integer (isDirt: whether the course condition is 2 or 3). Module functions:
// (result, argc, argv); nothing happens without an argument.
template <typename CodeOf, typename Lookup>
void spec_lookup(Game &game, u32 result, u32 argc, u32 argv, CodeOf code_of, Lookup lookup, bool dirt) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x20u);
    const u64 code = code_of(game, argv);
    const u32 value = lookup(game, static_cast<u32>(code), static_cast<u32>(code >> 32));
    if (dirt) return_bool(game, result, frame.at(0u), value - 2u < 2u ? 1u : 0u);
    else return_integer(game, result, frame.at(0u), value);
}

// The object that argument 1 names, as a whole number (a missing object is reported first).
u32 second_argument_int(Game &game, u32 argv) {
    const u32 object = word(game, argv + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    return to_int(game, object);
}

// MSpecDB.getCarCatalogMs/Length/Height/Width(car[, with_unit]) -> the catalogue sheet's text for one
// value of the car: "---" when it is 0, otherwise "%d" plus the unit unless toInt(argv[1]) is 0. Module
// functions: (result, argc, argv); nothing happens without an argument.
template <typename Read>
void car_catalog_text(Game &game, u32 result, u32 argc, u32 argv, Read read, u32 with_unit) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x230u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 text = frame.at(0xCu);
    GT_LOCAL(Object_0892C9F0, spec, 0x90u);
    func_0893600C(game, &spec);
    const u64 code = get_code_from_value(game, argv);
    dispatch_by_lookup_key(game, address_of(spec), 0u, static_cast<u32>(code), static_cast<u32>(code >> 32));
    const u32 value = static_cast<u32>(read(game, address_of(spec)));
    if (value == 0u) {
        put(game, text, word(game, kCatalogNone));
    } else {
        bool unit = true;
        if (argc != 1u) unit = second_argument_int(game, argv) != 0u;
        gt_libc_snprintf(game, text, 0x80u, unit ? with_unit : kCatalogPlain, value);
    }
    GT_LOCAL(u32, string, 4u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&string), text, frame.at(1u));
    return_string(game, result, address_of(local_8), address_of(string));
    release_string(game, string);
    func_08932448(game);
}

} // namespace

// CarCode32ToCarCode64: a car code is the id in table 0 (low word the id, high word the table).
GT_FUNCTION(0x089300C0u, SpecDB_car_code_32_to_64, DoubleWord, (Game &game, u32 id)) {
    return pair(id, 0u);
}

// The record of the car code (low, high) into `record`: 1 when found (a code of the generic table resolves through
// another code first), 0 otherwise. The record is filled by the table's database object.
GT_FUNCTION(0x08930B60u, load_car_record, Word, (Game &game, u32 low, u32 high, Ptr<Object_0880D054_2> record)) {
    GT_FRAME(0x30u);
    Ptr<Object_089364AC> registry = SpecDB_instance(game);
    if (func_0893656C(game, registry, 0u, low, high) == kGenericCarTable) {
        registry = SpecDB_instance(game);
        if (static_cast<u32>(load_record_by_key(game, registry, 0u, low, high, frame.at(0u))) == 0u) return 0u;
        low = word(game, frame.at(0u));
        high = word(game, frame.at(4u));
    }
    registry = SpecDB_instance(game);
    return static_cast<u32>(load_record_by_key(game, registry, 0u, low, high, record)) != 0u ? 1u : 0u;
}

// The record of the car code (low, high) copied to `out` (32 bytes) when found.
GT_FUNCTION(0x08930D20u, copy_car_record, Void, (Game &game, u32 low, u32 high, Ptr<u32> out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0880D054_2, local_0, 0u);
    if (load_car_record(game, low, high, &local_0) != 0u) copy_record(game, address_of(local_0), out, 8u);
}

// The record of the course code (low, high) copied to `out` (28 bytes) when found.
GT_FUNCTION(0x089305CCu, copy_course_record, Void, (Game &game, u32 low, u32 high, Ptr<u32> out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0880D054_2, local_0, 0u);
    const u32 id = func_08936578(game, SpecDB_instance(game), 0u, low, high);
    const Ptr<Object_089364AC> registry = SpecDB_instance(game);
    if (static_cast<u32>(load_resource_from_indexed_table(game, registry, id, kCourseTable, &local_0)) != 0u) copy_record(game, address_of(local_0), out, 7u);
}

// MSpecDB::getCarPrice's engine: the price field of the car's record.
GT_FUNCTION(0x08930E08u, SpecDB_get_car_price, Word, (Game &game, u32 low, u32 high)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    copy_car_record(game, low, high, &local_0);
    return View<CarSpecRecord>(game.rt.memory(), address_of(local_0)).price();
}

// MSpecDB::getCarCategory's engine: the category field of the car's record.
GT_FUNCTION(0x08930D98u, SpecDB_get_car_category, Word, (Game &game, u32 low, u32 high)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    copy_car_record(game, low, high, &local_0);
    return View<CarSpecRecord>(game.rt.memory(), address_of(local_0)).category();
}

// MSpecDB::getCourseMaxEntry's engine: the entry limit of the course's record.
GT_FUNCTION(0x0893067Cu, SpecDB_get_course_max_entry, Word, (Game &game, u32 low, u32 high)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    copy_course_record(game, low, high, &local_0);
    return View<CourseRecord>(game.rt.memory(), address_of(local_0)).max_entry();
}

// MSpecDB::getCourseCondition's engine: the condition of the course's record.
GT_FUNCTION(0x0893069Cu, SpecDB_get_course_condition, Word, (Game &game, u32 low, u32 high)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    copy_course_record(game, low, high, &local_0);
    return View<CourseRecord>(game.rt.memory(), address_of(local_0)).condition();
}

// getCarLabelCount: the entry count of table 0's database object, or -1 without it.
GT_FUNCTION(0x08931090u, SpecDB_get_car_label_count, Word, (Game &game)) {
    return get_table_entry_count(game, 0u);
}

// canRun(car code, course code) -> true, unless the car is flagged (its unk_16 test) and the course is dirt.
GT_FUNCTION(0x08840F04u, MSpecDB_canRun, Void, (Game &game, u32 result, u32 argc, Ptr<Object_08840F04_2> argv)) {
    if (signed_of(argc) < 2) return;
    GT_FRAME(0x20u);
    const u64 car = get_code_from_value(game, pointer_cast<Object_0883B848>(argv));
    u32 allowed = 1u;
    if (is_record_flag_set(game, text_08C9C4F8, 0u, static_cast<u32>(car), static_cast<u32>(car >> 32)) != 0u) {
        const u64 course = get_int64_value(game, address_of(argv->course));
        const u32 condition = SpecDB_get_course_condition(game, static_cast<u32>(course), static_cast<u32>(course >> 32));
        allowed = condition - 2u < 2u ? 0u : 1u;
    }
    return_bool(game, result, frame.at(0u), allowed);
}

// MSpecDB.getCarLabelCount() -> integer.
GT_FUNCTION(0x0883BD04u, MSpecDB_getCarLabelCount, Void, (Game &game, u32 result)) {
    GT_FRAME(0x20u);
    return_integer(game, result, frame.at(0u), SpecDB_get_car_label_count(game));
}

// MSpecDB.getCarCode(label) -> 64-bit car code (module function: result, argc, argv).
GT_FUNCTION(0x0883BF90u, MSpecDB_getCarCode, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u64 code = get_code_from_value(game, argv);
    return_long(game, result, address_of(local_0), static_cast<u32>(code), static_cast<u32>(code >> 32));
}

// MSpecDB.getCarCategory(car) -> integer.
GT_FUNCTION(0x0883D9E8u, MSpecDB_getCarCategory, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    spec_lookup(game, result, argc, argv, with_words<get_code_from_value>, SpecDB_get_car_category, false);
}

// MSpecDB.getCourseCondition(course) -> integer.
GT_FUNCTION(0x0883F948u, MSpecDB_getCourseCondition, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    spec_lookup(game, result, argc, argv, with_words<get_int64_value>, SpecDB_get_course_condition, false);
}

// MSpecDB.isDirt(course) -> whether the course condition is 2 or 3.
GT_FUNCTION(0x08840FA8u, MSpecDB_isDirt, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    spec_lookup(game, result, argc, argv, with_words<get_int64_value>, SpecDB_get_course_condition, true);
}

// MSpecDB.getCarPrice(car) -> price in credits.
GT_FUNCTION(0x0883D928u, MSpecDB_getCarPrice, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    spec_lookup(game, result, argc, argv, with_words<get_code_from_value>, SpecDB_get_car_price, false);
}

// MSpecDB.getCarVariation(car) -> the car's variation count, read from a spec record built on the
// stack (constructed, loaded for the car code, read, destroyed). Module function: (result, argc, argv).
GT_FUNCTION(0x0883C2FCu, MSpecDB_getCarVariation, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x1A0u);
    GT_LOCAL(Object_0892C9F0, spec, 8u);
    func_0893600C(game, &spec);
    const u64 code = get_code_from_value(game, argv);
    dispatch_by_lookup_key(game, address_of(spec), 0u, static_cast<u32>(code), static_cast<u32>(code >> 32));
    const u32 variation = func_0893273C(game, pointer_cast<Object_0893273C>(&spec));
    return_integer(game, result, frame.at(0u), variation);
    func_08932448(game);
}

// MSpecDB.getCarCatalogMs(car[, with_unit]) -> the car's mass as catalogue text.
GT_FUNCTION(0x0883CE74u, MSpecDB_getCarCatalogMs, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    car_catalog_text(game, result, argc, argv, with_words<get_keyed_record_halfword>, kCatalogKg);
}

// MSpecDB.getCarCatalogLength(car[, with_unit]) -> the car's length as catalogue text.
GT_FUNCTION(0x0883CFFCu, MSpecDB_getCarCatalogLength, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    car_catalog_text(game, result, argc, argv, with_words<get_record_fifth_halfword>, kCatalogMm);
}

// MSpecDB.getCarCatalogHeight(car[, with_unit]) -> the car's height as catalogue text.
GT_FUNCTION(0x0883D184u, MSpecDB_getCarCatalogHeight, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    car_catalog_text(game, result, argc, argv, with_words<get_record_sixth_halfword>, kCatalogMm);
}

// MSpecDB.getCarCatalogWidth(car[, with_unit]) -> the car's width as catalogue text.
GT_FUNCTION(0x0883D30Cu, MSpecDB_getCarCatalogWidth, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    car_catalog_text(game, result, argc, argv, with_words<get_other_record_fifth_halfword>, kCatalogMm);
}

// MSpecDB.getCarName(car) -> the car's name; "no such car" when the lookup leaves the buffer alone.
// Module function: (result, argc, argv); nothing happens without an argument.
GT_FUNCTION(0x0883C0BCu, MSpecDB_getCarName, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x130u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 name = frame.at(0xCu);  // char[0x100]
    const u32 third = word(game, kNoSuchCar + 8u);
    const u32 first = word(game, kNoSuchCar);
    const u32 second = word(game, kNoSuchCar + 4u);
    put(game, name, first);
    put(game, name + 4u, second);
    put(game, name + 8u, third);
    gt_libc_memset(game, name + 12u, 0u, 0x100u - 12u);
    const u64 code = get_code_from_value(game, argv);
    copy_car_name(game, static_cast<u32>(code), static_cast<u32>(code >> 32), name, 0x100u);
    GT_LOCAL(u32, string, 4u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&string), name, frame.at(1u));
    return_string(game, result, address_of(local_8), address_of(string));
    release_string(game, string);
}

// MSpecDB.getCarColorName(car, colour) -> the name of the car's colour `toInt(argv[1])`, or a
// "no such car" text when there is none. Module function: (result, argc, argv); needs 2 arguments.
GT_FUNCTION(0x0883C390u, MSpecDB_getCarColorName, Void, (Game &game, u32 result, u32 argc, u32 argv)) {
    if (signed_of(argc) < 2) return;
    GT_FRAME(0x1B0u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_0892C9F0, spec, 0x10u);
    func_0893600C(game, &spec);
    const u64 code = get_code_from_value(game, argv);
    dispatch_by_lookup_key(game, address_of(spec), 0u, static_cast<u32>(code), static_cast<u32>(code >> 32));
    const u32 colour = second_argument_int(game, argv);
    set_color_index(game, &spec, colour);
    const u32 colour_name = get_selected_color_name(game, pointer_cast<Object_08936238>(&spec));
    GT_LOCAL(u32, string, 4u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&string), colour_name != 0u ? colour_name : kNoSuchCarColor, frame.at(1u));
    return_string(game, result, address_of(local_8), address_of(string));
    release_string(game, string);
    func_08932448(game);
}

} // namespace gt::game
