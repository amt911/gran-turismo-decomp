// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 ins(u32 base, u32 value, unsigned pos, unsigned size) {
    const u32 mask = ((size >= 32u) ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (base & ~mask) | ((value << pos) & mask);
}

} // namespace

// 0x08882558: applies the dirty bits at a0+0x16E0, copying the staged floats into the live block for every bit set (bit 0 the
// three and four-float blocks at 0xC18 / 0xC3C, 0x40 the 0x1B8 value, 2 the 0xC08 block, 4 and 8 the four-step arrays, 0x10
// and 0x20 the per-step scalars with the 100000.0 fallback for a zero byte, 0x80..0x1000 single values, 0x2000 a 4-bit
// field, 0x4000 the four floats at 0xCD0). The 0x1B8 value is scaled by 0x16E8 on every call and the 0x590 slots by
// 0x16E4 * pi/180 when that is not zero; v0 = the 0x4000 bit at the end.
GT_FUNCTION(0x08882558u, func_08882558, Void, (Game &game, u32 object)) {
    const u32 flags_address = object + 0x16E0u;
    const u32 flags = word(game, flags_address);

    if ((flags & 1u) != 0u) {
        for (u32 i = 0u; i < 3u; ++i) put(game, object + 0x140u + i * 4u, word(game, object + 0xC18u + i * 4u));
        for (u32 i = 0u; i < 4u; ++i) put(game, object + 0x164u + i * 4u, word(game, object + 0xC3Cu + i * 4u));
    }
    if ((flags & 0x40u) != 0u) put(game, object + 0x1B8u, word(game, object + 0xC90u));
    put_float(game, object + 0x1B8u, hot::psp_mul(float_at(game, object + 0x1B8u), float_at(game, object + 0x16E8u)));
    if ((flags & 2u) != 0u) {
        for (u32 i = 0u; i < 4u; ++i) put(game, object + 0x130u + i * 4u, word(game, object + 0xC08u + i * 4u));
    }
    if ((flags & 4u) != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 source = object + 0x1060u + i * 0x24u;
            const u32 dest = source - 0xAC4u;
            put(game, dest + 0x0u, word(game, source + 0x14u));
            put(game, dest + 0x4u, word(game, source + 0x18u));
            put(game, dest + 0x8u, word(game, source + 0x1Cu));
        }
    }
    if ((flags & 8u) != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            put(game, object + 0x588u + i * 0x24u, word(game, object + 0x1060u + i * 0x24u));
            put(game, object + 0x590u + i * 0x24u, word(game, object + 0x1068u + i * 0x24u));
            put(game, object + 0x58Cu + i * 0x24u, word(game, object + 0x1064u + i * 0x24u));
        }
    }
    const float degrees = float_at(game, object + 0x16E4u);
    if (degrees != 0.0f) {
        const float radians = hot::psp_mul(degrees, std::bit_cast<float>(0x3C8EFA35u));
        for (u32 i = 0u; i < 2u; ++i) put_float(game, object + 0x590u + i * 0x24u, radians);
    }
    if ((flags & 0x10u) != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            put(game, object + 0x594u + i * 0x24u, word(game, object + 0x106Cu + i * 0x24u));
            put(game, object + 0x2D0u + i * 0xB8u, word(game, object + 0x2D0u + i * 0xB8u + 0xAD8u));
        }
    }
    if ((flags & 0x20u) != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 byte = u8_at(game, object + 0xDC4u + i * 0xB8u);
            put8(game, object + 0x2ECu + i * 0xB8u, byte);
            if (byte == 0u) put_float(game, object + 0x594u + i * 0x24u, std::bit_cast<float>(0x47C35000u));
        }
    }
    if ((flags & 0x80u) != 0u) {
        put(game, object + 0x194u, word(game, object + 0xC6Cu));
        put(game, object + 0x198u, word(game, object + 0xC70u));
    }
    if ((flags & 0x100u) != 0u) put(game, object + 0x1A4u, word(game, object + 0xC7Cu));
    if ((flags & 0x200u) != 0u) put(game, object + 0x1A8u, word(game, object + 0xC80u));
    if ((flags & 0x400u) != 0u) put(game, object + 0x1B0u, word(game, object + 0xC88u));
    if ((flags & 0x800u) != 0u) put(game, object + 0x1B4u, word(game, object + 0xC8Cu));
    if ((flags & 0x1000u) != 0u) {
        const u32 field = word(game, object + 0x16C0u) >> 10;
        put(game, object + 0xBE8u, ins(word(game, object + 0xBE8u), field, 10u, 4u));
    }
    if ((flags & 0x2000u) != 0u) {
        put(game, object + 0x188u, word(game, object + 0xC60u));
        put(game, object + 0x190u, word(game, object + 0xC68u));
    }
    if ((flags & 0x4000u) != 0u) {
        put(game, object + 0x1F8u, word(game, object + 0xCD0u));
        put(game, object + 0x1FCu, word(game, object + 0xCD4u));
        put(game, object + 0x200u, word(game, object + 0xCD8u));
        put(game, object + 0x204u, word(game, object + 0xCDCu));
    }
}

} // namespace gt::game
