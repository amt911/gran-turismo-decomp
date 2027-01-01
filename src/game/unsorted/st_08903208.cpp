// Structured rewrites of functions from 08903208 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With the object's words +0x8C and +0x90 set: query the inner object at +0x20 with (value, source) and, on a hit, run 0x08901DB8 into destination.
// Otherwise copy the two 12-byte vectors value and source to the stack and hand them to 0x08908A14(destination, object, vectors).
GT_FUNCTION(0x08903208u, intersect_line, Word, (Game &game, Ptr<Object_08900DE8> object, Ptr<Object_088D2D10_1> destination, Ptr<u8> value, Ptr<Object_088FAB04_3> source)) {
    u32 result = 0u;
    GT_FRAME(0x50u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(u8, local_24, 0x24u);
    if (object->first_list != 0u) {
        const Ptr<Object_0890171C_grid> field_90 = object->grid;
        if (field_90 != 0u) {
            const Ptr<float> inner = address_of(object->bounds);
            GT_LOCAL(Object_088FB728_1, near_point, 0u);
            GT_LOCAL(Vector3, far_point, 0xCu);
            if ((result = clip_line_to_box(game, inner, &near_point, &far_point, pointer_cast<Object_088FB728_3>(value), address_of(source->x))) != 0u) {
                const u32 top_level = object->level_count - 1u;
                return intersect_segment_with_tree_2(game, object, destination, inner, &near_point.point.x, &far_point.x, 0u, top_level, 0u);
            }
            return result;
        }
    }
    gt_libc_memmove(game, pointer_cast<u8>(&local_18), value, 0xCu);
    gt_libc_memmove(game, &local_24, pointer_cast<u8>(source), 0xCu);
    return intersect_ray_with_tree_2(game, destination, object, &local_18);
}

// Prepares a query over the inner object at self+0x20 (0x088FB8F8) and, when it succeeds, walks the tree with 0x089041C8.
// Arguments: self, the walk's argument, and two values for the preparation. Returns the walk's result, else 0.
GT_FUNCTION(0x08904970u, intersect_segment_2, Word, (Game &game, Ptr<Object_08903350> self, Ptr<Object_088D2D10_1> query, Ptr<u8> third, Ptr<u8> fourth)) {
    GT_FRAME(0x40u);
    const Ptr<float> inner = address_of(self->f20);
    GT_LOCAL(Object_088FB8F8_1, near_point, 0u);
    GT_LOCAL(Object_088FB8F8_2, far_point, 0xCu);
    u32 result = 0u;
    if (copy_and_clip_segment(game, inner, &near_point, &far_point, third, fourth) != 0u) {
        const u32 top_level = self->level_count - 1u;
        result = intersect_segment_with_tree_3(game, self, query, inner, &near_point.x, &far_point.f0, 0u, top_level, 0u);
    }
    return result;
}

// Releases the members of the object (+4..+0x18 with 0x08BD2D48, +0x50 and +0x54 with 0x08BD2C50), then hands +0x84, if set, to 0x08AF75A0.
GT_FUNCTION(0x08905A18u, release_members_3, Void, (Game &game, Ptr<Object_08905A18> object)) {
    Ptr<Object_0890153C> component = 0u;
    {
        GT_FRAME(0x10u);
        for (u32 offset = 4u; offset <= 0x18u; offset += 4u) func_08BD2D48(game, word(game, object + offset));
        func_08BD2C50(game, object->f50);
        func_08BD2C50(game, object->f54);
        component = object->component;
    }
    if (component != 0u) reset_entries_if_held(game, component);
}

// With a component (word +0x84 of the block at +0x48) the work goes to 0x08AF7CB8. Otherwise 0x08AF7C8C runs for up to four slots
// of the block at +0xA8 (count = word +0xC / word +0x10).
GT_FUNCTION(0x08905AE4u, set_up_sprites, Void, (Game &game, Ptr<Object_08905AE4> object)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08905AE4_holder> holder = object->holder;
    const u32 component = holder->component;
    if (component != 0u) {
        func_08AF7CB8(game, component);
        return;
    }
    const Ptr<Object_08905AE4_block> block = object->block;
    u32 total = 0u;
    u32 per_slot = 0u;
    if (block != 0u) {
        per_slot = block->per_slot;
        total = block->total;
    }
    const s32 available = quotient(signed_of(total), signed_of(per_slot));
    const u32 limit_slot = frame.at(4u);
    put(game, limit_slot, 4u);
    const Ptr<s32> smaller = available < 4 ? frame.at(0u) : limit_slot;
    put(game, frame.at(0u), static_cast<u32>(available));
    const s32 slots = *smaller;
    if (slots <= 0) {
        return;
    }
    const u32 step = per_slot * per_slot;
    u32 offset = 0u;
    u32 index = 0u;
    do {
        const u32 slot = block + static_cast<u32>(signed_of(offset) / 2);
        const u32 entry = block != 0u ? slot + 0x80u : 0u;
        set_sprite_entry(game, index, entry, per_slot, per_slot, 8u);
        ++index;
        offset += step;
    } while (index != static_cast<u32>(slots));
}

// Relocates an object that was moved: word +0 holds its old address; every member is told the distance moved.
GT_FUNCTION(0x08905BE0u, relocate_moved_object_members, Void, (Game &game, Ptr<Object_08905BE0> self)) {
    u32 distance = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08905BE0> old_address = self->old_address;
        self->old_address = self;
        distance = self - old_address;
        func_08BD2BD8(game, address_of(self->parts[0u]), distance);
        func_08BD2BD8(game, address_of(self->parts[1u]), distance);
        func_08BD2BD8(game, address_of(self->parts[2u]), distance);
        func_08BD2BD8(game, address_of(self->parts[3u]), distance);
        func_08BD2BD8(game, address_of(self->parts[4u]), distance);
        relocate_pointer_by_delta(game, self + 0x18u, distance);
        func_08BD2BF0(game, self + 0x4Cu, distance);
        relocate_resource_pointer(game, self + 0x64u, distance);
        relocate_resource_pointer(game, self + 0x68u, distance);
        offset_nonzero_word(game, self + 0x58u, distance);
        func_08BD2C08(game, self + 0x40u, distance);
        for (u32 offset = 0x28u; offset <= 0x3Cu; offset += 4u) relocate_block_pointer(game, self + offset, distance);
        relocate_object_pointer(game, self + 0x74u, distance);
        func_08BD2BD8(game, address_of(self->parts[29u]), distance);
        func_08BD2C20(game, address_of(self->f7C), distance);
        relocate_table_pointer(game, address_of(self->table), distance);
    }
    func_08BD2C38(game, address_of(self->extra), distance);
}

// Runs 0x08905E90(child, flag, value) on each of the five children at +4..+0x14.
GT_FUNCTION(0x08905EB4u, advance_child_entries, Void, (Game &game, Ptr<Object_08905EB4> self, u32 flag, float value)) {
    {
        GT_FRAME(0x20u);
        for (u32 offset = 4u; offset <= 0x10u; offset += 4u) advance_inner_entries(game, word(game, self + offset), flag, value);
    }
    // The original jumps here with its frame closed.
    advance_inner_entries(game, self->child_records, flag, value);
}

// Applies 100.0 and then minus `value` to the object's children, each step bracketed by 0x08905FD8 / 0x08905F54.
GT_FUNCTION(0x08906038u, adjust_children_by_playback_value, Void, (Game &game, Ptr<Object_08905EB4> self, float value)) {
    {
        GT_FRAME(0x20u);
        reset_child_records(game, self, 1u);
        advance_child_entries(game, self, 1u, 100.0f);
        visit_all_inner_objects(game, self, 1u);
        advance_child_entries(game, self, 1u, -value);
    }
    visit_all_inner_objects(game, self, 1u);
}

// For a non-null object, tail-calls 0x08AF8214 with the first word of the record at +0x68, the record and 0.
GT_FUNCTION(0x089061D8u, run_record_handlers, Void, (Game &game, Ptr<Object_089061D8> object)) {
    if (object == 0u) return;
    const Ptr<Object_08AF7FF8_1> record = object->record;
    run_entry_handlers_and_scripts(game, record->header, record, 0u);
}

// Index, relative to the start 0x08907D64 gives, of the last 48-byte entry (table at +0x30, float key at +0x10) whose key is not
// above f12, by binary search over the count from 0x08907D5C; -1 if f12 is below the first entry or the count is not positive.
GT_FUNCTION(0x08907D6Cu, find_entry_index_by_key, Word, (Game &game, Ptr<Object_08907D5C> self, u32 context, float key)) {
    GT_FRAME(0x30u);
    const u32 start = func_08907D64(game);
    const Ptr<Object_08907D6C_table> table = self->table;
    if (key < table[start].f10) {
        return 0xFFFFFFFFu;
    }
    const s32 count = signed_of(func_08907D5C(game, self));
    if (count <= 0) {
        return 0xFFFFFFFFu;
    }
    s32 first = 0;
    s32 end = count;
    do {
        const s32 middle = signed_of(static_cast<u32>(first) + static_cast<u32>(end)) >> 1;
        if (key < table[start + static_cast<u32>(middle)].f10) end = middle;
        else first = middle + 1;
    } while (first < end);
    return static_cast<u32>(first - 1);
}

// Relocates a resource tagged "REP4" (word +4 holds its old address): moves its pointers and each 0x7C-byte entry (+0x20 count,
// +0x24 array), then leaves in +0x18 the largest entry float at +8 (at least 0).
GT_FUNCTION(0x0890815Cu, relocate_resource, Void, (Game &game, Ptr<Object_0890815C> object)) {
    constexpr u32 kTag = 0x34504552u;
    GT_FRAME(0x20u);
    if (object->tag != kTag) {
        return;
    }
    const u32 delta = object - object->old_address;
    const Ptr<Object_0890815C_entries> moved_entries = object->entries + delta;
    u32 count = object->count;
    object->old_address = object;
    object->entries = moved_entries;
    if (count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            const Ptr<Object_0890815C_entries> entries = object->entries;
            relocate_rep4_resource_entry(game, entries + offset, delta);
            count = object->count;
            ++index;
            offset += 0x7Cu;
        } while (index < count);
    }
    const u32 field_30 = object->f30 + delta;
    const u32 field_38 = object->f38 + delta;
    const u32 field_40 = object->f40 + delta;
    object->f30 = field_30;
    object->f38 = field_38;
    object->f40 = field_40;
    object->f18 = 0.0f;
    if (count == 0u) {
        return;
    }
    const Ptr<Object_0890815C_entries> entries = object->entries;
    Ptr<Object_0890815C_entries> entry = entries;
    for (u32 index = 0u; index < count; ++index, ++entry) {
        const float sample = entry->sample;
        if (object->f18 < sample) object->f18 = sample;
    }
}

// Sets the word at +8 to the object's own address and tail-calls 0x08BD5C88(distance moved, object+0x14, word +0x10).
GT_FUNCTION(0x08908F54u, relocate_table_entries, Void, (Game &game, Ptr<Object_08908F54> object)) {
    const Ptr<Object_08908F54> old_address = object->old_address;
    const u32 field_10 = object->entry_count;
    object->old_address = object;
    apply_to_table_entries(game, object - old_address, address_of(object->entries), field_10);
}

} // namespace gt::game
