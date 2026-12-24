// Structured rewrites of functions from 08B6D284 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6D284 {

using namespace gt::game::structured;

// Soft-float polynomial in x^2 for the double x = a1:a0 and y = a3:a2, flag t0, through the helpers 0x08B71394 (product),
// 0x08B712B0 (sum) and 0x08B71328 (difference) with the constants at 0x08CB68A0..0x08CB68D4. When |x| <= 0x3E3FFFFF in
// the high word and 0x08B71DC8(x, y) answers 0, the result is x. With t0 set: x + (square*(y/2 + cube*poly) - cube*c8);
// otherwise x - cube*(square*poly + c8). Result pair in v1:v0.
void func_08B6D284(Runtime &rt, AllegrexContext &ctx) {
    const u32 x_low = argument(ctx, 0), x_high = argument(ctx, 1);
    const u32 y_low = argument(ctx, 2), y_high = argument(ctx, 3);
    const u32 use_y = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(8u), y_low);
    put(rt, frame.at(0xCu), y_high);
    if (signed_of(0x3E3FFFFFu) >= signed_of(x_high & 0x7FFFFFFFu)) {
        if (call(rt, ctx, 0x08B71DC8u, {x_low, x_high, y_low, y_high}) == 0u) {
            give_pair(ctx, x_low, x_high);
            return;
        }
    }
    const u32 square_low = call(rt, ctx, 0x08B71394u, {x_low, x_high, x_low, x_high});
    const u32 square_high = given_high(ctx);
    const u32 cube_low = call(rt, ctx, 0x08B71394u, {x_low, x_high, square_low, square_high});
    const u32 cube_high = given_high(ctx);
    put(rt, frame.at(0u), cube_low);
    put(rt, frame.at(4u), cube_high);
    u32 poly_low = call(rt, ctx, 0x08B71394u,
                        {square_low, square_high, word(rt, 0x08CB68A0u), word(rt, 0x08CB68A4u)});
    u32 poly_high = given_high(ctx);
    const u32 c8a8_low = word(rt, 0x08CB68A8u), c8a8_high = word(rt, 0x08CB68ACu);
    const u32 sum_low = call(rt, ctx, 0x08B712B0u, {poly_low, poly_high, c8a8_low, c8a8_high});
    const u32 sum_high = given_high(ctx);
    poly_low = call(rt, ctx, 0x08B71394u, {square_low, square_high, sum_low, sum_high});
    poly_high = given_high(ctx);
    const u32 c8b0_low = word(rt, 0x08CB68B0u), c8b0_high = word(rt, 0x08CB68B4u);
    const u32 diff1_low = call(rt, ctx, 0x08B71328u, {poly_low, poly_high, c8b0_low, c8b0_high});
    const u32 diff1_high = given_high(ctx);
    poly_low = call(rt, ctx, 0x08B71394u, {square_low, square_high, diff1_low, diff1_high});
    poly_high = given_high(ctx);
    const u32 c8b8_low = word(rt, 0x08CB68B8u), c8b8_high = word(rt, 0x08CB68BCu);
    const u32 sum2_low = call(rt, ctx, 0x08B712B0u, {poly_low, poly_high, c8b8_low, c8b8_high});
    const u32 sum2_high = given_high(ctx);
    poly_low = call(rt, ctx, 0x08B71394u, {square_low, square_high, sum2_low, sum2_high});
    poly_high = given_high(ctx);
    const u32 c8c0_low = word(rt, 0x08CB68C0u), c8c0_high = word(rt, 0x08CB68C4u);
    poly_low = call(rt, ctx, 0x08B71328u, {poly_low, poly_high, c8c0_low, c8c0_high});
    poly_high = given_high(ctx);
    if (use_y != 0u) {
        const u32 half_low = call(rt, ctx, 0x08B71394u, {y_low, y_high, word(rt, 0x08CB68D0u), word(rt, 0x08CB68D4u)});
        const u32 half_high = given_high(ctx);
        const u32 term_low = call(rt, ctx, 0x08B71394u, {cube_low, cube_high, poly_low, poly_high});
        const u32 term_high = given_high(ctx);
        const u32 mixed_low = call(rt, ctx, 0x08B712B0u, {half_low, half_high, term_low, term_high});
        const u32 mixed_high = given_high(ctx);
        const u32 square_mixed_low = call(rt, ctx, 0x08B71394u, {square_low, square_high, mixed_low, mixed_high});
        const u32 square_mixed_high = given_high(ctx);
        const u32 added_low = call(rt, ctx, 0x08B712B0u, {square_mixed_low, square_mixed_high, y_low, y_high});
        const u32 added_high = given_high(ctx);
        const u32 scaled_low = call(rt, ctx, 0x08B71394u,
                                    {cube_low, cube_high, word(rt, 0x08CB68C8u), word(rt, 0x08CB68CCu)});
        const u32 scaled_high = given_high(ctx);
        const u32 correction_low = call(rt, ctx, 0x08B71328u, {added_low, added_high, scaled_low, scaled_high});
        const u32 correction_high = given_high(ctx);
        const u32 result_low = call(rt, ctx, 0x08B712B0u, {x_low, x_high, correction_low, correction_high});
        const u32 result_high = given_high(ctx);
        give_pair(ctx, result_low, result_high);
    } else {
        const u32 square_poly_low = call(rt, ctx, 0x08B71394u, {square_low, square_high, poly_low, poly_high});
        const u32 square_poly_high = given_high(ctx);
        const u32 with_c8_low = call(rt, ctx, 0x08B712B0u,
                                     {square_poly_low, square_poly_high, word(rt, 0x08CB68C8u), word(rt, 0x08CB68CCu)});
        const u32 with_c8_high = given_high(ctx);
        const u32 correction_low = call(rt, ctx, 0x08B71394u, {cube_low, cube_high, with_c8_low, with_c8_high});
        const u32 correction_high = given_high(ctx);
        const u32 result_low = call(rt, ctx, 0x08B71328u, {x_low, x_high, correction_low, correction_high});
        const u32 result_high = given_high(ctx);
        give_pair(ctx, result_low, result_high);
    }
}

// Copies each non-null, different field of the holder's block table into the scene's (306 entries, sizes in the byte table
// 0x08D72BB4). a0 = scene, a1 = holder. Returns 0 if the scene's +0x74 is set, else **holder+0x74 - scene+0x4CC + holder+0x4E4.
void func_08B73D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 scene = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 sizes = 0x08D72BB4u;
    const u32 sizes_end = 0x08D72CE6u;
    if (word(rt, holder + 0x74u) == 0u) {
        const u32 kind = u8_at(rt, sizes + 0x1Du);
        const u32 value = word(rt, holder + 0x4CCu);
        if (kind != 4u) {
            give(ctx, 4u);
            call(rt, ctx, 0x08B77B04u, {value});
            return;
        }
        put(rt, frame.at(0u), value);
        put(rt, holder + 0x74u, frame.at(0u));
    }
    u32 target = scene;
    u32 source = holder;
    for (u32 size = sizes; size != sizes_end; ++size) {
        const u32 from = word(rt, source);
        const u32 to = word(rt, target);
        if (from != 0u && to != 0u && to != from) call(rt, ctx, guest::memcpy, {to, from, u8_at(rt, size)});
        target += 4u;
        source += 4u;
    }
    if (word(rt, scene + 0x74u) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 kind = u8_at(rt, sizes + 0x1Du);
    const u32 field = word(rt, holder + 0x74u);
    if (kind != 4u) {
        give(ctx, 4u);
        call(rt, ctx, 0x08B77B04u, {field});
        return;
    }
    const u32 offset = word(rt, field) - word(rt, scene + 0x4CCu);
    give(ctx, offset + word(rt, holder + 0x4E4u));
}

// Looks up a word of `object` by the high bits of a selector byte: 0x20 gives +4, 0x30 gives +8, 0x00/0x10/0x50 and 0xFF give 0;
// the other kinds (0x40, 0x60, 0x70) call 0x08B77B04(kind, object) and read +8 from the object it returns in a1.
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
        return;
    }
    if (kind == 0x30u) {
        give(ctx, word(rt, object + 8u));
        return;
    }
    if (kind < 0x21u) {
        give(ctx, 0u);
        return;
    }
    if (kind == 0x50u) {
        give(ctx, 0u);
        return;
    }
    const GuestResult first = call_full(rt, ctx, 0x08B77B04u, {kind, object});
    if (kind == 0x10u) {
        give(ctx, 0u);
        return;
    }
    const GuestResult second = call_full(rt, ctx, 0x08B77B04u, {kind, first.a1});
    give(ctx, word(rt, second.a1 + 8u));
}

// Walks the list at reent+0x148 (from 0x08B79E68): each block has a count at +4 and count handlers at +8+4i with their argument
// words at +0x88+4i and a present bitmask at +0x108; handler i is called (status, word) when its bit (from the top) is set, else
// (status) alone, with v0 = index. Then calls 0x08B77654(status).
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
        s32 bit = 1 << (static_cast<u32>(index) & 31u);
        for (s32 done = 0; done != count;) {
            const u32 handler = word(rt, slot);
            if ((word(rt, arguments + 0x80u) & static_cast<u32>(bit)) != 0u) {
                (void)call(rt, ctx, handler, {status, word(rt, argument_slot)});
            } else {
                (void)call(rt, ctx, handler);
            }
            ++done;
            bit >>= 1;
            slot -= 4u;
            argument_slot -= 4u;
        }
    }
    (void)call(rt, ctx, 0x08B77654u, {status});
}

// Advances the 64-bit LCG state at self + 0xA8 (multiplier 0x5851F42D4C957F2D, +1) and returns the new high word with bit 31
// cleared; self comes from 0x08B796C4, called before, after and once more to read the high word back.
void func_08B7AD4C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B796C4u);
    const u32 self = call(rt, ctx, 0x08B796C4u);
    const u32 low = word(rt, self + 0xA8u);
    const u32 high = word(rt, self + 0xACu);
    const u64 product = static_cast<u64>(low) * 0x4C957F2Du;
    const u32 product_low = static_cast<u32>(product);
    const u32 product_high = static_cast<u32>(product >> 32);
    const u32 next_low = product_low + 1u;
    const u32 carry = next_low < product_low ? 1u : 0u;
    const u32 accumulated = product_high + low * 0x5851F42Du + high * 0x4C957F2Du;
    const u32 next_high = carry + accumulated;
    put(rt, self + 0xA8u, next_low);
    put(rt, self + 0xACu, next_high);
    call(rt, ctx, 0x08B796C4u, {next_low, next_high, carry, product_high, accumulated, 0x4C957F2Du, low, high});
    const u32 high_now = word(rt, given(ctx) + 0xACu);
    give(ctx, high_now & 0x7FFFFFFFu);
}

// newlib __srefill(fp): ensures reent (0x08B796C4/0x08B78430), then refills the read buffer: EOF/not-readable flags give -1,
// a write stream is flushed (0x08B7807C) and switched to reading, a pending ungetc buffer is freed (0x08B354A4), the buffer is
// made (0x08B797F0) if missing, line/unbuffered streams flush the others (0x08B794F4) and the read hook (+0x20) fills it.
void func_08B7B0CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 fp = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 reent = call(rt, ctx, 0x08B796C4u);
    if (word(rt, reent + 0x38u) == 0u) {
        const u32 again = call(rt, ctx, 0x08B796C4u);
        call(rt, ctx, 0x08B78430u, {again});
    }
    const u32 flags = u16_at(rt, fp + 0xCu);
    put(rt, fp + 0x4u, 0u);
    if ((flags & 0x20u) != 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if ((flags & 0x4u) != 0u) {
        const u32 ungetc = word(rt, fp + 0x30u);
        if (ungetc != 0u) {
            if (ungetc != fp + 0x40u) {
                const u32 owner = call(rt, ctx, 0x08B796C4u);
                call(rt, ctx, 0x08B354A4u, {owner, word(rt, fp + 0x30u)});
            }
            const u32 saved_count = word(rt, fp + 0x3Cu);
            put(rt, fp + 0x30u, 0u);
            put(rt, fp + 0x4u, saved_count);
            if (saved_count != 0u) {
                put(rt, fp + 0x0u, word(rt, fp + 0x38u));
                give(ctx, 0u);
                return;
            }
        }
    } else {
        if ((flags & 0x10u) == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        if ((flags & 0x8u) != 0u) {
            if (call(rt, ctx, 0x08B7807Cu, {fp}) != 0u) {
                give(ctx, 0xFFFFFFFFu);
                return;
            }
            const u32 now = u16_at(rt, fp + 0xCu);
            put(rt, fp + 0x8u, 0u);
            const u32 cleared = now & ~0x8u;
            put16(rt, fp + 0xCu, cleared);
            put(rt, fp + 0x18u, 0u);
            put16(rt, fp + 0xCu, cleared | 0x4u);
        } else {
            put16(rt, fp + 0xCu, flags | 0x4u);
        }
    }
    if (word(rt, fp + 0x10u) == 0u) call(rt, ctx, 0x08B797F0u, {fp});
    if ((u16_at(rt, fp + 0xCu) & 0x3u) != 0u) {
        call(rt, ctx, 0x08B794F4u, {word(rt, 0x08CE0E60u), 0x08B7B0A8u});
    }
    const u32 base = word(rt, fp + 0x10u);
    put(rt, fp + 0x0u, base);
    const u32 hook = word(rt, fp + 0x20u);
    const u32 got = call_pointer(rt, ctx, hook, {word(rt, fp + 0x1Cu), base, word(rt, fp + 0x14u)});
    put(rt, fp + 0x4u, got);
    u32 bits = static_cast<u32>(s16_at(rt, fp + 0xCu)) & ~0x2000u;
    put16(rt, fp + 0xCu, bits);
    if (static_cast<s32>(got) > 0) {
        give(ctx, 0u);
        return;
    }
    if (got != 0u) {
        bits |= 0x40u;
        put16(rt, fp + 0xCu, bits);
        put(rt, fp + 0x4u, 0u);
    } else {
        bits |= 0x20u;
        put16(rt, fp + 0xCu, bits);
    }
    give(ctx, 0xFFFFFFFFu);
}

} // namespace st_08B6D284
} // namespace gt::game

GT_DECOMP(0x08B6D284u, gt::game::st_08B6D284::func_08B6D284, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B73D9Cu, gt::game::st_08B6D284::func_08B73D9C, gt::ReturnKind::Word);
GT_DECOMP(0x08B75EDCu, gt::game::st_08B6D284::func_08B75EDC, gt::ReturnKind::Word);
GT_DECOMP(0x08B77D5Cu, gt::game::st_08B6D284::func_08B77D5C, gt::ReturnKind::Void);
GT_DECOMP(0x08B7AD4Cu, gt::game::st_08B6D284::func_08B7AD4C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7B0CCu, gt::game::st_08B6D284::func_08B7B0CC, gt::ReturnKind::Word);
