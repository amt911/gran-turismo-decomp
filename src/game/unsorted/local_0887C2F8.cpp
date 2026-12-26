// Functions that share the helpers of this file.
#include "gt/functions/0887.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

u32 extract_value(Game &game, u32 stream, u32 tag) {
    Frame frame(game, 0x30u);
    constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
    const u32 value_slot = frame.at(4u);
    const u32 descriptor = frame.at(8u);
    const u32 vtable = word(game, stream);
    put(game, frame.at(0xCu), kEmptyRepresentation + 0xCu);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), value_slot);
    put(game, descriptor, tag);
    call_pointer(game, word(game, vtable + 8u), {stream, descriptor, vtable});
    const u32 data = word(game, frame.at(0xCu));
    const u32 representation = data - 0xCu;
    put(game, descriptor, 0x08CCD990u);
    if (representation != kEmptyRepresentation) {
        const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, representation);
    }
    return word(game, value_slot);
}

} // namespace

// 0x0887C2F8 (a0 = an object, a1 = an entry, a2 = a pointer to a value; v0 = the new count): while the signed
// halfword count at +0x366 is below 0x30, stores an entry's three words at object + 0x124 + 12 * count: a virtual +0x10
// answer from a1, a1 itself and the value at *a2 (the count re-read each time), then answers count + 1 and bumps the
// halfword. At the limit it answers 0.
GT_FUNCTION(0x0887C2F8u, func_0887C2F8, Word, (Game &game, u32 object, u32 argument1, u32 argument2)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(sext(u16_at(game, object + 0x366u), 16)) >= 0x30) {
        return 0u;
    }
    const u32 answer = call_pointer(game, word(game, word(game, argument1) + 0x10u), {argument1}).v0;
    put(game, object + 0x124u + sext(u16_at(game, object + 0x366u), 16) * 12u, answer);
    put(game, object + 0x128u + sext(u16_at(game, object + 0x366u), 16) * 12u, argument1);
    put(game, object + 0x12Cu + sext(u16_at(game, object + 0x366u), 16) * 12u, word(game, argument2));
    const u32 count = u16_at(game, object + 0x366u) + 1u;
    put16(game, object + 0x366u, count);
    return count;
}

GT_FUNCTION(0x08973898u, func_08973898, Void, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD9F0u);
    put(game, self + 0xC4u, value);
}

GT_FUNCTION(0x08985238u, func_08985238, Void, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD9F0u);
    put(game, self + 0x48u, value);
}

GT_FUNCTION(0x0898D328u, func_0898D328, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD978u);
    put(game, self + 0x1E4u, value);
    return value;
}

GT_FUNCTION(0x0899942Cu, func_0899942C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD978u);
    put(game, self + 0x120u, value);
    return value;
}

GT_FUNCTION(0x0899A838u, func_0899A838, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD978u);
    put(game, self + 0x120u, value);
    return value;
}

GT_FUNCTION(0x0899B5DCu, func_0899B5DC, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = sext(extract_value(game, a1, 0x08CCD978u), 16u);
    put16(game, self + 0x124u, value);
    return value;
}

GT_FUNCTION(0x0899B690u, func_0899B690, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = sext(extract_value(game, a1, 0x08CCD978u), 16u);
    put16(game, self + 0x122u, value);
    return value;
}

GT_FUNCTION(0x0899B744u, func_0899B744, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = sext(extract_value(game, a1, 0x08CCD978u), 16u);
    put16(game, self + 0x120u, value);
    return value;
}

GT_FUNCTION(0x089D82C0u, func_089D82C0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD978u);
    put(game, self + 0x8u, value);
    return value;
}

GT_FUNCTION(0x089DF7D4u, func_089DF7D4, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD978u);
    put(game, self + 0x144u, value);
    return value;
}

GT_FUNCTION(0x089E44A4u, func_089E44A4, Void, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD9F0u);
    put(game, self + 0x1E0u, value);
}

GT_FUNCTION(0x089F0650u, func_089F0650, Void, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD9F0u);
    put(game, self + 0x24Cu, value);
}

GT_FUNCTION(0x089F0704u, func_089F0704, Void, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD9F0u);
    put(game, self + 0x248u, value);
}

GT_FUNCTION(0x089F086Cu, func_089F086C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD978u);
    put(game, self + 0x22Cu, value);
    return value;
}

GT_FUNCTION(0x089F0920u, func_089F0920, Void, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD9F0u);
    put(game, self + 0x254u, value);
}

GT_FUNCTION(0x08A1A28Cu, func_08A1A28C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = extract_value(game, a1, 0x08CCD978u);
    put(game, self + 0x20u, value);
    return value;
}

// Transform setup of the object at a0: the four 16-bit fields +0x130/+0x132 (scaled by 16 and added to the words at
// +0xAC/+0xAE) and +0x134/+0x136 become floats at +0x110..+0x124 through the constants at 0x08CB61E0..EC; flags |= 0x18
// at +0x6C; +0x180/+0x184 cleared. Exit: v0 = 0x08CB0000, v1 = the flags, f0 = the last constant (as the original).
GT_FUNCTION(0x08B589A0u, func_08B589A0, Void, (Game &game, u32 self)) {
    const float f136 = static_cast<float>(static_cast<s32>(sext(u16_at(game, self + 0x136u), 16)));
    const float f134 = static_cast<float>(static_cast<s32>(sext(u16_at(game, self + 0x134u), 16)));
    const u32 x = u16_at(game, self + 0xACu) + (sext(u16_at(game, self + 0x130u), 16) << 4);
    const u32 y = u16_at(game, self + 0xAEu) + (sext(u16_at(game, self + 0x132u), 16) << 4);
    const float fx = static_cast<float>(static_cast<s32>(x));
    const float fy = static_cast<float>(static_cast<s32>(y));
    const float k0 = float_at(game, 0x08CB61E0u);
    const float k1 = float_at(game, 0x08CB61E4u);
    const float k2 = float_at(game, 0x08CB61E8u);
    const float k3 = float_at(game, 0x08CB61ECu);
    const u32 flags = word(game, self + 0x6Cu) | 0x18u;
    const float f110 = hot::psp_mul(f134, k1);
    put(game, self + 0x6Cu, flags);
    put_float(game, self + 0x114u, hot::psp_mul(f136, k2));
    put_float(game, self + 0x120u, hot::psp_mul(fx, k0) + f110);
    put_float(game, self + 0x124u, hot::psp_mul(fy, k0) + hot::psp_mul(f136, k1));
    put_float(game, self + 0x174u, k3);
    put_float(game, self + 0x110u, f110);
    put_float(game, self + 0x170u, k3);
    put(game, self + 0x180u, 0u);
    put(game, self + 0x184u, 0u);
}

} // namespace gt::game
