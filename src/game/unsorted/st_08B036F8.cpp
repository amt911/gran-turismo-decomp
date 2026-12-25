// Structured rewrites of functions from 08B036F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B036F8 {

using namespace gt::game::structured;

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

} // namespace st_08B036F8
} // namespace gt::game

GT_DECOMP(0x08B03A48u, gt::game::st_08B036F8::func_08B03A48, gt::ReturnKind::Word);
GT_DECOMP(0x08B06978u, gt::game::st_08B036F8::func_08B06978, gt::ReturnKind::Word);
