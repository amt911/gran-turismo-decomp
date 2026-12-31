// Functions that share the helpers of this file.
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/meshes.hpp"
#include "gt/render/pixels.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_shared(Game &game, u32 object) {
    if (!own_count_down(game, object + 4u)) return;
    call_virtual(game, object, 8u, {object});
    if (own_count_down(game, object + 8u)) call_virtual(game, object, 0xCu, {object});
}

void release_string(Game &game, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, release, {rep, frame_base});
}

void copy_words(Runtime &rt, u32 destination, u32 source, u32 count) {
    for (u32 index = 0u; index < count; ++index) put(rt, destination + index * 4u, word(rt, source + index * 4u));
}

u32 call_virtual_v1(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    u32 answer = 0u;
    u32 method_address = 0u;
    low_word_before(game, word(game, object)); answer = word(game, object);
    method_address = word(game, answer + slot);
    return call_address(game, method_address, arguments).v0;
}

u32 checked(Game &game, u32 object, u32 message) {
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

u32 return_to_class(Game &game, u32 key, u32 item, u32 key_slot) {
    u32 result = 0u;
    const u32 context = get_size_class_pools(game); result = context;
    put(game, key_slot, key);
    u32 record = word(game, context + 0x34u);
    if (record == 0u || word(game, record + 0x10u) != key) {
        const u32 found = find_upper_bound(game, word(game, context + 0x24u), word(game, context + 0x28u), key_slot, 0x08BB1B40u); result = found;
        record = word(game, found);
        put(game, context + 0x34u, record);
    }
    if (item != 0u) {
        const u32 head = word(game, record + 0xCu);
        const u32 count = word(game, record + 0x1Cu) - 1u;
        put(game, record + 0x1Cu, count);
        put(game, item, head);
        put(game, record + 0xCu, item);
        return count;
    }
    return result;
}

} // namespace

// update_controller_with_scale(self, scale): with A = self->+0x58, when A's half +0x26 has bit 0 and the slot object
// A->+(0x14 + (1 - A->+0x25) * 8) has bit 0 in its word +0x18: A->+0x24 loses bit 16 and, when that slot's object has bit 1 in
// +0x18, the slot pair (+4 object, +8 shared control block) is cleared and its block released; otherwise release_shared_blocks(self)
// flips the byte A->+0x25 and Class_08CD65C0_construct(tmp, object->+8, self, 0x50) builds a new handle pair: self->+0x50 takes the
// pointer, self->+0x54 the shared block (use count raised, old block released, the temporary's reference released), then
// slot 8(self->+0x50, 0) and create_objects_from_entries(self). Then decrement_count_atomically(self->+0x60) (after those paths); func_0886BAEC and func_0886B120
// on self->+0x60 end it when non-zero, func_0887D38C(self) when zero; with scale > 0 the object self->+0x50 gets
// slot 0x34 and slot 0x38(0.0) when its slot 0x1C holds, else slot 0x38(scale x 60.0).
GT_FUNCTION(0x0887D990u, update_controller_with_scale, Void, (Game &game, Ptr<Object_0887D38C> self, float scale)) {
    Ptr<Object_0886A9E0_table> inner = 0u;
    GT_FRAME(0x40u);
    const Ptr<Object_08BA3B84> area = pointer_cast<Object_08BA3B84>(self->slot.target);
    bool through_release = false;
    if ((u16_at(game, area + 0x26u) & 1u) != 0u) {
        const Ptr<Object_0887D990_current> current = area->slots[1u - u8_at(game, area + 0x25u)].f0;
        if (current != 0u && (current->flags & 1u) != 0u) {
            area->flags &= ~0x10000u;
            const Ptr<Object_08BA3B84> area_again = pointer_cast<Object_08BA3B84>(self->slot.target);
            const Ptr<Object_0887D990_chosen> chosen = area_again->slots[1u - u8_at(game, area_again + 0x25u)].f0;
            through_release = true;
            if (chosen != 0u && ((chosen->flags >> 1) & 1u) != 0u) {
                const u32 slot = area_again + 0x10u + ((1u - u8_at(game, area_again + 0x25u)) << 3);
                const u32 block = word(game, slot + 8u);
                put(game, slot + 4u, 0u);
                put(game, slot + 8u, 0u);
                if (block != 0u) release_shared(game, block);
            } else {
                release_shared_blocks(game, self);
                const Ptr<Object_08BA3B84> swapped = pointer_cast<Object_08BA3B84>(self->slot.target);
                put8(game, swapped + 0x25u, 1u - u8_at(game, swapped + 0x25u));
                const Ptr<Object_08BA3B84> flipped = pointer_cast<Object_08BA3B84>(self->slot.target);
                const Ptr<Object_0887D990_entry> entry = flipped->slots[u8_at(game, flipped + 0x25u)].f0;
                const Ptr<Object_08AC1E18_1> source = entry != 0u ? Ptr<Object_08AC1E18_1>(entry->source) : nullptr;
                Class_08CD65C0_construct(game, frame.at(0u), source, self, 0x50u);
                const Ptr<Object_0886A9E0_1> pointer = word(game, frame.at(0u));
                Ptr<Object_0887D3BC_block> fresh = word(game, frame.at(4u));
                self->f50 = pointer;
                if (fresh != self->block) {
                    if (fresh != 0u) {
                        Ptr<Object_0886A9E0_table> address = address_of(fresh->f4);
                        address->counter += 1u;
                        inner = address;
                    }
                    const Ptr<Object_0887D3BC_block> old = self->block;
                    if (old != 0u) release_shared(game, old);
                    self->block = fresh;
                    fresh = word(game, frame.at(4u));
                }
                if (fresh != 0u) release_shared(game, fresh);
                const Ptr<Object_0886A9E0_1> handle = self->f50;
                if (handle != 0u) call_virtual(game, handle, 8u, {handle, 0u});
                create_objects_from_entries(game, self);
            }
        }
    }
    if (through_release) decrement_count_atomically(game, self->f60);
    if (func_0886BAEC(game, pointer_cast<Object_0886B120>(self->f60)) != 0u) return;
    if (func_0886B120(game, pointer_cast<Object_0886B120>(self->f60)) != 0u) return;
    if (func_0887D38C(game, self) == 0u) return;
    if (scale <= 0.0f) return;
    Ptr<Object_0886A9E0_1> object = self->f50;
    if (call_virtual(game, object, 0x1Cu, {object}).v0 != 0u) {
        object = self->f50;
        call_virtual(game, object, 0x34u, {object});
        object = self->f50;
        inner = object->table;
        const u32 answer = word(game, inner + 0x38u);
        call_pointer(game, answer, {object}, {0.0f});
    } else {
        object = self->f50;
        inner = object->table;
        const u32 answer_2 = word(game, inner + 0x38u);
        call_pointer(game, answer_2, {object}, {hot::psp_mul(scale, std::bit_cast<float>(0x42700000u))});
    }
}

// render_view(self, a, object): a display-list set-up. reset_track_state(*self, a, 0, a3), call_both_sources(*self), set_up_render_state(), then a run of graphics
// state calls (render::enable / render::disable / render::set_ambient / render::set_material_from_vertex / render::set_depth_written / render::set_colour_written / render::set_alpha_test_scaled /
// render::set_blend / render::set_depth_test / render::set_separate_specular / render::set_morph / render::set_clear_depth with fixed constants) and render::set_clear_colour with
// the three floats get_three_floats_2(self->+0x20) fills. A frame record {0x08CD71A8, view, 0, scale y, scale x, ...} is built (the
// view is self->+0x44 when self->+0x5C is set; when call_child_virtual(0x08CE9F74) holds and (float)(owner->+0xF0) x 1e-6 is
// below 0.0171 the flag byte 0x08CDD7F0 toggles and the scales are 0.5 / (float)(*a->+0x18 / +0x1C) or 0, the view
// becoming the record). `object`, when given and a view exists, gets virtual slot 0x30(view). func_08AF1254 binds the view
// to self->+0x20 and a second record to self->+0x10; the view's slots 8 and 0xC fill matrices copied by copy_matrix4_vfpu to self + 0x60 /
// + 0xA0; self->+0x34 goes to both through func_08AF1274; the rest is more state calls, slot 0 of *(self->+0x20) and
// func_08AF484C on both records with their vtable word reset to 0x08CD7310.
GT_FUNCTION(0x0890B92Cu, render_view, Word, (Game &game, Ptr<Object_08869D04_1> self, Ptr<Object_0890B92C_1> second, u32 object)) {
    GT_FRAME(0xE0u);
    const Ptr<Object_0890B92C_target_slot> target_slot = address_of(self->target_slot);
    u32 view = 0u;
    reset_track_state(game, self->root, second, 0u);
    call_both_sources(game, pointer_cast<Object_08AF2864>(self->root));
    set_up_render_state(game);
    render::enable(game, 0x77u);
    render::enable(game, 0x69u);
    render::disable(game, 0x65u);
    render::disable(game, 0x66u);
    render::disable(game, 0x67u);
    render::disable(game, 0x68u);
    render::enable(game, 0x64u);
    render::set_ambient(game, 0u, 0xFFFFFFFFu);
    render::set_material_from_vertex(game, 1u, 2u);
    render::enable(game, 0x78u);
    render::disable(game, 0x8002u);
    render::disable(game, 0x6Fu);
    render::disable(game, 2u);
    render::enable(game, 0x70u);
    render::set_depth_written(game, 1u);
    render::set_colour_written(game, 1u, 1u, 1u, 1u);
    render::set_alpha_test_scaled(game, 6u, std::bit_cast<float>(0x3E008081u));
    render::set_blend(game, 0x400u, 0x306u, 0x307u);
    render::set_depth_test(game, 5u);
    render::set_separate_specular(game, 3u, 0u);
    render::set_morph(game, 1.0f);
    render::set_clear_depth(game, 1.0f);
    get_three_floats_2(game, target_slot->f0, frame.at(0xCu));
    render::set_clear_colour(game, float_at(game, frame.at(0xCu)), float_at(game, frame.at(0x10u)), float_at(game, frame.at(0x14u)), 0.0f);
    if (self->entry_count != 0u) view = self->entries[0u].f0;
    const u32 record = frame.at(0x18u);
    put(game, record, methods_08CD71A8);
    put(game, record + 4u, view);
    for (u32 offset = 8u; offset <= 0x18u; offset += 4u) put(game, record + offset, 0u);
    Ptr<Object_0890B92C_owner> owner = g_global_manager;
    if (call_child_virtual(game, pointer_cast<Object_08BDADF8>(&g_view_object)) != 0u) {
        const float ratio = hot::psp_mul(static_cast<float>(signed_of(owner->fF0)), std::bit_cast<float>(0x358637BDu));
        if (!(std::bit_cast<float>(0x3C8CA11Cu) <= ratio)) {
            const u32 toggled = (g_render_view_toggle ^ 1u) != 0u ? 1u : 0u;
            g_render_view_toggle = toggled;
            float scale_x = 0.0f;
            float scale_y = 0.0f;
            if (toggled != 0u) {
                const Ptr<Object_0890B92C_size> size = second->size;
                const float half = 0.5f;
                const float height = static_cast<float>(signed_of(size->height));
                const float width = static_cast<float>(signed_of(size->width));
                scale_y = half / height;
                scale_x = half / width;
            }
            put_float(game, record + 0xCu, scale_x);
            put_float(game, record + 0x10u, scale_y);
            view = record;
        }
    }
    if (object != 0u && view != 0u) {
        call_virtual(game, object, 0x30u, {object, view});
        view = object;
    }
    func_08AF1254(game, target_slot->f0, view);
    GT_LOCAL(u32[3], pass, 0u);
    pass[0] = methods_08CD7240;
    pass[1] = view;
    pass[2] = 0u;
    func_08AF1254(game, self->channels, address_of(pass[0]));
    if (view != 0u) {
        call_virtual_v1(game, view, 8u, {frame.at(0x80u), view});
        copy_matrix4_vfpu(game, self + 0x60u, frame.at(0x80u));
        call_virtual(game, view, 0xCu, {frame.at(0x40u), view});
        copy_matrix4_vfpu(game, self + 0xA0u, frame.at(0x40u));
    }
    const Ptr<Object_08AF1274_1> shared = self->shared;
    func_08AF1274(game, target_slot->f0, shared);
    func_08AF1274(game, self->channels, shared);
    render::set_front_face(game, 0u);
    render::set_culled_side(game, 2u);
    const Ptr<Object_08AF11A0> pipeline = target_slot->f0;
    call_virtual(game, pipeline, 0u, {pipeline, self->root});
    render::leave_switches(game, 0x481u);
    disable_render_states(game);
    render::disable(game, 2u);
    render::disable(game, 0x6Cu);
    pass[0] = methods_08CD7310;
    func_08AF484C(game, &pass[0]);
    put(game, record, methods_08CD7310);
    return func_08AF484C(game, record);
}

// mScrollClip_reload_and_reset_scroll_clip(self): mComposite_set_owner_and_reload_object(self); the object self->+0x154 (when set) is released (gt_core_object_release_weak) and cleared with
// self->+0x130; Holder_make_empty(slot) / Symbol_from_text(name, 0x08CA4408) / lookup_named_value_by_key(self, slot, name) fill a frame value
// and self->+0x130 takes the one mComposite_holder_from makes from it, its flag word +0xE0 getting bit 0x02000000. The two vector
// triples at self->+0x158 and +0x164 are emptied (func_08BF0F4C on the range, free_memory on the block) and self->+0x170 /
// +0x174 cleared; self->+0x12C bit 2 is cleared and bits 3-4 set to 2, self->+0x178 = 1.0, +0x17C = 0, and lookup_named_value_by_key(self,
// self + 0x180, name 0x08CA4410) runs. The chain self->+0x90, +0x54, ... is searched for an entry gt_game_isInstanceOf accepts whose
// name string (+0x78) equals the string 0x08CA4420; its holder goes through func_089D8A68 to self->+0x184. Last, the object
// self->+0x184 gets virtual slot 0x198, self->+0x188 = its float +0x9C and slot 0x1B8.
GT_FUNCTION(0x08998838u, mScrollClip_reload_and_reset_scroll_clip, Word, (Game &game, Ptr<Object_089699D8> self, u32 a1)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_08A69B3C, local_10, 0x10u);
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    constexpr u32 kStringFree = 0x08B8542Cu;
    mComposite_set_owner_and_reload_object(game, pointer_cast<Object_08A02110>(self), a1);
    GT_LOCAL(u32[3], slot, 0x1Cu);
    GT_LOCAL(Object_08A69B3C, name, 0x18u);
    if (self->source.f4 != 0u) gt_core_object_release_weak(game, self->source.f4);
    self->source.f4 = 0u;
    self->scrollbar = 0u;
    Holder_make_empty(game, address_of(slot[0]));
    Symbol_from_text(game, &name, text_08CA4408);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), address_of(slot[0]), address_of(name));
    Symbol_release(game, &name.symbol);
    if (slot[0] != 0u) {
        GT_LOCAL(u32, made, 0x14u);
        mComposite_holder_from(game, address_of(made), address_of(slot[0]));
        self->scrollbar = made;
        gt_core_holder_destroy(game, &made);
    }
    const Ptr<Object_08997D38_answer> flagged = self->scrollbar;
    if (flagged != 0u) flagged->fE0 |= 0x02000000u;
    const u32 triple = frame.at(0x28u);
    u32 source = self + 0x150u;
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 begin = word(game, source + 8u);
        const u32 end = word(game, source + 0xCu);
        const u32 capacity = word(game, source + 0x10u);
        put(game, triple, begin);
        put(game, triple + 4u, end);
        put(game, source + 8u, 0u);
        put(game, source + 0xCu, 0u);
        put(game, source + 0x10u, 0u);
        source += 0xCu;
        put(game, frame.at(0x30u), capacity);
        func_08BF0F4C(game, begin, end);
        const u32 block = word(game, triple);
        if (block != 0u) free_memory(game, block);
        put(game, self + 0x170u + index * 4u, 0u);
    }
    const u32 mode = self->f12C & ~4u;
    self->follow_path_position = 1.0f;
    self->f12C = (mode & ~0x18u) | 0x10u;
    self->f17C = 0u;
    Symbol_from_text(game, &local_10, text_08CA4410);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), self + 0x180u, address_of(local_10));
    Symbol_release(game, &local_10.symbol);
    const Ptr<u32> slot_target = self + 0x184u;
    Ptr<Object_08998838_entry> entry = self->entry;
    while (entry != 0u) {
        const u32 kind = mInterpolator_the_class(game);
        if (gt_game_isInstanceOf(game, entry, kind) != 0u) {
            String_from_text(game, frame.at(4u), text_08CA4420, frame.at(1u));
            const Ptr<Object_08838DA8_1> text = word(game, frame.at(4u));
            const u32 entry_length = word(game, entry->f78 - 0xCu);
            const u32 text_length = word(game, text - 0xCu);
            slot[1] = entry_length;
            slot[2] = text_length;
            u32 difference = entry_length - text_length;
            const u32 common = text_length < entry_length ? text_length : entry_length;
            const u32 order = gt_libc_memcmp(game, entry->f78, text, common);
            if (order != 0u) difference = order;
            release_string(game, frame.at(4u), kEmptyString, kStringFree, frame.at(0u));
            if (difference == 0u) {
                local_8 = entry;
                func_089D8A68(game, frame.at(0xCu), address_of(local_8));
                {
                    u32 temporary = frame.at(0xCu);
                    if (slot_target != temporary) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot_target), word(game, temporary));
                    gt_core_holder_destroy(game, temporary);
                }
                break;
            }
        }
        entry = entry->next;
    }
    const Ptr<Object_0881B068> object = *slot_target;
    if (object != 0u) {
        call_virtual(game, object, 0x198u, {object});
        const Ptr<Object_0881B068> holder = *slot_target;
        checked(game, holder, text_08CA43F8);
        const Ptr<Object_0881B068> again = holder == 0u ? Ptr<Object_0881B068>(*slot_target) : holder;
        self->f188 = holder->f9C;
        checked(game, again, text_08CA43F8);
        call_virtual(game, again, 0x1B8u, {again});
    }
    return gt_core_holder_destroy(game, &slot[0]);
}

// mMovieFace_dispatch_pending_movie_events(self, target): nothing (returns the byte) when the byte self->+0x2AC is set. Under the lock at self + 0x2B0
// (gt_libc_page_heap_heap_lock / gt_libc_page_heap_heap_unlock): with o = self->+0x264 (virtual slot 0x20 first): when self->+0x2A8 >= 0 and o's slot
// 0x4C equals it, a string made by String_from_text from self + 0x268 goes through ArrayObject_make / add_new_script_event(tmp,
// target, self, str, obj) / func_089A9324(target, tmp), the temporaries are destroyed and self->+0x2A8 = -1. Then if o's
// slot 0x48 is non-zero the same with the string 0x08CA5F04 (checking byte self->+0x242 afterwards); if that byte is clear
// and o's slot 0x44 is non-zero the same with the string 0x08CA5F14.
GT_FUNCTION(0x089C06C0u, mMovieFace_dispatch_pending_movie_events, Word, (Game &game, Ptr<Object_089BE884> self, Ptr<Object_08809BB0_1> target)) {
    GT_FRAME(0x50u);
    const u32 flag = u8_at(game, self + 0x2ACu);
    if (flag != 0u) {
        return flag;
    }
    const Ptr<Object_08ACD7F4_1> lock = self + 0x2B0u;
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    constexpr u32 kStringFree = 0x08B8542Cu;
    const auto emit = [&](u32 text, u32 object, u32 temporary, u32 source, u32 construct_frame,
                          u32 release_frame) {
        String_from_text(game, frame.at(text), source, frame.at(construct_frame));
        ArrayObject_make(game, frame.at(object), 0u);
        add_new_script_event(game, frame.at(temporary), target, self, frame.at(text), frame.at(object));
        func_089A9324(game, target, frame.at(temporary));
        gt_core_holder_destroy(game, frame.at(temporary));
        gt_core_holder_destroy(game, frame.at(object));
        release_string(game, frame.at(text), kEmptyString, kStringFree, frame.at(release_frame));
    };
    const auto holder = [&]() { return checked(game, word(game, self + 0x264u), text_08CA5EA4); };
    gt_libc_page_heap_heap_lock(game, lock);
    do {
        u32 object = word(game, self + 0x264u);
        if (object == 0u) break;
        call_virtual_v1(game, object, 0x20u, {object});
        if (signed_of(word(game, self + 0x2A8u)) >= 0) {
            object = holder();
            if (call_virtual(game, object, 0x4Cu, {object}).v0 == word(game, self + 0x2A8u)) {
                emit(0x24u, 0x20u, 0x28u, self + 0x268u, 5u, 2u);
                put(game, self + 0x2A8u, 0xFFFFFFFFu);
            }
        }
        object = holder();
        if (call_virtual(game, object, 0x48u, {object}).v0 != 0u) emit(0x18u, 0x14u, 0x1Cu, text_08CA5F04, 4u, 1u);
        const u32 flag_byte = u8_at(game, self + 0x242u);
        if (flag_byte != 0u) break;
        object = holder();
        if (call_virtual(game, object, 0x44u, {object}).v0 == 0u) break;
        emit(0xCu, 8u, 0x10u, text_08CA5F14, 3u, 0u);
    } while (false);
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Class_08CCFCB0_read_record_list_property(self, target): with n = self->+8 > 0: a block of n 32-byte elements (gt_libc_memalign(16, bytes)) is filled with
// a template {1.0, 1.0, 1.0, 1.0, -1} by fill_32byte_vec4_records; for each element target's virtual slot 8 gets a frame record {0x08CCE190,
// empty string, -1, element} (its string released after, the record's vtable word set to 0x08CCD990); then construct_from_record_range_2 /
// assign_element_vector_and_word(self->+0xC, .) / destroy_range_and_free consume the range, which is destroyed (func_08BE5888) and freed
// (gt_libc_free). With n <= 0: the strings String_copy(self + 4) and String_from_text(0x08CA86A0) are compared by length and
// gt_libc_memcmp (a non-zero difference ends it); equal ones ask read_and_store_token(target, empty string) twice and, when that
// answers 0x102, run func_089FB374 / assign_element_vector_and_word / destroy_range_and_free on self->+0xC; then skip_brace_block(target, 1).
GT_FUNCTION(0x089FB5B4u, Class_08CCFCB0_read_record_list_property, Void, (Game &game, Ptr<Object_089FB5B4> self, Ptr<Object_08970758_1> target)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(u32[3], local_18, 0x18u);
    GT_LOCAL(Object_089F7BD4_1, local_24, 0x24u);
    GT_LOCAL(Object_089F7BD4_1, local_34, 0x34u);
    GT_LOCAL(u32, local_44, 0x44u);
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    constexpr u32 kStringFree = 0x08B8542Cu;
    put(game, frame.at(0x80u), self);
    const u32 count = self->count;
    if (signed_of(count) > 0) {
        const u32 bytes = count << 5;
        local_18[0] = 0u;
        local_18[1] = 0u;
        local_18[2] = 0u;
        const Ptr<Object_08BE6028> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
        local_18[2] = block + bytes;
        put(game, frame.at(0x70u), 0xFFFFFFFFu);
        local_18[0] = block;
        local_18[1] = block;
        for (const u32 offset : {0x60u, 0x6Cu, 0x68u, 0x64u}) put_float(game, frame.at(offset), 1.0f);
        fill_32byte_vec4_records(game, block, count, frame.at(0x60u));
        local_18[1] = bytes + local_18[0];
        for (u32 index = 0u; index != count;) {
            const Ptr<Object_089FB5B4_vtable> vtable = target->method_table;
            put(game, frame.at(0x50u), local_18[0] + (index << 5));
            put(game, frame.at(0x4Cu), 0xFFFFFFFFu);
            local_44 = methods_08CCE190;
            put(game, frame.at(0x48u), kEmptyString + 0xCu);
            ++index;
            const u32 answer = vtable->read_method;
            call_pointer(game, answer, {target, address_of(local_44), methods_08CCE190, vtable});
            local_44 = methods_08CCD990;
            release_string(game, frame.at(0x48u), kEmptyString, kStringFree, frame.at(5u));
        }
        const Ptr<Object_089F9B34> holder = self->elements;
        construct_from_record_range_2(game, pointer_cast<Object_089F9D80>(&local_34), pointer_cast<Object_089FA398_1>(&local_18[0]));
        assign_element_vector_and_word(game, holder, &local_34);
        destroy_range_and_free(game, pointer_cast<Object_089F9B34>(&local_34));
        func_08BE5888(game, local_18[0], local_18[1]);
        const u32 old = local_18[0];
        if (old != 0u) gt_libc_free(game, old);
        return;
    }
    String_copy(game, frame.at(0xCu), address_of(self->text));
    String_from_text(game, frame.at(8u), text_08CA86A0, frame.at(3u));
    const Ptr<Object_08838DA8_1> left = word(game, frame.at(0xCu));
    const Ptr<Object_08838DA8_1> right = word(game, frame.at(8u));
    const u32 left_length = word(game, left - 0xCu);
    const u32 right_length = word(game, right - 0xCu);
    put(game, frame.at(0x10u), left_length);
    put(game, frame.at(0x14u), right_length);
    u32 difference = left_length - right_length;
    const u32 common = right_length < left_length ? right_length : left_length;
    const u32 order = gt_libc_memcmp(game, left, right, common);
    if (order != 0u) difference = order;
    release_string(game, frame.at(8u), kEmptyString, kStringFree, frame.at(2u));
    release_string(game, frame.at(0xCu), kEmptyString, kStringFree, frame.at(1u));
    if (difference != 0u) return;
    local_18[0] = kEmptyString + 0xCu;
    read_and_store_token(game, target, pointer_cast<Object_089868A8_1>(&local_18[0]));
    if (read_and_store_token(game, target, pointer_cast<Object_089868A8_1>(&local_18[0])) == 0x102u) {
        const Ptr<Object_089F9B34> holder = self->elements;
        func_089FB374(game, pointer_cast<Object_089FB25C>(&local_24), address_of(local_18[0]));
        assign_element_vector_and_word(game, holder, &local_24);
        destroy_range_and_free(game, pointer_cast<Object_089F9B34>(&local_24));
    }
    skip_brace_block(game, target, 1u);
    release_string(game, address_of(local_18[0]), kEmptyString, kStringFree, frame.at(0u));
}

// MDomNode_addAttribute(a0, key, count, args): nothing when count <= 0. With count 1: mDomNode_holder_from(tmp1, key) gives a target
// (checked), args[0]'s virtual slot 0xC fills tmp2, func_08A40C14(tmp3, 0x08CF6ED8) a constant, set_or_erase_entry(target, tmp2,
// tmp3) takes them. With count >= 2: when gt_game_isInstanceOf(args[1], mDomNode_the_class()) holds, the same with tmp3 made from slot
// 0xC of args[1] by mDomNode_holder_from (via the address args + 4); otherwise both args[0] and args[1] fill a pair of temporaries
// for add_attribute(target, tmp_a, tmp_b). Temporaries are destroyed or released (strings) on the way out.
GT_FUNCTION(0x08A43398u, MDomNode_addAttribute, Void, (Game &game, u32, u32 key, u32 count, Ptr<Object_08A43398_3> args)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    if (signed_of(count) <= 0) return;
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    constexpr u32 kStringFree = 0x08B8542Cu;
    const auto target_of = [&](Ptr<u32> slot) {
        mDomNode_holder_from(game, slot, key);
        return checked(game, *slot, text_08CADBFC);
    };
    const auto fill_from_first = [&](u32 destination) {
        const u32 object = checked(game, args->f0, text_08CADB98);
        call_virtual_v1(game, object, 0xCu, {destination, object});
    };
    if (signed_of(count) < 2) {
        const Ptr<Object_08A430A8> target = target_of(&local_C);
        fill_from_first(address_of(local_8));
        func_08A40C14(game, &local_4, &g_empty_holder);
        set_or_erase_entry(game, target, &local_8, &local_4);
        gt_core_holder_destroy(game, &local_4);
        release_string(game, address_of(local_8), kEmptyString, kStringFree, frame.at(0u));
        gt_core_holder_destroy(game, &local_C);
        return;
    }
    const u32 second = checked(game, args->f4, text_08CADB98);
    const u32 selector = mDomNode_the_class(game);
    if (gt_game_isInstanceOf(game, second, selector) != 0u) {
        GT_LOCAL(u32, temporary, 0x24u);
        const Ptr<Object_08A430A8> target = target_of(&temporary);
        fill_from_first(address_of(local_20));
        mDomNode_holder_from(game, &local_1C, args + 4u);
        set_or_erase_entry(game, target, &local_20, &local_1C);
        gt_core_holder_destroy(game, &local_1C);
        release_string(game, address_of(local_20), kEmptyString, kStringFree, frame.at(3u));
        gt_core_holder_destroy(game, &temporary);
        return;
    }
    GT_LOCAL(u32, temporary, 0x18u);
    const Ptr<Object_08A43288> target = target_of(&temporary);
    fill_from_first(address_of(local_14));
    const u32 other = checked(game, args->f4, text_08CADB98);
    call_virtual(game, other, 0xCu, {address_of(local_10), other});
    add_attribute(game, target, &local_14, &local_10);
    release_string(game, address_of(local_10), kEmptyString, kStringFree, frame.at(2u));
    release_string(game, address_of(local_14), kEmptyString, kStringFree, frame.at(1u));
    gt_core_holder_destroy(game, &temporary);
}

// release_node_chain(holder): the recursive release of a chain of use-counted nodes (word +0 the next node, +0xC a payload block,
// +0x10 the use count). A null node or one whose count stays above 0 ends it (v0 = that count). On reaching 0 the
// payload goes back to the size-class 4 pool, the payload word is cleared, and the same is done for the next node and the
// one after it; for the third, release_node_chain recurses on it first. The nodes themselves then go back to the size-class
// 0x14 pool (the third, the second, the first), each through get_size_class_pools's table (see return_to_class).
GT_FUNCTION(0x08BB1FF0u, release_node_chain, Void, (Game &game, Ptr<Object_08BB1FF0> holder)) {
    GT_FRAME(0x30u);
    const u32 key_slot = frame.at(0u);
    const Ptr<Object_08BB1FF0_node> node = holder->node;
    if (node == 0u) return;
    const u32 uses = node->f10 - 1u;
    node->f10 = uses;
    if (uses != 0u) {
        return;
    }
    return_to_class(game, 4u, node->fC, key_slot);
    const Ptr<Object_08BB1FF0_second> second = node->next;
    node->fC = 0u;
    if (second != 0u) {
        const u32 second_uses = second->f10 - 1u;
        second->f10 = second_uses;
        if (second_uses == 0u) {
            return_to_class(game, 4u, second->fC, key_slot);
            const Ptr<Object_08BB1FF0_third> third = second->next;
            second->fC = 0u;
            if (third != 0u) {
                const u32 third_uses = third->f10 - 1u;
                third->f10 = third_uses;
                if (third_uses == 0u) {
                    return_to_class(game, 4u, third->fC, key_slot);
                    third->fC = 0u;
                    release_node_chain(game, pointer_cast<Object_08BB1FF0>(third));
                    return_to_class(game, 0x14u, third, key_slot);
                }
            }
            return_to_class(game, 0x14u, second, key_slot);
        }
    }
    return_to_class(game, 0x14u, node, key_slot);
}

// insert_record_into_vector(vector, position, value): the libstdc++ vector<44-byte element>::_M_insert_aux. With room: the last
// element is copied one past the end (unless the end is null), the end moves, `value` is copied to a frame temporary
// (frame +4..+0x2C), the elements between `position` and the old last are copied backwards one at a time and the temporary
// goes to `position` (v0 = the temporary's last word). Full: a block of twice the size in elements (one at least; 44 x count bytes,
// -4 on overflow; throw_length_error(0x08CA9B68) at 0x05D1745D elements) from allocate_memory(bytes, 4) takes the prefix
// (copy_44_byte_record_range), a copy of the value and the tail (copy_44_byte_record_range); the old range is destroyed (func_08C15E7C) and freed
// (free_memory) and begin / end / capacity updated (v0 = block + bytes).
GT_FUNCTION(0x08C160CCu, insert_record_into_vector, Void, (Game &game, Ptr<Object_08A15F08_1> vector, Ptr<Object_08A15800_1> position, u32 value)) {
    GT_FRAME(0x50u);
    constexpr u32 kElementWords = 11u;
    constexpr u32 kInverse = 0xBA2E8BA3u;
    const Ptr<Object_08A15800_1> end = vector->end;
    if (end != vector->capacity) {
        if (end != 0u) copy_words(game, end, end - 0x2Cu, kElementWords);
        const Ptr<Object_08A15800_1> old_end = vector->end;
        const u32 last = old_end - 0x2Cu;
        const u32 count = static_cast<u32>(signed_of(last - position) >> 2) * kInverse;
        vector->end = old_end + 0x2Cu;
        const u32 temporary = frame.at(4u);
        copy_words(game, temporary, value, kElementWords);
        if (signed_of(count) > 0) {
            u32 destination = last;
            u32 source = old_end - 0x58u;
            for (u32 index = 0u; index != count; ++index) {
                copy_words(game, destination, source, kElementWords);
                destination -= 0x2Cu;
                source -= 0x2Cu;
            }
        }
        copy_words(game, position, temporary, kElementWords);
        return;
    }
    const Ptr<Object_08A15800_1> begin = vector->begin;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * kInverse;
    if (size == 0x05D1745Du) throw_length_error(game, text_08CA9B68);
    u32 grown = 1u;
    if (size != 0u) grown = size * 2u;
    u32 bytes = 0xFFFFFFFCu;
    if (size == 0u || !(grown < size)) bytes = grown * 44u;
    const Ptr<Object_08A15800_1> block = allocate_memory(game, bytes, 4u);
    const Ptr<Object_08C160CC_prefix_end> prefix_end = copy_44_byte_record_range(game, pointer_cast<Object_08C15FE4>(vector->begin), position, pointer_cast<Object_08C15FE4_2>(block));
    if (prefix_end != 0u) copy_words(game, prefix_end, value, kElementWords);
    const Ptr<Object_08A15800_1> new_end = copy_44_byte_record_range(game, pointer_cast<Object_08C15FE4>(position), vector->end, address_of(prefix_end->record));
    func_08C15E7C(game, vector->begin, vector->end);
    const Ptr<Object_08A15800_1> old = vector->begin;
    if (old != 0u) free_memory(game, old);
    vector->capacity = block + bytes;
    vector->end = new_end;
    vector->begin = block;
}

// Class_08CD2CA0_import_module_or_build_error(a0, key): a value object (Holder_copy_3(tmp, func_08A6158C(key)), checked) is turned into a string by its virtual
// slot 0xC; every '\\' in that string becomes '/' (each access first making the shared string unique with String_leak_hard
// when its count is >= 0). Then import_module_into_object(func_08A61624(key), string): when it answers non-zero that is all.
// Otherwise a message string is assembled: acquire_initialized_instance / get_second_member_after_lock_2 / func_08A7C0F0 / hArray_new_object / lookup_named_value_by_key build
// a list object, String_append_text appends the literal 0x08CB0370 (19 bytes), the path string (append_byte_string_in_place), the literal
// 0x08CB0384 (26) and, when the list holds elements, 0x08CB03A0 (4) and for each element the literal 0x08CB03A8 (1)
// followed by that element's virtual slot 0xC string (appended with gt_libc_strlen as its length). Strings and value
// objects are released/destroyed on the way out.
GT_FUNCTION(0x08C227FCu, Class_08CD2CA0_import_module_or_build_error, Word, (Game &game, u32, Ptr<Object_08A61584> key)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_14, 0x14u);
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    constexpr u32 kStringFree = 0x08B8542Cu;
    GT_LOCAL(u32, path, 0x10u);
    const Ptr<u32> lookup = func_08A6158C(game, key);
    Holder_copy_3(game, address_of(local_C), lookup);
    const u32 source = checked(game, local_C, text_08CB0284);
    call_virtual_v1(game, source, 0xCu, {address_of(path), source});
    if (word(game, path - 0xCu) != 0u) {
        u32 index = 0u;
        for (;;) {
            u32 text = path;
            if (!(signed_of(word(game, text - 4u)) < 0)) {
                String_leak_hard(game, &path);
                text = path;
            }
            u32 length;
            if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, text + index)))) == 0x5Cu) {
                if (!(signed_of(word(game, text - 4u)) < 0)) {
                    String_leak_hard(game, &path);
                    text = path;
                }
                put8(game, text + index, 0x2Fu);
                length = word(game, path - 0xCu);
            } else {
                length = word(game, text - 0xCu);
            }
            ++index;
            if (!(index < length)) break;
        }
    }
    const u32 resolved = func_08A61624(game, key);
    if (import_module_into_object(game, resolved, address_of(path)) == 0u) {
        GT_LOCAL(u32, holder, 8u);
        acquire_initialized_instance(game, address_of(holder));
        const u32 holder_object = checked(game, holder, text_08CB0368);
        const u32 built = get_second_member_after_lock_2(game, holder_object);
        func_08A7C0F0(game, &local_14, built);
        gt_core_holder_destroy(game, &holder);
        GT_LOCAL(u32, list_slot, 0x18u);
        hArray_new_object(game, &list_slot);
        const u32 owner = checked(game, local_14, text_08CB02AC);
        lookup_named_value_by_key(game, owner, address_of(list_slot), table_module_value);
        const u32 message = frame.at(0x1Cu);
        put(game, message, kEmptyString + 0xCu);
        String_append_text(game, message, text_08CB0370, 0x13u);
        append_byte_string_in_place(game, message, pointer_cast<Object_08B89054_1>(&path));
        String_append_text(game, message, text_08CB0384, 0x1Au);
        const Ptr<Object_08C227FC_list> list = checked(game, list_slot, text_08CB0294);
        const u32 count = static_cast<u32>(signed_of(list->end - list->begin) >> 2);
        if (signed_of(count) > 0) {
            String_append_text(game, message, text_08CB03A0, 4u);
            GT_LOCAL(u32, piece, 4u);
            for (u32 index = 0u; index != count;) {
                String_append_text(game, message, table_module_import_error_text, 1u);
                const u32 element = checked(game, word(game, word(game, list_slot + 0x14u) + index * 4u), text_08CB0284);
                ++index;
                call_virtual(game, element, 0xCu, {address_of(piece), element});
                const Ptr<u8> text = piece;
                const u32 text_length = gt_libc_strlen(game, text);
                String_append_text(game, message, text, text_length);
                release_string(game, address_of(piece), kEmptyString, kStringFree, frame.at(2u));
            }
        }
        release_string(game, message, kEmptyString, kStringFree, frame.at(1u));
        gt_core_holder_destroy(game, &list_slot);
        gt_core_holder_destroy(game, &local_14);
    }
    release_string(game, address_of(path), kEmptyString, kStringFree, frame.at(0u));
    return gt_core_holder_destroy(game, &local_C);
}

} // namespace gt::game
