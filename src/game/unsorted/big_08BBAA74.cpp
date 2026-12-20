// 0x08BBAA74 (a0 = self, a1 = actor), rewritten from the asm. Returns 0 when self[8] (the world) is null. Else
// 0x08B56790(1, frame + 0x3C, 0, 0) and 0x08B55140(0x65, 0xD, frame + 0xC); scale = the float at 0x08CE9ECC, its square
// the limit base; pos = 0x08AF26F0(actor), dir = 0x08AF2724(actor), value = world[0x68] -> 0x08AF8904(world, value).
// For each of the count (virtual slot 8 of self[0xC]) elements, slot 0xC(list, index, frame + 0x1C) fills a half at
// frame + 0x1C, a box pointer at frame + 0x20 and a point pointer at frame + 0x24. The record is
// *(world[0xA4] + 4 * half(world[0x30] + 96 * element + 0x2C)); the element is skipped when limit * radius^2 < the
// squared distance of the point to pos, or when the dot product of the offset with dir is below radius * -2. A passing
// element runs the transform calls (0x08B4B114, 0x08AF52E4 ... 0x08AF9E88) and always the closing set (0x08B569A0,
// 0x08B566BC, 0x08B56364, 0x08AF9E88, 0x08B56940). Last 0x08AF8434(world); v0 is that call's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BBAA74 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_f(rt, ctx, target, arguments).v0;
}

s32 half_s(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

void func_08BBAA74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 actor = ctx.gpr[5];
    GuestFrame frame(ctx, 0x160u);
    if (word(rt, self + 8u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x08B56790u, {1u, frame.at(0x3Cu), 0u, 0u});
    call(rt, ctx, 0x08B55140u, {0x65u, 0xDu, frame.at(0xCu)});
    const float scale = float_at(rt, 0x08CE9ECCu);
    const float limit = psp_mul(scale, scale);
    const u32 position = call(rt, ctx, 0x08AF26F0u, {actor});
    const u32 direction = call(rt, ctx, 0x08AF2724u, {actor});
    const u32 value = word(rt, word(rt, self + 8u) + 0x68u);
    call(rt, ctx, 0x08AF8904u, {word(rt, self + 8u), value});
    const u32 list = word(rt, self + 0xCu);
    const s32 count = static_cast<s32>(call(rt, ctx, word(rt, word(rt, list) + 8u), {list}));
    if (count > 0) {
        put(rt, frame.at(0x10Cu), position + 4u);
        put(rt, frame.at(0x108u), position + 8u);
        for (s32 index = 0; index != count; ++index) {
            const u32 elements = word(rt, self + 0xCu);
            call(rt, ctx, word(rt, word(rt, elements) + 0xCu), {elements, static_cast<u32>(index), frame.at(0x1Cu)});
            const u32 world = word(rt, self + 8u);
            const s32 element = half_s(rt, frame.at(0x1Cu));
            const u32 point = word(rt, frame.at(0x24u));
            const u32 row = static_cast<u32>(element) * 96u + word(rt, world + 0x30u);
            const u32 record = word(rt, word(rt, world + 0xA4u) + (static_cast<u32>(half_s(rt, row + 0x2Cu)) << 2));
            const float dx = float_at(rt, point) - float_at(rt, position);
            const float dy = float_at(rt, point + 4u) - float_at(rt, word(rt, frame.at(0x10Cu)));
            const float dz = float_at(rt, point + 8u) - float_at(rt, word(rt, frame.at(0x108u)));
            const float radius = float_at(rt, record + 0x20u);
            const float distance = (psp_mul(dx, dx) + psp_mul(dy, dy)) + psp_mul(dz, dz);
            if (psp_mul(limit, psp_mul(radius, radius)) < distance) continue;
            const float along = (psp_mul(dx, float_at(rt, direction)) + psp_mul(dy, float_at(rt, direction + 4u))) +
                                psp_mul(dz, float_at(rt, direction + 8u));
            if (along < psp_mul(radius, std::bit_cast<float>(0xC0000000u))) continue;

            const u32 box = word(rt, frame.at(0x20u));
            put(rt, frame.at(0x2Cu), word(rt, box));
            put(rt, frame.at(0x30u), word(rt, box + 4u));
            put(rt, frame.at(0x34u), word(rt, box + 8u));
            put(rt, frame.at(0x38u), word(rt, box + 0xCu));
            put(rt, frame.at(0x110u), record + 0x24u);
            put(rt, frame.at(0x104u), record + 0x28u);
            put(rt, frame.at(0x100u), record + 0x2Cu);
            call_f(rt, ctx, 0x08B4B114u, {frame.at(0x2Cu), frame.at(0x80u)},
                   {float_at(rt, point), float_at(rt, point + 4u), float_at(rt, point + 8u)});
            const u32 plane = word(rt, frame.at(0x28u));
            put_float(rt, frame.at(0u), float_at(rt, point));
            const float sum = psp_mul(float_at(rt, plane), float_at(rt, point)) +
                              psp_mul(float_at(rt, plane + 8u), float_at(rt, point + 8u));
            put_float(rt, frame.at(4u), (-(sum + float_at(rt, plane + 0xCu))) / float_at(rt, plane + 4u));
            put_float(rt, frame.at(8u), float_at(rt, point + 8u));
            const float gap = call_f(rt, ctx, 0x08AF52E4u, {plane, frame.at(0u), frame.at(0x3Cu)}).f0;
            if (0.0f < gap) {
                put(rt, frame.at(0x104u), record + 0x28u);
                put(rt, frame.at(0x100u), record + 0x2Cu);
                call_f(rt, ctx, 0x08B5894Cu, {}, {psp_mul(gap, std::bit_cast<float>(0xBCA3D70Au))});
                call(rt, ctx, 0x08B569A0u);
                call(rt, ctx, 0x08AF5394u, {frame.at(0xC0u), frame.at(0xCu), word(rt, frame.at(0x28u))});
                call(rt, ctx, 0x08B566BCu, {frame.at(0xC0u)});
                call(rt, ctx, 0x08B566BCu, {frame.at(0x80u)});
                call_f(rt, ctx, 0x08B56364u, {},
                       {-float_at(rt, record + 0x24u), -float_at(rt, record + 0x28u), -float_at(rt, record + 0x2Cu)});
                const u32 slot = (static_cast<u32>(half_s(rt, frame.at(0x1Cu))) << 1) + 1u;
                call(rt, ctx, 0x08AF9E88u, {word(rt, self + 8u), slot, value, 0u});
                call(rt, ctx, 0x08B56940u);
                call_f(rt, ctx, 0x08B5894Cu, {}, {0.0f});
            }
            call(rt, ctx, 0x08B569A0u);
            call(rt, ctx, 0x08B566BCu, {frame.at(0x80u)});
            call_f(rt, ctx, 0x08B56364u, {},
                   {-float_at(rt, word(rt, frame.at(0x110u))), -float_at(rt, word(rt, frame.at(0x104u))),
                    -float_at(rt, word(rt, frame.at(0x100u)))});
            const u32 half_slot = static_cast<u32>(half_s(rt, frame.at(0x1Cu))) << 1;
            const u32 current = word(rt, self + 8u);
            const u32 extra = call(rt, ctx, 0x08AF2954u, {actor});
            call(rt, ctx, 0x08AF9E88u, {current, half_slot, value, extra});
            call(rt, ctx, 0x08B56940u);
        }
    }
    call(rt, ctx, 0x08AF8434u, {word(rt, self + 8u)});
}

} // namespace
} // namespace big_08BBAA74
} // namespace gt::game

GT_DECOMP(0x08BBAA74u, gt::game::big_08BBAA74::func_08BBAA74, gt::ReturnKind::Word);
