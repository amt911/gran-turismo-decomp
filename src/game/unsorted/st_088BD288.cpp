// Structured rewrites of functions from 088BD288 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_088BD288
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088BD288;

// Speed factor from f12 = a and f13 = b (a <= b leaves f0 untouched): `holder` (+0x12 direction, +0x1C, +0x28), `params`
// (table object, +4 entries, +8/+0xC pair), `geometry` (+0x44/+0x48) and `density_record` (+4/+0x1A8) feed the 0x0894268C
// lookups, 0x089468C0 scaling, 0x088DF13C, 0x088BB4B8 blend, 0x08B49CC8 wrap and the geometry term. `extra` goes to 0x088BB4B8.
GT_FUNCTION(0x088BD288u, func_088BD288, Float,
            (Game &game, u32 holder, u32 params, u32 geometry, u32 density_record, u32 extra, float a, float b)) {
    Frame frame(game, 0x40u);
    if (a <= b) {
        return 0.0f;
    }
    const s32 index = s8_at(game, holder + 0x12u);
    const u32 table = func_0894268C(game, word(game, params), 0u, static_cast<u32>(index));
    const u32 object = word(game, params);
    const float scaled = psp_mul(float_at(game, object + 0x13CCu), 0.5f) / float_at(game, object + 0x328u);
    float total = float_at(game, table + 4u * static_cast<u32>(index) + 8u);
    const u32 owner = func_0894268C(game, object, 0u, static_cast<u32>(index));
    const float factor0 = func_089468C0(game, owner + 0x224u, scaled);
    total = psp_mul(total, factor0);
    const u32 entry = func_0894268C(game, word(game, params), 0u, static_cast<u32>(index));
    total = psp_mul(total, float_at(game, entry + 0x16Cu));
    const u32 table_owner = word(game, params);
    total = psp_mul(total, float_at(game, table_owner + 0x137Cu));
    total = psp_mul(total, float_at(game, table_owner + 0x1350u));
    const u32 object2 = func_088DF13C(game, word(game, params + 8u), word(game, params + 0xCu));
    float factor = total;
    if (word(game, object2 + 0x54u) == 0u) {
        const u32 elements = word(game, params + 4u);
        float sum = 0.0f;
        u32 counted = 0u;
        for (u32 attempt = 0u; attempt < 4u; ++attempt) {
            if (attempt < 2u) {
                sum = sum + float_at(game, elements + 0x118u * attempt + 0xCCu);
                ++counted;
            }
        }
        if (counted != 0u) factor = psp_mul(total, sum) / static_cast<float>(counted);
    }
    const u32 spec = word(game, params);  // read again after 0x088DF13C
    const float density = float_at(game, density_record + 4u);
    const float over = float_at(game, density_record + 0x1A8u);
    if (!(density <= 0.0f)) {
        const float threshold = float_at(game, spec + 0x1360u);
        if (!(threshold < float_of(0x425E38E4u)) && s16_at(game, spec + 0x13E0u) < 0x1F4) {
            factor = psp_mul(factor, density);
        }
    }
    if (0.0f < over) {
        const float rest = 1.0f - over;
        const float push = func_088BB4B8(game, static_cast<u32>(index), density_record, extra, a);
        float combined = rest + psp_mul(over, push);
        if (combined < float_of(0x3DCCCCCDu)) combined = float_of(0x3DCCCCCDu);
        factor = psp_mul(factor, combined);
    }
    float f2 = float_at(game, geometry + 0x48u);
    const float g1 = float_at(game, geometry + 0x44u);
    const float g0 = psp_mul(b, g1);
    const float g2 = psp_mul(a, g1);
    const float h0 = psp_mul(b, g0);
    const float h1 = psp_mul(a, g2);
    const float i0 = h0 + 1.0f;
    const float i1 = h1 + 1.0f;
    if (u8_at(game, holder + 0x28u) == 1u) f2 = 0.0f;
    const float sum1 = f2 + i0;
    const float sum2 = f2 + i1;
    float speed = psp_mul(factor, float_of(0x411CCCCDu));
    float ceiling = float_at(game, spec + 0x13ACu);
    speed = psp_mul(speed, sum2 + sum1);
    speed = psp_mul(speed, 0.5f);
    speed = speed + speed;
    const float divisor = 1.0f / speed;
    if (ceiling < divisor) ceiling = divisor;
    const float wrap = func_08B49CC8(game, float_at(game, holder + 0x1Cu));
    return psp_mul(psp_mul(ceiling, 1.0f - wrap), psp_mul(a + b, a - b)) + 0.0f;
}

// Returns 0 when word(a0 + 0xC0) < word(a0 + 0x64) (signed); else the integer at a0 + 0xB8 converted to float times the result of
// 0x088CF8B0(a0), truncated toward zero.
GT_FUNCTION(0x088CF978u, func_088CF978, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    if (s32_at(game, self + 0xC0u) < s32_at(game, self + 0x64u)) {
        return 0u;
    }
    const float scale = static_cast<float>(s32_at(game, self + 0xB8u));
    const float value = func_088CF8B0(game, self);
    return static_cast<u32>(gt::trunc_word(scale * value));
}

// (holder, source): copies 0x60 bytes, then (after re-reading *holder) 0x20 bytes and two bytes from source to *holder,
// then (after re-reading *holder) 0x90 bytes and four bytes; v0 = source + 0x088D47EC().
GT_FUNCTION(0x088D5588u, func_088D5588, Void, (Game &game, u32 holder, u32 source)) {
    Frame frame(game, 0x10u);
    copy_blocks_r479(game, word(game, holder), source, 0x60u);
    u32 destination = word(game, holder);
    copy_blocks_r479(game, destination + 0x60u, source + 0x60u, 0x20u);
    put8(game, destination + 0x80u, u8_at(game, source + 0x80u));
    put8(game, destination + 0x81u, u8_at(game, source + 0x81u));
    destination = word(game, holder);
    copy_blocks_r479(game, destination + 0x82u, source + 0x82u, 0x90u);
    if ((((source + 0x82u) | (destination + 0x82u)) & 3u) == 0u) {
        put(game, destination + 0x112u, word(game, source + 0x112u));
    } else {
        put_unaligned(game, destination + 0x112u, unaligned_word(game, source + 0x112u));
    }
    func_088D47EC(game);
}

// (object, a1, a2, a3): 0x089624FC(object + 0x6A4, a1, a2, a3); when it answers non-zero: 0x088D5ED0(object + 4, 0, a2, a3),
// stores a2 at +0x6C0 and a3 at +0x6C4, 0x088FE2B4(word(object + 0x14)), 0x08B28C74(object + 0x6CC); v0 = 1 then, else 0.
GT_FUNCTION(0x088D80D4u, func_088D80D4, Void, (Game &game, u32 object, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x10u);
    const u32 answer = func_089624FC(game, object + 0x6A4u);
    if (answer != 0u) {
        func_088D5ED0(game, object + 4u, 0u, second, third, 0u);
        const u32 field_14 = word(game, object + 0x14u);
        put(game, object + 0x6C0u, second);
        put(game, object + 0x6C4u, third);
        func_088FE2B4(game, field_14);
        func_08B28C74(game, object + 0x6CCu);
    }
}

} // namespace gt::game

GT_DECOMP(0x088CF6D8u, gt::game::st_088BD288::func_088CF6D8, gt::ReturnKind::Word);
