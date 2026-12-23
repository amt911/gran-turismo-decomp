// Structured rewrites of functions from 08B046C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B046C0 {

using namespace gt::game::structured;

namespace {

// Makes the first three floats of `block` the unit vector along `axis`.
static void put_unit_axis_117(Runtime &rt, u32 block, u32 axis) {
    for (u32 i = 0u; i < 3u; ++i) put_float(rt, block + i * 4u, i == axis ? 1.0f : 0.0f);
}

// The packed word at block +0x6C: bits 0-11 all set, `middle` in bits 12-21, `top` in bits 22-31.
static void put_block_word_117(Runtime &rt, u32 block, u32 middle, u32 top) {
    u32 packed = word(rt, block + 0x6Cu);
    packed = with_bit_field(packed, 0xFFFu, 0u, 12u);
    packed = with_bit_field(packed, middle, 12u, 10u);
    packed = with_bit_field(packed, top, 22u, 10u);
    put(rt, block + 0x6Cu, packed);
}

// total + max-floored (total * record[+0x2C]), the floor being -min(record[+0x30], cap) * scale.
static float floored_total_117(Runtime &rt, u32 record, float total, float scale, float cap) {
    float limit = float_at(rt, record + 0x30u);
    if (!(limit < cap)) limit = cap;
    const float floor_value = psp_mul(-limit, scale);
    float scaled = psp_mul(total, float_at(rt, record + 0x2Cu));
    if (!(scaled < floor_value)) scaled = floor_value;
    return scaled + total;
}

} // namespace

// Walks a chain of 84-byte elements in the table at owner +0x60, from the index in record +4 until a negative link (+0x52).
// Each element whose kind (+0x50) is below 3 is given to the visitor object (a3, virtual +0xC) with a1 and three of its floats.
void func_08B046C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 passed = argument(ctx, 1);
    const u32 record = argument(ctx, 2);
    const u32 visitor = argument(ctx, 3);
    const s32 first = s16_at(rt, record + 4u);
    if (first < 0) {
        give(ctx, static_cast<u32>(first));
        return;
    }
    GuestFrame frame(ctx, 0x60u);
    u32 result = static_cast<u32>(first) * 84u;
    u32 element = word(rt, owner + 0x60u) + result;
    while (element != 0u) {
        if (u8_at(rt, element + 0x50u) < 3u) {
            call_virtual(rt, ctx, visitor, 0xCu, {visitor, passed, element + 0xCu, element},
                         {float_at(rt, element + 0x34u), float_at(rt, element + 0x24u), float_at(rt, element + 0x2Cu)});
        }
        const s32 next = s16_at(rt, element + 0x52u);
        result = static_cast<u32>(next) * 12u;
        if (next < 0) break;
        result = word(rt, owner + 0x60u);
        element = result + static_cast<u32>(next) * 84u;
    }
    give(ctx, result);
}

// Sums two 0x08BBBEC4 products (vectors a0 +0 / +0xC against a2 +0x38 / +0x50) and adds the floored, record-scaled total.
// a1 is the record with the factors; f12 scales the floor, f13 caps the record's limit.
void func_08B0603C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vectors = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 block = argument(ctx, 2);
    const float scale = float_argument(ctx, 0);
    const float cap = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const float along_first = call_float(rt, ctx, 0x08BBBEC4u, {vectors, block + 0x38u});
    const float along_second = call_float(rt, ctx, 0x08BBBEC4u, {vectors + 0xCu, block + 0x50u});
    give_float(ctx, floored_total_117(rt, record, along_first + along_second, scale, cap));
}

// As 0x08B0603C with four products: vectors a0 +0 / +0xC against block a2 and +0x18 / +0x24 against block a3.
// a1 is the record with the factors; f12 scales the floor, f13 caps the record's limit.
void func_08B060E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 vectors = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 first_block = argument(ctx, 2);
    const u32 second_block = argument(ctx, 3);
    const float scale = float_argument(ctx, 0);
    const float cap = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const float product0 = call_float(rt, ctx, 0x08BBBEC4u, {vectors, first_block + 0x38u});
    const float product1 = call_float(rt, ctx, 0x08BBBEC4u, {vectors + 0xCu, first_block + 0x50u});
    const float product2 = call_float(rt, ctx, 0x08BBBEC4u, {vectors + 0x18u, second_block + 0x38u});
    const float product3 = call_float(rt, ctx, 0x08BBBEC4u, {vectors + 0x24u, second_block + 0x50u});
    const float total = (product0 + product1) + (product2 + product3);
    give_float(ctx, floored_total_117(rt, record, total, scale, cap));
}

// Builds the three 0x70-byte blocks of the object (a0), one per axis, from the two sources a2 and a3; a1 and t0 go into
// the blocks' packed words and calls, f12 / f13 to 0x08B05F9C. Returns 3.
void func_08B063FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    const u32 middle = argument(ctx, 4);
    const float scale = float_argument(ctx, 0);
    const float cap = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x90u);

    const u64 difference = call_wide(rt, ctx, 0x08BAC270u, {source + 0x18u, other + 0x20u});
    put(rt, frame.at(0x18u), static_cast<u32>(difference));
    put(rt, frame.at(0x1Cu), static_cast<u32>(difference >> 32));
    const u64 projected = call_wide(rt, ctx, 0x08C4AC98u, {frame.at(0x18u), source + 0xCu});
    const u32 pair = static_cast<u32>(projected);
    const u32 third = static_cast<u32>(projected >> 32);
    call(rt, ctx, 0x08BAC428u, {frame.at(0x34u), word(rt, pair), word(rt, pair + 4u)});
    call(rt, ctx, 0x08BAC428u, {frame.at(0x28u), frame.at(0x34u), third});

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const u32 block = object + axis * 0x70u;
        put_unit_axis_117(rt, block, axis);
        const u64 vector = call_wide(rt, ctx, 0x08BAE264u, {source + 0xCu, block});
        call(rt, ctx, 0x08BAE2B0u, {block + 0xCu, static_cast<u32>(vector), static_cast<u32>(vector >> 32)});
        const float sample = float_at(rt, source + 0x34u + axis * 4u);
        const float weight = float_at(rt, frame.at(0x28u + axis * 4u));
        put_float(rt, block + 0x68u, float_of(0xFF7FFFFFu));
        put_float(rt, block + 0x60u, sample);
        const float result = call_float(rt, ctx, 0x08B05F9Cu, {block, other}, {scale, cap, weight});
        put_float(rt, block + 0x64u, result);
        put_block_word_117(rt, block, middle, 0x3FFu);
        call(rt, ctx, 0x08B062BCu, {block, other, extra});
    }
    give(ctx, 3u);
}

// Blends the object's (a0) left and right halves from the sources a1 and a2: the source with the greater halfword +0xE6
// weighs 1.4 (the other 1.0), and the four vectors are normalised by the weighted sum. a3 is a table of 24-byte entries for 0x08B057F0.
void func_08B06978(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 left = argument(ctx, 1);
    const u32 right = argument(ctx, 2);
    const u32 table = argument(ctx, 3);
    GuestFrame frame(ctx, 0xA0u);

    const float left_angle = float_at(rt, word(rt, left + 0xD8u) + 0x60u);
    const GuestResult left_turn = call_full(rt, ctx, 0x08C45E40u, {object}, {left_angle});
    put(rt, frame.at(0x1Cu), left_turn.v0);
    put(rt, frame.at(0x20u), left_turn.v1);
    call(rt, ctx, 0x08C46718u, {object + 0x30u, frame.at(0x1Cu), left_turn.v1});
    const u64 left_vector = call_wide(rt, ctx, 0x08C4AC84u, {object + 0xCu, left + 0x5Cu});
    call(rt, ctx, 0x08C4B5C8u,
         {object + 0x3Cu, static_cast<u32>(left_vector), static_cast<u32>(left_vector >> 32)});

    const float right_angle = float_at(rt, word(rt, right + 0xD8u) + 0x60u);
    const GuestResult right_turn = call_full(rt, ctx, 0x08C45E40u, {object + 0x18u}, {right_angle});
    put(rt, frame.at(0x0Cu), right_turn.v0);
    put(rt, frame.at(0x10u), right_turn.v1);
    call(rt, ctx, 0x08C46718u, {object + 0x48u, frame.at(0x0Cu), right_turn.v1});
    const u64 right_vector = call_wide(rt, ctx, 0x08C4AC84u, {object + 0x24u, right + 0x5Cu});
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
    call(rt, ctx, 0x08B057F0u, {table + left_index * 24u, object}, {left_parameter});
    const u32 right_index = word(rt, object + 0x6Cu) >> 22;
    const float right_parameter = float_at(rt, object + 0x60u);
    give(ctx, table);
    call(rt, ctx, 0x08B057F0u, {table + right_index * 24u, object + 0x18u}, {right_parameter});
}

// As 0x08B063FC for the two-sided blocks: a0 the object, a2 / a3 / t0 the sources, a1 the table for 0x08B06978, t1 / t2 the
// two fields of the packed words; f12 / f13 go to 0x08B061D8. Each of the three blocks is blended by 0x08B06978. Returns 3.
void func_08B06C10(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 left = argument(ctx, 3);
    const u32 right = argument(ctx, 4);
    const u32 middle = argument(ctx, 5);
    const u32 top = argument(ctx, 6);
    const float scale = float_argument(ctx, 0);
    const float cap = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0xF0u);

    const u64 difference = call_wide(rt, ctx, 0x08BDCCB8u, {right + 0x20u, source + 0x18u});
    put(rt, frame.at(0x48u), static_cast<u32>(difference));
    put(rt, frame.at(0x4Cu), static_cast<u32>(difference >> 32));
    const u64 sum = call_wide(rt, ctx, 0x08C4AC70u, {frame.at(0x48u), left + 0x20u});
    put(rt, frame.at(0x50u), static_cast<u32>(sum));
    put(rt, frame.at(0x54u), static_cast<u32>(sum >> 32));
    const u64 projected = call_wide(rt, ctx, 0x08C4ACACu, {frame.at(0x50u), source + 0xCu});
    const u32 holder = static_cast<u32>(projected);
    const u32 third = static_cast<u32>(projected >> 32);
    const u32 pair = word(rt, holder);
    call(rt, ctx, 0x08BAE2FCu, {frame.at(0x78u), word(rt, pair), word(rt, pair + 4u)});
    call(rt, ctx, 0x08BAC428u, {frame.at(0x6Cu), frame.at(0x78u), word(rt, holder + 4u)});
    call(rt, ctx, 0x08BAC428u, {frame.at(0x60u), frame.at(0x6Cu), third});

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const u32 block = object + axis * 0x70u;
        put_unit_axis_117(rt, block, axis);
        const u64 along = call_wide(rt, ctx, 0x08BAE264u, {source + 0xCu, block});
        call(rt, ctx, 0x08BAE2B0u, {block + 0xCu, static_cast<u32>(along), static_cast<u32>(along >> 32)});
        const u32 value = call(rt, ctx, 0x08C46D64u, {block});
        call(rt, ctx, 0x08BAE364u, {block + 0x18u, value});

        const u64 across = call_wide(rt, ctx, 0x08BAE264u, {source + 0x18u, block});
        const u32 across_slot = frame.at(0x38u - axis * 0x10u);
        put(rt, across_slot, static_cast<u32>(across));
        put(rt, across_slot + 4u, static_cast<u32>(across >> 32));
        const u32 scaled = call(rt, ctx, 0x08C4ACC8u, {across_slot});
        call(rt, ctx, 0x08BAE2B0u, {frame.at(0x78u), word(rt, scaled), word(rt, scaled + 4u)});
        call(rt, ctx, 0x08BAE364u, {block + 0x24u, frame.at(0x78u)});

        const float sample = float_at(rt, source + 0x34u + axis * 4u);
        const float weight = float_at(rt, frame.at(0x60u + axis * 4u));
        put_float(rt, block + 0x68u, float_of(0xFF7FFFFFu));
        put_float(rt, block + 0x60u, sample);
        const float result = call_float(rt, ctx, 0x08B061D8u, {block, left, right}, {scale, cap, weight});
        put_float(rt, block + 0x64u, result);
        put_block_word_117(rt, block, middle, top);
        call(rt, ctx, 0x08B06978u, {block, left, right, table});
    }
    give(ctx, 3u);
}

} // namespace st_08B046C0
} // namespace gt::game

GT_DECOMP(0x08B046C0u, gt::game::st_08B046C0::func_08B046C0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0603Cu, gt::game::st_08B046C0::func_08B0603C, gt::ReturnKind::Float);
GT_DECOMP(0x08B060E8u, gt::game::st_08B046C0::func_08B060E8, gt::ReturnKind::Float);
GT_DECOMP(0x08B063FCu, gt::game::st_08B046C0::func_08B063FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B06978u, gt::game::st_08B046C0::func_08B06978, gt::ReturnKind::Word);
GT_DECOMP(0x08B06C10u, gt::game::st_08B046C0::func_08B06C10, gt::ReturnKind::Word);
