// Big function 0x0888D5E4 (written by hand from the asm).
//
// a0 = the manager (+4 the world whose +0xC0 holds 0x2F8-byte records, +0xC an object whose first word points at the
// block read with one flag at +0x14, +0x618 a byte flag pointer, +0x61C the object 0x088D2C8C measures with), a1 = the
// range holder (0x088D6218 answers its signed halfwords 0 and 1 at +0x7A + 2 * index of the block its first word
// points at), a2 = an array of u16 record ids, a3 = how many.
// For each id the record is 0x088DA788(world, id) = [world + 0xC0] + id * 0x2F8 + 0x30. Nothing happens unless the flag
// word the second object points at is 1. Then the range is (float) halfword 0 .. (float) halfword 1; the entry's
// object (0x088DCD28) answers through slot 0x8C how many samples it has, slot 0xA0 fills a vector (on the frame) for
// sample k, 0x088D2C8C measures it against the record's first float, and the entry is skipped when any measurement lies
// outside the range. Otherwise slot 0x24 of the object fills a vector, whose length / (1 / 3.6) * 50 (truncated) is
// added to the record's word +0x74; 0x0888C228(manager, record, sum, 0x088DB2C8(world, id)) stores it, the byte the
// world's +0x618 points at is cleared and 0x0888D088(manager, holder, id, sum, 0) runs.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0888D5E4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kRecordOf = 0x088DA788u;
constexpr u32 kFlagBlock = 0x0889414Cu;
constexpr u32 kHalfword = 0x088D6218u;
constexpr u32 kEntryOf = 0x088DCD28u;
constexpr u32 kMeasure = 0x088D2C8Cu;
constexpr u32 kSecond = 0x088DB2C8u;
constexpr u32 kStore = 0x0888C228u;
constexpr u32 kFinish = 0x0888D088u;

GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {},
                     std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_indirect(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}

// Allegrex `trunc.w.s`: NaN and values at or above 2^31 give 0x7FFFFFFF, at or below -2^31 give 0x80000000.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

} // namespace big_0888D5E4
} // namespace gt::game

