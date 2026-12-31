// Functions from 08C0C000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C0C010u, get_fade_actor_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_fade_actor_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_fade_actor_property_map_is_ready)) != 0u) {
            g_08D76F2C = &g_08D76F20;
            g_08D76F30 = 0u;
            g_08D76F20 = 0u;
            g_fade_actor_map_root = 0u;
            g_08D76F28 = &g_08D76F20;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_fade_actor_property_map_is_ready));
            (void)libc_atexit(game, 0x089F6EE0u);
        }
    }
    return &g_fade_actor_property_map;
}

GT_FUNCTION(0x08C0C090u, func_08C0C090, Word, (Game &game, u32 self)) {
    return mFadeActor_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C098u, func_08C0C098, Word, (Game &game, Ptr<Object_08BEB08C> self)) {
    self->method_table = methods_08CBE980;
    return func_08A982D4(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C0C0A8u, Class_08CCFC48_destroy_and_free, Void, (Game &game, Ptr<Object_08BEB08C> self)) {
    self->method_table = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

// func_XXXXXXXX (call with pair): see call_with_pair.
GT_FUNCTION(0x08C0C1ECu, register_fade_actor_property, Word, (Game &game, Ptr<Object_08808D54> destination, u32 first, u32 second, Ptr<Object_08C0C1EC_3> pair)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C0C0E4_2, local_0, 0u);
    GT_LOCAL(Object_08C0C0E4_4, local_8, 8u);
    const u32 pair_second = pair->f4;
    const u32 pair_first = pair->f0;
    const u32 method_second = g_08C8DA00;
    const u32 method_first = method_08C8D9FC[0u];
    local_8.f4 = pair_second;
    local_8.f0 = pair_first;
    local_0.f0 = method_first;
    local_0.f4 = method_second;
    return build_fade_actor_property_node(game, destination, first, &local_0, second, &local_8);
}

GT_FUNCTION(0x08C0C238u, func_08C0C238, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0C248u, Class_08CCFBB8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

// Class_08CCFC90_destroy(this): vtable 0x08CCFC90, destroy_range_and_free(this + 48), destroy_range_and_free(this + 32), then func_089D6684(this) (tail call).
GT_FUNCTION(0x08C0C284u, Class_08CCFC90_destroy, Word, (Game &game, Ptr<Object_089F7908> self)) {
    self->method_table = methods_08CCFC90;
    {
        GT_FRAME(0x10u);
        (void)destroy_range_and_free(game, self + 48u);
        (void)destroy_range_and_free(game, self + 32u);
    }
    return func_089D6684(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C0C30Cu, func_08C0C30C, Word, (Game &game, Ptr<Object_08C0C30C> node)) {
    if (node != 0u) {
        node->next = g_08D76F48;
        g_08D76F48 = node;
    }
    return g_08D76F48;
}

// mFaceColorInterpolator_call_member for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0C328u, func_08C0C328, Word, (Game &game, u32 subobject, Ptr<Object_089F78CC_1> pointer, u32 argument_value)) {
    return mFaceColorInterpolator_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0C330u, func_08C0C330, Void, (Game &game, Ptr<Object_08C0C30C> self, u32 value, Ptr<Object_08C0C330_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    func_08C0C30C(game, self);
}

GT_FUNCTION(0x08C0C34Cu, func_08C0C34C, Word, (Game &game, Ptr<Object_08C0C34C> node)) {
    if (node != 0u) {
        node->next = g_08D76F4C;
        g_08D76F4C = node;
    }
    return g_08D76F4C;
}

GT_FUNCTION(0x08C0C368u, func_08C0C368, Word, (Game &game, Ptr<Object_08C0C34C> self, u32 value, Ptr<Object_08C0C368_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return func_08C0C34C(game, self);
}

// ---- 0x08C0C384: 0x089FA280(&local, src); 0x089FA8B4(this, &local); 0x089F9B74(&local); v0 = this. ----
GT_FUNCTION(0x08C0C384u, build_color_array_from_copy, Void, (Game &game, u32 self, Ptr<Object_089F9B34> src)) {
    GT_FRAME(0x20u);
    copy_color_array_storage(game, frame.at(0u), src);
    build_color_array(game, self, frame.at(0u));
    destroy_range_and_free(game, frame.at(0u));
}

// 0x08C0C3C4 / 0x08C31850 / 0x08C319D8 / 0x08C32AD4 / 0x08C33F1C: one call on this, v0 = this.
GT_FUNCTION(0x08C0C3C4u, construct_from_color, Void, (Game &game, Ptr<Object_089F9D80> self, Ptr<Object_089FA424_1> holder)) {
    {
        GT_FRAME(0x10u);
        construct_from_color_values(game, self, holder);
    }
}

GT_FUNCTION(0x08C0C3ECu, func_08C0C3EC, Word, (Game &)) {
    return data_08C8DA5C;
}

GT_FUNCTION(0x08C0C3F8u, func_08C0C3F8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0C400u, func_08C0C400, Word, (Game &)) {
    return data_08C8DA5C;
}

GT_FUNCTION(0x08C0C40Cu, func_08C0C40C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0C5F8u, func_08C0C5F8, DoubleWord, (Game &game, Ptr<Object_08C0C5F8> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C0C640u, mFaceColorInterpolator_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mFaceColorInterpolator_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C648u, mFaceColorInterpolator_destroy_from_part, Word, (Game &game, u32 self)) {
    return mFaceColorInterpolator_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C758u, func_08C0C758, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C0C758_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8DAB4;
    const u32 static_lo = method_08C8DAB0[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C0C650(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C0C7A0u, get_static_map_names_tree, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_static_map_names_tree_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_static_map_names_tree_is_ready)) != 0u) {
            g_08D76F60 = &g_08D76F54;
            g_08D76F64 = 0u;
            g_08D76F54 = 0u;
            g_static_names_tree_root = 0u;
            g_08D76F5C = &g_08D76F54;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_map_names_tree_is_ready));
            (void)libc_atexit(game, 0x089F89C4u);
        }
    }
    return &g_static_map_names_tree;
}

GT_FUNCTION(0x08C0C820u, get_face_color_interpolator_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_face_color_interpolator_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_face_color_interpolator_property_map_is_ready)) != 0u) {
            g_08D76F78 = &g_08D76F6C;
            g_08D76F7C = 0u;
            g_08D76F6C = 0u;
            g_face_color_interpolator_root = 0u;
            g_08D76F74 = &g_08D76F6C;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_face_color_interpolator_property_map_is_ready));
            (void)libc_atexit(game, 0x089F89D4u);
        }
    }
    return &g_face_color_interpolator_map;
}

GT_FUNCTION(0x08C0C8A0u, func_08C0C8A0, Word, (Game &game, u32 self)) {
    return mFaceColorInterpolator_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C8A8u, func_08C0C8A8, Word, (Game &game, Ptr<Object_08C0C3EC> self)) {
    self->method_table = methods_08CD4580;
    return func_08A8036C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C0C8B8u, Class_08CCFD40_destroy, Void, (Game &game, Ptr<Object_08C0C3EC> self)) {
    self->method_table = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C0C9FCu, register_property_with_pair, Word, (Game &game, Ptr<Object_08808D54> owner, u32 text, Ptr<Object_08C0C9FC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C0C8F4_2, local_0, 0u);
    GT_LOCAL(Object_08C0C8F4_3, local_8, 8u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8DABC;
    const u32 static_lo = method_08C8DAB8[0u];
    local_8.f4 = arg_hi;
    local_8.f0 = arg_lo;
    local_0.f0 = static_lo;
    local_0.f4 = static_hi;
    return func_08C0C8F4(game, owner, text, &local_0, &local_8);
}

GT_FUNCTION(0x08C0CA44u, func_08C0CA44, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C0CA54u, Class_08CCFCF8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C0CB80u, Class_08CCFCC8_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08C0CBE4: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0CBE4u, Class_08CCFCC8_destroy_and_delete, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08BE9A88> self = value;
        const u32 characters = self->text;
        const u32 header = characters - 0xCu;
        self->method_table = methods_08CCD990;
        if (header != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, header);
        }
        operator_delete(game, self);
    }
}

GT_FUNCTION(0x08C0CC58u, Class_08CCFCE0_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08C0CCBC: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0CCBCu, Class_08CCFCE0_destroy_and_delete, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08BE9A88> self = value;
        const u32 characters = self->text;
        const u32 header = characters - 0xCu;
        self->method_table = methods_08CCD990;
        if (header != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, header);
        }
        operator_delete(game, self);
    }
}

GT_FUNCTION(0x08C0CD30u, Class_08CCFCB0_destroy, Void, (Game &game, Ptr<Object_089FB5B4> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08C0CD94: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0CD94u, Class_08CCFCB0_destroy_and_delete, Void, (Game &game, Ptr<Object_089FB5B4> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_089FB5B4> self = value;
        const u32 characters = self->text;
        const u32 header = characters - 0xCu;
        self->method_table = methods_08CCD990;
        if (header != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, header);
        }
        operator_delete(game, self);
    }
}

// assign_face_color_interpolator_vector(self, other): the assignment of a vector {begin, end, capacity} of 0x40-byte elements, built like vector_assign (assign_30byte_vector_from_other) but with the element count = byte length >> 6 and copy_element_0x40 as the element copy: other == self does nothing. room < count: block = allocate_memory(count << 6, 4), copy_entry_range_4(other.begin, other.end, block, sp) copies into it, destroy_face_color_interpolator_elements(self.begin, self.end, sp + 3) destroys the old ones,
// a non-null old block is freed with free_memory(begin, ((capacity - begin) >> 6) << 6, 4) and self = {block, block + bytes, block + bytes}. Otherwise size = (end - begin) >> 6: size >= count copies `count` elements and destroys the rest with destroy_64_byte_elements(begin + count * 0x40, end, sp + 2); size < count copies `size` and copy_entry_range_4(other.begin + (self length & ~63), other.end, self.end, sp + 1) constructs the remaining ones.
// self.end = self.begin + count * 0x40 in the last two cases. v0 = self.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (other != self) {`; `if (old_block != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old_block, units << 6, 4u});`; `if (!(size < count)) {`; `if (signed_of(count) > 0) {`; `for (u32 i = 0u; i != count; ++i, dest += 0x40u, other_begin += 0x40u) copy_element_0x40(r`; `(void)call_set(rt, ctx, 0x08BE5988u, {dest, signed_of(count) > 0 ? word(rt, self + 4u) : end, frame.`; `if (signed_of(size) > 0) {`; `for (u32 i = 0u; i != size; ++i, dest += 0x40u, other_begin += 0x40u) copy_element_0x40(rt`
GT_FUNCTION(0x08C0CECCu, assign_face_color_interpolator_vector, Word, (Game &game, Ptr<Object_08BE5A78> self, Ptr<Object_08BE5A78> other)) {
    GT_FRAME(0x30u);
    if (other != self) {
        Ptr<Object_089F7908> other_end = pointer_cast<Object_089F7908>(other->end);
        Ptr<Object_08C0CECC_other_begin> other_begin = pointer_cast<Object_08C0CECC_other_begin>(other->begin);
        const Ptr<Object_08C0CE08_2> begin = pointer_cast<Object_08C0CE08_2>(self->begin);
        u32 count = static_cast<u32>(signed_of(other_end - other_begin) >> 6);
        const u32 room = static_cast<u32>(signed_of(self->capacity - begin) >> 6);
        u32 used;
        if (room < count) {
            const u32 bytes = count << 6;
            const Ptr<Object_08C0CE08_2> block = allocate_memory(game, bytes, 4u);
            copy_entry_range_4(game, address_of(other_begin->entries[0u]), other_end, block);
            destroy_face_color_interpolator_elements(game, pointer_cast<Object_08BE5B74>(self->begin), self->end, frame.at(3u));
            const Ptr<Object_08C0CE08_2> old_block = pointer_cast<Object_08C0CE08_2>(self->begin);
            if (old_block != 0u) (void)free_memory(game, old_block);
            self->capacity = block + bytes;
            self->begin = pointer_cast<Object_089A0774>(block);  // the delay slot of the j
            used = bytes;
        } else {
            const Ptr<Object_089F7908> end = pointer_cast<Object_089F7908>(self->end);
            const u32 size = static_cast<u32>(signed_of(end - begin) >> 6);
            if (!(size < count)) {
                u32 dest = begin;
                if (signed_of(count) > 0) {
                    for (u32 i = 0u; i != count; ++i, dest += 0x40u, ++other_begin) {
                        const u32 w8 = other_begin->entries[0u].f8;
                        const u32 wc = other_begin->entries[0u].fC;
                        const u32 w10 = other_begin->entries[0u].f10;
                        const u32 w14 = other_begin->entries[0u].f14;
                        const u32 w18 = other_begin->entries[0u].f18;
                        const u32 w1c = other_begin->entries[0u].f1C;
                        const u32 w4 = other_begin->entries[0u].f4;
                        put(game, dest + 8u, w8);
                        put(game, dest + 0xCu, wc);
                        put(game, dest + 0x10u, w10);
                        put(game, dest + 0x14u, w14);
                        put(game, dest + 0x18u, w18);
                        put(game, dest + 0x1Cu, w1c);
                        put(game, dest + 4u, w4);  // the delay slot of the first jal
                        assign_element_vector_and_word(game, dest + 0x20u, address_of(other_begin->entries[0u].f20));
                        assign_element_vector_and_word(game, dest + 0x30u, address_of(other_begin->entries[0u].f30));
                    }
                }
                destroy_64_byte_elements(game, dest, signed_of(count) > 0 ? u32(self->end) : end.address, frame.at(2u));
            } else {
                u32 dest = begin;
                if (signed_of(size) > 0) {
                    for (u32 i = 0u; i != size; ++i, dest += 0x40u, ++other_begin) {
                        const u32 w8 = other_begin->entries[0u].f8;
                        const u32 wc = other_begin->entries[0u].fC;
                        const u32 w10 = other_begin->entries[0u].f10;
                        const u32 w14 = other_begin->entries[0u].f14;
                        const u32 w18 = other_begin->entries[0u].f18;
                        const u32 w1c = other_begin->entries[0u].f1C;
                        const u32 w4 = other_begin->entries[0u].f4;
                        put(game, dest + 8u, w8);
                        put(game, dest + 0xCu, wc);
                        put(game, dest + 0x10u, w10);
                        put(game, dest + 0x14u, w14);
                        put(game, dest + 0x18u, w18);
                        put(game, dest + 0x1Cu, w1c);
                        put(game, dest + 4u, w4);  // the delay slot of the first jal
                        assign_element_vector_and_word(game, dest + 0x20u, address_of(other_begin->entries[0u].f20));
                        assign_element_vector_and_word(game, dest + 0x30u, address_of(other_begin->entries[0u].f30));
                    }
                    other_begin = pointer_cast<Object_08C0CECC_other_begin>(other->begin);
                    other_end = pointer_cast<Object_089F7908>(other->end);
                }
                const Ptr<Object_089F7908> this_end = pointer_cast<Object_089F7908>(self->end);
                const u32 done_bytes = (this_end - self->begin) & ~63u;
                copy_entry_range_4(game, other_begin + done_bytes, other_end, pointer_cast<Object_08C0CE08_2>(this_end));
            }
            used = count << 6;
        }
        self->end = self->begin + used;
    }
    return self;
}

// copy_20_byte_record_range(first, last, dest) -> dest after the copy: for each 32-byte element, copy_vec4_over_default_2(dest, element) and dest[+16] = element[+16] (a null dest skipped).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null dest (skipped; the source and the destination still advance).
GT_FUNCTION(0x08C0D7F8u, copy_20_byte_record_range, Word, (Game &game, Ptr<Object_08C0D7F8> source, u32 last, Ptr<Object_08BE6028> destination)) {
    GT_FRAME(0x20u);
    if (source != last) {
        do {
            const Ptr<Object_08C0D7F8> current = source;
            ++source;
            if (destination != 0u) {
                (void)copy_vec4_over_default_2(game, destination, current);
                const u32 answer = current->f10;
                destination->entries[0u].f10 = answer;
            }
            ++destination;
        } while (source != last);
    }
    return destination;
}

GT_FUNCTION(0x08C0D870u, func_08C0D870, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

GT_FUNCTION(0x08C0DC90u, destroy_replaced_12_byte_elements, Void, (Game &game, Ptr<Object_08C0DC90> value, u32 range_end)) {
    GT_FRAME(0x20u);
    {
        Ptr<Object_08C0DC90> cursor = value;
        const u32 last = range_end;
        while (cursor != last) {
            func_08BE5888(game, cursor->f0, cursor->f4);
            const u32 member = cursor->f0;
            ++cursor;
            if (member != 0u) gt_libc_free(game, member);
        }
    }
}

GT_FUNCTION(0x08C0DCF0u, destroy_erased_12_byte_elements, Void, (Game &game, Ptr<Object_08C0DCF0> value, Ptr<Object_08C0DCF0> range_end)) {
    GT_FRAME(0x20u);
    {
        Ptr<Object_08C0DCF0> cursor = value;
        const Ptr<Object_08C0DCF0> last = range_end;
        while (cursor != last) {
            func_08BE5888(game, cursor->f0, cursor->f4);
            const u32 member = cursor->f0;
            ++cursor;
            if (member != 0u) gt_libc_free(game, member);
        }
    }
}

// Inserts `count` copies of the element range `elements` at `position` of a container of 12-byte elements
// {block at +0, end of the used part at +4, end of the block at +8}. A full block is replaced by a larger one;
// otherwise the range is copied to a temporary on the frame and the tail is shifted up to make room.
GT_FUNCTION(0x08C0E874u, insert_12_byte_element_copies, Void, (Game &game, Ptr<Object_08C0E874> container, Ptr<Object_08C0DCF0> position, u32 count, Ptr<Object_08C0E1AC_2> elements)) {
    constexpr u32 element_estimate = 0xAAAAAAABu;  // the compiler's multiply for a division by 12
    GT_FRAME(0x60u);
    put(game, frame.at(0x20u), count);  // the original reads the count back from here after its calls
    if (count == 0u) return;
    const u32 room = static_cast<u32>(static_cast<s32>(container->capacity_end - container->end) >> 2) * element_estimate;
    if (room < count) {
        const u32 used = static_cast<u32>(static_cast<s32>(container->end - container->begin) >> 2) * element_estimate;
        put(game, frame.at(0xCu), used);
        if (0x15555555u - used < count) throw_length_error(game, text_08CA8644);
        const u32 grow = word(game, frame.at(used < count ? 0x20u : 0xCu));
        const u32 total = used + grow;
        const u32 bytes = total < used ? 0xFFFFFFFCu : total * 12u;
        const Ptr<Object_08C0DCF0> block = allocate_memory(game, bytes, 4u);
        const Ptr<Object_08C0DCF0> inserted = copy_construct_buffers_2(game, container->begin, position, block);
        fill_construct_blocks(game, inserted, word(game, frame.at(0x20u)), elements);
        const Ptr<Object_08C0DCF0> new_end = copy_construct_buffers_2(game, position, container->end, word(game, frame.at(0x20u)) * 12u + inserted);
        destroy_replaced_12_byte_elements(game, pointer_cast<Object_08C0DC90>(container->begin), container->end);
        const Ptr<Object_08C0DCF0> old_block = container->begin;
        if (old_block != 0u) {
            container->capacity_end;  // the size of the old block, which the release does not read
            free_memory(game, old_block);
        }
        container->capacity_end = block + bytes;
        container->end = new_end;
        container->begin = block;
        return;
    }
    const u32 range_begin = elements->f0;
    const u32 range_size = (elements->range_end - range_begin) & ~0x1Fu;
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    const Ptr<Object_08BE6028> copy = static_cast<u32>(gt_libc_memalign(game, 0x10u, range_size));
    put(game, frame.at(0x18u), copy + range_size);
    put(game, frame.at(0x10u), copy);
    put(game, frame.at(0x14u), copy);
    const u32 copy_end = copy_20_byte_record_range(game, elements->f0, elements->range_end, copy);
    put(game, frame.at(0x14u), copy_end);
    const Ptr<Object_08C0DCF0> end = container->end;
    const u32 shifted = static_cast<u32>(static_cast<s32>(end - position) >> 2);
    const u32 after = shifted * element_estimate;
    const u32 wanted = word(game, frame.at(0x20u));
    if (wanted < after) {
        copy_construct_buffers(game, end - wanted * 12u, end, end);
        u32 added = word(game, frame.at(0x20u));
        const u32 moved = end - added * 12u;
        const u32 steps = static_cast<u32>(static_cast<s32>(moved - position) >> 2) * element_estimate;
        container->end = container->end + added * 12u;
        if (static_cast<s32>(steps) > 0) {
            u32 source = end - 0xCu;
            u32 target = moved - 0xCu;
            for (u32 done = 0u;;) {
                if (source != target) assign_element_vector(game, source, target);
                if (++done == steps) break;
                source -= 0xCu;
                target -= 0xCu;
            }
            added = word(game, frame.at(0x20u));
        }
        fill_vector_range(game, position, position + added * 12u, frame.at(0x10u));
    } else {
        const u32 range = frame.at(0x10u);
        fill_construct_blocks_2(game, end, wanted - after, range);
        const Ptr<Object_08C0DCF0> filled = container->end + (word(game, frame.at(0x20u)) - after) * 12u;
        container->end = filled;
        copy_construct_buffers_3(game, position, end, filled);
        container->end = container->end + (shifted << 2);
        fill_vector_range(game, position, end, range);
    }
    const u32 copy_block = word(game, frame.at(0x10u));
    func_08BE5888(game, copy_block, word(game, frame.at(0x14u)));
    if (word(game, frame.at(0x10u)) != 0u) gt_libc_free(game, word(game, frame.at(0x10u)));
}

// 0x08C0EBC0 (a0 = container with its end pointer at +4, a1 = destination, a2 = source): copies the range
// [a2, word(a0+4)) in 12-byte elements, each through 0x08C0E654 when destination and source differ, appends through
// 0x08C0DCF0 and shrinks the container's size by the copied byte count with the low two bits cleared.
// v0 = a1, v1 = the new size.
GT_FUNCTION(0x08C0EBC0u, erase_12_byte_element_range, Void, (Game &game, Ptr<Object_08C0E874> self, Ptr<Object_08C0DCF0> destination, u32 source)) {
    GT_FRAME(0x40u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((self->end - source)) >> 2) * 0xAAAAAAABu);
    Ptr<Object_08C0DCF0> out = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i < count; ++i) {
            if (out != from) assign_element_vector(game, out, from);
            from += 0xCu;
            ++out;
        }
    }
    destroy_erased_12_byte_elements(game, out, self->end);
    const Ptr<Object_08C0DCF0> size = self->end;
    const Ptr<Object_08C0DCF0> new_size = size - ((source - destination) & ~3u);
    self->end = new_size;
}

GT_FUNCTION(0x08C0EC9Cu, mFBox_destroy_from_part, Word, (Game &game, u32 self)) {
    return mFBox_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECA4u, mFBox_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mFBox_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECACu, func_08C0ECAC, Word, (Game &game, Ptr<Object_08C0ECAC> node)) {
    if (node != 0u) {
        node->fC = g_08D76F88;
        g_08D76F88 = node;
    }
    return g_08D76F88;
}

// mExternalNode_call_member for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0ECC8u, func_08C0ECC8, Word, (Game &game, u32 subobject, Ptr<Object_089FC908_1> pointer, u32 argument_value)) {
    return mExternalNode_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0ECD0u, func_08C0ECD0, Word, (Game &game, Ptr<Object_08C0ECAC> self, u32 name, Ptr<Object_08C0ECD0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->name = name;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    return func_08C0ECAC(game, self);
}

GT_FUNCTION(0x08C0ECECu, mExternalNode_destroy_from_part, Word, (Game &game, u32 self)) {
    return mExternalNode_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECF4u, mExternalNode_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mExternalNode_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECFCu, get_external_node_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_external_node_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_external_node_property_map_is_ready)) != 0u) {
            g_08D76F9C = &g_08D76F90;
            g_08D76FA0 = 0u;
            g_08D76F90 = 0u;
            g_external_node_map_root = 0u;
            g_08D76F98 = &g_08D76F90;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_external_node_property_map_is_ready));
            (void)libc_atexit(game, 0x089FD3E4u);
        }
    }
    return &g_external_node_property_map;
}

GT_FUNCTION(0x08C0ED7Cu, func_08C0ED7C, Word, (Game &game, u32 self)) {
    return mExternalNode_property_map(game, self + 0xFFFFFFC8u);
}

// insert_new_node_before(list, pos, x): a 12-byte node (allocate_memory(12, 4)) whose holder at +8 is set by func_089FDAC8(node + 8, x) (skipped when
// node + 8 is 0), linked before `pos` (ListNode_hook(node, pos)); v0 = the node.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): node + 8 == 0 (the holder set is skipped).
GT_FUNCTION(0x08C0ED84u, insert_new_node_before, Void, (Game &game, Ptr<Object_089FD5AC>, Ptr<Object_089613A8> pos, Ptr<u32> x)) {
    GT_FRAME(0x10u);
    const u32 node = allocate_memory(game, 12u, 4u);
    if (node + 8u != 0u) (void)func_089FDAC8(game, node + 8u, x);
    (void)ListNode_hook(game, pointer_cast<Object_089613A8>(Ptr<Object_08C0ED84_node>(node)), pos);
}

GT_FUNCTION(0x08C0EE44u, func_08C0EE44, Word, (Game &)) {
    return data_08C8DB34;
}

GT_FUNCTION(0x08C0EE50u, func_08C0EE50, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C0EE58u, func_08C0EE58, Word, (Game &game, Ptr<Object_08C0ECAC> node)) {
    if (node != 0u) {
        node->fC = g_08D76FB0;
        g_08D76FB0 = node;
    }
    return g_08D76FB0;
}

// mDBox_call_member for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0EE74u, func_08C0EE74, Word, (Game &game, u32 subobject, Ptr<Object_089FE4F8_1> pointer, u32 argument_value)) {
    return mDBox_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0EE7Cu, func_08C0EE7C, Word, (Game &game, Ptr<Object_08C0ECAC> self, u32 name, Ptr<Object_08C0ECD0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->name = name;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    return func_08C0EE58(game, self);
}

GT_FUNCTION(0x08C0EE98u, mDBox_destroy_from_part, Word, (Game &game, u32 self)) {
    return mDBox_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0EEA0u, mDBox_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mDBox_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0EF28u, func_08C0EF28, Word, (Game &game, u32 self)) {
    return mDBox_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0EF30u, mCompositeActor_get_loop_count, Word, (Game &game, Ptr<mCompositeActor> self)) {
    return self->loop_count;
}

GT_FUNCTION(0x08C0EF38u, mCompositeActor_set_loop_count, Void, (Game &game, Ptr<mCompositeActor> self, u32 value)) {
    self->loop_count = value;
}

GT_FUNCTION(0x08C0EF40u, func_08C0EF40, Word, (Game &game, Ptr<Object_08C0ECAC> node)) {
    if (node != 0u) {
        node->fC = g_node_list_head;
        g_node_list_head = node;
    }
    return g_node_list_head;
}

// mCompositeActor_call_member for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0EF5Cu, func_08C0EF5C, Word, (Game &game, u32 subobject, Ptr<Object_089FF214_1> pointer, u32 argument_value)) {
    return mCompositeActor_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0EF64u, func_08C0EF64, Word, (Game &game, Ptr<Object_08C0ECAC> self, u32 name, Ptr<Object_08C0ECD0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->name = name;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    return func_08C0EF40(game, self);
}

GT_FUNCTION(0x08C0EF80u, func_08C0EF80, Word, (Game &)) {
    return data_08C8DB50;
}

GT_FUNCTION(0x08C0EF8Cu, func_08C0EF8C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0F02Cu, func_08C0F02C, DoubleWord, (Game &game, Ptr<Object_08C0F02C> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C0F074u, mCompositeActor_destroy_from_part, Word, (Game &game, u32 self)) {
    return mCompositeActor_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0F07Cu, mCompositeActor_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mCompositeActor_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0F084u, get_composite_actor_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_composite_actor_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_composite_actor_property_map_is_ready)) != 0u) {
            g_08D76FEC = &g_08D76FE0;
            g_08D76FF0 = 0u;
            g_08D76FE0 = 0u;
            g_composite_actor_map_root = 0u;
            g_08D76FE8 = &g_08D76FE0;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_composite_actor_property_map_is_ready));
            (void)libc_atexit(game, 0x089FFF5Cu);
        }
    }
    return &g_composite_actor_property_map;
}

GT_FUNCTION(0x08C0F104u, func_08C0F104, Word, (Game &game, u32 self)) {
    return mCompositeActor_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0F498u, func_08C0F498, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0F4A8u, Class_08CCFDD8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C0F4E4u, Class_08CCFDC0_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08C0F548: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0F548u, Class_08CCFDC0_destroy_and_delete, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08BE9A88> self = value;
        const u32 characters = self->text;
        const u32 header = characters - 0xCu;
        self->method_table = methods_08CCD990;
        if (header != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, header);
        }
        operator_delete(game, self);
    }
}

GT_FUNCTION(0x08C0F5BCu, func_08C0F5BC, Word, (Game &game, Ptr<Object_08C0F5BC> node)) {
    if (node != 0u) {
        node->next = g_node_list_head_2;
        g_node_list_head_2 = node;
    }
    return g_node_list_head_2;
}

// mComposite_call_member for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0F5D8u, func_08C0F5D8, Word, (Game &game, u32 subobject, Ptr<Object_08A0048C_1> pointer, u32 argument_value)) {
    return mComposite_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0F5E0u, register_composite_class_property, Word, (Game &game, Ptr<Object_08C0F5BC> self, u32 value, Ptr<Object_08C0F5E0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return func_08C0F5BC(game, self);
}

GT_FUNCTION(0x08C0F5FCu, func_08C0F5FC, Word, (Game &)) {
    return data_08C8DBA4;
}

GT_FUNCTION(0x08C0F608u, func_08C0F608, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0F610u, func_08C0F610, Word, (Game &)) {
    return data_08C8DBA4;
}

GT_FUNCTION(0x08C0F61Cu, func_08C0F61C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0F624u, func_08C0F624, Word, (Game &)) {
    return data_08C8DBA4;
}

GT_FUNCTION(0x08C0F630u, func_08C0F630, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0F6D0u, func_08C0F6D0, DoubleWord, (Game &game, Ptr<Object_08C0F6D0> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C0FAA4u, func_08C0FAA4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0FAB4u, Class_08CCFE20_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C0FB70u, func_08C0FB70, Word, (Game &game, u32 self)) {
    return mComposite_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0FDA0u, mComposite_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mComposite_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0FDA8u, mComposite_destroy_from_part, Word, (Game &game, u32 self)) {
    return mComposite_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0FDB0u, func_08C0FDB0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C0FDC0u, Class_08CCFEB0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C0FF04u, func_08C0FF04, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C0FF04_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8DC1C;
    const u32 static_lo = method_08C8DC18[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C0FDFC(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C0FF4Cu, func_08C0FF4C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C0FF5Cu, Class_08CCFE68_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

} // namespace gt::game
