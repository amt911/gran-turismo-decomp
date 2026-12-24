// Structured rewrites of functions from 08B7E564 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7E564_r187 {

using namespace gt::game::structured;

// strtoull(errno_out, text, end_out, base): v1:v0 is the number, negated after a '-'; on overflow it is all ones and *errno_out = 0x22.
// end_out (if not null) gets the position after the last digit, or text when there was none.
void func_08B7E564(Runtime &rt, AllegrexContext &ctx) {
    const u32 errno_out = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 end_out = argument(ctx, 2);
    u32 base = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), errno_out);
    constexpr u32 character_classes = 0x08C96BD9u;  // bit 0 upper case, bit 1 lower case, bit 2 digit, bit 3 space

    u32 cursor = text;
    s32 character = s8_at(rt, cursor);
    while ((u8_at(rt, character_classes + static_cast<u32>(character)) & 8u) != 0u) {
        ++cursor;
        character = s8_at(rt, cursor);
    }
    u32 next = cursor + 1u;
    bool negative = false;
    if (character == '-' || character == '+') {
        negative = character == '-';
        character = s8_at(rt, next);
        next = cursor + 2u;
        put(rt, frame.at(0u), negative ? 1u : 0u);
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
        const u64 wide_base = static_cast<u64>(base_high) << 32 | base;
        number = number * wide_base + static_cast<u64>(static_cast<s64>(digit));
    }

    if (status < 0) {
        put(rt, word(rt, frame.at(4u)), 0x22u);
        number = ~static_cast<u64>(0u);
    } else if (word(rt, frame.at(0u)) != 0u) {
        number = 0u - number;
    }
    if (end_out != 0u) put(rt, end_out, status != 0 ? next - 1u : text);
    give_pair(ctx, static_cast<u32>(number), static_cast<u32>(number >> 32));
}

// The sound mixer thread: while the gate at 0x08D72E50 is zero it mixes 8 channels into one of two 16-row buffers and queues it.
// a1 is the output object (its queue at +4). Returns 0.
void func_08B83234(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0u), output);
    u32 pass = 0u;
    put(rt, frame.at(4u), pass);
    while (word(rt, 0x08D72E50u) == 0u) {
        const u32 buffer = 0x08D72ED4u + pass * 0x700u;
        put(rt, frame.at(0x18u), buffer);
        u32 any_playing = 0u;
        put(rt, frame.at(8u), any_playing);
        for (u32 row_index = 0u; row_index < 16u; ++row_index) {
            put(rt, frame.at(0xCu), row_index);
            const u32 row = buffer + row_index * 0x70u;
            put(rt, frame.at(0x14u), row_index * 8u);
            u32 playing = 0u;
            put(rt, frame.at(0x10u), playing);
            for (u32 i = 0u; i < 0x70u; ++i) put8(rt, row + i, 0u);
            u32 channel_address = 0x08D73CD4u;
            put(rt, frame.at(0x1Cu), channel_address);
            for (u32 slot = 0u; slot < 8u; ++slot) {
                const u32 channel = 0x08D73CD4u + slot * 0x40u;
                if (word(rt, channel + 0x1Cu) == 0u) continue;
                const u32 flags = word(rt, channel + 0x18u);
                ++playing;
                put(rt, frame.at(0x10u), playing);
                if ((flags & 0x400u) == 0u) {
                    const u32 source = word(rt, channel);
                    if ((flags & 0x100u) != 0u) {
                        if (source != 0u) {
                            call(rt, ctx, 0x08B83B00u, {channel, source, flags, (flags & 0x200u) != 0u ? 0x70u : 0x38u});
                        }
                    } else if (source != 0u) {
                        call(rt, ctx, 0x08B83B24u, {slot, source});
                    }
                }
                call(rt, ctx, 0x08B83B50u, {slot, row});
                channel_address += 0x40u;
                put(rt, frame.at(0x1Cu), channel_address);
            }
            any_playing |= playing;
            put(rt, frame.at(8u), any_playing);
        }
        if (any_playing == 0u) call(rt, ctx, 0x08C7AA10u, {word(rt, 0x08D740E8u), 1u, 0x20u, 0u, 0u});
        call(rt, ctx, 0x08C7ABA0u, {word(rt, output + 4u), 0x8000u, buffer});
        pass ^= 1u;
        put(rt, frame.at(4u), pass);
    }
    call(rt, ctx, 0x08C7ABA0u, {word(rt, output + 4u), 0u, 0u});
    call(rt, ctx, 0x08C7AAA8u, {0u});
    give(ctx, 0u);
}

} // namespace st_08B7E564_r187
} // namespace gt::game

GT_DECOMP(0x08B7E564u, gt::game::st_08B7E564_r187::func_08B7E564, gt::ReturnKind::Word);
GT_DECOMP(0x08B83234u, gt::game::st_08B7E564_r187::func_08B83234, gt::ReturnKind::Word);
