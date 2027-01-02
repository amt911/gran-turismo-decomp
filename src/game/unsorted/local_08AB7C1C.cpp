// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

u32 truncate_word(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<u32>(static_cast<s32>(value));
}

u32 load_unaligned(Game &game, u32 address) {
    u32 value = 0;
    for (u32 byte = 0; byte < 4; ++byte) value |= static_cast<u32>(u8_at(game, address + byte)) << (byte * 8u);
    return value;
}

void store_unaligned(Game &game, u32 address, u32 value) {
    for (u32 byte = 0; byte < 4; ++byte) put8(game, address + byte, static_cast<u8>(value >> (byte * 8u)));
}

} // namespace

// Copies a 0x1484-byte record from a0 to a1.
GT_FUNCTION(0x08AB7C1Cu, copy_table_to_destination, Word, (Game &game, Ptr<Object_08AB7C1C> from, Ptr<Object_08AB7C1C_1> to)) {
    const bool unaligned = ((from | to) & 3u) != 0;
    u32 source = from;
    Ptr<Object_08AB7C1C_1> destination = to;
    do {
        u32 block[4];
        for (u32 i = 0; i < 4; ++i)
            block[i] = unaligned ? load_unaligned(game, source + i * 4u) : word(game, source + i * 4u);
        for (u32 i = 0; i < 4; ++i) {
            if (unaligned) store_unaligned(game, destination + i * 4u, block[i]);
            else destination->f0[i] = block[i];
        }
        source += 0x10u;
        ++destination;
    } while (source != from + 0x1480u);
    const u32 last = from->entry_count;
    store_unaligned(game, to + 0x1480u, last);
    return to + 0x1484u;
}

// Copies a 0x1484-byte record from a1 to a0.
GT_FUNCTION(0x08AB7CD4u, copy_table_from_source, Word, (Game &game, Ptr<Object_08AB7CD4> to, Ptr<Object_08AB7CD4_1> from)) {
    const bool unaligned = ((from | to) & 3u) != 0;
    Ptr<Object_08AB7CD4_1> source = from;
    u32 destination = to;
    do {
        u32 block[4];
        for (u32 i = 0; i < 4; ++i)
            block[i] = unaligned ? load_unaligned(game, source + i * 4u) : u32(source->block[i]);
        for (u32 i = 0; i < 4; ++i) {
            if (unaligned) store_unaligned(game, destination + i * 4u, block[i]);
            else put(game, destination + i * 4u, block[i]);
        }
        ++source;
        destination += 0x10u;
    } while (source != from + 0x1480u);
    const u32 last = load_unaligned(game, from + 0x1480u);
    to->entry_count = last;
    return from + 0x1484u;
}

// Packs a direction into three signed bytes, the largest component scaled to 127.
GT_FUNCTION(0x08AD12B4u, pack_direction_to_bytes, Void, (Game &game, Ptr<Object_08AD12B4> out, Ptr<Vector3> vector)) {
    const float x = vector->x, y = vector->y;
    const float ax = std::fabs(x), ay = std::fabs(y);
    GT_FRAME(0x30u);
    GT_LOCAL(float[6], local_0, 0u);
    const float z = vector->z;
    const float az = std::fabs(z);
    local_0[3] = ax;
    local_0[4] = ay;
    local_0[5] = az;
    float largest = ax < ay ? ay : ax;
    largest = largest < az ? az : largest;
    const float scale = hot::psp_mul(1.0f / largest, 127.0f);
    local_0[0] = x;
    local_0[1] = y;
    local_0[2] = z;
    scale_vector3(game, &local_0[0], scale);
    const u32 first = truncate_word(local_0[0]);
    const u32 second = truncate_word(local_0[1]);
    out->f0 = static_cast<u8>(first);
    const u32 third = truncate_word(local_0[2]);
    out->f1 = static_cast<u8>(second);
    out->f2 = static_cast<u8>(third);
}

// Clamps two floats to a range, scales them to integers and passes them on.
GT_FUNCTION(0x08AE0180u, set_xy_from_floats, Word, (Game &game, u32 owner, u32, u32, u32, u32, u32, u32, u32, float x, float y)) {
    GT_FRAME(0x10u);
    float clamped_x = g_xy_clamp_high;
    if (x < clamped_x) {
        const float low = g_xy_clamp_low;
        if (x < low) clamped_x = low;
        else clamped_x = x;
    }
    float clamped_y = g_xy_clamp_high;
    if (y < clamped_y) {
        const float low = g_xy_clamp_low;
        if (y < low) clamped_y = low;
        else clamped_y = y;
    }
    const float scale = g_xy_scale;
    const u32 second = truncate_word(hot::psp_mul(clamped_y, scale));
    const u32 first = truncate_word(hot::psp_mul(clamped_x, scale));
    return set_clamped_xy(game, owner, first, second);
}

GT_FUNCTION(0x08AE1FC4u, set_value_pair_from_floats, Word, (Game &game, float x, float y)) {
    GT_FRAME(0x10u);
    float clamped_x = g_value_pair_clamp_high;
    if (x < clamped_x) {
        const float low = g_value_pair_clamp_low;
        if (x < low) clamped_x = low;
        else clamped_x = x;
    }
    float clamped_y = g_value_pair_clamp_high;
    if (y < clamped_y) {
        const float low = g_value_pair_clamp_low;
        if (y < low) clamped_y = low;
        else clamped_y = y;
    }
    const float scale = g_value_pair_scale;
    const u32 second = truncate_word(hot::psp_mul(clamped_y, scale));
    const u32 first = truncate_word(hot::psp_mul(clamped_x, scale));
    return set_clamped_value_pair(game, first, second);
}

} // namespace gt::game
