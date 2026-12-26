// Functions that share the helpers of this file.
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

u32 load_unaligned(Runtime &rt, u32 address) {
    u32 value = 0;
    for (u32 byte = 0; byte < 4; ++byte) value |= static_cast<u32>(u8_at(rt, address + byte)) << (byte * 8u);
    return value;
}

void store_unaligned(Runtime &rt, u32 address, u32 value) {
    for (u32 byte = 0; byte < 4; ++byte) put8(rt, address + byte, static_cast<u8>(value >> (byte * 8u)));
}

} // namespace

// Copies a 0x1484-byte record from a0 to a1.
GT_FUNCTION(0x08AB7C1Cu, func_08AB7C1C, Word, (Game &game, u32 from, u32 to)) {
    const bool unaligned = ((from | to) & 3u) != 0;
    u32 source = from;
    u32 destination = to;
    do {
        u32 block[4];
        for (u32 i = 0; i < 4; ++i)
            block[i] = unaligned ? load_unaligned(game, source + i * 4u) : word(game, source + i * 4u);
        for (u32 i = 0; i < 4; ++i) {
            if (unaligned) store_unaligned(game, destination + i * 4u, block[i]);
            else put(game, destination + i * 4u, block[i]);
        }
        source += 0x10u;
        destination += 0x10u;
    } while (source != from + 0x1480u);
    const u32 last = word(game, from + 0x1480u);
    store_unaligned(game, to + 0x1480u, last);
    return to + 0x1484u;
}

// Copies a 0x1484-byte record from a1 to a0.
GT_FUNCTION(0x08AB7CD4u, func_08AB7CD4, Word, (Game &game, u32 to, u32 from)) {
    const bool unaligned = ((from | to) & 3u) != 0;
    u32 source = from;
    u32 destination = to;
    do {
        u32 block[4];
        for (u32 i = 0; i < 4; ++i)
            block[i] = unaligned ? load_unaligned(game, source + i * 4u) : word(game, source + i * 4u);
        for (u32 i = 0; i < 4; ++i) {
            if (unaligned) store_unaligned(game, destination + i * 4u, block[i]);
            else put(game, destination + i * 4u, block[i]);
        }
        source += 0x10u;
        destination += 0x10u;
    } while (source != from + 0x1480u);
    const u32 last = load_unaligned(game, from + 0x1480u);
    put(game, to + 0x1480u, last);
    return from + 0x1484u;
}

// Packs a direction into three signed bytes, the largest component scaled to 127.
GT_FUNCTION(0x08AD12B4u, func_08AD12B4, Void, (Game &game, u32 out, u32 vector)) {
    const float x = float_at(game, vector + 0x0u), y = float_at(game, vector + 0x4u);
    const float ax = std::fabs(x), ay = std::fabs(y);
    Frame frame(game, 0x30u);
    const float z = float_at(game, vector + 0x8u);
    const float az = std::fabs(z);
    put_float(game, frame.at(0xCu), ax);
    put_float(game, frame.at(0x10u), ay);
    put_float(game, frame.at(0x14u), az);
    float largest = ax < ay ? ay : ax;
    largest = largest < az ? az : largest;
    const float scale = hot::psp_mul(1.0f / largest, 127.0f);
    put_float(game, frame.at(0x0u), x);
    put_float(game, frame.at(0x4u), y);
    put_float(game, frame.at(0x8u), z);
    func_08B4A5E8(game, frame.at(0u), scale);
    const u32 first = truncate_word(float_at(game, frame.at(0x0u)));
    const u32 second = truncate_word(float_at(game, frame.at(0x4u)));
    put8(game, out + 0x0u, static_cast<u8>(first));
    const u32 third = truncate_word(float_at(game, frame.at(0x8u)));
    put8(game, out + 0x1u, static_cast<u8>(second));
    put8(game, out + 0x2u, static_cast<u8>(third));
}

// Clamps two floats to a range, scales them to integers and passes them on.
GT_FUNCTION(0x08AE0180u, func_08AE0180, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32, float x, float y)) {
    Frame frame(game, 0x10u);
    float clamped_x = float_at(game, 0x08CB6078u);
    if (x < clamped_x) {
        const float low = float_at(game, 0x08CB607Cu);
        if (x < low) clamped_x = low;
        else clamped_x = x;
    }
    float clamped_y = float_at(game, 0x08CB6078u);
    if (y < clamped_y) {
        const float low = float_at(game, 0x08CB607Cu);
        if (y < low) clamped_y = low;
        else clamped_y = y;
    }
    const float scale = float_at(game, 0x08CB6080u);
    const u32 second = truncate_word(hot::psp_mul(clamped_y, scale));
    const u32 first = truncate_word(hot::psp_mul(clamped_x, scale));
    return func_08AE006C(game, a0, first, second);
}

GT_FUNCTION(0x08AE1FC4u, func_08AE1FC4, Word, (Game &game, float x, float y)) {
    Frame frame(game, 0x10u);
    float clamped_x = float_at(game, 0x08CB6108u);
    if (x < clamped_x) {
        const float low = float_at(game, 0x08CB610Cu);
        if (x < low) clamped_x = low;
        else clamped_x = x;
    }
    float clamped_y = float_at(game, 0x08CB6108u);
    if (y < clamped_y) {
        const float low = float_at(game, 0x08CB610Cu);
        if (y < low) clamped_y = low;
        else clamped_y = y;
    }
    const float scale = float_at(game, 0x08CB6110u);
    const u32 second = truncate_word(hot::psp_mul(clamped_y, scale));
    const u32 first = truncate_word(hot::psp_mul(clamped_x, scale));
    return func_08AE1EE4(game, first, second);
}

} // namespace gt::game
