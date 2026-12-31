// Functions from 08BFC000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BFCB14u, func_08BFCB14, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFCB24u, Class_08CCED20_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFCC68u, func_08BFCC68, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BFCC68_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8C7E4;
    const u32 static_lo = method_08C8C7E0[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BFCB60(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BFCCB0u, func_08BFCCB0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFCCC0u, Class_08CCECD8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFCE04u, func_08BFCE04, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BFCE04_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8C7EC;
    const u32 static_lo = method_08C8C7E8[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BFCCFC(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BFCE4Cu, func_08BFCE4C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFCE5Cu, Class_08CCEC48_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFCFA0u, func_08BFCFA0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BFCFA0_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8C7F4;
    const u32 static_lo = method_08C8C7F0[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BFCE98(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BFCFE8u, func_08BFCFE8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFCFF8u, Class_08CCEB28_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFD13Cu, register_mrendercontext_bound_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BFD13C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8C7FC;
    const u32 static_lo = method_08C8C7F8[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BFD034(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BFD184u, func_08BFD184, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFD194u, Class_08CCEAE0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFD1D0u, func_08BFD1D0, Word, (Game &game, Ptr<Object_08BFD1D0> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 4)) | (bit << 4);
    self->flags = value;
    return value;
}

GT_FUNCTION(0x08BFD1E4u, func_08BFD1E4, Word, (Game &game, Ptr<Object_08BFD1E4> node)) {
    if (node != 0u) {
        node->next = g_list_node_head_f;
        g_list_node_head_f = node;
    }
    return g_list_node_head_f;
}

// mProject_call_member for a pointer to the part 0x38 bytes into the object
GT_FUNCTION(0x08BFD200u, func_08BFD200, Word, (Game &game, u32 part, Ptr<Object_089B3448_1> pointer, u32 argument_value)) {
    return mProject_call_member(game, part - 0x38u, pointer, argument_value);
}

// func_XXXXXXXX (node initialiser: see node_init_then (the tail target).)
GT_FUNCTION(0x08BFD208u, init_mproject_global_node, Word, (Game &game, Ptr<Object_08BFD1E4> self, u32 text_08CA563C, Ptr<Object_08BFD208_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->text = text_08CA563C;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return func_08BFD1E4(game, self);
}

// The last position <= `from` of the byte `character` (compared as a signed byte) in the string text[0] (length at data - 0xC); -1 when there is
// none or the string is empty.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty string (-1 at once) and a `from`
// below length - 1 (`from` is kept).
GT_FUNCTION(0x08BFD224u, find_last_char_2, Word, (Game &game, Ptr<u32> text, u32 character, u32 from)) {
    const Ptr<Object_0897783C_object> data = *text;
    const u32 length = word(game, data - 0xCu);
    const s32 wanted = static_cast<s8>(character & 0xFFu);
    Ptr<u8> found = 0xFFFFFFFFu;
    if (length != 0u) {
        u32 last = length - 1u;
        if (from < last) last = from;
        const u32 count = last + 1u;
        for (u32 taken = 0u; taken != count; ++taken) {
            const Ptr<u8> position = count - 1u - taken;
            if (static_cast<s8>(u8_at(game, (data + position))) == wanted) {
                found = position;
                break;
            }
        }
    }
    return found;
}

GT_FUNCTION(0x08BFD278u, get_project_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_project_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_project_map_is_ready)) != 0u) {
            g_project_map_right = &g_project_map_color;
            g_project_map_count = 0u;
            g_project_map_color = 0u;
            g_project_map_root = 0u;
            g_project_map_left = &g_project_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_project_map_is_ready));
            (void)libc_atexit(game, 0x089B3A08u);
        }
    }
    return &g_project_property_map;
}

GT_FUNCTION(0x08BFD2F8u, func_08BFD2F8, Word, (Game &game, u32 self)) {
    return mProject_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFD300u, mProject_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mProject_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFD308u, mProject_destroy_from_part, Word, (Game &game, u32 self)) {
    return mProject_destroy(game, self + 0xFFFFFFC8u);
}

// Class_08CCD990_destroy with other constants:
GT_FUNCTION(0x08BFD310u, Class_08CCED90_destroy, Void, (Game &game, Ptr<Object_08A189C0> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08BFD374: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BFD374u, Class_08CCED90_destroy_2, Void, (Game &game, Ptr<Object_08A189C0> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08A189C0> self = value;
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

GT_FUNCTION(0x08BFD3E8u, func_08BFD3E8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BFD400u, func_08BFD400, Word, (Game &)) {
    return data_08C8C924;
}

GT_FUNCTION(0x08BFD40Cu, func_08BFD40C, Word, (Game &)) {
    return 24u;
}

// Jumps to the handler stored at self+0x14 with a1 as its argument.
GT_FUNCTION(0x08BFD414u, func_08BFD414, Word, (Game &game, Ptr<Object_08BFD400> self, u32 a1)) {
    const u32 handler = self->handler;
    return call_address(game, handler, {a1}).v0;
}

GT_FUNCTION(0x08BFD420u, mProgressFace_get_raw_mode, Word, (Game &game, Ptr<mProgressFace> self)) {
    return self->raw_mode;
}

GT_FUNCTION(0x08BFD428u, mProgressFace_set_raw_mode, Void, (Game &game, Ptr<mProgressFace> self, u32 value)) {
    self->raw_mode = value;
}

GT_FUNCTION(0x08BFD430u, mProgressFace_get_progress, Word, (Game &, u32 self)) {
    return self + 556u;
}

GT_FUNCTION(0x08BFD438u, func_08BFD438, Word, (Game &)) {
    return data_08C8C924;
}

GT_FUNCTION(0x08BFD444u, func_08BFD444, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFD44Cu, func_08BFD44C, Word, (Game &)) {
    return data_08C8C924;
}

GT_FUNCTION(0x08BFD458u, func_08BFD458, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFD4F8u, func_08BFD4F8, DoubleWord, (Game &game, Ptr<Object_08BFD4F8> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BFD540u, mProgressFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mProgressFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFD548u, mProgressFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mProgressFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFD550u, register_callback_function_member, Void, (Game &game, Ptr<Object_08808D54> target, u32 source, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    const Ptr<Object_08BFD400> object = allocate_memory(game, 24u, 4u);
    (void)Class_08CD42B8_construct(game, address_of(object->method_table), source);
    object->method_table = methods_08CCEDA8;
    object->handler = extra;
    local_0 = object;
    (void)func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    (void)call_method_with_resolved_value(game, target, &local_4);
    gt_core_holder_destroy(game, &local_4.value_holder);
}

GT_FUNCTION(0x08BFD8DCu, func_08BFD8DC, Word, (Game &game, Ptr<Object_08BFD400> self)) {
    self->method_table = methods_08CD4610;
    return func_08A86D24(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BFD8ECu, Class_08CCEDA8_destroy, Void, (Game &game, Ptr<Object_08BFD400> self)) {
    self->method_table = methods_08CD4610;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A86D24u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFD928u, func_08BFD928, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE9A0;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFD938u, Class_08CCEDF0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE9A0;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFD974u, func_08BFD974, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFD984u, Class_08CCEE38_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

// Class_08CCE958_get_chained_holder_value with other constants:
GT_FUNCTION(0x08BFDC6Cu, Class_08CCEDF0_get_chained_holder_value, Word, (Game &game, Ptr<Object_08BFDC6C> self, u32 out, Ptr<Object_08BFDC6C_2> holder)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    const u32 delta = self->f18;
    const u32 base = holder->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08BFDC6C_object> object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(game, object->method_table + pointer);
    const u32 first = call_pointer(game, method, {object, pointer, base, delta}).v0;
    const u32 second_delta = self->second_delta;
    const Ptr<Object_08BFDC6C_second> second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(game, second->method_table + self->f1C);
    else
        target = self->f1C;
    const Ptr<u32> value = call_pointer(game, target, {second, first}).v0;
    Holder_copy_3(game, sp, value);
    copy_holder_via_temporary(game, sp + 4u, sp);
    if (out != sp + 4u) gt_core_holder_reset(game, out, word(game, sp + 4u));
    gt_core_holder_destroy(game, sp + 4u);
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08BFDEC4u, mParallelActor_destroy_from_part, Word, (Game &game, u32 self)) {
    return mParallelActor_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFDECCu, mParallelActor_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mParallelActor_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFDED4u, mOptionMenu_is_popuped, Word, (Game &game, Ptr<Object_08BFDED4> self)) {
    return self->is_popuped;
}

GT_FUNCTION(0x08BFDEDCu, func_08BFDEDC, Word, (Game &game, Ptr<Object_08BFDEDC> node)) {
    if (node != 0u) {
        node->next = g_list_node_head_g;
        g_list_node_head_g = node;
    }
    return g_list_node_head_g;
}

// mOptionMenu_call_member for a pointer to the part 0x38 bytes into the object
GT_FUNCTION(0x08BFDEF8u, func_08BFDEF8, Word, (Game &game, u32 part, Ptr<Object_089B5994_1> pointer, u32 argument_value)) {
    return mOptionMenu_call_member(game, part - 0x38u, pointer, argument_value);
}

GT_FUNCTION(0x08BFDF00u, init_moptionmenu_global_node, Word, (Game &game, Ptr<Object_08BFDEDC> self, u32 value, Ptr<Object_08BFDF00_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return func_08BFDEDC(game, self);
}

GT_FUNCTION(0x08BFDF1Cu, func_08BFDF1C, Word, (Game &)) {
    return table_layout_children_default_text;
}

GT_FUNCTION(0x08BFDF28u, func_08BFDF28, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BFDF30u, func_08BFDF30, Word, (Game &)) {
    return table_layout_children_default_text;
}

GT_FUNCTION(0x08BFDF3Cu, func_08BFDF3C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BFDFD0u, func_08BFDFD0, DoubleWord, (Game &game, Ptr<Object_08BFDFD0> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BFE1D0u, mOptionMenu_destroy_from_part, Word, (Game &game, u32 self)) {
    return mOptionMenu_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFE1D8u, mOptionMenu_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mOptionMenu_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFE2E8u, func_08BFE2E8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BFE2E8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8C9AC;
    const u32 static_lo = method_08C8C9A8[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    make_native_method_returning_word(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BFE438u, func_08BFE438, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BFE438_2> second, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 second_hi = second->f4;
    const u32 second_lo = second->f0;
    const u32 static_hi = g_08C8C9B4;
    const u32 static_lo = method_08C8C9B0[0u];
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BFE330(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BFE484u, func_08BFE484, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFE494u, Class_08CCEE80_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFE4D0u, func_08BFE4D0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFE4E0u, Class_08CCEEC8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFE51Cu, get_option_menu_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_option_menu_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_option_menu_is_ready)) != 0u) {
            g_option_menu_map_right = &g_option_menu_map_color;
            g_option_menu_map_count = 0u;
            g_option_menu_map_color = 0u;
            g_option_menu_map_root = 0u;
            g_option_menu_map_left = &g_option_menu_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_option_menu_is_ready));
            (void)libc_atexit(game, 0x089B72E4u);
        }
    }
    return &g_option_menu_property_map;
}

GT_FUNCTION(0x08BFE59Cu, func_08BFE59C, Word, (Game &game, u32 self)) {
    return mOptionMenu_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFE5A4u, func_08BFE5A4, Word, (Game &game, Ptr<Object_08BFE5A4> node)) {
    if (node != 0u) {
        node->next = g_list_node_head_h;
        g_list_node_head_h = node;
    }
    return g_list_node_head_h;
}

// mNodeGroup_call_member for a pointer to the part 0x38 bytes into the object
GT_FUNCTION(0x08BFE5C0u, func_08BFE5C0, Word, (Game &game, u32 part, Ptr<Object_089B9370_1> pointer, u32 argument_value)) {
    return mNodeGroup_call_member(game, part - 0x38u, pointer, argument_value);
}

GT_FUNCTION(0x08BFE5C8u, init_mnodegroup_global_node, Word, (Game &game, Ptr<Object_08BFE5A4> self, u32 value, Ptr<Object_08BFE5C8_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return func_08BFE5A4(game, self);
}

GT_FUNCTION(0x08BFE5E4u, mNodeGroup_destroy_from_part, Word, (Game &game, u32 self)) {
    return mNodeGroup_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFE5ECu, mNodeGroup_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mNodeGroup_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFE5F4u, get_node_group_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_node_group_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_node_group_is_ready)) != 0u) {
            g_node_group_map_right = &g_node_group_map_color;
            g_node_group_map_count = 0u;
            g_node_group_map_color = 0u;
            g_node_group_map_root = 0u;
            g_node_group_map_left = &g_node_group_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_node_group_is_ready));
            (void)libc_atexit(game, 0x089B9C6Cu);
        }
    }
    return &g_node_group_property_map;
}

GT_FUNCTION(0x08BFE674u, func_08BFE674, Word, (Game &game, u32 self)) {
    return mNodeGroup_property_map(game, self + 0xFFFFFFC8u);
}

// Bit field of the word at self+0x60.
GT_FUNCTION(0x08BFE67Cu, mNode_get_has_script, Word, (Game &game, Ptr<mNode> self)) {
    const u32 flags = self->flags;
    return (flags >> 2u) & 0x1u;
}

// Sets flag bit 2 of the word at +0x60 from enabled.
GT_FUNCTION(0x08BFE688u, mNode_set_has_script, Word, (Game &game, Ptr<mNode> self, u32 enabled)) {
    const u32 flags = (self->flags & ~(1u << 2u)) | ((enabled & 1u) << 2u);
    self->flags = flags;
    return flags;
}

GT_FUNCTION(0x08BFE69Cu, mNode_get_is_component, Word, (Game &game, Ptr<mNode> self)) {
    return (self->flags >> 3) & 1u;
}

// mRootWindow_set_navigate_start_front with other constants:
GT_FUNCTION(0x08BFE6A8u, mNode_set_is_component, Word, (Game &game, Ptr<mNode> self, u32 enabled)) {
    const u32 flags = (self->flags & ~(1u << 3u)) | ((enabled & 1u) << 3u);
    self->flags = flags;
    return flags;
}

GT_FUNCTION(0x08BFE6BCu, func_08BFE6BC, Word, (Game &game, Ptr<Object_08BFE6BC> node)) {
    if (node != 0u) {
        node->next = g_list_node_head_i;
        g_list_node_head_i = node;
    }
    return g_list_node_head_i;
}

// mNode_call_member for a pointer to the part 0x38 bytes into the object
GT_FUNCTION(0x08BFE6D8u, func_08BFE6D8, Word, (Game &game, u32 part, Ptr<Object_089BA54C_1> pointer, u32 argument_value)) {
    return mNode_call_member(game, part - 0x38u, pointer, argument_value);
}

GT_FUNCTION(0x08BFE6E0u, init_mnode_global_node, Word, (Game &game, Ptr<Object_08BFE6BC> self, u32 name, Ptr<Object_08BFE6E0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->name = name;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return func_08BFE6BC(game, self);
}

GT_FUNCTION(0x08BFE6FCu, func_08BFE6FC, Word, (Game &)) {
    return data_08C8C9FC;
}

GT_FUNCTION(0x08BFE708u, func_08BFE708, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFE710u, func_08BFE710, Word, (Game &)) {
    return data_08C8C9FC;
}

GT_FUNCTION(0x08BFE71Cu, func_08BFE71C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFE7BCu, func_08BFE7BC, Word, (Game &)) {
    return data_08C8C9FC;
}

GT_FUNCTION(0x08BFE7C8u, func_08BFE7C8, Word, (Game &)) {
    return 36u;
}

// Looks up the key at *object in the tree at a0+8 (nodes: left +8, right +0xC, key +0x10): the lower-bound node when its key equals it,
// else the header a0+4 (the end).
GT_FUNCTION(0x08BFE8D8u, find_entry_table_node_by_key, Word, (Game &game, Ptr<Object_08BFE8D8> header, Ptr<Object_08BFE8D8_1> object)) {
    const Ptr<Object_08BFE8D8_best> end = address_of(header->end_node);
    Ptr<Object_08BFE8D8_best> best = end;
    Ptr<Object_08BFE8D8_best> node = header->end_node.f4;
    u32 key = 0u;
    if (node != 0u) {
        key = object->key;
        while (node != 0u) {
            if (node->key < key) {
                node = node->fC;
            } else {
                best = node;
                node = node->f8;
            }
        }
    }
    const bool found = best != end && !(key < best->key);
    return found ? best : end;
}

GT_FUNCTION(0x08BFED5Cu, func_08BFED5C, DoubleWord, (Game &game, Ptr<Object_08BFED5C> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BFEE20u, mNode_destroy_from_part, Word, (Game &game, u32 self)) {
    return mNode_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFEE28u, mNode_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mNode_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFF128u, func_08BFF128, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFF138u, Class_08CCEF20_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFF624u, get_mnode_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_mnode_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_mnode_map_is_ready)) != 0u) {
            g_mnode_map_right = &g_mnode_map_color;
            g_mnode_map_count = 0u;
            g_mnode_map_color = 0u;
            g_mnode_map_root = 0u;
            g_mnode_map_left = &g_mnode_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_mnode_map_is_ready));
            (void)libc_atexit(game, 0x089BCC48u);
        }
    }
    return &g_mnode_property_map;
}

GT_FUNCTION(0x08BFF6A4u, func_08BFF6A4, Word, (Game &game, u32 self)) {
    return mNode_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFF8D4u, func_08BFF8D4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFF8E4u, Class_08CCEFB0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFFA28u, register_mnode_bound_method, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BFFA28_2> second, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 second_hi = second->second_hi;
    const u32 second_lo = second->second_lo;
    const u32 static_hi = g_08C8CAA4;
    const u32 static_lo = method_08C8CAA0[0u];
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return make_u32_native_method_3(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BFFA74u, func_08BFFA74, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFFA84u, Class_08CCEF68_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFFAC0u, func_08BFFAC0, Word, (Game &game, Ptr<Object_08BFFAC0> self)) {
    return self->f240;
}

GT_FUNCTION(0x08BFFAC8u, func_08BFFAC8, Void, (Game &game, Ptr<Object_08BFFAC8> self, u32 value)) {
    self->f240 = value;
}

GT_FUNCTION(0x08BFFAD0u, push_named_global_list_node, Word, (Game &game, Ptr<Object_08BFFAD0> node)) {
    if (node != 0u) {
        node->next = g_named_global_list_head;
        g_named_global_list_head = node;
    }
    return g_named_global_list_head;
}

// mMovieFace_call_member for a pointer to the part 0x38 bytes into the object
GT_FUNCTION(0x08BFFAECu, func_08BFFAEC, Word, (Game &game, u32 part, Ptr<Object_089BE884_1> pointer, u32 argument_value)) {
    return mMovieFace_call_member(game, part - 0x38u, pointer, argument_value);
}

// mMovieFace_dispatch_value_to_members for a pointer to the part 0x38 bytes into the object
GT_FUNCTION(0x08BFFAF4u, func_08BFFAF4, Word, (Game &game, u32 part, u32 first, u32 second)) {
    return mMovieFace_dispatch_value_to_members(game, part - 0x38u, first, second);
}

// Passes two words, copied to the stack, to the worker.
GT_FUNCTION(0x08BFFBCCu, call_member_with_static_binding, Void, (Game &game, u32 destination, u32 source, u32 count, u32 argument)) {
    const u32 second_word = g_08C8CAF0;
    const u32 first_word = method_08C8CAEC[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second_word);
    put(game, frame.at(0x0u), first_word);
    call_member_with_query(game, destination, source, count, argument, frame.at(0x0u));
}

GT_FUNCTION(0x08BFFC00u, mMovieFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mMovieFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFFC08u, mMovieFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mMovieFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

// call_member_with_static_binding with other constants:
GT_FUNCTION(0x08BFFCB0u, mMovieFace_interlace, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8CB08;
    const u32 first = method_08C8CB04[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_and_dispatch_call(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08BFFCE4u, get_movie_face_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_movie_face_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_movie_face_is_ready)) != 0u) {
            g_08D76D74 = &g_movie_face_map_color;
            g_08D76D78 = 0u;
            g_movie_face_map_color = 0u;
            g_movie_face_map_root = 0u;
            g_08D76D70 = &g_movie_face_map_color;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_movie_face_is_ready));
            (void)libc_atexit(game, 0x089C062Cu);
        }
    }
    return &g_movie_face_property_map;
}

GT_FUNCTION(0x08BFFD64u, func_08BFFD64, Word, (Game &game, u32 self)) {
    return mMovieFace_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFFD6Cu, func_08BFFD6C, Word, (Game &)) {
    return data_08C8CB0C;
}

GT_FUNCTION(0x08BFFD78u, func_08BFFD78, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08BFFD80u, mMoveActor_get_ratio, Float, (Game &game, Ptr<mMoveActor> self)) {
    return self->ratio;
}

GT_FUNCTION(0x08BFFD88u, mMoveActor_set_ratio, Void, (Game &game, Ptr<Object_08BFFD88> self, float value)) {
    self->ratio = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08BFFD90u, mMoveActor_get_repeat, Word, (Game &game, Ptr<mMoveActor> self)) {
    return self->repeat;
}

GT_FUNCTION(0x08BFFD98u, mMoveActor_set_repeat, Void, (Game &game, Ptr<mMoveActor> self, u32 value)) {
    self->repeat = value;
}

GT_FUNCTION(0x08BFFDA0u, mMoveActor_get_linear, Word, (Game &game, Ptr<mMoveActor> self)) {
    return self->linear;
}

GT_FUNCTION(0x08BFFDA8u, mMoveActor_set_linear, Void, (Game &game, Ptr<mMoveActor> self, u32 value)) {
    self->linear = value;
}

GT_FUNCTION(0x08BFFDB0u, mMoveActor_get_flip, Word, (Game &game, Ptr<mMoveActor> self)) {
    return self->flip;
}

GT_FUNCTION(0x08BFFDB8u, mMoveActor_set_flip, Void, (Game &game, Ptr<mMoveActor> self, u32 value)) {
    self->flip = value;
}

GT_FUNCTION(0x08BFFDC0u, push_name_pair_global_node, Word, (Game &game, Ptr<Object_08BFFDC0> node)) {
    if (node != 0u) {
        node->next = g_name_pair_node_list;
        g_name_pair_node_list = node;
    }
    return g_name_pair_node_list;
}

// calls mMoveActor_call_member on the object that begins 0x38 bytes before `subobject`
GT_FUNCTION(0x08BFFDDCu, func_08BFFDDC, Word, (Game &game, u32 subobject, Ptr<Object_089C1778_1> pointer, u32 argument_value)) {
    return mMoveActor_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08BFFDE4u, init_mmoveactor_global_node, Word, (Game &game, Ptr<Object_08BFFDC0> self, u32 name, Ptr<Object_08BFFDE4_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->name = name;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_name_pair_global_node(game, self);
}

GT_FUNCTION(0x08BFFE00u, func_08BFFE00, Word, (Game &)) {
    return data_08C8CB10;
}

GT_FUNCTION(0x08BFFE0Cu, func_08BFFE0C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFFE14u, func_08BFFE14, Word, (Game &)) {
    return data_08C8CB10;
}

GT_FUNCTION(0x08BFFE20u, func_08BFFE20, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFFEC0u, func_08BFFEC0, DoubleWord, (Game &game, Ptr<Object_08BFFEC0> self)) {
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
