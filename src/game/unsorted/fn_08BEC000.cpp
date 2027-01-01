// Functions from 08BEC000 on, in address order.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BEC1A4u, Class_08CCDA38_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BEC208: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC208u, Class_08CCDA38_destroy_and_delete, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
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

GT_FUNCTION(0x08BEC27Cu, Class_08CCDA20_destroy, Void, (Game &game, Ptr<Object_089B2E94> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BEC2E0: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC2E0u, Class_08CCDA20_destroy_and_delete, Void, (Game &game, Ptr<Object_089B2E94> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_089B2E94> self = value;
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

GT_FUNCTION(0x08BEC354u, Class_08CCDA08_destroy, Void, (Game &game, Ptr<Object_089765C0> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BEC3B8: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC3B8u, Class_08CCDA08_destroy_and_delete, Void, (Game &game, Ptr<Object_089765C0> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_089765C0> self = value;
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

GT_FUNCTION(0x08BEC42Cu, Class_08CCD9F0_destroy, Void, (Game &game, Ptr<Object_08988BB8> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BEC490: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC490u, Class_08CCD9F0_destroy_and_delete, Void, (Game &game, Ptr<Object_08988BB8> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08988BB8> self = value;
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

GT_FUNCTION(0x08BEC504u, Class_08CCD9D8_destroy, Void, (Game &game, Ptr<Object_08988D50> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BEC568: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC568u, Class_08CCD9D8_destroy_and_delete, Void, (Game &game, Ptr<Object_08988D50> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08988D50> self = value;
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

GT_FUNCTION(0x08BEC5DCu, Class_08CCD9C0_destroy, Void, (Game &game, Ptr<Object_08988A28> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BEC640: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC640u, Class_08CCD9C0_destroy_and_delete, Void, (Game &game, Ptr<Object_08988A28> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08988A28> self = value;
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

GT_FUNCTION(0x08BEC6B4u, Class_08CCD9A8_destroy, Void, (Game &game, Ptr<Object_089B90B4> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BEC718: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC718u, Class_08CCD9A8_destroy_and_delete, Void, (Game &game, Ptr<Object_089B90B4> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_089B90B4> self = value;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->method_table = methods_08CCD990;
        if (header != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, header);
        }
        operator_delete(game, self);
    }
}

GT_FUNCTION(0x08BEC78Cu, Class_08CCD978_destroy, Void, (Game &game, Ptr<Object_089883F0> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BEC7F0: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC7F0u, Class_08CCD978_destroy_and_delete, Void, (Game &game, Ptr<Object_089883F0> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_089883F0> self = value;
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

GT_FUNCTION(0x08BEC864u, Class_08CCDE00_destroy, Word, (Game &game, Ptr<Object_0897434C> self)) {
    self->elements[0u].f0 = methods_08CCDE00;
    return func_089D6684(game, address_of(self->elements[0u].f0));
}

GT_FUNCTION(0x08BEC874u, Class_08CCDE00_destroy_and_free, Void, (Game &game, Ptr<Object_0897434C> self)) {
    self->elements[0u].f0 = methods_08CCDE00;
    {
        GT_FRAME(0x10u);
        func_089D6684(game, address_of(self->elements[0u].f0));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BEC8A8u, func_08BEC8A8, Word, (Game &game, Ptr<Object_08BEC8A8> node)) {
    if (node != 0u) {
        node->fC = g_08D76A60;
        g_08D76A60 = node;
    }
    return g_08D76A60;
}

GT_FUNCTION(0x08BEC8C4u, func_08BEC8C4, Word, (Game &game, u32 self, Ptr<Object_08974310_1> pointer, u32 argument_value)) {
    return mVectorInterpolator_call_member(game, self + 0xFFFFFFC8u, pointer, argument_value);
}

// func_XXXXXXXX (node initialiser: see node_init_then (the tail target).)
GT_FUNCTION(0x08BEC8CCu, initialize_vector_interpolator_node, Void, (Game &game, Ptr<Object_08BEC8A8> self, u32 value, Ptr<Object_08BEC8CC_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    func_08BEC8A8(game, self);
}

GT_FUNCTION(0x08BEC8E8u, push_listed_name_node, Word, (Game &game, Ptr<Object_08BEC8E8> node)) {
    if (node != 0u) {
        node->next = g_listed_name_free_list_head;
        g_listed_name_free_list_head = node;
    }
    return g_listed_name_free_list_head;
}

GT_FUNCTION(0x08BEC904u, initialize_global_node, Word, (Game &game, Ptr<Object_08BEC8E8> self, u32 value, Ptr<Object_08BEC904_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_listed_name_node(game, self);
}

GT_FUNCTION(0x08BEC920u, func_08BEC920, Word, (Game &)) {
    return data_08C8BD18;
}

GT_FUNCTION(0x08BEC92Cu, func_08BEC92C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BEC934u, func_08BEC934, Word, (Game &)) {
    return data_08C8BD18;
}

GT_FUNCTION(0x08BEC940u, func_08BEC940, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BECBFCu, func_08BECBFC, DoubleWord, (Game &game, Ptr<Object_08BECBFC> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BECC44u, mVectorInterpolator_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mVectorInterpolator_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BECC4Cu, mVectorInterpolator_destroy_from_part, Word, (Game &game, u32 self)) {
    return mVectorInterpolator_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BECD5Cu, make_void_native_method_3, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08BECD5C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8BD60;
    const u32 static_lo = method_08C8BD5C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    make_void_native_method(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BECDA4u, get_listed_names_tree, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_listed_names_tree_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_listed_names_tree_is_ready)) != 0u) {
            g_listed_names_tree_end = &g_listed_names_tree_root;
            g_08D76A7C = 0u;
            g_listed_names_tree_root = 0u;
            g_08D76A70 = 0u;
            g_listed_names_tree_begin = &g_listed_names_tree_root;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_listed_names_tree_is_ready));
            (void)libc_atexit(game, 0x089751ACu);
        }
    }
    return &g_listed_names_tree;
}

GT_FUNCTION(0x08BECE24u, get_mvectorinterpolator_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_mvectorinterpolator_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_mvectorinterpolator_property_map_is_ready)) != 0u) {
            g_mvectorinterpolator_property_map_end = &g_mvectorinterpolator_property_map_root;
            g_08D76A94 = 0u;
            g_mvectorinterpolator_property_map_root = 0u;
            g_08D76A88 = 0u;
            g_mvectorinterpolator_property_map_begin = &g_mvectorinterpolator_property_map_root;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_mvectorinterpolator_property_map_is_ready));
            (void)libc_atexit(game, 0x089751BCu);
        }
    }
    return &g_mvectorinterpolator_property_map;
}

GT_FUNCTION(0x08BECEA4u, func_08BECEA4, Word, (Game &game, u32 self)) {
    return mVectorInterpolator_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BED1A8u, func_08BED1A8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BED1B8u, Class_08CCDE98_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BED2FCu, make_u32_native_method_2, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08BED2FC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8BD68;
    const u32 static_lo = method_08C8BD64[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return make_u32_native_method(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BED344u, func_08BED344, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BED354u, Class_08CCDE50_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

// vector<T>::insert at a position; T is 0x30 bytes (word 0 = vtable, words +4 / +8, floats +0xC..+0x2C).
// When the vector is full it grows (0x08B35840 allocates, 0x08BE64BC moves the two ranges, 0x08BE58F0
// destroys the old ones); otherwise the last element is copied into the free slot, the tail is shifted up
// one slot (fields +4..+0x2C, the destination's vtable word left alone), the stack temporary built from
// `value` is copied into *position and destroyed by 0x089D6684.
GT_FUNCTION(0x08BED390u, insert_30byte_element_at_position, Void, (Game &game, Ptr<Object_08BE5A78> self, Ptr<Object_08BED390_1> position, Ptr<Object_08BED390_2> value)) {
    GT_FRAME(0x60u);
    Ptr<Object_0897434C> end = pointer_cast<Object_0897434C>(self->end);
    if (end == self->capacity) {
        // Grow: size = (end - begin) / 0x30 through the compiler's multiply; the doubled count is
        // clamped by an overflow test (which leaves 0xFFFFFFF0 as the byte count).
        const s32 size = static_cast<s32>((static_cast<u32>(static_cast<s32>(end - self->begin) >> 4)) * 0xAAAAAAABu);
        s32 count = size;
        if (count == 0x05555555) count = static_cast<s32>(static_cast<u32>(throw_length_error(game, text_08CA2DA8)));
        u32 bytes;
        if (count == 0) {
            bytes = 0x30u;  // room for one element
        } else {
            const u32 grown = static_cast<u32>(count) << 1;
            if (grown < static_cast<u32>(count)) {
                bytes = 0xFFFFFFF0u;
            } else {
                bytes = (grown << 6) - (grown << 4);
            }
        }
        const Ptr<Object_0897434C> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
        const Ptr<Object_0897434C> slot = copy_48_byte_range_returning_end(game, self->begin, position, block);
        if (slot != 0u) {
            const u32 word_4 = value->f4, word_8 = value->f8;
            const float float_c = value->fC, float_10 = value->f10, float_14 = value->f14;
            const float float_18 = value->f18, float_1c = value->f1C, float_20 = value->f20;
            const float float_24 = value->f24, float_28 = value->f28, float_2c = value->f2C;
            slot->elements[0u].f4 = word_4;
            slot->elements[0u].f8 = word_8;
            slot->elements[0u].fC = float_c;
            slot->elements[0u].f10 = float_10;
            slot->elements[0u].f14 = float_14;
            slot->elements[0u].f18 = float_18;
            slot->elements[0u].f1C = float_1c;
            slot->elements[0u].f0 = methods_08CCDE00;
            slot->elements[0u].f20.f0 = float_20;
            slot->elements[0u].f20.f4 = float_24;
            slot->elements[0u].f28.f0 = float_28;
            slot->elements[0u].f28.f4 = float_2c;
        }
        const Ptr<Object_0897434C> old_end = pointer_cast<Object_0897434C>(self->end);
        const Ptr<Object_0897434C> new_end = copy_48_byte_range_returning_end(game, position, old_end, slot + 0x30u);
        destroy_48_byte_elements(game, pointer_cast<Object_08BE58F0>(self->begin), self->end, frame.at(0u));
        const Ptr<Object_0897434C> old_begin = pointer_cast<Object_0897434C>(self->begin);
        if (old_begin != 0u) gt_libc_free(game, old_begin);
        self->capacity = block + bytes;
        self->end = pointer_cast<Object_08BECEAC_2>(new_end);
        self->begin = pointer_cast<Object_089A0774>(block);
        return;
    }
    if (end != 0u) {
        // Copy the last element into the new slot [end].
        const Ptr<Object_08BED390_last> last = end - 0x30u;
        const u32 word_4 = last->f4, word_8 = last->f8;
        const float float_c = last->fC, float_10 = last->f10, float_14 = last->f14;
        const float float_18 = last->f18, float_1c = last->f1C, float_20 = last->f20;
        const float float_24 = last->f24, float_28 = last->f28, float_2c = last->f2C;
        end->elements[0u].f4 = word_4;
        end->elements[0u].f8 = word_8;
        end->elements[0u].fC = float_c;
        end->elements[0u].f10 = float_10;
        end->elements[0u].f14 = float_14;
        end->elements[0u].f18 = float_18;
        end->elements[0u].f1C = float_1c;
        end->elements[0u].f0 = methods_08CCDE00;
        end->elements[0u].f20.f0 = float_20;
        end->elements[0u].f20.f4 = float_24;
        end->elements[0u].f28.f0 = float_28;
        end->elements[0u].f28.f4 = float_2c;
        end = pointer_cast<Object_0897434C>(self->end);
    }
    // Number of elements to shift: ((end - 0x30) - position) / 0x30, the low word of the product (the
    // byte distance is a multiple of 0x30 and the compiler uses the multiply's low half).
    const s32 shift_count = static_cast<s32>((static_cast<u32>(static_cast<s32>((end - 0x30u) - position) >> 4)) * 0xAAAAAAABu);
    self->end = end + 0x30u;
    // The temporary element at frame+4, built from `value` (vtable word included).
    const u32 value_4 = value->f4, value_8 = value->f8;
    const float value_c = value->fC, value_10 = value->f10, value_14 = value->f14;
    const float value_18 = value->f18, value_1c = value->f1C, value_20 = value->f20;
    const float value_24 = value->f24, value_28 = value->f28, value_2c = value->f2C;
    put(game, frame.at(4u), methods_08CCDE00);
    put(game, frame.at(8u), value_4);
    put(game, frame.at(0xCu), value_8);
    put_float(game, frame.at(0x10u), value_c);
    put_float(game, frame.at(0x14u), value_10);
    put_float(game, frame.at(0x18u), value_14);
    put_float(game, frame.at(0x1Cu), value_18);
    put_float(game, frame.at(0x20u), value_1c);
    put_float(game, frame.at(0x24u), value_20);
    put_float(game, frame.at(0x28u), value_24);
    put_float(game, frame.at(0x2Cu), value_28);
    put_float(game, frame.at(0x30u), value_2c);
    if (shift_count > 0) {
        u32 source_last_word = end - 4u;
        u32 destination_last_word = end + 0x2Cu;
        s32 moved = 0;
        do {
            source_last_word -= 0x30u;
            destination_last_word -= 0x30u;
            const Ptr<Object_08BED390_s> from = source_last_word - 0x2Cu;
            const Ptr<Object_08BED390_d> to = destination_last_word - 0x2Cu;
            const u32 word_4 = from->f4, word_8 = from->f8;
            const float float_c = from->fC, float_10 = from->f10, float_14 = from->f14;
            const float float_18 = from->f18, float_1c = from->f1C, float_20 = from->f20;
            const float float_24 = from->f24, float_28 = from->f28, float_2c = from->f2C;
            to->f4 = word_4;
            to->f8 = word_8;
            to->fC = float_c;
            to->f10 = float_10;
            to->f14 = float_14;
            to->f18 = float_18;
            to->f1C = float_1c;
            to->f20 = float_20;
            to->f24 = float_24;
            to->f28 = float_28;
            to->f2C = float_2c;
            ++moved;
        } while (moved != shift_count);
    }
    // Copy the temporary into *position (the vtable word is left alone) and destroy the temporary.
    position->f4 = word(game, frame.at(8u));
    position->f8 = word(game, frame.at(0xCu));
    position->fC = float_at(game, frame.at(0x10u));
    position->f10 = float_at(game, frame.at(0x14u));
    position->f14 = float_at(game, frame.at(0x18u));
    position->f18 = float_at(game, frame.at(0x1Cu));
    position->f1C = float_at(game, frame.at(0x20u));
    position->f20 = float_at(game, frame.at(0x24u));
    position->f24 = float_at(game, frame.at(0x28u));
    position->f28 = float_at(game, frame.at(0x2Cu));
    position->f2C = float_at(game, frame.at(0x30u));
    put(game, frame.at(4u), methods_08CCDE00);
    func_089D6684(game, frame.at(4u));
}

GT_FUNCTION(0x08BED7F0u, Class_08CCDE20_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BED854: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BED854u, Class_08CCDE20_destroy_and_delete, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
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

GT_FUNCTION(0x08BED8C8u, Class_08CCDE38_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BED92C: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BED92Cu, Class_08CCDE38_destroy_and_delete, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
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

GT_FUNCTION(0x08BEDC58u, mVScrollbar_destroy_from_part, Word, (Game &game, u32 self)) {
    return mVScrollbar_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEDC60u, mVScrollbar_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mVScrollbar_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEDC68u, mVBox_destroy_from_part, Word, (Game &game, u32 self)) {
    return mVBox_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEDC70u, mVBox_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mVBox_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEDC78u, hTextWriter_empty_text, Word, (Game &)) {
    return table_08C8BDBC;
}

GT_FUNCTION(0x08BEDC84u, hTextWriter_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08BEDC8Cu, hTextWriter_get_class, Word, (Game &game, Ptr<hTextWriter> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hTextWriter_the_class(game);
    return value;
}

GT_FUNCTION(0x08BEDCA8u, Class_08CCE030_destroy, Word, (Game &game, Ptr<Object_08B1FEB8> self)) {
    self->method_table = methods_08CCE030;
    return methods_08CCE030;
}

GT_FUNCTION(0x08BEDCB8u, Class_08CCE030_destroy_and_free, Void, (Game &game, Ptr<Object_08B1FEB8> self)) {
    self->method_table = methods_08CCE030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BEDCC8u, func_08BEDCC8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BEDCD0u, Class_08CCDFF8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDFF8;
    return methods_08CCDFF8;
}

GT_FUNCTION(0x08BEDCE0u, Class_08CCDFF8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDFF8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BEDCF0u, func_08BEDCF0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BEDCF8u, func_08BEDCF8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BEDD00u, func_08BEDD00, Word, (Game &game, Ptr<Object_08BEDD00> self)) {
    self->f4 = 4294967295u;
    return 4294967295u;
}

GT_FUNCTION(0x08BEDD0Cu, mUpdateContext_get_zoom_for_SD, Word, (Game &game, Ptr<mUpdateContext> self)) {
    return self->zoom_for_SD;
}

GT_FUNCTION(0x08BEDD14u, mUpdateContext_set_zoom_for_SD, Void, (Game &game, Ptr<mUpdateContext> self, u32 value)) {
    self->zoom_for_SD = value;
}

GT_FUNCTION(0x08BEDD1Cu, mUpdateContext_get_is_SD, Word, (Game &game, Ptr<mUpdateContext> self)) {
    return self->is_SD;
}

GT_FUNCTION(0x08BEDD24u, mUpdateContext_set_is_SD, Void, (Game &game, Ptr<mUpdateContext> self, u32 value)) {
    self->is_SD = value;
}

GT_FUNCTION(0x08BEDD2Cu, mUpdateContext_get_is_4x3, Word, (Game &game, Ptr<mUpdateContext> self)) {
    return self->is_4x3;
}

GT_FUNCTION(0x08BEDD34u, mUpdateContext_set_is_4x3, Void, (Game &game, Ptr<mUpdateContext> self, u32 value)) {
    self->is_4x3 = value;
}

GT_FUNCTION(0x08BEDD3Cu, func_08BEDD3C, Word, (Game &)) {
    return table_08C8BDBC;
}

GT_FUNCTION(0x08BEDD48u, func_08BEDD48, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BEDD50u, func_08BEDD50, Word, (Game &)) {
    return table_08C8BDBC;
}

GT_FUNCTION(0x08BEDD5Cu, func_08BEDD5C, Word, (Game &)) {
    return 36u;
}

// clear_release_handle_holder_list(list): the nodes {next, prev, holder at +8} (12 bytes) other than the head are destroyed one by one (gt_core_holder_destroy(node + 8), then
// freed).
GT_FUNCTION(0x08BEDD64u, clear_release_handle_holder_list, Void, (Game &game, Ptr<Object_08BEDD64> head)) {
    Ptr<Object_08BEDD64_next> node = head->next;
    if (node == head) return;
    GT_FRAME(0x10u);
    Ptr<Object_08BEDD64_next> next = node->next;
    for (;;) {
        (void)gt_core_holder_destroy(game, address_of(node->holder));
        free_memory(game, node);
        node = next;
        if (head == next) break;
        next = node->next;
    }
}

// clear_reset_holder_list(list): destroys a circular list of {next, prev, holder at +8} nodes (12 bytes) other than the head `list`:
// each node's holder is destroyed (gt_core_holder_destroy(node + 8)) and the node freed (free_memory(node, 12, 4)).
GT_FUNCTION(0x08BEDDC4u, clear_reset_holder_list, Void, (Game &game, Ptr<Object_08BEDDC4> head)) {
    Ptr<Object_08BEDDC4_next> node = head->next;
    if (node == head) return;
    GT_FRAME(0x10u);
    Ptr<Object_08BEDDC4_next> next = node->next;
    for (;;) {
        (void)gt_core_holder_destroy(game, address_of(node->holder));
        free_memory(game, node);
        node = next;
        if (head == next) break;
        next = node->next;
    }
}

// 0x08BEDF34 (a0 = sentinel, a1 = an argument, a2 = another): walks the circular list at *(a0) (nodes followed at
// +0) until it comes back to a0, and for every node whose +8 matches, allocates and copies it, then unlinks it.
GT_FUNCTION(0x08BEDF34u, move_instances_of_class, Void, (Game &game, Ptr<Object_08BEDF34> sentinel, u32 argument_value, Ptr<Object_089613A8> extra)) {
    GT_FRAME(0x20u);
    Ptr<Object_08BEDE24_1> node = sentinel->head;
    while (node != sentinel) {
        const Ptr<Object_08BEDE24_1> next = node->next;
        const Ptr<Object_089FD6E0_1> element = node->element_holder;
        if (element == 0u) gt_core_null_object_check(game);
        const u32 matched = gt_game_isInstanceOf(game, element, argument_value);
        if (matched != 0u) {
            const u32 block = allocate_memory(game, 0xCu, 4u);
            const u32 target = block + 8u;
            if (target != 0u) func_089FDAC8(game, target, address_of(node->element_holder));
            ListNode_hook(game, pointer_cast<Object_089613A8>(Ptr<Object_08BEDF34_block>(block)), extra);
            destroy_holder_node(game, sentinel, node);
        }
        node = next;
    }
}

GT_FUNCTION(0x08BEE014u, func_08BEE014, DoubleWord, (Game &game, Ptr<Object_08BEE014> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BEE05Cu, func_08BEE05C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE030;
    return methods_08CCE030;
}

GT_FUNCTION(0x08BEE06Cu, func_08BEE06C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BEE07Cu, func_08BEE07C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDFF8;
    return methods_08CCDFF8;
}

GT_FUNCTION(0x08BEE08Cu, func_08BEE08C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDFF8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BEE500u, make_void_method_binding, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08BEE500_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8BDEC;
    const u32 static_lo = method_08C8BDE8[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    make_void_native_method_2(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BEE548u, func_08BEE548, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BEE558u, Class_08CCE0B0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BEE594u, func_08BEE594, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BEE5A4u, Class_08CCE068_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

// 0x08BEE82C (a0 = the list head, a1 = the key): walks the list from word(a0) while dispatch_to_class_handler(key, node's word at
// +8) answers nonzero: func_08B5C094(node), gt_core_holder_destroy(node + 8) and free_memory(node, 0xC, 4) free it. A head that
// is the list itself returns it; otherwise v0 = the node that closed the walk.
GT_FUNCTION(0x08BEE82Cu, remove_matching_nodes, Void, (Game &game, Ptr<Object_089FD5AC> list, u32 key)) {
    GT_FRAME(0x20u);
    Ptr<Object_08BEDE24_1> node = list->head;
    if (node == list) {
        return;
    }
    for (;;) {
        const Ptr<Object_08BEDE24_1> next = node->next;
        if (dispatch_to_class_handler(game, key, node->element_holder) != 0u) {
            func_08B5C094(game, pointer_cast<Object_08B5C094>(node));
            gt_core_holder_destroy(game, address_of(node->element_holder));
            free_memory(game, node);
        }
        node = next;
        if (node == list) {
            return;
        }
    }
}

// func_XXXXXXXX (empty container accessor): see get_empty_container.
GT_FUNCTION(0x08BEE9BCu, get_empty_container, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_empty_container_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_empty_container_is_ready)) != 0u) {
            g_empty_container_end = &g_empty_container_root;
            g_08D76AB4 = 0u;
            g_empty_container_root = 0u;
            g_08D76AA8 = 0u;
            g_empty_container_begin = &g_empty_container_root;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_empty_container_is_ready));
            (void)libc_atexit(game, 0x0897D65Cu);
        }
    }
    return &g_empty_container;
}

GT_FUNCTION(0x08BEEA3Cu, push_text_pair_node, Word, (Game &game, Ptr<Object_08BEEA3C> node)) {
    if (node != 0u) {
        node->next = g_text_pair_free_list_head;
        g_text_pair_free_list_head = node;
    }
    return g_text_pair_free_list_head;
}

GT_FUNCTION(0x08BEEA58u, func_08BEEA58, Word, (Game &game, u32 self, Ptr<Object_0897E4F0_1> pointer, u32 argument_value)) {
    return mToolTipFace_call_member(game, self + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08BEEA60u, initialize_free_list_node, Word, (Game &game, Ptr<Object_08BEEA3C> self, u32 text_08CA33C8, Ptr<Object_08BEEA60_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->text = text_08CA33C8;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_text_pair_node(game, self);
}

// mToolTipFace_dispatch_value_to_members for the object that starts 0x38 bytes before `part`
GT_FUNCTION(0x08BEEA7Cu, func_08BEEA7C, Word, (Game &game, u32 part, u32 first, u32 second)) {
    return mToolTipFace_dispatch_value_to_members(game, part - 0x38u, first, second);
}

GT_FUNCTION(0x08BEEA84u, func_08BEEA84, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BEEA94u, func_08BEEA94, Word, (Game &)) {
    return table_08C8BF14;
}

GT_FUNCTION(0x08BEEAA0u, func_08BEEAA0, Word, (Game &)) {
    return 24u;
}

// Class_08CCE118_call_callback_with_empty_value(self, first, second): a value object made by Holder_make_empty in the frame goes to the function at
// self->+0x14 as (temp, first, 1, second), then is destroyed.
GT_FUNCTION(0x08BEEAA8u, Class_08CCE118_call_callback_with_empty_value, Word, (Game &game, Ptr<Object_08BEEA94> self, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    Holder_make_empty(game, address_of(temporary));
    call_pointer(game, self->callback, {address_of(temporary), first, 1u, second});
    return gt_core_holder_destroy(game, &temporary);
}

// passes the two words of a fixed pair on, through a copy on the stack
GT_FUNCTION(0x08BEEBB4u, register_fixed_function_member, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 extra, u32 handler)) {
    GT_FRAME(0x20u);
    const u32 pair_second = g_08C8BF2C;
    const u32 pair_first = method_08C8BF28[0u];
    put(game, frame.at(0u), pair_first);
    put(game, frame.at(4u), pair_second);
    register_function_member(game, owner, name, frame.at(0u), extra, handler);
}

GT_FUNCTION(0x08BEEBF0u, Class_08CCE118_destroy, Word, (Game &game, Ptr<Object_08BEEA94> self)) {
    self->method_table = methods_08CCE118;
    return func_08A982D4(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BEEC00u, Class_08CCE118_destroy_and_free, Void, (Game &game, Ptr<Object_08BEEA94> self)) {
    self->method_table = methods_08CCE118;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

// String_append_text(self, text, count) -> self: the libstdc++ copy-on-write string append(text, count). Over the maximum size
// throw_length_error(0x08CA3454) reports the length error; when the capacity is short or the rep is shared the rep is
// reallocated by reserve_byte_string_capacity(self, new length) (text keeps its offset when it points into the old buffer); the count
// bytes are copied (one inline, otherwise gt_libc_memcpy), and the rep's count and length are updated and the string ends
// with the terminator byte at 0x08CB7430.
GT_FUNCTION(0x08BEED1Cu, String_append_text, Void, (Game &game, Ptr<Object_08BEED1C> self, Ptr<u8> text, u32 count)) {
    if (count == 0u) return;
    GT_FRAME(0x20u);
    Ptr<u8> data = self->text;
    const u32 length = word(game, data - 0xCu);
    u32 capacity;
    if (0x3FFFFFFCu - length < count) capacity = static_cast<u32>(throw_length_error(game, text_08CA3454));
    else capacity = word(game, data - 8u);
    const u32 total = count + length;
    if (capacity < total || signed_of(word(game, data - 4u)) > 0) {
        if (text < data || data + length < text) {
            reserve_byte_string_capacity(game, pointer_cast<u32>(self), total);
            data = self->text;
        } else {
            const u32 offset = text - data;
            reserve_byte_string_capacity(game, pointer_cast<u32>(self), total);
            data = self->text;
            text = data + offset;
        }
    }
    const Ptr<Object_0880D054_2> end = data + word(game, data - 0xCu);
    if (count == 1u) end->buffer[0u] = *text;
    else gt_libc_memcpy(game, end, text, count);
    const Ptr<u8> current = self->text;
    put(game, current - 4u, 0u);
    put(game, current - 0xCu, total);
    current[total] = g_narrow_string_terminator;
}

// clear_string_list(list): destroys a circular list of 12-byte nodes whose [8] is the characters of a string representation: for every node the representation (characters - 0xC) that is not the shared empty
// one (D_08D74FD0) gets exchange_and_add(characters - 4, -1) (the reference count decrement); a result of 0 or less runs String_free_block(representation, &local); the node is freed by free_memory(node, 0xC, 4).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty list, a representation other than the shared empty one (the exchange_and_add decrement and, for an answer of 0 or less, String_free_block) and a list of more than one node; every compared node held the shared empty representation.
GT_FUNCTION(0x08BEEE28u, clear_string_list, Void, (Game &game, Ptr<Object_089613A8> head)) {
    GT_FRAME(0x30u);
    Ptr<Object_08BEEE28_next> node = pointer_cast<Object_08BEEE28_next>(head->next);
    if (node == head) return;
    for (;;) {
        const u32 characters = node->character_count;
        const Ptr<Object_08BEEE28_next> next = node->f0;
        const u32 representation = characters - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const u32 answer = exchange_and_add(game, characters - 4u, 0xFFFFFFFFu);
            if (!(signed_of(answer) > 0)) (void)String_free_block(game, representation);
        }
        free_memory(game, node);
        node = next;
        if (next == head) break;
    }
}

GT_FUNCTION(0x08BEEEC8u, mToolTipFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mToolTipFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

// swap_strings(p, q): swaps the words *p and *q (two string data pointers) after resetting a negative count (word +8 of data - 12) to 0 in each; v0
// = the old *p. Branches the routes do not take (checked against the asm by hand, reading the branch targets): a negative count in *p or in *q (reset
// to 0).
GT_FUNCTION(0x08BEEF60u, swap_strings, Void, (Game &game, Ptr<Object_08BEEF60> p, Ptr<u32> q)) {
    const Ptr<Object_08BEEF60_first_rep> first_rep = p->f0 - 12u;
    if (static_cast<s32>(first_rep->f8) < 0) first_rep->f8 = 0u;
    Ptr<Object_0880D054_2> second = *q;
    const Ptr<Object_08BEEF60_second_rep> second_rep = second - 12u;
    if (static_cast<s32>(second_rep->f8) < 0) {
        second_rep->f8 = 0u;
        second = *q;
    }
    const Ptr<Object_0880D054_2> first = p->f0;
    p->f0 = second;
    *q = first;
}

GT_FUNCTION(0x08BEEFA0u, get_empty_tooltip_face_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_empty_tooltip_face_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_empty_tooltip_face_property_map_is_ready)) != 0u) {
            g_empty_tooltip_face_property_map_end = &g_empty_tooltip_face_property_map_root;
            g_08D76AD8 = 0u;
            g_empty_tooltip_face_property_map_root = 0u;
            g_08D76ACC = 0u;
            g_empty_tooltip_face_property_map_begin = &g_empty_tooltip_face_property_map_root;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_empty_tooltip_face_property_map_is_ready));
            (void)libc_atexit(game, 0x0897FC38u);
        }
    }
    return &g_empty_tooltip_face_property_map;
}

GT_FUNCTION(0x08BEF020u, func_08BEF020, Word, (Game &game, u32 self)) {
    return mToolTipFace_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEF028u, mToolTipFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mToolTipFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEF030u, func_08BEF030, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = g_08D76AE8;
        g_08D76AE8 = node;
    }
    return g_08D76AE8;
}

// 0x08BEF08C (a0 = source, a1 = end, a2 = destination): copies floats from source to destination while the source advances
// (the source pointer is bumped in the delay slot of the null-destination test, so a null destination only skips the store
// once, and the destination still advances). v0 = the advanced destination.
GT_FUNCTION(0x08BEF08Cu, copy_float_range_for_vector_assignment, Void, (Game &game, Ptr<float> source, u32 end, Ptr<float> dest)) {
    if (source == end) return;
    Ptr<float> next = source;
    for (;;) {
        ++next;  // `addiu v1, v1, 4` sits in the delay slot of `beqz dest` and runs either way
        if (dest != 0u) *dest = *source;
        source = next;
        ++dest;
        if (next == end) break;
    }
}

// fill_zero_word_blocks(dest, count, source): count times: if (dest) *dest = *source (a word, re-read each time: dest may cover source); dest += 4.
// v0 = count.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count == 0 (v0 = 0 from the delay slot), and a null dest (the copy is skipped, the count and dest still advance in the delay slots).
GT_FUNCTION(0x08BEF0ECu, fill_zero_word_blocks, Void, (Game &game, Ptr<u32> dest, u32 count, Ptr<u32> source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) *dest = *source;
        ++dest;
    } while (count != done);
}

GT_FUNCTION(0x08BEF140u, func_08BEF140, Void, (Game &, Ptr<Object_08BEF140> cursor, u32 last)) {
    while (cursor != last) ++cursor;
}

GT_FUNCTION(0x08BEF1A8u, erase_word_vector_range, Void, (Game &game, Ptr<Object_08BEF1A8> vec, Ptr<u8> first, Ptr<u8> last)) {
    const u32 bytes = (last - first) & ~3u;
    const u32 tail = vec->end - last;
    GT_FRAME(0x30u);
    (void)gt_libc_memmove(game, first, last, tail);
    (void)func_08BEF140(game, tail + first, vec->end);
    vec->end -= bytes;
}

// Assignment of a vector of 4-byte elements (begin / end / capacity-end words at +0 / +4 / +8). count = other's element count. other == self: nothing.
// Capacity < count: a new block allocate_memory(count * 4, 4), copy_float_range_for_vector_assignment(other.begin, other.end, block, sp) copies, func_08BEEA84(begin, end, sp+3)
// destroys the old range, the old block is released with free_memory(begin, capacity bytes, 4) when it exists, begin = block,
// capacity-end = block + count * 4, end = begin + count * 4.
// Size >= count: gt_libc_memmove(begin, other.begin, count * 4) (a memmove), func_08BEF140(begin + count * 4, end, sp+2) destroys the tail,
// end = begin + count * 4.
// Size < count: gt_libc_memmove(begin, other.begin, size * 4), then copy_float_range_for_vector_assignment(other.begin + ((end - begin) & ~3), other.end, end, sp+1) copies the
// rest; end = begin + count * 4.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review):
// `other == self`; releasing an old block; the path where the size is not below the count.
GT_FUNCTION(0x08BEF574u, assign_float_vector, Void, (Game &game, Ptr<Object_089ACCA0_1> self, Ptr<Object_08A0A12C_1> other)) {
    GT_FRAME(0x40u);
    if (other == self) {
        return;
    }
    const Ptr<Object_08984824_answer> begin = self->begin;
    const Ptr<u8> other_begin = other->begin;
    const u32 other_end = other->end;
    const u32 capacity = static_cast<u32>(signed_of(bits(self->storage_end) - begin) >> 2);
    const u32 other_bytes = other_end - other_begin;
    const u32 count = static_cast<u32>(signed_of(other_bytes) >> 2);
    const u32 count_bytes = count << 2;
    u32 new_size_bytes;
    if (capacity < count) {
        const Ptr<Object_08984824_answer> block = allocate_memory(game, count_bytes, 4u);
        copy_float_range_for_vector_assignment(game, pointer_cast<float>(other_begin), other_end, address_of(block->f0[0u]));
        func_08BEEA84(game, self->begin, self->end);
        const Ptr<Object_08984824_answer> old = self->begin;
        if (old != 0u) (void)free_memory(game, old);
        bits(self->storage_end) = block + count_bytes;
        self->begin = block;
        new_size_bytes = count_bytes;
    } else {
        const u32 size = static_cast<u32>(signed_of(self->end - begin) >> 2);
        if (!(size < count)) {
            gt_libc_memmove(game, pointer_cast<u8>(begin), other_begin, other_bytes);
            func_08BEF140(game, begin + other_bytes, self->end);
            new_size_bytes = count << 2;
        } else {
            gt_libc_memmove(game, pointer_cast<u8>(begin), other_begin, size << 2);
            const Ptr<Object_08984824_answer> end = self->end;
            const u32 used_bytes = (end - self->begin) & ~3u;
            copy_float_range_for_vector_assignment(game, other->begin + used_bytes, other->end, address_of(end->f0[0u]));
            new_size_bytes = count << 2;
        }
    }
    self->end = new_size_bytes + self->begin;
}

GT_FUNCTION(0x08BEF868u, Class_08CCE190_destroy, Void, (Game &game, Ptr<Object_08A0B264> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BEF8CC: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEF8CCu, Class_08CCE190_destroy_and_delete, Void, (Game &game, Ptr<Object_08A0B264> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08A0B264> self = value;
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

GT_FUNCTION(0x08BEF940u, Class_08CCE178_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BEF9A4: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEF9A4u, Class_08CCE178_destroy_and_delete, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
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

GT_FUNCTION(0x08BEFC30u, func_08BEFC30, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BEFCDCu, func_08BEFCDC, Word, (Game &game, Ptr<Object_08BEFCDC> node)) {
    if (node != 0u) {
        node->next = g_08D76B10;
        g_08D76B10 = node;
    }
    return g_08D76B10;
}

// mTextFace_call_member for the object that starts 0x38 bytes before `part`
GT_FUNCTION(0x08BEFCF8u, func_08BEFCF8, Word, (Game &game, u32 part, Ptr<Object_08988FBC_1> pointer, u32 argument_value)) {
    return mTextFace_call_member(game, part - 0x38u, pointer, argument_value);
}

// mTextFace_dispatch_value_to_members for the object that starts 0x38 bytes before `part`
GT_FUNCTION(0x08BEFD00u, func_08BEFD00, Word, (Game &game, u32 part, u32 first, u32 second)) {
    return mTextFace_dispatch_value_to_members(game, part - 0x38u, first, second);
}

// func_XXXXXXXX (node initialiser: see node_init_then (the tail target).)
GT_FUNCTION(0x08BEFD08u, set_and_push_node, Word, (Game &game, Ptr<Object_08BEFCDC> self, u32 value, Ptr<Object_08BEFD08_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return func_08BEFCDC(game, self);
}

GT_FUNCTION(0x08BEFD24u, func_08BEFD24, Word, (Game &)) {
    return table_text_face_default_text;
}

GT_FUNCTION(0x08BEFD30u, func_08BEFD30, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BEFD38u, func_08BEFD38, Word, (Game &)) {
    return table_text_face_default_text;
}

GT_FUNCTION(0x08BEFD44u, func_08BEFD44, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BEFD4Cu, func_08BEFD4C, Word, (Game &, Ptr<u32> first)) {
    return first;
}

GT_FUNCTION(0x08BEFDECu, func_08BEFDEC, Word, (Game &)) {
    return table_text_face_default_text;
}

GT_FUNCTION(0x08BEFDF8u, func_08BEFDF8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08BEFE00u, func_08BEFE00, Void, (Game &)) {
}

GT_FUNCTION(0x08BEFE08u, read_color_from_array, Void, (Game &game, Ptr<float> self, Ptr<Object_08A03ED8_1> holder)) {
    GT_FRAME(0x10u);
    get_color_from_array(game, self, holder);
}

GT_FUNCTION(0x08BEFEB0u, func_08BEFEB0, DoubleWord, (Game &game, Ptr<Object_08BEFEB0> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BEFEF8u, Class_08CCE210_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE210;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BEFF08u, Class_08CCE210_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE210;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

} // namespace gt::game
