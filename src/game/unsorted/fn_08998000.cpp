// Functions from 08998000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x0899865C (a0 = the object): chains to the base at 0x089946BC, installs the vtable 0x08CCBE20 at +0 and 0x08CCC078 at +0x38, sets the flag word
// at +0x12C (low three bits cleared, bits 3-4 = 2), the floats 0.3 and 10.0 at +0x124 and +0x128, clears +0x120 and +0x130..+0x154 and two 12-byte
// records at +0x158, copies the pair at 0x08C8C260 to +0x170 and +0x174, sets 1.0 at +0x178 and zero at +0x17C, calls 0x08A76AA0(+0x180, the
// pair's first word) and 0x089D8A54(+0x184), and clears +0x188.
GT_FUNCTION(0x0899865Cu, mScrollClip_construct, Void, (Game &game, Ptr<Object_089699D8> self)) {
    GT_FRAME(0x10u);
    {
        mScrollable_construct_2(game, pointer_cast<mScrollable>(self));
    }
    u32 flags = self->f12C & ~7u;
    self->method_table = pointer_cast<Object_089699D8_0>(methods_of_mScrollClip);
    flags = (flags & ~0x18u) | ((2u & 3u) << 3);
    self->secondary_method_table = methods_08CCC078;
    self->ease_factor = std::bit_cast<float>(0x3E99999Au);
    self->speed = std::bit_cast<float>(0x41200000u);
    self->f12C = flags;
    self->mode = 0u;
    for (u32 offset = 0x130u; offset <= 0x154u; offset += 4u) put(game, self + offset, 0u);
    for (u32 i = 0; i < 2; ++i) {
        const Ptr<Object_0899796C_record> record = self + 0x158u + 0xCu * i;
        record->f0 = 0u;
        record->f4 = 0u;
        record->f8 = 0u;
    }
    const Ptr<Object_0899865C_pair_value> pair_value = pointer_cast<Object_0899865C_pair_value>(&g_scroll_clip_global);
    const u32 first = pair_value->f0;
    const u32 second = pair_value->f4;
    self->f174 = second;
    put(game, self + 0x170u, first);
    self->follow_path_position = std::bit_cast<float>(0x3F800000u);
    self->f17C = 0u;
    Holder_make_empty(game, self + 0x180u);
    func_089D8A54(game, self + 0x184u);
    self->f188 = 0.0f;
}

GT_FUNCTION(0x08998758u, mScrollClip_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089699D8> object = allocate_memory(game, 0x190u, 0x4u);
    mScrollClip_construct(game, object);
    put(game, frame.at(0u), object);
    func_089948F4(game, out, frame.at(0u));
}

GT_FUNCTION(0x089987A8u, mScrollClip_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mScrollClip_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089987E8u, mScrollClip_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_089699D8> object = allocate_memory(game, 0x190u, 4u);
    mScrollClip_construct(game, object);
    put(game, block, object);
    return func_089948F4(game, out, block);
}

// Script-binding setup of the object `self`: names it, stores a retained object at +0x38, then registers its properties
// and methods.
GT_FUNCTION(0x08998CF4u, mScrollClip_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0xF0u);
    GT_LOCAL(u32[2], local_8, 8u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    GT_LOCAL(u32[2], local_20, 0x20u);
    GT_LOCAL(u32[2], local_28, 0x28u);
    GT_LOCAL(u32[2], local_30, 0x30u);
    GT_LOCAL(u32[2], local_38, 0x38u);
    GT_LOCAL(u32[2], local_40, 0x40u);
    GT_LOCAL(u32[2], local_48, 0x48u);
    GT_LOCAL(u32[2], local_50, 0x50u);
    GT_LOCAL(Object_08BF3104_2, local_58, 0x58u);
    GT_LOCAL(Object_08BF32A0_2, local_60, 0x60u);
    GT_LOCAL(Object_08BF32A0_2, local_68, 0x68u);
    GT_LOCAL(u32[2], local_70, 0x70u);
    GT_LOCAL(u32[2], local_78, 0x78u);
    GT_LOCAL(u32[2], local_80, 0x80u);
    GT_LOCAL(u32[2], local_88, 0x88u);
    GT_LOCAL(u32[2], local_90, 0x90u);
    GT_LOCAL(u32[2], local_98, 0x98u);
    GT_LOCAL(u32[2], local_A0, 0xA0u);
    GT_LOCAL(u32[2], local_A8, 0xA8u);
    GT_LOCAL(u32[2], local_B0, 0xB0u);
    GT_LOCAL(u32[2], local_B8, 0xB8u);
    GT_LOCAL(u32[2], local_C0, 0xC0u);
    GT_LOCAL(u32[2], local_C8, 0xC8u);
    GT_LOCAL(Object_08BF2294_2, local_D0, 0xD0u);
    GT_LOCAL(Object_08BF3104_2, local_D8, 0xD8u);

    const u32 name = frame.at(4u);
    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 set_name = table->registration_method;
    String_from_text(game, name, text_08CA43BC, frame.at(1u));
    call_pointer(game, set_name, {self, name});

    // The temporary string is released unless it is the shared empty one.
    const u32 characters = word(game, name);
    const u32 header = characters - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 uses_before = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
        if (uses_before <= 0) String_free_block(game, header);
    }

    const Ptr<Object_08808D54> object = mScrollable_the_class(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, object);

    register_method_by_symbol(game, self, &g_method_symbol, 0x089987A8u);

    {
        const u32 high = g_08C8C354;
        const u32 low = method_08C8C350[0u];
        local_D8.f0 = low;
        local_D8.f4 = high;
        add_method_binding(game, self, text_08CA4444, &local_D8);
    }
    {
        const u32 high = g_08C8C34C;
        const u32 low = method_08C8C348[0u];
        local_D0.f0 = low;
        local_D0.f4 = high;
        add_scroll_clip_native_method(game, self, text_08CA4454, &local_D0);
    }
    {
        const u32 first_high = g_08C8C344;
        const u32 second_high = g_08C8C33C;
        const u32 first_low = method_08C8C340[0u];
        const u32 second_low = method_08C8C338[0u];
        local_C8[0] = first_low;
        local_C8[1] = first_high;
        local_C0[0] = second_low;
        local_C0[1] = second_high;
        func_08BF2130(game, self, text_08CA4300, address_of(local_C8[0]), address_of(local_C0[0]));
    }
    {
        const u32 first_high = g_08C8C334;
        const u32 second_high = g_08C8C32C;
        const u32 first_low = method_08C8C330[0u];
        const u32 second_low = method_08C8C328[0u];
        local_B8[0] = first_low;
        local_B8[1] = first_high;
        local_B0[0] = second_low;
        local_B0[1] = second_high;
        func_08BF1E38(game, self, text_08CA4314, address_of(local_B8[0]), address_of(local_B0[0]));
    }
    {
        const u32 first_high = g_08C8C324;
        const u32 second_high = g_08C8C31C;
        const u32 first_low = method_08C8C320[0u];
        const u32 second_low = method_08C8C318[0u];
        local_A8[0] = first_low;
        local_A8[1] = first_high;
        local_A0[0] = second_low;
        local_A0[1] = second_high;
        func_08BF1E38(game, self, text_08CA4328, address_of(local_A8[0]), address_of(local_A0[0]));
    }
    {
        const u32 first_high = g_08C8C314;
        const u32 second_high = g_08C8C30C;
        const u32 first_low = method_08C8C310[0u];
        const u32 second_low = method_08C8C308[0u];
        local_98[0] = first_low;
        local_98[1] = first_high;
        local_90[0] = second_low;
        local_90[1] = second_high;
        func_08BF1FB4(game, self, text_08CA434C, address_of(local_98[0]), address_of(local_90[0]));
    }
    {
        const u32 first_high = g_08C8C304;
        const u32 second_high = g_08C8C2FC;
        const u32 first_low = method_08C8C300[0u];
        const u32 second_low = method_08C8C2F8[0u];
        local_88[0] = first_low;
        local_88[1] = first_high;
        local_80[0] = second_low;
        local_80[1] = second_high;
        func_08BF1FB4(game, self, text_08CA435C, address_of(local_88[0]), address_of(local_80[0]));
    }
    {
        const u32 first_high = g_08C8C2F4;
        const u32 second_high = g_08C8C2EC;
        const u32 first_low = method_08C8C2F0[0u];
        const u32 second_low = method_08C8C2E8[0u];
        local_78[0] = first_low;
        local_78[1] = first_high;
        local_70[0] = second_low;
        local_70[1] = second_high;
        func_08BF1E38(game, self, text_08CA445C, address_of(local_78[0]), address_of(local_70[0]));
    }
    {
        const u32 high = g_08C8C2E4;
        const u32 low = method_08C8C2E0[0u];
        local_68.f0 = low;
        local_68.f4 = high;
        add_named_native_method(game, self, text_08CA4474, &local_68);
    }
    {
        const u32 high = g_08C8C2DC;
        const u32 low = method_08C8C2D8[0u];
        local_60.f0 = low;
        local_60.f4 = high;
        add_named_native_method(game, self, text_08CA4488, &local_60);
    }
    register_native_method(game, self, text_08CA449C, 0x08996DF4u);
    register_native_method(game, self, text_08CA44B0, 0x089976ACu);
    {
        const u32 high = g_08C8C2D4;
        const u32 low = method_08C8C2D0[0u];
        local_58.f0 = low;
        local_58.f4 = high;
        add_method_binding(game, self, text_08CA44C0, &local_58);
    }
    register_attribute(game, self, text_08CA44D0, 0x08996F6Cu, 0x08996F6Cu);
    {
        const u32 first_high = g_08C8C2CC;
        const u32 second_high = g_08C8C2C4;
        const u32 first_low = method_08C8C2C8[0u];
        const u32 second_low = method_08C8C2C0[0u];
        local_50[0] = first_low;
        local_50[1] = first_high;
        local_48[0] = second_low;
        local_48[1] = second_high;
        func_08BF1E38(game, self, text_08CA44E4, address_of(local_50[0]), address_of(local_48[0]));
    }
    {
        const u32 first_high = g_08C8C2BC;
        const u32 second_high = g_08C8C2B4;
        const u32 first_low = method_08C8C2B8[0u];
        const u32 second_low = method_08C8C2B0[0u];
        local_40[0] = first_low;
        local_40[1] = first_high;
        local_38[0] = second_low;
        local_38[1] = second_high;
        func_08BF1E38(game, self, text_08CA44F4, address_of(local_40[0]), address_of(local_38[0]));
    }
    {
        const u32 first_high = g_08C8C2AC;
        const u32 second_high = g_08C8C2A4;
        const u32 first_low = method_08C8C2A8[0u];
        const u32 second_low = method_08C8C2A0[0u];
        local_30[0] = first_low;
        local_30[1] = first_high;
        local_28[0] = second_low;
        local_28[1] = second_high;
        func_08BF1E38(game, self, text_08CA4504, address_of(local_30[0]), address_of(local_28[0]));
    }
    {
        const u32 first_high = g_08C8C29C;
        const u32 second_high = g_08C8C294;
        const u32 first_low = method_08C8C298[0u];
        const u32 second_low = method_08C8C290[0u];
        local_20[0] = first_low;
        local_20[1] = first_high;
        local_18[0] = second_low;
        local_18[1] = second_high;
        func_08BF1E38(game, self, text_08CA4514, address_of(local_20[0]), address_of(local_18[0]));
    }
    {
        const u32 first_high = g_08C8C28C;
        const u32 second_high = g_08C8C284;
        const u32 first_low = method_08C8C288[0u];
        const u32 second_low = method_08C8C280[0u];
        local_10[0] = first_low;
        local_10[1] = first_high;
        local_8[0] = second_low;
        local_8[1] = second_high;
        return func_08BF1CBC(game, self, text_08CA42F4, address_of(local_10[0]), address_of(local_8[0]));
    }
}

GT_FUNCTION(0x08999674u, mScrollBox_the_class, Word, (Game &game)) {
    return g_scroll_box_class;
}

GT_FUNCTION(0x08999680u, mScrollBox_holder_class, Word, (Game &game)) {
    return mScrollBox_the_class(game);
}

GT_FUNCTION(0x08999688u, mScrollBox_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_scroll_box_class = result;
    return result;
}

GT_FUNCTION(0x089996ACu, mScrollBox_forget_class, Word, (Game &game)) {
    g_scroll_box_class = 0u;
    return ((data_scroll_box_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08999708u, mScrollBox_call_member, Word, (Game &game, Ptr<mScrollBox> self, Ptr<Object_08999708_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08999708_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08999708_slot> slot = object->method_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Copy constructor step: the base copy, then the field at +0x120.
GT_FUNCTION(0x08999744u, mScrollBox_copy_from, Void, (Game &game, Ptr<mScrollBox> self, Ptr<Object_0896E9F4_1> source)) {
    GT_FRAME(0x10u);
    mBox_copy_from(game, self, source);
    if (source != 0u) {
        const u32 answer = source->style.style;
        self->kind = answer;
    }
}

// Dispatch on a0 and a1 (must be 0xFFFF for anything but v0 = 0xFFFF). a0 other than 0 or 1 returns 1. a0 == 1 with a1 == 0xFFFF
// calls 0x08A92114 (table constants in a0..a3, t0, t1), 0x08B28DCC(0x08CF45FC), 0x0897D534 (constants), stores the words at
// 0x08C8C35C and 0x08C8C360 at sp+0 and sp+4, and returns the v0 of 0x08BF3358(0x08CF45EC, 0x08CA453C, sp, 0x08CF45C0).
// a0 == 0 with a1 == 0xFFFF tail-calls 0x08B28DC4(0x08CF45FC). Every other case returns 0xFFFF.
GT_FUNCTION(0x08999784u, mScrollBox_enlist_class, Word, (Game &game, u32 selector, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08BF3358_2, local_0, 0u);

    if (selector != 0u && selector != 1u) return 1u;
    if (key != 0xFFFFu) return 0xFFFFu;
    if (selector == 0u) {
        frame.close();
        return LightMutex_delete_mutex(game, &g_scroll_box_object_mutex);
    }
    ClassRecord_enlist(game, &g_scroll_box_class_record, text_08CA4530, 0x140u, 0x08999688u, 0x0899A654u, 0x089996ACu);
    LightMutex_create(game, &g_scroll_box_object_mutex);
    func_0897D534(game, &g_scroll_box_class_info, text_08CA4530, 0x0899A818u, 0x0899A7D4u);
    local_0.f0 = method_08C8C35C[0u];
    local_0.f4 = g_08C8C360;
    return initialize_list_node_2(game, &g_scroll_box_list_node, text_08CA453C, &local_0);
}

// Holder swap under the lock 0x08CF45FC: replace_holder on the object's +0x138 with a1, then tail-call the unlock 0x08B3457C.
GT_FUNCTION(0x08999898u, set_weak_held_object, Void, (Game &game, Ptr<mScrollBox> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        {
            Ptr<Object_08999898_slot> slot = address_of(self->weak_slot);
            gt_libc_page_heap_heap_lock(game, &g_scroll_box_object_mutex);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = slot->held_object;
            if (old != 0u) gt_core_object_release_weak(game, old);
            slot->held_object = value;
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_scroll_box_object_mutex);
}

GT_FUNCTION(0x08999A28u, mScrollBox_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08999A28_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mScrollBox_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

// ---- the `as class` casts ----
// (a0 = the output holder, a1 = the source holder.)
GT_FUNCTION(0x08999AD4u, mScrollBox_holder_from, Void, (Game &game, u32 out, u32 source)) {
    constexpr u32 kEmptyHolder = &g_empty_holder;
    GT_FRAME(0x10u);
    func_089FC5D0(game, out, kEmptyHolder);
    frame.close();
    mScrollBox_take_or_empty(game, out, source);
}

// 0x08999B14: its own selection helper and assign tail.
GT_FUNCTION(0x08999B14u, mScrollBox_holder_from_2, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_089FC5D0(game, self, &g_empty_holder);
    }
    return mScrollBox_take_or_empty(game, self, handle);
}

GT_FUNCTION(0x08999B54u, func_08999B54, Word, (Game &game, u32 target, u32 source)) {
    return func_089FC5E0(game, target, source);
}

GT_FUNCTION(0x08999B5Cu, func_08999B5C, Word, (Game &game, u32 target, u32 source)) {
    return func_089FC5E0(game, target, source);
}

GT_FUNCTION(0x08999B64u, func_08999B64, Word, (Game &game, u32 target, u32 source)) {
    return func_089FC5D0(game, target, source);
}

GT_FUNCTION(0x08999B6Cu, func_08999B6C, Word, (Game &game, u32 target, u32 source)) {
    return func_089FC5D0(game, target, source);
}

// mScrollBox_load_and_bind_box_children(this, x): mComposite_walk_descendants_and_set_flag(this, x), then bind_scroll_box_children(this, the value of x's virtual +0x16C)
// when it gives one.
GT_FUNCTION(0x08999F08u, mScrollBox_load_and_bind_box_children, Void, (Game &game, Ptr<mScrollBox> self, Ptr<Object_089929EC_1> x)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        (void)mComposite_walk_descendants_and_set_flag(game, pointer_cast<Object_08A00574>(self), x);
        value = call_pointer(game, x->f0->f16C, {x}).v0;
    }
    if (value != 0u) bind_scroll_box_children(game, self, value);
}

GT_FUNCTION(0x08999F68u, mScrollBox_reset_box_children_binding, Void, (Game &game, Ptr<mScrollBox> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08A009BC(game, pointer_cast<Object_08A009BC>(self));
    }
    bind_scroll_box_children(game, self, 0u);
}

// mScrollBox_reload_and_bind_box_children(this): mComposite_set_owner_and_reload_object(this), then bind_scroll_box_children(this, 0) (tail call).
GT_FUNCTION(0x08999F94u, mScrollBox_reload_and_bind_box_children, Void, (Game &game, Ptr<mScrollBox> self, u32 extra)) {
    {
        GT_FRAME(0x10u);
        (void)mComposite_set_owner_and_reload_object(game, pointer_cast<Object_08A02110>(self), extra);
    }
    bind_scroll_box_children(game, self, 0u);
}

// mScrollBox_layout_children(self, arg): when self->+0x124 (a holder) and get_oriented_adjustment(holder) (a record r) exist: mWidget_set_active on
// self->+0x130 with r->+0x1D and on self->+0x134 with r->+0x1C (when set). With the mode m = holder->+0x120 two floats are
// read through get_rectangle_by_mode (into a frame word, from self->+0x128 or else from self->+0x12C and the holder; the exact
// operand slot depends on m == 1), then, when self->+0x12C is set, two values f20 + f1 x r->+0x14 and f1 x r->+0x18 are
// stored through set_bounds_2 (frame word, operand slots by m). With the second object (self->+0x128 or +0x12C) set, bit 14
// of its word +0xE0 is set from `r->+0x18 < 1.0` when self->+0x120 == 1, else from `self->+0x120 == 0`. Ends with
// mFBox_layout_children(self, arg).
GT_FUNCTION(0x0899A048u, mScrollBox_layout_children, Void, (Game &game, Ptr<mScrollBox> self, Ptr<Object_08809BB0_1> arg)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, slot, 0u);
    const auto finish = [&]() { mFBox_layout_children(game, pointer_cast<mFBox>(self), arg); };
    Ptr<Object_08808D54> holder = self->holder;
    if (holder == 0u) { finish(); return; }
    const Ptr<Object_0899A048_record> record = get_oriented_adjustment(game, holder);
    if (record == 0u) { finish(); return; }
    if (self->first_widget != 0u) mWidget_set_active(game, self->first_widget, record->first_widget_active);
    if (self->second_widget != 0u) mWidget_set_active(game, self->second_widget, record->f1C);
    holder = self->holder;
    Ptr<Object_08808D54> second = self->second_child;
    const float high = record->high;
    const float low = record->low;
    const u32 mode = holder->layout_mode;
    float base = 0.0f;
    float scale;
    if (second != 0u) {
        if (mode == 1u) get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(second), 0u, 0u, 0u, &slot);
        else get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(second), 0u, 0u, &slot, 0u);
        scale = slot;
    } else {
        second = self->f12C;
        if (mode == 1u) {
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(holder), 0u, &slot, 0u, 0u);
            base = slot;
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self->holder), 0u, 0u, 0u, &slot);
        } else {
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(holder), &slot, 0u, 0u, 0u);
            base = slot;
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self->holder), 0u, 0u, &slot, 0u);
        }
        scale = slot;
    }
    const Ptr<Object_08808D54> lever = self->f12C;
    if (lever != 0u) {
        const float first = base + hot::psp_mul(scale, low);
        const float next = hot::psp_mul(scale, high);
        if (mode == 0u) {
            slot = first;
            set_bounds_2(game, lever, &slot, 0u, 0u, 0u);
            slot = next;
            set_bounds_2(game, self->f12C, 0u, 0u, &slot, 0u);
        } else if (mode == 1u) {
            slot = first;
            set_bounds_2(game, lever, 0u, &slot, 0u, 0u);
            slot = next;
            set_bounds_2(game, self->f12C, 0u, 0u, 0u, &slot);
        }
    }
    if (second != 0u) {
        const u32 kind = self->kind;
        const u32 flags = second->state_flags;
        const u32 bit = kind == 1u ? (high < 1.0f ? 1u : 0u) : (kind < 1u ? 1u : 0u);
        second->state_flags = (flags & ~(1u << 14)) | (bit << 14);
    }
    finish();
}

// Constructor: the parent takes this/a1/a2/a3, two vtable words go at +0 and +0x38, the run of words +0x120..+0x138 is
// cleared, and the body continues in the object's own init with a1 = 0.
GT_FUNCTION(0x0899A2A0u, mScrollBox_construct_2, Void, (Game &game, Ptr<mScrollBox> self)) {
    GT_FRAME(0x10u);
    construct_scroll_box_base(game, self);
    self->method_table = methods_of_mScrollBox;
    self->second_method_table = methods_08CCBE00;
    for (u32 offset = 0x120u; offset <= 0x138u; offset += 4u) put(game, self + offset, 0u);
    frame.close();
    mWidget_set_pack_children(game, pointer_cast<Object_08808D54>(self), 0u);
}

GT_FUNCTION(0x0899A360u, mScrollBox_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mScrollBox> object = allocate_memory(game, 0x140u, 0x4u);
    mScrollBox_construct(game, object);
    put(game, frame.at(0u), object);
    func_089FC5D0(game, out, frame.at(0u));
}

GT_FUNCTION(0x0899A3B0u, mScrollBox_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mScrollBox_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0899A3F0u, mScrollBox_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mScrollBox> object = allocate_memory(game, 0x140u, 4u);
    mScrollBox_construct(game, object);
    put(game, block, object);
    return func_089FC5D0(game, out, block);
}

// Constructor-shaped: the vtable 0x08CCBBA8 is stored at *this, the child at +0x138 (if any) is released through
// 0x08A5B930, the vtable 0x08CCBE00 goes to +0x38, and the work is tail-called to 0x089FC750 with this.
GT_FUNCTION(0x0899A440u, mScrollBox_destroy_2, Word, (Game &game, Ptr<mScrollBox> self)) {
    const u32 child = self->weak_slot.held_object;
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mScrollBox;
        self->second_method_table = methods_08CCBE00;
        if (child != 0u) gt_core_object_release_weak(game, child);
    }
    return mFBox_destroy_2(game, pointer_cast<mFBox>(self));
}

// mScrollBox_destroy_and_free(this): destructor — vtable 0x08CCBBA8, +0x38 = 0x08CCBE00, gt_core_object_release_weak(the member +0x138) when
// set, mFBox_destroy_2(this), then free_memory(this, 320, 4) (tail call).
GT_FUNCTION(0x0899A4E0u, mScrollBox_destroy_and_free, Void, (Game &game, Ptr<mScrollBox> self)) {
    self->method_table = methods_of_mScrollBox;
    const u32 member = self->weak_slot.held_object;
    self->second_method_table = methods_08CCBE00;
    {
        GT_FRAME(0x10u);
        if (member != 0u) (void)gt_core_object_release_weak(game, member);
        (void)mFBox_destroy_2(game, pointer_cast<mFBox>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x0899A784u, func_0899A784, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_scroll_box_map_root;
    StringTree_erase_subtree(game, &g_scroll_box_property_map, argument_value);
}

GT_FUNCTION(0x0899A7D4u, func_0899A7D4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_scroll_box_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x0899A818u, register_names_in_property_map, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_scroll_box_property_map(game);
    }
    register_listed_names_2(game, object);
}

GT_FUNCTION(0x0899A8ECu, mScrollArea_the_class, Word, (Game &game)) {
    return g_scroll_area_class;
}

GT_FUNCTION(0x0899A8F8u, mScrollArea_holder_class, Word, (Game &game)) {
    return mScrollArea_the_class(game);
}

GT_FUNCTION(0x0899A900u, mScrollArea_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_scroll_area_class = result;
    return result;
}

GT_FUNCTION(0x0899A924u, mScrollArea_forget_class, Word, (Game &game)) {
    g_scroll_area_class = 0u;
    return ((data_scroll_area_class_id) & 0xFFFF0000u);
}

// mScrollArea_construct(this): constructor — base mScrollable_construct_2, vtables 0x08CC9138 / 0x08CC9390, six halves
// +0x120..+0x12A cleared.
GT_FUNCTION(0x0899A930u, mScrollArea_construct, Void, (Game &game, Ptr<mScrollArea> self)) {
    {
        GT_FRAME(0x10u);
        (void)mScrollable_construct_2(game, pointer_cast<mScrollable>(self));
    }
    self->method_table = methods_of_mScrollArea;
    self->second_method_table = methods_08CC9390;
    for (const u32 at : {298u, 288u, 290u, 292u, 294u, 296u}) put16(game, self + at, 0u);
}

GT_FUNCTION(0x0899A9D8u, func_0899A9D8, Word, (Game &game, u32 target)) {
    return func_089948F4(game, target, &g_empty_holder);
}

GT_FUNCTION(0x0899AA2Cu, mScrollArea_call_member, Word, (Game &game, Ptr<mScrollArea> self, Ptr<Object_0899AA2C_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_0899AA2C_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_0899AA2C_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// mScrollArea_copy_from(this, const source *s): mComposite_copy_from(this, s), then the six halves +0x120..+0x12A copied.
GT_FUNCTION(0x0899AA68u, mScrollArea_copy_from, Void, (Game &game, Ptr<mScrollArea> self, Ptr<Object_0896E9F4_1> source)) {
    {
        GT_FRAME(0x10u);
        (void)mComposite_copy_from(game, pointer_cast<Object_08A013D8>(self), source);
    }
    if (source == 0u) return;
    for (const u32 at : {298u, 288u, 290u, 292u, 294u, 296u}) put16(game, self + at, u16_at(game, source + at));
}

GT_FUNCTION(0x0899AE08u, func_0899AE08, Word, (Game &game, u32 target, u32 source)) {
    return func_089948F4(game, target, source);
}

GT_FUNCTION(0x0899AE10u, func_0899AE10, Word, (Game &game, u32 target, u32 source)) {
    return func_089948F4(game, target, source);
}

GT_FUNCTION(0x0899AE18u, func_0899AE18, Word, (Game &game, u32 target, u32 source)) {
    return func_08994904(game, target, source);
}

GT_FUNCTION(0x0899AE20u, func_0899AE20, Word, (Game &game, u32 target, u32 source)) {
    return func_08994904(game, target, source);
}

GT_FUNCTION(0x0899AE28u, func_0899AE28, Word, (Game &game, u32 target)) {
    return func_089948F4(game, target, &g_empty_holder);
}

GT_FUNCTION(0x0899AE34u, mScrollArea_take_if_class, Word, (Game &game, u32 out, Ptr<Object_0899AE34_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mScrollArea_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// 0x0899AF4C: the shared selection helper, the shared assign tail.
GT_FUNCTION(0x0899AF4Cu, mScrollArea_holder_from, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_089948F4(game, self, &g_empty_holder);
    }
    return mScrollArea_take_or_empty(game, self, handle);
}

// 0x0899AF8C: jal 0x089948F4(destination, 0x08CF6ED8); then tail 0x0899AEA0(destination, source).
GT_FUNCTION(0x0899AF8Cu, mScrollArea_holder_from_2, Word, (Game &game, u32 destination, u32 source)) {
    {
        GT_FRAME(0x10u);
        func_089948F4(game, destination, &g_empty_holder);
    }
    return mScrollArea_take_or_empty(game, destination, source);
}

// destroy_iconbox_base(this): vtables at +0x38 and +0x0, then mScrollable_destroy_2(this, the second vtable).
GT_FUNCTION(0x0899AFCCu, destroy_iconbox_base, Word, (Game &game, Ptr<mIconBox> object)) {
    constexpr u32 kVtable9390 = methods_08CC9390;
    constexpr u32 kVtable9138 = methods_of_mScrollArea;
    object->secondary_method_table = kVtable9390;
    object->method_table = kVtable9138;
    return mScrollable_destroy_2(game, pointer_cast<mScrollable>(object));
}

// destroy_iconbox_base with other constants:
GT_FUNCTION(0x0899AFE8u, mScrollArea_destroy, Word, (Game &game, Ptr<mScrollArea> object)) {
    constexpr u32 kVtable9390 = methods_08CC9390;
    constexpr u32 kVtable9138 = methods_of_mScrollArea;
    object->second_method_table = kVtable9390;
    object->method_table = kVtable9138;
    return mScrollable_destroy_2(game, pointer_cast<mScrollable>(object));
}

GT_FUNCTION(0x0899B004u, mScrollArea_destroy_and_free, Void, (Game &game, Ptr<mScrollArea> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mScrollArea;
        self->second_method_table = methods_08CC9390;
        mScrollable_destroy_2(game, pointer_cast<mScrollable>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x0899B170u, func_0899B170, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_scroll_area_map_root;
    StringTree_erase_subtree(game, &g_scroll_area_property_map, argument_value);
}

GT_FUNCTION(0x0899B1C0u, func_0899B1C0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_scroll_area_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x0899B204u, func_0899B204, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_scroll_area_property_map(game);
    }
    func_0899B04C(game, object);
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
GT_FUNCTION(0x0899B49Cu, visit_member_with_temp_descriptor, Void, (Game &game, u32 self, Ptr<Object_0899B49C_1> visitor)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0899B49C_table> table = visitor->method_table;
    put(game, frame.at(0x8u), &g_empty_string_table);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x4u), methods_08CCE498);
    put(game, frame.at(0x10u), self + 0x12Au);
    call_pointer(game, table->method, {visitor, frame.at(0x4u), self + 0x12Au, table});
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(game, frame.at(0x4u), methods_08CCD990);
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, header);
}

GT_FUNCTION(0x0899B8ACu, mScriptWatcher_the_class, Word, (Game &game)) {
    return g_script_watcher_class;
}

GT_FUNCTION(0x0899B8B8u, mScriptWatcher_holder_class, Word, (Game &game)) {
    return mScriptWatcher_the_class(game);
}

GT_FUNCTION(0x0899B8C0u, mScriptWatcher_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_script_watcher_class = result;
    return result;
}

GT_FUNCTION(0x0899B8E4u, mScriptWatcher_forget_class, Word, (Game &game)) {
    g_script_watcher_class = 0u;
    return ((data_script_watcher_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x0899B8F0u, mScriptWatcher_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_script_watcher_class_record, text_08CA46D0, 0x48u, 0x0899B8C0u, 0x0899C204u, 0x0899B8E4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0899B94Cu, mScriptWatcher_take_if_class, Word, (Game &game, u32 out, Ptr<Object_0899B94C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mScriptWatcher_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x0899B9B8u, func_0899B9B8, Word, (Game &game, u32 target, u32 source)) {
    return func_08973DA8(game, target, source);
}

GT_FUNCTION(0x0899B9C0u, func_0899B9C0, Word, (Game &game, u32 target, u32 source)) {
    return func_08973DA8(game, target, source);
}

GT_FUNCTION(0x0899B9C8u, func_0899B9C8, Word, (Game &game, u32 target, u32 source)) {
    return func_08973D98(game, target, source);
}

GT_FUNCTION(0x0899B9D0u, func_0899B9D0, Word, (Game &game, u32 target, u32 source)) {
    return func_08973D98(game, target, source);
}

GT_FUNCTION(0x0899B9D8u, mScriptWatcher_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_0899B9D8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mScriptWatcher_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x0899BA84u, mScriptWatcher_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08973D98(game, out, &g_empty_holder);  // a holder that holds nothing
    mScriptWatcher_take_or_empty(game, out, source);
}

// 0x0899BAC4: call 0x08973D98(a0, 0x08CF6ED8); tail 0x0899B9D8(a0, a1).
GT_FUNCTION(0x0899BAC4u, mScriptWatcher_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        func_08973D98(game, self, &g_empty_holder);
    }
    return mScriptWatcher_take_or_empty(game, self, other);
}

GT_FUNCTION(0x0899BB04u, assign_held_reference_2, Void, (Game &game, u32 owner, Ptr<Object_0899BB04_1> object)) {
    const u32 member = owner + 0x38u;
    if (member == object) return;
    gt_core_holder_reset(game, member, object->held_reference);
}

// mScriptWatcher_reset_watched_state(this): after func_08973CC4, the value +0x3C reset (func_08A61BC0), the text +0x2C emptied
// (erase_holder_range) and the holder +0x38 reset (Holder_copy_2), all from kLookupTable.
GT_FUNCTION(0x0899BB20u, mScriptWatcher_reset_watched_state, Void, (Game &game, Ptr<mScriptWatcher> self)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)func_08973CC4(game, pointer_cast<mWatcher>(self));
    (void)func_08A61BC0(game, &local_4, kLookupTable);
    if (self + 60u != address_of(local_4)) (void)gt_core_holder_reset(game, self + 60u, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    (void)erase_holder_range(game, address_of(self->watched_state), self->watched_state.f0[0u], self->watched_state.f0[1u]);
    (void)Holder_copy_2(game, address_of(local_0), kLookupTable);
    if (self + 56u != address_of(local_0)) (void)gt_core_holder_reset(game, self + 56u, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// Constructor: the parent takes this/a1/a2/a3, the vtable goes at +0, four words at +0x28..+0x34 are cleared, the two
// member blocks at +0x38 / +0x3C are built, the byte at +0x40 is cleared; v0 is the second build's answer.
GT_FUNCTION(0x0899BBCCu, mScriptWatcher_construct_2, Word, (Game &game, Ptr<mScriptWatcher> self)) {
    GT_FRAME(0x10u);
    mWatcher_construct(game, pointer_cast<mWatcher>(self));
    self->method_table = methods_of_mScriptWatcher;
    self->f28 = 0u;
    self->watched_state.f0[0u] = 0u;
    self->watched_state.f0[1u] = 0u;
    self->watched_state.capacity[0u] = 0u;
    Holder_make_empty(game, self + 0x38u);
    const u32 result = func_08A61BC0(game, self + 0x3Cu, &g_empty_holder);
    self->count = 0u;
    return result;
}

GT_FUNCTION(0x0899BC2Cu, mScriptWatcher_construct, Void, (Game &game, Ptr<mScriptWatcher> object)) {
    GT_FRAME(0x10u);
    mWatcher_construct(game, pointer_cast<mWatcher>(object));
    object->method_table = methods_of_mScriptWatcher;
    object->f28 = 0u;
    object->watched_state.f0[0u] = 0u;
    const Ptr<Object_089E8408_current> tail = address_of(object->watched_state);
    tail->capacity[0u] = 0u;
    tail->f0[1u] = 0u;
    Holder_make_empty(game, object + 0x38u);
    func_08A61BC0(game, object + 0x3Cu, &g_empty_holder);
    object->count = 0u;
}

GT_FUNCTION(0x0899BC8Cu, mScriptWatcher_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mScriptWatcher> object = allocate_memory(game, 0x48u, 0x4u);
    mScriptWatcher_construct(game, object);
    put(game, frame.at(0u), object);
    func_08973D98(game, out, frame.at(0u));
}

GT_FUNCTION(0x0899BCDCu, mScriptWatcher_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mScriptWatcher_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0899BD1Cu, mScriptWatcher_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mScriptWatcher> object = allocate_memory(game, 0x48u, 4u);
    mScriptWatcher_construct(game, object);
    put(game, block, object);
    return func_08973D98(game, out, block);
}

// mScriptWatcher_invoke_watcher_callback(this): builds an array of this[0x2C] vector's count + 1 words from a holder made by Holder_copy_3(sp + 0x10, this + 0x38) (nothing happens when that holder is empty); the array {sp[0x18] begin, sp[0x1C] end, sp[0x20] capacity} is allocated with allocate_memory(bytes, 4), filled by fill_with_holder_copies(begin, count, sp + 4, sp + 1), its first word
// is set from this[0x28] through the func_089AB244(sp + 0xC, sp + 8) holder and the words 1.. are copied (gt_core_holder_reset(dest, *source) when dest != source) from the vector at this + 0x2C ({begin, end}); the holder's object o (sp[0x10]; null: gt_core_null_object_check(D_08CA46E0) first) then runs its virtual slot 0xCC with (sp + 0x14, count, array begin), the array is destroyed
// (gt_core_holder_destroy, destroy_holder_range(begin, end, sp), the block freed with free_memory(begin, bytes, 4)) and the holder at sp + 0x10 is destroyed. v0 = 0.
// The delay slots of the jals run before the call (sp[0x1C] = begin before Holder_make_empty, sp[8] = this[0x28] before func_089AB244).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, frame.at(0x10u)) != 0u) {`; `if (begin != frame.at(0xCu)) (void)call_set(rt, ctx, 0x08A5BAD8u, {begin, word(rt, frame.at(0xCu))});`; `if (!(index < total)) break;`; `const u32 to = word(rt, frame.at(0x18u)) + cursor;`; `if (to != from) {`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA46E0u});`; `if (free_begin != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {free_begin, bytes, 4u});`
GT_FUNCTION(0x0899BEC0u, mScriptWatcher_invoke_watcher_callback, Word, (Game &game, Ptr<mScriptWatcher> self)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, outer, 0x10u);
    Holder_copy_3(game, address_of(outer), address_of(self->holder));
    if (outer != 0u) {
        const Ptr<Object_089E8408_current> source = address_of(self->watched_state);
        const u32 count = static_cast<u32>(signed_of(source->f0[1u] - self->watched_state.f0[0u]) >> 2) + 1u;
        u32 bytes = count << 2;
        local_18 = 0u;
        local_1C = 0u;
        local_20 = 0u;
        const u32 block = allocate_memory(game, bytes, 4u);
        local_20 = block + bytes;
        local_18 = block;
        local_1C = block;  // the delay slot of the jal
        Holder_make_empty(game, address_of(local_4));
        fill_with_holder_copies(game, block, count, &local_4);
        gt_core_holder_destroy(game, &local_4);
        const u32 begin = local_18;
        local_1C = bytes + begin;
        local_8 = self->f28;  // the delay slot of the jal
        func_089AB244(game, &local_C, address_of(local_8));
        if (begin != address_of(local_C)) (void)gt_core_holder_reset(game, begin, local_C);
        gt_core_holder_destroy(game, &local_C);
        Ptr<Object_08BF0C9C_1> entries_begin = self->watched_state.f0[0u];
        Ptr<Object_08BF0C9C_1> entries_end = source->f0[1u];
        u32 index = 0u;
        u32 cursor = 4u;
        for (;;) {
            const u32 total = static_cast<u32>(signed_of(entries_end - entries_begin) >> 2);
            const Ptr<Object_0899BEC0_from> from = cursor - 4u + entries_begin;
            if (!(index < total)) break;
            const u32 to = local_18 + cursor;
            ++index;
            cursor += 4u;
            if (to != from) {
                gt_core_holder_reset(game, to, from->f0);
                entries_end = source->f0[1u];
                entries_begin = source->f0[0u];
            }
        }
        const u32 holder = frame.at(0x14u);
        Holder_make_empty(game, holder);
        const u32 object = outer;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 begin_now = word(game, frame.at(0x18u));
        const u32 end_now = word(game, frame.at(0x1Cu));
        call_slot(game, object, 0xCCu, {object, holder, static_cast<u32>(signed_of(end_now - begin_now) >> 2), begin_now});
        gt_core_holder_destroy(game, holder);
        const u32 array = word(game, frame.at(0x18u));
        destroy_holder_range(game, array, word(game, frame.at(0x1Cu)), frame.at(0u));
        const u32 free_begin = word(game, frame.at(0x18u));
        bytes = static_cast<u32>(signed_of(word(game, frame.at(0x20u)) - free_begin) >> 2) << 2;
        if (free_begin != 0u) (void)free_memory(game, free_begin);
    }
    gt_core_holder_destroy(game, &outer);
    return 0u;
}

} // namespace gt::game
