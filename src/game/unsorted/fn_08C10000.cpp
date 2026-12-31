// Functions from 08C10000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C100A0u, func_08C100A0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C100A0_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8DC24;
    const u32 static_lo = method_08C8DC20[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C0FF98(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C100E8u, mComponent_destroy_from_part, Word, (Game &game, u32 self)) {
    return mComponent_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C100F0u, mComponent_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mComponent_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C100F8u, mColorObject_get_h, Float, (Game &game, u32 self)) {
    return get_hue(game, self + 0x20u);
}

GT_FUNCTION(0x08C10100u, mColorObject_set_h, Word, (Game &game, Ptr<Object_08C10100> self, float replacement)) {
    return set_hue(game, address_of(self->r), replacement);
}

GT_FUNCTION(0x08C10108u, mColorObject_get_s, Float, (Game &game, u32 self)) {
    return get_saturation(game, self + 0x20u);
}

GT_FUNCTION(0x08C10110u, mColorObject_set_s, Word, (Game &game, Ptr<Object_08C10110> self, float replacement)) {
    return set_saturation(game, address_of(self->r), replacement);
}

GT_FUNCTION(0x08C10118u, mColorObject_get_v, Float, (Game &game, u32 self)) {
    return get_brightness_value(game, self + 0x20u);
}

GT_FUNCTION(0x08C10120u, mColorObject_set_v, Word, (Game &game, Ptr<Object_08C10120> self, float replacement)) {
    return set_brightness_value(game, address_of(self->r), replacement);
}

GT_FUNCTION(0x08C10134u, func_08C10134, Word, (Game &)) {
    return data_08C8DC4C;
}

GT_FUNCTION(0x08C10140u, func_08C10140, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C10148u, func_08C10148, Word, (Game &)) {
    return data_08C8DC4C;
}

GT_FUNCTION(0x08C10154u, func_08C10154, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C101F4u, mColorObject_get_r, Float, (Game &game, Ptr<Object_08C101F4> self)) {
    return self->r;
}

GT_FUNCTION(0x08C101FCu, mColorObject_get_g, Float, (Game &game, Ptr<Object_08C101FC> self)) {
    return self->g;
}

GT_FUNCTION(0x08C10204u, mColorObject_get_b, Float, (Game &game, Ptr<Object_08C10204> self)) {
    return self->b;
}

GT_FUNCTION(0x08C1020Cu, mColorObject_get_a, Float, (Game &game, Ptr<Object_08C1020C> self)) {
    return self->a;
}

GT_FUNCTION(0x08C10214u, mColorObject_set_a, Word, (Game &game, Ptr<Object_08C10214> self, float value)) {
    const Ptr<Object_08C10214_member> member = address_of(self->r);
    member->f10 = 0xFFFFFFFFu;
    member->fC = value;
    return 0xFFFFFFFFu;
}

// Resets the index to -1 and stores the float argument.
GT_FUNCTION(0x08C10228u, mColorObject_set_r, Word, (Game &game, Ptr<Object_08C10228> self, float value)) {
    self->f30 = 0xFFFFFFFFu;
    self->r = value;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C10238u, mColorObject_set_g, Word, (Game &game, Ptr<Object_08C10238> self, float value)) {
    const Ptr<Object_08C10238_member> member = address_of(self->r);
    member->f10 = 0xFFFFFFFFu;
    member->green = value;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C1024Cu, mColorObject_set_b, Word, (Game &game, Ptr<Object_08C1024C> self, float value)) {
    const Ptr<Object_08C1024C_member> member = address_of(self->r);
    member->f10 = 0xFFFFFFFFu;
    member->blue = value;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C10260u, func_08C10260, DoubleWord, (Game &game, Ptr<Object_08C10260> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C10788u, func_08C10788, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C10798u, Class_08CCFF40_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C108DCu, register_color_object_member_with_pair, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C108DC_2> second, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 second_hi = second->high;
    const u32 second_lo = second->low;
    const u32 static_hi = g_08C8DC9C;
    const u32 static_lo = method_08C8DC98[0u];
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return func_08C107D4(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C10928u, func_08C10928, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C10938u, Class_08CCFEF8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C10974u, push_node_on_list, Word, (Game &game, Ptr<Object_08C10974> node)) {
    if (node != 0u) {
        node->next = g_node_list_head_3;
        g_node_list_head_3 = node;
    }
    return g_node_list_head_3;
}

// mColorInterpolator_call_member for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C10990u, func_08C10990, Word, (Game &game, u32 subobject, Ptr<Object_08A04C3C_1> pointer, u32 argument_value)) {
    return mColorInterpolator_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C10998u, register_color_interpolator_list_property, Void, (Game &game, Ptr<Object_08C10974> self, u32 value, Ptr<Object_08C10998_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    push_node_on_list(game, self);
}

GT_FUNCTION(0x08C109B4u, push_node_on_list_2, Word, (Game &game, Ptr<Object_08C109B4> node)) {
    if (node != 0u) {
        node->next = g_node_list_head_4;
        g_node_list_head_4 = node;
    }
    return g_node_list_head_4;
}

GT_FUNCTION(0x08C109D0u, register_color_interpolator_second_list_property, Word, (Game &game, Ptr<Object_08C109B4> self, u32 value, Ptr<Object_08C109D0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_node_on_list_2(game, self);
}

GT_FUNCTION(0x08C109ECu, func_08C109EC, Word, (Game &)) {
    return data_08C8DD18;
}

GT_FUNCTION(0x08C109F8u, func_08C109F8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C10A00u, func_08C10A00, Word, (Game &)) {
    return data_08C8DD18;
}

GT_FUNCTION(0x08C10A0Cu, func_08C10A0C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C10A14u, Class_08CCFF88_destroy, Word, (Game &game, Ptr<Object_089D76A8> self)) {
    self->element[0u].f0 = methods_08CCFF88;
    return func_089D6684(game, address_of(self->element[0u].f0));
}

GT_FUNCTION(0x08C10A24u, Class_08CCFF88_destroy_and_free, Void, (Game &game, Ptr<Object_089D76A8> self)) {
    self->element[0u].f0 = methods_08CCFF88;
    {
        GT_FRAME(0x10u);
        func_089D6684(game, address_of(self->element[0u].f0));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C10C38u, func_08C10C38, DoubleWord, (Game &game, Ptr<Object_08C10C38> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C10C80u, mColorInterpolator_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mColorInterpolator_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C10C88u, mColorInterpolator_destroy_from_part, Word, (Game &game, u32 self)) {
    return mColorInterpolator_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C10D98u, func_08C10D98, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C10D98_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8DD70;
    const u32 static_lo = method_08C8DD6C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C10C90(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C10DE0u, get_string_tree_static_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_string_tree_static_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_string_tree_static_map_is_ready)) != 0u) {
            g_08D77048 = &g_08D7703C;
            g_08D7704C = 0u;
            g_08D7703C = 0u;
            g_string_tree_static_root = 0u;
            g_08D77044 = &g_08D7703C;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_string_tree_static_map_is_ready));
            (void)libc_atexit(game, 0x08A05BD4u);
        }
    }
    return &g_string_tree_static_map;
}

GT_FUNCTION(0x08C10E60u, get_mcolor_interpolator_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_mcolor_interpolator_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_mcolor_interpolator_property_map_is_ready)) != 0u) {
            g_08D77060 = &g_08D77054;
            g_08D77064 = 0u;
            g_08D77054 = 0u;
            g_mcolor_interpolator_root = 0u;
            g_08D7705C = &g_08D77054;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_mcolor_interpolator_property_map_is_ready));
            (void)libc_atexit(game, 0x08A05BE4u);
        }
    }
    return &g_mcolor_interpolator_property_map;
}

GT_FUNCTION(0x08C10EE0u, func_08C10EE0, Word, (Game &game, u32 self)) {
    return mColorInterpolator_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C10FE4u, func_08C10FE4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C10FF4u, Class_08CD0020_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C11138u, func_08C11138, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C11138_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8DD78;
    const u32 static_lo = method_08C8DD74[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return func_08C11030(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C11180u, func_08C11180, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C11190u, Class_08CCFFD8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

// assign_element_vector_2(self, other): the libstdc++ vector<96-byte element>::operator= (returns self; nothing when other is self).
// With n = other's count: when self's capacity is below n a block of n elements is made (allocate_memory(bytes, 4)),
// filled by copy_96_byte_element_range, the old range destroyed (destroy_color_interpolator_elements) and freed (free_memory); else the first min(n, size)
// elements are assigned one by one (words +4, +8, five more words +0xC..+0x1C, then the two 32-byte parts at +0x20 and
// +0x40 through Vector4_assign unless identical, each followed by its word +0x10) and the rest is constructed
// (copy_96_byte_element_range) or the surplus destroyed (destroy_96_byte_elements). self->+4 = self->+0 + n * 96.
GT_FUNCTION(0x08C11318u, assign_element_vector_2, Void, (Game &game, Ptr<Object_08BE6244> self, Ptr<Object_08BE5A78> other)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x10u), other);
    if (other != self) {
        const auto assign_part = [&](Ptr<Object_08C11318_target_assign_part> target, Ptr<Object_08C11318_source_assign_part> source) {
            if (target != source) {
                Vector4_assign(game, target, source);
                target->f10 = source->f10;
            }
        };
        const auto assign_element = [&](u32 target, u32 source) {
            u32 words[7];  // all read before the first store: a target may overlap its source
            for (u32 index = 0u; index < 7u; ++index) words[index] = word(game, source + 4u + index * 4u);
            for (u32 index = 0u; index < 7u; ++index) put(game, target + 4u + index * 4u, words[index]);
            assign_part(target + 0x20u, source + 0x20u);
            assign_part(target + 0x40u, source + 0x40u);
        };
        u32 source = other->begin;
        const Ptr<Object_089F7908> source_end = pointer_cast<Object_089F7908>(other->end);
        const Ptr<Object_08C10EE8_2> begin = pointer_cast<Object_08C10EE8_2>(self->begin);
        const Ptr<Object_08C10EE8_2> end = pointer_cast<Object_08C10EE8_2>(self->end);
        const u32 capacity = static_cast<u32>(signed_of(self->capacity - begin) >> 5) * 0xAAAAAAABu;
        const u32 count = static_cast<u32>(signed_of(source_end - source) >> 5) * 0xAAAAAAABu;
        if (capacity < count) {
            const u32 bytes = static_cast<u32>(signed_of(source_end - source) >> 5) << 5;
            const Ptr<Object_08C10EE8_2> block = allocate_memory(game, bytes, 4u);
            copy_96_byte_element_range(game, source, source_end, block);
            destroy_color_interpolator_elements(game, pointer_cast<Object_08BE5C58>(self->begin), self->end, frame.at(3u));
            const Ptr<Object_08C10EE8_2> old = pointer_cast<Object_08C10EE8_2>(self->begin);
            if (old != 0u) free_memory(game, old);
            self->capacity = block + bytes;
            self->begin = pointer_cast<Object_08BE7730>(block);
            self->end = block + bytes;
        } else {
            const u32 size = static_cast<u32>(signed_of(end - begin) >> 5) * 0xAAAAAAABu;
            Ptr<Object_08C10EE8_2> target = begin;
            if (!(size < count)) {
                for (u32 done = 0u; signed_of(count) > 0 && done != count; ++done) {
                    assign_element(target, source);
                    ++target;
                    source += 0x60u;
                }
                destroy_96_byte_elements(game, target, self->end, frame.at(2u));
            } else {
                put(game, frame.at(0x14u), size);
                for (u32 done = 0u; signed_of(size) > 0 && done != size; ++done) {
                    assign_element(target, source);
                    ++target;
                    source += 0x60u;
                }
                const Ptr<Object_08C10EE8_2> first = pointer_cast<Object_08C10EE8_2>(self->begin);
                const Ptr<Object_08C10EE8_2> last = pointer_cast<Object_08C10EE8_2>(self->end);  // read again after the assigns
                copy_96_byte_element_range(game, other->begin + ((last - first) & ~31u), pointer_cast<Object_089F7908>(other->end), last);
            }
            self->end = self->begin + (count << 7) - (count << 5);
        }
    }
}

GT_FUNCTION(0x08C11B58u, Class_08CCFFA8_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08C11BBC: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C11BBCu, Class_08CCFFA8_destroy_and_delete, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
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

GT_FUNCTION(0x08C11C30u, Class_08CCFFC0_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08C11C94: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C11C94u, Class_08CCFFC0_destroy_and_delete, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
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

GT_FUNCTION(0x08C12008u, mColorFace_get_emission_color, Word, (Game &, u32 self)) {
    return self + 304u;
}

GT_FUNCTION(0x08C12010u, mColorFace_get_umbra_color, Word, (Game &, u32 self)) {
    return self + 352u;
}

GT_FUNCTION(0x08C12018u, mColorFace_get_penumbra_color, Word, (Game &, u32 self)) {
    return self + 384u;
}

GT_FUNCTION(0x08C12020u, push_node_on_list_3, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = g_node_list_head_5;
        g_node_list_head_5 = node;
    }
    return g_node_list_head_5;
}

// mColorFace_call_member for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C1203Cu, func_08C1203C, Word, (Game &game, u32 subobject, Ptr<Object_08A06E58_1> pointer, u32 argument_value)) {
    return mColorFace_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

// destroy_element_range_2(first, last): destroy_range_and_free(p) for each 16-byte element p of [first, last).
GT_FUNCTION(0x08C12060u, destroy_element_range_2, Void, (Game &game, Ptr<Object_089F9B34> first, u32 last)) {
    if (first == last) return;
    GT_FRAME(0x10u);
    u32 p = first;
    do {
        destroy_range_and_free(game, p);
        p += 16u;
    } while (last != p);
}

GT_FUNCTION(0x08C120A4u, func_08C120A4, Word, (Game &)) {
    return data_08C8DDC4;
}

GT_FUNCTION(0x08C120B0u, func_08C120B0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C120B8u, func_08C120B8, Word, (Game &)) {
    return data_08C8DDC4;
}

GT_FUNCTION(0x08C120C4u, func_08C120C4, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C120CCu, func_08C120CC, Word, (Game &)) {
    return data_08C8DDC4;
}

GT_FUNCTION(0x08C120D8u, func_08C120D8, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C120E0u, func_08C120E0, Word, (Game &, Ptr<u32> first)) {
    return first;
}

GT_FUNCTION(0x08C12180u, func_08C12180, Word, (Game &)) {
    return data_08C8DDC4;
}

GT_FUNCTION(0x08C1218Cu, func_08C1218C, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C12194u, Class_08CD00C8_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    copy_color_array_storage(game, pointer_cast<Object_089F9B34>(self), 0u);
    return self;
}

GT_FUNCTION(0x08C121C0u, func_08C121C0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1227Cu, mColorFace_get_emission_alpha, Float, (Game &game, Ptr<Object_08C1227C> self)) {
    return self->emission_alpha;
}

GT_FUNCTION(0x08C12284u, destroy_element_range_3, Void, (Game &game, u32 at, Ptr<Object_08BF0C9C_1> last)) {
    if (last == at) return;
    GT_FRAME(0x10u);
    do {
        destroy_range_and_free(game, at);
        at += 16u;
    } while (last != at);
}

// 0x196 (0x08C122C8, a0 = vector with its end pointer at +4, a1 = destination, a2 = source): moves
// (word(a0+4) - a2) / 0x10 records of 0x10 bytes from a2 on to a1 through 0x089FB570, then 0x08C12284(next, end, &temp)
// and shrinks the end pointer by (source - destination) with the low four bits cleared. v0 = the destination.
GT_FUNCTION(0x08C122C8u, erase_16_byte_range, Void, (Game &game, Ptr<Object_089E8408_current> self, Ptr<Object_089F9B34> destination, Ptr<Object_089F7BD4_1> source)) {
    GT_FRAME(0x40u);
    const s32 count = static_cast<s32>(self->f0[1u] - source) >> 4;
    u32 next = destination;
    if (count > 0) {
        for (s32 index = 0; index < count; ++index) {
            assign_element_vector_and_word(game, next, source + static_cast<u32>(index) * 0x10u);
            next += 0x10u;
        }
    }
    destroy_element_range_3(game, next, self->f0[1u]);
    self->f0[1u] -= ((source - destination) & ~15u);
}

// copies the 16-byte elements from `first` up to `end` to `destination`
GT_FUNCTION(0x08C12458u, func_08C12458, Void, (Game &game, Ptr<Object_089F9B34> first, u32 end, Ptr<Object_089F9B34> destination)) {
    GT_FRAME(0x10u);
    {
        u32 source = first;
        const u32 source_end = end;
        u32 target = destination;
        if (source != source_end) {
            do {
                const Ptr<Object_089F9B34> element = source;
                source += 0x10u;
                if (target != 0u) copy_color_array_storage(game, target, element);
                target += 0x10u;
            } while (source != source_end);
        }
    }
}

// copies the 16-byte elements from `first` up to `end` to `destination`
GT_FUNCTION(0x08C124BCu, func_08C124BC, Void, (Game &game, Ptr<Object_089F9B34> first, u32 end, Ptr<Object_089F9B34> destination)) {
    GT_FRAME(0x10u);
    {
        u32 source = first;
        const u32 source_end = end;
        u32 target = destination;
        if (source != source_end) {
            do {
                const Ptr<Object_089F9B34> element = source;
                source += 0x10u;
                if (target != 0u) copy_color_array_storage(game, target, element);
                target += 0x10u;
            } while (source != source_end);
        }
    }
}

GT_FUNCTION(0x08C125E0u, func_08C125E0, DoubleWord, (Game &game, Ptr<Object_08C125E0> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C12628u, Class_08CD00C8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD00C8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C12638u, Class_08CD00C8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD00C8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C12AE8u, mColorFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mColorFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C12AF0u, mColorFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mColorFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C12AF8u, func_08C12AF8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C12B08u, Class_08CD0110_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C12B44u, func_08C12B44, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD00C8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C12B54u, Class_08CD0080_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD00C8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C12B90u, func_08C12B90, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE210;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C12BA0u, Class_08CD0158_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE210;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C13078u, func_08C13078, Word, (Game &game, u32 self)) {
    return mColorFace_property_map(game, self + 0xFFFFFFC8u);
}

// Reads a value through two member-function pointers, formats it with a temporary into a1.
GT_FUNCTION(0x08C13628u, Class_08CD0080_get_color_array_via_members, Void, (Game &game, Ptr<Object_08C13628> self, u32 out, Ptr<Object_08C13628_2> holder)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const u32 delta = self->delta;
    const u32 base = holder->base;
    const u32 pointer = self->f14;
    const Ptr<Object_08C13628_object> object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(game, object->base + pointer);
    const u32 first = call_pointer(game, method, {object, pointer, base, delta}).v0;
    const u32 second_delta = self->f20;
    const Ptr<Object_08C13628_second> second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(game, second->f0 + self->offset);
    else
        target = self->offset;
    const Ptr<Object_089F9B34> value = call_pointer(game, target, {second, first}).v0;
    copy_color_array_storage(game, sp + 4u, value);
    build_color_array_from_copy(game, sp, sp + 4u);
    if (out != sp) gt_core_holder_reset(game, out, word(game, sp));
    gt_core_holder_destroy(game, sp);
    destroy_range_and_free(game, sp + 4u);
}

GT_FUNCTION(0x08C13CB0u, Class_08CD0068_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08C13D14: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C13D14u, Class_08CD0068_destroy_and_delete, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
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

GT_FUNCTION(0x08C13D88u, mButtonEvent_button, Word, (Game &game, Ptr<Object_08C13D88> self)) {
    return self->button;
}

GT_FUNCTION(0x08C13D90u, mButtonEvent_state, Word, (Game &game, Ptr<Object_08C13D90> self)) {
    return self->state;
}

GT_FUNCTION(0x08C13D98u, mButtonEvent_port, Word, (Game &game, Ptr<Object_08C13D98> self)) {
    return self->port & 15u;
}

GT_FUNCTION(0x08C13DA4u, mButtonEvent_x, Float, (Game &game, Ptr<Object_08C13DA4> self)) {
    return self->x;
}

GT_FUNCTION(0x08C13DACu, mButtonEvent_y, Float, (Game &game, Ptr<Object_08C13DAC> self)) {
    return self->y;
}

GT_FUNCTION(0x08C13DB4u, func_08C13DB4, Word, (Game &)) {
    return data_08C8DF40;
}

GT_FUNCTION(0x08C13DC0u, func_08C13DC0, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C13DC8u, func_08C13DC8, Word, (Game &)) {
    return data_08C8DF40;
}

GT_FUNCTION(0x08C13DD4u, func_08C13DD4, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C13DDCu, func_08C13DDC, Word, (Game &)) {
    return data_08C8DF40;
}

GT_FUNCTION(0x08C13DE8u, func_08C13DE8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C13E78u, func_08C13E78, DoubleWord, (Game &game, Ptr<Object_08C13E78> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

} // namespace gt::game
