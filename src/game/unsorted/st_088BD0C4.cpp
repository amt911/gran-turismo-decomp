// Structured rewrites of functions from 088BD0C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BD0C4 {

using namespace gt::game::structured;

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
    const float density = float_at(rt, density_record + 4u);
    const float over = float_at(rt, density_record + 0x1A8u);
    if (!(density <= 0.0f)) {
        const float threshold = float_at(rt, object + 0x1360u);
        if (!(threshold < float_of(0x425E38E4u)) && s16_at(rt, object + 0x13E0u) < 0x1F4) {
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
    float ceiling = float_at(rt, object + 0x13ACu);
    speed = psp_mul(speed, sum2 + sum1);
    speed = psp_mul(speed, 0.5f);
    speed = speed + speed;
    const float divisor = 1.0f / speed;
    if (ceiling < divisor) ceiling = divisor;
    const float wrap = call_float(rt, ctx, 0x08B49CC8u, {}, {float_at(rt, holder + 0x1Cu)});
    give_float(ctx, psp_mul(psp_mul(ceiling, 1.0f - wrap), psp_mul(a + b, a - b)) + 0.0f);
}

} // namespace st_088BD0C4
} // namespace gt::game

GT_DECOMP(0x088BD288u, gt::game::st_088BD0C4::func_088BD288, gt::ReturnKind::Float);
