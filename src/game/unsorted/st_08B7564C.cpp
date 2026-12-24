// Structured rewrites of functions from 08B7564C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7564C {

using namespace gt::game::structured;

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8.
void func_08B7564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x9F0u);
    for (;;) {
        const u32 failed = call(rt, ctx, 0x08B7394Cu, {target, frame.at(0u)});
        const u32 current = word(rt, target + 0x4D0u);
        const u32 mode = current != word(rt, source + 0x10u) ? 0u : 4u;
        if (failed != 0u) {
            give(ctx, 2u);
            return;
        }
        const u32 callback = word(rt, frame.at(0x9B0u));
        u32 status = 0u;
        if (callback != 0u) {
            const u32 answer = call_pointer(rt, ctx, callback,
                                            {1u, mode | 2u, word(rt, source), word(rt, source + 4u), source, target});
            if (answer == 7u) {
                give(ctx, answer);
                return;
            }
            status = 2u;
            if (answer != 8u) {
                give(ctx, status);
                return;
            }
        }
        give(ctx, status);
        if (mode != 0u) {
            call(rt, ctx, 0x08B77B04u, {target});
            return;
        }
        call(rt, ctx, 0x08B75204u, {target, frame.at(0u)});
    }
}

// Looks up a word of `object` (a1) by the high bits of a selector byte (a0): 0x20 gives +4, 0x30 gives +8, 0x00/0x10/0x50
// and 0xFF give 0; the other kinds (0x40, 0x60, 0x70) are reported to 0x08B77B04, the fatal path, which does not return.
void func_08B75EDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0) & 0xFFu;
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0u}});
    if (selector == 0xFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 kind = selector & 0x70u;
    if (kind == 0x20u) {
        give(ctx, word(rt, object + 4u));
        return;
    }
    if (kind == 0x30u) {
        give(ctx, word(rt, object + 8u));
        return;
    }
    if (kind < 0x21u || kind == 0x50u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, 0x50u);
    throw_call(frame, ctx, 0x08B77B04u, 0x08B75F20u, {kind, object});
}

// Walks the list at reent+0x148 (reent from 0x08B79E68): each block has a count at +4, handlers at +8+4i, their argument
// words at +0x88+4i and a bitmask at +0x108. Handlers run from last to first, with (status, word) when their bit is set,
// else with no argument of their own. Then 0x08B77654(status), and on into 0x08B77E28 should that return.
void func_08B77D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 status = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reent = call(rt, ctx, 0x08B79E68u);
    for (u32 block = word(rt, reent + 0x148u); block != 0u; block = word(rt, block)) {
        const s32 count = signed_of(word(rt, block + 4u));
        s32 index = count - 1;
        if (index < 0) continue;
        const u32 arguments = block + 0x88u;
        u32 slot = block + 8u + static_cast<u32>(index) * 4u;
        u32 argument_slot = arguments + static_cast<u32>(index) * 4u;
        s32 bit = signed_of(1u << (static_cast<u32>(index) & 31u));
        for (s32 done = 0; done != count;) {
            const bool with_argument = (word(rt, arguments + 0x80u) & static_cast<u32>(bit)) != 0u;
            const u32 handler = word(rt, slot);
            ++done;
            if (with_argument) {
                call_pointer(rt, ctx, handler, {status, word(rt, argument_slot)});
            } else {
                call_pointer(rt, ctx, handler);
            }
            bit >>= 1;
            slot -= 4u;
            argument_slot -= 4u;
        }
    }
    call(rt, ctx, 0x08B77654u, {status});
    call(rt, ctx, 0x08B77E28u);
}

// Advances the 64-bit LCG state at +0xA8 (multiplier 0x5851F42D4C957F2D, +1) and returns the new high word with bit 31
// cleared. 0x08B796C4 gives the object: the state is read from the second answer, stored in the first and read back
// from a third.
void func_08B7AD4C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 destination = call(rt, ctx, 0x08B796C4u);
    const u32 source = call(rt, ctx, 0x08B796C4u);
    const u32 low = word(rt, source + 0xA8u);
    const u32 high = word(rt, source + 0xACu);
    const u64 product = static_cast<u64>(low) * 0x4C957F2Du;
    const u32 product_low = static_cast<u32>(product);
    const u32 product_high = static_cast<u32>(product >> 32);
    const u32 next_low = product_low + 1u;
    const u32 carry = next_low < product_low ? 1u : 0u;
    const u32 accumulated = product_high + low * 0x5851F42Du + high * 0x4C957F2Du;
    const u32 next_high = carry + accumulated;
    put(rt, destination + 0xA8u, next_low);
    put(rt, destination + 0xACu, next_high);
    give(ctx, next_low);
    const u32 again = call(rt, ctx, 0x08B796C4u, {carry, product_high, accumulated, 0x4C957F2Du, low, high});
    give(ctx, word(rt, again + 0xACu) & 0x7FFFFFFFu);
}

// strtoll with reentrancy block `a0`: text `a1`, optional end pointer `a2`, base `a3` (0 = from the prefix). On overflow
// returns the 64-bit limit and sets errno to ERANGE.
void func_08B7E014(Runtime &rt, AllegrexContext &ctx) {
    const u32 errno_out = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 end_out = argument(ctx, 2);
    u32 base = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), errno_out);
    put(rt, frame.at(8u), end_out);
    const Saved saved(rt, ctx, frame, {{23u, 0x2Cu}, {22u, 0x28u}, {31u, 0x34u}, {30u, 0x30u}, {21u, 0x24u}, {20u, 0x20u},
                                       {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    constexpr u32 character_classes = 0x08C96BD9u;  // 1 upper, 2 lower, 4 digit, 8 space

    u32 next = text;  // the position after `letter`
    u32 letter = 0u;
    do {
        letter = static_cast<u32>(s8_at(rt, next));
        ++next;
    } while ((u8_at(rt, character_classes + letter) & 8u) != 0u);
    const bool negative = letter == '-';
    if (letter == '-' || letter == '+') {
        letter = static_cast<u32>(s8_at(rt, next));
        ++next;
    }

    bool hex_prefix = false;
    if ((base == 0u || base == 16u) && letter == '0') {
        const u32 mark = static_cast<u32>(s8_at(rt, next));
        hex_prefix = mark == 'x' || mark == 'X';
    }
    if (hex_prefix) {
        letter = static_cast<u32>(s8_at(rt, next + 1u));
        next += 2u;
        base = 16u;
    } else if (base == 0u) {
        base = letter == '0' ? 8u : 10u;
    }

    const u32 base_high = static_cast<u32>(signed_of(base) >> 31);
    const u32 limit_low = negative ? 0u : 0xFFFFFFFFu;
    const u32 limit_high = negative ? 0x80000000u : 0x7FFFFFFFu;
    const u32 remainder_digit = call(rt, ctx, 0x08B708C4u, {limit_low, limit_high, base, base_high});
    put(rt, frame.at(0u), remainder_digit);
    const u64 cutoff = call_wide(rt, ctx, 0x08B702B4u, {limit_low, limit_high, base, base_high});
    const u64 wide_base = static_cast<u64>(base_high) << 32 | base;

    u64 total = 0u;
    s32 status = 0;  // 0 no digit yet, 1 digits, -1 overflow
    for (;;) {
        const u32 kind = u8_at(rt, character_classes + letter);
        u32 digit = letter - '0';
        if ((kind & 4u) == 0u) {
            if ((kind & 3u) == 0u) break;
            digit = letter - ((kind & 1u) != 0u ? 0x37u : 0x57u);
        }
        if (signed_of(digit) >= signed_of(base)) break;
        const bool overflow = status < 0 || cutoff < total ||
                              (total == cutoff && s32_at(rt, frame.at(0u)) < signed_of(digit));
        letter = static_cast<u32>(s8_at(rt, next));
        ++next;
        if (overflow) {
            status = -1;
        } else {
            status = 1;
            total = total * wide_base + static_cast<u64>(static_cast<s64>(signed_of(digit)));
        }
    }

    u64 result = total;
    if (status < 0) {
        result = static_cast<u64>(limit_high) << 32 | limit_low;
        put(rt, word(rt, frame.at(4u)), 0x22u);
    } else if (negative) {
        result = 0u - total;
    }
    const u32 end_slot = word(rt, frame.at(8u));
    if (end_slot != 0u) put(rt, end_slot, status != 0 ? next - 1u : text);
    give_pair(ctx, static_cast<u32>(result), static_cast<u32>(result >> 32));
}

// reserve(vector, count) for 16-byte elements (begin, end, capacity end): moves the elements to a new block of `count` if the
// capacity is smaller. More than 0x0FFFFFFF elements raises the length error (0x08B5ADDC does not return).
void func_08B904D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame,
                      {{16u, 0x10u}, {31u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}});
    if (0x0FFFFFFFu < count) {
        give(ctx, 1u);
        throw_call(frame, ctx, 0x08B5ADDCu, 0x08B90518u, {0x08C9F59Cu});
        return;
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (!(capacity < count)) {
        give(ctx, 0u);  // the failed `capacity < count` test
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 used = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 block = 0u;
    u32 bytes = 0u;
    give(ctx, end - begin);
    if (count != 0u) {
        bytes = count * 16u;
        block = call(rt, ctx, 0x08B35DA0u, {bytes});
    }
    call(rt, ctx, 0x08B9045Cu, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08B8FE44u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, vector);
    if (old_block != 0u) {
        give(ctx, used * 16u);
        call(rt, ctx, 0x08B35254u, {old_block});
    }
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, block + used * 16u);
    put(rt, vector, block);
    give(ctx, block + used * 16u);
}

} // namespace st_08B7564C
} // namespace gt::game

GT_DECOMP(0x08B7564Cu, gt::game::st_08B7564C::func_08B7564C, gt::ReturnKind::Word);
GT_DECOMP(0x08B75EDCu, gt::game::st_08B7564C::func_08B75EDC, gt::ReturnKind::Word);
GT_DECOMP(0x08B77D5Cu, gt::game::st_08B7564C::func_08B77D5C, gt::ReturnKind::Void);
GT_DECOMP(0x08B7AD4Cu, gt::game::st_08B7564C::func_08B7AD4C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7E014u, gt::game::st_08B7564C::func_08B7E014, gt::ReturnKind::Word);
GT_DECOMP(0x08B904D8u, gt::game::st_08B7564C::func_08B904D8, gt::ReturnKind::Word);
