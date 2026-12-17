// Main-session batch 3590: functions no route reaches, structured C from tools.disasm, to be verified by proof
// (tools.equiv). Memory accesses keep the original's order: the pointers may alias the stack locals.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3590_p31 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, std::initializer_list<float>{});
    ctx.gpr[2] = result.v0;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
void copy_word(Runtime &rt, u32 to, u32 from) { put(rt, to, word(rt, from)); }

// A call whose v1 and f0 reach func_08904530's own exits (nothing after the call writes them).
u32 call_keeping_results(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, std::initializer_list<float>{});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Walks a tree of axis splits along a segment (origin + t * direction, t in [tmin, tmax]) with an explicit stack of
// 0x2C-byte entries at sp+0x38: tmin, tmax, node, leaf index, level, 6-float box (3 lows, 3 highs). v0 = 1 as soon as
// a leaf's callee answers non-zero, else 0.
void func_08904530(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x600u);
    const u32 self = ctx.gpr[4];
    const u32 user = ctx.gpr[5];
    const u32 box = ctx.gpr[6];
    const u32 ray = ctx.gpr[7];
    const u32 sp = frame.at(0u);

    if (call_keeping_results(rt, ctx, 0x08908260u, {box, ray, sp, sp + 4u}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    float start = float_at(rt, sp);
    const u32 levels = static_cast<u32>(rt.memory().load16(self + 0x4Cu)) - 1u;
    if (start < 0.0f) start = 0.0f;
    const u32 bound5 = word(rt, box + 0x14u);
    const u32 bound1 = word(rt, box + 0x4u);
    const u32 bound2 = word(rt, box + 0x8u);
    const u32 bound3 = word(rt, box + 0xCu);
    const u32 bound4 = word(rt, box + 0x10u);
    const u32 bound0 = word(rt, box);
    put_float(rt, sp + 0x38u, start);
    const u32 end = word(rt, sp + 4u);
    put(rt, sp + 0x48u, levels);
    put(rt, sp + 0x3Cu, end);
    put(rt, sp + 0x4Cu, bound0);
    put(rt, sp + 0x50u, bound1);
    put(rt, sp + 0x54u, bound2);
    put(rt, sp + 0x58u, bound3);
    put(rt, sp + 0x5Cu, bound4);
    put(rt, sp + 0x60u, bound5);
    put(rt, sp + 0x40u, 0u);
    put(rt, sp + 0x44u, 0u);

    s32 depth = 1;
    do {
        --depth;
        u32 top = static_cast<u32>(depth) * 0x2Cu;
        const u32 popped = sp + top;
        const float tmin = float_at(rt, popped + 0x38u);
        put_float(rt, sp, tmin);
        float tmax = float_at(rt, popped + 0x3Cu);
        put_float(rt, sp + 4u, tmax);
        u32 node = word(rt, popped + 0x40u);
        s32 level = static_cast<s32>(word(rt, popped + 0x48u));
        u32 leaf = word(rt, popped + 0x44u);
        const u32 high2 = word(rt, popped + 0x60u);
        const u32 low0 = word(rt, popped + 0x4Cu);
        const u32 low1 = word(rt, popped + 0x50u);
        const u32 low2 = word(rt, popped + 0x54u);
        const u32 high0 = word(rt, popped + 0x58u);
        const u32 high1 = word(rt, popped + 0x5Cu);
        put(rt, sp + 0x20u, low0);
        put(rt, sp + 0x24u, low1);
        put(rt, sp + 0x28u, low2);
        put(rt, sp + 0x2Cu, high0);
        put(rt, sp + 0x30u, high1);
        put(rt, sp + 0x34u, high2);

        while (level >= 0) {
            const u32 packed = rt.memory().load8(word(rt, self + 0x80u) + node);
            const float steps = static_cast<float>(static_cast<s32>(packed & 0x3Fu));
            const u32 axis = (packed >> 6) << 2;
            const float high = float_at(rt, sp + axis + 0x2Cu);
            float fraction = steps + 0.5f;
            const float low = float_at(rt, sp + axis + 0x20u);
            fraction = psp_mul(fraction, 0.015625f);
            const float origin = float_at(rt, ray + axis);
            float rest = 1.0f - fraction;
            const float upper_part = psp_mul(fraction, high);
            rest = psp_mul(rest, low);
            const float split = rest + upper_part;
            const float distance = split - origin;
            const float direction = float_at(rt, ray + axis + 0xCu);

            const u32 span = 1u << (static_cast<u32>(level) & 31u);
            const u32 next_level = static_cast<u32>(level) - 1u;
            const u32 twice = leaf << 1;
            u32 near_node, far_node, near_leaf, far_leaf;
            bool descending;
            if (0.0f < distance) {
                near_node = node + 1u;
                far_node = node + span;
                near_leaf = twice;
                far_leaf = twice + 1u;
                descending = false;
            } else {
                near_node = span + node;
                far_node = node + 1u;
                near_leaf = twice + 1u;
                far_leaf = twice;
                descending = true;
            }

            float t;
            if (direction != 0.0f) {
                t = distance / direction;
            } else {
                t = distance < 0.0f ? std::bit_cast<float>(0xFF7FFFFFu) : std::bit_cast<float>(0x7F7FFFFFu);
            }

            if (tmax < t || t < 0.0f) {
                // Only the near side is crossed.
                put_float(rt, sp + axis + (descending ? 0x20u : 0x2Cu), split);
                node = near_node;
                leaf = near_leaf;
            } else if (t < tmin) {
                // Only the far side is crossed.
                put_float(rt, sp + axis + (descending ? 0x2Cu : 0x20u), split);
                node = far_node;
                leaf = far_leaf;
            } else {
                // Both: push the far side, continue with the near one.
                const u32 entry = sp + top;
                const u32 saved_box = sp + top + 0x4Cu;
                put_float(rt, entry + 0x3Cu, tmax);
                put_float(rt, entry + 0x38u, t);
                put(rt, entry + 0x40u, far_node);
                put(rt, entry + 0x44u, far_leaf);
                put(rt, entry + 0x48u, next_level);
                const u32 first = word(rt, sp + 0x20u);
                const u32 fourth = word(rt, sp + 0x2Cu);
                put(rt, saved_box, first);
                put(rt, saved_box + 0xCu, fourth);
                const u32 second = word(rt, sp + 0x24u);
                const u32 fifth = word(rt, sp + 0x30u);
                put(rt, saved_box + 0x4u, second);
                put(rt, saved_box + 0x10u, fifth);
                const u32 third = word(rt, sp + 0x28u);
                const u32 sixth = word(rt, sp + 0x34u);
                put(rt, saved_box + 0x8u, third);
                put(rt, saved_box + 0x14u, sixth);
                if (descending) {
                    put_float(rt, sp + axis + 0x20u, split);
                    put_float(rt, axis + saved_box + 0xCu, split);
                } else {
                    put_float(rt, sp + axis + 0x2Cu, split);
                    put_float(rt, axis + saved_box, split);
                }
                tmax = t;
                ++depth;
                top += 0x2Cu;
                put_float(rt, sp + 4u, t);
                node = near_node;
                leaf = near_leaf;
            }
            level = static_cast<s32>(next_level);
        }

        const float dx = float_at(rt, ray + 0xCu);
        const float dy = float_at(rt, ray + 0x10u);
        const float dz = float_at(rt, ray + 0x14u);
        float exit_x = psp_mul(dx, tmax);
        float exit_y = psp_mul(tmax, dy);
        float entry_x = psp_mul(tmin, dx);
        float exit_z = psp_mul(tmax, dz);
        float entry_y = psp_mul(tmin, dy);
        float entry_z = psp_mul(tmin, dz);
        const float ox = float_at(rt, ray);
        const float oy = float_at(rt, ray + 4u);
        const float oz = float_at(rt, ray + 8u);
        exit_x = ox + exit_x;
        exit_y = oy + exit_y;
        exit_z = oz + exit_z;
        entry_x = ox + entry_x;
        entry_y = oy + entry_y;
        entry_z = oz + entry_z;
        put_float(rt, sp + 0x8u, entry_x);
        put_float(rt, sp + 0x14u, exit_x);
        put_float(rt, sp + 0xCu, entry_y);
        put_float(rt, sp + 0x18u, exit_y);
        put_float(rt, sp + 0x10u, entry_z);
        put_float(rt, sp + 0x1Cu, exit_z);
        if (call_keeping_results(rt, ctx, 0x08903B30u, {self, user, sp + 0x8u, sp + 0x14u, leaf}) != 0u) {
            ctx.gpr[2] = 1u;
            return;
        }
    } while (depth > 0);
    ctx.gpr[2] = 0u;
}

// Fills four 4-float corner values (sp+0..0x3F) by bilinear interpolation of four source corners over the rectangle
// `rect` divided by the widget's size, when the widget's kind is 4; then draws through the target's vtable +0x10C.

} // namespace
} // namespace new_batch_main_3590_p31
} // namespace gt::game

#define NEW3590(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3590_p31::name, gt::ReturnKind::kind)
NEW3590(0x08904530u, func_08904530, Word);
