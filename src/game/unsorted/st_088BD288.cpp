// Structured rewrites of functions from 088BD288 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BD288 {

using namespace gt::game::structured;

namespace {

// Copies `count` bytes (a multiple of 16) in blocks of four words; byte-wise words when either pointer is unaligned.
static void copy_blocks_r479(Runtime &rt, u32 destination, u32 source, u32 count) {
    const u32 end = source + count;
    const bool aligned = ((source | destination) & 3u) == 0u;
    while (source != end) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) block[i] = aligned ? word(rt, source + 4u * i) : unaligned_word(rt, source + 4u * i);
        for (u32 i = 0u; i < 4u; ++i) {
            if (aligned) put(rt, destination + 4u * i, block[i]);
            else put_unaligned(rt, destination + 4u * i, block[i]);
        }
        source += 16u;
        destination += 16u;
    }
}
// add.s with the asm's operand order: a NaN operand comes back quieted, the first one's first.
static float add_single_r479(float a, float b) {
    if (std::isnan(a)) return float_of(bits_of(a) | 0x00400000u);
    if (std::isnan(b)) return float_of(bits_of(b) | 0x00400000u);
    return a + b;
}

} // namespace

// Speed factor from f12 = a and f13 = b (a <= b leaves f0 untouched): `holder` (+0x12 direction, +0x1C, +0x28), `params`
// (table object, +4 entries, +8/+0xC pair), `geometry` (+0x44/+0x48) and `density_record` (+4/+0x1A8) feed the 0x0894268C
// lookups, 0x089468C0 scaling, 0x088DF13C, 0x088BB4B8 blend, 0x08B49CC8 wrap and the geometry term. `extra` goes to 0x088BB4B8.
void func_088BD288(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 params = argument(ctx, 1);
    const u32 geometry = argument(ctx, 2);
    const u32 density_record = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const float a = float_argument(ctx, 0);
    const float b = float_argument(ctx, 1);
    if (a <= b) {
        give_float(ctx, 0.0f);
        return;
    }
    const s32 index = s8_at(rt, holder + 0x12u);
    const u32 table = call(rt, ctx, 0x0894268Cu, {word(rt, params), 0u, static_cast<u32>(index)});
    const u32 object = word(rt, params);
    const float scaled = psp_mul(float_at(rt, object + 0x13CCu), 0.5f) / float_at(rt, object + 0x328u);
    float total = float_at(rt, table + 4u * static_cast<u32>(index) + 8u);
    const u32 owner = call(rt, ctx, 0x0894268Cu, {object, 0u, static_cast<u32>(index)});
    const float factor0 = call_float(rt, ctx, 0x089468C0u, {owner + 0x224u}, {scaled});
    total = psp_mul(total, factor0);
    const u32 entry = call(rt, ctx, 0x0894268Cu, {word(rt, params), 0u, static_cast<u32>(index)});
    total = psp_mul(total, float_at(rt, entry + 0x16Cu));
    const u32 table_owner = word(rt, params);
    total = psp_mul(total, float_at(rt, table_owner + 0x137Cu));
    total = psp_mul(total, float_at(rt, table_owner + 0x1350u));
    const u32 object2 = call(rt, ctx, 0x088DF13Cu, {word(rt, params + 8u), word(rt, params + 0xCu)});
    float factor = total;
    if (word(rt, object2 + 0x54u) == 0u) {
        const u32 elements = word(rt, params + 4u);
        float sum = 0.0f;
        u32 counted = 0u;
        for (u32 attempt = 0u; attempt < 4u; ++attempt) {
            if (attempt < 2u) {
                sum = sum + float_at(rt, elements + 0x118u * attempt + 0xCCu);
                ++counted;
            }
        }
        if (counted != 0u) factor = psp_mul(total, sum) / static_cast<float>(counted);
    }
    const u32 spec = word(rt, params);  // read again after 0x088DF13C
    const float density = float_at(rt, density_record + 4u);
    const float over = float_at(rt, density_record + 0x1A8u);
    if (!(density <= 0.0f)) {
        const float threshold = float_at(rt, spec + 0x1360u);
        if (!(threshold < float_of(0x425E38E4u)) && s16_at(rt, spec + 0x13E0u) < 0x1F4) {
            factor = psp_mul(factor, density);
        }
    }
    if (0.0f < over) {
        const float rest = 1.0f - over;
        const float push = call_float(rt, ctx, 0x088BB4B8u, {static_cast<u32>(index), density_record, extra}, {a});
        float combined = rest + psp_mul(over, push);
        if (combined < float_of(0x3DCCCCCDu)) combined = float_of(0x3DCCCCCDu);
        factor = psp_mul(factor, combined);
    }
    float f2 = float_at(rt, geometry + 0x48u);
    const float g1 = float_at(rt, geometry + 0x44u);
    const float g0 = psp_mul(b, g1);
    const float g2 = psp_mul(a, g1);
    const float h0 = psp_mul(b, g0);
    const float h1 = psp_mul(a, g2);
    const float i0 = h0 + 1.0f;
    const float i1 = h1 + 1.0f;
    if (u8_at(rt, holder + 0x28u) == 1u) f2 = 0.0f;
    const float sum1 = f2 + i0;
    const float sum2 = f2 + i1;
    float speed = psp_mul(factor, float_of(0x411CCCCDu));
    float ceiling = float_at(rt, spec + 0x13ACu);
    speed = psp_mul(speed, sum2 + sum1);
    speed = psp_mul(speed, 0.5f);
    speed = speed + speed;
    const float divisor = 1.0f / speed;
    if (ceiling < divisor) ceiling = divisor;
    const float wrap = call_float(rt, ctx, 0x08B49CC8u, {}, {float_at(rt, holder + 0x1Cu)});
    give_float(ctx, psp_mul(psp_mul(ceiling, 1.0f - wrap), psp_mul(a + b, a - b)) + 0.0f);
}

// Updates the object at a0: saves the float at +0x13C to +0xE8, classifies 0x088CEF88's result over it into a mode at
// +0xE0, stores 0x088CEF98's float at +0xEC + 4 * 0x088CF6D0(), and adds +0xD4 into +0xD0.
void func_088CF6D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    put_float(rt, frame.at(0x10u), float_argument(ctx, 8u));  // the caller's f20
    const float saved_value = float_at(rt, object + 0x13Cu);
    const float ratio = call_float(rt, ctx, 0x088CEF88u, {object}) / saved_value;
    put_float(rt, object + 0xE8u, saved_value);
    if (ratio < float_of(0x3D4CCCCDu)) {
        put(rt, object + 0xE0u, 0u);
    } else {
        u32 mode = 4u;
        if (ratio < float_of(0x3DCCCCCDu)) mode = 1u;
        else if (ratio < float_of(0x3E19999Au)) mode = 2u;
        else if (ratio < float_of(0x3E4CCCCDu)) mode = 3u;
        put(rt, object + 0xE0u, mode);
        give(ctx, mode);
    }
    const u32 index = call(rt, ctx, 0x088CF6D0u, {object});
    const float value = call_float(rt, ctx, 0x088CEF98u, {object});
    const float first = float_at(rt, object + 0xD0u);
    const float second = float_at(rt, object + 0xD4u);
    put_float(rt, object + 0xECu + index * 4u, value);
    put(rt, object + 0xD4u, 0u);
    put_float(rt, object + 0xD0u, add_single_r479(first, second));
}

// Returns 0 when word(a0 + 0xC0) < word(a0 + 0x64) (signed); else the integer at a0 + 0xB8 converted to float times the result of
// 0x088CF8B0(a0), truncated toward zero.
void func_088CF978(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (s32_at(rt, self + 0xC0u) < s32_at(rt, self + 0x64u)) {
        give(ctx, 0u);
        return;
    }
    const float scale = static_cast<float>(s32_at(rt, self + 0xB8u));
    const float value = call_float(rt, ctx, 0x088CF8B0u, {self, argument(ctx, 1), 0u}, {float_argument(ctx, 0)});
    give(ctx, static_cast<u32>(gt::trunc_word(scale * value)));
}

// (holder, source): copies 0x60 bytes, then (after re-reading *holder) 0x20 bytes and two bytes from source to *holder,
// then (after re-reading *holder) 0x90 bytes and four bytes; v0 = source + 0x088D47EC().
void func_088D5588(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    copy_blocks_r479(rt, word(rt, holder), source, 0x60u);
    u32 destination = word(rt, holder);
    copy_blocks_r479(rt, destination + 0x60u, source + 0x60u, 0x20u);
    put8(rt, destination + 0x80u, u8_at(rt, source + 0x80u));
    put8(rt, destination + 0x81u, u8_at(rt, source + 0x81u));
    destination = word(rt, holder);
    copy_blocks_r479(rt, destination + 0x82u, source + 0x82u, 0x90u);
    if ((((source + 0x82u) | (destination + 0x82u)) & 3u) == 0u) {
        put(rt, destination + 0x112u, word(rt, source + 0x112u));
    } else {
        put_unaligned(rt, destination + 0x112u, unaligned_word(rt, source + 0x112u));
    }
    const u32 size = call(rt, ctx, 0x088D47ECu);
    give(ctx, source + size);
}

// (object, a1, a2, a3): 0x089624FC(object + 0x6A4, a1, a2, a3); when it answers non-zero: 0x088D5ED0(object + 4, 0, a2, a3),
// stores a2 at +0x6C0 and a3 at +0x6C4, 0x088FE2B4(word(object + 0x14)), 0x08B28C74(object + 0x6CC); v0 = 1 then, else 0.
void func_088D80D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call(rt, ctx, 0x089624FCu, {object + 0x6A4u, first, second, third});
    u32 result = 0u;
    if (answer != 0u) {
        call(rt, ctx, 0x088D5ED0u, {object + 4u, 0u, second, third, 0u});
        const u32 field_14 = word(rt, object + 0x14u);
        put(rt, object + 0x6C0u, second);
        put(rt, object + 0x6C4u, third);
        call(rt, ctx, 0x088FE2B4u, {field_14});
        call(rt, ctx, 0x08B28C74u, {object + 0x6CCu});
        result = 1u;
    }
    give(ctx, result);
}

} // namespace st_088BD288
} // namespace gt::game

GT_DECOMP(0x088BD288u, gt::game::st_088BD288::func_088BD288, gt::ReturnKind::Float);
GT_DECOMP(0x088CF6D8u, gt::game::st_088BD288::func_088CF6D8, gt::ReturnKind::Word);
GT_DECOMP(0x088CF978u, gt::game::st_088BD288::func_088CF978, gt::ReturnKind::Word);
GT_DECOMP(0x088D5588u, gt::game::st_088BD288::func_088D5588, gt::ReturnKind::Word);
GT_DECOMP(0x088D80D4u, gt::game::st_088BD288::func_088D80D4, gt::ReturnKind::Word);
