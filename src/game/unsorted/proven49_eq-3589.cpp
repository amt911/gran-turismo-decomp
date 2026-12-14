// Main-session batch 3589: drafted for the formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3589_p49 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A nested call leaving v0, v1 and f0 as the callee left them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const gt::GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

struct SavedRegisters {
    AllegrexContext &ctx;
    u32 s[8];
    u32 fp;
    explicit SavedRegisters(AllegrexContext &c) : ctx(c), fp(c.gpr[30]) {
        for (int i = 0; i < 8; ++i) s[i] = c.gpr[16 + i];
    }
    ~SavedRegisters() {
        for (int i = 0; i < 8; ++i) ctx.gpr[16 + i] = s[i];
        ctx.gpr[30] = fp;
    }
};


// A walk down a binary space tree (one byte per node: split axis in the top two bits, position in the low six) along
// a segment, with an explicit stack of 0x2C-byte records {tmin, tmax, node, cell, level, box[6]} at sp+0x38; every leaf
// is handed to 0890171C with the segment's two ends, and a non-zero answer ends the walk with 1.
void func_08902120(Runtime &rt, AllegrexContext &ctx) {
    const SavedRegisters saved(ctx);
    const float saved_f20 = ctx.fpr[20];
    GuestFrame frame(ctx, 0x600u);
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 box = ctx.gpr[6];
    const u32 ray = ctx.gpr[7];
    const u32 sp = frame.at(0u);
    ctx.gpr[23] = second;
    ctx.gpr[18] = self;
    ctx.gpr[17] = box;
    ctx.gpr[16] = ray;
    const auto copy = [&](u32 to, u32 from) { put(rt, to, word(rt, from)); };

    if (call(rt, ctx, 0x08908260u, {box, ray, sp, sp + 4u}) == 0u) {
        ctx.gpr[2] = 0u;
        ctx.fpr[20] = saved_f20;
        return;
    }
    {
        const u32 t_near = word(rt, sp);
        const u32 levels = word(rt, self + 0x94u);
        const u32 bounds5 = word(rt, box + 0x14u);
        const u32 bounds0 = word(rt, box);
        const u32 bounds1 = word(rt, box + 4u);
        const u32 bounds2 = word(rt, box + 8u);
        const u32 bounds3 = word(rt, box + 0xCu);
        const u32 bounds4 = word(rt, box + 0x10u);
        put(rt, sp + 0x38u, t_near);
        const u32 t_far = word(rt, sp + 4u);
        put(rt, sp + 0x3Cu, t_far);
        put(rt, sp + 0x48u, levels - 1u);
        put(rt, sp + 0x4Cu, bounds0);
        put(rt, sp + 0x50u, bounds1);
        put(rt, sp + 0x54u, bounds2);
        put(rt, sp + 0x58u, bounds3);
        put(rt, sp + 0x5Cu, bounds4);
        put(rt, sp + 0x60u, bounds5);
        put(rt, sp + 0x40u, 0u);
        put(rt, sp + 0x44u, 0u);
    }
    ctx.fpr[20] = 0.0f;
    ctx.gpr[22] = 1u;
    ctx.gpr[30] = sp + 8u;

    s32 depth = 1;
    do {
        --depth;
        u32 slot = static_cast<u32>(depth) * 0x2Cu;
        u32 record = sp + 0x38u + slot;
        const float t_min = float_at(rt, record);
        put_float(rt, sp, t_min);
        float t_max = float_at(rt, record + 4u);
        put_float(rt, sp + 4u, t_max);
        u32 node = word(rt, record + 8u);
        s32 level = static_cast<s32>(word(rt, record + 0x10u));
        u32 cell = word(rt, record + 0xCu);
        {
            u32 bounds[6];
            bounds[5] = word(rt, record + 0x28u);
            for (u32 i = 0u; i < 5u; ++i) bounds[i] = word(rt, record + 0x14u + 4u * i);
            for (u32 i = 0u; i < 6u; ++i) put(rt, sp + 0x20u + 4u * i, bounds[i]);
        }
        while (level >= 0) {
            const u32 packed = rt.memory().load8(word(rt, self + 0x98u) + node);
            const u32 axis = (packed >> 6) * 4u;
            const float upper = float_at(rt, sp + 0x2Cu + axis);
            const float fraction = psp_mul(static_cast<float>(static_cast<s32>(packed & 0x3Fu)) + 0.5f, 0.015625f);
            const float lower = float_at(rt, sp + 0x20u + axis);
            const float direction = float_at(rt, ray + axis + 0xCu);
            const float origin = float_at(rt, ray + axis);
            const float rest = 1.0f - fraction;
            const float split = psp_mul(rest, lower) + psp_mul(fraction, upper);
            const float distance = split - origin;
            float t;
            if (direction == 0.0f)
                t = std::bit_cast<float>(distance < 0.0f ? 0xFF7FFFFFu : 0x7F7FFFFFu);
            else
                t = distance / direction;

            const bool low_is_far = !(0.0f < distance);
            const u32 skip = 1u << (static_cast<u32>(level) & 31u);
            const u32 doubled = cell << 1;
            const u32 near_node = low_is_far ? node + skip : node + 1u;
            const u32 far_node = low_is_far ? node + 1u : node + skip;
            const u32 near_cell = low_is_far ? doubled + 1u : doubled;
            const u32 far_cell = low_is_far ? doubled : doubled + 1u;
            const s32 next_level = level - 1;
            const u32 near_side = low_is_far ? sp + 0x20u + axis : sp + 0x2Cu + axis;
            const u32 far_side = low_is_far ? sp + 0x2Cu + axis : sp + 0x20u + axis;

            if (t_max < t || t < 0.0f) {
                level = next_level;
                cell = near_cell;
                node = near_node;
                put_float(rt, near_side, split);
            } else if (t < t_min) {
                level = next_level;
                cell = far_cell;
                node = far_node;
                put_float(rt, far_side, split);
            } else {
                record = sp + 0x38u + slot;
                put_float(rt, record + 4u, t_max);
                put_float(rt, record, t);
                put(rt, record + 8u, far_node);
                put(rt, record + 0xCu, far_cell);
                put(rt, record + 0x10u, static_cast<u32>(next_level));
                for (u32 i = 0u; i < 3u; ++i) {
                    const u32 low = word(rt, sp + 0x20u + 4u * i);
                    const u32 high = word(rt, sp + 0x2Cu + 4u * i);
                    put(rt, record + 0x14u + 4u * i, low);
                    put(rt, record + 0x20u + 4u * i, high);
                }
                const u32 stored = record + 0x14u + axis;
                if (low_is_far) {
                    put_float(rt, sp + 0x20u + axis, split);
                    put_float(rt, stored + 0xCu, split);
                } else {
                    put_float(rt, sp + 0x2Cu + axis, split);
                    put_float(rt, stored, split);
                }
                t_max = t;
                ++depth;
                slot += 0x2Cu;
                put_float(rt, sp + 4u, t);
                level = next_level;
                cell = near_cell;
                node = near_node;
            }
        }

        const float dx = float_at(rt, ray + 0xCu);
        const float dy = float_at(rt, ray + 0x10u);
        const float dz = float_at(rt, ray + 0x14u);
        const float x = float_at(rt, ray);
        const float y = float_at(rt, ray + 4u);
        const float z = float_at(rt, ray + 8u);
        const float far_x = x + psp_mul(dx, t_max);
        const float far_y = y + psp_mul(t_max, dy);
        const float far_z = z + psp_mul(t_max, dz);
        const float near_x = x + psp_mul(t_min, dx);
        const float near_y = y + psp_mul(t_min, dy);
        const float near_z = z + psp_mul(t_min, dz);
        put_float(rt, sp + 8u, near_x);
        put_float(rt, sp + 0x14u, far_x);
        put_float(rt, sp + 0xCu, near_y);
        put_float(rt, sp + 0x18u, far_y);
        put_float(rt, sp + 0x10u, near_z);
        put_float(rt, sp + 0x1Cu, far_z);
        ctx.gpr[17] = slot;
        ctx.gpr[19] = slot;
        ctx.gpr[20] = sp + 0x38u + slot;
        ctx.gpr[21] = static_cast<u32>(depth);
        ctx.fpr[0] = near_x;
        if (call(rt, ctx, 0x0890171Cu, {self, second, sp + 8u, sp + 0x14u, cell}) != 0u) {
            ctx.gpr[2] = 1u;
            ctx.fpr[20] = saved_f20;
            return;
        }
    } while (depth > 0);
    ctx.gpr[2] = 0u;
    ctx.fpr[20] = saved_f20;
}
} // namespace
} // namespace new_batch_main_3589_p49
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3589_p49::name, gt::ReturnKind::kind)
NEWM(0x08902120u, func_08902120, Word);
