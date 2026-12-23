// Structured rewrites of functions from 08B71DC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B71DC8 {

using namespace gt::game::structured;

namespace {

// Rounds a significand to nearest-even on its low byte, before the caller drops those 8 bits.
static u64 round_low_byte_427(u64 value) {
    if ((value & 0xFFu) != 0x80u) return value + 0x7Fu;
    return (value & 0x100u) != 0u ? value + 0x80u : value;
}

// Gives the two words of an IEEE double from its sign, biased exponent, high fraction bits and low word.
static void give_double_427(AllegrexContext &ctx, u32 sign, u32 exponent, u32 fraction, u32 low) {
    u32 high = with_bit_field(0u, fraction, 0u, 20u);
    high = with_bit_field(high, exponent, 20u, 11u);
    high = with_bit_field(high, sign, 31u, 1u);
    give_pair(ctx, low, high);
}

// The function that converts a selector code 0, 1 or 2; 0 for any other code, which stays as it is.
static u32 selector_converter_427(u32 code) {
    if (code == 0u) return 0x08C7A910u;
    if (code == 1u) return 0x08C7A918u;
    if (code == 2u) return 0x08C7A920u;
    return 0u;
}

} // namespace

// Converts the double (low, high) to a 32-bit integer, saturating. 0x08B72314 unpacks it into class, sign, exponent and
// a 64-bit mantissa; classes below 3 and negative exponents give 0.
void func_08B71DC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), high);
    call(rt, ctx, 0x08B72314u, {frame.at(0u), frame.at(8u)});
    const u32 kind = word(rt, frame.at(8u));
    if (kind == 2u || kind < 2u) {
        give(ctx, 0u);
        return;
    }
    const s32 exponent = s32_at(rt, frame.at(0x10u));
    if (kind != 4u) {
        if (exponent < 0) {
            give(ctx, 0u);
            return;
        }
        if (exponent < 31) {
            const u64 mantissa = static_cast<u64>(word(rt, frame.at(0x1Cu))) << 32 | word(rt, frame.at(0x18u));
            const u32 shift = 60u - static_cast<u32>(exponent);
            const u32 magnitude = static_cast<u32>(mantissa >> (shift & 63u));
            give(ctx, word(rt, frame.at(0xCu)) != 0u ? 0u - magnitude : magnitude);
            return;
        }
    }
    give(ctx, word(rt, frame.at(0xCu)) != 0u ? 0x80000000u : 0x7FFFFFFFu);
}

// Unpacks the float at `source` into `out`: +0 class (0 NaN with bit 20 set, 1 NaN without it, 2 zero, 3 finite,
// 4 infinity), +4 sign, +8 unbiased exponent, +0xC mantissa (denormals are normalised).
void func_08B71F2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 bits = word(rt, source);
    put(rt, out + 4u, bits >> 31);
    const u32 exponent_field = bit_field(bits, 23u, 8u);
    const u32 fraction = with_bit_field(bits, 0u, 23u, 9u);
    if (exponent_field == 0u) {
        if (fraction == 0u) {
            put(rt, out, 2u);
            give(ctx, 2u);
            return;
        }
        u32 mantissa = fraction << 7;
        s32 exponent = -126;
        put(rt, out + 8u, static_cast<u32>(exponent));
        put(rt, out, 3u);
        if (0x3FFFFFFFu < mantissa) {
            give(ctx, static_cast<u32>(exponent));
        } else {
            do {
                mantissa <<= 1;
                --exponent;
            } while (!(0x3FFFFFFFu < mantissa));
            put(rt, out + 8u, static_cast<u32>(exponent));
            give(ctx, 1u);
        }
        put(rt, out + 0xCu, mantissa);
        return;
    }
    if (exponent_field != 0xFFu) {
        put(rt, out + 0xCu, fraction << 7 | 0x40000000u);
        put(rt, out + 8u, exponent_field - 127u);
        put(rt, out, 3u);
        give(ctx, 3u);
        return;
    }
    if (fraction == 0u) {
        put(rt, out, 4u);
        give(ctx, 4u);
        return;
    }
    const u32 quiet = fraction & 0x00100000u;
    if (quiet == 0u) {
        put(rt, out, 1u);
        give(ctx, 1u);
    } else {
        put(rt, out, 0u);
        give(ctx, quiet);
    }
    put(rt, out + 0xCu, fraction);
}

// Packs the unpacked number at `record` (+0 class, +4 sign, +8 exponent, +0x10 64-bit significand) into an IEEE double
// (v0 low word, v1 high word): classes 0-1 NaN, 2 zero, 4 infinity, else rounded, with denormals.
void func_08B72030(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 kind = word(rt, record);
    const u32 low = word(rt, record + 0x10u);
    const u32 high = word(rt, record + 0x14u);
    const u32 sign = word(rt, record + 4u);
    if (kind < 2u) {
        give_double_427(ctx, sign, 0x7FFu, high | 0x7FFFFu, 0xFFFFFFFFu);
        return;
    }
    if (kind == 4u) {
        give_double_427(ctx, sign, 0x7FFu, 0u, 0u);
        return;
    }
    if (kind == 2u || (low | high) == 0u) {
        give_double_427(ctx, sign, 0u, 0u, 0u);
        return;
    }
    const s32 exponent = s32_at(rt, record + 8u);
    u64 significand = static_cast<u64>(high) << 32 | low;
    if (exponent >= -0x3FE) {
        if (exponent >= 0x400) {
            give_double_427(ctx, sign, 0x7FFu, 0u, 0u);
            return;
        }
        u32 biased = static_cast<u32>(exponent) + 0x3FFu;
        significand = round_low_byte_427(significand);
        if (0x1FFFFFFFu < static_cast<u32>(significand >> 32)) {
            significand >>= 1;
            biased = static_cast<u32>(exponent) + 0x400u;
        }
        const u32 upper = static_cast<u32>(significand >> 32);
        give_double_427(ctx, sign, biased, upper >> 8, upper << 24 | static_cast<u32>(significand) >> 8);
        return;
    }
    // Below the normal range: shifted right into a denormal, keeping a sticky bit for what falls off.
    const u32 shift = static_cast<u32>(-0x3FE) - static_cast<u32>(exponent);
    if (signed_of(shift) < 0x39) {
        const u64 dropped = significand & ((u64{1} << (shift & 63u)) - 1u);
        significand = significand >> (shift & 63u) | (dropped != 0u ? 1u : 0u);
    } else {
        significand = 0u;
    }
    significand = round_low_byte_427(significand);
    const u32 upper = static_cast<u32>(significand >> 32);
    give_double_427(ctx, sign, 0x0FFFFFFFu < upper ? 1u : 0u, upper >> 8, upper << 24 | static_cast<u32>(significand) >> 8);
}

// Stores `value` through the pointer in table[index] when index is below 0x133 and its kind byte at 0x08D72BB4 is 4;
// anything else goes to 0x08B77B04 and then runs on into 0x08B72A14.
void func_08B729C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 first = table;
    if (index < 0x133) {
        first = u8_at(rt, 0x08D72BB4u + static_cast<u32>(index));
        const u32 slot = word(rt, table + static_cast<u32>(index) * 4u);
        if (first == 4u) {
            put(rt, slot, value);
            give(ctx, 4u);
            return;
        }
    }
    call(rt, ctx, 0x08B77B04u, {first, static_cast<u32>(index), value, table});
    call(rt, ctx, 0x08B72A14u);
}

// Looks up a word of `object` by the high bits of a selector byte: 0x20 gives +4, 0x30 gives +8, 0x00, 0x10, 0x50 and
// selector 0xFF give 0; the other kinds go to 0x08B77B04 twice and then give +8.
void func_08B75EDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0) & 0xFFu;
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (selector == 0xFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 kind = selector & 0x70u;
    if (kind == 0x20u) {
        give(ctx, word(rt, object + 4u));
    } else if (kind < 0x21u || kind == 0x50u) {
        give(ctx, 0u);
    } else {
        if (kind != 0x30u) {
            // The second call gets a1 as the first one left it.
            const GuestResult result = call_full(rt, ctx, 0x08B77B04u, {kind, object});
            call(rt, ctx, 0x08B77B04u, {kind, result.a1});
        }
        give(ctx, word(rt, object + 8u));
    }
}

// Compares the keys that 0x08B75DA0 reads from two entries (`left` + 8, `right` + 8) under the sequence selected by
// bits 3-10 of self+0x10: 1 when the right key is below the left one, -1 when above, 0 when equal.
void func_08B760A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 left = argument(ctx, 1);
    const u32 right = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 column = call(rt, ctx, 0x08B75EDCu, {bit_field(word(rt, self + 0x10u), 3u, 8u), self});
    call(rt, ctx, 0x08B75DA0u, {bit_field(word(rt, self + 0x10u), 3u, 8u), column, left + 8u, frame.at(0u)});
    call(rt, ctx, 0x08B75DA0u, {bit_field(word(rt, self + 0x10u), 3u, 8u), column, right + 8u, frame.at(4u)});
    const u32 left_key = word(rt, frame.at(0u));
    const u32 right_key = word(rt, frame.at(4u));
    if (right_key < left_key) {
        give(ctx, 1u);
    } else if (left_key < right_key) {
        give(ctx, 0xFFFFFFFFu);
    } else {
        give(ctx, 0u);
    }
}

// Heap sort of the words at record+8 (their count at record+4); 0x08B76150(first, second, items, root, count) sifts
// one entry down, `first` and `second` being passed through to it.
void func_08B76274(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 record = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 count = word(rt, record + 4u);
    const u32 half = count >> 1;
    const u32 items = record + 8u;
    for (s32 root = signed_of(half - 1u); root >= 0; --root) {
        call(rt, ctx, 0x08B76150u, {first, second, items, static_cast<u32>(root), count});
    }
    const u32 remaining = count - 1u;
    give(ctx, remaining * 4u);
    if (signed_of(remaining) <= 0) return;
    u32 last = items + remaining * 4u;
    for (u32 done = 0u; done != remaining; ++done, last -= 4u) {
        const u32 bottom = word(rt, last);
        const u32 top = word(rt, items);
        put(rt, items, bottom);
        put(rt, last, top);
        give(ctx, bottom);
        call(rt, ctx, 0x08B76150u, {first, second, items, 0u, remaining - done});
    }
}

// Allocates 0x18 bytes and hands them, with `object`, to 0x08B76904.
void func_08B76910(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 block;
    {
        GuestFrame frame(ctx, 0x10u);
        block = call(rt, ctx, guest::malloc, {0x18u});
    }
    tail_call(ctx, 0x08B76904u, {object, block});
}

// Converts the codes `code` and `mode` through their selectors and passes them with the sign-extended 64-bit `value`
// to 0x08C7A880; a negative converted code answers -9.
void func_08B77524(Runtime &rt, AllegrexContext &ctx) {
    u32 code = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    // What a1 holds during all the calls.
    const u32 second = code == 1u ? value : 2u;
    if (const u32 converter = selector_converter_427(code); converter != 0u) {
        code = call(rt, ctx, converter, {code, second});
    }
    if (signed_of(code) < 0) {
        give(ctx, static_cast<u32>(-9));
        return;
    }
    if (const u32 converter = selector_converter_427(code); converter != 0u) {
        code = call(rt, ctx, converter, {code, second, 1u});
    }
    call(rt, ctx, 0x08C7A880u, {code, second, value, static_cast<u32>(signed_of(value) >> 31), mode});
}

// Appends `value` to the thread record's block list with interrupts suspended; a full block (0x20 entries) gets a new
// one in front. Returns 0, or -1 when the new block cannot be allocated.
void func_08B77B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 interrupts = call(rt, ctx, 0x08C7A888u);
    const u32 record = call(rt, ctx, 0x08B79E68u);
    u32 block = word(rt, record + 0x148u);
    if (block == 0u) {
        block = record + 0x14Cu;
        put(rt, record + 0x148u, block);
    }
    u32 count = word(rt, block + 4u);
    if (signed_of(count) >= 0x20) {
        call(rt, ctx, 0x08C7A8A8u, {interrupts});
        block = call(rt, ctx, guest::malloc_r, {record, 0x10Cu});
        if (block == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        interrupts = call(rt, ctx, 0x08C7A888u);
        const u32 head = word(rt, record + 0x148u);
        put(rt, block + 4u, 0u);
        put(rt, block, head);
        put(rt, block + 0x108u, 0u);
        put(rt, record + 0x148u, block);
        count = 0u;
    }
    put(rt, block + count * 4u + 8u, value);
    put(rt, block + 4u, count + 1u);
    call(rt, ctx, 0x08C7A8A8u, {interrupts});
    give(ctx, 0u);
}

// Makes a record for `object`: 0x08B785BC(object, name, &flags) gives its index and 0x08B784B0 the record, which gets
// the index (bit 8 when flag 8 is set), `id` and four method pointers. Returns the record or 0.
void func_08B77F84(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 id = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 index = call(rt, ctx, 0x08B785BCu, {object, name, frame.at(0u)});
    if (index == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 record = call(rt, ctx, 0x08B784B0u, {object});
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 type = static_cast<u32>(static_cast<s32>(static_cast<s16>(index)));
    put16(rt, record + 0xCu, type);
    if ((word(rt, frame.at(0u)) & 8u) != 0u) put16(rt, record + 0xCu, type | 0x100u);
    put(rt, record + 0x20u, 0x08B7B6F0u);
    put(rt, record + 0x24u, 0x08B7B780u);
    put16(rt, record + 0xEu, id);
    put(rt, record + 0x28u, 0x08B7B804u);
    put(rt, record + 0x2Cu, 0x08B7B898u);
    put(rt, record + 0x1Cu, record);
    give(ctx, record);
}

// Opens an entry of `object`: flags from 0x08B785BC, an entry from 0x08B784B0, a handle from 0x08B7A2C8 (mode 0x1B6);
// flag 0x100 also runs 0x08B789A4. Returns the entry, or 0 when any step fails.
void func_08B7865C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 path = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 flags = call(rt, ctx, 0x08B785BCu, {object, name, frame.at(0u)});
    if (flags == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x08B784B0u, {object});
    if (entry == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 handle = call(rt, ctx, 0x08B7A2C8u, {object, path, word(rt, frame.at(0u)), 0x1B6u});
    if (signed_of(handle) < 0) {
        put16(rt, entry + 0xCu, 0u);
        give(ctx, 0u);
        return;
    }
    put16(rt, entry + 0xEu, handle);
    put(rt, entry + 0x20u, 0x08B7B6F0u);
    put(rt, entry + 0x24u, 0x08B7B780u);
    put(rt, entry + 0x28u, 0x08B7B804u);
    put(rt, entry + 0x2Cu, 0x08B7B898u);
    put16(rt, entry + 0xCu, flags);
    put(rt, entry + 0x1Cu, entry);
    if ((flags & 0x100u) != 0u) call(rt, ctx, 0x08B789A4u, {object, entry, 0u, 2u});
    give(ctx, entry);
}

} // namespace st_08B71DC8
} // namespace gt::game

GT_DECOMP(0x08B71DC8u, gt::game::st_08B71DC8::func_08B71DC8, gt::ReturnKind::Word);
GT_DECOMP(0x08B71F2Cu, gt::game::st_08B71DC8::func_08B71F2C, gt::ReturnKind::Word);
GT_DECOMP(0x08B72030u, gt::game::st_08B71DC8::func_08B72030, gt::ReturnKind::Word);
GT_DECOMP(0x08B729C4u, gt::game::st_08B71DC8::func_08B729C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B75EDCu, gt::game::st_08B71DC8::func_08B75EDC, gt::ReturnKind::Word);
GT_DECOMP(0x08B760A8u, gt::game::st_08B71DC8::func_08B760A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B76274u, gt::game::st_08B71DC8::func_08B76274, gt::ReturnKind::Word);
GT_DECOMP(0x08B76910u, gt::game::st_08B71DC8::func_08B76910, gt::ReturnKind::Word);
GT_DECOMP(0x08B77524u, gt::game::st_08B71DC8::func_08B77524, gt::ReturnKind::Word);
GT_DECOMP(0x08B77B1Cu, gt::game::st_08B71DC8::func_08B77B1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B77F84u, gt::game::st_08B71DC8::func_08B77F84, gt::ReturnKind::Word);
GT_DECOMP(0x08B7865Cu, gt::game::st_08B71DC8::func_08B7865C, gt::ReturnKind::Word);
