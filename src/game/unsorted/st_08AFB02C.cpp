// Structured rewrites of functions from 08AFB02C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor: sets the vtable at self to 0x08CD76F8, runs 0x08AFAC58(self), then sets the vtable to 0x08CBF428.
GT_FUNCTION(0x08AFB02Cu, construct_base_with_reset_size, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD76F8;
    reset_size(game, pointer_cast<Object_08AFAC58>(self));
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

// Same constructor body as 0x08AFB02C for the object self.
GT_FUNCTION(0x08AFB2A8u, Class_08CD76F8_destroy, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    *self = methods_08CD76F8;
    reset_size(game, pointer_cast<Object_08AFAC58>(self));
    *self = methods_08CBF428;
    return methods_08CBF428;
}

// For each bit pair (outer index done, inner index counter) clears a bit of the byte buffer and asks 0x08AFC230;
// when that returns zero the bit is set again. count is the number of pairs, table is passed through.
GT_FUNCTION(0x08AFC360u, mark_pairs_outside_tetrahedra, Void, (Game &game, u32 buffer, u32 count, Ptr<Vector3> table)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = buffer;
    if (static_cast<s32>(count) <= 0) return;
    u32 bit = 0u;
    u32 done = 0u;
    do {
        const u32 next = done + 1u;
        if (static_cast<s32>(next) < static_cast<s32>(count)) {
            u32 counter = next;
            do {
                const u32 base = local_0;
                const Ptr<u8> byte_addr = base + (bit >> 3);
                const u32 mask = static_cast<u32>(static_cast<s32>(static_cast<s8>(1u << (bit & 7u))));
                const u32 current = *byte_addr;
                *byte_addr = ~mask & current;
                const u32 kept = is_inside_any_tetrahedron(game, count, table, done, counter);
                ++counter;
                ++bit;
                if (kept == 0u) {
                    *byte_addr = mask | *byte_addr;
                }
            } while (counter != count);
        }
        done = next;
    } while (done != count);
      // the failed `next < count` test of the last round
}

// Scales the ints of the object at [a0] (+0x18 by f13, +0x14 by f12), stores the truncated values at +8 and +4,
// and tail-calls the object's virtual +0x34 with (object, 0, 0, y, x). Does nothing when the object is null.
GT_FUNCTION(0x08AFCF50u, apply_scaled_size, Word, (Game &game, Ptr<Object_08AFCE94> self, float scale_x, float scale_y)) {
    const Ptr<Object_08AFCE94_1> object = self->source;
      // also what the virtual method finds in v0
    if (object == 0u) return self;
    const float scaled_x = static_cast<float>(static_cast<s32>(bits_of(self->height))) * scale_y;
    const float scaled_y = static_cast<float>(static_cast<s32>(bits_of(self->width))) * scale_x;
    const Ptr<Object_08AFCED4_table> table = object->table;
    const s32 x = gt::trunc_word(scaled_x);
    const s32 y = gt::trunc_word(scaled_y);
    object->x = static_cast<u32>(x);
    object->y = static_cast<u32>(y);
    return call_address(game, table->callback, {object, 0u, 0u, static_cast<u32>(y), static_cast<u32>(x)}).v0;
}

// (object): walks the chain of 6-byte records starting at the signed halfword index object+0x98 into the table at *(object+0xA0)
// (negative: none), keeping a 16-byte walk state at frame+0x10. A record whose halfword +2 has bit 14 set and is non-negative
// follows its signed halfword +4 index; any other record runs 0x08C47DFC(frame+0x20, object+0x98, state), copies that state
// back, stores the signed halfword object+0x88 into the record's +4 and appends the record index to the ring at object+0x88.
// v0 ends as the asm's last step left it (count, followed word, halfword or object+0xA0).
GT_FUNCTION(0x08B020ECu, remove_unmarked_records, Void, (Game &game, Ptr<Object_08AFD994_1> object)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const Ptr<Object_08C47DFC_1> records = object + 0x98u;
    const Ptr<Object_08C46CB0_1> ring = object + 0x88u;
    const s32 index = records->index;
    Ptr<Object_08B020EC_base> record = 0u;
    if (index >= 0) record = word(game, object->node_array.f40) + static_cast<u32>(index) * 6u;
    const Ptr<Object_08B020EC_table_pointer> table_pointer = records->table_pointer;
    const u32 garbage = local_0;
    put(game, frame.at(0x14u), table_pointer);
    put(game, frame.at(0x10u), garbage);
    put(game, frame.at(0x18u), record);
    local_C = 0u;
    local_8 = record;
    local_4 = table_pointer;
    put(game, frame.at(0x1Cu), 0u);
    while (record != 0u) {
        const u32 flags = record->flags;
        if ((flags & 0x4000u) != 0u && s16(record->flags) >= 0) {
            put(game, frame.at(0x1Cu), record);
            const u32 next = record->next_index;
            if (static_cast<s32>(next) >= 0) {
                const Ptr<Object_08B020EC_base_pointer> base_pointer = word(game, frame.at(0x14u));
                const Ptr<Object_08B020EC_base> base = base_pointer->f0;
                record = base + next * 6u;
            } else {
                record = 0u;
            }
            put(game, frame.at(0x18u), record);
            continue;
        }
        erase_small_list_node(game, frame.at(0x20u), records, frame.at(0x10u));
        put(game, frame.at(0x10u), word(game, frame.at(0x20u)));
        put(game, frame.at(0x14u), word(game, frame.at(0x24u)));
        put(game, frame.at(0x18u), word(game, frame.at(0x28u)));
        put(game, frame.at(0x1Cu), word(game, frame.at(0x2Cu)));
        record->next_index = u16(ring->next);
        const u32 table = word(game, object->node_array.max_count);
        const u32 ring_value = ring->next;
        const s32 ring_index = static_cast<s16>(static_cast<u32>(signed_of(record - table) >> 1) * 0xAAAAAAABu);
        if (ring_value == 0xFFFFFFFFu) ring->index = static_cast<u32>(ring_index);
        const u32 count = ring->count;
        ring->next = static_cast<u32>(ring_index);
        ring->count = count + 1u;
        record = word(game, frame.at(0x18u));
    }
}

// (object, first, origin, second, out1, out2): builds the point at frame+8 from 0x08BAC270(object, origin) and 0x08BAC428, takes the
// dot products of first and second (0x08BBBEC4) and writes to out1/out2 the closest parameter pair on the segment.
GT_FUNCTION(0x08B03448u, compute_closest_segment_parameters, Void, (Game &game, u32 object, Ptr<Object_08B03448_1> first, u32 origin, Ptr<Object_08B03448_3> second, Ptr<float> out1, Ptr<float> out2)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 point = frame.at(8u);
    const u64 pair = func_08BAC270(game, object, origin);
    put(game, frame.at(0x20u), static_cast<u32>(pair));
    put(game, frame.at(0x24u), static_cast<u32>(pair >> 32));
    local_0 = static_cast<u32>(pair);
    local_4 = static_cast<u32>(pair >> 32);
    subtract_vectors(game, point, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    const float first_len = func_08BBBEC4(game, address_of(first->first_vector), address_of(first->first_vector));
    const float second_len = func_08BBBEC4(game, address_of(second->second_vector), address_of(second->second_vector));
    const float first_point = func_08BBBEC4(game, address_of(first->first_vector), point);
    const float second_point = func_08BBBEC4(game, address_of(second->second_vector), point);
    auto clamp01 = [](float value) { return value < 0.0f ? 0.0f : (value < 1.0f ? value : 1.0f); };
    if (first_len == 0.0f) {
        *out1 = 0.0f;
        if (second_len == 0.0f) {
            *out2 = 0.0f;
            return;
        }
        *out2 = clamp01(second_point / second_len);
        return;
    }
    if (second_len == 0.0f) {
        *out1 = clamp01(-first_point / first_len);
        *out2 = 0.0f;
        return;
    }
    const float cross = func_08BBBEC4(game, address_of(first->first_vector), address_of(second->second_vector));
    const float denominator = first_len * second_len - cross * cross;
    if (denominator == 0.0f) {
        *out1 = 0.0f;
    } else {
        *out1 = clamp01((second_point * cross - second_len * first_point) / denominator);
    }
    const float t = (second_point + psp_mul(cross, *out1)) / second_len;
    *out2 = t;
    if (t < 0.0f) {
        const float u = -first_point / first_len;
        *out2 = 0.0f;
        *out1 = clamp01(u);
    } else if (1.0f < t) {
        const float u = (cross - first_point) / first_len;
        *out2 = 1.0f;
        if (u < 0.0f) *out1 = 0.0f;
        else if (u < 1.0f) *out1 = u;
        else *out1 = 1.0f;
    }
}

} // namespace gt::game
