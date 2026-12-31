// Structured rewrites of functions from 08B04000 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088E.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B04000 {

using namespace gt::game::structured;

namespace {

// Writes the geometry of one 0x70-byte record: the point at +0, then three 8-byte members at +0xC, +0x18 and +0x24
// built from the point and the two side vectors. `pair` and `spare` are scratch words in the caller's frame.
static void write_record_geometry_625(Runtime &rt, AllegrexContext &ctx, u32 record, u32 point, u32 near_side,
                                      u32 far_side, u32 pair, u32 spare) {
    const u32 x = word(rt, point);
    const u32 y = word(rt, point + 4u);
    const u32 z = word(rt, point + 8u);
    put(rt, record, x);
    put(rt, record + 8u, z);
    put(rt, record + 4u, y);
    const auto near_pair = call_full(rt, ctx, 0x08BAE264u, {near_side, point});
    call(rt, ctx, 0x08BAE2B0u, {record + 0xCu, near_pair.v0, near_pair.v1});
    const u32 joined = call(rt, ctx, 0x08C46D64u, {point});
    call(rt, ctx, 0x08BAE364u, {record + 0x18u, joined});
    const auto far_pair = call_full(rt, ctx, 0x08BAE264u, {far_side, point});
    put(rt, pair + 4u, far_pair.v1);
    put(rt, pair, far_pair.v0);
    const u32 box = call(rt, ctx, 0x08C4ACC8u, {pair});
    call(rt, ctx, 0x08BAE2B0u, {spare, word(rt, box), word(rt, box + 4u)});
    call(rt, ctx, 0x08BAE364u, {record + 0x24u, spare});
}

// Ends a record: the float at +0x64 from 0x08B061D8, the word at +0x6C (0xFFF and two 10-bit fields), then 0x08B06978.
static void finish_record_625(Runtime &rt, AllegrexContext &ctx, u32 record, u32 first_other, u32 second_other,
                              u32 value, u32 field_low, u32 field_high, float scale, float bound, float offset) {
    const float amount =
        call_float(rt, ctx, 0x08B061D8u, {record, first_other, second_other}, {scale, bound, offset});
    put_float(rt, record + 0x64u, amount);
    u32 packed = with_bit_field(word(rt, record + 0x6Cu), 0xFFFu, 0u, 12u);
    packed = with_bit_field(packed, field_low, 12u, 10u);
    packed = with_bit_field(packed, field_high, 22u, 10u);
    put(rt, record + 0x6Cu, packed);
    call(rt, ctx, 0x08B06978u, {record, first_other, second_other, value});
}

} // namespace

} // namespace st_08B04000
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B04000;

// Updates the object's chain of 240-byte elements, then for each index in [+0x2C, +0x30) tries to merge the element
// with the later ones. v0 is the final cursor, or 0 when 0x08B023C4 or 0x08B02FD4 gives nothing.
GT_FUNCTION(0x08B04000u, update_element_collisions, Void, (Game &game, Ptr<Object_08AFD994_1> self)) {
    GT_FRAME(0x60u);
    const s32 first_index = s16_at(game, self + 0x1Cu);
    const Ptr<Object_08B025D4_links> holder = word(game, self + 0x24u);
    Ptr<Object_08B00DF0> element = 0u;
    if (first_index >= 0) element = holder->elements + static_cast<u32>(first_index * 240);
    while (element != 0u) {
        if ((element->flags & 0x80u) == 0u) {
            clear_chain_low_bits(game, element, self);
            const u32 flags = element->flags;
            bool keep_bit = false;
            if ((flags & 0x4u) != 0u && (flags & 0x4000u) != 0u) {
                const s32 entry_index = element->entry_index;
                const Ptr<Object_08B025D4_slot> entry = self->node_array.f1C + static_cast<u32>(entry_index * 6);
                keep_bit = bit_field(entry->flags, 14u, 1u) != 0u;
            }
            if (!keep_bit) element->flags = with_bit_field(flags, 0u, 14u, 1u);
        }
        const s32 next_index = element->next_index;
        if (next_index < 0) break;
        element = holder->elements + static_cast<u32>(next_index * 240);
    }
    remove_unmarked_records(game, self);
    sort_indices_with_comparator(game, self, word(game, self + 0xC0u));
    notify_array_objects(game, self);
    const Ptr<Object_08C46E38_1> end = self->record_array.max_count;
    Ptr<Object_08C49038> cursor = self->record_array.f2C;
    while (cursor != end) {
        const s32 first_read = cursor->front_key[0u];
        const Ptr<Object_08AFD524> current = self->record_array.begin + static_cast<u32>(first_read * 240);
        Ptr<Object_08B04000_found> found = acquire_item_slot(game, self, current);
        if (found == 0u) return;
        u32 flags = current->flags;
        if ((flags & 0x4u) == 0u && (flags & 0x10u) == 0u) {
            const u32 first_answer =
                collide_with_plane(game, current, self, static_cast<u32>(cursor->front_key[0u]));
            const s32 index = cursor->front_key[0u];
            const u32 second_answer = collide_with_listed_objects(game, current, self, static_cast<u32>(index), u8_at(game, self + 0xC4u));
            flags = current->flags;
            current->rank = (first_answer | second_answer) != 0u ? 0u : 0x7FFFu;
        }
        u32 slot = word(game, self + 0xC0u);
        const Ptr<Object_08C49038> next_cursor = cursor + 2u;
        const float probe = current->fA4[slot];
        for (u32 inner = next_cursor; inner != end; inner += 2u) {
            const s32 candidate_index = s16_at(game, inner);
            const Ptr<Object_08AFD524> elements = pointer_cast<Object_08AFD524>(self->record_array.begin);
            // The first candidate uses the slot read above; later ones read it again.
            if (inner != next_cursor) slot = word(game, self + 0xC0u);
            const Ptr<Object_08AFD524> candidate = elements + static_cast<u32>(candidate_index * 240);
            if (probe < candidate->f98[slot]) break;
            if ((flags & 0x20u) != 0u && current->fE0 == candidate->fE0) continue;
            if ((flags & 0x4u) != 0u && (candidate->flags & 0x4u) != 0u) continue;
            if (is_touching_body(game, current, candidate) == 0u) {
                flags = current->flags;
                continue;
            }
            const s32 index = cursor->front_key[0u];
            const s32 inner_index = s16_at(game, inner);
            if (find_contacts_between_objects(game, self, current, static_cast<u32>(index), candidate, static_cast<u32>(inner_index)) == 0u) {
                flags = current->flags;
                continue;
            }
            // Both elements drop bit 2 and hand each other their halfword at +0xE6.
            const u32 current_flags = current->flags;
            const s32 candidate_value = candidate->rank;
            current->flags = with_bit_field(current_flags, 0u, 2u, 1u);
            candidate->flags = with_bit_field(candidate->flags, 0u, 2u, 1u);
            lower_limit_to_next_index(game, current, static_cast<u32>(candidate_value));
            lower_limit_to_next_index(game, candidate, static_cast<u32>(current->rank));
            found = add_item_to_chain(game, self, pointer_cast<Object_08B02F64_4>(found), current, candidate);
            if (found == 0u) return;
            const u32 current_object = current->fDC;
            if (current_object != 0u) {
                call_virtual(game, current_object, 8u, {current_object, static_cast<u32>(s16_at(game, inner))});
            }
            const u32 candidate_object = candidate->fDC;
            if (candidate_object != 0u) {
                call_virtual(game, candidate_object, 8u, {candidate_object, static_cast<u32>(cursor->front_key[0u])});
            }
            flags = current->flags;
        }
        if ((flags & 0x4u) == 0u) found->flags = with_bit_field(found->flags, 0u, 14u, 1u);
        prune_element_chain(game, current, self);
        current->assigned_index = 0xFFFFu;
        cursor = next_cursor;
        current->accumulated_impulse = 0.0f;
    }
}

// Walks a chain of 84-byte nodes of the object (a0) from the index at record(a3)+4 and reports each node of kind < 3
// to the listener (t0) through its virtual +8, with the word a1 and the 240-byte element number a2.
GT_FUNCTION(0x08B047D0u, report_chain_nodes, Word, (Game &game, Ptr<Object_08B03CE4> object, Ptr<Object_08B047D0_1> value, u32 slot, Ptr<Object_08B047D0_3> record, u32 listener)) {
    GT_FRAME(0x60u);
    const s32 first = record->first_index;
    if (first < 0) {
        return static_cast<u32>(first);
    }
    Ptr<Object_08B046C0_result> node = object->results + static_cast<u32>(first * 84);
    const u32 element = object->element_base + slot * 240u;
    Ptr<Object_08B046C0_result> result = static_cast<u32>(first * 84);
    while (node != 0u) {
        if (node->f50 < 3u) {
            call_virtual(game, listener, 8u, {listener, value, element, node + 0xCu, node + 0x18u, node}, {node->f34, node->f24, node->f2C});
        }
        const s32 next = node->next;
        result = static_cast<u32>(next * 12);
        if (next < 0) break;
        const Ptr<Object_08B046C0_result> nodes = object->results;
        result = nodes;
        node = nodes + static_cast<u32>(next * 84);
    }
    return result;
}

// The sum of four 0x08BBBEC4 results (the vectors of a0 against those of a1 and a2) minus f14, clamped to
// [-f13, f13], times f12.
GT_FUNCTION(0x08B061D8u, sum_products_minus_offset, Float, (Game &game, Ptr<Object_08B057F0_1> record, Ptr<Object_08AFD524> other, Ptr<Object_08AFD524> partner, float scale, float bound, float offset)) {
    GT_FRAME(0x30u);
    const float first = func_08BBBEC4(game, address_of(record->first_vector), address_of(other->velocity));
    const float second = func_08BBBEC4(game, address_of(record->second_vector), address_of(other->f50));
    const float third = func_08BBBEC4(game, address_of(record->vector_array[0u]), address_of(partner->velocity));
    const float fourth = func_08BBBEC4(game, address_of(record->vector_array[1u]), address_of(partner->f50));
    float clamped = -bound;
    if (!(offset < clamped)) clamped = offset;
    if (!(clamped < bound)) clamped = bound;
    return ((first + second) + (third + fourth)) - psp_mul(clamped, scale);
}

// Calls the object's virtual +0xD4, clears its 16 pairs of words from +0x2C, then tail-calls its virtual +0xD8.
GT_FUNCTION(0x08B08450u, clear_all_handlers, Void, (Game &game, Ptr<Object_08B08450> object)) {
    {
        GT_FRAME(0x10u);
        call_virtual(game, object, 0xD4u, {object});
        for (u32 i = 0u; i < 16u; ++i) {
            object->f20.fC[i].f0 = 0u;
            object->f20.fC[i].f4 = 0u;
        }
    }
    const Ptr<Object_088EAB7C_vtable> methods = object->method_table;
    call_address(game, methods->clear_handler, {object});
}

// For the object that the word at self points to (nothing when null): 0x08B09290 on its +0x10 part, then tail-calls
// 0x08B64654 on the object.
GT_FUNCTION(0x08B088ACu, delete_held_object, Void, (Game &game, Ptr<Object_08B088AC> self)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = self->held_object;
        if (object == 0u) return;
        func_08B09290(game);
    }
    operator_delete(game, object);
}

} // namespace gt::game

