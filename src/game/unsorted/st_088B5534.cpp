// Structured rewrites of functions from 088B5534 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088B5534 {

using namespace gt::game::structured;

// Copies a transformed set of floats from the source pointer at word(source_slot + 4) into self: +0x28/+0x2C/+0x30 =
// (+0x10, +0x18, -+0x14), +0x34/+0x38/+0x3C = (-+0x28, -+0x30, +0x2C), +0x40/+0x44/+0x48 = (+0x1C, +0x24, -+0x20),
// +0x64..+0x6C = (+0x6CC, +0x6D4, -+0x6D0). Returns the source pointer in v0 and -source[0x6D0] in f0.
void func_088B5534(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source_slot = argument(ctx, 1);
    put_float(rt, self + 0x28u, float_at(rt, word(rt, source_slot + 4u) + 0x10u));
    put_float(rt, self + 0x2Cu, float_at(rt, word(rt, source_slot + 4u) + 0x18u));
    put_float(rt, self + 0x30u, -float_at(rt, word(rt, source_slot + 4u) + 0x14u));
    put_float(rt, self + 0x34u, -float_at(rt, word(rt, source_slot + 4u) + 0x28u));
    put_float(rt, self + 0x38u, -float_at(rt, word(rt, source_slot + 4u) + 0x30u));
    put_float(rt, self + 0x3Cu, float_at(rt, word(rt, source_slot + 4u) + 0x2Cu));
    put_float(rt, self + 0x40u, float_at(rt, word(rt, source_slot + 4u) + 0x1Cu));
    put_float(rt, self + 0x44u, float_at(rt, word(rt, source_slot + 4u) + 0x24u));
    put_float(rt, self + 0x48u, -float_at(rt, word(rt, source_slot + 4u) + 0x20u));
    put_float(rt, self + 0x64u, float_at(rt, word(rt, source_slot + 4u) + 0x6CCu));
    put_float(rt, self + 0x68u, float_at(rt, word(rt, source_slot + 4u) + 0x6D4u));
    const u32 source = word(rt, source_slot + 4u);
    const float last = -float_at(rt, source + 0x6D0u);
    put_float(rt, self + 0x6Cu, last);
    give_float(ctx, last);
    give(ctx, source);
}

// Adds to the list `out` (0x08BB5D50(out, &entry)) the nodes of `map` that a path from node key `from` may go to next
// (from, context, to are 4-byte node keys {group, index, angle}; map holds the node groups). A free `from` takes the
// extremes of every group within 0x71B of its angle; otherwise the own group's neighbours and the extremes of the rest.
void func_088B859C(Runtime &rt, AllegrexContext &ctx) {
    const u32 from = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 to = argument(ctx, 2);
    const u32 map = argument(ctx, 3);
    const u32 out = argument(ctx, 4);
    GuestFrame frame(ctx, 0x100u);
    // Writes a node key {group, index, angle} at frame offset `at`.
    const auto key = [&](u32 at, u32 group, u32 index, u32 angle) {
        put8(rt, frame.at(at), group);
        put8(rt, frame.at(at + 1u), index);
        put16(rt, frame.at(at + 2u), angle);
    };
    const auto find = [&](u32 at) { return call(rt, ctx, 0x088B6698u, {map, frame.at(at)}); };
    const auto x = [&](u32 node) { return float_at(rt, node); };
    const auto y = [&](u32 node) { return float_at(rt, node + 4u); };
    // Stores the direction target - origin at frame offset `at` and returns its angle.
    const auto angle = [&](u32 at, u32 target, u32 origin) {
        put_float(rt, frame.at(at), x(target) - x(origin));
        put_float(rt, frame.at(at + 4u), y(target) - y(origin));
        return call(rt, ctx, 0x088B5E24u, {frame.at(at)});
    };
    const auto emit = [&](u32 at) { (void)call(rt, ctx, 0x08BB5D50u, {out, frame.at(at)}); };

    const u32 from_group = u8_at(rt, from);
    put(rt, frame.at(0x9Cu), out);
    put(rt, frame.at(0x98u), context);
    put8(rt, frame.at(0x3Cu), from_group);
    put8(rt, frame.at(0x3Du), u8_at(rt, from + 1u));
    put16(rt, frame.at(0x3Eu), u16_at(rt, from + 2u));
    const u32 from_node = find(0x3Cu);
    put8(rt, frame.at(0x38u), u8_at(rt, to));
    put8(rt, frame.at(0x39u), u8_at(rt, to + 1u));
    put16(rt, frame.at(0x3Au), u16_at(rt, to + 2u));
    const u32 to_node = find(0x38u);
    if (call(rt, ctx, 0x088B69ACu, {map, from_node, to_node}) != 0u) {
        const float low = float_of(0xBDCCCCCDu) - float_at(rt, map + 0x84u);   // -0.1 - margin
        const float high = float_at(rt, map + 0x80u) + float_of(0x3DCCCCCDu);  // margin + 0.1
        const u32 groups = map + 0xA4u;
        // A node is outside when its y is at or below the floor, or its x lies past either side of the band.
        // Written so that a NaN goes the way the asm's ordered comparisons go (outside).
        const auto outside = [&](u32 node, float floor) { return !(floor < y(node)) || !(low <= x(node)) || !(x(node) <= high); };
        // The middle of a group: halfway between its first node and its node count / 2.
        const auto middle = [&](u32 group, float &mx, float &my) {
            const u32 mid = group + (word(rt, group + 0x40u) >> 1) * 8u;
            my = psp_mul(y(group) + y(mid), 0.5f);
            mx = psp_mul(x(group) + x(mid), 0.5f);
        };
        if (from_group != 0xFFu) {
            put8(rt, frame.at(0x24u), from_group);
            put8(rt, frame.at(0x25u), u8_at(rt, from + 1u));
            put16(rt, frame.at(0x26u), u16_at(rt, from + 2u));
            const u32 self = find(0x24u);
            const u32 count = word(rt, map + 0x188u);
            put(rt, frame.at(0x94u), count);
            const float floor = y(self);
            if (count == 0u) return;
            for (u32 g = 0u; g != count; ++g) {
                const u32 group = groups + g * 0x48u;
                if (g == from_group) {
                    // the previous and the next node of the own group
                    const u32 index = u8_at(rt, from + 1u);
                    const u32 previous = (index != 0u ? index : word(rt, group + 0x40u)) - 1u;
                    key(0x20u, g, previous, 0u);
                    key(0x40u, g, previous, 0u);
                    const u32 before = find(0x20u);
                    if (!outside(before, floor) && call(rt, ctx, 0x088B6908u, {map, self, before, g}) == 0u &&
                        call(rt, ctx, 0x088B6C1Cu, {map, context, from, before}) != 0u) {
                        put16(rt, frame.at(0x42u), angle(0x70u, before, self));
                        emit(0x40u);
                    }
                    const u32 now = u8_at(rt, from + 1u);
                    const u32 next = now == word(rt, group + 0x40u) - 1u ? 0u : (now + 1u) & 0xFFu;
                    key(0x1Cu, g, next, 0u);
                    key(0x44u, g, next, 0u);
                    const u32 after = find(0x1Cu);
                    if (!outside(after, floor) && call(rt, ctx, 0x088B6908u, {map, self, after, g}) == 0u &&
                        call(rt, ctx, 0x088B6C1Cu, {map, context, from, after}) != 0u) {
                        put16(rt, frame.at(0x46u), angle(0x68u, after, self));
                        emit(0x44u);
                    }
                    continue;
                }
                // another group: the nodes furthest either way across the line to its middle
                float mx = 0.0f, my = 0.0f;
                middle(group, mx, my);
                const float dy = my - y(self);
                const float dx = mx - x(self);
                const float nx = -dy;
                const u32 nodes = word(rt, group + 0x40u);
                if (nodes == 0u) continue;
                float least = 1.0f, most = -1.0f;
                u32 least_at = 0xFFFFFFFFu, most_at = 0xFFFFFFFFu;
                for (u32 index = 0u; index < nodes; ++index) {
                    key(0x18u, g, index, 0u);
                    const u32 node = find(0x18u);
                    if (outside(node, floor)) continue;
                    if (call(rt, ctx, 0x088B69ACu, {map, self, node}) != 0u) continue;
                    if (call(rt, ctx, 0x088B6C1Cu, {map, context, from, node}) == 0u) continue;
                    const float across = psp_mul(nx, x(node) - x(self)) + psp_mul(dx, y(node) - y(self));
                    if (!(least <= across)) { least = across; least_at = index; }
                    if (!(most >= across)) { most = across; most_at = index; }
                }
                if (least_at != 0xFFFFFFFFu) {
                    key(0x14u, g, least_at, 0u);
                    key(0x44u, g, least_at, 0u);
                    const u32 node = find(0x14u);
                    put16(rt, frame.at(0x46u), angle(0x60u, node, self));
                    emit(0x44u);
                }
                if (most_at != 0xFFFFFFFFu) {
                    key(0x10u, g, most_at, 0u);
                    key(0x44u, g, most_at, 0u);
                    const u32 node = find(0x10u);
                    put16(rt, frame.at(0x46u), angle(0x58u, node, self));
                    emit(0x44u);
                }
            }
            return;
        }
        // a free `from`: the extremes of every group, within 0x71B of its own angle
        put8(rt, frame.at(0xCu), from_group);
        put8(rt, frame.at(0xDu), u8_at(rt, from + 1u));
        put16(rt, frame.at(0xEu), u16_at(rt, from + 2u));
        const u32 self = find(0xCu);
        const float floor = y(self);
        const u32 count = word(rt, map + 0x188u);
        put(rt, frame.at(0x88u), count);
        if (count == 0u) return;
        for (u32 g = 0u; g != count; ++g) {
            const u32 group = groups + g * 0x48u;
            float mx = 0.0f, my = 0.0f;
            middle(group, mx, my);
            const float dy = my - y(self);
            const float dx = mx - x(self);
            const float nx = -dy;
            const u32 nodes = word(rt, group + 0x40u);
            if (nodes == 0u) continue;
            float least = 1.0f, most = -1.0f;
            u32 least_at = 0xFFFFFFFFu, most_at = 0xFFFFFFFFu;
            for (u32 index = 0u; index < nodes; ++index) {
                key(8u, g, index, 0u);
                const u32 node = find(8u);
                if (outside(node, floor)) continue;
                if (call(rt, ctx, 0x088B69ACu, {map, self, node}) != 0u) continue;
                const float across = psp_mul(nx, x(node) - x(self)) + psp_mul(dx, y(node) - y(self));
                if (!(least <= across)) { least = across; least_at = index; }
                if (!(most >= across)) { most = across; most_at = index; }
            }
            const auto keep = [&](u32 slot, u32 index, u32 delta_at) {
                key(slot, g, index, 0u);
                key(0x44u, g, index, 0u);
                const u32 node = find(slot);
                const u32 direction = angle(delta_at, node, self);
                const s32 turn = static_cast<s16>(direction - u16_at(rt, from + 2u));
                if (turn < 0x71C && turn >= -0x71B) {
                    put16(rt, frame.at(0x46u), direction);
                    emit(0x44u);
                }
            };
            if (least_at != 0xFFFFFFFFu) keep(4u, least_at, 0x50u);
            if (most_at != 0xFFFFFFFFu) keep(0u, most_at, 0x48u);
        }
        return;
    }
    const u32 to_group = u8_at(rt, to), to_index = u8_at(rt, to + 1u), to_angle = u16_at(rt, to + 2u);
    if (from_group != 0xFFu) {
        key(0x34u, to_group, to_index, to_angle);
        const u32 node = find(0x34u);
        if (call(rt, ctx, 0x088B6C1Cu, {map, context, from, node}) == 0u) return;
    }
    key(0x2Cu, to_group, to_index, to_angle);
    const u32 target = find(0x2Cu);
    key(0x28u, from_group, u8_at(rt, from + 1u), u16_at(rt, from + 2u));
    const u32 origin = find(0x28u);
    const u32 direction = angle(0x78u, target, origin);
    key(0x30u, 0xFFu, 1u, direction);
    emit(0x30u);
}

} // namespace st_088B5534
} // namespace gt::game

GT_DECOMP(0x088B5534u, gt::game::st_088B5534::func_088B5534, gt::ReturnKind::Word);
GT_DECOMP(0x088B859Cu, gt::game::st_088B5534::func_088B859C, gt::ReturnKind::Void);
