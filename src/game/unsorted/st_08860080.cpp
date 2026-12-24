// Structured rewrites of functions from 08860080 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08860080 {

using namespace gt::game::structured;

// Rebuilds the halfword entry list at object + 0x3E7C (a0 = object, a1 = flags). Bit 0 of the flags picks the record
// (word +0x3E78, complemented when set) and whether preferred entries go first, sorted by their 64-bit key (+0x20); bit 1
// reverses the list. v0 is 0, or with bit 1 the last halfword swapped (the length when there is nothing to swap).
void func_08860080(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flags = argument(ctx, 1);
    GuestVarFrame frame(ctx, 0x50u);
    const bool primary = (flags & 1u) == 0u;
    const u32 reverse = bit_field(flags, 1u, 1u);
    const u32 side = primary ? word(rt, object + 0x3E78u) : word(rt, object + 0x3E78u) ^ 1u;
    const u32 record = object + side * 7224u + 0x608u;
    put(rt, frame.at(4u), reverse);
    const s32 entries = signed_of(call(rt, ctx, 0x088D9F80u, {word(rt, object + 0x5ACu), reverse}));
    const s32 name_count = s16_at(rt, record + 0x1C32u);
    const u32 names = record + 0x1C2Au;
    const u32 list = object + 0x3E7Cu;
    for (u32 i = 0u; i < 4u; ++i) put16(rt, list + i * 2u, 0xFFFFu);
    u32 listed = 0u;

    if (u8_at(rt, record + 0x1C34u) != 0u) {
        // One halfword per entry on the stack: set when the entry is already in the list.
        const u32 used = frame.alloca_bytes(static_cast<u32>(entries) * 2u, 0x1Eu, 4u);
        put(rt, frame.at(8u), used);
        for (s32 i = 0; i < entries; ++i) put16(rt, used + static_cast<u32>(i) * 2u, 0u);

        if (!primary) {
            for (s32 i = 0; i < name_count; ++i) {
                const s32 name = s16_at(rt, names + static_cast<u32>(i) * 2u);
                const u32 answer = call(rt, ctx, 0x088DC90Cu,
                                        {word(rt, object + 0x5ACu), static_cast<u32>(name), names});
                if (answer == 1u) {
                    put16(rt, used + static_cast<u32>(name) * 2u, answer);
                    put16(rt, list + listed * 2u, static_cast<u32>(name));
                    ++listed;
                }
            }
        } else {
            const s32 preferred_count = s16_at(rt, record + 0x1C28u);
            put(rt, frame.at(0u), static_cast<u32>(preferred_count));
            if (preferred_count > 0) {
                for (s32 i = 0; i < preferred_count; ++i) {
                    const s32 index = s16_at(rt, record + 0x1C20u + static_cast<u32>(i) * 2u);
                    const u32 answer = call(rt, ctx, 0x088DC90Cu,
                                            {word(rt, object + 0x5ACu), static_cast<u32>(index), names});
                    const u32 entry = record + static_cast<u32>(index) * 168u;
                    if (answer == 1u && u8_at(rt, entry + 0x102Au) != 0u) {
                        put16(rt, used + static_cast<u32>(index) * 2u, answer);
                        put16(rt, list + static_cast<u32>(i) * 2u, static_cast<u32>(index));  // at the preference's own position
                        ++listed;
                    }
                }
            }
            // Exchange sort by the key at +0x20 of each entry; the byte at +0x1C35 picks the direction.
            const s32 length = signed_of(listed);
            for (s32 outer = 0; outer < length - 1; ++outer) {
                const u32 outer_slot = list + static_cast<u32>(outer) * 2u;
                s32 chosen = s16_at(rt, outer_slot);
                u32 chosen_entry = record + static_cast<u32>(chosen) * 168u + 0x1018u;
                for (s32 inner = outer + 1; inner < length; ++inner) {
                    const u32 inner_slot = list + static_cast<u32>(inner) * 2u;
                    const s32 candidate = s16_at(rt, inner_slot);
                    const u64 chosen_key = static_cast<u64>(word(rt, chosen_entry + 0x24u)) << 32 | word(rt, chosen_entry + 0x20u);
                    const u32 candidate_entry = record + static_cast<u32>(candidate) * 168u + 0x1018u;
                    const u64 candidate_key =
                        static_cast<u64>(word(rt, candidate_entry + 0x24u)) << 32 | word(rt, candidate_entry + 0x20u);
                    const u32 direction = u8_at(rt, record + 0x1C35u);
                    if (candidate_key != chosen_key && direction != (candidate_key < chosen_key ? 1u : 0u)) {
                        put16(rt, inner_slot, static_cast<u32>(chosen));
                        chosen_entry = candidate_entry;
                        chosen = candidate;
                        put16(rt, outer_slot, static_cast<u32>(candidate));
                    }
                }
            }
        }

        // Then every other entry that answers.
        if (entries > 0) {
            u32 slot = list + listed * 2u;
            for (s32 i = 0; i < entries; ++i) {
                const u32 answer = call(rt, ctx, 0x088DC90Cu, {word(rt, object + 0x5ACu), static_cast<u32>(i), names});
                if (answer == 1u && s16_at(rt, used + static_cast<u32>(i) * 2u) == 0) {
                    put16(rt, slot, static_cast<u32>(i));
                    ++listed;
                    slot += 2u;
                }
            }
        }
    } else if (entries > 0) {
        u32 slot = list;
        for (s32 i = 0; i < entries; ++i) {
            const u32 answer = call(rt, ctx, 0x088DC90Cu, {word(rt, object + 0x5ACu), static_cast<u32>(i), names});
            if (answer == 1u) {
                put16(rt, slot, static_cast<u32>(i));
                ++listed;
                slot += 2u;
            }
        }
    }

    if (reverse == 0u) {
        give(ctx, listed >> 31);
        return;
    }
    const s32 half = (static_cast<s32>(listed) + static_cast<s32>(listed >> 31)) >> 1;
    if (half <= 0) {
        give(ctx, listed);
        return;
    }
    u32 front = list;
    u32 back = list + listed * 2u - 2u;
    for (s32 i = 0; i < half; ++i) {
        const u32 back_value = u16_at(rt, back);
        const u32 front_value = u16_at(rt, front);
        put16(rt, back, front_value);
        back -= 2u;
        put16(rt, front, back_value);
        front += 2u;
        give(ctx, front_value);
    }
}

// Clears the halfword count at self+0x7A, then asks word(self+0x48) virtual slot 0x30 about each non-null word at
// 0x08C89A10 and appends the non-negative answers as halfwords at self+0x7C. With self+0x48 null only the count is cleared.
void func_08884EF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    u32 owner = word(rt, self + 0x48u);
    put16(rt, self + 0x7Au, 0u);
    if (owner == 0u) return;
    u32 value = word(rt, 0x08C89A10u);
    put(rt, frame.at(4u), word(rt, 0x08C89A14u));
    put(rt, frame.at(0u), value);
    give(ctx, value);
    if (value != 0u) {
        u32 cursor = frame.at(4u);
        do {
            owner = word(rt, self + 0x48u);
            const s32 result = signed_of(call_virtual(rt, ctx, owner, 0x30u, {owner, value}));
            if (result >= 0) {
                const u32 count = u16_at(rt, self + 0x7Au);
                const u32 slot = self + static_cast<u32>(static_cast<s32>(static_cast<s16>(count)) * 2u) + 0x7Cu;
                put16(rt, slot, static_cast<u32>(result));
                put16(rt, self + 0x7Au, count + 1u);
            }
            value = word(rt, cursor);
            cursor += 4u;
            give(ctx, value);
        } while (value != 0u);
    }
}

// Writes the signed halfword a1 to the bit writer at a0+0x28 through 0x08B1CA60: a 3-bit size class, a 1-bit sign,
// then the magnitude in `width` bits. Returns what the final call returns.
void func_08894CC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 writer = argument(ctx, 0) + 0x28u;
    s32 magnitude = static_cast<s16>(argument(ctx, 1));
    u32 width = 1u;
    {
        GuestFrame frame(ctx, 0x20u);
        u32 negative = 0u;
        if (magnitude < 0) {
            magnitude = static_cast<s16>(0u - static_cast<u32>(magnitude));
            negative = 1u;
        }
        u32 size_class = 0u;
        if (magnitude >= 2) {
            s32 step = 2;
            for (;;) {
                magnitude = static_cast<s16>(static_cast<u32>(magnitude) - static_cast<u32>(step));
                width += 2u;
                step = static_cast<s32>(1u << width);
                if (magnitude < step) break;
            }
            size_class = width >> 1;
        }
        call(rt, ctx, 0x08B1CA60u, {writer, 0u, size_class, 0u, 3u});
        call(rt, ctx, 0x08B1CA60u, {writer, 0u, negative, 0u, 1u});
    }
    tail_call(ctx, 0x08B1CA60u, {writer, 0u, static_cast<u32>(magnitude),
                                 static_cast<u32>(magnitude >> 31), width});
}

} // namespace st_08860080
} // namespace gt::game

GT_DECOMP(0x08860080u, gt::game::st_08860080::func_08860080, gt::ReturnKind::Word);
GT_DECOMP(0x08884EF8u, gt::game::st_08860080::func_08884EF8, gt::ReturnKind::Word);
GT_DECOMP(0x08894CC8u, gt::game::st_08860080::func_08894CC8, gt::ReturnKind::Word);
