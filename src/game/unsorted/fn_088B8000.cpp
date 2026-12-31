// Functions from 088B8000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE3.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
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

GT_FUNCTION(0x088B822Cu, func_088B822C, Word, (Game &game, Ptr<Object_088B723C> self, Ptr<Object_088B7F74_1> other, Ptr<Object_088B7F74_1> third)) {
    return build_culled_position_list(game, self, other, third);
}

// Adds to the list `out` the nodes of `map` that a path from node key `from` may go to next (from, context, to are 4-byte node
// keys {group, index, angle}; map holds the node groups). A free `from` takes the extremes of every group within 0x71B of its
// angle; otherwise the own group's neighbours and the extremes of the rest.
GT_FUNCTION(0x088B859Cu, collect_next_path_nodes, Void, (Game &game, Ptr<Object_088B6C1C_2> from, u32 context, Ptr<Object_088B859C_2> to, Ptr<Object_088B5DA4> map, u32 out)) {
    GT_FRAME(0x100u);
    // Writes a node key {group, index, angle} at frame offset `at`.
    const auto key = [&](u32 at, u32 group, u32 index, u32 angle) {
        put8(game, frame.at(at), group);
        put8(game, frame.at(at + 1u), index);
        put16(game, frame.at(at + 2u), angle);
    };
    const auto find = [&](u32 at) { return get_table_entry_2(game, map, frame.at(at)); };
    const auto y = [&](Ptr<Object_088B859C_node_y> node) { return float(node->f4); };
    // Stores the direction target - origin at frame offset `at` and returns its angle.
    const auto angle = [&](u32 at, Ptr<float> target, Ptr<float> origin) {
        put_float(game, frame.at(at), *target - *origin);
        put_float(game, frame.at(at + 4u), y(pointer_cast<Object_088B859C_node_y>(target)) - y(pointer_cast<Object_088B859C_node_y>(origin)));
        return get_xy_heading_as_short(game, frame.at(at));
    };
    // `out`, `context` and the other frame words are read back after every call, as the original does.
    const auto emit = [&](u32 at) { push_pooled_key_copy(game, word(game, frame.at(0x9Cu)), frame.at(at)); };
    const auto allowed = [&](Ptr<Object_088B6C1C_3> node) {
        return test_target_between_key_points(game, map, word(game, frame.at(0x98u)), from, node);
    };

    const u32 from_group = from->group;
    put(game, frame.at(0x9Cu), out);
    put(game, frame.at(0x98u), context);
    put8(game, frame.at(0x3Cu), from_group);
    put8(game, frame.at(0x3Du), from->f1);
    put16(game, frame.at(0x3Eu), from->f2);
    const u32 from_node = find(0x3Cu);
    put8(game, frame.at(0x38u), to->f0);
    put8(game, frame.at(0x39u), to->f1);
    put16(game, frame.at(0x3Au), to->f2);
    const u32 to_node = find(0x38u);
    const u32 blocked = does_segment_cross_any_polygon(game, map, from_node, to_node);
    const u32 group_now = from->group;
    if (blocked != 0u) {
        const float low = float_of(0xBDCCCCCDu) - map->low_bound;   // -0.1 - margin
        const float high = map->high_bound + float_of(0x3DCCCCCDu);  // margin + 0.1
        // A node is outside when its y is at or below the floor, or its x lies past either side of the band (never for a NaN).
        const auto outside = [&](Ptr<float> node, float floor) { return y(pointer_cast<Object_088B859C_node_y>(node)) <= floor || *node < low || high < *node; };
        // The middle of a group: halfway between its first node and its node count / 2.
        const auto middle = [&](Ptr<Object_088B859C_group> group, float &mx, float &my) {
            const Ptr<float> mid = group + (group->count >> 1) * 8u;
            my = psp_mul(y(pointer_cast<Object_088B859C_node_y>(group)) + y(pointer_cast<Object_088B859C_node_y>(mid)), 0.5f);
            mx = psp_mul(group->x + *mid, 0.5f);
        };
        if (group_now != 0xFFu) {
            put8(game, frame.at(0x24u), group_now);
            put8(game, frame.at(0x25u), from->f1);
            put16(game, frame.at(0x26u), from->f2);
            put(game, frame.at(0xA0u), map + 0xA4u);
            const Ptr<float> self = find(0x24u);
            const u32 count = map->record_count;
            put(game, frame.at(0x94u), count);
            const float floor = y(pointer_cast<Object_088B859C_node_y>(self));
            if (count == 0u) return;
            u32 own = group_now;
            for (u32 g = 0u; g != word(game, frame.at(0x94u)); ++g) {
                if (g != 0u) own = from->group;
                const Ptr<Object_088B859C_group> group = word(game, frame.at(0xA0u)) + g * 0x48u;
                if (g == own) {
                    // the previous and the next node of the own group
                    u32 index = from->f1;
                    const u32 previous = (index != 0u ? index : u32(group->count)) - 1u;
                    key(0x20u, g, previous, 0u);
                    key(0x40u, g, previous, 0u);
                    const u32 before = find(0x20u);
                    if (!outside(before, floor)) {
                        if (does_segment_cross_other_polygon(game, map, self, before, g) == 0u && allowed(before) != 0u) {
                            put16(game, frame.at(0x42u), angle(0x70u, before, self));
                            emit(0x40u);
                        }
                        index = from->f1;
                    }
                    const u32 next = index == group->count - 1u ? 0u : (index + 1u) & 0xFFu;
                    key(0x1Cu, g, next, 0u);
                    key(0x44u, g, next, 0u);
                    const u32 after = find(0x1Cu);
                    if (!outside(after, floor) && does_segment_cross_other_polygon(game, map, self, after, g) == 0u &&
                        allowed(after) != 0u) {
                        put16(game, frame.at(0x46u), angle(0x68u, after, self));
                        emit(0x44u);
                    }
                    continue;
                }
                // another group: the nodes furthest either way across the line to its middle
                float mx = 0.0f, my = 0.0f;
                middle(group, mx, my);
                const float dy = my - y(pointer_cast<Object_088B859C_node_y>(self));
                const float dx = mx - *self;
                const float nx = -dy;
                u32 nodes = group->count;
                if (nodes == 0u) continue;
                float least = 1.0f, most = -1.0f;
                put(game, frame.at(0x90u), 0xFFFFFFFFu);
                put(game, frame.at(0x8Cu), 0xFFFFFFFFu);
                for (u32 index = 0u; index < nodes; ++index) {
                    key(0x18u, g, index, 0u);
                    const Ptr<float> node = find(0x18u);
                    if (outside(node, floor)) continue;
                    if (does_segment_cross_any_polygon(game, map, self, node) == 0u && allowed(pointer_cast<Object_088B6C1C_3>(node)) != 0u) {
                        const float across = psp_mul(nx, *node - *self) + psp_mul(dx, y(pointer_cast<Object_088B859C_node_y>(node)) - y(pointer_cast<Object_088B859C_node_y>(self)));
                        if (across < least) { least = across; put(game, frame.at(0x90u), index); }
                        if (most < across) { most = across; put(game, frame.at(0x8Cu), index); }
                    }
                    nodes = group->count;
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
        put8(game, frame.at(0xDu), from->f1);
        put16(game, frame.at(0xEu), from->f2);
        put(game, frame.at(0xA0u), map + 0xA4u);
        const Ptr<float> self = find(0xCu);
        const float floor = y(pointer_cast<Object_088B859C_node_y>(self));
        const u32 count = map->record_count;
        put(game, frame.at(0x88u), count);
        if (count == 0u) return;
        for (u32 g = 0u; g != word(game, frame.at(0x88u)); ++g) {
            const Ptr<Object_088B859C_group> group = word(game, frame.at(0xA0u)) + g * 0x48u;
            float mx = 0.0f, my = 0.0f;
            middle(group, mx, my);
            const float dy = my - y(pointer_cast<Object_088B859C_node_y>(self));
            const float dx = mx - *self;
            const float nx = -dy;
            u32 nodes = group->count;
            if (nodes == 0u) continue;
            float least = 1.0f, most = -1.0f;
            put(game, frame.at(0x84u), 0xFFFFFFFFu);
            put(game, frame.at(0x80u), 0xFFFFFFFFu);
            for (u32 index = 0u; index < nodes; ++index) {
                key(8u, g, index, 0u);
                const Ptr<float> node = find(8u);
                if (outside(node, floor)) continue;
                if (does_segment_cross_any_polygon(game, map, self, node) == 0u) {
                    const float across = psp_mul(nx, *node - *self) + psp_mul(dx, y(pointer_cast<Object_088B859C_node_y>(node)) - y(pointer_cast<Object_088B859C_node_y>(self)));
                    if (across < least) { least = across; put(game, frame.at(0x84u), index); }
                    if (most < across) { most = across; put(game, frame.at(0x80u), index); }
                }
                nodes = group->count;
            }
            const auto keep = [&](u32 slot, u32 index, u32 delta_at) {
                key(slot, g, index, 0u);
                key(0x44u, g, index, 0u);
                const u32 node = find(slot);
                const u32 direction = angle(delta_at, node, self);
                const s32 turn = static_cast<s16>(direction - from->f2);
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
    const u32 to_group = to->f0;
    const u32 to_index = to->f1;
    const u32 to_angle = to->f2;
    if (group_now != 0xFFu) {
        key(0x34u, to_group, to_index, to_angle);
        const u32 node = find(0x34u);
        if (allowed(node) == 0u) return;
    }
    key(0x2Cu, to_group, to_index, to_angle);
    const u32 target = find(0x2Cu);
    key(0x28u, group_now, from->f1, from->f2);
    const u32 origin = find(0x28u);
    const u32 direction = angle(0x78u, target, origin);
    key(0x30u, 0xFFu, 1u, direction);
    emit(0x30u);
}

// write_bytes_and_advance(cursor, source, size) -> the cursor advanced by size after copying size bytes to it: 1, 2,
// 4 and 8 bytes byte by byte (little-endian), any other size with gt_libc_memcpy.
GT_FUNCTION(0x088BA424u, write_bytes_and_advance, Void, (Game &game, Ptr<Object_088BA424> cursor, Ptr<Object_088BA424_1> source, u32 size)) {
    const Ptr<Object_088BA424_at_> at = cursor->write_position;
    const auto put_word = [&](Ptr<u8> to, u32 value) {
        for (u32 i = 0u; i < 4u; ++i) to[i] = static_cast<u8>(static_cast<u8>((value >> (i * 8u))));
    };
    switch (size) {
    case 1u:
        at->low_byte = u8_at(game, source);
        break;
    case 2u: {
        const u32 value = u16_at(game, source);
        at->high_byte = static_cast<u8>(static_cast<u8>((value >> 8)));
        at->low_byte = static_cast<u8>(static_cast<u8>(value));
        break;
    }
    case 4u:
        put_word(address_of(at->low_byte), source->low_word);
        break;
    case 8u: {
        const u32 low = source->low_word;
        const u32 high = source->high_word;
        put_word(address_of(at->low_byte), low);
        put_word(address_of(at->high_word), high);
        break;
    }
    default: {
        GT_FRAME(0x10u);
        (void)gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(at), pointer_cast<u8>(source), size);
    }
    }
    const Ptr<Object_088BA424_at_> moved = cursor->write_position + size;
    cursor->write_position = moved;
}

// func_088BA61C() -> 0x08CDD114.
GT_FUNCTION(0x088BA61Cu, func_088BA61C, Word, (Game &)) {
    return data_08CDD114;
}

// 0x088BA628 (a0 = destination record, a1 = source record): clears 0x2BC bytes of the destination, copies the three
// leading bytes, then scales the source's bytes into the destination's floats and runs the 0x08946734 vector builders.
GT_FUNCTION(0x088BA628u, unpack_scaled_parameters, Void, (Game &game, Ptr<Object_088BA628> dst, Ptr<u8> src)) {
    GT_FRAME(0x30u);
    const auto byte = [&](u32 offset) { return static_cast<float>(src[offset]); };
    constexpr float k100 = 100.0f;
    constexpr float kMinus100 = -100.0f;
    constexpr float kTenth = 0.1f;
    constexpr float kHundredth = 0.01f;
    const float inverse36 = std::bit_cast<float>(0x3E8E38E4u);  // the 0x3E8E38E4 constant of the 0x62/0x63 entries

    gt_libc_memset(game, address_of(dst->f0), 0u, 0x2BCu);
    dst->f0 = *src;
    dst->f1 = src[1u];
    dst->f2 = src[2u];
    dst->f9 = 0u;
    dst->f7C = 0.0f;
    dst->f84 = 0.0f;
    dst->f8C = 0.0f;
    dst->f88 = 0.0f;
    dst->f4 = byte(3u) / k100;

    if (src[40u] != 0u) {
        dst->f9 = 1u;
        dst->f7C = byte(0x2Bu) * kTenth;
        dst->f84 = byte(0x2Cu) * kTenth;
    }
    u32 flags = dst->f9;
    if (src[41u] != 0u) {
        flags |= 2u;
        dst->f9 = flags;
    }
    if (src[42u] != 0u) {
        flags |= 4u;
        dst->f9 = flags;
    }
    if ((flags & 0xFFu) != 0u) {
        dst->f88 = byte(0x2Du) * kTenth;
        dst->f8C = byte(0x2Eu) * kTenth;
    }
    const u32 spread = src[48u];
    dst->spread = spread;
    if (spread != 0u) {
        dst->f90 = byte(0x31u) * kHundredth;
        dst->f94 = byte(0x32u) * kHundredth;
    }

    dst->fD = src[52u];
    dst->f98 = byte(0x35u) * kHundredth;
    dst->f8 = src[36u];
    dst->f78 = byte(0x25u) * kTenth;
    dst->f14 = byte(0x9u);
    dst->f18 = byte(0xAu);
    dst->f1C = byte(0xBu) * kTenth;
    dst->f20 = byte(0xCu) * kTenth;
    dst->f24 = byte(0xDu) * kTenth;
    dst->f28 = byte(0xEu) * kTenth;
    dst->f30 = byte(0x10u) * kTenth;
    dst->f34 = byte(0x11u) * kTenth;
    dst->f38 = byte(0x12u) * kTenth;
    dst->f3C = byte(0x13u) * kTenth;
    dst->f40 = byte(0x14u) * kTenth;
    dst->f44 = byte(0x15u) * kTenth;
    dst->f48 = byte(0x16u) * kTenth;
    dst->fE = 0u;
    dst->f60 = byte(0x1Cu) * kHundredth;

    dst->f9C = byte(0x39u) / k100;
    dst->fA0 = byte(0x3Au) / k100;
    dst->fA4 = byte(0x3Bu) / kMinus100;
    dst->fA8 = byte(0x3Cu) / kMinus100;
    dst->fAC = byte(0x3Du) / k100;
    dst->fB0 = byte(0x3Eu) / k100;
    check_three_conditions_and_clear(game, address_of(dst->fB4), 2u, address_of(dst->f9C), address_of(dst->fA4));
    check_three_conditions_and_clear(game, address_of(dst->fC0), 2u, address_of(dst->f9C), address_of(dst->fAC));

    dst->gate = 0u;
    dst->fCC = byte(0x40u) / k100;
    dst->fD0 = byte(0x41u) / k100;
    dst->fD4 = byte(0x42u) / kMinus100;
    dst->fD8 = byte(0x43u) / kMinus100;
    dst->fDC = byte(0x44u) / k100;
    dst->fE0 = byte(0x45u) / k100;
    check_three_conditions_and_clear(game, address_of(dst->fE4), 2u, address_of(dst->fCC), address_of(dst->fD4));
    check_three_conditions_and_clear(game, address_of(dst->fF0), 2u, address_of(dst->fCC), address_of(dst->fDC));

    dst->scale = byte(0x46u) / k100;
    const u32 entries = src[71u];
    for (u32 i = 0u; i < entries; ++i) {
        dst->f100[i] = byte(0x48u + i) / k100;
        dst->f130[i] = byte(0x54u + i) / k100;
    }
    check_three_conditions_and_clear(game, address_of(dst->f160), entries, address_of(dst->f100[0u]), address_of(dst->f130[0u]));

    dst->f198 = byte(0x60u) / k100;
    dst->f19C = byte(0x61u) / k100;
    dst->f1A0 = byte(0x62u) * inverse36;
    dst->f1A4 = byte(0x63u) * inverse36;
    dst->f1A8 = byte(0x64u) / k100;
    dst->f1AC = byte(0x65u) / k100;
    for (u32 i = 0u; i < 6u; ++i) {
        dst->f1B0[i] = byte(0x66u + i) / k100;
        dst->f1C8[i] = byte(0x6Cu + i) / k100;
        dst->f1E0[i] = byte(0x72u + i) / k100;
        dst->f1F8[i] = byte(0x78u + i) / k100;
        dst->f210[i] = byte(0x7Eu + i) / k100;
    }
    check_three_conditions_and_clear(game, address_of(dst->first_curve), 6u, address_of(dst->f1B0[0u]), address_of(dst->f1C8[0u]));
    check_three_conditions_and_clear(game, address_of(dst->second_curve), 6u, address_of(dst->f1B0[0u]), address_of(dst->f1E0[0u]));
    check_three_conditions_and_clear(game, address_of(dst->f240), 6u, address_of(dst->f1B0[0u]), address_of(dst->f1F8[0u]));
    check_three_conditions_and_clear(game, address_of(dst->f24C), 6u, address_of(dst->f1B0[0u]), address_of(dst->f210[0u]));

    dst->f258 = byte(0x84u) / k100;
    for (u32 i = 0u; i < 4u; ++i) {
        dst->f25C[i] = byte(0x88u + i) / k100;
        dst->f26C[i] = byte(0x8Cu + i) / k100;
    }
    check_three_conditions_and_clear(game, address_of(dst->f27C), 4u, address_of(dst->f25C[0u]), address_of(dst->f26C[0u]));

    dst->f288 = byte(0x86u) / k100;
    dst->f28C = byte(0x87u) / k100;
    for (u32 i = 0u; i < 4u; ++i) {
        dst->f290[i] = byte(0x90u + i) / k100;
        dst->f2A0[i] = byte(0x94u + i) / k100;
    }
    frame.close();
    check_three_conditions_and_clear(game, address_of(dst->f2B0), 4u, address_of(dst->f290[0u]), address_of(dst->f2A0[0u]));
}

// unpack_parameters_with_override(this, other, flag): unpack_scaled_parameters(...), then with flag the bytes +0xE and +0xF = the byte +0x38 of other.
GT_FUNCTION(0x088BADB4u, unpack_parameters_with_override, Void, (Game &game, Ptr<Object_088BA628> self, Ptr<Object_088BADB4_1> other, u32 copy_flag)) {
    const u32 flag = copy_flag & 255u;
    GT_FRAME(0x10u);
    (void)unpack_scaled_parameters(game, self, address_of(other->parameters));
    if (flag == 0u) return;
    self->fE = other->f38;
    self->gate = other->f38;
}

// Float of the slot chosen by a byte of the record.
GT_FUNCTION(0x088BB15Cu, get_record_slot_value, Float, (Game &game, Ptr<Object_088BB15C> self, Ptr<u32> base, u32 offset)) {
    const Ptr<Object_088BB15C_record> record = offset + *base;
    const u32 slot = record->slot_index;
    return self->slot_values[slot];
}

GT_FUNCTION(0x088BB3F0u, func_088BB3F0, Void, (Game &game, Ptr<Object_088BB178> out, Ptr<Object_088B2B4C_2> base, Ptr<Object_088BB178_2> record2, Ptr<Object_088B5534_1> record3, Ptr<Object_088BA628> block, u32 offset)) {
    build_adjusted_parameters(game, out, base, record2, record3, block, offset);
}

// get_curve_factor(kind, curve, mode, x) -> 1 in mode 0; for kinds 3 and 5 (15 in mode 2) the curve's value
// +0x198 (+0x19C for 15) reached from 1 across [+0x1A0, +0x1A4] linearly in x; 1 otherwise.
GT_FUNCTION(0x088BB4B8u, get_curve_factor, Float, (Game &game, u32 kind, Ptr<Object_088BB4B8_1> curve, u32 mode, float x)) {
    float result = 1.0f;
    if (mode != 0u) {
        if (mode == 2u && kind == 5u) kind = 15u;
        if (kind == 5u || kind == 3u || kind == 15u) {
            const float value = float_at(game, curve + (kind == 15u ? 412u : 408u));
            const float low = curve->low_factor, high = curve->high_factor;
            if (high <= low) result = value;
            else if (!(low < x)) result = 1.0f;
            else if (!(x < high)) result = value;
            else result = hot::psp_mul(value - 1.0f, x - low) / (high - low) + 1.0f;
        }
    }
    return result;
}

// advance_random_seed(this): the C library rand() step on the u16 seed at +0x68:
// seed = ((seed * 1103515245 + 12345) >> 16) & 0x7FFF.
GT_FUNCTION(0x088BB57Cu, advance_random_seed, Word, (Game &game, Ptr<Object_088BB57C> self)) {
    const u32 seed = self->random_seed;
    const u32 next = ((seed * 1103515245u + 12345u) >> 16) & 0x7FFFu;
    self->random_seed = static_cast<u16>(next);
    return next;
}

// advance_second_random_seed(this) -> the next value of the 15-bit random generator at +0x6A
// (x = x * 0x41C64E6D + 0x3039, bits 16..30 kept — the ANSI C rand constants).
GT_FUNCTION(0x088BB5A0u, advance_second_random_seed, Void, (Game &game, Ptr<Object_088BB57C> state)) {
    const u32 seed = state->second_random_seed;
    const u32 next = ((seed * 0x41C64E6Du + 0x3039u) >> 16) & 0x7FFFu;
    state->second_random_seed = static_cast<u16>(next);
}

// Reads the halfword at self+0x68: v0 = bits 8-14 (`ext`), v1 = the low byte; scale = ((high / 2) + (low / 256) - 1) * 2 * f12.
GT_FUNCTION(0x088BB5ECu, get_scaled_random_offset, Float, (Game &game, Ptr<Object_088BB57C> self, float scale)) {
    const u32 half = self->random_seed;
    const u32 low = half & 0xFFu;
    const u32 high = (half >> 8) & 127u;
    const float scaled_high = hot::psp_mul(static_cast<float>(static_cast<s32>(high)), std::bit_cast<float>(0x3C000000u));
    const float scaled_low = hot::psp_mul(static_cast<float>(static_cast<s32>(low)), std::bit_cast<float>(0x3B800000u));
    const float centred = (scaled_high + scaled_low) - 1.0f;
    return hot::psp_mul(centred + centred, scale);
}

// iterate_square_root_estimate(this, curve, x) -> three fixed-point steps of y = sqrt_or_zero(x * f), f = offset + 1 +
// k y^2 (k = curve +0x44, offset = curve +0x48, or 0 with f starting at 1 in mode 1 of +0x28).
GT_FUNCTION(0x088BB664u, iterate_square_root_estimate, Float, (Game &game, Ptr<Object_088BB664> self, Ptr<Object_088BB664_1> curve, float x)) {
    float offset = curve->sqrt_offset;
    float factor;
    if (self->f28 == 1u) {
        factor = 1.0f;
        offset = 0.0f;
    } else {
        factor = offset + 1.0f;
    }
    GT_FRAME(0x20u);
    float y = 0.0f;
    for (int step = 0; step < 3; ++step) {
        y = sqrt_or_zero(game, hot::psp_mul(x, factor));
        factor = offset + (hot::psp_mul(hot::psp_mul(y, curve->quadratic_coefficient), y) + 1.0f);
    }
    return y;
}

// evaluate_clamped_ramp(this, x) -> the curve value at x: +0x24 at or below 0, +0x28 above 125 or where x * +0x20
// reaches 1, else lerp(+0x24, +0x28, x * +0x20).
GT_FUNCTION(0x088BB704u, evaluate_clamped_ramp, Float, (Game &game, Ptr<Object_088BB664_1> self, float x)) {
    if (x <= 0.0f) {
        return self->lower_clamp;
    }
    if (!(x <= std::bit_cast<float>(0x42FA0001u))) {
        return self->upper_clamp;
    }
    const float t = hot::psp_mul(x, self->ramp_scale);
    if (1.0f <= t) {
        return self->upper_clamp;
    }
    const float low = self->lower_clamp;
    return low + hot::psp_mul(t, self->upper_clamp - low);
}

// compute_clamped_rate(a, b, rate, gain) -> the clamp to [0, 1] of rate + gain x (a - b), the difference limited to
// the function-local static ±2.78 at 0x08CE30A4 (set on first use under the guard 0x08CE3058).
GT_FUNCTION(0x088BB914u, compute_clamped_rate, Float, (Game &game, float first, float second, float rate, float gain)) {
    float difference = first - second;
    if (g_clamped_rate_is_ready->is_initialized == 0u) {
        GT_FRAME(0x20u);
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_clamped_rate_is_ready))) != 0u) {
            bits(g_clamped_rate_limit) = 0x4031C71Du;
            (void)cxa_guard_release(game, &g_clamped_rate_is_ready);
        }
    }
    const float limit = g_clamped_rate_limit;
    if (difference < -limit) difference = -limit;
    else if (limit < difference) difference = limit;
    float value = hot::psp_mul(difference, gain) + rate;
    if (1.0f < value) value = 1.0f;
    else if (value < 0.0f) value = 0.0f;
    return value;
}

// Whether the object at holder+0x24 has type 9 and bit 3 of its halfword +2.
GT_FUNCTION(0x088BBB68u, Class_08CC3288_is_type_nine_flagged, Word, (Game &game, Ptr<u32>, Ptr<Object_088BBB68_1> holder)) {
    const Ptr<Object_088BBB68_object> object = holder->f24;
    const u32 type = object->type;
    u32 result = 0u;
    if (type == 9u && (object->flags & 0x8u) != 0u) result = 1u;
    return result;
}

// func_088BBB98(this) -> whether this->ptr24's byte at +0x6E is 60 or more.
GT_FUNCTION(0x088BBB98u, func_088BBB98, Word, (Game &game, Ptr<Object_088BBB98> self)) {
    return self->car->f6E >= 0x3Cu ? 1u : 0u;
}

GT_FUNCTION(0x088BBBACu, Class_08CC3288_get_entry_time_and_reached, Float, (Game &game, Ptr<u32>, Ptr<Object_088BBBAC_1> object, Ptr<Object_088BBBAC_2> out)) {
    // Clamps the entry's time (kinds 3 and 4), reports in *a2 whether the clock has reached it.
    const Ptr<Object_088BBBAC_entry> entry = object->entry;
    const Ptr<Object_088BBBAC_context> context = address_of(object->context);
    const u32 kind = entry->kind;
    float time = entry->time;
    u32 reached = 0u;
    if (kind == 3u || kind == 4u) {
        if (kind == 4u) {
            const float limit = entry->limit;
            time = entry->time;
            if (!(time < limit)) time = limit;
        }
        const float clock = context->clock_source->f6C4;
        reached = time <= clock ? 1u : 0u;
    }
    if (out != 0u) out->reached = reached;
    return time;
}

// query_object_with_entry_byte(this) -> the virtual +0x18 of the object at +0x1C, with the byte at +0x10 of the
// object at +0x24.
GT_FUNCTION(0x088BBC40u, query_object_with_entry_byte, Word, (Game &game, Ptr<Object_088BBC40> self)) {
    const Ptr<Object_088BBC40_object> object = self->f1C;
    const u32 value = self->inner->f10;
    GT_FRAME(0x10u);
    return call_pointer(game, object->method_table->f18, {object, value}).v0;
}

// skip_records_repeatedly(self, count, ...): func_088C50B8(hash, self->+0x1C, byte at self->+0x24 + 0x10) starts a hash over
// self->+0x24->+0x11 words, skip_marked_records_forward feeds it `count` times and func_088C50C4 finishes it. A negative count skips the
// loop and only finishes.
GT_FUNCTION(0x088BBC70u, skip_records_repeatedly, Word, (Game &game, Ptr<Object_088BBC40> self, s32 count)) {
    const Ptr<Object_088BBC70_inner> inner = self->inner;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_088C50B8, hash, 0u);
    func_088C50B8(game, &hash, self->f1C, inner->f10);
    u32 value = inner->f11 - 1u;
    if (count >= 0) {
        const u32 last = hash.count;
        u32 argument = value + 1u;
        u32 index = 0u;
        do {
            const u32 mixed = last ^ argument;
            ++index;
            if (mixed == 0u) argument = 0u;
            const u32 answer = skip_marked_records_forward(game, &hash.count, argument);
            value = answer;
            argument = value + 1u;
        } while (static_cast<u32>(count) + 1u != index);
    }
    return func_088C50C4(game, pointer_cast<Object_088C50C4>(&hash), value);
}

// find_nearest_point_id(this, id, x, y, z) -> the id (of the three at 0x08C89DC4 this answers to, virtual +0x24)
// whose point (the virtual +0x8 of the virtual +0x1C's object fills a query) lies nearest (y, z); 6 when
// none does.
GT_FUNCTION(0x088BBED4u, find_nearest_point_id, Word, (Game &game, Ptr<Object_088BBED4> self, u32 a1, float x, float y, float z)) {
    GT_FRAME(0x90u);
    const u32 query = frame.at(0u);
    put(game, query, 1u);
    put(game, query + 12u, a1);
    put_float(game, query + 16u, x);
    put(game, query + 4u, 0u);
    put(game, query + 20u, 0u);
    u32 best = 6u;
    float nearest = std::bit_cast<float>(0x7F7FFFFFu);
    for (Ptr<u32> entry = table_nearest_point_ids; entry != data_nearest_point_table_end; ++entry) {
        const u32 id = *entry;
        if (call_pointer(game, self->method_table->f24, {self, id}).v0 != id) continue;
        put(game, query + 8u, id);
        const Ptr<Object_088BBED4_source> source = call_pointer(game, self->method_table->f1C, {self}).v0;
        if (call_pointer(game, source->f0->f8, {source, self, query}).v0 == 0u) continue;
        const float dy = float_at(game, query + 40u) - y, dz = float_at(game, query + 44u) - z;
        if (const float distance = hot::psp_mul(dy, dy) + hot::psp_mul(dz, dz); distance < nearest) {
            nearest = distance;
            best = id;
        }
    }
    return best;
}

} // namespace gt::game
