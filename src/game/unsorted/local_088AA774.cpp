// Functions that share the helpers of this file.
#include "gt/functions/088A.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (target & ~mask) | ((value << position) & mask);
}

} // namespace

GT_FUNCTION(0x088AA774u, func_088AA774, Void,
            (Game &game, u32 object, u32 a1, float scale_x, float scale_y, float scale_z, float scale_w)) {
    Frame frame(game, 0x70u);
    const u32 position_slot = frame.at(0x10u);
    put(game, position_slot, a1);
    const u32 record = word(game, object + 0x4Cu);
    const u32 data = record != 0u ? word(game, record + 0x14u) : 0u;
    if (record == 0u || data == 0u) {
        return;
    }
    const u32 block = object + 0x5Cu;
    gt_libc_memset(game, block, 0u, 0x280u);
    const u32 base = object + 0xDCu;
    const u32 position = word(game, position_slot);
    s32 count = s8_at(game, data);
    for (s32 index = 0; index < count; ++index) {
        const u32 source = data + 0x18u * static_cast<u32>(index);
        const u32 into = base + 0x10u * static_cast<u32>(index);
        put_float(game, into, float_at(game, source + 4u) - float_at(game, position));
        put_float(game, into + 4u, float_at(game, source + 8u) - float_at(game, position + 4u));
        put_float(game, into + 0xCu, 1.0f);
        put_float(game, into + 8u, float_at(game, source + 0xCu) - float_at(game, position + 8u));
        count = s8_at(game, data);
    }
    u32 flags = word(game, base + 0x1FCu);
    flags = insert_bits(flags, static_cast<u32>(count), 0u, 4u);
    put(game, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(s8_at(game, data)), 4u, 4u);
    put(game, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(s8_at(game, data)), 8u, 4u);
    put(game, base + 0x1FCu, flags);
    s32 rows = s8_at(game, data + 1u);
    flags = insert_bits(flags, static_cast<u32>(rows), 12u, 4u);
    if (rows > 0) {
        for (s32 index = 0; index < rows; ++index) {
            const u32 source = data + 0x10u * static_cast<u32>(index);
            const u32 into = base + 0x10u * static_cast<u32>(index);
            put(game, into + 0xE0u, word(game, source + 0x184u));
            put(game, into + 0xE4u, word(game, source + 0x188u));
            put(game, into + 0xE8u, word(game, source + 0x18Cu));
            const float extra = float_at(game, source + 0x190u);
            const float answer = func_08BAE7C8(game, into + 0xE0u, position_slot);
            put_float(game, into + 0xECu, extra + answer);
            rows = s8_at(game, data + 1u);
        }
        flags = insert_bits(word(game, base + 0x1FCu), static_cast<u32>(rows), 12u, 4u);
    }
    put(game, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(s8_at(game, data + 1u)), 16u, 4u);
    put(game, base + 0x1FCu, flags);
    s32 pairs = s8_at(game, data + 2u);
    if (pairs > 0) {
        for (s32 index = 0; index < pairs; ++index) {
            const u32 offset = 2u * static_cast<u32>(index);
            put8(game, base + 0x1C0u + offset, u8_at(game, data + 0x244u + offset));
            put8(game, base + 0x1C1u + offset, u8_at(game, data + 0x245u + offset));
            pairs = s8_at(game, data + 2u);
        }
        flags = word(game, base + 0x1FCu);
    }
    flags = insert_bits(flags, static_cast<u32>(pairs), 20u, 5u);
    put(game, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(s8_at(game, data + 2u)), 25u, 5u);
    put(game, base + 0x1FCu, flags);
    put(game, base + 0x1F8u, word(game, data + 0x294u));
    put_float(game, base + 0x1A0u, float_at(game, data + 0x27Cu) - float_at(game, position));
    put_float(game, base + 0x1A4u, float_at(game, data + 0x280u) - float_at(game, position + 4u));
    put_float(game, base + 0x1ACu, 1.0f);
    put_float(game, base + 0x1A8u, float_at(game, data + 0x284u) - float_at(game, position + 8u));
    put_float(game, base + 0x1B0u, float_at(game, data + 0x288u) - float_at(game, position));
    put_float(game, base + 0x1B4u, float_at(game, data + 0x28Cu) - float_at(game, position + 4u));
    put_float(game, base + 0x1BCu, 1.0f);
    put_float(game, base + 0x1B8u, float_at(game, data + 0x290u) - float_at(game, position + 8u));
    func_08BAE824(game, block, base + 0x1A0u);
    func_08BAE824(game, object + 0x6Cu, base + 0x1B0u);
    put(game, object + 0x7Cu, word(game, base + 0x1F8u));
    put(game, frame.at(8u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0u), 0u);
    func_08BAE7A0(game, object + 0x80u, frame.at(8u), frame.at(4u), frame.at(0u));
    const u32 vectors = word(game, position_slot);
    put_float(game, object + 0xC4u, 0.5f);
    put_float(game, object + 0xC8u, std::bit_cast<float>(0x3D4CCCCDu));  // 0.05
    put_float(game, object + 0xC0u, 0.5f);
    put16(game, object + 0xDAu, 1u);
    put_float(game, object + 0xB4u, 1.0f / scale_w);
    put_float(game, object + 0xBCu, 1.0f / scale_x);
    put_float(game, object + 0x8Cu, 1.0f / scale_y);
    put_float(game, object + 0xA0u, 1.0f / scale_z);
    put(game, object + 0x80u, word(game, vectors));
    put(game, object + 0x84u, word(game, vectors + 4u));
    put8(game, object + 0x2DCu, 1u);
    put(game, object + 0x88u, word(game, vectors + 8u));
}

} // namespace gt::game
