// Functions that share the helpers of this file.
#include "gt/globals/08CB4.hpp"
#include "gt/types/08AC.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// 0x08ACA754 (a1 = a hexadecimal key, a2 = a 16-byte destination; a0 and a3 unused): the key's length must be 0x22 or 0x23
// and the key must open with the two bytes at 0x08CB49BC; the destination is then cleared and the digits behind that prefix
// are folded into it two at a time, the digit at an even offset into the high nibble of a byte and the next one into its low
// nibble. v0 = 0 once the whole key is folded, 0x80001000 for a missing argument, 0x80001004 for a wrong length or prefix.
GT_FUNCTION(0x08ACA754u, parse_hex_key, Word, (Game &game, u32, Ptr<Object_08ACA754_1> key, Ptr<u8> destination)) {
    GT_FRAME(0x10u);
    if (key == 0u || destination == 0u) {
        return 0x80001000u;
    }
    const u32 length = gt_libc_strlen(game, key);
    if (length - 0x22u >= 2u) {
        return 0x80001004u;
    }
    if (compare_prefix_ignoring_case(game, key, text_08CB49BC, 2u) != 0u) {
        return 0x80001004u;
    }
    const Ptr<u8> digits = address_of(key->f2);
    gt_libc_memset(game, destination, 0u, 0x10u);
    u32 index = 0u;
    while (index < gt_libc_strlen(game, digits)) {
        u32 nibble = to_lower_case(game, sext(digits[index], 8)) & 0xFFu;
        const u32 digit = (nibble - 0x30u) & 0xFFu;
        if (digit < 0xAu) {
            nibble = digit;
        } else if (((nibble - 0x61u) & 0xFFu) < 6u) {
            nibble = (nibble - 0x57u) & 0xFFu;
        }
        if (index % 2u == 0u) nibble = (nibble << 4) & 0xFFu;
        const Ptr<u8> slot = destination + index / 2u;
        *slot += nibble;
        ++index;
    }
    return 0u;
}

} // namespace gt::game
