// Structured rewrites of functions from 08AFDCD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFDCD8 {

using namespace gt::game::structured;

// Constructor of a positioned object: (object, model, direction, position, velocity or null, offset or null, two flag bytes;
// on the stack a third flag byte, a kind half and a fourth flag byte). Copies the vectors, sets the flags and runs the first update.
void func_08B00484(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 model = argument(ctx, 1);
    const u32 direction = argument(ctx, 2);
    const u32 position = argument(ctx, 3);
    const u32 velocity = argument(ctx, 4);
    const u32 offset = argument(ctx, 5);
    const u32 base_flags = argument(ctx, 6) & 0xFFu;
    const u32 flag_10 = argument(ctx, 7) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    put(rt, object, word(rt, position));
    put(rt, object + 4u, word(rt, position + 4u));
    const u32 position_z = word(rt, position + 8u);
    const u32 flag_20 = u8_at(rt, frame.at(0x60u));
    put(rt, object + 8u, position_z);
    const u32 position_w = word(rt, position + 0xCu);
    const u32 flag_80_off = u8_at(rt, frame.at(0x68u));
    put(rt, object + 0xCu, position_w);
    for (u32 axis = 0u; axis < 12u; axis += 4u) put(rt, object + 0x20u + axis, word(rt, direction + axis));
    if (velocity != 0u) {
        for (u32 axis = 0u; axis < 12u; axis += 4u) put(rt, object + 0x38u + axis, word(rt, velocity + axis));
    } else {
        put(rt, object + 0x38u, 0u);
        put(rt, object + 0x40u, 0u);
        put(rt, object + 0x3Cu, 0u);
    }
    put(rt, object + 0x80u, 0u);
    put(rt, object + 0x88u, 0u);
    put(rt, object + 0x84u, 0u);
    put(rt, object + 0x8Cu, 0u);
    put(rt, object + 0x94u, 0u);
    put(rt, object + 0x90u, 0u);

    const u32 flags = (flag_20 != 0u ? 0x20u : 0u) | base_flags | (flag_10 != 0u ? 0x10u : 0u) | (flag_80_off != 0u ? 0u : 0x80u);
    const u32 kind = word(rt, frame.at(0x64u));
    put(rt, object + 0xD8u, model);
    put16(rt, object + 0xE2u, flags);
    put16(rt, object + 0xECu, 0xFFFFu);
    put(rt, object + 0xD0u, 0xFFFFFFFFu);
    put16(rt, object + 0xEAu, 0xFFFFu);
    put16(rt, object + 0xE0u, kind);
    put(rt, object + 0xD4u, 0u);
    put(rt, object + 0xDCu, 0u);
    const u32 model_x = word(rt, model + 0x24u);
    const u32 model_z = word(rt, model + 0x2Cu);
    const u32 model_y = word(rt, model + 0x28u);
    put_float(rt, frame.at(0x14u), float_of(model_x));
    put_float(rt, frame.at(0x18u), float_of(model_y));
    put_float(rt, frame.at(0x1Cu), float_of(model_z));
    const u64 found = call_wide(rt, ctx, 0x08BAE278u, {object, frame.at(0x14u), 0xFFFFFFFFu, flag_80_off});
    const u32 low = static_cast<u32>(found), high = static_cast<u32>(found >> 32);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), high);
    put(rt, frame.at(0x30u), low);
    put(rt, frame.at(0x34u), high);
    call(rt, ctx, 0x08BAC284u, {frame.at(0x20u), low, high});
    call(rt, ctx, 0x08C46508u, {object + 0x20u, frame.at(0x20u)});
    put16(rt, object + 0xE6u, 0x7FFFu);
    call(rt, ctx, 0x08AFEA88u, {object});
    if (offset != 0u) {
        const u32 offset_z = word(rt, offset + 8u);
        const u32 offset_x = word(rt, offset);
        const u32 offset_y = word(rt, offset + 4u);
        put_float(rt, frame.at(0x10u), float_of(offset_z));
        put_float(rt, frame.at(8u), float_of(offset_x));
        put_float(rt, frame.at(0xCu), float_of(offset_y));
    } else {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
        put(rt, frame.at(0x10u), 0u);
    }
    call(rt, ctx, 0x08AFEB98u, {object, frame.at(8u)});
    call(rt, ctx, 0x08B055ECu, {object + 0xB0u});
    call(rt, ctx, 0x08AFFCF4u, {object});
}

// (record, first, second): adds the 14-bit field at +2 of `second` into the one at +2 of `first`, writes each node of the chain
// at *(record) + 240 * signed halfword `second[0]` its +0xEA halfword (the difference (first - record[0x7C]) / 3) stepping by
// 0x08C46D74's signed halfword index, then builds the two blocks on the frame, runs 0x08C48EC4 on them, copies second[0] to
// first[0], sets bit 15 of second+2 and returns `first`.
void func_08B02D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    const u32 block = frame.at(0x70u);
    const u32 first_flags = u16_at(rt, first + 2u);
    const u32 second_flags = u16_at(rt, second + 2u);
    const s32 first_field = signed_of(first_flags << 18) >> 18;
    const s32 second_field = signed_of(second_flags << 18) >> 18;
    put16(rt, first + 2u, with_bit_field(first_flags, static_cast<u32>(first_field + second_field), 0u, 14u));
    put8(rt, frame.at(0x50u), static_cast<u32>(second_field));
    const u32 record_offset = word(rt, record + 0x7Cu);
    const u32 scaled = static_cast<u32>(signed_of(first - record_offset) >> 1) * 0xAAAAAAABu;
    const u32 base = word(rt, record);
    const u32 walk_start = base + static_cast<u32>(s16_at(rt, second)) * 240u;
    const u32 spill = word(rt, frame.at(0x50u));
    put(rt, frame.at(0x70u), spill);
    put(rt, frame.at(0x78u), walk_start);
    put(rt, frame.at(0x5Cu), 0u);
    put(rt, frame.at(0x58u), walk_start);
    put(rt, frame.at(0x54u), record);
    put(rt, frame.at(0x60u), spill);
    put(rt, frame.at(0x64u), record);
    put(rt, frame.at(0x68u), walk_start);
    put(rt, frame.at(0x6Cu), 0u);
    put(rt, frame.at(0x74u), record);
    put(rt, frame.at(0x7Cu), 0u);
    while (word(rt, frame.at(0x78u)) != 0u) {
        const u32 node = word(rt, frame.at(0x78u));
        put16(rt, node + 0xEAu, scaled);
        put(rt, frame.at(0x7Cu), node);
        const s32 step = static_cast<s16>(call(rt, ctx, 0x08C46D74u, {node, block, record}));
        u32 next = 0u;
        if (step >= 0) next = word(rt, word(rt, frame.at(0x74u))) + static_cast<u32>(step) * 240u;
        put(rt, frame.at(0x78u), next);
    }
    const u32 first_k = static_cast<u32>(s16_at(rt, first));
    const u32 second_k = static_cast<u32>(s16_at(rt, second));
    put8(rt, frame.at(0x30u), record);
    put8(rt, frame.at(0x20u), record);
    const u32 first_offset = first_k * 240u;
    const u32 second_offset = second_k * 240u;
    const u32 record_base = word(rt, record);
    const u32 spilled_record = word(rt, frame.at(0x30u));
    const u32 zero_record = word(rt, frame.at(0x20u));
    const u32 end_a = record_base + second_offset;
    const u32 end_b = record_base + first_offset;
    put(rt, frame.at(0x0u), zero_record);
    put(rt, frame.at(0x4u), record);
    put(rt, frame.at(0x34u), record);
    put(rt, frame.at(0x44u), record);
    put(rt, frame.at(0x14u), record);
    put(rt, frame.at(0x24u), record);
    put(rt, frame.at(0x10u), spilled_record);
    put(rt, frame.at(0x18u), end_b);
    put(rt, frame.at(0x8u), end_a);
    put(rt, frame.at(0x3Cu), 0u);
    put(rt, frame.at(0x38u), end_b);
    put(rt, frame.at(0x40u), spilled_record);
    put(rt, frame.at(0x48u), end_b);
    put(rt, frame.at(0x4Cu), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    put(rt, frame.at(0x28u), end_a);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08C48EC4u, {frame.at(0x10u), frame.at(0u), block, end_b});
    put16(rt, first, u16_at(rt, second));
    put16(rt, second + 2u, u16_at(rt, second + 2u) | 0x8000u);
    give(ctx, first);
}

} // namespace st_08AFDCD8
} // namespace gt::game

GT_DECOMP(0x08B00484u, gt::game::st_08AFDCD8::func_08B00484, gt::ReturnKind::Word);
GT_DECOMP(0x08B02D8Cu, gt::game::st_08AFDCD8::func_08B02D8C, gt::ReturnKind::Word);
