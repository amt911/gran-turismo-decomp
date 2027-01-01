// Functions from 08C18000 on, in address order.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C18CE4u, Class_08CD05C0_destroy, Void, (Game &game, Ptr<Object_08C18CE4> self)) {
    self->method_table = methods_08CD05C0;
    destroy_08cd05c0_base(game, pointer_cast<Object_08B0DBF8>(self));
}

GT_FUNCTION(0x08C18CF4u, Class_08CD05C0_destroy_and_free, Void, (Game &game, Ptr<Object_08C18CE4> self)) {
    self->method_table = methods_08CD05C0;
    {
        GT_FRAME(0x10u);
        destroy_08cd05c0_base(game, pointer_cast<Object_08B0DBF8>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C18D28u, free_list_nodes_2, Void, (Game &game, Ptr<Object_08C18D28> sentinel)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    Ptr<Object_08C18D28_following> node = sentinel->head;
    if (node == sentinel) return;
    for (;;) {
        const Ptr<Object_08C18D28_following> following = node->following;
        const u32 holder = node->holder;
        if (holder != 0u) (void)gt_core_object_release_weak(game, holder);
        const u32 chars = node->chars;
        const u32 rep = chars - 0xCu;
        if (rep != kEmptyStringRep) {
            const s32 before = static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu));
            if (before <= 0) (void)String_free_block(game, rep);
        }
        free_memory(game, node);
        node = following;
        if (sentinel == following) break;
    }
}

GT_FUNCTION(0x08C18E78u, func_08C18E78, Word, (Game &)) {
    return data_08C8E348;
}

GT_FUNCTION(0x08C18E84u, func_08C18E84, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C18E8Cu, func_08C18E8C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C18E94u, func_08C18E94, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = g_node_list_head_8;
        g_node_list_head_8 = node;
    }
    return g_node_list_head_8;
}

GT_FUNCTION(0x08C18ECCu, get_static_map_2, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_static_map_2_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_static_map_2_is_ready)) != 0u) {
            g_08D770FC = &g_08D770F0;
            g_08D77100 = 0u;
            g_08D770F0 = 0u;
            g_static_map_2_root = 0u;
            g_08D770F8 = &g_08D770F0;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_map_2_is_ready));
            (void)libc_atexit(game, 0x08A19ED4u);
        }
    }
    return &g_static_map_2_map;
}

GT_FUNCTION(0x08C18F4Cu, func_08C18F4C, Word, (Game &)) {
    return data_08C8E420;
}

GT_FUNCTION(0x08C18F58u, func_08C18F58, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C18F60u, mEngineSound_empty_text, Word, (Game &)) {
    return data_empty_text_15;
}

GT_FUNCTION(0x08C18F6Cu, mEngineSound_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C18F74u, mEngineSound_get_class, Word, (Game &game, Ptr<mEngineSound> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mEngineSound_the_class(game);
    return value;
}

GT_FUNCTION(0x08C18F90u, mSoundEffect_empty_text, Word, (Game &)) {
    return data_empty_text_15;
}

GT_FUNCTION(0x08C18F9Cu, mSoundEffect_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C18FA4u, mSoundEffect_get_class, Word, (Game &game, Ptr<mSoundEffect> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mSoundEffect_the_class(game);
    return value;
}

GT_FUNCTION(0x08C18FC0u, mStreamPlayer_empty_text, Word, (Game &)) {
    return data_empty_text_15;
}

GT_FUNCTION(0x08C18FCCu, mStreamPlayer_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C18FD4u, mStreamPlayer_get_class, Word, (Game &game, Ptr<mStreamPlayer> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mStreamPlayer_the_class(game);
    return value;
}

GT_FUNCTION(0x08C18FF0u, mSaveDataUtilPSP_empty_text, Word, (Game &)) {
    return data_empty_text_15;
}

GT_FUNCTION(0x08C18FFCu, mSaveDataUtilPSP_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19004u, mSaveDataUtilPSP_get_class, Word, (Game &game, Ptr<mSaveDataUtilPSP> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mSaveDataUtilPSP_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19020u, mUsbPspCommPSP_empty_text, Word, (Game &)) {
    return data_empty_text_15;
}

GT_FUNCTION(0x08C1902Cu, mUsbPspCommPSP_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19034u, mUsbPspCommPSP_get_class, Word, (Game &game, Ptr<mUsbPspCommPSP> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mUsbPspCommPSP_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19050u, mVoucher_empty_text, Word, (Game &)) {
    return data_empty_text_15;
}

GT_FUNCTION(0x08C1905Cu, mVoucher_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19064u, mVoucher_get_class, Word, (Game &game, Ptr<mVoucher> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mVoucher_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19080u, func_08C19080, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0D70;
    return methods_08CD0D70;
}

GT_FUNCTION(0x08C19090u, func_08C19090, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0D70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1915Cu, func_08C1915C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0D70;
    return methods_08CD0D70;
}

GT_FUNCTION(0x08C1916Cu, func_08C1916C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0D70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1917Cu, func_08C1917C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0DA0;
    return methods_08CD0DA0;
}

GT_FUNCTION(0x08C1918Cu, func_08C1918C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0DA0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1922Cu, func_08C1922C, Word, (Game &game, Ptr<Object_08C1919C> self)) {
    self->method_table = pointer_cast<Object_08C1919C_0>(methods_08CD0DA0);
    return methods_08CD0DA0;
}

GT_FUNCTION(0x08C1923Cu, func_08C1923C, Void, (Game &game, Ptr<Object_08C1919C> self)) {
    self->method_table = pointer_cast<Object_08C1919C_0>(methods_08CD0DA0);
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1924Cu, func_08C1924C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0DD0;
    return methods_08CD0DD0;
}

GT_FUNCTION(0x08C1925Cu, func_08C1925C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0DD0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C19328u, func_08C19328, Word, (Game &game, Ptr<Object_08C1926C> self)) {
    self->method_table = pointer_cast<Object_08C1926C_0>(methods_08CD0DD0);
    return methods_08CD0DD0;
}

GT_FUNCTION(0x08C19338u, func_08C19338, Void, (Game &game, Ptr<Object_08C1926C> self)) {
    self->method_table = pointer_cast<Object_08C1926C_0>(methods_08CD0DD0);
    operator_delete(game, self);
}

GT_FUNCTION(0x08C193ECu, assign_filled_string, Void, (Game &game, Ptr<Object_08C193EC> self, u32 length, u32 byte_argument, u32)) {
    const u32 result = make_filled_string(game, length, static_cast<u32>(static_cast<s32>(static_cast<s8>(byte_argument))));
    self->text = result;
}

GT_FUNCTION(0x08C19420u, func_08C19420, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0E00;
    return methods_08CD0E00;
}

GT_FUNCTION(0x08C19430u, func_08C19430, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0E00;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C19588u, func_08C19588, Void, (Game &game, u32 object, u32 source, u32 count, u32 key)) {
    const u32 second = g_08C8E584;
    const u32 first = method_08C8E580[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C194B8_4, holder, 0u);
    holder.adjustment = second;
    holder.function = first;
    call_method_with_looked_up_float(game, object, source, count, key, &holder);
}

GT_FUNCTION(0x08C195BCu, func_08C195BC, Void, (Game &game, u32 object, u32 source, u32 count, u32 key)) {
    const u32 second = g_08C8E58C;
    const u32 first = method_08C8E588[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C194B8_4, holder, 0u);
    holder.adjustment = second;
    holder.function = first;
    call_method_with_looked_up_float(game, object, source, count, key, &holder);
}

GT_FUNCTION(0x08C195F0u, func_08C195F0, Void, (Game &game, u32 object, u32 source, u32 count, u32 key)) {
    const u32 second = g_08C8E594;
    const u32 first = method_08C8E590[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C194B8_4, holder, 0u);
    holder.adjustment = second;
    holder.function = first;
    call_method_with_looked_up_float(game, object, source, count, key, &holder);
}

GT_FUNCTION(0x08C19624u, func_08C19624, Void, (Game &game, u32 object, u32 source, u32 count, u32 key)) {
    const u32 second = g_08C8E59C;
    const u32 first = method_08C8E598[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C194B8_4, holder, 0u);
    holder.adjustment = second;
    holder.function = first;
    call_method_with_looked_up_float(game, object, source, count, key, &holder);
}

GT_FUNCTION(0x08C19658u, func_08C19658, Void, (Game &game, u32 object, u32 source, u32 count, u32 key)) {
    const u32 second = g_08C8E5A4;
    const u32 first = method_08C8E5A0[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C194B8_4, holder, 0u);
    holder.adjustment = second;
    holder.function = first;
    call_method_with_looked_up_float(game, object, source, count, key, &holder);
}

GT_FUNCTION(0x08C1968Cu, func_08C1968C, Void, (Game &game, u32 object, u32 source, u32 count, u32 key)) {
    const u32 second = g_08C8E5AC;
    const u32 first = method_08C8E5A8[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C194B8_4, holder, 0u);
    holder.adjustment = second;
    holder.function = first;
    call_method_with_looked_up_float(game, object, source, count, key, &holder);
}

GT_FUNCTION(0x08C196C0u, func_08C196C0, Void, (Game &game, u32 object, u32 source, u32 count, u32 key)) {
    const u32 second = g_08C8E5B4;
    const u32 first = method_08C8E5B0[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C194B8_4, holder, 0u);
    holder.adjustment = second;
    holder.function = first;
    call_method_with_looked_up_float(game, object, source, count, key, &holder);
}

GT_FUNCTION(0x08C197C4u, call_with_string_query, Void, (Game &game, u32 object, u32 source, u32 count, u32 argument)) {
    const u32 second = g_08C8E5BC;
    const u32 first = method_08C8E5B8[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    call_bound_with_string_query(game, object, source, count, argument, frame.at(0x0u));
}

GT_FUNCTION(0x08C197F8u, call_with_string_query_2, Void, (Game &game, u32 object, u32 source, u32 count, u32 argument)) {
    const u32 second = g_08C8E5C4;
    const u32 first = method_08C8E5C0[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    call_bound_with_string_query(game, object, source, count, argument, frame.at(0x0u));
}

GT_FUNCTION(0x08C1982Cu, func_08C1982C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0E00;
    return methods_08CD0E00;
}

GT_FUNCTION(0x08C1983Cu, func_08C1983C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0E00;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C198ECu, mEngineSound_muffler_distance, Word, (Game &game, u32 destination, u32 a1)) {
    const u32 second = g_08C8E5DC;
    const u32 first = method_08C8E5D8[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C1984C_4, local_0, 0u);
    local_0.f4 = second;
    local_0.f0 = first;
    return build_value_via_holder(game, destination, a1, 0u, 0u, &local_0);
}

GT_FUNCTION(0x08C19920u, mEngineSound_engine_distance, Word, (Game &game, u32 destination, u32 a1)) {
    const u32 second = g_08C8E5E4;
    const u32 first = method_08C8E5E0[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C1984C_4, local_0, 0u);
    local_0.f4 = second;
    local_0.f0 = first;
    return build_value_via_holder(game, destination, a1, 0u, 0u, &local_0);
}

GT_FUNCTION(0x08C19954u, mEngineSound_muffler_pan, Word, (Game &game, u32 destination, u32 a1)) {
    const u32 second = g_08C8E5EC;
    const u32 first = method_08C8E5E8[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C1984C_4, local_0, 0u);
    local_0.f4 = second;
    local_0.f0 = first;
    return build_value_via_holder(game, destination, a1, 0u, 0u, &local_0);
}

GT_FUNCTION(0x08C19988u, mEngineSound_engine_pan, Word, (Game &game, u32 destination, u32 a1)) {
    const u32 second = g_08C8E5F4;
    const u32 first = method_08C8E5F0[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C1984C_4, local_0, 0u);
    local_0.f4 = second;
    local_0.f0 = first;
    return build_value_via_holder(game, destination, a1, 0u, 0u, &local_0);
}

GT_FUNCTION(0x08C199BCu, mEngineSound_muffler_volume, Word, (Game &game, u32 destination, u32 a1)) {
    const u32 second = g_08C8E5FC;
    const u32 first = method_08C8E5F8[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C1984C_4, local_0, 0u);
    local_0.f4 = second;
    local_0.f0 = first;
    return build_value_via_holder(game, destination, a1, 0u, 0u, &local_0);
}

GT_FUNCTION(0x08C199F0u, mEngineSound_engine_volume, Word, (Game &game, u32 destination, u32 a1)) {
    const u32 second = g_08C8E604;
    const u32 first = method_08C8E600[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C1984C_4, local_0, 0u);
    local_0.f4 = second;
    local_0.f0 = first;
    return build_value_via_holder(game, destination, a1, 0u, 0u, &local_0);
}

GT_FUNCTION(0x08C19A24u, mEngineSound_engine_rpm, Word, (Game &game, u32 destination, u32 a1)) {
    const u32 second = g_08C8E60C;
    const u32 first = method_08C8E608[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C1984C_4, local_0, 0u);
    local_0.f4 = second;
    local_0.f0 = first;
    return build_value_via_holder(game, destination, a1, 0u, 0u, &local_0);
}

GT_FUNCTION(0x08C19B40u, mEngineSound_muffler_data_path, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8E614;
    const u32 first = method_08C8E610[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C19A58_4, local_0, 0u);
    local_0.adjust = second;
    local_0.function = first;
    return assign_member_string_result(game, destination, source, 0u, 0u, &local_0);
}

GT_FUNCTION(0x08C19B74u, mEngineSound_engine_data_path, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8E61C;
    const u32 first = method_08C8E618[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C19A58_4, local_0, 0u);
    local_0.adjust = second;
    local_0.function = first;
    return assign_member_string_result(game, destination, source, 0u, 0u, &local_0);
}

// get_system_config_member_value(this) -> the virtual +0x8 of the object at +0x14 (its result), or 0 without one.
GT_FUNCTION(0x08C19BECu, get_system_config_member_value, Word, (Game &game, Ptr<Object_08C19BEC> self)) {
    const Ptr<Object_08C19BEC_object> object = self->f14;
    if (object == 0u) return 0u;
    GT_FRAME(0x10u);
    return call_pointer(game, object->f0->f8, {object}).v0;
}

GT_FUNCTION(0x08C19C20u, Class_08CD0E18_construct, Word, (Game &game, Ptr<Object_08C19C20> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD9370_construct_2(game, pointer_cast<Object_08B1E11C>(self), value);
        self->method_table = methods_08CD0E18;
        self->f14 = 0u;
    }
    return apply_item_if_enabled(game, self);
}

GT_FUNCTION(0x08C19C58u, func_08C19C58, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C19C60u, Class_08CD0E18_destroy, Word, (Game &game, Ptr<Object_08C19C20> self)) {
    self->method_table = methods_08CD0E18;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C19C70u, Class_08CD0E18_destroy_and_free, Void, (Game &game, Ptr<Object_08C19C20> self)) {
    self->method_table = methods_08CD0E18;
    {
        GT_FRAME(0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C19CA4u, func_08C19CA4, Void, (Game &game, Ptr<Object_08C19CA4> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08C19CACu, Class_08CD0E48_construct, Void, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x10u);
    Class_08CD9360_construct_2(game, pointer_cast<Object_08B1E0C0>(self), value);
    *self = methods_08CD0E48;
}

GT_FUNCTION(0x08C19CDCu, func_08C19CDC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0E48;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

// Class_08CD0E30_construct(object, value, flag): Class_08CD0E48_construct(object, value, flag) then object[0] = the vtable D_08CD0E30 and the byte object[0x10] = flag & 0xFF. v0 = the vtable.
GT_FUNCTION(0x08C19CECu, Class_08CD0E30_construct, Word, (Game &game, Ptr<Object_08C19CEC> object, u32 value, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    Class_08CD0E48_construct(game, address_of(object->method_table), value);
    object->f10 = static_cast<u8>(flag);
    object->method_table = methods_08CD0E30;
    return methods_08CD0E30;
}

GT_FUNCTION(0x08C19D74u, Class_08CD0E48_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0E48;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08C19D84u, Class_08CD0E48_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD0E48;
    {
        GT_FRAME(0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C19DB8u, Class_08CD0E30_destroy, Word, (Game &game, Ptr<Object_08C19CEC> self)) {
    self->method_table = methods_08CD0E30;
    return func_08C19CDC(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C19DC8u, Class_08CD0E30_destroy_and_free, Void, (Game &game, Ptr<Object_08C19CEC> self)) {
    self->method_table = methods_08CD0E30;
    {
        GT_FRAME(0x10u);
        func_08C19CDC(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C19DFCu, func_08C19DFC, Word, (Game &game, Ptr<Object_08C19CEC> self)) {
    return self->f10;
}

GT_FUNCTION(0x08C19E04u, func_08C19E04, Void, (Game &game, Ptr<Object_08C19CEC> self, u32 value)) {
    self->f10 = value;
}

GT_FUNCTION(0x08C19E0Cu, func_08C19E0C, Void, (Game &)) {
}

GT_FUNCTION(0x08C19E14u, mCipher_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C19E20u, mCipher_object_size, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C19E28u, mCipher_get_class, Word, (Game &game, Ptr<mCipher> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mCipher_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19E44u, mGameInputAnalog_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C19E50u, mGameInputAnalog_object_size, Word, (Game &)) {
    return 152u;
}

GT_FUNCTION(0x08C19E58u, mGameInputAnalog_has_items, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C19E60u, mGameInputAnalog_get_class, Word, (Game &game, Ptr<mGameInputAnalog> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mGameInputAnalog_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19E7Cu, mGameInputButton_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C19E88u, mGameInputButton_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08C19E90u, mGameInputButton_has_items, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C19E98u, mGameInputButton_get_class, Word, (Game &game, Ptr<mGameInputButton> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mGameInputButton_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19EB4u, mGameInputData_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C19EC0u, mGameInputData_object_size, Word, (Game &)) {
    return 264u;
}

GT_FUNCTION(0x08C19EC8u, mGameInputData_get_class, Word, (Game &game, Ptr<mGameInputData> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mGameInputData_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19EE4u, mGamePort_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C19EF0u, mGamePort_object_size, Word, (Game &)) {
    return 268u;
}

GT_FUNCTION(0x08C19EF8u, mGamePort_get_class, Word, (Game &game, Ptr<mGamePort> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mGamePort_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19F14u, mGpb_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C19F20u, mGpb_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19F28u, mGpb_get_class, Word, (Game &game, Ptr<mGpb> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mGpb_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19F44u, mHttp3_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C19F50u, mHttp3_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19F58u, mHttp3_get_class, Word, (Game &game, Ptr<mHttp3> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mHttp3_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19F74u, mNetworkPlatform_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C19F80u, mNetworkPlatform_object_size, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C19F88u, mNetworkPlatform_get_class, Word, (Game &game, Ptr<mNetworkPlatform> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mNetworkPlatform_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19FA4u, mRandom_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C19FB0u, mRandom_object_size, Word, (Game &)) {
    return 2524u;
}

GT_FUNCTION(0x08C19FB8u, mRandom_get_class, Word, (Game &game, Ptr<mRandom> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRandom_the_class(game);
    return value;
}

GT_FUNCTION(0x08C19FD4u, mRecorder_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C19FE0u, mRecorder_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19FE8u, mRecorder_get_class, Word, (Game &game, Ptr<mRecorder> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRecorder_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1A004u, mTime_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C1A010u, mTime_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1A018u, mTime_get_class, Word, (Game &game, Ptr<mTime> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mTime_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1A034u, mMonitor_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C1A040u, mMonitor_object_size, Word, (Game &)) {
    return 64u;
}

GT_FUNCTION(0x08C1A048u, mMonitor_get_class, Word, (Game &game, Ptr<Object_08A3CB7C> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mMonitor_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1A064u, mThread_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C1A070u, mThread_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1A078u, mThread_get_class, Word, (Game &game, Ptr<mThread> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mThread_the_class(game);
    return value;
}

GT_FUNCTION(0x08C1A094u, mRText_empty_text, Word, (Game &)) {
    return data_empty_text_16;
}

GT_FUNCTION(0x08C1A0A0u, mRText_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C1A0A8u, mRText_get_class, Word, (Game &game, Ptr<mRText> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRText_the_class(game);
    return value;
}

// func_XXXXXXXX (member_virtual_tail): see member_virtual_tail (member offset, vtable offset, slot).
GT_FUNCTION(0x08C1A0C4u, get_dynres_string_member_value, Word, (Game &game, Ptr<Object_08C1A0C4> self)) {
    const Ptr<Object_08C1A0C4_member> member = self->member;
    if (member == 0u) return 0u;
    const Ptr<Object_08C1A0C4_vtable> vtable = member->method_table;
    const u32 target = vtable->target;
    low_word_before(game, target);
    return call_pointer(game, target, {member}).v0;
}

GT_FUNCTION(0x08C1A0F0u, set_string_value, Void, (Game &game, Ptr<Object_08C1A0F0> self, u32 text)) {
    const Ptr<Object_08C1A0F0_object> object = self->f14;
    if (object == 0u) return;
    const Ptr<Object_08C1A0F0_answer> answer = object->answer;
    const u32 method = answer->method;
    call_address(game, method, {object, text});
}

GT_FUNCTION(0x08C1A168u, set_float_value, Void, (Game &game, Ptr<Object_08C1A168> self, float amount)) {
    const Ptr<Object_08C1A168_object> object = self->f14;
    if (object == 0u) return;
    const Ptr<Object_08C1A168_answer> answer = object->answer;
    const u32 method = answer->method;
    call_address(game, method, {object}, {amount});
}

GT_FUNCTION(0x08C1A1B8u, get_dynres_blob_second_value, Word, (Game &game, Ptr<Object_08C1A1B8> self)) {
    const Ptr<Object_08C1A1B8_member> member = self->member;
    if (member == 0u) return 0u;
    const Ptr<Object_08C1A1B8_vtable> vtable = member->method_table;
    const u32 target = vtable->f8;
    low_word_before(game, target);
    return call_pointer(game, target, {member}).v0;
}

GT_FUNCTION(0x08C1A21Cu, Class_08CD1D88_construct, Word, (Game &game, Ptr<Object_08C1A21C> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD9370_construct_2(game, pointer_cast<Object_08B1E11C>(self), value);
        self->method_table = methods_08CD1D88;
        self->f14 = 0u;
    }
    return apply_item_if_enabled(game, self);
}

GT_FUNCTION(0x08C1A2C4u, Class_08CD1D40_destroy, Word, (Game &game, Ptr<Object_08C1A1E4> self)) {
    self->method_table = methods_08CD1D40;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A2D4u, Class_08CD1D88_destroy, Word, (Game &game, Ptr<Object_08C1A21C> self)) {
    self->method_table = methods_08CD1D88;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A2E4u, Class_08CD1DA0_destroy, Word, (Game &game, Ptr<Object_08C1A254> self)) {
    self->method_table = methods_08CD1DA0;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A2F4u, Class_08CD1DB8_destroy, Word, (Game &game, Ptr<Object_08C1A28C> self)) {
    self->method_table = methods_08CD1DB8;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A304u, Class_08CD1D88_destroy_and_free, Void, (Game &game, Ptr<Object_08C1A21C> self)) {
    self->method_table = methods_08CD1D88;
    {
        GT_FRAME(0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1A338u, func_08C1A338, Word, (Game &game, Ptr<Object_08C19C20> self)) {
    self->method_table = methods_08CD0E18;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A348u, Class_08CD1DE8_destroy, Word, (Game &game, Ptr<Object_08C1A348> self)) {
    self->method_table = methods_08CD1DE8;
    return func_08C1A338(game, pointer_cast<Object_08C19C20>(self));
}

GT_FUNCTION(0x08C1A358u, Class_08CD1DE8_destroy_and_free, Void, (Game &game, Ptr<Object_08C1A348> self)) {
    self->method_table = methods_08CD1DE8;
    {
        GT_FRAME(0x10u);
        func_08C1A338(game, pointer_cast<Object_08C19C20>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1A38Cu, func_08C1A38C, Word, (Game &game, Ptr<Object_08C1A1E4> self)) {
    self->method_table = methods_08CD1D40;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A39Cu, Class_08CD1DD0_destroy, Word, (Game &game, Ptr<Object_08C1A39C> self)) {
    self->method_table = methods_08CD1DD0;
    return func_08C1A38C(game, pointer_cast<Object_08C1A1E4>(self));
}

GT_FUNCTION(0x08C1A3ACu, Class_08CD1DD0_destroy_and_free, Void, (Game &game, Ptr<Object_08C1A39C> self)) {
    self->method_table = methods_08CD1DD0;
    {
        GT_FRAME(0x10u);
        func_08C1A38C(game, pointer_cast<Object_08C1A1E4>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1A3E0u, Class_08CD1D40_destroy_and_free, Void, (Game &game, Ptr<Object_08C1A1E4> self)) {
    self->method_table = methods_08CD1D40;
    {
        GT_FRAME(0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1A414u, Class_08CD1DA0_destroy_and_free, Void, (Game &game, Ptr<Object_08C1A254> self)) {
    self->method_table = methods_08CD1DA0;
    {
        GT_FRAME(0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1A448u, Class_08CD1DB8_destroy_and_free, Void, (Game &game, Ptr<Object_08C1A28C> self)) {
    self->method_table = methods_08CD1DB8;
    {
        GT_FRAME(0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1A57Cu, func_08C1A57C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08C1A584u, func_08C1A584, Void, (Game &)) {
}

GT_FUNCTION(0x08C1A58Cu, func_08C1A58C, Void, (Game &game, Ptr<Object_08C1A58C> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08C1A594u, func_08C1A594, Void, (Game &game, Ptr<Object_08C1A254> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08C1A59Cu, func_08C1A59C, Void, (Game &game, Ptr<Object_08C1A59C> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08C1A5A4u, func_08C1A5A4, Void, (Game &game, Ptr<Object_08C1A5A4> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08C1A5ACu, Class_08CD1D70_construct, Void, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x10u);
    Class_08CD9360_construct_2(game, pointer_cast<Object_08B1E0C0>(self), value);
    *self = methods_08CD1D70;
}

GT_FUNCTION(0x08C1A5DCu, func_08C1A5DC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1D70;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

// Stores the vtable 0x08CD1D58 into self, and f12 into self + 0x10, after 0x08C1A5AC(self); the caller's f20 is kept.
GT_FUNCTION(0x08C1A5ECu, Class_08CD1D58_construct, Void, (Game &game, Ptr<Object_08C1A5EC> self, u32 value, float initial_value)) {
    GT_FRAME(0x20u);
    const float saved_value = initial_value;
    {
        Class_08CD1D70_construct(game, address_of(self->method_table), value);
    }
    bits(self->f10) = bits_of(saved_value);
    self->method_table = methods_08CD1D58;
}

GT_FUNCTION(0x08C1A674u, Class_08CD1D70_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1D70;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08C1A684u, Class_08CD1D70_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1D70;
    {
        GT_FRAME(0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1A6B8u, Class_08CD1D58_destroy, Word, (Game &game, Ptr<Object_08C1A5EC> self)) {
    self->method_table = methods_08CD1D58;
    return func_08C1A5DC(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C1A6C8u, Class_08CD1D58_destroy_and_free, Void, (Game &game, Ptr<Object_08C1A5EC> self)) {
    self->method_table = methods_08CD1D58;
    {
        GT_FRAME(0x10u);
        func_08C1A5DC(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1A6FCu, func_08C1A6FC, Float, (Game &game, Ptr<Object_08C1A5EC> self)) {
    return self->f10;
}

GT_FUNCTION(0x08C1A704u, func_08C1A704, Void, (Game &game, Ptr<Object_08C1A5EC> self, float value)) {
    self->f10 = value;
}

GT_FUNCTION(0x08C1A7B4u, Class_08CD1DB8_create_from_member_with_zero, Word, (Game &game, Ptr<Object_08C1A28C> self)) {
    GT_FRAME(0x10u);
    {
        const u32 source = self->member;
        const u32 object = static_cast<u32>(operator_new(game, 0x14u));
        Class_08CB6AF8_construct(game, object, source, 0u);
        return object;
    }
}

GT_FUNCTION(0x08C1A7FCu, Class_08CD1DA0_create_from_member_with_zero, Word, (Game &game, Ptr<Object_08C1A254> self)) {
    GT_FRAME(0x10u);
    {
        const u32 source = self->source;
        const Ptr<Object_08B84C34> object = static_cast<u32>(operator_new(game, 0x14u));
        Class_08CB6AC8_construct(game, object, source, 0u);
        return object;
    }
}

GT_FUNCTION(0x08C1A844u, Class_08CD1D88_create_from_member_with_zero, Word, (Game &game, Ptr<Object_08C1A21C> self)) {
    GT_FRAME(0x10u);
    {
        const u32 source = self->member;
        const u32 object = static_cast<u32>(operator_new(game, 0x14u));
        Class_08CB6B28_construct(game, object, source, 0u);
        return object;
    }
}

GT_FUNCTION(0x08C1A88Cu, func_08C1A88C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E18;
    return methods_08CD1E18;
}

GT_FUNCTION(0x08C1A89Cu, func_08C1A89C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E18;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1A968u, func_08C1A968, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E18;
    return methods_08CD1E18;
}

GT_FUNCTION(0x08C1A978u, func_08C1A978, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E18;
    operator_delete(game, self);
}

// Creates (destroy_word == 0) or destroys (destroy_word != 0) a global singleton and returns it.
GT_FUNCTION(0x08C1A988u, create_or_destroy_network_instance, Word, (Game &game, u32 destroy_word)) {
    const u32 destroy = destroy_word & 0xFFu;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (destroy != 0) {
        const u32 current = g_pdi_network_instance;
        if (current != 0) gt_core_object_release(game, current);
        g_pdi_network_instance = 0u;
    } else {
        const u32 current = g_pdi_network_instance;
        if (current != 0) {
            return current;
        }
        const Ptr<mPDINetwork> created = allocate_memory(game, 0x14u, 4u);
        mPDINetwork_construct(game, created);
        g_pdi_network_instance = created;
        gt_core_object_retain(game, created);
        acquire_initialized_instance(game, address_of(local_0));
        const Ptr<Object_08A9BACC> thread = local_0;
        if (thread == 0) gt_core_null_object_check(game);
        append_node_locked(game, thread, 0x08C1A988u);
        gt_core_holder_destroy(game, &local_0);
    }
    return g_pdi_network_instance;
}

GT_FUNCTION(0x08C1AA40u, assign_network_instance, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    get_pdi_network_instance(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08C1AB38u, destroy_4_byte_holder_range, Void, (Game &game, u32 at, u32 last, u32)) {
    if (last == at) return;
    GT_FRAME(0x10u);
    do {
        gt_core_holder_destroy(game, at);
        at += 4u;
    } while (last != at);
}

GT_FUNCTION(0x08C1ADA8u, func_08C1ADA8, Void, (Game &game, Ptr<Object_08C1ADA8> self, u32 value)) {
    self->f14 = static_cast<u16>(value);
}

GT_FUNCTION(0x08C1ADB0u, func_08C1ADB0, Word, (Game &game, Ptr<Object_08C1ADB0> self)) {
    return self->f16;
}

GT_FUNCTION(0x08C1ADB8u, func_08C1ADB8, Void, (Game &game, Ptr<Object_08C1ADB8> self, u32 value)) {
    self->f16 = value;
}

GT_FUNCTION(0x08C1ADC0u, func_08C1ADC0, Word, (Game &game, Ptr<Object_08C1ADC0> self)) {
    return self->f17;
}

GT_FUNCTION(0x08C1ADC8u, func_08C1ADC8, Void, (Game &game, Ptr<Object_08C1ADC8> self, u32 value)) {
    self->f17 = value;
}

GT_FUNCTION(0x08C1ADD0u, func_08C1ADD0, Word, (Game &game, Ptr<Object_08C1ADD0> self)) {
    return self->f18;
}

GT_FUNCTION(0x08C1ADD8u, func_08C1ADD8, Void, (Game &game, Ptr<Object_08C1ADD8> self, u32 value)) {
    self->f18 = value;
}

GT_FUNCTION(0x08C1ADE0u, func_08C1ADE0, Word, (Game &game, Ptr<Object_08C1ADE0> self)) {
    return self->f19;
}

GT_FUNCTION(0x08C1ADE8u, func_08C1ADE8, Void, (Game &game, Ptr<Object_08C1ADE8> self, u32 value)) {
    self->f19 = value;
}

GT_FUNCTION(0x08C1ADF0u, func_08C1ADF0, Word, (Game &game, Ptr<Object_08C1ADF0> self)) {
    return self->f1A;
}

GT_FUNCTION(0x08C1ADF8u, func_08C1ADF8, Void, (Game &game, Ptr<Object_08C1ADF8> self, u32 value)) {
    self->f1A = value;
}

GT_FUNCTION(0x08C1AED0u, func_08C1AED0, Void, (Game &game, u32 object, u32 source, u32 count, u32 argument)) {
    const u32 second = g_08C8E6A4;
    const u32 first = method_08C8E6A0[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    call_bound_with_integer_query(game, object, source, count, argument, frame.at(0x0u));
}

// call_bound_with_integer_query with a two-word holder on the stack, filled from the words of `method_08C8E6A8` and `g_08C8E6AC`
GT_FUNCTION(0x08C1AF04u, func_08C1AF04, Void, (Game &game, u32 object, u32 source, u32 count, u32 argument)) {
    const u32 second = g_08C8E6AC;
    const u32 first = method_08C8E6A8[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    call_bound_with_integer_query(game, object, source, count, argument, frame.at(0x0u));
}

// call_bound_with_integer_query with a two-word holder on the stack, filled from the words of `method_08C8E6B0` and `g_08C8E6B4`
GT_FUNCTION(0x08C1AF38u, func_08C1AF38, Void, (Game &game, u32 object, u32 source, u32 count, u32 argument)) {
    const u32 second = g_08C8E6B4;
    const u32 first = method_08C8E6B0[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    call_bound_with_integer_query(game, object, source, count, argument, frame.at(0x0u));
}

// call_bound_with_integer_query with a two-word holder on the stack, filled from the words of `method_08C8E6B8` and `g_08C8E6BC`
GT_FUNCTION(0x08C1AF6Cu, func_08C1AF6C, Void, (Game &game, u32 object, u32 source, u32 count, u32 argument)) {
    const u32 second = g_08C8E6BC;
    const u32 first = method_08C8E6B8[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    call_bound_with_integer_query(game, object, source, count, argument, frame.at(0x0u));
}

// call_bound_with_integer_query with a two-word holder on the stack, filled from the words of `method_08C8E6C0` and `g_08C8E6C4`
GT_FUNCTION(0x08C1AFA0u, func_08C1AFA0, Void, (Game &game, u32 object, u32 source, u32 count, u32 argument)) {
    const u32 second = g_08C8E6C4;
    const u32 first = method_08C8E6C0[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    call_bound_with_integer_query(game, object, source, count, argument, frame.at(0x0u));
}

// call_bound_with_integer_query with a two-word holder on the stack, filled from the words of `method_08C8E6C8` and `g_08C8E6CC`
GT_FUNCTION(0x08C1AFD4u, func_08C1AFD4, Void, (Game &game, u32 object, u32 source, u32 count, u32 argument)) {
    const u32 second = g_08C8E6CC;
    const u32 first = method_08C8E6C8[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    call_bound_with_integer_query(game, object, source, count, argument, frame.at(0x0u));
}

// call_bound_with_integer_query with a two-word holder on the stack, filled from the words of `method_08C8E6D0` and `g_08C8E6D4`
GT_FUNCTION(0x08C1B008u, func_08C1B008, Void, (Game &game, u32 object, u32 source, u32 count, u32 argument)) {
    const u32 second = g_08C8E6D4;
    const u32 first = method_08C8E6D0[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    call_bound_with_integer_query(game, object, source, count, argument, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B03Cu, mTime_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mTime_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08C1B11Cu, mTime_dow, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8E6FC;
    const u32 first = method_08C8E6F8[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_mtime_day_dow_value(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B150u, mTime_second, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8E704;
    const u32 first = method_08C8E700[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_mtime_day_dow_value(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B184u, mTime_minute, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8E70C;
    const u32 first = method_08C8E708[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_mtime_day_dow_value(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B1B8u, mTime_hour, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8E714;
    const u32 first = method_08C8E710[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_mtime_day_dow_value(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B1ECu, mTime_day, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8E71C;
    const u32 first = method_08C8E718[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_mtime_day_dow_value(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B220u, mTime_month, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8E724;
    const u32 first = method_08C8E720[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_mtime_day_dow_value(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B254u, mTime_year, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8E72C;
    const u32 first = method_08C8E728[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_mtime_day_dow_value(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B288u, mTime_racetime1000, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8E734;
    const u32 first = method_08C8E730[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_mtime_day_dow_value(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B374u, func_08C1B374, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E48;
    return methods_08CD1E48;
}

GT_FUNCTION(0x08C1B384u, func_08C1B384, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E48;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1B394u, func_08C1B394, Void, (Game &game, Ptr<Object_08C1B394>, u32 ptr)) {
    operator_delete(game, ptr);
}

GT_FUNCTION(0x08C1B414u, func_08C1B414, Word, (Game &game, Ptr<Object_08C1B394> self)) {
    self->method_table = methods_08CD1E48;
    return methods_08CD1E48;
}

GT_FUNCTION(0x08C1B424u, func_08C1B424, Void, (Game &game, Ptr<Object_08C1B394> self)) {
    self->method_table = methods_08CD1E48;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1B434u, get_shared_instance_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    copy_shared_instance(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08C1B474u, Class_08CD1E70_construct, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E70;
    for (const u32 offset : {0xCu, 4u, 8u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08C1B490u, func_08C1B490, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E70;
    return methods_08CD1E70;
}

GT_FUNCTION(0x08C1B4A0u, Class_08CD1E60_destroy, Word, (Game &game, Ptr<Object_08C1B4A0> self)) {
    self->method_table = methods_08CD1E60;
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 0x110u);
    }
    return func_08C1B490(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C1B50Cu, Class_08CD1E60_destroy_and_free, Void, (Game &game, Ptr<Object_08C1B4A0> self)) {
    self->method_table = methods_08CD1E60;
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 272u);
        func_08C1B490(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1B54Cu, Class_08CD1E70_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E70;
    return methods_08CD1E70;
}

GT_FUNCTION(0x08C1B55Cu, Class_08CD1E70_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1B6B0u, func_08C1B6B0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E98;
    return methods_08CD1E98;
}

GT_FUNCTION(0x08C1B6C0u, func_08C1B6C0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD1E98;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C1B78Cu, func_08C1B78C, Word, (Game &game, Ptr<Object_08C1B6D0> self)) {
    self->method_table = methods_08CD1E98;
    return methods_08CD1E98;
}

GT_FUNCTION(0x08C1B79Cu, func_08C1B79C, Void, (Game &game, Ptr<Object_08C1B6D0> self)) {
    self->method_table = methods_08CD1E98;
    operator_delete(game, self);
}

// Descent from the root at header+8 (children +0xC / +8, key text at +0x10 with its length in the word before it), comparing
// the key at [a1] with 0x08B36170 over the shorter length, then by length; answers the last node whose order was negative (header+4 when
// none).
GT_FUNCTION(0x08C1BA58u, find_upper_bound_by_string, Word, (Game &game, Ptr<Object_0896BF44> header, Ptr<u32> key_ref)) {
    GT_FRAME(0x30u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(header->string_tree.parent.root);
    Ptr<Object_08B5F174> result = address_of(header->string_tree);
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = *key_ref;
        do {
            const u32 key_length = word(game, key - 0xCu);
            put(game, frame.at(0u), key_length);
            const Ptr<Object_08838DA8_1> text = node->entry.f0;
            const u32 length = word(game, text - 0xCu);
            put(game, frame.at(4u), length);
            const bool length_is_less = length < key_length;
            const u32 shorter = word(game, frame.at(length_is_less ? 4u : 0u));
            u32 order = key_length - length;
            const u32 compared = gt_libc_memcmp(game, key, text, shorter);
            if (compared != 0u) order = compared;
            if (static_cast<s32>(order) >= 0) {
                node = node->rightmost.f0;
            } else {
                result = node;
                node = node->leftmost.leftmost;
            }
        } while (node != 0u);
    }
    return result;
}

// Same descent as 0x08C1BA58 (same asm).
GT_FUNCTION(0x08C1BC9Cu, find_upper_bound_by_string_2, Word, (Game &game, Ptr<Object_0896BF44> header, Ptr<u32> key_ref)) {
    GT_FRAME(0x30u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(header->string_tree.parent.root);
    Ptr<Object_08B5F174> result = address_of(header->string_tree);
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = *key_ref;
        do {
            const u32 key_length = word(game, key - 0xCu);
            put(game, frame.at(0u), key_length);
            const Ptr<Object_08838DA8_1> text = node->entry.f0;
            const u32 length = word(game, text - 0xCu);
            put(game, frame.at(4u), length);
            const bool length_is_less = length < key_length;
            const u32 shorter = word(game, frame.at(length_is_less ? 4u : 0u));
            u32 order = key_length - length;
            const u32 compared = gt_libc_memcmp(game, key, text, shorter);
            if (compared != 0u) order = compared;
            if (static_cast<s32>(order) >= 0) {
                node = node->rightmost.f0;
            } else {
                result = node;
                node = node->leftmost.leftmost;
            }
        } while (node != 0u);
    }
    return result;
}

// insert_string_keyed_node(map, force_left, hint, key): inserts a node into the red-black tree whose header is map + 4. The node goes left (flag 1) when force_left is set, the hint is the header, or the key string
// compares below the hint's key (gt_libc_memcmp on the lengths' minimum, the length difference breaking a tie); a node of 0x18 bytes is allocated (allocate_memory(0x18, 4)), its key copy-constructed
// (String_copy(node + 0x10, key), func_08A40C44(node + 0x14, key + 4)), tree_insert_and_rebalance(flag, node, hint, header) links and rebalances it, map[5] is incremented. v0 = the node.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): force_left set or the hint being the header (the node goes left without a comparison, s6 = 1), a comparison that answers 0 (the length difference decides) and a null allocation (the key copy is skipped).
GT_FUNCTION(0x08C1BE44u, insert_string_keyed_node, Word, (Game &game, Ptr<Object_08C1BE44> map, u32 force_left, Ptr<Object_08C1BE44_2> hint, Ptr<u32> key)) {
    const u32 header = map + 4u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    u32 left = 1u;
    if (force_left == 0u && hint != header) {
        left = 0u;
        const Ptr<Object_08838DA8_1> data = *key;
        const Ptr<Object_08838DA8_1> hint_key = hint->f10;
        u32 difference = word(game, data - 0xCu);
        local_0 = difference;
        const u32 hint_length = word(game, hint_key - 0xCu);
        const u32 shorter = hint_length < difference ? hint_length : difference;
        local_4 = hint_length;
        difference -= hint_length;
        const u32 result = gt_libc_memcmp(game, data, hint_key, shorter);
        if (result != 0u) difference = result;
        if (static_cast<s32>(difference) < 0) left = 1u;
    }
    const Ptr<Object_08B5F2B8_1> node = allocate_memory(game, 0x18u, 4u);
    if (node + 0x10u != 0u) {
        String_copy(game, node + 0x10u, key);
        func_08A40C44(game, address_of(node->key), key + 4u);
    }
    tree_insert_and_rebalance(game, left, node, pointer_cast<Object_08B5F2B8_1>(hint), header);
    map->f14 += 1u;
    return node;
}

} // namespace gt::game
