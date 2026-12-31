// Functions from 08AF8000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/meshes.hpp"
#include "gt/render/pictures.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/textures.hpp"
#include "gt/render/visibility.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08AF80A8u, func_08AF80A8, Void, (Game &game, Ptr<Object_08AF80A8> self, Ptr<Object_08AF7FF8_1> object)) {
    const Ptr<float> inner = object->float_pool;
    self->f4 = inner;
    const Ptr<u8> answer = object->f10;
    self->f8 = answer;
}

// call_entry_handlers(this, record, x): calls each set handler (record +0x14 table) with (record +0x10 slot
// for entry i's +0x6 index, x), for the +0x1E entries (8 bytes each at +0x58).
GT_FUNCTION(0x08AF8174u, call_entry_handlers, Void, (Game &game, Ptr<Object_088853F0_1> self, Ptr<Object_08AF7FF8_1> record, Ptr<Object_088737EC> x)) {
    GT_FRAME(0x20u);
    for (s32 i = 0; i < static_cast<s32>(self->named_entry_count); ++i) {
        const u32 handler = record->handler_table->entries[i];
        const u32 slot = self->handler_entries[i].offset;
        const Ptr<u8> argument = record->f10 + (slot << 2);
        if (handler != 0u) call_pointer(game, handler, {argument, x});
    }
}

// run_entry_handlers_and_scripts(this, x): with x: call_entry_handlers(this, x), then run_scripts_for_all_entries(this, 1, x) (tail call).
GT_FUNCTION(0x08AF8214u, run_entry_handlers_and_scripts, Void, (Game &game, Ptr<Object_088853F0_1> self, Ptr<Object_08AF7FF8_1> x, Ptr<Object_088737EC> a2)) {
    if (x == 0u) return;
    {
        GT_FRAME(0x10u);
        (void)call_entry_handlers(game, self, x, a2);
    }
    run_scripts_for_all_entries(game, self, 1u, x);
}

// Value of a key in the object's {value, key} table, 0 when absent.
GT_FUNCTION(0x08AF82C4u, lookup_value_in_key_table, Word, (Game &game, Ptr<Object_08AF82C4> self, u32 key)) {
    const Ptr<Object_08AF82C4_table> table = self->table;
    u32 value = 0u;
    if (table != 0u) {
        const u32 count = self->count;
        if (count != 0u) {
            if (key == table->f4) {
                value = table->f0;
            } else {
                for (u32 i = 1u; i != count; ++i) {
                    if (key == table[i].f4) {
                        value = table[i].f0;
                        break;
                    }
                }
            }
        }
    }
    return value;
}

// The first 72-byte record whose name matches (the comparison returns 0), or 0.
GT_FUNCTION(0x08AF8328u, find_record_by_name, Word, (Game &game, Ptr<Object_08AF8328> self, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AF8328_result> found = 0u;
    if (name != 0u) {
        const u32 count = self->record_count;
        if (count != 0u) {
            const Ptr<Object_08AF8328_result> begin = self->records;
            const Ptr<Object_08AF8328_result> end = begin + count * 72u;
            for (Ptr<Object_08AF8328_result> record = begin; record != end; ++record) {
                if (gt_libc_strcmp(game, record->name, name) == 0u) {
                    found = record;
                    break;
                }
            }
        }
    }
    return found;
}

// set_2d_render_states(): the 2D render states — render::disable(0x8002 / 111 / 2), render::enable(112 / 106),
// render::set_blend(1024, 774, 775), render::set_alpha_test_scaled(6, 0.251), render::set_depth_test(5), render::set_depth_written(1),
// render::set_colour_written(1, 1, 1, 1). 0x3E008081 is 32/255.
GT_FUNCTION(0x08AF83ACu, set_2d_render_states, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        for (const u32 state : {0x8002u, 111u, 2u}) (void)render::disable(game, state);
        for (const u32 state : {112u, 106u}) (void)render::enable(game, state);
        (void)render::set_blend(game, 1024u, 774u, 775u);
        (void)render::set_alpha_test_scaled(game, 6u, std::bit_cast<float>(0x3E008081u));
        (void)render::set_depth_test(game, 5u);
        render::set_depth_written(game, 1u);
    }
    render::set_colour_written(game, 1u, 1u, 1u, 1u);
}

GT_FUNCTION(0x08AF842Cu, func_08AF842C, Void, (Game &)) {
}

// reset_pending_object(object): when an object is pending (0x08D471B8), clears it, stops the object's handle
// at +0x94 if it has one and its count at +0xC is non-zero, then resets the state at 0x08D472AC.
GT_FUNCTION(0x08AF8434u, reset_pending_object, Void, (Game &game, Ptr<Object_088853F0_1> object)) {
    constexpr u32 kPendingObject = &g_current_track;
    if (word(game, kPendingObject) == 0u) return;
    put(game, kPendingObject, 0u);
    if (object->track_id != 0u) {
        const Ptr<Object_08B531B4> handle = object->mesh;
        if (handle != 0u) {
            GT_FRAME(0x10u);
            (void)func_08B537DC(game);
        }
    }
    func_08AFBCC8(game);
}

// reset_current_pending_object(): reset_pending_object(the current object's first word), when there is a current object.
GT_FUNCTION(0x08AF8490u, reset_current_pending_object, Void, (Game &game)) {
    constexpr u32 kCurrentObject = &g_current_track;
    const Ptr<Object_08AF8490_object> object = word(game, kCurrentObject);
    if (object != 0u) reset_pending_object(game, object->pending_object);
}

// Draws with the word at +0x30 of the object at +0x2C, passing the other arguments on.
GT_FUNCTION(0x08AF84B0u, func_08AF84B0, Word, (Game &game, Ptr<Object_08AF84B0> self, u32, u32 context, u32 extra, float amount)) {
    const Ptr<Object_08AF84B0_owner> owner = self->owner;
    return render::draw_mesh(game, context, owner->mesh, 0u, extra, amount);
}

// Looks up the two 48-byte records of an item and forwards them.
GT_FUNCTION(0x08AF84C4u, forward_item_record_pair, Word, (Game &game, Ptr<Object_08AF84C4> self, u32 item_index, u32 extra, float amount)) {
    const Ptr<Object_08AF84B0> items = self->f38 + item_index * 0x30u;
    const u32 index = items->index;
    const u32 table = self->table;
    const u32 context = self->f94;
    return func_08AF84B0(game, items, table + index * 0x30u, context, extra, amount);
}

// Index of the entry whose s16 key equals the wanted one, or -1.
GT_FUNCTION(0x08AF8668u, find_index_by_key_3, Word, (Game &game, Ptr<Object_08AF8668> table, Ptr<Object_08AF8668_1> object)) {
    const u32 count = table->entry_count;
    u32 result = 0xFFFFFFFFu;
    if (count != 0u) {
        const Ptr<Object_08AF8668_entries> entries = table->entries;
        const u32 key = object->f4;
        for (u32 index = 0u; index != count; ++index) {
            const auto entry_key = s32(entries[index].fA);
            if (static_cast<u32>(static_cast<s32>(entry_key)) == key) {
                result = index;
                break;
            }
        }
    }
    return result;
}

GT_FUNCTION(0x08AF86B4u, func_08AF86B4, Void, (Game &)) {
}

GT_FUNCTION(0x08AF86DCu, func_08AF86DC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7360;
    return func_08AF6434(game, self);
}

GT_FUNCTION(0x08AF86ECu, Class_08CD7360_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7360;
    return func_08AF6434(game, self);
}

GT_FUNCTION(0x08AF86FCu, Class_08CD7360_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7360;
    {
        GT_FRAME(0x10u);
        func_08AF6434(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AF8730u, func_08AF8730, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AF8738u, func_08AF8738, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AF8740u, func_08AF8740, Word, (Game &game, float value)) {
    return get_threshold_band(game, value);
}

GT_FUNCTION(0x08AF8748u, func_08AF8748, Void, (Game &)) {
}

GT_FUNCTION(0x08AF8840u, func_08AF8840, Void, (Game &game, u32 object, Ptr<Object_08AF7460_1> limits)) {
    func_08C4089C(game, limits, (object + 0x10u));
}

// func_08951904 with other constants:
GT_FUNCTION(0x08AF8850u, func_08AF8850, Void, (Game &game, Ptr<Object_08AF8850> self, u32 value)) {
    self->f20 = static_cast<u16>(value);
}

// Changes the value of a 12-byte slot and resets its counter, unless unchanged or -1/-2.
GT_FUNCTION(0x08AF8888u, set_slot_value_2, Void, (Game &game, Ptr<Object_08AF8888> slots, u32 index, u32 value)) {
    const Ptr<Object_08AF8888> slot = slots + index * 0xCu;
    if (slot->f4 == value) {
        return;
    }
    if (value == 0xFFFFFFFEu || value == 0xFFFFFFFFu) return;
    slot->f4 = value;
    slot->f0 = 0u;
}

// Sets the two values of a 12-byte slot; says whether anything changed.
GT_FUNCTION(0x08AF88C4u, set_slot_values, Word, (Game &game, Ptr<Object_08AF88C4> slots, u32 index, u32 first, u32 second)) {
    const Ptr<Object_08AF88C4> slot = slots + index * 0xCu;
    u32 changed = 0u;
    if (slot->f4 != first || slot->f8 != second) {
        slot->f8 = second;
        changed = 1u;
        slot->f4 = first;
        slot->f0 = 0u;
    }
    return changed;
}

// set_current_track(this, track): makes track (this +0x68 when null) the current one (0x08D471B8) — the previous
// is stopped (reset_current_pending_object), the stamp +0xAC = the clock at 0x08D47294, the flag at 0x08D472FC cleared,
// render::keep_view() for tracks flagged +0x28 bit 1 — and resumes this's voice +0x94 (func_08B537C4) when
// +0xC is set.
GT_FUNCTION(0x08AF8904u, set_current_track, Void, (Game &game, Ptr<Object_088853F0_1> self, Ptr<Object_08AF7FF8_1> requested_track)) {
    const Ptr<Object_08AF7FF8_1> track = requested_track != 0u ? requested_track : Ptr<Object_08AF7FF8_1>(self->track);
    if (track == g_current_track) {
        // the value compared with
        return;
    }
    {
        GT_FRAME(0x10u);
        if (g_current_track != 0u) (void)reset_current_pending_object(game);
        const u32 stamp = g_track_stamp;
        g_current_track = track;
        g_object_matrix_active = 0u;
        self->stamp = stamp;
        if ((track->flags & 2u) != 0u) (void)render::keep_view(game);
    }
    const u32 answer = self->track_id;
    if (answer == 0u) return;
    const Ptr<Object_08B531B4> voice = self->mesh;
    if (voice != 0u) func_08B537C4(game);
}

// draw_entry(this, i): draws entry i (0x20 bytes) of the table at +0xA8 into the target at +0x94,
// or falls back to func_08AF8500(this, i) when there is no table.
GT_FUNCTION(0x08AF8BB4u, draw_entry, Void, (Game &game, Ptr<Object_088853F0_1> self, u32 index)) {
    const Ptr<Object_08B53258> table = self->draw_entries;
    const float next_f0 = 0.0f;
    if (table != 0u) render::draw_mesh(game, self->mesh, table + (index << 5), 0u, 0u, next_f0);
    else func_08AF8500(game, self, index, 0u, 0u, 0u, next_f0);
}

// Binary search for a name in the sorted entry table.
GT_FUNCTION(0x08AF8BE4u, binary_search_named_entry, Word, (Game &game, Ptr<Object_08AF8BE4> self, u32 key, u32, u32 flag)) {
    GT_FRAME(0x20u);
    const Ptr<u32> table = self->f54;
    put(game, frame.at(0x0u), key);
    Ptr<Object_08AF8BE4_result> found = 0u;
    if (table != 0u) {
        const Ptr<u32> end = address_of(table[self->count]);
        const Ptr<Object_08C40A80> position = lower_bound_by_name(game, pointer_cast<Object_08C40A80>(table), end, frame.at(0x0u), flag);
        if (end != position) {
            const Ptr<Object_08AF8BE4_result> entry = position->entries[0u];
            if (gt_libc_strcmp(game, word(game, frame.at(0x0u)), entry->name) == 0u) found = entry;
        }
    }
    return found;
}

GT_FUNCTION(0x08AF8C54u, find_entry_by_id_3, Word, (Game &game, Ptr<Object_088853F0_1> self, u32 wanted)) {
    GT_FRAME(0x10u);
    const Ptr<u32> base = self->id_table;
    if (base != 0u) {
        const Ptr<u32> end = address_of(base[self->base_count]);
        const Ptr<u32> found = find_by_halfword_id(game, base, end, wanted);
        return end == found ? 0u : u32(*found);
    }
    return base;
}

// set_animation_frame(self, frame_index): when self->+0x48 is set it is moved to frame min(index, func_08AF6E90(it) - 1) by
// update_entry_textures; then for each of the halfword self->+0x14 parts: target = the 0x20-byte element of self->+0xA8 (or,
// without that array, self->+0x38's 0x30-byte element ->+0x2C->+0x30), and render::link_mesh(target, self->+0x94,
// get_cell(self->+0x84, 0, min(index, self->+0x84->+6 - 1)), 0x1C, self->+0x48->+0x18 when its halfword +0x14 is set
// else 0, 0x98).
GT_FUNCTION(0x08AF8EB4u, set_animation_frame, Void, (Game &game, Ptr<Object_088853F0_1> self, u32 frame_index)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_10, 0x10u);
    local_10 = frame_index;
    if (self->textures != 0u) {
        const u32 last = func_08AF6E90(game, self->textures) - 1u;
        local_4 = last;
        const u32 index = local_10;
        update_entry_textures(game, self->textures, signed_of(index) < signed_of(last) ? index : last);
    }
    const u32 limit = self->animation_data->row_count - 1u;
    local_0 = limit;
    const u32 index = local_10;
    const u32 chosen = signed_of(index) < signed_of(limit) ? index : limit;
    // v0 is that comparison when no part runs (the loop's own `slt` leaves 0 when it ends); v1 the slot min() read.
    for (u32 part = 0u; signed_of(part) < signed_of(self->part_count); ++part) {
        const Ptr<Object_08B53258> array = self->draw_entries;
        Ptr<Object_08B53258> target = array + (part << 5);
        if (array == 0u) target = word(game, self->display_entries[part].f2C + 0x30u);
        const Ptr<Object_08B531B4> palette = self->mesh;
        const Ptr<Object_08B52730> value = get_cell(game, self->animation_data, 0u, chosen);
        Ptr<Object_08AF6D2C_1> extra = 0u;
        const Ptr<Object_0890153C> animation = self->textures;
        if (animation != 0u && animation->texture_count != 0u) extra = animation->texture_entries.f0;
        render::link_mesh(game, target, palette, value, 0x1Cu, extra, 0x98u);
    }
}

// set_frame_if_changed(this, value): when the signed half at +0x20 differs, stores `value` there and
// notifies set_animation_frame(this->first).
GT_FUNCTION(0x08AF8FF0u, set_frame_if_changed, Void, (Game &game, Ptr<Object_08AF7FF8_1> self, u32 limit)) {
    const auto current = static_cast<u32>(self->current_frame);
    if (current == limit) return;
    self->current_frame = static_cast<u16>(limit);
    set_animation_frame(game, self->header, limit);
}

// set_up_loaded_resources(this): nothing else happens (v0 = the answer) when func_08AF7FEC(this) answers non-zero. Otherwise func_08AFC9F4(this[0x4C]) when that is non-null and place_all_textures(this[0x48], D_08CE0A00's word (0x08CE0A00)) when this[0x48] is non-null; then four loops over tables: this[0x2C] (halfword) entries of 0x28 bytes at this[0x88]: func_08AFCE8C(entry, this[0x4C]);
// this[0x1C] entries of 0x18 bytes at this[0x44]: func_08AFCE54(entry, this[0x48], this[0x4C], D_08CE0A00's word); this[0x18] entries of 0x30 bytes at this[0x40]: func_08AFBD90(entry, this[0x4C]); with this[0x38] non-null, this[0x14] entries of 0x30 bytes at this[0x38]: create_vertex_index_buffers(entry, this[0x40] + entry[2] * 0x30, this[0x94]). Then, when this[0xA8] is non-null, this[0x14]
// entries of 32 bytes: func_08B537B4(this[0xA8] + i * 32); set_animation_frame(this, 0) when this[0x84] is non-zero; with this[0x9C] non-zero: func_08B4E648(sp + 0x40), s1 = this[0x8C] (halfword), copy_matrix4_vfpu(sp, sp + 0x40), update_node_tree_matrices(this, s1, sp). The halfword this[0xE] gets bit 15 set and v0 = that halfword | 0xFFFF8000.
// Each loop runs its body at least once when the count (a halfword, so never negative) is non-zero (blezl / blez on the first test); the counts are re-read after every round.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (early != 0u) return;`; `if (word(rt, self + 0x4Cu) != 0u) (void)call_set(rt, ctx, 0x08AFC9F4u, {word(rt, self + 0x4Cu)});`; `if (word(rt, self + 0x48u) != 0u) (void)call_set(rt, ctx, 0x08AF7B0Cu, {word(rt, self + 0x48u), word(rt, se...`; `if (half_u(rt, self + 0x2Cu) != 0u) {`; `do {`; `} while (signed_of(index) < signed_of(half_u(rt, self + 0x2Cu)));`; `if (half_u(rt, self + 0x1Cu) != 0u) {`; `} while (signed_of(index) < signed_of(half_u(rt, self + 0x1Cu)));`; `if (half_u(rt, self + 0x18u) != 0u) {`; `} while (signed_of(index) < signed_of(half_u(rt, self + 0x18u)));`; `if (word(rt, self + 0x38u) != 0u && half_u(rt, self + 0x14u) != 0u) {`; `} while (signed_of(index) < signed_of(half_u(rt, self + 0x14u)));`; `if (word(rt, self + 0xA8u) != 0u && half_u(rt, self + 0x14u) != 0u) {`; `if (word(rt, self + 0x84u) != 0u) (void)call_set(rt, ctx, 0x08AF8EB4u, {self, 0u});`; `if (word(rt, self + 0x9Cu) != 0u) {`
GT_FUNCTION(0x08AF9010u, set_up_loaded_resources, Void, (Game &game, Ptr<Object_088853F0_1> self)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(u8, local_0, 0u);
    const Ptr<Object_08AF9010_seed> seed = &g_mipmap_override_level;
    const u32 early = func_08AF7FEC(game, self);
    if (early != 0u) return;
    if (self->f4C != 0u) (void)func_08AFC9F4(game, self->f4C);
    if (self->textures != 0u) (void)place_all_textures(game, self->textures, seed->f0);
    if (self->f2C != 0u) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const u32 entry = self->f88 + offset;
            ++index;
            func_08AFCE8C(game);
            offset += 0x28u;
        } while (signed_of(index) < signed_of(self->f2C));
    }
    if (self->f1C != 0u) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const u32 entry = self->f44 + offset;
            ++index;  // the delay slot of the jal
            func_08AFCE54(game);
            offset += 0x18u;
        } while (signed_of(index) < signed_of(self->f1C));
    }
    if (self->f18 != 0u) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const u32 entry = self->f40 + offset;
            ++index;
            func_08AFBD90(game);
            offset += 0x30u;
        } while (signed_of(index) < signed_of(self->f18));
    }
    if (self->display_entries != 0u && self->part_count != 0u) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const Ptr<Object_08AF89B4> entry = self->display_entries + offset;
            const u32 source = u16_at(game, entry + 2u) * 0x30u;
            create_vertex_index_buffers(game, entry, self->f40 + source);
            ++index;
            offset += 0x30u;
        } while (signed_of(index) < signed_of(self->part_count));
    }
    if (self->draw_entries != 0u && self->part_count != 0u) {
        u32 index = 0u;
        do {
            func_08B537B4(game);
            ++index;
        } while (signed_of(index) < signed_of(self->part_count));
    }
    if (self->animation_data != 0u) (void)set_animation_frame(game, self, 0u);
    if (self->nodes != 0u) {
        const u32 scratch = frame.at(0x40u);
        func_08B4E648(game, scratch);
        const u32 kind = self->kind;
        copy_matrix4_vfpu(game, address_of(local_0), scratch);
        update_node_tree_matrices(game, self, kind, &local_0);
    }
    const u32 flags = self->fE | 0xFFFF8000u;
    self->fE = static_cast<u16>(flags);
}

// get_larger_count(this) -> the larger (signed) of the u16 at +6 of this->ptr84 and
// func_08AF6E90(this->ptr48); each counts as 1 when its pointer is null.
GT_FUNCTION(0x08AF923Cu, get_larger_count, Word, (Game &game, Ptr<Object_08AF8590> self)) {
    u32 a = 1u;
    u32 b = 1u;
    const Ptr<Object_08AF923C_first> first = self->f84;
    if (first != 0u) a = first->count;
    const Ptr<Object_0890153C> group = self->group;
    GT_FRAME(0x20u);
    if (group != 0u) b = func_08AF6E90(game, group);
    return static_cast<s32>(a) < static_cast<s32>(b) ? b : a;
}

// 0x08AF92BC: 0x08C40904(a0, a0 + 0xC0, out) with three zeroed words on the stack.
GT_FUNCTION(0x08AF92BCu, fill_records_with_zero_vector, Void, (Game &game, Ptr<Object_08AF92BC> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C40904_2, out, 0u);
    out.f0 = 0u;
    out.f4 = 0u;
    out.f8 = 0u;
    fill_twelve_byte_records(game, self, self + 0xC0u, &out);
}

// initialize_playback_state(this, state, a, b): prepares a playback state for this track — its owner, counters and the
// value tables cleared (gt_libc_memset over the +0x10 slices of each +0x58 entry and the +0x14 table),
// run_scripts_for_all_entries(this, 0, state), resolve_named_entries(this, state, a, b), +0x22 cleared.
GT_FUNCTION(0x08AF93DCu, initialize_playback_state, Void, (Game &game, Ptr<Object_088853F0_1> self, Ptr<Object_08AF7FF8_1> state, Ptr<Object_08AF92E8_2> a, u32 b)) {
    state->header = self;
    for (const u32 at : {4u, 8u, 24u}) put(game, state + at, 0u);
    state->current_frame = 0u;
    state->height = 0.0f;
    state->flags = 0u;
    GT_FRAME(0x20u);
    for (s32 i = 0; i < static_cast<s32>(self->named_entry_count); ++i) {
        const Ptr<Object_08AF802C_entries> entry = self->handler_entries + (static_cast<u32>(i) << 3);
        (void)gt_libc_memset(game, state->f10 + (static_cast<u32>(entry->offset) << 2), 0u, static_cast<u32>(entry->count) << 2);
    }
    (void)run_scripts_for_all_entries(game, self, 0u, state);
    (void)gt_libc_memset(game, pointer_cast<u8>(state->handler_table), 0u, static_cast<u32>(self->named_entry_count) << 2);
    (void)resolve_named_entries(game, self, state, a, b);
    state->f22 = 0u;
}

// get_tree_entry_value_by_key(this, key) -> the word at +0x4 of the entry lookup_key_in_tree(the object at +0x34, the u16
// at +0x12, key) finds, -1 when none.
GT_FUNCTION(0x08AF94CCu, get_tree_entry_value_by_key, Word, (Game &game, Ptr<Object_08899AB0_1> self, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C40C90_result> entry = lookup_key_in_tree(game, self->tree_root, self->f12, key);
    return entry != 0u ? u32(entry->f4) : 0xFFFFFFFFu;
}

// find_48_byte_element_by_key(this) -> this->+0x30 + 48 x get_tree_entry_value_by_key(this), or 0 when that index is negative.
GT_FUNCTION(0x08AF9500u, find_48_byte_element_by_key, Word, (Game &game, Ptr<Object_08899AB0_1> self, u32 key)) {
    GT_FRAME(0x10u);
    const u32 index = get_tree_entry_value_by_key(game, self, key);
    u32 element = 0u;
    if (static_cast<s32>(index) >= 0) element = self->entry_list + index * 48u;
    return element;
}

// 0x08AF9544: found = 0x08C40D84(word(a0+0x58), half(a0+0x1E), a1); 0 returns 0. Else table = search_context, or word(a0+0x68)
// when search_context is null; the word at (half(found+6) << 2) + word(table+0x10) gets a2; v0 = that address.
GT_FUNCTION(0x08AF9544u, set_value_by_name, Word, (Game &game, Ptr<Object_08AF9544> self, u32 wanted, u32 value, Ptr<Object_08AF9544_3> search_context)) {
    Ptr<Object_08AF9544_3> table = search_context;
    GT_FRAME(0x10u);
    const Ptr<Object_08C40D84_result> found = find_entry_by_string_key(game, self->entries, static_cast<u32>(self->f1E), wanted, search_context);
    if (found == 0u) {
        return 0u;
    }
    if (table == 0u) {
        table = self->table;
    }
    const Ptr<Object_08AF9544_result> address = (static_cast<u32>(found->index) << 2) + table->entries;
    address->f0 = value;
    return address;
}

// Sets the global range; -1 means unbounded on that side.
GT_FUNCTION(0x08AF95B4u, set_global_range, Void, (Game &game, u32 minimum, u32 maximum)) {
    const u32 low = minimum == 0xFFFFFFFFu ? 0x80000000u : minimum;
    const u32 high = maximum == 0xFFFFFFFFu ? 0x7FFFFFFFu : maximum;
    g_range_high = high;
    g_range_low = low;
}

// Stores two words at 0x08D4725C and 0x08D47260; a1 = -1 becomes 0x7FFFFFFF and a0 is complemented when -1.
GT_FUNCTION(0x08AF95E8u, set_index_bounds, Void, (Game &game, u32 value, u32 second)) {
    const u32 first = (~value == 0u) ? 0x80000000u : value;
    if (second == 0xFFFFFFFFu) second = 0x7FFFu << 16 | 0xFFFFu;
    g_index_bound_low = first;
    g_index_bound_high = second;
}

GT_FUNCTION(0x08AF961Cu, init_static_globals, Word, (Game &game, u32 construct, u32 priority)) {
    // Static initialiser: two {min, max} 64-bit limits and two zeroed arrays.
    if (construct != 1u || priority != 0xFFFFu) return 0xFFFFu;
    g_index_bound_high = 0x7FFFFFFFu;
    g_index_bound_low = 0x80000000u;
    g_range_high = 0x7FFFFFFFu;
    g_range_low = 0x80000000u;
    for (u32 entry = &g_sprite_entries; entry != &g_fog_colour_scale; entry += 0x10u) {
        put(game, entry, 0u);
        put(game, entry + 4u, 0u);
        put(game, entry + 8u, 0u);
        put(game, entry + 0xCu, 0u);
    }
    for (u32 entry = &g_static_globals_start; entry != &g_current_track; entry += 0xCu) {
        put(game, entry, 0u);
        put(game, entry + 4u, 0u);
        put(game, entry + 8u, 0u);
    }
    return &g_current_track;
}

// run_script_for_entry(this, i, j, x): with j below the half +0x10 and x set: k = the word (+0x30 table, 48-byte rows j, word i)+0x20 and, when it isn't
// negative: func_08AF80A8(&{the word +0x64}, x), run_script_bytecode(&that, k, the word x +0x4).
GT_FUNCTION(0x08AF96C0u, run_script_for_entry, Void, (Game &game, Ptr<Object_088853F0_1> self, u32 i, u32 j, Ptr<Object_08AF7FF8_1> x)) {
    if (!(static_cast<s32>(j) < static_cast<s32>(self->entry_count))) return;
    if (x == 0u) return;
    const u32 k = word(game, self->entries + j * 48u + (i << 2) + 32u);
    if (static_cast<s32>(k) < 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AF6474, local_0, 0u);
    local_0.bytecode = self->script_data;
    (void)func_08AF80A8(game, pointer_cast<Object_08AF80A8>(&local_0), x);
    (void)run_script_bytecode(game, &local_0, k, x->bytecode);
}

// clamp_two_step_values(this, x): clamp_first_two_step_value(x, this + 0x14), then clamp_second_two_step_value(x, this + 0x18).
GT_FUNCTION(0x08AF9744u, clamp_two_step_values, Void, (Game &game, u32 self, Ptr<Object_08AF7460_1> x)) {
    {
        GT_FRAME(0x10u);
        (void)clamp_first_two_step_value(game, x, self + 0x14u);
    }
    clamp_second_two_step_value(game, x, self + 0x18u);
}

GT_FUNCTION(0x08AF9784u, func_08AF9784, Void, (Game &game, Ptr<Object_08AF9784> object, Ptr<Object_08AF7460_1> table)) {
    func_08C41A04(game, table, (object + 0x2Cu));
}

// relocate_members(this, x): func_08C41934(x, this + 0xC), (x, this + 0x18), clamp_first_two_step_value(x, this + 0x28), clamp_mesh_member_relocation(x, this + 0x2C),
// relocate_data_and_mesh(the word +0x2C, x, 1) when set; when bit 10 of the flags +0x0 (low 12 bits) is set, bit 8 is cleared.
GT_FUNCTION(0x08AF9818u, relocate_members, Void, (Game &game, Ptr<Object_08AF9818> self, Ptr<Object_08AF7460_1> x)) {
    {
        GT_FRAME(0x10u);
        (void)func_08C41934(game, x, self + 12u);
        (void)func_08C41934(game, x, self + 24u);
        (void)clamp_first_two_step_value(game, x, self + 40u);
        (void)clamp_mesh_member_relocation(game, x, self + 44u);
        const Ptr<Object_08AF9784> member = self->member;
        if (member != 0u) (void)relocate_data_and_mesh(game, member, x, 1u);
    }
    const u32 flags = self->flags;
    if ((flags & 0x400u) != 0u) self->flags = (flags & ~0xFFFu) | ((flags & 0xFFFu) & ~0x100u);
}

// func_08AF98B0(a, b): clamp_element_step_by_limits(b, a) (tail call).
GT_FUNCTION(0x08AF98B0u, func_08AF98B0, Void, (Game &game, u32 a0, Ptr<Object_08AF7460_1> limits)) {
    clamp_element_step_by_limits(game, limits, a0);
}

GT_FUNCTION(0x08AF98C0u, func_08AF98C0, Void, (Game &game, u32 element, Ptr<Object_08AF7460_1> limits)) {
    clamp_element_step_by_limits(game, limits, (element));
}

GT_FUNCTION(0x08AF98D0u, func_08AF98D0, Void, (Game &game, u32 a0, Ptr<Object_08AF7460_1> limits)) {
    clamp_element_step_by_limits(game, limits, (a0));
}

GT_FUNCTION(0x08AF98E0u, func_08AF98E0, Void, (Game &game, u32 object, Ptr<Object_08AF7460_1> limits)) {
    clamp_element_step_by_limits(game, limits, (object + 0x40u));
}

// relocate_to_new_base(self, base): rebases the object at self: a 16-byte relocation record in the frame {self - old base, base -
// old base value (0 when base is 0), old base = self->+8, old base value = self->+0x6C} is built, self->+8 = self,
// self->+0x6C = base, and the record is applied to each field in turn: advance_array_and_walk_entries / construct_element_range / rebase_clamped_record_array /
// relocate_entry_array / clamp_array_and_walk_entries / func_08C41444 / select_base_plus_request_3 / advance_array_and_entries / advance_and_process_pointed_words / construct_element_range_2 /
// clamp_second_two_step_value / func_08C411D4 / clamp_array_and_entries / func_08C41074 / func_08C4100C / select_base_plus_request_2 / clamp_array_and_words (record,
// &field, count halfword), render::relocate_mesh on each 32-byte entry of the array at +0xA8 and render::relocate_textures on +0x94, and the
// sub-objects at +0x48 / +0x4C / +0x84 through relocate_track_block / func_08AFC9B4 / make_cell_material_lists. Then the default pointer
// +0x68 (self + 0xB0 when unset) is checked against the counts +0x20 / +0x1E; init_descriptor_from_header(self) may run before
// initialize_playback_state(self, +0x68, 0, 0), and word 0 of *(+0x68) = self; v0 = self->+0x68.
GT_FUNCTION(0x08AF98F0u, relocate_to_new_base, Void, (Game &game, Ptr<Object_088853F0_1> self, u32 base)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AF7460_1, record, 0u);
    const Ptr<Object_088853F0_1> old_base = self->base;
    const u32 old_value = self->f6C;
    record.self_delta = self - old_base;
    record.base_delta = base - old_value;
    record.old_self = old_base;
    record.old_base = old_value;
    if (base == 0u) {
        record.old_base = 0u;
        record.base_delta = 0u;
    }
    self->base = self;
    self->f6C = base;
    // func(record, &field at self + offset, count halfword at self + count_offset)
    const auto field = [&](u32 function, u32 offset, u32 count_offset) {
        const u32 count = u16_at(game, self + count_offset);
        call_address(game, function, {address_of(record), self + offset, count});
    };
    const auto plain = [&](u32 function, u32 offset) { call_address(game, function, {address_of(record), self + offset}); };
    field(0x08C416DCu, 0x88u, 0x2Cu);
    field(0x08C41B64u, 0x90u, 0x8Eu);
    field(0x08C418A4u, 0x30u, 0x10u);
    field(0x08C41B64u, 0x34u, 0x12u);
    field(0x08C41A6Cu, 0x38u, 0x14u);
    field(0x08C41B64u, 0x3Cu, 0x16u);
    if (self->draw_entries != 0u) {
        plain(0x08C4199Cu, 0xA8u);
        if (self->part_count != 0u) {
            u32 index = 0u;
            do {
                render::relocate_mesh(game, record.self_delta, self->draw_entries + (index << 5), record.base_delta, record.old_self, record.old_base);
                ++index;
            } while (signed_of(index) < signed_of(self->part_count));
        }
    }
    field(0x08C41514u, 0x44u, 0x1Cu);
    plain(0x08C41444u, 0x48u);
    if (self->textures != 0u) relocate_track_block(game, self->textures, base);
    plain(0x08C413DCu, 0x4Cu);
    if (self->f4C != 0u) func_08AFC9B4(game);
    field(0x08C41D00u, 0x50u, 0x1Au);
    field(0x08C41BE4u, 0x54u, 0x2Au);
    field(0x08C41C80u, 0x58u, 0x1Eu);
    field(0x08C41C80u, 0x5Cu, 0x22u);
    plain(0x08C4176Cu, 0x64u);
    plain(0x08C411D4u, 0x68u);
    field(0x08C41144u, 0x78u, 0x26u);
    plain(0x08C41074u, 0x84u);
    if (self->animation_data != 0u) make_cell_material_lists(game, self->animation_data, &record);
    if (self->track_id != 0u) {
        plain(0x08C4100Cu, 0x94u);
        const Ptr<Object_08B531B4> pointer = self->mesh;
        if (pointer != 0u) render::relocate_textures(game, record.self_delta, pointer);
    }
    plain(0x08C40FA4u, 0x9Cu);
    field(0x08C41B64u, 0xA0u, 0x9Au);
    field(0x08C40EBCu, 0xA4u, 0x28u);
    Ptr<Object_08AF7FF8_1> current = self->track;
    if (current == 0u) {
        self->track = address_of(self->embedded_track);
    } else {
        bool repair = false;
        if (self->word_count != 0u && current->float_pool == 0u) repair = true;
        else if (self->named_entry_count != 0u) repair = current->f10 == 0u || current->handler_table == 0u;
        if (repair) init_descriptor_from_header(game, self, current);
        current = self->track;
        initialize_playback_state(game, self, current, 0u, 0u);
    }
    const Ptr<Object_08AF7FF8_1> pointer = self->track;
    pointer->header = self;
}

// Averages the two halves of a box into the three floats after the object's radius, then stores the radius.
GT_FUNCTION(0x08AF9BBCu, set_bounding_box, Word, (Game &game, Ptr<Object_08AF9BBC> self, Ptr<float> low, Ptr<float> high)) {
    if (self->f13 != 8u) return 8u;
    const u32 faces = self->face_count;
    if (faces == 0u) return faces;
    for (u32 i = 0u; i != 2u; ++i) {
        for (u32 j = 0u; j != 2u; ++j) {
            for (u32 k = 0u; k != 2u; ++k) {
                const Ptr<Object_08AF9BBC_corner> corner = faces + i * 0x30u + j * 0x18u + k * 0xCu;
                corner->x = word(game, (i == 0u ? high : low) + 0x0u);
                corner->y = word(game, (j == 0u ? high : low) + 0x4u);
                corner->f8 = word(game, (k == 0u ? high : low) + 0x8u);
            }
        }
    }
    float sum = 0.0f;
    for (u32 i = 0u; i != 3u; ++i) {
        const float top = high[i];
        const float middle = hot::psp_mul(low[i] + top, 0.5f);
        self->center[i] = middle;
        const float half = high[i] - middle;
        sum = sum + hot::psp_mul(half, half);
    }
    self->radius = std::sqrt(sum);
    return self + 0xCu;
}

// 0x08AF9CB0 (a0 = table, a1 = out pair, a2 = index, a3): out of range answers -1. Entry = word(a0+0x30) + index*48; its
// word at +0x18 goes to *a1 when *a1 is 0; a3 (or word(a0+0x68) when 0) is the filter. 0x08C41D90(a0, sp, index, filter,
// a1, 0) retries while word(sp+4) is negative; its answer becomes v0/v1 and word(sp) goes to a1+4, 0 ends with -1.
GT_FUNCTION(0x08AF9CB0u, decode_entry_stream, Word, (Game &game, Ptr<Object_08AF9CB0> self, Ptr<Object_08AF9CB0_1> out, u32 index, Ptr<Object_08AF9CB0_3> filter_argument)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C41D90_1, local_0, 0u);
    u32 result = 0xFFFFFFFFu;
    if (index < static_cast<u32>(self->entry_count)) {
        const Ptr<Object_08AF9CB0_entry> entry = self->f30 + index * 48u;
        if (out->start == 0u) out->start = entry->f18;
        Ptr<Object_08AF9CB0_3> filter = filter_argument;
        if (filter == 0u) filter = self->default_filter;
        local_0.f4 = 0xFFFFFFFFu;
        local_0.f0 = 0xFFFFFFFFu;
        for (;;) {
            const u32 answered = decode_stream_command(game, self, &local_0, index, filter, out, 0u);
            if (answered == 0u) {
                result = 0xFFFFFFFFu;
                break;
            }
            const u32 candidate = local_0.f4;
            if (static_cast<s32>(candidate) < 0) continue;
            result = candidate;
            out->f4 = local_0.f0;
            break;
        }
    }
    return result;
}

// Looks up the entry keyed by a1 in self's table at +0x54 (count at +0x2A, four-byte entries). The key is stored at
// the frame's first word for the callee (a2 = its address) and the entry's half-word +4 is compared against it.
GT_FUNCTION(0x08AF9D84u, find_entry_by_halfword_key, Word, (Game &game, Ptr<Object_08AF9D84> self, u32 key, u32, u32 spare)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    slot = key;
    const Ptr<u32> head = self->f54;
    if (head == 0u) {
        return 0u;
    }
    const Ptr<u32> end = address_of(head[self->f2A]);
    const Ptr<Object_08C422AC> it = find_lower_bound_by_halfword_2(game, pointer_cast<Object_08C422AC>(head), end, &slot, spare);
    if (it == end) {
        return 0u;
    }
    const Ptr<Object_08AF9D84_result> node = it->f0[0u];
    if (static_cast<u32>(node->key) == slot) {
        return node;
    }
    return 0u;
}

// 0x08AF9E30 (a0 = object, a1 = key): the slot table at +0x54 indexed by the halfword at +0x2A; v0 = 0 when no table or the
// lookup answers the slot itself, else the word the answer points at.
GT_FUNCTION(0x08AF9E30u, find_value_by_string, Word, (Game &game, Ptr<Object_08AF9E30> object, Ptr<u8> key)) {
    GT_FRAME(0x10u);
    const u32 table = object->table;
    if (table == 0u) {
        return 0u;
    }
    const u32 slot = table + (static_cast<u32>(object->table_index) << 2);
    const Ptr<u32> found = find_element_by_string_2(game, table, slot, key);
    return found == slot ? 0u : u32(*found);
}

// run_track_entry_for_mode(this, i, a, mode) -> run_entry_until_done(this, {mode, compute_band_position(track i's entry), 0}, i, a, mode)
// for an existing track (48-byte entries at +0x30, count +0x10) that the mode does not exclude (flags +0x2E:
// bit 2 excludes mode 2, bit 3 mode 1); 0 otherwise.
GT_FUNCTION(0x08AF9E88u, run_track_entry_for_mode, Word, (Game &game, Ptr<Object_088853F0_1> self, u32 i, Ptr<Object_08AF7FF8_1> a, u32 mode)) {
    if (!(i < u32(self->entry_count))) return 0u;
    const Ptr<Object_08AF8CAC> entry = self->entries + i * 48u;
    const u32 flags = entry->flags;
    if (((flags & 4u) != 0u && mode == 2u) || ((flags & 8u) != 0u && mode == 1u)) return 0u;
    GT_FRAME(0x30u);
    const float length = compute_band_position(game, entry);
    put(game, frame.at(4u), std::bit_cast<u32>(length));
    put(game, frame.at(0u), mode);
    put8(game, frame.at(8u), 0u);
    return run_entry_until_done(game, self, frame.at(0u), i, a, mode);
}

// `addu a1, object` before the first call: 0x08AF8904 gets the third argument as its a1 (it reads +0x28 of it), not the
// caller's a1. The second call gets the inner object, the caller's a1/object and a3 = 0.
GT_FUNCTION(0x08AF9F58u, set_track_and_run_entry, Word, (Game &game, u32, u32 a1, Ptr<Object_08AF7FF8_1> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088853F0_1> inner = object->header;
    set_current_track(game, inner, object);
    return run_track_entry_for_mode(game, inner, a1, object, 0u);
}

// If the object's +0x34 is set, two calls and then reset_pending_object on the same object; else nothing.
GT_FUNCTION(0x08AFA064u, run_matching_entries_if_enabled, Void, (Game &game, Ptr<Object_088853F0_1> self, u32 first_value, Ptr<Object_08AF7FF8_1> other, u32 second_value)) {
    if (self->name_entries == 0u) {
        return;
    }
    {
        GT_FRAME(0x20u);
        set_current_track(game, self, other);
        run_entries_matching_name(game, self, first_value, other, second_value);
    }
    reset_pending_object(game, self);
}

// run_all_track_entries(this, a, b): set_current_track(this, a, b), run_track_entry_for_mode(this, i, a, b) for each of the +0x10
// items, then reset_pending_object(this).
GT_FUNCTION(0x08AFA0F0u, run_all_track_entries, Void, (Game &game, Ptr<Object_088853F0_1> self, Ptr<Object_08AF7FF8_1> a, u32 b)) {
    {
        GT_FRAME(0x20u);
        set_current_track(game, self, a);
        for (u32 i = 0; i < u32(self->entry_count); ++i) run_track_entry_for_mode(game, self, i, a, b);
    }
    reset_pending_object(game, self);
}

// run_one_or_all_track_entries(this, i, a, b): run_all_track_entries(this, a, b) for a negative i, else set_current_track,
// run_track_entry_for_mode for item i and reset_pending_object.
GT_FUNCTION(0x08AFA170u, run_one_or_all_track_entries, Void, (Game &game, Ptr<Object_088853F0_1> self, u32 i, Ptr<Object_08AF7FF8_1> a, u32 b)) {
    if (static_cast<s32>(i) < 0) {
        run_all_track_entries(game, self, a, b);
        return;
    }
    {
        GT_FRAME(0x20u);
        (void)set_current_track(game, self, a);
        run_track_entry_for_mode(game, self, i, a, b);
    }
    reset_pending_object(game, self);
}

GT_FUNCTION(0x08AFA1FCu, func_08AFA1FC, Void, (Game &game, Ptr<Object_088853F0_1> first, u32 second)) {
    (void)first;
    (void)second;
    run_all_track_entries(game, first, first->track, second);
}

GT_FUNCTION(0x08AFA3E8u, func_08AFA3E8, Word, (Game &)) {
    return 0u;
}

// Stores the point at +0x20.
GT_FUNCTION(0x08AFA404u, func_08AFA404, Void, (Game &game, Ptr<Object_08AFA404> self, float x, float y)) {
    self->y = y;
    self->x = x;
}

GT_FUNCTION(0x08AFA478u, Class_08CD7738_draw_into_picture, Word, (Game &game, Ptr<Object_08AFA3F0> self)) {
    GT_FRAME(0x10u);
    return render::draw_into_picture(game, address_of(self->picture)) != 0u ? 1u : 0u;
}

// 0x08B52A48: 0x10-byte frame, ra spilled, `jal` to its own entry with a nop delay slot. Nothing can
// follow it; the reference loops here (the jal resolves to a label of the same function) until the
// guest stack runs out, which is what the jump models without exhausting the host stack.
// 0x08B52D24: the same frame and a jal to 0x08B52A48, which never returns; the epilogue's `jr ra`
// would hand the caller the callee's v0, exactly what the tail call does.
// 0x08AFA498 (self = object): 0x08B52A48(self + 0x2C); v0 = (0 < result) unsigned.
GT_FUNCTION(0x08AFA498u, Class_08CD7738_recurse_endlessly_on_member, Word, (Game &game, Ptr<Object_08AFA3F0> self)) {
    GT_FRAME(0x10u);
    const u32 answer = recurse_forever(game, address_of(self->picture));
    return answer != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AFA574u, func_08AFA574, Void, (Game &game, Ptr<Object_08AFA3F0>)) {
    func_08B52AF8(game);
}

GT_FUNCTION(0x08AFA588u, func_08AFA588, Word, (Game &game, Ptr<Object_08AFA3F0>)) {
    return func_08AFA3E8(game);
}

// Calls 08B52A64 on object+0x2C with a0; returns a0.
GT_FUNCTION(0x08AFA590u, Class_08CD7738_make_texture_of_picture, Word, (Game &game, Ptr<Object_08AFA3F0> self, Ptr<Object_08AFA590_1> object)) {
    GT_FRAME(0x10u);
    render::make_texture_of_picture(game, address_of(object->f2C), self);
    return self;
}

// call_virtual_with_zero(this) -> the virtual +0x38 (this, 0).
GT_FUNCTION(0x08AFA5C0u, call_virtual_with_zero, Word, (Game &game, Ptr<Object_08AFA5C0> self)) {
    GT_FRAME(0x10u);
    return call_pointer(game, word(game, self->picture[0u].f0 + 0x38u), {self, 0u}).v0;
}

// use_virtual_texture(this, -, x) -> render::use_texture(the virtual +0x40 (this, x)).
GT_FUNCTION(0x08AFA5E4u, use_virtual_texture, Word, (Game &game, Ptr<Object_08AFA5C0> self, u32, u32 a2)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = call_pointer(game, word(game, self->picture[0u].f0 + 0x40u), {self, a2}).v0;
    }
    return render::use_texture(game, result);
}

// use_picture_as_depth_2(this) -> whether render::use_textured_picture_as_depth(&this->range (+0x2C)) finds anything, after
// render::set_depth_range(this, x = +0x20, y = +0x24).
GT_FUNCTION(0x08AFA674u, use_picture_as_depth_2, Word, (Game &game, Ptr<Object_08AFA674> self)) {
    GT_FRAME(0x10u);
    (void)render::set_depth_range(game, self->near_depth, self->far_depth);
    return render::use_textured_picture_as_depth(game, address_of(self->depth_picture)) != 0u ? 1u : 0u;
}

// 0x08B52A48: 0x10-byte frame, ra spilled, `jal` to its own entry with a nop delay slot. Nothing can
// follow it; the reference loops here (the jal resolves to a label of the same function) until the
// guest stack runs out, which is what the jump models without exhausting the host stack.
// 0x08B52D24: the same frame and a jal to 0x08B52A48, which never returns; the epilogue's `jr ra`
// would hand the caller the callee's v0, exactly what the tail call does.
// 0x08AFA498 (self = object): 0x08B52A48(self + 0x2C); v0 = (0 < result) unsigned.
// 0x08AFA6AC: the same through 0x08B52D24.
GT_FUNCTION(0x08AFA6ACu, has_nonzero_recursion_result, Word, (Game &game, Ptr<Object_08AFA6AC> self)) {
    GT_FRAME(0x10u);
    const u32 answer = call_endless_recursion(game, address_of(self->f2C));
    return answer != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AFA788u, func_08AFA788, Word, (Game &game, Ptr<Object_08AFA788> self, u32 format)) {
    return render::set_textured_picture_format(game, address_of(self->picture), format);
}

// Copies 0x88 bytes from the data of the a1 object (virtual +0x40) to a0.
GT_FUNCTION(0x08AFA790u, copy_object_data, Word, (Game &game, Ptr<u8> to, Ptr<Object_08AFA790_1> source)) {
    GT_FRAME(0x10u);
    const u32 method = source->method_table->f40;
    const Ptr<u8> data = call_pointer(game, method, {source, 0u}).v0;
    gt_libc_memmove(game, to, data, 0x88u);
    return to;
}

GT_FUNCTION(0x08AFA7D8u, func_08AFA7D8, Void, (Game &game, u32)) {
    func_08B52D40(game);
}

// render::textured_picture_pixel on the picture at +0x2C.
GT_FUNCTION(0x08AFA7E0u, func_08AFA7E0, Word, (Game &game, Ptr<Object_08AFA7E0> self, u32 first, u32 second)) {
    return render::textured_picture_pixel(game, address_of(self->picture), first, second);
}

GT_FUNCTION(0x08AFA7E8u, Class_08CD7848_try_all_six_slots, Word, (Game &game, Ptr<Object_08AFA7E8> a0, u32 a1, u32 first, u32 second)) {
    u32 result = 0u;
    // True when all six slots accept the request; stops at the first refusal.
    GT_FRAME(0x20u);
    for (u32 slot = 0u; slot != 6u; ++slot) {
        if ((result = func_08B52D50(game)) == 0u) return result;
    }
    return 1u;
}

GT_FUNCTION(0x08AFA874u, func_08AFA874, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFA87Cu, func_08AFA87C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFA884u, func_08AFA884, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFA974u, Class_08CD78F8_describe_textured_picture, Void, (Game &game, Ptr<Object_08AFA88C> object, Ptr<Object_08AFA974_1> record)) {
    const u32 block = object + 0x2Cu;
    GT_FRAME(0x10u);
    render::set_textured_picture_area(game, block, object->f10, object->f14, object->f18, object->f1C);
    record->block = block;
    record->f4 = object->fD8;
    record->x = static_cast<float>(static_cast<s32>(object->x));
    record->f10 = static_cast<float>(static_cast<s32>(object->f8));
    record->f8 = object->fDC;
}

GT_FUNCTION(0x08AFA9F0u, func_08AFA9F0, Word, (Game &game, Ptr<Object_08AFA88C>)) {
    return func_08AFA3E8(game);
}

GT_FUNCTION(0x08AFAA04u, func_08AFAA04, Word, (Game &game)) {
    return g_08D472A4;
}

GT_FUNCTION(0x08AFAA1Cu, func_08AFAA1C, Word, (Game &game)) {
    return g_08D472A0;
}

// draw_into_sized_picture(this, key) -> whether key is in the range [+0x4, +0x8) (searched through the range
// object at +0x2C).
GT_FUNCTION(0x08AFAA28u, draw_into_sized_picture, Word, (Game &game, Ptr<Object_08AFAA28> self, u32 key)) {
    const Ptr<Object_08B5284C> range = address_of(self->picture);
    GT_FRAME(0x10u);
    (void)render::set_textured_picture_size(game, range, self->f4, self->height);
    return render::draw_into_textured_picture(game, range) != 0u ? 1u : 0u;
}

// apply_picture_size(this) -> this + 0x4C, after setting the range object at +0x2C to [+0x4, +0x8).
GT_FUNCTION(0x08AFAA78u, apply_picture_size, Word, (Game &game, Ptr<Object_08AFA5C0> self)) {
    GT_FRAME(0x10u);
    (void)render::set_textured_picture_size(game, self + 0x2Cu, self->picture[0u].f4, self->picture[0u].f8);
    return self + 0x4Cu;
}

// Object a0: calls 0x08B52CDC(this + 0x2C, word(+4), word(+8)) and then 0x08B52D50(this + 0x2C, a2, a3 & 0xFF, a4 = the
// caller's a2, 0); returns whether the second call returned non-zero.
GT_FUNCTION(0x08AFAAACu, set_textured_picture_size_and_test, Word, (Game &game, Ptr<Object_08AFAAAC> self, u32 a1, u32 fifth, u32 third)) {
    GT_FRAME(0x20u);
    const u32 member = self + 0x2Cu;
    render::set_textured_picture_size(game, member, self->width, self->height);
    const u32 result = func_08B52D50(game);
    return result != 0u ? 1u : 0u;
}

// 0x08AFAB1C: call 0x08B52CE4(this+0x2C, [this+0x10], [this+0x14], [this+0x18], [this+0x1C]), then
// v0 = (0x08B52CEC(this+0x2C, a2, a1) != 0).
GT_FUNCTION(0x08AFAB1Cu, draw_into_picture_area, Word, (Game &game, Ptr<Object_08AFAB1C> self, u32 a1, u32 a2)) {
    const Ptr<Object_08B5284C> inner = address_of(self->picture);
    GT_FRAME(0x10u);
    render::set_textured_picture_area(game, inner, self->area_x, self->f14, self->area_width, self->f1C);
    const u32 result = render::draw_into_textured_picture(game, inner);
    return result != 0u ? 1u : 0u;
}

// 0x08AFAB80: calls 0x08B52CDC(self+0x2C, self[4], self[8]), 0x08B52CE4(self+0x2C, self[0x10], self[0x14], self[0x18], self[0x1C]) and
// 0x08B52CEC(self+0x2C, a1, self[0xD4]); returns 1 when the last call's result is non-zero, else 0.
GT_FUNCTION(0x08AFAB80u, Class_08CD78A0_draw_into_sized_area, Word, (Game &game, Ptr<Object_08AFA874> self, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B5284C> part = address_of(self->part);
    render::set_textured_picture_size(game, part, self->width, self->height);
    render::set_textured_picture_area(game, part, self->area_first, self->area_second, self->area_third, self->area_fourth);
    const u32 last = render::draw_into_textured_picture(game, part);
    return last != 0u ? 1u : 0u;
}

// 0x08AFABF4: build a record at a1: pointer self + 0x2C, zeroes at +4/+8, and the integer interpretations of the
// words at self + 8/+4 (taken as ints, converted to float) at +0x10/+0x0C.
GT_FUNCTION(0x08AFABF4u, Class_08CD7738_describe_picture, Word, (Game &game, Ptr<Object_08AFA3F0> self, Ptr<Object_08AFABF4_1> out)) {
    out->picture = address_of(self->picture);
    const float upper_raw = self->upper_raw;
    const float lower_raw = self->lower_raw;
    out->f4 = 0u;
    const float upper_converted = static_cast<float>(static_cast<s32>(bits_of(upper_raw)));
    const float lower_converted = static_cast<float>(static_cast<s32>(bits_of(lower_raw)));
    out->f8 = 0u;
    out->upper = bits_of(upper_converted);
    out->lower = bits_of(lower_converted);
    return self + 0x2Cu;
}

// reset_and_free_textured_picture(this): reset_size(this), then render::free_textured_picture(this + 0x2C).
GT_FUNCTION(0x08AFAC7Cu, reset_and_free_textured_picture, Word, (Game &game, u32 self)) {
    {
        GT_FRAME(0x10u);
        (void)reset_size(game, pointer_cast<Object_08AFAC58>(Ptr<Object_08AFAC7C>(self)));
    }
    return render::free_textured_picture(game, self + 0x2Cu);
}

GT_FUNCTION(0x08AFB068u, Class_08CD7798_destroy_and_free, Void, (Game &game, Ptr<Object_08AFB068> self)) {
    self->method_table = methods_08CD7798;
    {
        GT_FRAME(0x10u);
        construct_base_with_reset_size(game, pointer_cast<Object_0886FA90>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AFB09Cu, Class_08CD7798_destroy, Word, (Game &game, Ptr<Object_08AFB068> self)) {
    self->method_table = methods_08CD7798;
    return construct_base_with_reset_size(game, pointer_cast<Object_0886FA90>(self));
}

GT_FUNCTION(0x08AFB0ACu, func_08AFB0AC, Word, (Game &game, Ptr<Object_08AFB068> self)) {
    self->method_table = methods_08CD7798;
    return construct_base_with_reset_size(game, pointer_cast<Object_0886FA90>(self));
}

// Class_08CD6C70_destroy_and_free with other constants:
GT_FUNCTION(0x08AFB0BCu, Class_08CD77F0_destroy_and_free, Void, (Game &game, Ptr<Object_08AFA5C0> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->picture[0u].f0 = methods_08CD77F0;
            reset_and_free_textured_picture(game, self);
            func_08AFB0AC(game, pointer_cast<Object_08AFB068>(self));
        }
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AFB0F8u, Class_08CD77F0_destroy, Word, (Game &game, Ptr<Object_08AFA5C0> self)) {
    self->picture[0u].f0 = methods_08CD77F0;
    {
        GT_FRAME(0x10u);
        reset_and_free_textured_picture(game, self);
    }
    return func_08AFB0AC(game, pointer_cast<Object_08AFB068>(self));
}

GT_FUNCTION(0x08AFB12Cu, func_08AFB12C, Word, (Game &game, Ptr<Object_08AFA5C0> self)) {
    self->picture[0u].f0 = methods_08CD77F0;
    {
        GT_FRAME(0x10u);
        reset_and_free_textured_picture(game, self);
    }
    return func_08AFB0AC(game, pointer_cast<Object_08AFB068>(self));
}

GT_FUNCTION(0x08AFB160u, Class_08CD78A0_destroy_and_free, Void, (Game &game, Ptr<Object_08AFA874> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CD78A0;
            reset_and_free_textured_picture(game, self);
            func_08AFB12C(game, pointer_cast<Object_08AFA5C0>(self));
        }
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AFB19Cu, Class_08CD78A0_destroy, Word, (Game &game, Ptr<Object_08AFA874> self)) {
    self->method_table = methods_08CD78A0;
    {
        GT_FRAME(0x10u);
        reset_and_free_textured_picture(game, self);
    }
    return func_08AFB12C(game, pointer_cast<Object_08AFA5C0>(self));
}

GT_FUNCTION(0x08AFB1D0u, func_08AFB1D0, Word, (Game &game, Ptr<Object_08AFA874> self)) {
    u32 argument_value;
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD78A0;
        reset_and_free_textured_picture(game, self);
        argument_value = false ? u32(self->width) : self + 0u;
    }
    return func_08AFB12C(game, pointer_cast<Object_08AFA5C0>(Ptr<Object_08AFA874>(argument_value)));
}

GT_FUNCTION(0x08AFB204u, Class_08CD7848_destroy_and_free, Void, (Game &game, Ptr<Object_08AFA7E8> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CD7848;
            reset_and_free_textured_picture(game, self);
            func_08AFB12C(game, pointer_cast<Object_08AFA5C0>(self));
        }
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AFB240u, Class_08CD7848_destroy, Word, (Game &game, Ptr<Object_08AFA7E8> self)) {
    self->method_table = methods_08CD7848;
    {
        GT_FRAME(0x10u);
        reset_and_free_textured_picture(game, self);
    }
    return func_08AFB12C(game, pointer_cast<Object_08AFA5C0>(self));
}

GT_FUNCTION(0x08AFB274u, func_08AFB274, Word, (Game &game, Ptr<Object_08AFA7E8> self)) {
    u32 argument_value;
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD7848;
        reset_and_free_textured_picture(game, self);
        argument_value = false ? u32(self->f4) : self + 0u;
    }
    return func_08AFB12C(game, pointer_cast<Object_08AFA5C0>(Ptr<Object_08AFA7E8>(argument_value)));
}

GT_FUNCTION(0x08AFB2E4u, Class_08CD76F8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    {
        GT_FRAME(0x10u);
        *self = methods_08CD76F8;
        reset_size(game, pointer_cast<Object_08AFAC58>(self));
        *self = methods_08CBF428;
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AFB39Cu, construct_with_textured_picture, Word, (Game &game, Ptr<Object_08AFA5C0> self, u32 argument_1, u32 argument_2, u32 argument_3, u32 argument_4, u32 argument_5)) {
    {
        GT_FRAME(0x20u);
        Class_08CD7798_construct_2(game, pointer_cast<Object_08AFB068>(self));
        self->picture[0u].f0 = methods_08CD77F0;
        render::reset_textured_picture(game, self + 0x2Cu);
    }
    return create_textured_picture(game, self, argument_1, argument_2, argument_3, argument_4, argument_5);
}

GT_FUNCTION(0x08AFB428u, construct_with_textured_picture_2, Word, (Game &game, Ptr<Object_08AFA5C0> self, u32 argument_1, u32 argument_2, u32 argument_3, u32 argument_4, u32 argument_5)) {
    {
        GT_FRAME(0x20u);
        Class_08CD7798_construct_2(game, pointer_cast<Object_08AFB068>(self));
        self->picture[0u].f0 = methods_08CD77F0;
        render::reset_textured_picture(game, self + 0x2Cu);
    }
    return create_textured_picture(game, self, argument_1, argument_2, argument_3, argument_4, argument_5);
}

GT_FUNCTION(0x08AFB4B4u, Class_08CD77F0_construct, Void, (Game &game, Ptr<Object_08AFA5C0> self)) {
    constexpr u32 kVtable77F0 = methods_08CD77F0;
    {
        GT_FRAME(0x10u);
        (void)Class_08CD7798_construct_2(game, pointer_cast<Object_08AFB068>(self));
    }
    self->picture[0u].f0 = kVtable77F0;
    render::reset_textured_picture(game, self + 0x2Cu);
}

// 0x08AFB64C: base constructor, vtable 0x08CD78A0 at +0, zero at +0xD4; v0 = the vtable.
GT_FUNCTION(0x08AFB64Cu, Class_08CD78A0_construct_3, Word, (Game &game, Ptr<Object_08AFA874> self)) {
    GT_FRAME(0x10u);
    Class_08CD77F0_construct_2(game, pointer_cast<Object_08AFA5C0>(self));
    self->method_table = methods_08CD78A0;
    self->part.f20.f88 = 0u;
    return methods_08CD78A0;
}

// 0x08AFB680: same body as 0x08AFB64C.
GT_FUNCTION(0x08AFB680u, Class_08CD78A0_construct_4, Word, (Game &game, Ptr<Object_08AFA874> self)) {
    GT_FRAME(0x10u);
    Class_08CD77F0_construct_2(game, pointer_cast<Object_08AFA5C0>(self));
    self->method_table = methods_08CD78A0;
    self->part.f20.f88 = 0u;
    return methods_08CD78A0;
}

// 0x08AFB7E4: base constructor, then vtable 0x08CD7848 at +0; v0 = the vtable.
GT_FUNCTION(0x08AFB7E4u, Class_08CD7848_construct, Word, (Game &game, Ptr<Object_08AFA7E8> self)) {
    GT_FRAME(0x10u);
    Class_08CD77F0_construct_2(game, pointer_cast<Object_08AFA5C0>(self));
    self->method_table = methods_08CD7848;
    return methods_08CD7848;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08AFB814 (a0 = object): the base constructor 0x08AFB4E8 runs, then the vtable 0x08CD7848 is stored at +0, which is
// also what v0 answers.
GT_FUNCTION(0x08AFB814u, Class_08CD7848_construct_2, Word, (Game &game, Ptr<Object_08AFA7E8> self)) {
    {
        GT_FRAME(0x10u);
        Class_08CD77F0_construct_2(game, pointer_cast<Object_08AFA5C0>(self));
    }
    self->method_table = methods_08CD7848;
    return methods_08CD7848;
}

// Constructor: two vtables, a factor of 1, zeroed fields, then the member at +0x2C.
GT_FUNCTION(0x08AFB844u, func_08AFB844, Void, (Game &game, Ptr<Object_08AFA3F0> self)) {
    self->depth_end = 1.0f;
    self->method_table = methods_08CD7738;
    self->f28 = methods_08CD777C;
    for (u32 offset = 4u; offset <= 0x20u; offset += 4u) put(game, self + offset, 0u);
    render::reset_picture(game, address_of(self->picture));
}

// func_08AFB844 with other constants:
GT_FUNCTION(0x08AFB894u, func_08AFB894, Void, (Game &game, Ptr<Object_08AFA3F0> self)) {
    self->depth_end = 1.0f;
    self->method_table = methods_08CD7738;
    self->f28 = methods_08CD777C;
    for (u32 offset = 4u; offset <= 0x20u; offset += 4u) put(game, self + offset, 0u);
    render::reset_picture(game, address_of(self->picture));
}

// Class_08CD7738_destroy with other constants:
GT_FUNCTION(0x08AFBA64u, func_08AFBA64, Word, (Game &game, Ptr<Object_08AFA3F0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD7738;
        self->f28 = methods_08CD777C;
        Class_08CD7738_reset_and_free_picture(game, self);
        self->f28 = methods_08CBF428;
    }
    return construct_base_with_reset_size(game, pointer_cast<Object_0886FA90>(self));
}

GT_FUNCTION(0x08AFBAB0u, Class_08CD7738_destroy, Word, (Game &game, Ptr<Object_08AFA3F0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD7738;
        self->f28 = methods_08CD777C;
        Class_08CD7738_reset_and_free_picture(game, self);
        self->f28 = methods_08CBF428;
    }
    return construct_base_with_reset_size(game, pointer_cast<Object_0886FA90>(self));
}

GT_FUNCTION(0x08AFBAFCu, Class_08CD7738_destroy_and_free, Void, (Game &game, Ptr<Object_08AFA3F0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD7738;
        self->f28 = methods_08CD777C;
        Class_08CD7738_reset_and_free_picture(game, self);
        self->f28 = methods_08CBF428;
        construct_base_with_reset_size(game, pointer_cast<Object_0886FA90>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AFBCC8u, func_08AFBCC8, Void, (Game &)) {
}

GT_FUNCTION(0x08AFBCD0u, func_08AFBCD0, Word, (Game &)) {
    return 1u;
}

// 0x08AFBCD8: two calls on this + 0x10 (the second gets a0 as the first left it), then the flag byte at +0x50 = 1; v0 = 1.
GT_FUNCTION(0x08AFBCD8u, save_matrix_and_load_identity, Word, (Game &game, Ptr<Object_08AFBCD8> self)) {
    GT_FRAME(0x10u);
    render::store_matrix(game, self + 0x10u);
    render::load_identity(game);
    self->identity_loaded = 1u;
    return 1u;
}

// 0x08AFBD10: 0x08B568DC(this + 0x10); then the byte at +0x50 is cleared; v0 is the callee's.
GT_FUNCTION(0x08AFBD10u, restore_matrix, Word, (Game &game, Ptr<Object_08AFBD10> self)) {
    GT_FRAME(0x10u);
    const u32 result = render::load_matrix(game, self + 0x10u);
    self->identity_loaded = static_cast<u8>(0u);
    return result;
}

GT_FUNCTION(0x08AFBD3Cu, func_08AFBD3C, Void, (Game &)) {
}

// Resets the state at 08D472AC for the request (1, 0xFFFF).
GT_FUNCTION(0x08AFBD44u, reset_state_on_request, Word, (Game &game, u32 kind, u32 priority)) {
    if (kind != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    g_08D472B8 = static_cast<u8>(kind);
    g_08D472AC = 0u;
    g_script_mode = 0u;
    g_08D472B4 = 0u;
    return 0xFFFFu;
}

GT_FUNCTION(0x08AFBD80u, func_08AFBD80, Void, (Game &)) {
}

GT_FUNCTION(0x08AFBD88u, func_08AFBD88, Void, (Game &)) {
}

GT_FUNCTION(0x08AFBD90u, func_08AFBD90, Void, (Game &)) {
}

// Forwards texture when enabled is set.
GT_FUNCTION(0x08AFBD98u, func_08AFBD98, Void, (Game &game, u32 enabled, Ptr<Object_08AF6CE0> texture)) {
    if (enabled != 0u) render::use_texture(game, texture);
}

// 0x08AFBDB0 (a0 = the owner: a count of 12-byte records at +0x16 and a table pointer at +0x1C, a1 = the first flag, a2 = the
// second): for each record, 0x08B35FD8 may claim it when a2 is set; otherwise 0x08AFC8C8 and 0x08AFC8B8 make an entry, and
// 0x08AFC8C0 gives its flag bytes at +0xD and +0xE (0x55/0x56 or 0x69/0x6A, by a1). Returns 0 after a non-empty table.
GT_FUNCTION(0x08AFBDB0u, set_named_entry_flags, Void, (Game &game, Ptr<Object_08AFBDB0> owner, u32 first_flag, Ptr<u8> second_flag)) {
    GT_FRAME(0x20u);
    u32 count = static_cast<u32>(owner->record_count);
    if (count != 0u) {
        u32 matched = 0u;
        u32 offset = 0u;
        do {
            const Ptr<Object_08AFBDB0_record> record = owner->f1C + offset;
            bool skip = false;
            if (second_flag != 0u) {
                const u32 claimed = gt_libc_strcmp(game, record->name, second_flag);
                if (claimed != 0u) skip = true;
            }
            if (!skip) {
                func_08AFC8C8(game);
                const Ptr<Object_08AFBDB0_entry> entry = func_08AFC8B8(game);
                if (entry != 0u) entry->flags = first_flag;
                if (first_flag != 0u) {
                    const Ptr<Object_08AFBDB0_a> a = func_08AFC8C0(game);
                    if (a != 0u) a->fE = 0x69u;
                    const Ptr<Object_08AFBDB0_b> b = func_08AFC8C0(game);
                    if (b != 0u) b->fE = 0x6Au;
                } else {
                    const Ptr<Object_08AFBDB0_a_v2> a = func_08AFC8C0(game);
                    if (a != 0u) a->fE = 0x55u;
                    const Ptr<Object_08AFBDB0_b_v2> b = func_08AFC8C0(game);
                    if (b != 0u) b->fE = 0x56u;
                }
                count = static_cast<u32>(owner->record_count);
            }
            matched += 1u;
            offset += 0xCu;
        } while (matched < (count & 0xFFFFu));
    }
}

// set_up_render_state(): GU setup — render::set_clear_depth(1.0), render::set_depth_written(1), states 106 and 112 off
// (render::enable), 111 and 0x8002 on (render::disable).
GT_FUNCTION(0x08AFBEF4u, set_up_render_state, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        (void)render::set_clear_depth(game, 1.0f);
        (void)render::set_depth_written(game, 1u);
        (void)render::enable(game, 106u);
        (void)render::enable(game, 112u);
        render::disable(game, 111u);
    }
    return render::disable(game, 0x8002u);
}

// disable_render_states(): render::disable for 120, 100, (render::set_depth_written(0)), 106, 112, 111, 0x8002 and 108.
GT_FUNCTION(0x08AFBF3Cu, disable_render_states, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        (void)render::disable(game, 120u);
        (void)render::disable(game, 100u);
        (void)render::set_depth_written(game, 0u);
        for (const u32 value : {106u, 112u, 111u, 0x8002u}) render::disable(game, value);
    }
    render::disable(game, 108u);
}

// the triple product: (a x b) . c
GT_FUNCTION(0x08AFBF8Cu, compute_triple_product, Float, (Game &game, Ptr<Vector3> a, Ptr<Vector3> b, Ptr<Vector3> c)) {
    const float ax = a->x, ay = a->y, az = a->z;
    const float bx = b->x, by = b->y, bz = b->z;
    const float cx = c->x, cy = c->y, cz = c->z;
    const float cross_y = az * bx - bz * ax;
    const float cross_x = ay * bz - az * by;
    const float cross_z = by * ax - ay * bx;
    return cross_x * cx + cross_y * cy + cross_z * cz;
}

} // namespace gt::game
