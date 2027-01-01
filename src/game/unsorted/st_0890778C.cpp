// Structured rewrites of functions from 0890778C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF1.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Checks the big-endian magic 0x4743616D at header + 0 (v0 = magic on mismatch, 0 otherwise) and converts the header to
// little-endian: relocates +4, +0x14, +0x1C by header - size, then fixes the tables at +0x14 and +0x1C through 08907634.
GT_FUNCTION(0x0890778Cu, relocate_and_swap_header, Void, (Game &game, Ptr<Object_08907694> header)) {
    auto swap = [](u32 value) { return __builtin_bswap32(value); };
    if (swap(header->magic) != 0x4743616Du) return;
    GT_FRAME(0x10u);
    const u32 base = header - swap(header->header_offset);
    header->header_offset = swap(header);
    header->first_list_pointer = swap(swap(header->first_list_pointer) + base);
    u32 index = 0u;
    while (index < swap(header->first_list_count)) {
        const u32 entry = index * 0x20u;
        ++index;
        add_offset_and_relocate(game, swap(header->first_list_pointer) + entry, base);
    }
    header->second_list_pointer = swap(swap(header->second_list_pointer) + base);
    index = 0u;
    while (index < swap(header->second_list_count)) {
        const u32 entry = index * 0x20u;
        ++index;
        add_offset_and_relocate(game, swap(header->second_list_pointer) + entry, base);
    }
      // the failed `index < count` test
}

// Polygon a0 (halfword total at +0, first-group count at +2, halfword plane indices from +4) against direction a1 with the
// 16-byte plane table a2: f0 = the first negative plane value, else the minimum of the first group (leaf, no frame).
GT_FUNCTION(0x08909184u, get_min_plane_distance, Float, (Game &game, Ptr<u16> polygon, Ptr<Vector3> direction, Ptr<Vector4> planes)) {
    s32 first_group = static_cast<s32>(polygon[1u]);
    float best = float_of(0x7F7FFFFFu);
    u32 done = 0u;
    if (first_group > 0) {
        const float dir_x = direction->x;
        const float dir_y = direction->y;
        const float dir_z = direction->z;
        Ptr<u16> cursor = polygon;
        float value = 0.0f;
        for (;;) {
            const Ptr<Vector4> plane = planes + cursor[2u] * 16u;
            value = psp_mul(plane->x, dir_x) + psp_mul(plane->y, dir_y);
            value += psp_mul(plane->z, dir_z);
            value += plane->w;
            if (value < 0.0f) {
                return value;
            }
            if (value < best) best = value;
            ++done;
            if (first_group == static_cast<s32>(done)) break;
            ++cursor;
        }
    }
    const s32 total = static_cast<s32>(*polygon);
    if (first_group < total) {
        u32 cursor = polygon + done * 2u;
        const float dir_x = direction->x;
        const float dir_y = direction->y;
        const float dir_z = direction->z;
        for (s32 remaining = total - first_group; remaining != 0; --remaining) {
            const Ptr<Vector4> plane = planes + u16_at(game, cursor + 4u) * 16u;
            const float value = (psp_mul(plane->x, dir_x) + psp_mul(plane->y, dir_y) +
                                 psp_mul(plane->z, dir_z)) + plane->w;
            if (value < 0.0f) {
                return value;
            }
            cursor += 2u;
        }
    }
    return best;
}

// Record `self` (a0): child pointer at +0, cached floats at +4/+8/+0xC. When the child is set and the cached floats
// differ from f12/f13/f14, stores them and caches at +0x10 the word at the pointer 0x08909B60(child) returns.
// v0 = 0 when the floats matched, the cached word after an update, untouched when the child is null.
GT_FUNCTION(0x08909A5Cu, update_cached_nearest_node, Void, (Game &game, Ptr<Object_089099A0> self, float x, float y, float z)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08909B60> child = self->child;
    if (child == 0u) return;
    if (x == self->x && y == self->y && z == self->z) return;
    self->x = x;
    self->y = y;
    self->z = z;
    const Ptr<Object_08909B60_result> list = find_nearest_grid_node(game, child, x, y, z);
    const Ptr<u16> value = list->f0;
    self->table = value;
}

// Appends (a1, f12, low byte of flag_word) as a 12-byte entry from +0x44 while the count at +0x5C is below 2; v0 = (count < 2).
GT_FUNCTION(0x0890B3E0u, append_entry_if_room, Void, (Game &game, Ptr<Object_08869D04_1> self, u32 value, u32 flag_word, float number)) {
    const u32 flag = flag_word & 0xFFu;
    const u32 count = self->entry_count;
    const bool room = static_cast<s32>(count) < 2;
    if (!room) return;
    self->entry_count = count + 1u;
    self->entries[count].f0 = value;
    self->entries[count].f8 = flag;
    self->entries[count].f4 = number;
}

// Picks the largest positive weight of the value floats at a0 + 4, switches to that entry of table t0 when it changed, then
// feeds the object held by a2 the weight and the entry's float at +0x18 times f12.
GT_FUNCTION(0x089128E8u, switch_to_strongest_entry, Void, (Game &game, Ptr<Object_089128E8> self, Ptr<Object_08911D88> owner, Ptr<Object_08911D88_1> holder, u32 value, Ptr<Object_089128E8_4> table, float scale)) {
    const s32 count = static_cast<s8>(value);
    Ptr<Object_08911D88_answer> object = 0u;
    {
        GT_FRAME(0x20u);
        u32 best = 0u;
        float largest = 0.0f;
        if (count > 0) {
            for (s32 index = 0; index < count; ++index) {
                const float weight = self->weights[index];
                if (largest < weight) {
                    largest = weight;
                    best = static_cast<u32>(index);
                }
            }
              // the end of the weights
            if (0.0f < largest) {
                const u32 current = static_cast<u32>(self->f0);
                if (current != best) {
                    const Ptr<Object_089128E8_4> entry = table + best * 4u;
                    self->f0 = best;
                    fill_pointer_and_call_slot_two(game, owner, holder, entry->f0);
                }
            }
        }
        object = holder->answer;
        if (object == 0u) return;
        call_virtual(game, object, 0x48u, {object}, {largest});
        const float scaled = psp_mul(self->f18[best], scale);
        call_virtual(game, object, 0x44u, {object}, {scaled});
    }
    const Ptr<Object_08911ED8_table> methods = object->method_table;
    call_address(game, methods->f50, {object});
}

// Fills the two float outputs (a3 = first, t0 = second) for the given kind from the object 0x08955300 returns: the entry
// 0x08CDD93C[kind] selects allowed object types; kinds 1 and 4/6/7 tail-call a handler, the others evaluate a row of two
// curves at the object's position. a0, a2 (the object's arguments) and a3/t0 are forwarded to the tail call.
GT_FUNCTION(0x08915970u, get_wheel_factors_by_kind, Void, (Game &game, Ptr<Car> first, u32 kind, u32 third, Ptr<float> out_a, Ptr<float> out_b)) {
    {
        GT_FRAME(0x30u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u},
                                     {22u, 0x18u}, {31u, 0x1Cu}});
        const Ptr<Wheel> object = get_indexed_state_member(game, first, third);
        *out_a = 0.0f;
        *out_b = 1.0f;
        const Ptr<Object_08915970_entry> entry = data_wheel_factor_table + kind * 4u;
        const u32 type = object->kind;
        const u32 allowed = entry->allowed;
        const u32 bit = 1u << (type & 31u);
        if ((bit & allowed) == 0u) return;
        if (kind == 1u) {
            frame.close();
            get_wheel_curve_outputs(game, first, third, out_a, out_b);
            return;
        }
        if (kind == 4u || kind == 6u || kind == 7u) {
            frame.close();
            compute_load_speed_factors(game, object, out_a, out_b);
            return;
        }
        if (object->f10C == 0u) {
            *out_a = 0.0f;
            *out_b = 1.0f;
            return;
        }
        u32 table_index = 0u;
        if (type < 0x17u) {
            if ((bit & 0x00200C02u) != 0u) {
                *out_a = 0.0f;
                *out_b = 1.0f;
                return;
            }
            if ((bit & 0x00500040u) != 0u) table_index = 2u;
            else if ((bit & 0x603Cu) != 0u) table_index = 1u;
        }
        const u32 offset = table_index * 4u + table_index * 128u;
        const u32 base_a = data_suspension_curve_table_a;
        const float first_a = evaluate_curve_at(game, offset + 0x20u + base_a, object->f104);
        const float second_a = evaluate_curve_at(game, offset + 0x6Cu + base_a, object->f100);
        const float sum_a = sqrt_or_zero(game, second_a * second_a + first_a * first_a);
        const Ptr<Object_08915970_row_a> row_a = offset + base_a;
        float value_a = sum_a;
        const float diff_a = object->f4C - row_a->f7C;
        if (0.0f < diff_a) value_a += diff_a * row_a->f80;
        if (value_a == 0.0f) {
            *out_a = value_a;
        } else {
            value_a += row_a->f78;
            *out_a = value_a;
        }
        const u32 base_b = data_suspension_curve_table_b;
        const float first_b = evaluate_curve_at(game, offset + 0x20u + base_b, object->f104);
        const float second_b = evaluate_curve_at(game, offset + 0x6Cu + base_b, object->f100);
        const Ptr<Object_08915970_row_b> row_b = offset + base_b;
        const float constant_b = row_b->constant;
        const float sum_b = sqrt_or_zero(game, second_b * second_b + first_b * first_b);
        float value_b = constant_b + sum_b;
        const float diff_b = object->f4C - row_b->f7C;
        if (0.0f < diff_b) value_b += diff_b * row_b->f80;
        *out_b = value_b;
    }
}

} // namespace gt::game
