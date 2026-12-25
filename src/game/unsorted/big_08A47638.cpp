// New batch 367 (main session): one function the recompiler emitted and no src/ file defines or registers.
// Written by hand from `tools/disasm` as structured C; a draft batch, not yet verified by the gate.
//
// 0x08A47638 (a0 = the Adhoc result holder, a1 = unused, a2 = the argument list; argv[0] is the value
// object): the Adhoc `TextConv` native, registered by 0x08A47388 under the name at 0x08CAEB9C. It turns a
// text such as "prefix<123.4ps>suffix" into the same text with each `<number unit>` tag converted to the
// unit the UnitSystem block at 0x08D6950C currently shows:
//
//   * the tag body is split into its number (digits, '.' and ',' as the decimal separator) and its unit
//     letters (everything else, ending at a space or the end of the tag); a leading '#' in the tag sets a
//     flag that wraps the converted value as "<number> <unit>(<converted>)" (the original's "show both"
//     form, kept in the 0x290 word);
//   * the unit letters pick the conversion: ps/PS, kgm/KGM, km/L, km/l, km/h, KM/H, kg/ps, KG/PS,
//     rpm/RPM, km/KM, m/M, cm/CM, mm/MM; any other text is copied through unchanged;
//   * the number is parsed with the Adhoc string's toFloat (vtable slot 0x54) and converted by the
//     UnitSystem helpers (0x08B48C30 get_unit_of_power, 0x08B48F04 get_power_for_display, 0x08B48CB8,
//     0x08B48F54, 0x08B48D68, 0x08B48FA0, 0x08B48BFC, 0x08B48EAC, 0x08B48CFC, 0x08B48E10, 0x08B48E44,
//     0x08B491A8, 0x08B49150), then formatted ("%d" after rounding through a double + 0.5, or "%.1f" /
//     "%.2f") and normalized for the language's decimal separator (0x08A473D0);
//   * the result accumulates in a std::string and is handed back as a new Adhoc string object through the
//     result holder (0x08A6D2D4, 0x08A5BAD8, 0x08A5B9EC).
//
// Every std::string is the libstdc++ copy-on-write one: size at chars-0xC, capacity at chars-8, the
// "shared" count at chars-4; reading a character through a non-const operator[] first unshares it
// (0x08B88FF8 when the count is >= 0), and appending grows it with 0x08B864EC. The frame holds the
// original's std::string slots (the harness ignores the dead stack, but the guest callees are handed
// those addresses). Returns the last call's v0, as the original's epilogue does (not compared: a native).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A47638 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The libstdc++ copy-on-write std::string helpers (all called with the string object's address).
constexpr u32 kEmptyStringRep = 0x08D74FD0u;      // the shared empty rep
constexpr u32 kEmptyStringChars = 0x08D74FDCu;    // its characters (rep + 0xC)
constexpr u32 kExchangeAndAdd = 0x08B60804u;      // __gnu_cxx::__exchange_and_add(int *, int)
constexpr u32 kStringRepDestroy = 0x08B8542Cu;    // _Rep::_M_destroy(rep *, const allocator &)
constexpr u32 kStringFromCString = 0x08B85EB8u;   // std::string(out, const char *, const allocator &)
constexpr u32 kStringAssign = 0x08B855E0u;        // std::string::operator=
constexpr u32 kStringAppend = 0x08B89054u;        // std::string::append(const string &)
constexpr u32 kStringConcat = 0x08B89124u;        // std::string operator+(out, lhs, rhs)
constexpr u32 kStringCopy = 0x08B88F44u;          // std::string(out, const string &)
constexpr u32 kStringSubstr = 0x08B8D96Cu;        // std::string::substr(out, const string *, pos, n)
constexpr u32 kStringGrow = 0x08B864ECu;          // std::string::_M_mutate / reserve
constexpr u32 kStringUnshare = 0x08B88FF8u;       // std::string::_M_leak
constexpr u32 kStringAppendText = 0x08BEED1Cu;    // std::string::append(const char *, size_t)
constexpr u32 kStrlen = 0x08B35F60u;
constexpr u32 kStrcmp = 0x08B35FD8u;
constexpr u32 kSnprintf = 0x08B3767Cu;
constexpr u32 kStringFind = 0x08C1C89Cu;          // std::string::find(char, pos)
constexpr u32 kThrowOutOfRange = 0x08B5AEDCu;     // std::__throw_out_of_range(what): does not return

// The Adhoc value helpers.
constexpr u32 kNewStringObject = 0x08A6D2D4u;     // (holder *, const std::string *)
constexpr u32 kHolderReset = 0x08A5BAD8u;
constexpr u32 kHolderDestroy = 0x08A5B9ECu;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kToStringSlot = 0x0Cu;              // std::string toString(this) (into *out)
constexpr u32 kToFloatSlot = 0x54u;               // float toFloat(this)
constexpr u32 kTypeName = 0x08CAEC58u;            // "HString"
constexpr u32 kObjectTypeName = 0x08CAEB8Cu;      // "HObject"

// The text and unit helpers.
constexpr u32 kNormalizeDecimal = 0x08A473D0u;    // (out, in): the language's decimal separator
constexpr u32 kUnitSettings = 0x08D6950Cu;        // the UnitSystem block
constexpr u32 kGetUnitOfPower = 0x08B48C30u;
constexpr u32 kPowerForDisplay = 0x08B48F04u;     // (settings, $f12)
constexpr u32 kGetUnitOfTorque = 0x08B48CB8u;
constexpr u32 kTorqueForDisplay = 0x08B48F54u;
constexpr u32 kGetUnitOfFuel = 0x08B48D68u;       // the fuel-consumption text
constexpr u32 kFuelForDisplay = 0x08B48FA0u;
constexpr u32 kGetUnitOfVelocity = 0x08B48BFCu;
constexpr u32 kVelocityForDisplay = 0x08B48EACu;
constexpr u32 kGetUnitOfRpm = 0x08B48CFCu;
constexpr u32 kGetUnitOfKm = 0x08B48E10u;         // the "km" distance text
constexpr u32 kGetUnitOfDistance = 0x08B48E44u;   // the "m"/"ft" distance text
constexpr u32 kCourseHeightForDisplay = 0x08B491A8u;
constexpr u32 kMetresForDisplay = 0x08B49150u;    // (settings, $f12): metres -> km or miles
constexpr u32 kFloatToDouble = 0x08B70F28u;       // __extendsfdf2 -> v0:v1
constexpr u32 kDoubleAdd = 0x08B71328u;           // double + double
constexpr u32 kDoubleToInt = 0x08B71DC8u;         // __fixdfsi

// The .rodata texts (tools.disasm resolves the lui/addiu pairs to these addresses).
constexpr u32 kTextSpace = 0x08CAEC4Cu;           // " "
constexpr u32 kTextPsLower = 0x08CAEC50u;         // "ps"
constexpr u32 kTextPs = 0x08CAEC54u;              // "PS"
constexpr u32 kTextPercentD = 0x08CAEC60u;        // "%d"
constexpr u32 kTextKgmUpper = 0x08CAEC64u;        // "KGM"
constexpr u32 kTextKgm = 0x08CAED2Cu;             // "kgm" (the tag's input unit)
constexpr u32 kTextKgfm = 0x08CAEC68u;            // "kgfm" (the display torque unit)
constexpr u32 kTextPercent1f = 0x08CAEC70u;       // "%.1f"
constexpr u32 kTextKmLUpper = 0x08CAEC78u;        // "km/l"
constexpr u32 kTextKmL = 0x08CAEC80u;             // "km/L"
constexpr u32 kTextKmhUpper = 0x08CAEC88u;        // "KM/H"
constexpr u32 kTextKmh = 0x08CAEC90u;             // "km/h"
constexpr u32 kTextKgPsUpper = 0x08CAEC98u;       // "KG/PS"
constexpr u32 kTextHp = 0x08CAECA0u;              // "HP"
constexpr u32 kTextPercent2f = 0x08CAECA4u;       // "%.2f"
constexpr u32 kTextHpPerKg = 0x08CAECACu;         // "HP/kg"
constexpr u32 kTextBhp = 0x08CAECB4u;             // "BHP"
constexpr u32 kTextBhpPerKg = 0x08CAECB8u;        // "BHP/kg"
constexpr u32 kTextCh = 0x08CAECC0u;              // "ch"
constexpr u32 kTextChPerKg = 0x08CAECC4u;         // "ch/kg"
constexpr u32 kTextCv = 0x08CAECCCu;              // "CV"
constexpr u32 kTextCvPerKg = 0x08CAECD0u;         // "CV/kg"
constexpr u32 kTextKw = 0x08CAECD8u;              // "kW"
constexpr u32 kTextKwPerKg = 0x08CAECDCu;         // "kW/kg"
constexpr u32 kTextPf = 0x08CAECE4u;              // "PF"
constexpr u32 kTextPfPerKg = 0x08CAECE8u;         // "PF/kg"
constexpr u32 kTextRpmUpper = 0x08CAECF0u;        // "RPM"
constexpr u32 kTextRpm = 0x08CAECF4u;             // "rpm"
constexpr u32 kTextKmUpper = 0x08CAECF8u;         // "KM"
constexpr u32 kTextKm = 0x08CAECFCu;              // "km"
constexpr u32 kTextMUpper = 0x08CAED00u;          // "M"
constexpr u32 kTextM = 0x08CAED04u;               // "m"
constexpr u32 kTextFt = 0x08CAED0Cu;              // "ft"
constexpr u32 kTextInches = 0x08CAED10u;          // "inches"
constexpr u32 kTextCm = 0x08CAED18u;              // "cm"
constexpr u32 kTextMmUpper = 0x08CAED1Cu;         // "MM"
constexpr u32 kTextMm = 0x08CAED20u;              // "mm"
constexpr u32 kTextOpen = 0x08CAED24u;            // "("
constexpr u32 kTextClose = 0x08CAED28u;           // ")"
constexpr u32 kTextKgPs = 0x08CAED30u;            // "kg/ps"
constexpr u32 kTextCmUpper = 0x08CAED08u;         // "CM"
constexpr u32 kTextSubstrWhat = 0x08CAEC34u;      // "basic_string::substr"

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
constexpr u32 kBufferSlot = 0x248u;     // the 0x40-byte snprintf buffer

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A call with a float argument ($f12) and a float result.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, float value, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

s32 signed_of(u32 value) { return static_cast<s32>(value); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The original gives every std::string constructor/destructor call site its own empty allocator object on
// the frame (a distinct byte past 0x00..0x82 per site); callees ignore it, but its address is an argument.
// Keyed by the string's frame slot, one entry per site.
struct SlotAllocator { u32 slot; u32 offset; };
constexpr SlotAllocator kReleaseAllocators[] = { {0x84u, 0x9u}, {0x88u, 0xAu}, {0x8Cu, 0xBu}, {0x90u, 0xCu}, {0x94u, 0xDu}, {0x98u, 0xEu}, {0x9Cu, 0xFu}, {0xA0u, 0x10u}, {0xA4u, 0x11u}, {0xA8u, 0x12u}, {0xACu, 0x13u}, {0xB0u, 0x14u}, {0xB4u, 0x15u}, {0xB8u, 0x16u}, {0xBCu, 0x17u}, {0xC0u, 0x18u}, {0xC8u, 0x19u}, {0xCCu, 0x1Au}, {0xD0u, 0x1Bu}, {0xD4u, 0x1Cu}, {0xD8u, 0x1Du}, {0xDCu, 0x1Eu}, {0xE4u, 0x1Fu}, {0xE8u, 0x20u}, {0xECu, 0x21u}, {0xF0u, 0x22u}, {0xF8u, 0x23u}, {0xFCu, 0x24u}, {0x100u, 0x25u}, {0x104u, 0x26u}, {0x108u, 0x27u}, {0x10Cu, 0x28u}, {0x110u, 0x29u}, {0x118u, 0x2Au}, {0x11Cu, 0x2Bu}, {0x120u, 0x2Cu}, {0x128u, 0x2Du}, {0x12Cu, 0x2Eu}, {0x130u, 0x2Fu}, {0x134u, 0x30u}, {0x138u, 0x31u}, {0x13Cu, 0x32u}, {0x140u, 0x33u}, {0x144u, 0x34u}, {0x14Cu, 0x35u}, {0x150u, 0x36u}, {0x154u, 0x37u}, {0x158u, 0x38u}, {0x160u, 0x39u}, {0x164u, 0x3Au}, {0x168u, 0x3Bu}, {0x16Cu, 0x3Cu}, {0x174u, 0x3Du}, {0x178u, 0x3Eu}, {0x17Cu, 0x3Fu}, {0x180u, 0x40u}, {0x188u, 0x41u}, {0x18Cu, 0x42u}, {0x190u, 0x43u}, {0x194u, 0x44u}, {0x19Cu, 0x45u}, {0x1A0u, 0x46u}, {0x1A4u, 0x47u}, {0x1A8u, 0x48u}, {0x1B0u, 0x49u}, {0x1B4u, 0x4Au}, {0x1B8u, 0x4Bu}, {0x1BCu, 0x4Cu}, {0x1C0u, 0x4Du}, {0x1C4u, 0x4Eu}, {0x1C8u, 0x4Fu}, {0x1D0u, 0x50u}, {0x1D4u, 0x51u}, {0x1D8u, 0x52u}, {0x1DCu, 0x53u}, {0x1E4u, 0x54u}, {0x1E8u, 0x55u}, {0x1ECu, 0x56u}, {0x1F0u, 0x57u}, {0x1F8u, 0x58u}, {0x1FCu, 0x59u}, {0x200u, 0x5Au}, {0x204u, 0x5Bu}, {0x208u, 0x5Cu}, {0x20Cu, 0x5Du}, {0x214u, 0x2u}, {0x21Cu, 0x6u}, {0x220u, 0x7Eu}, {0x224u, 0x7Fu}, {0x228u, 0x80u}, {0x22Cu, 0x0u}, {0x230u, 0x1u}, {0x234u, 0x3u}, {0x238u, 0x4u}, {0x23Cu, 0x5u}, {0x240u, 0x7u}, {0x244u, 0x8u} };
constexpr SlotAllocator kConstructAllocators[] = { {0xB4u, 0x5Fu}, {0xC0u, 0x60u}, {0xD0u, 0x61u}, {0xDCu, 0x62u}, {0xE4u, 0x63u}, {0xF0u, 0x64u}, {0x104u, 0x65u}, {0x110u, 0x66u}, {0x118u, 0x67u}, {0x120u, 0x68u}, {0x138u, 0x69u}, {0x144u, 0x6Au}, {0x14Cu, 0x6Bu}, {0x158u, 0x6Cu}, {0x160u, 0x6Du}, {0x16Cu, 0x6Eu}, {0x174u, 0x6Fu}, {0x180u, 0x70u}, {0x188u, 0x71u}, {0x194u, 0x72u}, {0x19Cu, 0x73u}, {0x1A8u, 0x74u}, {0x1BCu, 0x75u}, {0x1C8u, 0x76u}, {0x1D0u, 0x77u}, {0x1DCu, 0x78u}, {0x1E4u, 0x79u}, {0x1F0u, 0x7Au}, {0x204u, 0x7Bu}, {0x20Cu, 0x7Cu}, {0x214u, 0x81u}, {0x21Cu, 0x5Eu}, {0x234u, 0x82u}, {0x240u, 0x7Du} };
u32 allocator_for(const SlotAllocator *table, std::size_t count, GuestFrame &frame, u32 string) {
    const u32 slot = string - frame.at(0u);
    for (std::size_t i = 0u; i < count; ++i)
        if (table[i].slot == slot) return frame.at(table[i].offset);
    return frame.at(0x2D8u);
}
u32 release_allocator(GuestFrame &frame, u32 string) {
    return allocator_for(kReleaseAllocators, sizeof(kReleaseAllocators) / sizeof(kReleaseAllocators[0]), frame, string);
}
u32 construct_allocator(GuestFrame &frame, u32 string) {
    return allocator_for(kConstructAllocators, sizeof(kConstructAllocators) / sizeof(kConstructAllocators[0]), frame, string);
}

// std::string::_M_leak when the characters are still shared (count >= 0), as every non-const
// operator[] of the original does.
void unshare(Runtime &rt, AllegrexContext &ctx, u32 string) {
    const u32 data = word(rt, string);
    if (signed_of(word(rt, data - 4u)) >= 0) (void)call(rt, ctx, kStringUnshare, {string});
}

// ~std::string: drop the rep's count and destroy it with the last reference (the shared empty rep is
// never counted). v0 is the last call's, as the original leaves it.
u32 release(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 string) {
    const u32 chars = word(rt, string);
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyStringRep) return ctx.gpr[2];
    const s32 old = signed_of(call(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu}));
    if (old > 0) return ctx.gpr[2];
    return call(rt, ctx, kStringRepDestroy, {rep, release_allocator(frame, string)});
}

// std::string::push_back for one byte (the copy-on-write layout above): grow when the capacity is short
// or the characters are shared, then store the byte, the unshared count and the new length.
void push_char(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 string, u32 value) {
    u32 data = word(rt, string);
    const u32 size = word(rt, data - 0xCu);
    const u32 grown = size + 1u;
    if (word(rt, data - 8u) < grown || signed_of(word(rt, data - 4u)) > 0) {
        (void)call(rt, ctx, kStringGrow, {string, grown});
        data = word(rt, string);
    }
    // The byte goes at the length the (possibly regrown) string reports now; the unshared count, the new length
    // and the terminator go through a fresh read of the string's pointer (0x08A47AD8 reloads it).
    rt.memory().store8(data + word(rt, data - 0xCu), static_cast<std::uint8_t>(value));
    const u32 final_data = word(rt, string);
    put(rt, final_data - 4u, 0u);
    put(rt, final_data - 0xCu, grown);
    rt.memory().store8(final_data + grown, 0u);
}

void make_c_string(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 out, u32 text) {
    (void)call(rt, ctx, kStringFromCString, {out, text, construct_allocator(frame, out)});
}
void make_copy(Runtime &rt, AllegrexContext &ctx, u32 out, u32 source) {
    (void)call(rt, ctx, kStringCopy, {out, source});
}
void concat(Runtime &rt, AllegrexContext &ctx, u32 out, u32 left, u32 right) {
    (void)call(rt, ctx, kStringConcat, {out, left, right});
}
void append_string(Runtime &rt, AllegrexContext &ctx, u32 out, u32 source) {
    (void)call(rt, ctx, kStringAppend, {out, source});
}
void assign_string(Runtime &rt, AllegrexContext &ctx, u32 out, u32 source) {
    (void)call(rt, ctx, kStringAssign, {out, source});
}
void append_text(Runtime &rt, AllegrexContext &ctx, u32 out, u32 text, u32 count) {
    (void)call(rt, ctx, kStringAppendText, {out, text, count});
}
void append_c_string(Runtime &rt, AllegrexContext &ctx, u32 out, u32 text) {
    append_text(rt, ctx, out, text, call(rt, ctx, kStrlen, {text}));
}
void substr(Runtime &rt, AllegrexContext &ctx, u32 out, u32 source, u32 position, u32 count) {
    (void)call(rt, ctx, kStringSubstr, {out, source, position, count});
}
void normalize_decimal(Runtime &rt, AllegrexContext &ctx, u32 out, u32 source) {
    (void)call(rt, ctx, kNormalizeDecimal, {out, source});
}

bool same_text(Runtime &rt, AllegrexContext &ctx, u32 text, u32 literal) {
    return call(rt, ctx, kStrcmp, {text, literal}) == 0u;
}

// A std::string's char through its non-const operator[]: unshare first, then read.
s32 string_char(Runtime &rt, AllegrexContext &ctx, u32 string, u32 index) {
    unshare(rt, ctx, string);
    return signed_byte(rt, word(rt, string) + index);
}

// *text = std::string(number's characters); *holder = a new Adhoc string; its toFloat is returned. The
// holder and *text are left for the caller to destroy/release at the original's points.
float number_to_float(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 number, u32 text, u32 holder) {
    make_c_string(rt, ctx, frame, text, word(rt, number));
    (void)call(rt, ctx, kNewStringObject, {holder, text});
    const u32 object = word(rt, holder);
    if (object == 0u) (void)call(rt, ctx, kNullCheck, {kTypeName});
    const u32 method = word(rt, word(rt, object) + kToFloatSlot);
    (void)call_indirect(rt, ctx, method, {object});
    return ctx.fpr[0];
}

// (double)value + 0.5 -> int: the rounding the "%d" handlers use (trunc after the add).
u32 rounded_int(Runtime &rt, AllegrexContext &ctx, float value) {
    GuestResult result = call_guest(rt, ctx, kFloatToDouble, {}, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    const u32 low = result.v0;
    const u32 high = result.v1;
    result = call_guest(rt, ctx, kDoubleAdd, {low, high, 0u, kDoubleHalfHigh}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return call(rt, ctx, kDoubleToInt, {result.v0, result.v1});
}

// A "%.1f"/"%.2f" of a float: the double goes in $t0:$t1 (EABI aligns the 64-bit vararg past a3).
void snprintf_double(Runtime &rt, AllegrexContext &ctx, u32 buffer, u32 size, u32 format, float value) {
    GuestResult result = call_guest(rt, ctx, kFloatToDouble, {}, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    (void)call(rt, ctx, kSnprintf, {buffer, size, format, 0u, result.v0, result.v1});
}

// 0x08A49F28: append the converted tag to the result and release the per-tag strings.
void append_converted(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    const u32 temporary = frame.at(0x21Cu);
    make_c_string(rt, ctx, frame, temporary, word(rt, frame.at(kConvertedSlot)));
    (void)release(rt, ctx, frame, frame.at(kConvertedSlot));
    (void)release(rt, ctx, frame, frame.at(kSpaceSlot));
    append_string(rt, ctx, frame.at(kOutputSlot), temporary);
    (void)release(rt, ctx, frame, temporary);
    (void)release(rt, ctx, frame, frame.at(kUnitSlot));
    (void)release(rt, ctx, frame, frame.at(kNumberSlot));
    (void)release(rt, ctx, frame, frame.at(kTagSlot));
}

// 0x08A49D5C: with the '#' flag, wrap the converted value as "<number> <unit>(<converted>)" first.
void finish_conversion(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 marker) {
    if (marker != 0u) {
        const u32 number = frame.at(0x84u), with_space = frame.at(0x88u), with_unit = frame.at(0x8Cu);
        const u32 opened = frame.at(0x90u), with_value = frame.at(0x94u), closed = frame.at(0x98u);
        normalize_decimal(rt, ctx, number, frame.at(kNumberSlot));
        concat(rt, ctx, with_space, number, frame.at(kSpaceSlot));
        concat(rt, ctx, with_unit, with_space, frame.at(kUnitSlot));
        make_copy(rt, ctx, opened, with_unit);
        append_text(rt, ctx, opened, kTextOpen, 1u);
        concat(rt, ctx, with_value, opened, frame.at(kConvertedSlot));
        make_copy(rt, ctx, closed, with_value);
        append_text(rt, ctx, closed, kTextClose, 1u);
        assign_string(rt, ctx, frame.at(kConvertedSlot), closed);
        (void)release(rt, ctx, frame, closed);
        (void)release(rt, ctx, frame, with_value);
        (void)release(rt, ctx, frame, opened);
        (void)release(rt, ctx, frame, with_unit);
        (void)release(rt, ctx, frame, with_space);
        (void)release(rt, ctx, frame, number);
    }
    append_converted(rt, ctx, frame);
}

// --- the unit handlers -----------------------------------------------------------------------------

// ps / PS (0x08A47B58): the power in the display unit, rounded to whole numbers, with its text.
void convert_ps(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    ctx.gpr[5] = 0x08CB0000u;  // the `lui a1, 0x4B` in the delay slot of the previous strcmp branch
    const bool unit_matches = same_text(rt, ctx, call(rt, ctx, kGetUnitOfPower, {kUnitSettings}), kTextPs);
    u32 marker = word(rt, frame.at(kMarkerSlot));  // lw s3 after the strcmp, then movz on its result
    if (unit_matches) marker = 0u;
    const u32 text = frame.at(0x20Cu), holder = frame.at(0x210u);
    const float raw = number_to_float(rt, ctx, frame, frame.at(kNumberSlot), text, holder);
    const float value = call_float(rt, ctx, kPowerForDisplay, raw, {kUnitSettings});
    const u32 number = rounded_int(rt, ctx, value);
    (void)call(rt, ctx, kHolderDestroy, {holder});
    (void)release(rt, ctx, frame, text);
    (void)call(rt, ctx, kSnprintf, {frame.at(kBufferSlot), 0x40u, kTextPercentD, number});
    make_c_string(rt, ctx, frame, frame.at(0x204u), frame.at(kBufferSlot));
    concat(rt, ctx, frame.at(0x208u), frame.at(0x204u), frame.at(kSpaceSlot));
    assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0x208u));
    (void)release(rt, ctx, frame, frame.at(0x208u));
    (void)release(rt, ctx, frame, frame.at(0x204u));
    append_c_string(rt, ctx, frame.at(kConvertedSlot), call(rt, ctx, kGetUnitOfPower, {kUnitSettings}));
    finish_conversion(rt, ctx, frame, marker);
}

// kgm / KGM (0x08A47D20): torque, "%.1f", or the number itself when the display already shows kgfm.
void convert_torque(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    const u32 unit_text = call(rt, ctx, kGetUnitOfTorque, {kUnitSettings});
    if (same_text(rt, ctx, unit_text, kTextKgfm)) {
        normalize_decimal(rt, ctx, frame.at(0x1F8u), frame.at(kNumberSlot));
        concat(rt, ctx, frame.at(0x1FCu), frame.at(0x1F8u), frame.at(kSpaceSlot));
        const u32 shown = call(rt, ctx, kGetUnitOfTorque, {kUnitSettings});
        make_copy(rt, ctx, frame.at(0x200u), frame.at(0x1FCu));  // 08A47D78: a1 = s2 (the number + space), not the unit text
        append_c_string(rt, ctx, frame.at(0x200u), shown);
        assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0x200u));
        (void)release(rt, ctx, frame, frame.at(0x200u));
        (void)release(rt, ctx, frame, frame.at(0x1FCu));
        (void)release(rt, ctx, frame, frame.at(0x1F8u));
        append_converted(rt, ctx, frame);
        return;
    }
    const u32 text = frame.at(0x1F0u), holder = frame.at(0x1F4u);
    const float raw = number_to_float(rt, ctx, frame, frame.at(kNumberSlot), text, holder);
    const float value = call_float(rt, ctx, kTorqueForDisplay, raw, {kUnitSettings});
    (void)call(rt, ctx, kHolderDestroy, {holder});
    (void)release(rt, ctx, frame, text);
    snprintf_double(rt, ctx, frame.at(kBufferSlot), 0x40u, kTextPercent1f, value);
    make_c_string(rt, ctx, frame, frame.at(0x1E4u), frame.at(kBufferSlot));
    normalize_decimal(rt, ctx, frame.at(0x1E8u), frame.at(0x1E4u));
    concat(rt, ctx, frame.at(0x1ECu), frame.at(0x1E8u), frame.at(kSpaceSlot));
    assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0x1ECu));
    (void)release(rt, ctx, frame, frame.at(0x1ECu));
    (void)release(rt, ctx, frame, frame.at(0x1E8u));
    (void)release(rt, ctx, frame, frame.at(0x1E4u));
    append_c_string(rt, ctx, frame.at(kConvertedSlot), call(rt, ctx, kGetUnitOfTorque, {kUnitSettings}));
    finish_conversion(rt, ctx, frame, word(rt, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// km/L and km/l (0x08A47FFC): fuel consumption, "%.1f".
void convert_fuel(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    const bool unit_matches = same_text(rt, ctx, call(rt, ctx, kGetUnitOfFuel, {kUnitSettings}), kTextKmL);
    u32 marker = word(rt, frame.at(kMarkerSlot));  // lw s3 after the strcmp, then movz on its result
    if (unit_matches) marker = 0u;
    const u32 text = frame.at(0x1DCu), holder = frame.at(0x1E0u);
    const float raw = number_to_float(rt, ctx, frame, frame.at(kNumberSlot), text, holder);
    const float value = call_float(rt, ctx, kFuelForDisplay, raw, {kUnitSettings});
    (void)call(rt, ctx, kHolderDestroy, {holder});
    (void)release(rt, ctx, frame, text);
    snprintf_double(rt, ctx, frame.at(kBufferSlot), 0x40u, kTextPercent1f, value);
    make_c_string(rt, ctx, frame, frame.at(0x1D0u), frame.at(kBufferSlot));
    normalize_decimal(rt, ctx, frame.at(0x1D4u), frame.at(0x1D0u));
    concat(rt, ctx, frame.at(0x1D8u), frame.at(0x1D4u), frame.at(kSpaceSlot));
    assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0x1D8u));
    (void)release(rt, ctx, frame, frame.at(0x1D8u));
    (void)release(rt, ctx, frame, frame.at(0x1D4u));
    (void)release(rt, ctx, frame, frame.at(0x1D0u));
    append_c_string(rt, ctx, frame.at(kConvertedSlot), call(rt, ctx, kGetUnitOfFuel, {kUnitSettings}));
    finish_conversion(rt, ctx, frame, marker);
}

// km/h and KM/H (0x08A481E4): the tag is km/h, converted through m/s, rounded to whole numbers.
void convert_speed(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    const bool unit_matches = same_text(rt, ctx, call(rt, ctx, kGetUnitOfVelocity, {kUnitSettings}), kTextKmh);
    u32 marker = word(rt, frame.at(kMarkerSlot));  // lw s3 after the strcmp, then movz on its result
    if (unit_matches) marker = 0u;
    const u32 text = frame.at(0x1C8u), holder = frame.at(0x1CCu);
    const float raw = number_to_float(rt, ctx, frame, frame.at(kNumberSlot), text, holder);
    const float metres_per_second = psp_mul(raw, kThousand) / kSecondsPerHour;
    const float value = call_float(rt, ctx, kVelocityForDisplay, metres_per_second, {kUnitSettings});
    const u32 number = rounded_int(rt, ctx, value);
    (void)call(rt, ctx, kHolderDestroy, {holder});
    (void)release(rt, ctx, frame, text);
    (void)call(rt, ctx, kSnprintf, {frame.at(kBufferSlot), 0x40u, kTextPercentD, number});
    make_c_string(rt, ctx, frame, frame.at(0x1BCu), frame.at(kBufferSlot));
    normalize_decimal(rt, ctx, frame.at(0x1C0u), frame.at(0x1BCu));
    concat(rt, ctx, frame.at(0x1C4u), frame.at(0x1C0u), frame.at(kSpaceSlot));
    assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0x1C4u));
    (void)release(rt, ctx, frame, frame.at(0x1C4u));
    (void)release(rt, ctx, frame, frame.at(0x1C0u));
    (void)release(rt, ctx, frame, frame.at(0x1BCu));
    append_c_string(rt, ctx, frame.at(kConvertedSlot), call(rt, ctx, kGetUnitOfVelocity, {kUnitSettings}));
    finish_conversion(rt, ctx, frame, marker);
}

// One of the power-to-weight conversions (0x08A486C8..): 1 / (value * factor) or 1 / value, "%.2f".
void convert_per_kilogram(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, bool scale, float factor,
                          u32 suffix, u32 suffix_length, u32 text_slot, u32 holder_slot, u32 characters_slot,
                          u32 normalized_slot, u32 plus_slot) {
    const u32 text = frame.at(text_slot), holder = frame.at(holder_slot);
    const float raw = number_to_float(rt, ctx, frame, frame.at(kNumberSlot), text, holder);
    const float scaled = scale ? psp_mul(raw, factor) : raw;
    const float value = 1.0f / scaled;  // the original's div.s of 1.0 by the scaled value
    (void)call(rt, ctx, kHolderDestroy, {holder});
    (void)release(rt, ctx, frame, text);
    snprintf_double(rt, ctx, frame.at(kBufferSlot), 0x40u, kTextPercent2f, value);
    make_c_string(rt, ctx, frame, frame.at(characters_slot), frame.at(kBufferSlot));
    normalize_decimal(rt, ctx, frame.at(normalized_slot), frame.at(characters_slot));
    concat(rt, ctx, frame.at(plus_slot), frame.at(normalized_slot), frame.at(kSpaceSlot));
    assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(plus_slot));
    (void)release(rt, ctx, frame, frame.at(plus_slot));
    (void)release(rt, ctx, frame, frame.at(normalized_slot));
    (void)release(rt, ctx, frame, frame.at(characters_slot));
    append_text(rt, ctx, frame.at(kConvertedSlot), suffix, suffix_length);
}

// kg/ps and KG/PS (0x08A483FC): a power-to-weight ratio; the conversion depends on the display power
// unit (PS, HP, BHP, ch, CV, kW, PF), and an unknown one copies the tag through.
void convert_power_weight(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    const u32 power = call(rt, ctx, kGetUnitOfPower, {kUnitSettings});
    if (same_text(rt, ctx, power, kTextPs)) {
        normalize_decimal(rt, ctx, frame.at(0x1B0u), frame.at(kNumberSlot));
        concat(rt, ctx, frame.at(0x1B4u), frame.at(0x1B0u), frame.at(kSpaceSlot));
        concat(rt, ctx, frame.at(0x1B8u), frame.at(0x1B4u), frame.at(kUnitSlot));
        assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0x1B8u));
        (void)release(rt, ctx, frame, frame.at(0x1B8u));
        (void)release(rt, ctx, frame, frame.at(0x1B4u));
        (void)release(rt, ctx, frame, frame.at(0x1B0u));
        append_converted(rt, ctx, frame);
        return;
    }
    const u32 next = call(rt, ctx, kGetUnitOfPower, {kUnitSettings});
    if (same_text(rt, ctx, next, kTextHp)) {
        convert_per_kilogram(rt, ctx, frame, true, kHorsepowerPerPs, kTextHpPerKg, 5u, 0x1A8u, 0x1ACu, 0x19Cu,
                             0x1A0u, 0x1A4u);
    } else if (same_text(rt, ctx, call(rt, ctx, kGetUnitOfPower, {kUnitSettings}), kTextBhp)) {
        convert_per_kilogram(rt, ctx, frame, true, kHorsepowerPerPs, kTextBhpPerKg, 6u, 0x194u, 0x198u, 0x188u,
                             0x18Cu, 0x190u);
    } else if (same_text(rt, ctx, call(rt, ctx, kGetUnitOfPower, {kUnitSettings}), kTextCh)) {
        convert_per_kilogram(rt, ctx, frame, false, 1.0f, kTextChPerKg, 5u, 0x180u, 0x184u, 0x174u, 0x178u,
                             0x17Cu);
    } else if (same_text(rt, ctx, call(rt, ctx, kGetUnitOfPower, {kUnitSettings}), kTextCv)) {
        convert_per_kilogram(rt, ctx, frame, true, kHorsepowerPerPs, kTextCvPerKg, 5u, 0x16Cu, 0x170u, 0x160u,
                             0x164u, 0x168u);
    } else if (same_text(rt, ctx, call(rt, ctx, kGetUnitOfPower, {kUnitSettings}), kTextKw)) {
        convert_per_kilogram(rt, ctx, frame, true, kKilowattPerPs, kTextKwPerKg, 5u, 0x158u, 0x15Cu, 0x14Cu,
                             0x150u, 0x154u);
    } else if (same_text(rt, ctx, call(rt, ctx, kGetUnitOfPower, {kUnitSettings}), kTextPf)) {
        convert_per_kilogram(rt, ctx, frame, false, 1.0f, kTextPfPerKg, 5u, 0x144u, 0x148u, 0x138u, 0x13Cu,
                             0x140u);
    } else {
        concat(rt, ctx, frame.at(0xA0u), frame.at(kNumberSlot), frame.at(kSpaceSlot));
        concat(rt, ctx, frame.at(0xA4u), frame.at(0xA0u), frame.at(kUnitSlot));
        assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0xA4u));
        (void)release(rt, ctx, frame, frame.at(0xA4u));
        (void)release(rt, ctx, frame, frame.at(0xA0u));
        finish_conversion(rt, ctx, frame, word(rt, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
        return;
    }
    finish_conversion(rt, ctx, frame, word(rt, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// rpm and RPM (0x08A49080): the number itself when the display shows rpm, otherwise rounded whole.
void convert_rpm(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    if (same_text(rt, ctx, call(rt, ctx, kGetUnitOfRpm, {kUnitSettings}), kTextRpm)) {
        concat(rt, ctx, frame.at(0x128u), frame.at(kNumberSlot), frame.at(kSpaceSlot));
        const u32 shown = call(rt, ctx, kGetUnitOfRpm, {kUnitSettings});
        make_copy(rt, ctx, frame.at(0x12Cu), frame.at(0x128u));  // a1 = the concat result, as at 08A47D78
        append_c_string(rt, ctx, frame.at(0x12Cu), shown);
        assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0x12Cu));
        (void)release(rt, ctx, frame, frame.at(0x12Cu));
        (void)release(rt, ctx, frame, frame.at(0x128u));
        append_converted(rt, ctx, frame);
        return;
    }
    const u32 text = frame.at(0x120u), holder = frame.at(0x124u);
    const float raw = number_to_float(rt, ctx, frame, frame.at(kNumberSlot), text, holder);
    const u32 number = rounded_int(rt, ctx, raw);
    (void)call(rt, ctx, kSnprintf, {frame.at(kBufferSlot), 0x40u, kTextPercentD, number});
    (void)call(rt, ctx, kHolderDestroy, {holder});
    (void)release(rt, ctx, frame, text);
    make_c_string(rt, ctx, frame, frame.at(0x118u), frame.at(kBufferSlot));
    concat(rt, ctx, frame.at(0x11Cu), frame.at(0x118u), frame.at(kSpaceSlot));
    assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0x11Cu));
    (void)release(rt, ctx, frame, frame.at(0x11Cu));
    (void)release(rt, ctx, frame, frame.at(0x118u));
    append_c_string(rt, ctx, frame.at(kConvertedSlot), call(rt, ctx, kGetUnitOfRpm, {kUnitSettings}));
    finish_conversion(rt, ctx, frame, word(rt, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// km and KM (0x08A492EC): kilometres through metres, then "%.1f" of the display length.
void convert_kilometre(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    const bool unit_matches = same_text(rt, ctx, call(rt, ctx, kGetUnitOfKm, {kUnitSettings}), kTextKm);
    u32 marker = word(rt, frame.at(kMarkerSlot));  // lw s3 after the strcmp, then movz on its result
    if (unit_matches) marker = 0u;
    const u32 text = frame.at(0x110u), holder = frame.at(0x114u);
    const float raw = number_to_float(rt, ctx, frame, frame.at(kNumberSlot), text, holder);
    const float metres = psp_mul(raw, kThousand);
    const float value = call_float(rt, ctx, kMetresForDisplay, metres, {kUnitSettings});
    (void)call(rt, ctx, kHolderDestroy, {holder});
    (void)release(rt, ctx, frame, text);
    snprintf_double(rt, ctx, frame.at(kBufferSlot), 0x40u, kTextPercent1f, value);
    make_c_string(rt, ctx, frame, frame.at(0x104u), frame.at(kBufferSlot));
    normalize_decimal(rt, ctx, frame.at(0x108u), frame.at(0x104u));
    concat(rt, ctx, frame.at(0x10Cu), frame.at(0x108u), frame.at(kSpaceSlot));
    assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0x10Cu));
    (void)release(rt, ctx, frame, frame.at(0x10Cu));
    (void)release(rt, ctx, frame, frame.at(0x108u));
    (void)release(rt, ctx, frame, frame.at(0x104u));
    append_c_string(rt, ctx, frame.at(kConvertedSlot), call(rt, ctx, kGetUnitOfKm, {kUnitSettings}));
    finish_conversion(rt, ctx, frame, marker);
}

// m and M (0x08A494DC): metres, "%.1f" when the display distance is feet.
void convert_metre(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    if (same_text(rt, ctx, call(rt, ctx, kGetUnitOfDistance, {kUnitSettings}), kTextM)) {
        normalize_decimal(rt, ctx, frame.at(0xF8u), frame.at(kNumberSlot));
        concat(rt, ctx, frame.at(0xFCu), frame.at(0xF8u), frame.at(kSpaceSlot));
        const u32 shown = call(rt, ctx, kGetUnitOfDistance, {kUnitSettings});
        make_copy(rt, ctx, frame.at(0x100u), frame.at(0xFCu));
        append_c_string(rt, ctx, frame.at(0x100u), shown);
        assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0x100u));
        (void)release(rt, ctx, frame, frame.at(0x100u));
        (void)release(rt, ctx, frame, frame.at(0xFCu));
        (void)release(rt, ctx, frame, frame.at(0xF8u));
        append_converted(rt, ctx, frame);
        return;
    }
    const u32 text = frame.at(0xF0u), holder = frame.at(0xF4u);
    const float raw = number_to_float(rt, ctx, frame, frame.at(kNumberSlot), text, holder);
    const float value = call_float(rt, ctx, kCourseHeightForDisplay, raw, {kUnitSettings});
    (void)call(rt, ctx, kHolderDestroy, {holder});
    (void)release(rt, ctx, frame, text);
    snprintf_double(rt, ctx, frame.at(kBufferSlot), 0x40u, kTextPercent1f, value);
    make_c_string(rt, ctx, frame, frame.at(0xE4u), frame.at(kBufferSlot));
    normalize_decimal(rt, ctx, frame.at(0xE8u), frame.at(0xE4u));
    concat(rt, ctx, frame.at(0xECu), frame.at(0xE8u), frame.at(kSpaceSlot));
    assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0xECu));
    (void)release(rt, ctx, frame, frame.at(0xECu));
    (void)release(rt, ctx, frame, frame.at(0xE8u));
    (void)release(rt, ctx, frame, frame.at(0xE4u));
    append_c_string(rt, ctx, frame.at(kConvertedSlot), call(rt, ctx, kGetUnitOfDistance, {kUnitSettings}));
    finish_conversion(rt, ctx, frame, word(rt, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// cm and CM (0x08A497B4): the tag text when the display distance is not feet, inches otherwise.
void convert_centimetre(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    if (!same_text(rt, ctx, call(rt, ctx, kGetUnitOfDistance, {kUnitSettings}), kTextFt)) {
        concat(rt, ctx, frame.at(0xC8u), frame.at(kNumberSlot), frame.at(kSpaceSlot));
        make_copy(rt, ctx, frame.at(0xCCu), frame.at(0xC8u));
        append_text(rt, ctx, frame.at(0xCCu), kTextCm, 2u);
        assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0xCCu));
        (void)release(rt, ctx, frame, frame.at(0xCCu));
        (void)release(rt, ctx, frame, frame.at(0xC8u));
        append_converted(rt, ctx, frame);
        return;
    }
    const u32 text = frame.at(0xDCu), holder = frame.at(0xE0u);
    const float raw = number_to_float(rt, ctx, frame, frame.at(kNumberSlot), text, holder);
    const float value = raw / kCmPerInch;
    (void)call(rt, ctx, kHolderDestroy, {holder});
    (void)release(rt, ctx, frame, text);
    snprintf_double(rt, ctx, frame.at(kBufferSlot), 0x40u, kTextPercent1f, value);
    make_c_string(rt, ctx, frame, frame.at(0xD0u), frame.at(kBufferSlot));
    normalize_decimal(rt, ctx, frame.at(0xD4u), frame.at(0xD0u));
    concat(rt, ctx, frame.at(0xD8u), frame.at(0xD4u), frame.at(kSpaceSlot));
    assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0xD8u));
    (void)release(rt, ctx, frame, frame.at(0xD8u));
    (void)release(rt, ctx, frame, frame.at(0xD4u));
    (void)release(rt, ctx, frame, frame.at(0xD0u));
    append_text(rt, ctx, frame.at(kConvertedSlot), kTextInches, 6u);
    finish_conversion(rt, ctx, frame, word(rt, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// mm and MM (0x08A49A28): the normalized tag text when the display distance is not feet, inches otherwise.
void convert_millimetre(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    if (!same_text(rt, ctx, call(rt, ctx, kGetUnitOfDistance, {kUnitSettings}), kTextFt)) {
        normalize_decimal(rt, ctx, frame.at(0xA8u), frame.at(kNumberSlot));
        concat(rt, ctx, frame.at(0xACu), frame.at(0xA8u), frame.at(kSpaceSlot));
        make_copy(rt, ctx, frame.at(0xB0u), frame.at(0xACu));
        append_text(rt, ctx, frame.at(0xB0u), kTextMm, 2u);
        assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0xB0u));
        (void)release(rt, ctx, frame, frame.at(0xB0u));
        (void)release(rt, ctx, frame, frame.at(0xACu));
        (void)release(rt, ctx, frame, frame.at(0xA8u));
        append_converted(rt, ctx, frame);
        return;
    }
    const u32 text = frame.at(0xC0u), holder = frame.at(0xC4u);
    const float raw = number_to_float(rt, ctx, frame, frame.at(kNumberSlot), text, holder);
    const float value = raw / kMmPerInch;
    (void)call(rt, ctx, kHolderDestroy, {holder});
    (void)release(rt, ctx, frame, text);
    snprintf_double(rt, ctx, frame.at(kBufferSlot), 0x40u, kTextPercent1f, value);
    make_c_string(rt, ctx, frame, frame.at(0xB4u), frame.at(kBufferSlot));
    normalize_decimal(rt, ctx, frame.at(0xB8u), frame.at(0xB4u));
    concat(rt, ctx, frame.at(0xBCu), frame.at(0xB8u), frame.at(kSpaceSlot));
    assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0xBCu));
    (void)release(rt, ctx, frame, frame.at(0xBCu));
    (void)release(rt, ctx, frame, frame.at(0xB8u));
    (void)release(rt, ctx, frame, frame.at(0xB4u));
    append_text(rt, ctx, frame.at(kConvertedSlot), kTextInches, 6u);
    finish_conversion(rt, ctx, frame, word(rt, frame.at(kMarkerSlot)));  // lw s3 in the jump's delay slot
}

// Any other unit text: number + " " + the unit text, no conversion (0x08A4A24C).
void convert_default(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    normalize_decimal(rt, ctx, frame.at(0x9Cu), frame.at(kNumberSlot));
    concat(rt, ctx, frame.at(0xA0u), frame.at(0x9Cu), frame.at(kSpaceSlot));
    concat(rt, ctx, frame.at(0xA4u), frame.at(0xA0u), frame.at(kUnitSlot));
    assign_string(rt, ctx, frame.at(kConvertedSlot), frame.at(0xA4u));
    (void)release(rt, ctx, frame, frame.at(0xA4u));
    (void)release(rt, ctx, frame, frame.at(0xA0u));
    (void)release(rt, ctx, frame, frame.at(0x9Cu));
    append_converted(rt, ctx, frame);
}

// The dispatch chain of 0x08A47B34..0x08A4A24C.
void convert_tag(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    // 0x08A47B04: the " " used between the number and its unit text, and the empty converted tag.
    make_c_string(rt, ctx, frame, frame.at(kSpaceSlot), kTextSpace);
    put(rt, frame.at(kConvertedSlot), kEmptyStringChars);
    const u32 unit = word(rt, frame.at(kUnitSlot));
    if (same_text(rt, ctx, unit, kTextPsLower) || same_text(rt, ctx, unit, kTextPs)) {
        convert_ps(rt, ctx, frame);
    } else if (same_text(rt, ctx, unit, kTextKgm) || same_text(rt, ctx, unit, kTextKgmUpper)) {
        convert_torque(rt, ctx, frame);
    } else if (same_text(rt, ctx, unit, kTextKmL) || same_text(rt, ctx, unit, kTextKmLUpper)) {
        convert_fuel(rt, ctx, frame);
    } else if (same_text(rt, ctx, unit, kTextKmh) || same_text(rt, ctx, unit, kTextKmhUpper)) {
        convert_speed(rt, ctx, frame);
    } else if (same_text(rt, ctx, unit, kTextKgPs) || same_text(rt, ctx, unit, kTextKgPsUpper)) {
        convert_power_weight(rt, ctx, frame);
    } else if (same_text(rt, ctx, unit, kTextRpm) || same_text(rt, ctx, unit, kTextRpmUpper)) {
        convert_rpm(rt, ctx, frame);
    } else if (same_text(rt, ctx, unit, kTextKm) || same_text(rt, ctx, unit, kTextKmUpper)) {
        convert_kilometre(rt, ctx, frame);
    } else if (same_text(rt, ctx, unit, kTextM) || same_text(rt, ctx, unit, kTextMUpper)) {
        convert_metre(rt, ctx, frame);
    } else if (same_text(rt, ctx, unit, kTextCm) || same_text(rt, ctx, unit, kTextCmUpper)) {
        convert_centimetre(rt, ctx, frame);
    } else if (same_text(rt, ctx, unit, kTextMm) || same_text(rt, ctx, unit, kTextMmUpper)) {
        convert_millimetre(rt, ctx, frame);
    } else {
        convert_default(rt, ctx, frame);
    }
}

// The tag body split into number and unit text (0x08A47838..0x08A47B00).
void parse_tag(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame) {
    const u32 tag = frame.at(kTagSlot);
    if (word(rt, word(rt, tag) - 0xCu) == 0u) return;
    for (u32 index = 0u;; ++index) {
        bool skip_character = false;
        if (index == 0u) {
            unshare(rt, ctx, tag);
            const s32 first = signed_byte(rt, word(rt, tag));
            put(rt, frame.at(kMarkerSlot), 1u);
            if (first == 0x23) {
                skip_character = true;  // '#' sets the flag and is skipped; the split goes on (0x08A4789C -> 0x08A47AF4)
            } else {
                put(rt, frame.at(kMarkerSlot), 0u);
            }
        }
        if (!skip_character) {
            const s32 character = string_char(rt, ctx, tag, index);
            bool in_number = false;
            if (character >= 0x30) {
                // 0x08A478D4: a second read, then digits fall through to the number branch.
                if (string_char(rt, ctx, tag, index) < 0x3A) in_number = true;
            }
            if (!in_number) {
                // 0x08A478FC: '.', ',' and ' ' are number characters too; anything else goes to the unit.
                if (string_char(rt, ctx, tag, index) == 0x2E) {
                    in_number = true;
                } else if (string_char(rt, ctx, tag, index) == 0x2C) {
                    in_number = true;
                } else if (string_char(rt, ctx, tag, index) == 0x20) {
                    in_number = true;
                }
            }
            if (in_number) {
                // A space is skipped (0x08A479F8 -> 0x08A47AF4); ',' is stored as '.'.
                if (string_char(rt, ctx, tag, index) != 0x20) {
                    if (string_char(rt, ctx, tag, index) == 0x2C) {
                        push_char(rt, ctx, frame, frame.at(kNumberSlot), 0x2E);
                    } else {
                        push_char(rt, ctx, frame, frame.at(kNumberSlot),
                                  static_cast<u32>(string_char(rt, ctx, tag, index)));
                    }
                }
            } else {
                push_char(rt, ctx, frame, frame.at(kUnitSlot), static_cast<u32>(string_char(rt, ctx, tag, index)));
            }
        }
        if (!(index + 1u < word(rt, word(rt, tag) - 0xCu))) return;
    }
}

void func_08A47638(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x2E0u);
    // The prologue's saves, reloaded by the epilogue (a callee can change them).
    put(rt, frame.at(0x2C4u), ctx.gpr[31]);
    put(rt, frame.at(0x2C0u), ctx.gpr[30]);
    for (u32 i = 0u; i < 8u; ++i) put(rt, frame.at(0x2A0u + 4u * i), ctx.gpr[16u + i]);
    put(rt, frame.at(0x2D0u), std::bit_cast<u32>(ctx.fpr[20]));
    put(rt, frame.at(0x294u), ctx.gpr[4]);
    const u32 input = frame.at(kInputSlot);
    const u32 output = frame.at(kOutputSlot);

    const u32 object = word(rt, ctx.gpr[6]);
    if (object == 0u) (void)call(rt, ctx, kNullCheck, {kObjectTypeName});
    const u32 vtable = word(rt, object);
    const u32 to_string = word(rt, vtable + kToStringSlot);
    ctx.gpr[2] = vtable;  // the original's jalr goes through v1, so the callee sees the vtable in v0
    ctx.gpr[3] = to_string;
    {
        const GuestResult result = call_guest(rt, ctx, to_string, {input, object}, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
    }
    put(rt, frame.at(kMarkerSlot), 0u);
    put(rt, output, kEmptyStringChars);

    u32 position = 0u;
    for (;;) {
        const u32 input_length = word(rt, word(rt, input) - 0xCu);
        if (!(position < input_length)) break;
        const u32 less = call(rt, ctx, kStringFind, {input, 0x3Cu, position});
        const u32 greater = call(rt, ctx, kStringFind, {input, 0x3Eu, less});
        if (less == kNpos || greater == kNpos) {
            // No tag: the rest of the text, then the result is built.
            const u32 rest_length = word(rt, word(rt, input) - 0xCu);
            if (rest_length < position) (void)call(rt, ctx, kThrowOutOfRange, {kTextSubstrWhat});
            const u32 rest = frame.at(0x228u);
            substr(rt, ctx, rest, input, position, rest_length - position);
            append_string(rt, ctx, output, rest);
            (void)release(rt, ctx, frame, rest);
            break;
        }
        // The text before '<'.
        const u32 before_length = word(rt, word(rt, input) - 0xCu);
        if (before_length < position) (void)call(rt, ctx, kThrowOutOfRange, {kTextSubstrWhat});
        const u32 before = frame.at(0x224u);
        substr(rt, ctx, before, input, position, less - position);
        append_string(rt, ctx, output, before);
        (void)release(rt, ctx, frame, before);
        // The tag body inside the brackets.
        const u32 after_less = less + 1u;
        const u32 inner_length = word(rt, word(rt, input) - 0xCu);
        if (inner_length < after_less) (void)call(rt, ctx, kThrowOutOfRange, {kTextSubstrWhat});
        const u32 inner = frame.at(0x220u);
        substr(rt, ctx, inner, input, after_less, greater - less - 1u);
        make_c_string(rt, ctx, frame, frame.at(kTagSlot), word(rt, inner));
        (void)release(rt, ctx, frame, inner);
        put(rt, frame.at(kNumberSlot), kEmptyStringChars);
        put(rt, frame.at(kUnitSlot), kEmptyStringChars);
        parse_tag(rt, ctx, frame);
        convert_tag(rt, ctx, frame);
        position = greater + 1u;
    }

    // Build the result: the output text as a new Adhoc string in the result holder, then release.
    const u32 text = frame.at(0x214u);
    make_c_string(rt, ctx, frame, text, word(rt, output));
    const u32 holder = frame.at(0x218u);
    (void)call(rt, ctx, kNewStringObject, {holder, text});
    const u32 saved_result = word(rt, frame.at(0x294u));  // the spilled a0, re-read through the frame
    if (saved_result != holder) (void)call(rt, ctx, kHolderReset, {saved_result, word(rt, holder)});
    (void)call(rt, ctx, kHolderDestroy, {holder});
    (void)release(rt, ctx, frame, text);
    (void)release(rt, ctx, frame, output);
    (void)release(rt, ctx, frame, input);
    ctx.gpr[31] = word(rt, frame.at(0x2C4u));
    ctx.gpr[30] = word(rt, frame.at(0x2C0u));
    for (u32 i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = word(rt, frame.at(0x2A0u + 4u * i));
    ctx.fpr[20] = std::bit_cast<float>(word(rt, frame.at(0x2D0u)));
}

} // namespace
} // namespace big_08A47638
} // namespace gt::game

// A native returning its value through the result holder (v0 is the original's last call, not its result).
#define MAIN367(address, name, kind) GT_DECOMP(address, gt::game::big_08A47638::name, gt::ReturnKind::kind)
MAIN367(0x08A47638u, func_08A47638, Void);
