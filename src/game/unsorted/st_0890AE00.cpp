// Structured rewrites of functions from 0890AE00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Checks a stored checksum: 1 when the byte-swapped word at a0 equals the crc32 of the buffer_length (t0) bytes at a3, else 0.
GT_FUNCTION(0x0890AE00u, is_two_buffer_crc_valid, Word, (Game &game, Ptr<Object_0890AE00> checksum, Ptr<u8> buffer, u32 buffer_length, Ptr<u8> data, u32 length)) {
    GT_FRAME(0x10u);
    const u32 stored = checksum->stored_checksum;
    const u32 seed = gt_game_crc32(game, 0u, buffer, buffer_length);
    const u32 crc = gt_game_crc32(game, seed, data, length);
    return __builtin_bswap32(stored) == crc ? 1u : 0u;
}

// When a0 is 1 and a1 is 0xFFFF, constructs (0x08BDABCC) and then registers (0x08BDA64C) the static object at 0x08CDD7E8.
GT_FUNCTION(0x0890B19Cu, sort_static_string_table, Void, (Game &game, u32 mode, u32 priority)) {
    if (mode != 1u) {
        return;
    }
    if (priority != 0xFFFFu) {
        return;
    }
    const Ptr<Object_08BDA574> block = &g_flag_bit_index_table;
    const Ptr<Object_08BDA4F0> member = address_of(block->pairs);
    {
        GT_FRAME(0x10u);
        introsort_by_string(game, pointer_cast<Object_08BDABCC>(block), member, 0u);
    }
    insertion_sort_pairs(game, block, member, block);
}

// Destructor-like cleanup of the object in a0: drops the shared block at +0x100, then releases the six (value, owner)
// pairs from +0x28 down to +0, calling the owner's virtual +0 with the value and clearing both words.
GT_FUNCTION(0x0890B62Cu, release_all_references, Void, (Game &game, Ptr<Object_0890B3D0> self)) {
    GT_FRAME(0x10u);
    func_0890B3D0(game, self);
    release_block(game, self->f100);
    for (u32 offset = 0x28u; offset != 0u; offset -= 8u) {
        const Ptr<Object_0890B62C_pair> pair = self + offset;
        const u32 owner = pair->owner;
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, pair->f0});
            pair->owner = 0u;
            pair->f0 = 0u;
        }
    }
    const u32 owner = self->f4;
    if (owner != 0u) {
        call_virtual(game, owner, 0u, {owner, self->f0});
        self->f0 = 0u;
        self->f4 = 0u;
    }
}

// When the words at +0xB8 / +0xBC of the object in a1 are not both zero, stores at a0+8 what 0x08ABC388 answers for the
// key {object+0xC8, object+0xB8} in the table 0x08CA1784.
GT_FUNCTION(0x0890EF6Cu, query_handler_for_object, Word, (Game &game, Ptr<Object_0890EF6C> out, Ptr<Object_0890EF6C_1> object)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    const u32 field_B8 = object->fB8;
    const u32 either = field_B8 | object->fBC;
    if (either == 0u) {
        return 0u;
    }
    const u32 field_C8 = object->fC8;
    put(game, frame.at(4u), field_B8);
    put(game, frame.at(0u), field_C8);
    out->f8 = (result = query_handler_by_name(game, text_08CA1784, frame.at(0u)));
    return result;
}

// Updates the state in a0 from the source object in a2 and pushes it to the target in a1: on a new source value (or a
// negative byte +0x28) resets the parameters at +8..+0x14, then hands the source's three vectors and +8 to the target.
GT_FUNCTION(0x0890FAD0u, update_target_from_source, Void, (Game &game, Ptr<Object_0890F90C> object, Ptr<Object_0890F664_1> target, u32 source, float scale)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Vector4, local_C, 0xCu);
    const u32 value = call_virtual(game, source, 0x24u, {source}, {scale}).v0;
    const s32 state = object->state;
    const u32 previous = object->previous;
    object->previous = value;
    if (state < 0 || value != previous) {
        object->state = 0u;
        object->f29 = 0xFFu;
        const u32 kind = call_virtual(game, source, 0x60u, {source}).v0;
        if (kind != 4u) {
            object->target.w = 5.0f;
            object->target.x = float_of(0x3DCCCCCDu);
            object->target.z = 5.0f;
        }
        object->target.y = 1.0f;
        func_08AB8720(game, target);
    }
    call_virtual(game, source, 0x10u, {source, address_of(local_0)});
    set_second_vector3(game, target, 0u, &local_0);
    call_virtual(game, source, 0x14u, {source, address_of(local_C)});
    func_08AB8930(game, target, 0u, &local_C);
    call_virtual(game, source, 0x18u, {source, address_of(local_0)});
    set_first_vector3(game, target, 0u, &local_0);
    func_08AB897C(game, target, 0u, 0u, object->target.x);
}

// Fetches the current node of the source in a3 (its first child if it has children), updates the state a0 / target a1
// from it (0x0890FAD0, f12 passed on), then sets the target's mode and two factors according to the node's kind.
GT_FUNCTION(0x0890FC28u, update_target_by_node_kind, Void, (Game &game, Ptr<Object_0890F90C> state, Ptr<Object_0890F664_1> target, Ptr<Object_08867D0C_1>, Ptr<Object_08867DE8_2> source, float scale)) {
    float factor = 2.0f;
    float last = 10.0f;
    {
        GT_FRAME(0x20u);
        u32 node = call_virtual(game, source, 0xCu, {source, 0u, 0u}).v0;
        if (node != 0u) {
            if (signed_of(call_virtual(game, node, 8u, {node}).v0) > 0) {
                node = call_virtual(game, node, 0xCu, {node, 0u}).v0;
            } else {
                node = 0u;
            }
        }
        update_target_from_source(game, state, target, node, scale);
        call_virtual(game, node, 0x60u, {node});
        func_08AB8774(game);
        const u32 info = call_virtual(game, node, 0x74u, {node}).v0;
        if (call_virtual(game, info, 0x18u, {info}).v0 == 0u) {
            if (call_virtual(game, info, 0x1Cu, {info}).v0 != 0u) {
                factor = 1.5f;
            } else if (call_virtual(game, info, 0x20u, {info}).v0 != 0u) {
                factor = 1.5f;
            } else {
                factor = 1.0f;
                last = 30.0f;
            }
        }
        func_08AB8970(game, target, factor);
    }
    func_08AB8768(game, target, last);
}

// Pushes the 3-float sample slot of the history at a1 (count byte +0x1AC, capped at 0x80; 12-byte entries at +0x1B0) and
// writes to the vector a0 the average: sums the entries from the top down while shifting them up one. Returns a0.
GT_FUNCTION(0x08911594u, average_sample_history, Void, (Game &game, Ptr<Object_08911594> sum, Ptr<Object_08911594_1> history)) {
    GT_FRAME(0x20u);
    s32 top = static_cast<s32>(history->sample_count);
    s32 count = top + 1;
    u32 stored = static_cast<u32>(count) & 0xFFu;
    if (count >= 0x81) {
        count = 0x80;
        stored = 0x80u;
        top = 0x7F;
    }
    history->sample_count = stored;
    sum->x = 0.0f;
    sum->y = 0u;
    sum->z = 0u;
    for (s32 index = top; index >= 0; --index) {
        add_vector3(game, address_of(sum->x), address_of(sum->x), address_of(history->sample_vector[index].f0));
        if (index < 0x7F) {
            const u32 x = bits(history->sample_vector[index].f0);
            const u32 y = history->sample_vector[index].f4;
            const u32 z = history->sample_vector[index].f8;
            history->sample_history[index].f0 = x;
            history->sample_history[index].f4 = y;
            history->sample_history[index].f8 = z;
        }
    }
    scale_vector3(game, address_of(sum->x), 1.0f / static_cast<float>(count));
}

// Calls 0x08911D88(self, a1, a2), then tail-calls virtual +8 of the object *a1 with (object, 0, a2) when there is one.
GT_FUNCTION(0x08911F48u, fill_pointer_and_call_slot_two, Void, (Game &game, Ptr<Object_08911D88> self, Ptr<Object_08911D88_1> holder, u32 extra)) {
    {
        GT_FRAME(0x10u);
        fill_empty_shared_pointer(game, self, holder);
    }
    const Ptr<Object_08911D88_answer> object = holder->answer;
    if (object == 0u) return;
    const u32 method = object->method_table->f8;
    call_address(game, method, {object, 0u, extra});
}

// Per-frame smoothing of the value of a0 under its lock (+0x38): reads the new target from the source (+4) into +0x10,
// moves +0x18 one step towards it when far enough, blends 8% of the remaining gap, then applies it (0x089167B4).
GT_FUNCTION(0x089167E8u, smooth_value_toward_target, Word, (Game &game, Ptr<Object_089164E8> object)) {
    const u32 lock = object + 0x38u;
    {
        GT_FRAME(0x30u);
        if (object->floor_node == 0u) {
            return 0u;
        }
        if (object->f8 == 0u) {
            return 0u;
        }
        gt_libc_page_heap_heap_lock(game, lock);
        const float current = object->current_value;
        const float target = wrap_by_selected_period(game, object->floor_node, current);
        const float previous = object->previous_value;
        const Ptr<Object_088C9544_1> source = object->floor_node;
        object->current_value = target;
        const float gap = std::fabs(target - previous);
        const float half_step = func_088D2C28(game, source) * 0.5f;
        if (half_step < gap) {
            const Ptr<Object_088C9544_1> again = object->floor_node;
            const float goal = object->current_value;
            const float limit = func_088D2C28(game, again) * 0.5f;
            const bool below = goal < limit;
            const Ptr<Object_088C9544_1> third = object->floor_node;
            const float base = object->previous_value;
            const float step = func_088D2C28(game, third);
            object->previous_value = below ? base - step : base + step;
        }
        const float value = object->previous_value;
        const u64 wide_value = float_to_double(game, value);
        const u32 value_low = static_cast<u32>(wide_value);
        const u32 value_high = static_cast<u32>(wide_value >> 32);
        const float difference = object->current_value - value;
        const u64 wide_difference = float_to_double(game, difference);
        // 0x3FB47AE147AE147B is the double 0.08
        const u64 scaled = multiply_doubles(game, static_cast<u32>(wide_difference), static_cast<u32>(wide_difference >> 32), 0x47AE147Bu, 0x3FB47AE1u);
        const u64 sum = double_add(game, value_low, value_high, static_cast<u32>(scaled), static_cast<u32>(scaled >> 32));
        const float result = double_to_float(game, static_cast<u32>(sum), static_cast<u32>(sum >> 32));
        object->previous_value = result;
        rebuild_oriented_quads(game, object);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Resets the object in a0: 0x0890B2F4 on its member at +4, then clears the byte +0x14 and the word +0x10.
GT_FUNCTION(0x08916A50u, reset_to_default_settings, Void, (Game &game, Ptr<Object_08916A50> object)) {
    GT_FRAME(0x10u);
    create_default_settings_2(game, address_of(object->settings));
    object->f14 = 0u;
    object->f10 = 0u;
}

// Forwards to 0x089280D8 with element a1 of the pointer array at a0+8 and the argument source.
GT_FUNCTION(0x08917E30u, func_08917E30, Void, (Game &game, Ptr<Object_08917E30> table, u32 index, Ptr<Object_08917E30_2> source)) {
    const Ptr<Object_0891FC34_3> element = table->f8[index];
    set_scale(game, element, source);
}

// Forwards to 0x089272FC with element a1 of the pointer array at a0+8 and the argument value.
GT_FUNCTION(0x08917E5Cu, func_08917E5C, Void, (Game &game, Ptr<Object_08917E5C> table, u32 index, u32 value)) {
    const Ptr<Object_089272FC> element = table->elements[index];
    func_089272FC(game, element, value);
}

} // namespace gt::game
