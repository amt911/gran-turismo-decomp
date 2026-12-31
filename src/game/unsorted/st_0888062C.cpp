// Structured rewrites of functions from 0888062C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888062C {

using namespace gt::game::structured;

} // namespace st_0888062C
} // namespace gt::game

namespace gt::game {

using namespace structured;

// When the holder at self+0x4C accepts (virtual +0x20), submits the 0x30-byte `source` through 0x0889A968; with `flag` set,
// submits a second, partly zeroed copy of it too. a0 = self, a1 = source, a2 = flag byte.
GT_FUNCTION(0x08881E10u, submit_source_with_optional_copy, Void, (Game &game, Ptr<Object_088819D0> self, Ptr<Object_08881E10_1> source, u32 flag)) {
    GT_FRAME(0x50u);
    const Ptr<Object_08881E10_holder> holder = self->holder;
    if (holder == 0u) return;
    const u32 accepted = call_virtual(game, holder, 0x20u, {holder}).v0;
    const u32 target = self + 0x54u;
    if (accepted == 0u) return;
    const Ptr<Object_08899E34> block = address_of(self->holder->block);
    const u32 first_mode = bit_field(self->state_flags, 1, 1);
    apply_source_texture_and_colour(game, block, source, target, first_mode, 1u, 0u, 1u);
    if ((flag & 0xFFu) == 0u) return;
    const u32 second_mode = bit_field(self->state_flags, 1, 1);
    const u32 field_10 = source->f10;
    const u32 field_00 = source->f0;
    const u32 field_24 = source->f24;
    const u32 field_18 = source->f18;
    const u32 field_08 = source->f8;
    const Ptr<Object_08885F78_1> field_0C = source->fC;
    const u32 byte_28 = source->f28;
    put(game, frame.at(0u), field_00);
    put(game, frame.at(4u), field_10);
    put(game, frame.at(8u), field_08);
    put(game, frame.at(0xCu), field_0C);
    put(game, frame.at(0x18u), field_18);
    put(game, frame.at(0x24u), field_24);
    put8(game, frame.at(0x28u), byte_28);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    apply_source_texture_and_colour(game, block, frame.at(0u), target, second_mode, 1u, 0u, 1u);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0888062C;

// Clears the busy bit (bit 1 of +0x38) of the object at self+0xC once 0x0886B120 and 0x0886BAEC answer 0; then, if the hook at
// its +0x30 is ready, asks `item` (virtual +0x24) and hands the result to the hook's virtual +0xC. a0 = self, a1 = item.
GT_FUNCTION(0x0888062Cu, forward_item_to_hook, Word, (Game &game, Ptr<Object_0888062C> self, u32 item)) {
    u32 returned = 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08886E88, local_0, 0u);
    const Ptr<Object_0888062C_object> object = self->fC;
    const u32 flags = object->flags;
    const Ptr<Object_0886AF24> target = self->target;
    if (bit_field(flags, 1, 1) != 0u) {
        if ((returned = func_0886B120(game, pointer_cast<Object_0886B120>(target))) != 0u) return returned;
        if ((returned = func_0886BAEC(game, pointer_cast<Object_0886B120>(target))) != 0u) return returned;
        object->flags = with_bit_field(object->flags, 0u, 1, 1);
    }
    const Ptr<Object_0888062C_object> table = self->fC;
    const u32 hook = table->hook;
    if (hook == 0u) return table;
    if ((returned = is_record_accepted(game, hook)) == 0u) return returned;
    const u32 result = call_virtual(game, item, 0x24u, {item}).v0;
    const Ptr<Object_08887054_1> found = func_0886B038(game, self->target, 0u);
    if (result == 0u || found == 0u) return found;
    Class_08CC1860_construct_2(game, &local_0, found);
    const Ptr<Object_0888062C_object> owner = self->fC;
    const u32 receiver = owner->hook;
    call_virtual(game, receiver, 0xCu, {receiver, result, owner + 0x20u, address_of(local_0)});
    local_0.method_table = methods_08CBF428;
    return methods_08CBF428;
}

// Adds to the position (three floats at a0) an offset of half the float at +0x1C0 of the 184-byte row `index` (negated when
// `flag` is set), turned into a vector by 0x08B4CA94 / 0x08B4BAF8. a0 = self, a1 = table, a2 = index, flag_word = flag byte.
GT_FUNCTION(0x0888233Cu, offset_position_by_rotated_half, Void, (Game &game, Ptr<Vector3> self, Ptr<Object_0888233C_1> table, u32 index, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B4BAB0_1, local_0, 0u);
    GT_LOCAL(Vector4, local_10, 0x10u);
    copy_vector3(game, self, address_of(table->shapes[index].f14));
    const float scale = flag != 0u ? -0.5f : 0.5f;
    const float half = scale * table->parts[index].f48;
    const float field_45C = table->shapes[index].f4;
    const float field_458 = table->shapes[index].f0;
    const float field_460 = table->shapes[index].f8;
    local_0.position.x = half;
    bits(local_0.position.y) = 0u;
    bits(local_0.position.z) = 0u;
    bits(local_0.position.w) = 0u;
    compose_three_angles_ttff(game, &local_10, field_458, field_460, field_45C);
    func_08B4BAF8(game, &local_10, &local_0);
    const float offset_x = local_0.position.x;
    const float x = self->x;
    const float offset_y = local_0.position.y;
    const float y = self->y;
    const float z = self->z;
    const float offset_z = local_0.position.z;
    self->x = x + offset_x;
    self->z = z + offset_z;
    self->y = y + offset_y;
}

// Drops the shared pointer at +0x4C/+0x50 and, when the handle at +0x16F0 is not negative, returns it to the object
// 0x0886B080(context) gives (virtual +0x24) and sets it to -1. a0 = self, a1 = context.
GT_FUNCTION(0x08882854u, release_block_and_handle, Void, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_0886AF24> context)) {
    GT_FRAME(0x10u);
    const u32 block = self->f48.f8[0u];
    self->f48.f4 = 0u;
    self->f48.f8[0u] = 0u;
    release_block(game, block);
    const s32 handle = signed_of(self->handle);
    if (handle < 0) return;
    const u32 owner = func_0886B080(game, context);
    call_virtual(game, owner, 0x24u, {owner, self->handle});
    self->handle = 0xFFFFFFFFu;
}

// Clears (`set` byte 0) or sets bit `index` of the bitmap at self+0x198; setting is ignored outside [0, 0x400).
// a0 = self, a1 = index, set_word = set.
GT_FUNCTION(0x08884DF4u, set_flag_bit_2, Void, (Game &game, Ptr<Object_088737EC> self, s32 index, u32 set_word)) {
    const u32 set = set_word & 0xFFu;
    const u32 mask = 1u << (static_cast<u32>(index) & 31u);
    const Ptr<Object_08884DA0_base> bitmap = self + 0x198u;
    const Ptr<Object_08884DF4_address> address = address_of(bitmap->flag_bitmaps[index >> 5]);
    if (set == 0u) {
        const u32 cleared = address->flags & ~mask;
        address->flags = cleared;
        return;
    }
    if (index < 0 || index >= 0x400) return;
    const u32 updated = address->flags | mask;
    address->flags = updated;
}

// Stores `source` at self+0x40; when it is not null, creates the object at +0x44 from it, wires it up, refreshes self and
// tail-calls 0x08884EF8. a0 = self, a1 = source.
GT_FUNCTION(0x088853F0u, set_source_object_3, Void, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_088853F0_1> source)) {
    {
        GT_FRAME(0x10u);
        put(game, self + 0x18Cu, 0u);
        self->container.f8[0u] = source;
        if (source == 0u) return;
        const Ptr<Object_08AF7FF8_1> created = get_or_init_descriptor(game, source, 0x08884EE8u);
        bits(self->container.fC) = created;
        initialize_playback_state(game, created->header, created, &g_source_object_playback_state, 2u);
        const Ptr<Object_08AF7FF8_1> object = bits(self->container.fC);
        object->bytecode = self + 0x50u;
        const s32 field_78 = signed_of(word(game, self + 0x78u) << 20) >> 20;  // signed 12 bits
        set_frame_if_changed(game, bits(self->container.fC), static_cast<u32>(field_78));
        put(game, self + 0x16Cu, 0u);
        fill_all_flags(game, self, 1u);
        find_archive_entry_by_name(game, self);
    }
    build_index_list(game, self);
}

// Writes to `out` the 3D point of the object: from 0x088854DC when the count at +0x7A is positive, else from the 48-byte entry
// the node at +0x48 selects (virtual +0x4C), filtered by it (virtual +0x58); zero if there is none. a0 = self, a1 = out.
GT_FUNCTION(0x08885790u, get_transformed_point, Void, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_08885790_1> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_088854DC_1, point, 0u);
    if (s16_at(game, self + 0x7Au) > 0) {
        copy_listed_entry_words(game, self, &point, 0u);
    } else {
        const Ptr<Object_08884B98_object> node = bits(self->f48.f0);
        u32 index = 0u;
        if (node != 0u) index = call_virtual(game, node, 0x4Cu, {node, 0u}).v0;
        const Ptr<Object_088853F0_1> owner = self->container.f8[0u];
        Ptr<Object_08AF8CAC> entry = 0u;
        if (owner != 0u) entry = owner->entries + index * 48u;
        if (entry == 0u) {
            out->f0 = 0u;
            out->f8 = 0u;
            out->f4 = 0u;
            return;
        }
        const Ptr<Object_08885790_position> position = address_of(entry->position);
        const u32 x = word(game, entry + 4u);
        const u32 z = position->position_z;
        const u32 y = position->position_y;
        const Ptr<Object_08884B98_object> filter = bits(self->f48.f0);
        point.x = x;
        point.y = y;
        point.z = z;
        point.w = bits_of(1.0f);
        if (filter != 0u) {
            const u32 transform = call_virtual(game, filter, 0x58u, {filter, 0u}).v0;
            transform_vector4_by_matrix(game, address_of(point), transform, address_of(point));
        }
    }
    transform_vector4_by_matrix(game, address_of(point), self, address_of(point));
    const u32 y = point.y;
    const u32 z = point.z;
    const u32 x = point.x;
    out->f4 = y;
    out->f0 = x;
    out->f8 = z;
}

// Advances the double-buffered state at self+0x68 when its back slot is ready: either drops the slot's shared pointer or swaps
// the buffers and installs the new front; then clears bit 16 of +0x24 and tail-calls 0x0886BAF8. a0 = self, a1 = its argument.
GT_FUNCTION(0x08885994u, swap_in_ready_back_buffer, Void, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_0886AF24> next_argument)) {
    {
        GT_FRAME(0x10u);
        Ptr<Object_08AF8590> state = self->second_node.f8[0u];
        const u32 active = u16_at(game, state + 0x26u) & 1u;
        if (active == 0u) return;
        const Ptr<Object_08885994_back> back = state->back_buffers[1u - u8_at(game, state + 0x25u)].f0;
        if (back == 0u) return;
        const u32 ready = back->is_ready & 1u;
        if (ready == 0u) return;
        const u32 drop_only = bit_field(back->is_ready, 1, 1);
        if (drop_only != 0u) {
            const u32 entry = state + (1u - u8_at(game, state + 0x25u)) * 8u + 0x10u;
            const u32 held = word(game, entry + 8u);
            put(game, entry + 4u, 0u);
            put(game, entry + 8u, 0u);
            release_block(game, held);
        } else {
            detach_and_release_archive(game, self);
            release_held_object_via_virtual(game, self);
            state = self->second_node.f8[0u];
            put8(game, state + 0x25u, 1u - u8_at(game, state + 0x25u));
            state = self->second_node.f8[0u];
            const Ptr<Object_08885994_front> front = state->back_buffers[u8_at(game, state + 0x25u)].f0;
            const Ptr<Object_088853F0_1> source = front != 0u ? Ptr<Object_088853F0_1>(front->source) : nullptr;
            set_source_object_3(game, self, source);
        }
        state = self->second_node.f8[0u];
        const u32 flags = with_bit_field(state->flags, 0u, 16, 1);
        state->flags = flags;
    }
    decrement_count_atomically(game, next_argument);
}

// Asks `query` (virtual +0x24) for an object and, when it and both fields +4 and +8 of self are set, tail-calls 0x0888619C with
// (self+0xC word, object, field_8, field_4). a0 = self, a1 = query.
GT_FUNCTION(0x0888654Cu, refresh_from_query_result, Void, (Game &game, Ptr<Object_0888654C> self, u32 query)) {
    Ptr<Object_088737EC> target = 0u;
    Ptr<Object_0888619C_1> result = 0u;
    u32 field_8 = 0u;
    Ptr<Object_0886A9C0> field_4 = 0u;
    {
        GT_FRAME(0x10u);
        field_8 = self->f8;
        field_4 = self->f4;
        result = call_virtual(game, query, 0x24u, {query}).v0;
        if (field_8 == 0u || field_4 == 0u || result == 0u) return;
        target = self->target;
    }
    refresh_from_entity_records(game, target, result, field_8, field_4);
}

// Releases a pair: calls virtual +8 of the object at a0[0], then drops the shared block at a0[1] (its last destroy is a tail call).
GT_FUNCTION(0x088875CCu, release_object_and_block, Void, (Game &game, Ptr<Object_088875CC> self)) {
    Ptr<Object_088875CC_block> block = 0u;
    u32 destroy = 0u;
    {
        GT_FRAME(0x10u);
        const u32 object = self->f0;
        if (object != 0u) call_virtual(game, object, 8u, {object});
        block = self->block;
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
        const Ptr<Object_088875CC_table> table = block->method_table;
        destroy = table->destroy_method;
    }
    call_address(game, destroy, {block});
}

// Passes the key at a1+0x10 to 0x08B1BF1C for the list at self+0x4C, then calls virtual +0x20 (with a1) on every object of the
// vector (8-byte elements) of the list's current 12-byte record. a0 = self, a1 = context.
GT_FUNCTION(0x088881C8u, forward_event_to_slot_objects, Void, (Game &game, Ptr<Object_088881C8> self, Ptr<Object_088881C8_1> context)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088881C8_list> list = address_of(self->list);
    store_accepted_value(game, pointer_cast<Object_08B1BF1C>(list), context->f10);
    const s32 current = list->current_index;
    if (current < 0) return;
    const Ptr<Object_088881C8_record> record = self + 0x20u + static_cast<u32>(current) * 12u;
    const Ptr<Object_088881C8_elements> elements = address_of(record->elements);
    Ptr<Object_088881C8_begin> begin = record->elements.begin;
    u32 end = elements->end;
    for (s32 index = 0; index < (signed_of(end - begin) >> 3); ++index) {
        const u32 object = begin[index].f0;
        if (object != 0u) {
            call_virtual(game, object, 0x20u, {object, context});
            end = elements->end;
            begin = elements->begin;
        }
    }
      // the failed `index < count` test
}

} // namespace gt::game

