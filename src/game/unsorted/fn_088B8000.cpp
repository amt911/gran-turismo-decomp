// Functions from 088B8000 on, in address order.
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088B822Cu, func_088B822C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_088B7F74(game, a0, a1, a2);
}

// Adds to the list `out` the nodes of `map` that a path from node key `from` may go to next (from, context, to are 4-byte node
// keys {group, index, angle}; map holds the node groups). A free `from` takes the extremes of every group within 0x71B of its
// angle; otherwise the own group's neighbours and the extremes of the rest.
GT_FUNCTION(0x088B859Cu, func_088B859C, Void, (Game &game, u32 from, u32 context, u32 to, u32 map, u32 out)) {
    Frame frame(game, 0x100u);
    // Writes a node key {group, index, angle} at frame offset `at`.
    const auto key = [&](u32 at, u32 group, u32 index, u32 angle) {
        put8(game, frame.at(at), group);
        put8(game, frame.at(at + 1u), index);
        put16(game, frame.at(at + 2u), angle);
    };
    const auto find = [&](u32 at) { return func_088B6698(game, map, frame.at(at)); };
    const auto x = [&](u32 node) { return float_at(game, node); };
    const auto y = [&](u32 node) { return float_at(game, node + 4u); };
    // Stores the direction target - origin at frame offset `at` and returns its angle.
    const auto angle = [&](u32 at, u32 target, u32 origin) {
        put_float(game, frame.at(at), x(target) - x(origin));
        put_float(game, frame.at(at + 4u), y(target) - y(origin));
        return func_088B5E24(game, frame.at(at));
    };
    // `out`, `context` and the other frame words are read back after every call, as the original does.
    const auto emit = [&](u32 at) { func_08BB5D50(game, word(game, frame.at(0x9Cu)), frame.at(at)); };
    const auto allowed = [&](u32 node) {
        return func_088B6C1C(game, map, word(game, frame.at(0x98u)), from, node);
    };

    const u32 from_group = u8_at(game, from);
    put(game, frame.at(0x9Cu), out);
    put(game, frame.at(0x98u), context);
    put8(game, frame.at(0x3Cu), from_group);
    put8(game, frame.at(0x3Du), u8_at(game, from + 1u));
    put16(game, frame.at(0x3Eu), u16_at(game, from + 2u));
    const u32 from_node = find(0x3Cu);
    put8(game, frame.at(0x38u), u8_at(game, to));
    put8(game, frame.at(0x39u), u8_at(game, to + 1u));
    put16(game, frame.at(0x3Au), u16_at(game, to + 2u));
    const u32 to_node = find(0x38u);
    const u32 blocked = func_088B69AC(game, map, from_node, to_node);
    const u32 group_now = u8_at(game, from);
    if (blocked != 0u) {
        const float low = float_of(0xBDCCCCCDu) - float_at(game, map + 0x84u);   // -0.1 - margin
        const float high = float_at(game, map + 0x80u) + float_of(0x3DCCCCCDu);  // margin + 0.1
        // A node is outside when its y is at or below the floor, or its x lies past either side of the band (never for a NaN).
        const auto outside = [&](u32 node, float floor) { return y(node) <= floor || x(node) < low || high < x(node); };
        // The middle of a group: halfway between its first node and its node count / 2.
        const auto middle = [&](u32 group, float &mx, float &my) {
            const u32 mid = group + (word(game, group + 0x40u) >> 1) * 8u;
            my = psp_mul(y(group) + y(mid), 0.5f);
            mx = psp_mul(x(group) + x(mid), 0.5f);
        };
        if (group_now != 0xFFu) {
            put8(game, frame.at(0x24u), group_now);
            put8(game, frame.at(0x25u), u8_at(game, from + 1u));
            put16(game, frame.at(0x26u), u16_at(game, from + 2u));
            put(game, frame.at(0xA0u), map + 0xA4u);
            const u32 self = find(0x24u);
            const u32 count = word(game, map + 0x188u);
            put(game, frame.at(0x94u), count);
            const float floor = y(self);
            if (count == 0u) return;
            u32 own = group_now;
            for (u32 g = 0u; g != word(game, frame.at(0x94u)); ++g) {
                if (g != 0u) own = u8_at(game, from);
                const u32 group = word(game, frame.at(0xA0u)) + g * 0x48u;
                if (g == own) {
                    // the previous and the next node of the own group
                    u32 index = u8_at(game, from + 1u);
                    const u32 previous = (index != 0u ? index : word(game, group + 0x40u)) - 1u;
                    key(0x20u, g, previous, 0u);
                    key(0x40u, g, previous, 0u);
                    const u32 before = find(0x20u);
                    if (!outside(before, floor)) {
                        if (func_088B6908(game, map, self, before, g) == 0u && allowed(before) != 0u) {
                            put16(game, frame.at(0x42u), angle(0x70u, before, self));
                            emit(0x40u);
                        }
                        index = u8_at(game, from + 1u);
                    }
                    const u32 next = index == word(game, group + 0x40u) - 1u ? 0u : (index + 1u) & 0xFFu;
                    key(0x1Cu, g, next, 0u);
                    key(0x44u, g, next, 0u);
                    const u32 after = find(0x1Cu);
                    if (!outside(after, floor) && func_088B6908(game, map, self, after, g) == 0u &&
                        allowed(after) != 0u) {
                        put16(game, frame.at(0x46u), angle(0x68u, after, self));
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
                u32 nodes = word(game, group + 0x40u);
                if (nodes == 0u) continue;
                float least = 1.0f, most = -1.0f;
                put(game, frame.at(0x90u), 0xFFFFFFFFu);
                put(game, frame.at(0x8Cu), 0xFFFFFFFFu);
                for (u32 index = 0u; index < nodes; ++index) {
                    key(0x18u, g, index, 0u);
                    const u32 node = find(0x18u);
                    if (outside(node, floor)) continue;
                    if (func_088B69AC(game, map, self, node) == 0u && allowed(node) != 0u) {
                        const float across = psp_mul(nx, x(node) - x(self)) + psp_mul(dx, y(node) - y(self));
                        if (across < least) { least = across; put(game, frame.at(0x90u), index); }
                        if (most < across) { most = across; put(game, frame.at(0x8Cu), index); }
                    }
                    nodes = word(game, group + 0x40u);
                }
                const u32 least_at = word(game, frame.at(0x90u));
                if (least_at != 0xFFFFFFFFu) {
                    key(0x14u, g, least_at, 0u);
                    key(0x44u, g, least_at, 0u);
                    const u32 node = find(0x14u);
                    put16(game, frame.at(0x46u), angle(0x60u, node, self));
                    emit(0x44u);
                }
                const u32 most_at = word(game, frame.at(0x8Cu));
                if (most_at != 0xFFFFFFFFu) {
                    key(0x10u, g, most_at, 0u);
                    key(0x44u, g, most_at, 0u);
                    const u32 node = find(0x10u);
                    put16(game, frame.at(0x46u), angle(0x58u, node, self));
                    emit(0x44u);
                }
            }
            return;
        }
        // a free `from`: the extremes of every group, within 0x71B of its own angle
        put8(game, frame.at(0xCu), group_now);
        put8(game, frame.at(0xDu), u8_at(game, from + 1u));
        put16(game, frame.at(0xEu), u16_at(game, from + 2u));
        put(game, frame.at(0xA0u), map + 0xA4u);
        const u32 self = find(0xCu);
        const float floor = y(self);
        const u32 count = word(game, map + 0x188u);
        put(game, frame.at(0x88u), count);
        if (count == 0u) return;
        for (u32 g = 0u; g != word(game, frame.at(0x88u)); ++g) {
            const u32 group = word(game, frame.at(0xA0u)) + g * 0x48u;
            float mx = 0.0f, my = 0.0f;
            middle(group, mx, my);
            const float dy = my - y(self);
            const float dx = mx - x(self);
            const float nx = -dy;
            u32 nodes = word(game, group + 0x40u);
            if (nodes == 0u) continue;
            float least = 1.0f, most = -1.0f;
            put(game, frame.at(0x84u), 0xFFFFFFFFu);
            put(game, frame.at(0x80u), 0xFFFFFFFFu);
            for (u32 index = 0u; index < nodes; ++index) {
                key(8u, g, index, 0u);
                const u32 node = find(8u);
                if (outside(node, floor)) continue;
                if (func_088B69AC(game, map, self, node) == 0u) {
                    const float across = psp_mul(nx, x(node) - x(self)) + psp_mul(dx, y(node) - y(self));
                    if (across < least) { least = across; put(game, frame.at(0x84u), index); }
                    if (most < across) { most = across; put(game, frame.at(0x80u), index); }
                }
                nodes = word(game, group + 0x40u);
            }
            const auto keep = [&](u32 slot, u32 index, u32 delta_at) {
                key(slot, g, index, 0u);
                key(0x44u, g, index, 0u);
                const u32 node = find(slot);
                const u32 direction = angle(delta_at, node, self);
                const s32 turn = static_cast<s16>(direction - u16_at(game, from + 2u));
                if (turn < 0x71C && turn >= -0x71B) {
                    put16(game, frame.at(0x46u), direction);
                    emit(0x44u);
                }
            };
            const u32 least_at = word(game, frame.at(0x84u));
            if (least_at != 0xFFFFFFFFu) keep(4u, least_at, 0x50u);
            const u32 most_at = word(game, frame.at(0x80u));
            if (most_at != 0xFFFFFFFFu) keep(0u, most_at, 0x48u);
        }
        return;
    }
    const u32 to_group = u8_at(game, to), to_index = u8_at(game, to + 1u), to_angle = u16_at(game, to + 2u);
    if (group_now != 0xFFu) {
        key(0x34u, to_group, to_index, to_angle);
        const u32 node = find(0x34u);
        if (allowed(node) == 0u) return;
    }
    key(0x2Cu, to_group, to_index, to_angle);
    const u32 target = find(0x2Cu);
    key(0x28u, group_now, u8_at(game, from + 1u), u16_at(game, from + 2u));
    const u32 origin = find(0x28u);
    const u32 direction = angle(0x78u, target, origin);
    key(0x30u, 0xFFu, 1u, direction);
    emit(0x30u);
}

// func_088BA424(cursor, source, size) -> the cursor advanced by size after copying size bytes to it: 1, 2,
// 4 and 8 bytes byte by byte (little-endian), any other size with func_08B79A88.
GT_FUNCTION(0x088BA424u, func_088BA424, Void, (Game &game, u32 cursor, u32 source, u32 size)) {
    const u32 at = word(game, cursor);
    const auto put_word = [&](u32 to, u32 value) {
        for (u32 i = 0u; i < 4u; ++i) put8(game, to + i, static_cast<u8>(static_cast<u8>((value >> (i * 8u)))));
    };
    switch (size) {
    case 1u:
        put8(game, at, u8_at(game, source));
        break;
    case 2u: {
        const u32 value = u16_at(game, source);
        put8(game, at + 1u, static_cast<u8>(static_cast<u8>((value >> 8))));
        put8(game, at, static_cast<u8>(static_cast<u8>(value)));
        break;
    }
    case 4u:
        put_word(at, word(game, source));
        break;
    case 8u: {
        const u32 low = word(game, source), high = word(game, source + 4u);
        put_word(at, low);
        put_word(at + 4u, high);
        break;
    }
    default: {
        Frame frame(game, 0x10u);
        (void)gt_libc_memcpy(game, at, source, size);
    }
    }
    const u32 moved = word(game, cursor) + size;
    put(game, cursor, moved);
}

// func_088BA61C() -> 0x08CDD114.
GT_FUNCTION(0x088BA61Cu, func_088BA61C, Word, (Game &)) {
    return 0x08CDD114u;
}

// 0x088BA628 (a0 = destination record, a1 = source record): clears 0x2BC bytes of the destination, copies the three
// leading bytes, then scales the source's bytes into the destination's floats and runs the 0x08946734 vector builders.
GT_FUNCTION(0x088BA628u, func_088BA628, Void, (Game &game, u32 dst, u32 src)) {
    Frame frame(game, 0x30u);
    const auto byte = [&](u32 offset) { return static_cast<float>(u8_at(game, src + offset)); };
    constexpr float k100 = 100.0f;
    constexpr float kMinus100 = -100.0f;
    constexpr float kTenth = 0.1f;
    constexpr float kHundredth = 0.01f;
    const float inverse36 = std::bit_cast<float>(0x3E8E38E4u);  // the 0x3E8E38E4 constant of the 0x62/0x63 entries

    gt_libc_memset(game, dst, 0u, 0x2BCu);
    put8(game, dst + 0u, u8_at(game, src + 0u));
    put8(game, dst + 1u, u8_at(game, src + 1u));
    put8(game, dst + 2u, u8_at(game, src + 2u));
    put8(game, dst + 9u, 0u);
    put(game, dst + 0x7Cu, 0u);
    put(game, dst + 0x84u, 0u);
    put(game, dst + 0x8Cu, 0u);
    put(game, dst + 0x88u, 0u);
    put_float(game, dst + 0x4u, byte(3u) / k100);

    if (u8_at(game, src + 0x28u) != 0u) {
        put8(game, dst + 9u, 1u);
        put_float(game, dst + 0x7Cu, byte(0x2Bu) * kTenth);
        put_float(game, dst + 0x84u, byte(0x2Cu) * kTenth);
    }
    u32 flags = u8_at(game, dst + 9u);
    if (u8_at(game, src + 0x29u) != 0u) {
        flags |= 2u;
        put8(game, dst + 9u, flags);
    }
    if (u8_at(game, src + 0x2Au) != 0u) {
        flags |= 4u;
        put8(game, dst + 9u, flags);
    }
    if ((flags & 0xFFu) != 0u) {
        put_float(game, dst + 0x88u, byte(0x2Du) * kTenth);
        put_float(game, dst + 0x8Cu, byte(0x2Eu) * kTenth);
    }
    const u32 spread = u8_at(game, src + 0x30u);
    put8(game, dst + 0xCu, spread);
    if (spread != 0u) {
        put_float(game, dst + 0x90u, byte(0x31u) * kHundredth);
        put_float(game, dst + 0x94u, byte(0x32u) * kHundredth);
    }

    put8(game, dst + 0xDu, u8_at(game, src + 0x34u));
    put_float(game, dst + 0x98u, byte(0x35u) * kHundredth);
    put8(game, dst + 0x8u, u8_at(game, src + 0x24u));
    put_float(game, dst + 0x78u, byte(0x25u) * kTenth);
    put_float(game, dst + 0x14u, byte(0x9u));
    put_float(game, dst + 0x18u, byte(0xAu));
    put_float(game, dst + 0x1Cu, byte(0xBu) * kTenth);
    put_float(game, dst + 0x20u, byte(0xCu) * kTenth);
    put_float(game, dst + 0x24u, byte(0xDu) * kTenth);
    put_float(game, dst + 0x28u, byte(0xEu) * kTenth);
    put_float(game, dst + 0x30u, byte(0x10u) * kTenth);
    put_float(game, dst + 0x34u, byte(0x11u) * kTenth);
    put_float(game, dst + 0x38u, byte(0x12u) * kTenth);
    put_float(game, dst + 0x3Cu, byte(0x13u) * kTenth);
    put_float(game, dst + 0x40u, byte(0x14u) * kTenth);
    put_float(game, dst + 0x44u, byte(0x15u) * kTenth);
    put_float(game, dst + 0x48u, byte(0x16u) * kTenth);
    put8(game, dst + 0xEu, 0u);
    put_float(game, dst + 0x60u, byte(0x1Cu) * kHundredth);

    put_float(game, dst + 0x9Cu, byte(0x39u) / k100);
    put_float(game, dst + 0xA0u, byte(0x3Au) / k100);
    put_float(game, dst + 0xA4u, byte(0x3Bu) / kMinus100);
    put_float(game, dst + 0xA8u, byte(0x3Cu) / kMinus100);
    put_float(game, dst + 0xACu, byte(0x3Du) / k100);
    put_float(game, dst + 0xB0u, byte(0x3Eu) / k100);
    func_08946734(game, dst + 0xB4u, 2u, dst + 0x9Cu, dst + 0xA4u);
    func_08946734(game, dst + 0xC0u, 2u, dst + 0x9Cu, dst + 0xACu);

    put8(game, dst + 0xFu, 0u);
    put_float(game, dst + 0xCCu, byte(0x40u) / k100);
    put_float(game, dst + 0xD0u, byte(0x41u) / k100);
    put_float(game, dst + 0xD4u, byte(0x42u) / kMinus100);
    put_float(game, dst + 0xD8u, byte(0x43u) / kMinus100);
    put_float(game, dst + 0xDCu, byte(0x44u) / k100);
    put_float(game, dst + 0xE0u, byte(0x45u) / k100);
    func_08946734(game, dst + 0xE4u, 2u, dst + 0xCCu, dst + 0xD4u);
    func_08946734(game, dst + 0xF0u, 2u, dst + 0xCCu, dst + 0xDCu);

    put_float(game, dst + 0xFCu, byte(0x46u) / k100);
    const u32 entries = u8_at(game, src + 0x47u);
    for (u32 i = 0u; i < entries; ++i) {
        put_float(game, dst + 0x100u + 4u * i, byte(0x48u + i) / k100);
        put_float(game, dst + 0x130u + 4u * i, byte(0x54u + i) / k100);
    }
    func_08946734(game, dst + 0x160u, entries, dst + 0x100u, dst + 0x130u);

    put_float(game, dst + 0x198u, byte(0x60u) / k100);
    put_float(game, dst + 0x19Cu, byte(0x61u) / k100);
    put_float(game, dst + 0x1A0u, byte(0x62u) * inverse36);
    put_float(game, dst + 0x1A4u, byte(0x63u) * inverse36);
    put_float(game, dst + 0x1A8u, byte(0x64u) / k100);
    put_float(game, dst + 0x1ACu, byte(0x65u) / k100);
    for (u32 i = 0u; i < 6u; ++i) {
        put_float(game, dst + 0x1B0u + 4u * i, byte(0x66u + i) / k100);
        put_float(game, dst + 0x1C8u + 4u * i, byte(0x6Cu + i) / k100);
        put_float(game, dst + 0x1E0u + 4u * i, byte(0x72u + i) / k100);
        put_float(game, dst + 0x1F8u + 4u * i, byte(0x78u + i) / k100);
        put_float(game, dst + 0x210u + 4u * i, byte(0x7Eu + i) / k100);
    }
    func_08946734(game, dst + 0x228u, 6u, dst + 0x1B0u, dst + 0x1C8u);
    func_08946734(game, dst + 0x234u, 6u, dst + 0x1B0u, dst + 0x1E0u);
    func_08946734(game, dst + 0x240u, 6u, dst + 0x1B0u, dst + 0x1F8u);
    func_08946734(game, dst + 0x24Cu, 6u, dst + 0x1B0u, dst + 0x210u);

    put_float(game, dst + 0x258u, byte(0x84u) / k100);
    for (u32 i = 0u; i < 4u; ++i) {
        put_float(game, dst + 0x25Cu + 4u * i, byte(0x88u + i) / k100);
        put_float(game, dst + 0x26Cu + 4u * i, byte(0x8Cu + i) / k100);
    }
    func_08946734(game, dst + 0x27Cu, 4u, dst + 0x25Cu, dst + 0x26Cu);

    put_float(game, dst + 0x288u, byte(0x86u) / k100);
    put_float(game, dst + 0x28Cu, byte(0x87u) / k100);
    for (u32 i = 0u; i < 4u; ++i) {
        put_float(game, dst + 0x290u + 4u * i, byte(0x90u + i) / k100);
        put_float(game, dst + 0x2A0u + 4u * i, byte(0x94u + i) / k100);
    }
    frame.close();
    func_08946734(game, dst + 0x2B0u, 4u, dst + 0x290u, dst + 0x2A0u);
}

// func_088BADB4(this, other, flag): func_088BA628(...), then with flag the bytes +0xE and +0xF = the byte +0x38 of other.
GT_FUNCTION(0x088BADB4u, func_088BADB4, Void, (Game &game, u32 self, u32 other, u32 a2)) {
    const u32 flag = a2 & 255u;
    Frame frame(game, 0x10u);
    (void)func_088BA628(game, self, other);
    if (flag == 0u) return;
    put8(game, self + 14u, u8_at(game, other + 56u));
    put8(game, self + 15u, u8_at(game, other + 56u));
}

// Float of the slot chosen by a byte of the record.
GT_FUNCTION(0x088BB15Cu, func_088BB15C, Float, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 record = a2 + word(game, a1);
    const u32 slot = u8_at(game, record + 0x1318u);
    return float_at(game, (slot << 2) + a0 + 0x7Cu);
}

GT_FUNCTION(0x088BB3F0u, func_088BB3F0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    func_088BB178(game, a0, a1, a2, a3, a4, a5);
}

// func_088BB4B8(kind, curve, mode, x) -> 1 in mode 0; for kinds 3 and 5 (15 in mode 2) the curve's value
// +0x198 (+0x19C for 15) reached from 1 across [+0x1A0, +0x1A4] linearly in x; 1 otherwise.
GT_FUNCTION(0x088BB4B8u, func_088BB4B8, Float, (Game &game, u32 kind, u32 curve, u32 mode, float x)) {
    float result = 1.0f;
    if (mode != 0u) {
        if (mode == 2u && kind == 5u) kind = 15u;
        if (kind == 5u || kind == 3u || kind == 15u) {
            const float value = float_at(game, curve + (kind == 15u ? 412u : 408u));
            const float low = float_at(game, curve + 416u), high = float_at(game, curve + 420u);
            if (high <= low) result = value;
            else if (!(low < x)) result = 1.0f;
            else if (!(x < high)) result = value;
            else result = hot::psp_mul(value - 1.0f, x - low) / (high - low) + 1.0f;
        }
    }
    return result;
}

// func_088BB57C(this): the C library rand() step on the u16 seed at +0x68:
// seed = ((seed * 1103515245 + 12345) >> 16) & 0x7FFF.
GT_FUNCTION(0x088BB57Cu, func_088BB57C, Word, (Game &game, u32 a0)) {
    const u32 seed = u16_at(game, a0 + 0x68u);
    const u32 next = ((seed * 1103515245u + 12345u) >> 16) & 0x7FFFu;
    put16(game, a0 + 0x68u, static_cast<u16>(next));
    return next;
}

// func_088BB5A0(this) -> the next value of the 15-bit random generator at +0x6A
// (x = x * 0x41C64E6D + 0x3039, bits 16..30 kept — the ANSI C rand constants).
GT_FUNCTION(0x088BB5A0u, func_088BB5A0, Void, (Game &game, u32 a0)) {
    const u32 seed = u16_at(game, a0 + 0x6Au);
    const u32 next = ((seed * 0x41C64E6Du + 0x3039u) >> 16) & 0x7FFFu;
    put16(game, a0 + 0x6Au, static_cast<u16>(next));
}

// Reads the halfword at a0+0x68: v0 = bits 8-14 (`ext`), v1 = the low byte; f0 = ((high / 2) + (low / 256) - 1) * 2 * f12.
GT_FUNCTION(0x088BB5ECu, func_088BB5EC, Float, (Game &game, u32 a0, float f0)) {
    const u32 half = u16_at(game, a0 + 0x68u);
    const u32 low = half & 0xFFu;
    const u32 high = (half >> 8) & 127u;
    const float scaled_high = hot::psp_mul(static_cast<float>(static_cast<s32>(high)), std::bit_cast<float>(0x3C000000u));
    const float scaled_low = hot::psp_mul(static_cast<float>(static_cast<s32>(low)), std::bit_cast<float>(0x3B800000u));
    const float centred = (scaled_high + scaled_low) - 1.0f;
    return hot::psp_mul(centred + centred, f0);
}

// func_088BB664(this, curve, x) -> three fixed-point steps of y = func_08B49D7C(x * f), f = offset + 1 +
// k y^2 (k = curve +0x44, offset = curve +0x48, or 0 with f starting at 1 in mode 1 of +0x28).
GT_FUNCTION(0x088BB664u, func_088BB664, Float, (Game &game, u32 self, u32 curve, float x)) {
    float offset = float_at(game, curve + 0x48u);
    float factor;
    if (u8_at(game, self + 0x28u) == 1u) {
        factor = 1.0f;
        offset = 0.0f;
    } else {
        factor = offset + 1.0f;
    }
    Frame frame(game, 0x20u);
    float y = 0.0f;
    for (int step = 0; step < 3; ++step) {
        y = func_08B49D7C(game, hot::psp_mul(x, factor));
        factor = offset + (hot::psp_mul(hot::psp_mul(y, float_at(game, curve + 0x44u)), y) + 1.0f);
    }
    return y;
}

// func_088BB704(this, x) -> the curve value at x: +0x24 at or below 0, +0x28 above 125 or where x * +0x20
// reaches 1, else lerp(+0x24, +0x28, x * +0x20).
GT_FUNCTION(0x088BB704u, func_088BB704, Float, (Game &game, u32 self, float x)) {
    if (x <= 0.0f) {
        return float_at(game, self + 0x24u);
    }
    if (!(x <= std::bit_cast<float>(0x42FA0001u))) {
        return float_at(game, self + 0x28u);
    }
    const float t = hot::psp_mul(x, float_at(game, self + 0x20u));
    if (1.0f <= t) {
        return float_at(game, self + 0x28u);
    }
    const float low = float_at(game, self + 0x24u);
    return low + hot::psp_mul(t, float_at(game, self + 0x28u) - low);
}

// func_088BB914(a, b, rate, gain) -> the clamp to [0, 1] of rate + gain x (a - b), the difference limited to
// the function-local static ±2.78 at 0x08CE30A4 (set on first use under the guard 0x08CE3058).
GT_FUNCTION(0x088BB914u, func_088BB914, Float, (Game &game, float f0, float f1, float rate, float gain)) {
    float difference = f0 - f1;
    if (u8_at(game, 0x08CE3058u) == 0u) {
        Frame frame(game, 0x20u);
        if (static_cast<u32>(func_08B6441C(game, 0x08CE3058u)) != 0u) {
            put(game, 0x08CE30A4u, 0x4031C71Du);
            (void)func_08B64494(game, 0x08CE3058u);
        }
    }
    const float limit = float_at(game, 0x08CE30A4u);
    if (difference < -limit) difference = -limit;
    else if (limit < difference) difference = limit;
    float value = hot::psp_mul(difference, gain) + rate;
    if (1.0f < value) value = 1.0f;
    else if (value < 0.0f) value = 0.0f;
    return value;
}

// Whether the object at a1+0x24 has type 9 and bit 3 of its halfword +2.
GT_FUNCTION(0x088BBB68u, func_088BBB68, Word, (Game &game, u32, u32 a1)) {
    const u32 object = word(game, a1 + 0x24u);
    const u32 type = u8_at(game, object + 0xA5u);
    u32 result = 0u;
    if (type == 9u && (u16_at(game, object + 0x2u) & 0x8u) != 0u) result = 1u;
    return result;
}

// func_088BBB98(this) -> whether this->ptr24's byte at +0x6E is 60 or more.
GT_FUNCTION(0x088BBB98u, func_088BBB98, Word, (Game &game, u32 a0)) {
    return u8_at(game, word(game, a0 + 0x24u) + 0x6Eu) >= 0x3Cu ? 1u : 0u;
}

GT_FUNCTION(0x088BBBACu, func_088BBBAC, Float, (Game &game, u32, u32 a1, u32 out)) {
    // Clamps the entry's time (kinds 3 and 4), reports in *a2 whether the clock has reached it.
    const u32 entry = word(game, a1 + 0x24u);
    const u32 context = a1 + 4u;
    const u32 kind = u8_at(game, entry + 0x12u);
    float time = float_at(game, entry + 0x1Cu);
    u32 reached = 0u;
    if (kind == 3u || kind == 4u) {
        if (kind == 4u) {
            const float limit = float_at(game, entry + 0x18u);
            time = float_at(game, entry + 0x1Cu);
            if (!(time < limit)) time = limit;
        }
        const float clock = float_at(game, word(game, context + 4u) + 0x6C4u);
        reached = time <= clock ? 1u : 0u;
    }
    if (out != 0u) put(game, out, reached);
    return time;
}

// func_088BBC40(this) -> the virtual +0x18 of the object at +0x1C, with the byte at +0x10 of the
// object at +0x24.
GT_FUNCTION(0x088BBC40u, func_088BBC40, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x1Cu);
    const u32 value = u8_at(game, word(game, a0 + 0x24u) + 0x10u);
    Frame frame(game, 0x10u);
    return call_pointer(game, word(game, word(game, object) + 0x18u), {object, value}).v0;
}

// func_088BBC70(self, count, ...): func_088C50B8(hash, self->+0x1C, byte at self->+0x24 + 0x10) starts a hash over
// self->+0x24->+0x11 words, func_088C5324 feeds it `count` times and func_088C50C4 finishes it. A negative count skips the
// loop and only finishes.
GT_FUNCTION(0x088BBC70u, func_088BBC70, Word, (Game &game, u32 a0, s32 count)) {
    const u32 inner = word(game, a0 + 0x24u);
    Frame frame(game, 0x20u);
    const u32 hash = frame.at(0u);
    func_088C50B8(game, hash, word(game, a0 + 0x1Cu), u8_at(game, inner + 0x10u));
    u32 value = u8_at(game, inner + 0x11u) - 1u;
    if (count >= 0) {
        const u32 last = word(game, hash);
        u32 argument = value + 1u;
        u32 index = 0u;
        do {
            const u32 mixed = last ^ argument;
            ++index;
            if (mixed == 0u) argument = 0u;
            const u32 answer = func_088C5324(game, hash, argument);
            value = answer;
            argument = value + 1u;
        } while (static_cast<u32>(count) + 1u != index);
    }
    return func_088C50C4(game, hash, value);
}

// func_088BBED4(this, id, x, y, z) -> the id (of the three at 0x08C89DC4 this answers to, virtual +0x24)
// whose point (the virtual +0x8 of the virtual +0x1C's object fills a query) lies nearest (y, z); 6 when
// none does.
GT_FUNCTION(0x088BBED4u, func_088BBED4, Word, (Game &game, u32 self, u32 a1, float x, float y, float z)) {
    Frame frame(game, 0x90u);
    const u32 query = frame.at(0u);
    put(game, query, 1u);
    put(game, query + 12u, a1);
    put_float(game, query + 16u, x);
    put(game, query + 4u, 0u);
    put(game, query + 20u, 0u);
    u32 best = 6u;
    float nearest = std::bit_cast<float>(0x7F7FFFFFu);
    for (u32 entry = 0x08C89DC4u; entry != 0x08C89DD0u; entry += 4u) {
        const u32 id = word(game, entry);
        if (call_pointer(game, word(game, word(game, self) + 36u), {self, id}).v0 != id) continue;
        put(game, query + 8u, id);
        const u32 source = call_pointer(game, word(game, word(game, self) + 28u), {self}).v0;
        if (call_pointer(game, word(game, word(game, source) + 8u), {source, self, query}).v0 == 0u) continue;
        const float dy = float_at(game, query + 40u) - y, dz = float_at(game, query + 44u) - z;
        if (const float distance = hot::psp_mul(dy, dy) + hot::psp_mul(dz, dz); distance < nearest) {
            nearest = distance;
            best = id;
        }
    }
    return best;
}

} // namespace gt::game
