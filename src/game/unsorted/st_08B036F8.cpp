// Structured rewrites of functions from 08B036F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B036F8 {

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

// a0 = pointer to an object o: resets each full table (count word equals the element count between begin and end:
// 240-byte elements at [o+0, o+4) vs o+0x10, 8-byte at [o+0x44, o+0x48) vs o+0x54, 84-byte at [o+0x60, o+0x64) vs
// o+0x70 and 6-byte at [o+0x7C, o+0x80) vs o+0x8C), writing 0xFFFF at group+2 and group+0, 0 at group+4, then
// calls the table's callee: 0x08C49A28, 0x08C49B00, 0x08C49C28, and 0x08C49D08 as a tail call for the last.
void func_08B03A48(Runtime &rt, AllegrexContext &ctx) {
    const u32 pointer = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, pointer);
        const s32 first_bytes = signed_of(word(rt, object + 4u) - word(rt, object));
        const u32 first_count = static_cast<u32>(first_bytes >> 4) * 0xEEEEEEEFu;
        if (word(rt, object + 0x10u) == first_count) {
            put16(rt, object + 0xEu, 0xFFFFu);
            put(rt, object + 0x10u, 0u);
            put16(rt, object + 0xCu, 0xFFFFu);
            call(rt, ctx, 0x08C49A28u, {object, word(rt, object), word(rt, object + 4u), 0xFFFFFFFFu});
        }
        const s32 second_bytes = signed_of(word(rt, object + 0x48u) - word(rt, object + 0x44u));
        if (word(rt, object + 0x54u) == static_cast<u32>(second_bytes >> 3)) {
            put16(rt, object + 0x52u, 0xFFFFu);
            put(rt, object + 0x54u, 0u);
            put16(rt, object + 0x50u, 0xFFFFu);
            call(rt, ctx, 0x08C49B00u, {object + 0x44u, word(rt, object + 0x44u), word(rt, object + 0x48u), object + 0x50u, 0xFFFFFFFFu});
        }
        const s32 third_bytes = signed_of(word(rt, object + 0x64u) - word(rt, object + 0x60u));
        const u32 third_count = static_cast<u32>(third_bytes >> 2) * 0x3CF3CF3Du;
        if (word(rt, object + 0x70u) == third_count) {
            put16(rt, object + 0x6Eu, 0xFFFFu);
            put(rt, object + 0x70u, 0u);
            put16(rt, object + 0x6Cu, 0xFFFFu);
            call(rt, ctx, 0x08C49C28u, {object + 0x60u, word(rt, object + 0x60u), word(rt, object + 0x64u), 0xFFFFFFFFu});
        }
        const s32 fourth_bytes = signed_of(word(rt, object + 0x80u) - word(rt, object + 0x7Cu));
        const u32 fourth_count = static_cast<u32>(fourth_bytes >> 1) * 0xAAAAAAABu;
        if (word(rt, object + 0x8Cu) == fourth_count) {
            put16(rt, object + 0x8Au, 0xFFFFu);
            put(rt, object + 0x8Cu, 0u);
            put16(rt, object + 0x88u, 0xFFFFu);
            give(ctx, 0xAAAAAAABu);  // v0 still holds the count multiplier
            tail_call(ctx, 0x08C49D08u, {object + 0x7Cu, word(rt, object + 0x7Cu), word(rt, object + 0x80u), 0xFFFFFFFFu});
            return;
        }
        give(ctx, 0xAAAAAAABu);  // the failed fourth test leaves the multiplier in v0
    }
}

// Blends the object's (a0) left and right halves from sources a1 and a2: the source with the greater halfword +0xE6
// weighs 1.4 (the other 1.0), and the four vectors are normalised by the weighted sum. a3 is a table of 24-byte
// entries for 0x08B057F0.
void func_08B06978(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 left = argument(ctx, 1);
    const u32 right = argument(ctx, 2);
    const u32 table = argument(ctx, 3);
    GuestFrame frame(ctx, 0xA0u);
    put(rt, frame.at(0x40u), table);

    const float left_angle = float_at(rt, word(rt, left + 0xD8u) + 0x60u);
    const GuestResult left_turn = call_full(rt, ctx, 0x08C45E40u, {object}, {left_angle});
    put(rt, frame.at(0x1Cu), left_turn.v0);
    put(rt, frame.at(0x30u), left_turn.v0);
    put(rt, frame.at(0x34u), left_turn.v1);
    put(rt, frame.at(0x20u), left_turn.v1);
    call(rt, ctx, 0x08C46718u, {object + 0x30u, frame.at(0x1Cu), left_turn.v1});
    const u64 left_vector = call_wide(rt, ctx, 0x08C4AC84u, {object + 0xCu, left + 0x5Cu});
    put(rt, frame.at(0x30u), static_cast<u32>(left_vector));
    put(rt, frame.at(0x34u), static_cast<u32>(left_vector >> 32));
    put(rt, frame.at(0x14u), static_cast<u32>(left_vector));
    put(rt, frame.at(0x18u), static_cast<u32>(left_vector >> 32));
    call(rt, ctx, 0x08C4B5C8u,
         {object + 0x3Cu, static_cast<u32>(left_vector), static_cast<u32>(left_vector >> 32)});

    const float right_angle = float_at(rt, word(rt, right + 0xD8u) + 0x60u);
    const GuestResult right_turn = call_full(rt, ctx, 0x08C45E40u, {object + 0x18u}, {right_angle});
    put(rt, frame.at(0x0Cu), right_turn.v0);
    put(rt, frame.at(0x30u), right_turn.v0);
    put(rt, frame.at(0x34u), right_turn.v1);
    put(rt, frame.at(0x10u), right_turn.v1);
    call(rt, ctx, 0x08C46718u, {object + 0x48u, frame.at(0x0Cu), right_turn.v1});
    const u64 right_vector = call_wide(rt, ctx, 0x08C4AC84u, {object + 0x24u, right + 0x5Cu});
    put(rt, frame.at(0x30u), static_cast<u32>(right_vector));
    put(rt, frame.at(0x34u), static_cast<u32>(right_vector >> 32));
    put(rt, frame.at(0x04u), static_cast<u32>(right_vector));
    put(rt, frame.at(0x08u), static_cast<u32>(right_vector >> 32));
    call(rt, ctx, 0x08C4B5C8u,
         {object + 0x54u, static_cast<u32>(right_vector), static_cast<u32>(right_vector >> 32)});

    const s32 left_rank = s16_at(rt, left + 0xE6u);
    const s32 right_rank = s16_at(rt, right + 0xE6u);
    const float left_weight = right_rank < left_rank ? 1.4f : 1.0f;
    const float right_weight = left_rank < right_rank ? 1.4f : 1.0f;

    const float left_along0 = call_float(rt, ctx, 0x08BBBEC4u, {object + 0x30u, object});
    const float left_along1 = call_float(rt, ctx, 0x08BBBEC4u, {object + 0x3Cu, object + 0xCu});
    const float right_along0 = call_float(rt, ctx, 0x08BBBEC4u, {object + 0x48u, object + 0x18u});
    const float right_along1 = call_float(rt, ctx, 0x08BBBEC4u, {object + 0x54u, object + 0x24u});
    const float right_sum = right_along0 + right_along1;
    const float left_sum = left_along0 + left_along1;
    const float inverse = 1.0f / (left_weight * left_sum + right_weight * right_sum);

    for (u32 offset = 0x30u; offset <= 0x54u; offset += 0xCu) {
        put_float(rt, frame.at(0u), inverse);
        call(rt, ctx, 0x08C4ACD0u, {object + offset, frame.at(0u)});
    }

    const float length = float_at(rt, object + 0x64u);
    const u32 left_index = bit_field(word(rt, object + 0x6Cu), 12u, 10u);
    const float left_parameter = float_at(rt, object + 0x60u);
    put_float(rt, object + 0x64u, psp_mul(inverse, length));
    call(rt, ctx, 0x08B057F0u, {word(rt, frame.at(0x40u)) + left_index * 24u, object}, {left_parameter});
    const u32 right_index = word(rt, object + 0x6Cu) >> 22;
    const float right_parameter = float_at(rt, object + 0x60u);
    const u32 entries = word(rt, frame.at(0x40u));
    give(ctx, entries);
    call(rt, ctx, 0x08B057F0u, {entries + right_index * 24u, object + 0x18u}, {right_parameter});
}

// Debug dump of `count` (a1) records of 0x70 bytes at `records` (a0): header lines, pairwise sums of matching id fields
// (low 10 bits at +0x6C for rows, top 10 bits for columns, each compared with the opposite field) formatted by
// 0x08B70F28, then the float at each record+0x64; strings come from 0x08CB4B14..0x08CB4B34.
void func_08B07FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x0u), records);
    call(rt, ctx, 0x08B376B4u, {0x08CB4B14u});
    if (count > 0) {
        u32 row = word(rt, frame.at(0x0u));
        for (s32 rows = 0; rows != count; ++rows) {
            call(rt, ctx, 0x08B376B4u, {0x08CB4B1Cu});
            u32 column = word(rt, frame.at(0x0u));
            for (s32 columns = 0; columns != count; ++columns) {
                u32 own = word(rt, row + 0x6Cu);
                u32 other = word(rt, column + 0x6Cu);
                float total = 0.0f;
                if ((own & 0x003FF000u) == (other & 0x003FF000u)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x30u, column});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x3Cu, column + 0xCu});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = part + total;
                }
                if (bit_field(own, 12u, 10u) == (other >> 22)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x30u, column + 0x18u});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x3Cu, column + 0x24u});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = total + part;
                }
                if ((own >> 22) == bit_field(other, 12u, 10u)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x48u, column});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x54u, column + 0xCu});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = total + part;
                }
                if ((word(rt, row + 0x6Cu) >> 22) == (word(rt, column + 0x6Cu) >> 22)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x48u, column + 0x18u});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x54u, column + 0x24u});
                    total = total + part;
                }
                const GuestResult formatted = call_full(rt, ctx, 0x08B70F28u, {}, {total});
                column += 0x70u;
                call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, formatted.a1, formatted.v0, formatted.v1});
            }
            call(rt, ctx, 0x08B376B4u, {0x08CB4B28u});
            row += 0x70u;
        }
    }
    call(rt, ctx, 0x08B376B4u, {0x08CB4B2Cu});
    if (count > 0) {
        u32 record = word(rt, frame.at(0x0u));
        for (s32 index = 0; index != count; ++index) {
            const float value = float_at(rt, record + 0x64u);
            const GuestResult formatted = call_full(rt, ctx, 0x08B70F28u, {}, {value});
            record += 0x70u;
            call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, formatted.a1, formatted.v0, formatted.v1});
        }
    }
    tail_call(ctx, 0x08B376B4u, {0x08CB4B34u});
}

} // namespace st_08B036F8
} // namespace gt::game

GT_DECOMP(0x08B036F8u, gt::game::st_08B036F8::func_08B036F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B03A48u, gt::game::st_08B036F8::func_08B03A48, gt::ReturnKind::Word);
GT_DECOMP(0x08B06978u, gt::game::st_08B036F8::func_08B06978, gt::ReturnKind::Word);
GT_DECOMP(0x08B07FB4u, gt::game::st_08B036F8::func_08B07FB4, gt::ReturnKind::Word);
