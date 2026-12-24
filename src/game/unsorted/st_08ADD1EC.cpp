// Structured rewrites of functions from 08ADD1EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADD1EC {

using namespace gt::game::structured;

// a0..a3 and t0/t1: finds 0x08ADBE98(a0, a1, 0, a3); without one answers the pair at 0x08CB65D0. With one, optionally maps
// a2:a3 through 0x08ADCF48 (when t0), widens it with 0x08B6EE80, converts the object's word +0xC with 0x08B71CE0 and
// combines the pairs with 0x08B71720, answering that pair.
void func_08ADD1EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 value_lo = argument(ctx, 2);
    const u32 value_hi = argument(ctx, 3);
    const u32 transform = argument(ctx, 4);
    const u32 flags = argument(ctx, 5);
    const u32 callee_t2 = argument(ctx, 6);
    const u32 callee_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 found = call(rt, ctx, 0x08ADBE98u, {object, name, 0u, value_hi, transform, flags, callee_t2, callee_t3});
    if (found == 0u) {
        const u32 low = word(rt, 0x08CB65D0u);
        const u32 high = word(rt, 0x08CB65D4u);
        give_pair(ctx, low, high);
        give(ctx, low);  // the loaded table word, as the original leaves it in v0
        return;
    }
    const u32 field = word(rt, found + 0xCu);
    u32 lo = value_lo;
    u32 hi = value_hi;
    if (transform != 0u) {
        const u32 mapped = call(rt, ctx, 0x08ADCF48u, {found, name, value_lo, value_hi, flags, transform, callee_t2, callee_t3});
        lo = mapped;
        hi = static_cast<u32>(signed_of(mapped) >> 31);
    }
    const u64 widened = call_wide(rt, ctx, 0x08B6EE80u, {lo, hi, 0u, 0u, 0u, 0u, callee_t2, callee_t3});
    const u64 converted = call_wide(rt, ctx, 0x08B71CE0u, {field, 0u, 0u, 0u, 0u, 0u, callee_t2, callee_t3});
    call_wide(rt, ctx, 0x08B71720u,
              {static_cast<u32>(widened), static_cast<u32>(widened >> 32), static_cast<u32>(converted), static_cast<u32>(converted >> 32),
               0u, 0u, callee_t2, callee_t3});
}

// (context, first, first_data, second, second_data): tests every block of `first` against every block of `second` with
// 0x08AFDA58 / 0x08AFDCD8, keeping the last hit; flags it, passes it to 0x08B012D8 and returns whether there was one.
void func_08AFFA70(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 first_data = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 second_data = argument(ctx, 4);
    GuestFrame frame(ctx, 0x240u);
    Saved(rt, ctx, frame, {{16u, 0x210u}, {17u, 0x214u}, {18u, 0x218u}, {19u, 0x21Cu}, {20u, 0x220u},
                           {21u, 0x224u}, {22u, 0x228u}, {23u, 0x22Cu}, {30u, 0x230u}, {31u, 0x234u}});
    const u32 first_table = word(rt, first + 0xD8u);
    const u32 second_table = word(rt, second + 0xD8u);
    put(rt, frame.at(0x1F8u), first_table);
    put(rt, frame.at(0x1F4u), second_table);
    u32 hit = 0u;
    if (u16_at(rt, first_table + 0x7Eu) > 0u) {
        const u32 first_rows = frame.at(0x30u), second_rows = frame.at(0x110u);
        const u32 first_position = frame.at(0x18u), second_position = frame.at(0x24u);
        u32 first_entry = first_table + 0x27Cu;
        put(rt, frame.at(0x1FCu), second + 0x20u);
        put(rt, frame.at(0x200u), first + 0x20u);
        put(rt, frame.at(0x204u), first_entry);
        s32 outer = 0;
        do {
            const u32 i = static_cast<u32>(outer);
            call(rt, ctx, 0x08AFF7E0u, {first, first_rows, i, second, second + 0x20u, first_position});
            const u32 first_kind = bit_field(word(rt, first_entry), 8u, 4u);
            if (u16_at(rt, second_table + 0x7Eu) > 0u) {
                put(rt, frame.at(0x1F0u), first_kind);
                u32 second_entry = second_table + 0x27Cu;
                s32 inner = 0;
                do {
                    const u32 j = static_cast<u32>(inner);
                    call(rt, ctx, 0x08AFF7E0u, {second, second_rows, j, first, first + 0x20u, second_position});
                    const u32 second_kind = bit_field(word(rt, second_entry), 8u, 4u);
                    put(rt, frame.at(8u), hit);
                    second_entry += 0x200u;
                    put(rt, frame.at(4u), j);
                    put(rt, frame.at(0x10u), 0u);
                    put(rt, frame.at(0x14u), 0u);
                    put(rt, frame.at(0u), second_data);
                    put(rt, frame.at(0xCu), frame.at(0x14u));
                    call(rt, ctx, 0x08AFDA58u,
                         {first, context, first_data, i, second_rows, second_kind, second_position, second});
                    put(rt, frame.at(0xCu), frame.at(0x10u));
                    put(rt, frame.at(8u), given(ctx));
                    put(rt, frame.at(0u), first_data);
                    put(rt, frame.at(4u), i);
                    call(rt, ctx, 0x08AFDA58u,
                         {second, context, second_data, j, first_rows, first_kind, first_position, first});
                    put(rt, frame.at(4u), given(ctx));
                    put(rt, frame.at(8u), word(rt, frame.at(0x14u)));
                    put(rt, frame.at(0u), j);
                    call(rt, ctx, 0x08AFDCD8u,
                         {first, context, first_data, i, second_rows, second_position, second, second_data});
                    put(rt, frame.at(4u), given(ctx));
                    put(rt, frame.at(8u), word(rt, frame.at(0x10u)));
                    ++inner;
                    put(rt, frame.at(0u), i);
                    hit = call(rt, ctx, 0x08AFDCD8u,
                               {second, context, second_data, j, first_rows, first_position, first, first_data});
                } while (inner < signed_of(u16_at(rt, second_table + 0x7Eu)));
            }
            ++outer;
            first_entry += 0x200u;
            put(rt, frame.at(0x204u), first_entry);
        } while (outer < signed_of(u16_at(rt, first_table + 0x7Eu)));
    }
    if (hit != 0u) {
        put16(rt, hit, u16_at(rt, hit) | 1u);
        call(rt, ctx, 0x08B012D8u, {hit, context});
    }
    give(ctx, hit != 0u ? 1u : 0u);
}

// Allocates size (a0) bytes through guest::malloc, at least 1; while the allocation fails it calls the new-handler word at
// 0x08D721B4 when set (otherwise returns 0) and retries.
void func_08B644BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 count = size != 0u ? size : 1u;
    u32 block = call(rt, ctx, guest::malloc, {count});
    while (block == 0u) {
        const u32 handler = word(rt, 0x08D721B4u);
        if (handler == 0u) {
            give(ctx, 0u);
            return;
        }
        call_pointer(rt, ctx, handler);
        block = call(rt, ctx, guest::malloc, {count});
    }
}

// strtoull(errno_out, text, end_out, base): v1:v0 is the number, negated after a '-'; on overflow it is all ones and
// *errno_out = 0x22. end_out (if not null) gets the position after the last digit, or text when there was none.
void func_08B7E564(Runtime &rt, AllegrexContext &ctx) {
    const u32 errno_out = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 end_out = argument(ctx, 2);
    u32 base = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    Saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                           {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    constexpr u32 character_classes = 0x08C96BD9u;  // bit 0 upper case, bit 1 lower case, bit 2 digit, bit 3 space

    u32 cursor = text;
    s32 character = s8_at(rt, cursor);
    while ((u8_at(rt, character_classes + static_cast<u32>(character)) & 8u) != 0u) {
        ++cursor;
        character = s8_at(rt, cursor);
    }
    u32 next = cursor + 1u;
    u32 negative = 0u;
    if (character == '-') negative = 1u;
    const bool signed_number = character == '-' || character == '+';
    put(rt, frame.at(0u), negative);
    if (signed_number) {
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

} // namespace st_08ADD1EC
} // namespace gt::game

GT_DECOMP(0x08ADD1ECu, gt::game::st_08ADD1EC::func_08ADD1EC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08AFFA70u, gt::game::st_08ADD1EC::func_08AFFA70, gt::ReturnKind::Word);
GT_DECOMP(0x08B644BCu, gt::game::st_08ADD1EC::func_08B644BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B7E564u, gt::game::st_08ADD1EC::func_08B7E564, gt::ReturnKind::Word);
