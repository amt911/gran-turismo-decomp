// Structured rewrites of functions from 08B036F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B036F8_r2149 {

using namespace gt::game::structured;

// Measures every candidate pair of object (+0x1C0 byte pairs, count in bits 25-29 of +0x1FC) against the two
// position sources and keeps the nearest one. a1 = target object, t0 = distance output, t1 = vector output,
// t2 = other float output. v0 = chosen pair index or -1.
void func_08B036F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target_object = argument(ctx, 1);
    const u32 source_a = argument(ctx, 2);
    const u32 source_b = argument(ctx, 3);
    const u32 distance_out = argument(ctx, 4);
    const u32 vector_out = argument(ctx, 5);
    const u32 other_out = argument(ctx, 6);
    GuestFrame frame(ctx, 0x100u);
    put(rt, frame.at(0xA4u), target_object);
    put(rt, frame.at(0xA8u), distance_out);
    put(rt, frame.at(0xACu), vector_out);
    put(rt, frame.at(0xB0u), other_out);
    const u32 pairs = object + 0x1C0u;
    const auto candidate_count = [&] { return (word(rt, object + 0x1FCu) >> 25) & 0x1Fu; };
    float best = float_of(0x7F7FFFFFu);
    float best_other = 0.0f;
    put(rt, frame.at(0xA0u), 0xFFFFFFFFu);
    if (candidate_count() != 0u) {
        const u32 first_vec = frame.at(0x48u);
        const u32 scratch = frame.at(0x78u);
        const u32 measured = frame.at(0x6Cu);
        u32 entry = pairs;
        u32 index = 0u;
        for (;;) {
            const u32 point_a = call(rt, ctx, 0x08C45D8Cu, {object + (u8_at(rt, entry) << 4)});
            const u32 point_b = call(rt, ctx, 0x08C45D8Cu, {object + (u8_at(rt, entry + 1u) << 4)});
            const GuestResult sums = call_full(rt, ctx, 0x08BAC270u, {point_b, point_a});
            put(rt, frame.at(0x34u), sums.v0);
            put(rt, frame.at(0x38u), sums.v1);
            put(rt, frame.at(0x90u), sums.v0);
            put(rt, frame.at(0x94u), sums.v1);
            call(rt, ctx, 0x08BAC428u, {first_vec, sums.v0, sums.v1});
            call(rt, ctx, 0x08B03448u, {point_a, first_vec, source_a, source_b, frame.at(0x04u), frame.at(0x08u)});
            const GuestResult part_a = call_full(rt, ctx, 0x08C45EA8u, {first_vec}, {float_at(rt, frame.at(0x04u))});
            put(rt, frame.at(0x24u), part_a.v0);
            put(rt, frame.at(0x28u), part_a.v1);
            put(rt, frame.at(0x90u), part_a.v0);
            put(rt, frame.at(0x94u), part_a.v1);
            const GuestResult shape_a = call_full(rt, ctx, 0x08C498A0u, {point_a, frame.at(0x24u)});
            put(rt, frame.at(0x30u), shape_a.v1);
            put(rt, frame.at(0x2Cu), shape_a.v0);
            put(rt, frame.at(0x90u), shape_a.v0);
            put(rt, frame.at(0x94u), shape_a.v1);
            call(rt, ctx, 0x08BBBECCu, {scratch, word(rt, shape_a.v1), shape_a.v1 + 4u});
            call(rt, ctx, 0x08BAE2FCu, {frame.at(0x54u), shape_a.v0, scratch});
            const GuestResult part_b = call_full(rt, ctx, 0x08C45EA8u, {source_b}, {float_at(rt, frame.at(0x08u))});
            put(rt, frame.at(0x14u), part_b.v0);
            put(rt, frame.at(0x18u), part_b.v1);
            put(rt, frame.at(0x90u), part_b.v0);
            put(rt, frame.at(0x94u), part_b.v1);
            const GuestResult shape_b = call_full(rt, ctx, 0x08C498A0u, {source_a, frame.at(0x14u)});
            put(rt, frame.at(0x20u), shape_b.v1);
            put(rt, frame.at(0x1Cu), shape_b.v0);
            put(rt, frame.at(0x90u), shape_b.v0);
            put(rt, frame.at(0x94u), shape_b.v1);
            call(rt, ctx, 0x08BBBECCu, {scratch, word(rt, shape_b.v1), shape_b.v1 + 4u});
            call(rt, ctx, 0x08BAE2FCu, {frame.at(0x60u), shape_b.v0, scratch});
            const GuestResult joined = call_full(rt, ctx, 0x08BAC270u, {frame.at(0x54u), frame.at(0x60u)});
            put(rt, frame.at(0x0Cu), joined.v0);
            put(rt, frame.at(0x10u), joined.v1);
            put(rt, frame.at(0x90u), joined.v0);
            put(rt, frame.at(0x94u), joined.v1);
            call(rt, ctx, 0x08BAC428u, {measured, joined.v0, joined.v1});
            const float near = call_float(rt, ctx, 0x08BBBEC4u, {word(rt, frame.at(0xA4u)), measured});
            if (!(near <= 0.0f)) {
                const float candidate = call_float(rt, ctx, 0x08BBBEC4u, {measured, measured});
                if (candidate < best) {
                    put(rt, frame.at(0x3Cu), word(rt, frame.at(0x6Cu)));
                    put(rt, frame.at(0x40u), word(rt, frame.at(0x70u)));
                    put(rt, frame.at(0x44u), word(rt, frame.at(0x74u)));
                    best = candidate;
                    best_other = float_at(rt, frame.at(0x08u));
                    put(rt, frame.at(0xA0u), index);
                }
            }
            index += 1u;
            entry += 2u;
            if (index >= candidate_count()) break;
        }
    }
    if (best == 0.0f) {
        put(rt, frame.at(0xA0u), 0xFFFFFFFFu);
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const float root = std::sqrt(best);
    const u32 distance_target = word(rt, frame.at(0xA8u));
    if (distance_target != 0u) put_float(rt, distance_target, root);
    const u32 vector_target = word(rt, frame.at(0xACu));
    u32 other_target = word(rt, frame.at(0xB0u));
    if (vector_target != 0u) {
        const u32 built = call(rt, ctx, 0x08BBBE8Cu, {frame.at(0x3Cu)});
        put(rt, frame.at(0x00u), built);
        call(rt, ctx, 0x08BBBEF8u, {word(rt, frame.at(0xACu)), built});
        other_target = word(rt, frame.at(0xB0u));
    }
    if (other_target != 0u) put_float(rt, other_target, best_other);
    give(ctx, word(rt, frame.at(0xA0u)));
}

// Copies structure a1 into a0: scalar fields, the part at +0x10 via 0x08B09298, the word +0x40, 0xA0 bytes from +0x44,
// 0xC0 bytes from +0xE4 and the word +0x1A8; returns that last word.
void func_08B08B60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 byte_8 = u8_at(rt, source + 8u);
    const u32 word_0 = word(rt, source);
    const u32 word_4 = word(rt, source + 4u);
    const u32 byte_9 = u8_at(rt, source + 9u);
    const u32 byte_a = u8_at(rt, source + 0xAu);
    const u32 word_c = word(rt, source + 0xCu);
    const u32 byte_38 = static_cast<u32>(s8_at(rt, source + 0x38u));
    const u32 byte_39 = static_cast<u32>(s8_at(rt, source + 0x39u));
    const u32 byte_3a = static_cast<u32>(s8_at(rt, source + 0x3Au));
    const u32 half_1a4 = u16_at(rt, source + 0x1A4u);
    const u32 half_3c = static_cast<u32>(s16_at(rt, source + 0x3Cu));
    put8(rt, destination + 8u, byte_8);
    put(rt, destination, word_0);
    put(rt, destination + 4u, word_4);
    put8(rt, destination + 9u, byte_9);
    put8(rt, destination + 0xAu, byte_a);
    put(rt, destination + 0xCu, word_c);
    put8(rt, destination + 0x38u, byte_38);
    put8(rt, destination + 0x39u, byte_39);
    put8(rt, destination + 0x3Au, byte_3a);
    put16(rt, destination + 0x1A4u, half_1a4);
    put16(rt, destination + 0x3Cu, half_3c);
    call(rt, ctx, 0x08B09298u, {destination + 0x10u, source + 0x10u});
    put(rt, destination + 0x40u, word(rt, source + 0x40u));
    for (u32 offset = 0u; offset < 0xA0u; offset += 0x10u) {
        for (u32 part = 0u; part < 4u; ++part)
            put(rt, destination + 0x44u + offset + part * 4u, word(rt, source + 0x44u + offset + part * 4u));
    }
    for (u32 offset = 0u; offset < 0xC0u; offset += 0x10u) {
        for (u32 part = 0u; part < 4u; ++part)
            put(rt, destination + 0xE4u + offset + part * 4u, word(rt, source + 0xE4u + offset + part * 4u));
    }
    const u32 last = word(rt, source + 0x1A8u);
    put(rt, destination + 0x1A8u, last);
    give(ctx, last);
}

// Handles an owner record (kind at +4) for arg: kind 1 calls 0x08B0980C and, when the text at +0x14 matches 0x08B089D4, 0x08B08D30;
// kind 2 resolves arg through 0x08B0980C/0x08B08898 and posts 0x08B30660; other kinds skip straight to the post. In all cases
// 0x08B09538 is called with a 0x20-byte record on the stack. v0 is left by the last call (0 on the early exits).
void func_08B0A1F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 kind = word(rt, owner + 0x4u);
    bool post = false;
    if (kind == 1u) {
        const u32 q = call(rt, ctx, 0x08B0980Cu, {arg});
        const u32 text = word(rt, owner + 0x14u);
        give(ctx, text);
        if (text != 0u) {
            const u32 expected = word(rt, owner + 0x10u);
            const u32 r = call(rt, ctx, 0x08B089D4u, {q});
            if (expected == r) {
                call(rt, ctx, 0x08B08D30u, {q, text});
                post = true;
            }
        }
    } else if (kind == 2u) {
        const u32 q = call(rt, ctx, 0x08B0980Cu, {arg});
        const u32 found = call(rt, ctx, 0x08B08898u, {q});
        if (found != 0u) {
            const u32 service = call(rt, ctx, 0x08B09A04u, {arg});
            const u32 f2 = word(rt, owner + 0x8u);
            const u32 f3 = word(rt, owner + 0xCu);
            const u32 f1 = word(rt, found);
            const u32 r = call(rt, ctx, 0x08B089D4u, {found});
            put(rt, frame.at(0x0u), 0u);
            put(rt, frame.at(0x4u), 0u);
            call(rt, ctx, 0x08B30660u, {service, arg, f2, f3, f1, r, 1u, 1u});
            post = true;
        }
    } else {
        post = true;
    }
    if (post) {
        put(rt, frame.at(0x20u), 0xFFFFFFFFu);
        put(rt, frame.at(0x24u), owner);
        put(rt, frame.at(0x10u), 0x20u);
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x18u), 0u);
        put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x2Cu), 0u);
        call(rt, ctx, 0x08B09538u, {frame.at(0x10u)});
    }
}

// (self, mode, a2, a3): object = 0x08B0A5F0(self, mode ^ 2); when non-null, answers its virtual +0xF0(object, mode == 2 ? a2 : -1, a3)
// (also left in v1), else 0.
void func_08B0A6E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 mode = argument(ctx, 1) ^ 2u;
    const u32 third = argument(ctx, 3);
    const u32 middle = mode == 0u ? argument(ctx, 2) : 0xFFFFFFFFu;
    const u32 object = call(rt, ctx, 0x08B0A5F0u, {argument(ctx, 0), mode});
    u32 answer = 0u;
    if (object != 0u) answer = call_virtual(rt, ctx, object, 0xF0u, {object, middle, third});
    give_pair(ctx, answer, answer);
}

} // namespace st_08B036F8_r2149
} // namespace gt::game

GT_DECOMP(0x08B036F8u, gt::game::st_08B036F8_r2149::func_08B036F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B08B60u, gt::game::st_08B036F8_r2149::func_08B08B60, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A1F0u, gt::game::st_08B036F8_r2149::func_08B0A1F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A6E0u, gt::game::st_08B036F8_r2149::func_08B0A6E0, gt::ReturnKind::Word);
