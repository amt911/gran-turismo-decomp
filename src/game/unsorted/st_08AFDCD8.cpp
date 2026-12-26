// Structured rewrites of functions from 08AFDCD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor of a positioned object: (object, model, direction, position, velocity or null, offset or null, two flag bytes;
// on the stack a third flag byte, a kind half and a fourth flag byte). Copies the vectors, sets the flags and runs the first update.
GT_FUNCTION(0x08B00484u, func_08B00484, Word,
            (Game &game, u32 object, u32 model, u32 direction, u32 position, u32 velocity, u32 offset, u32 a6, u32 a7)) {
    const u32 base_flags = a6 & 0xFFu;
    const u32 flag_10 = a7 & 0xFFu;
    Frame frame(game, 0x60u);
    put(game, object, word(game, position));
    put(game, object + 4u, word(game, position + 4u));
    const u32 position_z = word(game, position + 8u);
    const u32 flag_20 = u8_at(game, frame.at(0x60u));
    put(game, object + 8u, position_z);
    const u32 position_w = word(game, position + 0xCu);
    const u32 flag_80_off = u8_at(game, frame.at(0x68u));
    put(game, object + 0xCu, position_w);
    for (u32 axis = 0u; axis < 12u; axis += 4u) put(game, object + 0x20u + axis, word(game, direction + axis));
    if (velocity != 0u) {
        for (u32 axis = 0u; axis < 12u; axis += 4u) put(game, object + 0x38u + axis, word(game, velocity + axis));
    } else {
        put(game, object + 0x38u, 0u);
        put(game, object + 0x40u, 0u);
        put(game, object + 0x3Cu, 0u);
    }
    put(game, object + 0x80u, 0u);
    put(game, object + 0x88u, 0u);
    put(game, object + 0x84u, 0u);
    put(game, object + 0x8Cu, 0u);
    put(game, object + 0x94u, 0u);
    put(game, object + 0x90u, 0u);

    const u32 flags = (flag_20 != 0u ? 0x20u : 0u) | base_flags | (flag_10 != 0u ? 0x10u : 0u) | (flag_80_off != 0u ? 0u : 0x80u);
    const u32 kind = word(game, frame.at(0x64u));
    put(game, object + 0xD8u, model);
    put16(game, object + 0xE2u, flags);
    put16(game, object + 0xECu, 0xFFFFu);
    put(game, object + 0xD0u, 0xFFFFFFFFu);
    put16(game, object + 0xEAu, 0xFFFFu);
    put16(game, object + 0xE0u, kind);
    put(game, object + 0xD4u, 0u);
    put(game, object + 0xDCu, 0u);
    const u32 model_x = word(game, model + 0x24u);
    const u32 model_z = word(game, model + 0x2Cu);
    const u32 model_y = word(game, model + 0x28u);
    put_float(game, frame.at(0x14u), float_of(model_x));
    put_float(game, frame.at(0x18u), float_of(model_y));
    put_float(game, frame.at(0x1Cu), float_of(model_z));
    const u64 found = func_08BAE278(game, object, frame.at(0x14u));
    const u32 low = static_cast<u32>(found), high = static_cast<u32>(found >> 32);
    put(game, frame.at(0u), low);
    put(game, frame.at(4u), high);
    put(game, frame.at(0x30u), low);
    put(game, frame.at(0x34u), high);
    func_08BAC284(game, frame.at(0x20u), low, high);
    func_08C46508(game, object + 0x20u, frame.at(0x20u));
    put16(game, object + 0xE6u, 0x7FFFu);
    func_08AFEA88(game, object);
    if (offset != 0u) {
        const u32 offset_z = word(game, offset + 8u);
        const u32 offset_x = word(game, offset);
        const u32 offset_y = word(game, offset + 4u);
        put_float(game, frame.at(0x10u), float_of(offset_z));
        put_float(game, frame.at(8u), float_of(offset_x));
        put_float(game, frame.at(0xCu), float_of(offset_y));
    } else {
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), 0u);
        put(game, frame.at(0x10u), 0u);
    }
    func_08AFEB98(game, object, frame.at(8u));
    func_08B055EC(game, object + 0xB0u);
    return func_08AFFCF4(game, object);
}

// (record, first, second): adds the 14-bit field at +2 of `second` into the one at +2 of `first`, writes each node of the chain
// at *(record) + 240 * signed halfword `second[0]` its +0xEA halfword (the difference (first - record[0x7C]) / 3) stepping by
// 0x08C46D74's signed halfword index, then builds the two blocks on the frame, runs 0x08C48EC4 on them, copies second[0] to
// first[0], sets bit 15 of second+2 and returns `first`.
GT_FUNCTION(0x08B02D8Cu, func_08B02D8C, Word, (Game &game, u32 record, u32 first, u32 second, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0xA0u);
    const u32 block = frame.at(0x70u);
    const u32 first_flags = u16_at(game, first + 2u);
    const u32 second_flags = u16_at(game, second + 2u);
    const s32 first_field = signed_of(first_flags << 18) >> 18;
    const s32 second_field = signed_of(second_flags << 18) >> 18;
    put16(game, first + 2u, with_bit_field(first_flags, static_cast<u32>(first_field + second_field), 0u, 14u));
    put8(game, frame.at(0x50u), static_cast<u32>(second_field));
    const u32 record_offset = word(game, record + 0x7Cu);
    const u32 scaled = static_cast<u32>(signed_of(first - record_offset) >> 1) * 0xAAAAAAABu;
    const u32 base = word(game, record);
    const u32 walk_start = base + static_cast<u32>(s16_at(game, second)) * 240u;
    const u32 spill = word(game, frame.at(0x50u));
    put(game, frame.at(0x70u), spill);
    put(game, frame.at(0x78u), walk_start);
    put(game, frame.at(0x5Cu), 0u);
    put(game, frame.at(0x58u), walk_start);
    put(game, frame.at(0x54u), record);
    put(game, frame.at(0x60u), spill);
    put(game, frame.at(0x64u), record);
    put(game, frame.at(0x68u), walk_start);
    put(game, frame.at(0x6Cu), 0u);
    put(game, frame.at(0x74u), record);
    put(game, frame.at(0x7Cu), 0u);
    while (word(game, frame.at(0x78u)) != 0u) {
        const u32 node = word(game, frame.at(0x78u));
        put16(game, node + 0xEAu, scaled);
        put(game, frame.at(0x7Cu), node);
        const s32 step = static_cast<s16>(func_08C46D74(game, node, block, record));
        u32 next = 0u;
        if (step >= 0) next = word(game, word(game, frame.at(0x74u))) + static_cast<u32>(step) * 240u;
        put(game, frame.at(0x78u), next);
    }
    const u32 first_k = static_cast<u32>(s16_at(game, first));
    const u32 second_k = static_cast<u32>(s16_at(game, second));
    put8(game, frame.at(0x30u), record);
    put8(game, frame.at(0x20u), record);
    const u32 first_offset = first_k * 240u;
    const u32 second_offset = second_k * 240u;
    const u32 record_base = word(game, record);
    const u32 spilled_record = word(game, frame.at(0x30u));
    const u32 zero_record = word(game, frame.at(0x20u));
    const u32 end_a = record_base + second_offset;
    const u32 end_b = record_base + first_offset;
    put(game, frame.at(0x0u), zero_record);
    put(game, frame.at(0x4u), record);
    put(game, frame.at(0x34u), record);
    put(game, frame.at(0x44u), record);
    put(game, frame.at(0x14u), record);
    put(game, frame.at(0x24u), record);
    put(game, frame.at(0x10u), spilled_record);
    put(game, frame.at(0x18u), end_b);
    put(game, frame.at(0x8u), end_a);
    put(game, frame.at(0x3Cu), 0u);
    put(game, frame.at(0x38u), end_b);
    put(game, frame.at(0x40u), spilled_record);
    put(game, frame.at(0x48u), end_b);
    put(game, frame.at(0x4Cu), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x28u), end_a);
    put(game, frame.at(0xCu), 0u);
    func_08C48EC4(game, frame.at(0x10u), frame.at(0u), block);
    put16(game, first, u16_at(game, second));
    put16(game, second + 2u, u16_at(game, second + 2u) | 0x8000u);
    return first;
}

} // namespace gt::game
