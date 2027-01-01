// Structured rewrites of functions from 088F9E38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F9E38 {

using namespace gt::game::structured;

namespace {

// Copies the six words of a box (minimum x, y, z then maximum x, y, z).
static void copy_box_329(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x18u; offset += 4u) put(game, to + offset, word(game, from + offset));
}

} // namespace

} // namespace st_088F9E38
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F9E38;

// Looks for the halfword key (a1) in the 4-byte entries of the list that word(a0) holds (first at +4, end at +8).
// On a match it calls 0x08B03A04, 0x08BBBC8C on the entry and then 0x08BBB790; on a miss it gives the last key seen.
GT_FUNCTION(0x088F9E38u, erase_list_entry_by_key, Void, (Game &game, Ptr<Object_088F9E38> list, u32 key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BBB790_2, local_0, 0u);
    const Ptr<Object_088F9E38_holder> holder = list->holder;
    u32 cursor = holder->cursor.f0;
    const u32 end = holder->cursor.f4;
    if (cursor == end) return;
    for (;;) {
        const u32 found = static_cast<u32>(s16_at(game, cursor));
        if (found == key) break;
        if (cursor + 4u == end) {
            return;
        }
        cursor += 4u;
    }
    func_08B03A04(game, holder->f1C, key);
    const Ptr<Object_08BBB790> target = erase_element(game, address_of(list->holder->cursor), cursor);
    const u32 limit = list->holder->cursor.f4;
    local_0.function = 0x08BBB694u;
    local_0.span = 0u;
    call_on_each_element(game, target, limit, &local_0);
}

// Builds a 0x20-byte object holding the value a1 into out[0], and puts in out[1] the function-local static at
// 0x08D76158, which is constructed on first use under the guard byte 0x08D76150.
GT_FUNCTION(0x088FA158u, make_object_with_static, Void, (Game &game, Ptr<Object_08889BB4> out, Ptr<Object_08889BB4> value)) {
    constexpr Ptr<s8> guard = &g_08D76150;
    constexpr Ptr<Object_08BBB6C8> shared = pointer_cast<Object_08BBB6C8>(&g_08D76158);
    GT_FRAME(0x20u);
    const Ptr<Object_08BBB988> object = static_cast<u32>(operator_new(game, 0x20u));
    object->head = pointer_cast<Object_08889D4C_1>(methods_08CC40C0);
    object->first_list.f8 = 0u;
    object->first_list.f4 = 0u;
    put(game, object + 4u, 0u);
    put(game, object + 0x10u, 0u);
    object->second_list.f8 = 0u;
    object->second_list.f4 = 0u;
    object->f1C = value;
    out->f0 = pointer_cast<Object_08893280>(object);
    const s32 built = *guard;
    if (built == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        shared->method_table = methods_08CC40E0;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    out->deleter = shared;
}

// Asks 0x088FAC2C about word(a0 + 4); if it answers, fills the block a1 through 0x08BBBE68, sets its +0x10/+0x14 to 0.5
// and +0x18 to 0, and returns the index the query left, or -1 (none, or a negative status).
GT_FUNCTION(0x088FA58Cu, Class_08CC4140_find_segment_hit, Word, (Game &game, Ptr<Object_088FA58C> self, Ptr<Object_088FA58C_1> out, Ptr<Object_088FA58C_2> from, Ptr<Object_088FA58C_3> to)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x30u), 0u);
    put(game, frame.at(0x34u), 0xFFFFFFFFu);
    u32 result = 0xFFFFFFFFu;
    if (intersect_segment_3(game, self->segments, frame.at(0u), from, to) != 0u) {
        copy_four_floats_2(game, address_of(out->f0), frame.at(0x1Cu));
        const s32 status = s32_at(game, frame.at(0x34u));
        const u32 index = word(game, frame.at(0x30u));
        result = status < 0 ? 0xFFFFFFFFu : index;
        out->f14 = 0.5f;
        out->f18 = 0u;
        out->f10 = 0.5f;
    }
    return result;
}

// The float at +0xC of 16-byte entry entry_index: in the table at +0x50 of the object at a0 + 4, else in the table at +0x5C of
// the object at a0, else 0.
GT_FUNCTION(0x088FAEFCu, get_point_fourth_float, Float, (Game &game, Ptr<Object_08898918_1> self, u32 entry_index)) {
    const u32 offset = entry_index * 16u;
    const Ptr<Object_08900DE8> second = self->f4;
    if (second != 0u) {
        return float_at(game, offset + second->point_address + 0xCu);
    }
    const Ptr<Object_08903350> first = self->f0;
    if (first != 0u) return float_at(game, offset + first->point_data + 0xCu);
    return 0.0f;
}

// Forwards the low byte of `flag_word` to 0x089010A0 on the second object, else to 0x08903568 on the first; 0 with neither.
GT_FUNCTION(0x088FB100u, get_wrapped_difference_2, Float, (Game &game, Ptr<Object_088FB100> self, u32 flag_word, float value, float step)) {
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08900DE8> second = self->f4;
    if (second != 0u) {
        return subtract_and_wrap(game, second, flag, value, step);
    }
    const Ptr<Object_08903350> first = self->f0;
    if (first != 0u) return get_wrapped_difference(game, first, flag, value, step);
    return 0.0f;
}

// Adds object a1 to the list at +0x540 of the entry that virtual slot 0x30 of a0 answers (0 without one, else 1).
// The insertion flag is 1, after the object's slot 3 has run, when neither the entry check nor its name test applies.
GT_FUNCTION(0x088FC214u, add_object_to_entry_list, Word, (Game &game, u32 self, Ptr<Object_088FC214_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088FC214_entry> entry = call_virtual(game, self, 0x30u, {self}).v0;
    if (entry == 0u) {
        return 0u;
    }
    const Ptr<u8> name = call_virtual(game, object, 8u, {object}).v0;
    const u32 kind = entry->f4->f2C;
    bool direct = kind == 0u && func_08906398(game, address_of(entry->f34)) != 0u;
    if (!direct) direct = gt_libc_strcmp(game, name, text_08CA0DBC) != 0u;
    u32 flag = 0u;
    if (!direct) {
        const Ptr<Object_088FC214_handle> handle = entry->f18;
        const Ptr<Object_088FC214_table> table = object->table;
        const Ptr<Object_088FC214_holder> holder = handle->holder;
        const u32 method = table->method;
        call_pointer(game, method, {object, holder->f18, 0u, table});
        flag = 1u;
    }
    add_or_merge_keyed_flag(game, address_of(entry->keyed_flag), object, flag);
    return 1u;
}

// Big-endian table lookup: if the record a0 starts with the magic and index a1 is below the count of 0x088FDA60, returns
// word a1 of the table whose address is at +4 of what 0x088FD9AC gives; otherwise 0.
GT_FUNCTION(0x088FDA84u, get_table_word_by_index_2, Word, (Game &game, Ptr<Object_088FD9AC> record, u32 index)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (__builtin_bswap32(record->magic) == 0x47636966u) {
        if (signed_of(index) < signed_of(get_current_entry_first_word(game, record))) {
            const Ptr<Object_088FDA84_header> header = get_current_table_word(game, record);
            const Ptr<u32> table = __builtin_bswap32(header->table);
            result = __builtin_bswap32(table[index]);
        }
    }
    return result;
}

// Frees the block held at +4 of a0, if any, and clears the field.
GT_FUNCTION(0x088FDF98u, free_held_block, Void, (Game &game, Ptr<Object_088FDF98> self)) {
    GT_FRAME(0x10u);
    const u32 block = self->block;
    if (block != 0u) {
        gt_libc_free(game, block);
        self->block = 0u;
    }
}

// Constructs the object a0: a new cleared 0x64-byte state at +0, the guarded static 0x08D76990 at +4, the flag bytes
// +8..+0xC (only +9 set), and then 0x08B28DCC on the member at +0x10.
GT_FUNCTION(0x088FEA94u, Class_08CC5370_construct, Void, (Game &game, Ptr<Object_088FEA94> out)) {
    constexpr Ptr<s8> guard = pointer_cast<s8>(&g_08D76988);
    constexpr Ptr<u32> shared = table_08D76990;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088FEA94_state> state = static_cast<u32>(operator_new(game, 0x64u));
        state->f30 = 0xFFFFFFFFu;
        for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, state + offset, 0u);
        state->f34 = 0u;
        state->f38 = 0u;
        state->f3C = 0u;
        state->f40 = 0u;
        gt_libc_memset(game, address_of(state->f44), 0u, 0x20u);
        out->state = state;
        if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
            *shared = methods_08CC5370;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
        out->shared = shared;
        out->f9 = 1u;
        out->f8 = 0u;
        out->fA = 0u;
        out->fB = 0u;
        out->fC = 0u;
    }
    LightMutex_create(game, address_of(out->mutex));
}

// The first index below the count of 0x08900DE8(a0, 0) whose value from 0x08900E14 is above the threshold f12, or the
// count when none is.
GT_FUNCTION(0x08900E70u, find_first_row_above, Word, (Game &game, Ptr<Object_08900DE8> self, float threshold)) {
    GT_FRAME(0x20u);
    const s32 count = signed_of(get_second_pair_row_word(game, self, 0u));
    s32 index = 0;
    for (; index < count; ++index) {
        if (threshold < get_second_pair_row_value(game, self, static_cast<u32>(index), 0u)) break;
    }
    return static_cast<u32>(index);
}

// Recursive segment test through a split tree of boxes: a0 tree, a1 context, a2 box, a3 / t0 segment ends, t1 node
// index, t2 depth left (leaves below 0, tested by 0x0890171C), t3 lane. Returns 1 as soon as a child reports a hit.
GT_FUNCTION(0x08901DB8u, intersect_segment_with_tree_2, Word,
            (Game &game, Ptr<Object_08900DE8> tree, Ptr<Object_088D2D10_1> context, Ptr<float> box, Ptr<float> start, Ptr<float> finish, u32 index, s32 level, u32 lane)) {
    constexpr u32 self_address = 0x08901DB8u;
    Frame frame(game, 0x70u);
    if (level < 0) {
        return intersect_segment_with_cell(game, tree, context, pointer_cast<Vector3>(start), pointer_cast<Vector3>(finish), lane);
    }
    const u32 split_byte = u8_at(game, tree->far_nodes + index);
    const u32 axis = split_byte >> 6;
    const float weight = (static_cast<float>(split_byte & 0x3Fu) + 0.5f) * 0.015625f;
    const float low_value = box[axis];
    const float high_value = box[axis + 3u];
    const float start_value = start[axis];
    const float finish_value = finish[axis];
    const float cut = psp_mul(low_value, 1.0f - weight) + psp_mul(weight, high_value);
    const float to_start = start_value - cut;
    const float to_finish = finish_value - cut;

    const u32 child = frame.at(0xCu);
    const Ptr<Object_08901DB8_child_low> child_low = child + axis * 4u;
    const Ptr<float> child_high = address_of(child_low->fC);
    const u32 near_index = index + 1u;
    const u32 far_index = index + (1u << (static_cast<u32>(level) & 31u));
    const u32 child_level = static_cast<u32>(level - 1);
    const u32 child_lane = lane * 2u;
    const auto descend = [&](Ptr<float> from, Ptr<float> to, u32 child_index, u32 next_lane) {
        return call_address(game, self_address, {tree, context, child, from, to, child_index, child_level, next_lane}).v0 != 0u;
    };

    bool hit;
    if (psp_mul(to_start, to_finish) < 0.0f) {
        // The segment crosses the cut: each half is tried in its own half of the box.
        const u32 middle = frame.at(0u);
        const float inverse = 1.0f / (finish_value - start_value);
        const float along = psp_mul(inverse, cut - start_value);
        const float rest = psp_mul(to_finish, inverse);
        const float finish_x = *finish;
        const float finish_y = finish[1u];
        const float finish_z = finish[2u];
        const float start_z = start[2u];
        const float start_x = *start;
        const float start_y = start[1u];
        copy_box_329(game, child, box);
        put_float(game, middle + 8u, psp_mul(rest, start_z) + psp_mul(along, finish_z));
        put_float(game, middle, psp_mul(rest, start_x) + psp_mul(along, finish_x));
        put_float(game, middle + 4u, psp_mul(rest, start_y) + psp_mul(along, finish_y));
        put_float(game, middle + axis * 4u, cut);
        if (to_start < 0.0f) {
            *child_high = cut;
            hit = descend(start, middle, near_index, child_lane);
            if (!hit) {
                *child_high = box[axis + 3u];
                child_low->f0 = cut;
                hit = descend(middle, finish, far_index, child_lane + 1u);
            }
        } else {
            child_low->f0 = cut;
            hit = descend(start, middle, far_index, child_lane + 1u);
            if (!hit) {
                const float restored = box[axis];
                *child_high = cut;
                child_low->f0 = restored;
                hit = descend(middle, finish, near_index, child_lane);
            }
        }
    } else {
        // Both ends on one side: only that half.
        copy_box_329(game, child, box);
        if (to_start < 0.0f) {
            *child_high = cut;
            hit = descend(start, finish, near_index, child_lane);
        } else {
            child_low->f0 = cut;
            hit = descend(start, finish, far_index, child_lane + 1u);
        }
    }
    return hit ? 1u : 0u;
}

} // namespace gt::game
