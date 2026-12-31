// Functions that share the helpers of this file.
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08882558u, apply_staged_values, Void, (Game &game, Ptr<Object_088819D0> object)) {
    const Ptr<Object_08882558_flags_address> flags_address = address_of(object->flags);
    const u32 flags = flags_address->flags;

    if ((flags & 1u) != 0u) {
        for (u32 i = 0u; i < 3u; ++i) put(game, object + 0x140u + i * 4u, object->fC18[i]);
        for (u32 i = 0u; i < 4u; ++i) put(game, object + 0x164u + i * 4u, object->fC3C[i]);
    }
    if ((flags & 0x40u) != 0u) put(game, object + 0x1B8u, object->fC90);
    put_float(game, object + 0x1B8u, hot::psp_mul(float_at(game, object + 0x1B8u), object->scale_factor));
    if ((flags & 2u) != 0u) {
        for (u32 i = 0u; i < 4u; ++i) put(game, object + 0x130u + i * 4u, object->fC08[i]);
    }
    if ((flags & 4u) != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            const Ptr<Object_08882558_source> source = object + 0x1060u + i * 0x24u;
            const Ptr<Object_08882558_dest> dest = source - 0xAC4u;
            dest->f0 = source->f14;
            dest->f4 = source->f18;
            dest->f8 = source->f1C;
        }
    }
    if ((flags & 8u) != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            bits(object->transform.shapes[i].f0) = word(game, object + 0x1060u + i * 0x24u);
            bits(object->transform.shapes[i].f8) = word(game, object + 0x1068u + i * 0x24u);
            bits(object->transform.shapes[i].f4) = word(game, object + 0x1064u + i * 0x24u);
        }
    }
    const float degrees = object->degrees;
    if (degrees != 0.0f) {
        const float radians = hot::psp_mul(degrees, std::bit_cast<float>(0x3C8EFA35u));
        for (u32 i = 0u; i < 2u; ++i) object->transform.shapes[i].f8 = radians;
    }
    if ((flags & 0x10u) != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            bits(object->transform.shapes[i].fC) = word(game, object + 0x106Cu + i * 0x24u);
            put(game, object + 0x2D0u + i * 0xB8u, object->fDA8[i].f0);
        }
    }
    if ((flags & 0x20u) != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 byte = object->fDA8[i].f1C;
            object->transform.parts[i].f44 = byte;
            if (byte == 0u) object->transform.shapes[i].fC = std::bit_cast<float>(0x47C35000u);
        }
    }
    if ((flags & 0x80u) != 0u) {
        put(game, object + 0x194u, object->fC6C);
        put(game, object + 0x198u, object->fC70);
    }
    if ((flags & 0x100u) != 0u) put(game, object + 0x1A4u, object->fC7C);
    if ((flags & 0x200u) != 0u) put(game, object + 0x1A8u, object->fC80);
    if ((flags & 0x400u) != 0u) put(game, object + 0x1B0u, object->fC88);
    if ((flags & 0x800u) != 0u) put(game, object + 0x1B4u, object->fC8C);
    if ((flags & 0x1000u) != 0u) {
        const u32 field = object->f16C0 >> 10;
        object->transform.fAB8 = ins(object->transform.fAB8, field, 10u, 4u);
    }
    if ((flags & 0x2000u) != 0u) {
        put(game, object + 0x188u, object->fC60);
        put(game, object + 0x190u, object->fC68);
    }
    if ((flags & 0x4000u) != 0u) {
        bits(object->transform.fC8[0u]) = object->fCD0;
        bits(object->transform.fC8[1u]) = object->fCD4;
        bits(object->transform.fC8[2u]) = object->fCD8;
        bits(object->transform.fC8[3u]) = object->fCDC;
    }
}

} // namespace gt::game
