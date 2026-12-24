// Structured rewrites of functions from 08B50EFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B50EFC {

using namespace gt::game::structured;

// strtoull(errno_out, text, end_out, base): v1:v0 is the number, negated after a '-'; on overflow it is all ones and
// *errno_out = 0x22. end_out (if not null) gets the position after the last digit, or text when there was none.
void func_08B7E564(Runtime &rt, AllegrexContext &ctx) {
    const u32 errno_out = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 end_out = argument(ctx, 2);
    u32 base = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    constexpr u32 character_classes = 0x08C96BD9u;  // bit 0 upper case, bit 1 lower case, bit 2 digit, bit 3 space

    u32 cursor = text;
    s32 character = s8_at(rt, cursor);
    while ((u8_at(rt, character_classes + static_cast<u32>(character)) & 8u) != 0u) {
        ++cursor;
        character = s8_at(rt, cursor);
    }
    u32 next = cursor + 1u;
    u32 negative = 0u;
    if (character == '-' || character == '+') {
        negative = character == '-' ? 1u : 0u;
        character = s8_at(rt, next);
        next = cursor + 2u;
    }

    if ((base == 0u || base == 16u) && character == '0' && (s8_at(rt, next) == 'x' || s8_at(rt, next) == 'X')) {
        character = s8_at(rt, next + 1u);
        base = 16u;
        next += 2u;
    } else if (base == 0u) {
        base = character == '0' ? 8u : 10u;
    }
    const u32 base_high = static_cast<u32>(signed_of(base) >> 31);

    // The largest number that can still take another digit, and the largest digit it can take.
    const u64 cutoff = call_wide(rt, ctx, 0x08B702B4u, {0xFFFFFFFFu, 0xFFFFFFFFu, base, base_high});
    const u32 cutoff_low = static_cast<u32>(cutoff), cutoff_high = static_cast<u32>(cutoff >> 32);
    const u32 last_digit = call(rt, ctx, 0x08B708C4u, {0xFFFFFFFFu, 0xFFFFFFFFu, base, base_high});

    u64 number = 0u;
    s32 status = 0;  // 0: no digit, 1: a number, -1: overflow
    for (;;) {
        const u32 classes = u8_at(rt, character_classes + static_cast<u32>(character));
        s32 digit = character - '0';
        if ((classes & 4u) == 0u) {
            if ((classes & 3u) == 0u) break;
            digit = character - ((classes & 1u) != 0u ? 'A' - 10 : 'a' - 10);
        }
        if (digit >= signed_of(base)) break;
        const u32 low = static_cast<u32>(number), high = static_cast<u32>(number >> 32);
        const bool overflow = status < 0 || cutoff_high < high || (cutoff_high == high && cutoff_low < low) ||
                              (low == cutoff_low && high == cutoff_high && signed_of(last_digit) < digit);
        character = s8_at(rt, next);
        ++next;
        if (overflow) {
            status = -1;
            continue;
        }
        status = 1;
        const u64 wide_base = static_cast<u64>(base);
        number = number * wide_base + static_cast<u64>(static_cast<s64>(digit));
    }

    if (status < 0) {
        put(rt, errno_out, 0x22u);
        number = ~static_cast<u64>(0u);
    } else if (negative != 0u) {
        number = 0u - number;
    }
    if (end_out != 0u) put(rt, end_out, status != 0 ? next - 1u : text);
    give_pair(ctx, static_cast<u32>(number), static_cast<u32>(number >> 32));
}

// Forwards the call to the object held at a0+0x38: its vtable method at +0x124 (checked with 0x08A5BB7C when null),
// tail call. A null holder only calls the check and then continues with the null pointer, as the asm does.
void func_08B86CA8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = word(rt, argument(ctx, 0) + 0x38u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97DC4u});
    const u32 table = word(rt, holder);
    const u32 method = word(rt, table + 0x124u);
    give(ctx, table);
    tail_call(ctx, method, {holder});
}

} // namespace st_08B50EFC
} // namespace gt::game

GT_DECOMP(0x08B7E564u, gt::game::st_08B50EFC::func_08B7E564, gt::ReturnKind::Word);
GT_DECOMP(0x08B86CA8u, gt::game::st_08B50EFC::func_08B86CA8, gt::ReturnKind::Word);
