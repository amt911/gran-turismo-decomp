// Functions from 08BA4000 on, in address order.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/matrices.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BA42B0u, func_08BA42B0, Word, (Game &game, Ptr<Object_08BA3C2C> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BA42C0u, func_08BA42C0, Void, (Game &game, Ptr<Object_08BA3C2C> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA4510u, func_08BA4510, Word, (Game &game, Ptr<Object_08BA3C50> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BA4520u, func_08BA4520, Void, (Game &game, Ptr<Object_08BA3C50> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA4530u, func_08BA4530, Word, (Game &)) {
    return text_08CA0380;
}

GT_FUNCTION(0x08BA453Cu, func_08BA453C, Word, (Game &)) {
    return text_08CA0384;
}

GT_FUNCTION(0x08BA4548u, func_08BA4548, Word, (Game &)) {
    return text_08CA0388;
}

GT_FUNCTION(0x08BA4554u, func_08BA4554, Word, (Game &)) {
    return text_08CA038C;
}

GT_FUNCTION(0x08BA4560u, func_08BA4560, Word, (Game &)) {
    return text_08CA0390;
}

GT_FUNCTION(0x08BA456Cu, func_08BA456C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1118;
    return methods_08CC1118;
}

GT_FUNCTION(0x08BA457Cu, func_08BA457C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1118;
    operator_delete(game, self);
}

// 0x08BA45D0
GT_FUNCTION(0x08BA45D0u, func_08BA45D0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_replacement_object_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_replacement_object_is_ready)) != 0u) {
        g_replacement_object_methods = methods_08CC1100;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_replacement_object_is_ready));
    }
    return &g_replacement_object_methods;
}

GT_FUNCTION(0x08BA4648u, func_08BA4648, Word, (Game &game, Ptr<Object_08BA458C> self)) {
    self->method_table = methods_08CC1118;
    return methods_08CC1118;
}

GT_FUNCTION(0x08BA4658u, func_08BA4658, Void, (Game &game, Ptr<Object_08BA458C> self)) {
    self->method_table = methods_08CC1118;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA4668u, Class_08CC1180_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1180;
    return methods_08CC1180;
}

GT_FUNCTION(0x08BA4678u, Class_08CC1180_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1180;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA4688u, func_08BA4688, Word, (Game &)) {
    return text_08CA0394;
}

// Adjustor thunk: moves the second argument back to the object start.
GT_FUNCTION(0x08BA4694u, func_08BA4694, Word, (Game &game, u32 self, u32 source_part, Ptr<u8> third)) {
    const Ptr<Object_0887ED1C_1> source = source_part - 0x70u;
    return Class_08CC1130_construct_point_set_by_name(game, self, source, third);
}

GT_FUNCTION(0x08BA469Cu, Class_08CC1130_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CC1130_destroy_and_free(game, self + 0xFFFFFF90u);
}

GT_FUNCTION(0x08BA46A4u, func_08BA46A4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC11B0;
    return methods_08CC11B0;
}

GT_FUNCTION(0x08BA46B4u, func_08BA46B4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC11B0;
    operator_delete(game, self);
}

// Deletes a1: its four members in reverse order, then the memory.
GT_FUNCTION(0x08BA46C4u, Class_08CC1198_delete_object, Void, (Game &game, Ptr<Object_08BA46C4>, Ptr<Object_08881A4C> self)) {
    {
        GT_FRAME(0x10u);
        if (self == 0u) return;
        func_08884B0C(game, address_of(self->f3C));
        Class_08CBF948_destroy(game, address_of(self->f28));
        Class_08CBF868_destroy(game, address_of(self->f14));
        Class_08CC1460_destroy(game, self);
    }
    operator_delete(game, self);
}

// 0x08BA4720
GT_FUNCTION(0x08BA4720u, func_08BA4720, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_argument_child_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_argument_child_is_ready)) != 0u) {
        g_argument_child = methods_08CC1198;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_argument_child_is_ready));
    }
    return &g_argument_child;
}

GT_FUNCTION(0x08BA4798u, func_08BA4798, Word, (Game &game, Ptr<Object_08BA46C4> self)) {
    self->method_table = pointer_cast<Object_08BA46C4_0>(methods_08CC11B0);
    return methods_08CC11B0;
}

GT_FUNCTION(0x08BA47A8u, func_08BA47A8, Void, (Game &game, Ptr<Object_08BA46C4> self)) {
    self->method_table = pointer_cast<Object_08BA46C4_0>(methods_08CC11B0);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA47B8u, Class_08CC1130_destroy_from_part, Word, (Game &game, u32 self)) {
    return Class_08CC1130_destroy(game, self + 0xFFFFFF90u);
}

GT_FUNCTION(0x08BA47C0u, Class_08CC1238_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1238;
    return methods_08CC1238;
}

GT_FUNCTION(0x08BA47D0u, Class_08CC1238_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1238;
    operator_delete(game, self);
}

// copy_member_holder with other constants:
GT_FUNCTION(0x08BA47E0u, Class_08CC1218_copy_matrix_from_offset, Word, (Game &game, Ptr<Object_08BA47E0> self, u32 base_address)) {
    GT_FRAME(0x10u);
    copy_matrix4_vfpu(game, self, base_address + 0x10u);
    return self;
}

GT_FUNCTION(0x08BA480Cu, func_08BA480C, Word, (Game &game, Ptr<Object_08BA47E0> self)) {
    return self->low;
}

GT_FUNCTION(0x08BA4814u, func_08BA4814, Word, (Game &game, Ptr<Object_08BA47E0> self)) {
    return self->high;
}

GT_FUNCTION(0x08BA481Cu, func_08BA481C, Word, (Game &)) {
    return text_08CA03B4;
}

GT_FUNCTION(0x08BA4828u, Class_08CC11C8_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CC11C8_destroy_and_free(game, self + 0xFFFFFF90u);
}

GT_FUNCTION(0x08BA48E0u, func_08BA48E0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1288;
    return methods_08CC1288;
}

GT_FUNCTION(0x08BA48F0u, func_08BA48F0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1288;
    operator_delete(game, self);
}

// Destroys the six members from the last to the first, then the object itself.
GT_FUNCTION(0x08BA4900u, Class_08CC1270_delete_object, Void, (Game &game, Ptr<Object_08BA4900>, Ptr<Object_08BA4900_1> self)) {
    {
        GT_FRAME(0x10u);
        if (self == 0u) return;
        Class_08CBF890_destroy(game, address_of(self->f64));
        Class_08CBF868_destroy(game, address_of(self->f50));
        Class_08CBF948_destroy(game, address_of(self->f3C));
        func_08884B0C(game, address_of(self->f28));
        Class_08CBF840_destroy(game, self + 0x14u);
        Class_08CC16E8_destroy(game, address_of(self->f4));
    }
    operator_delete(game, self);
}

// 0x08BA496C
GT_FUNCTION(0x08BA496Cu, func_08BA496C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75E08 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75E08)) != 0u) {
        g_08D75E10 = methods_08CC1270;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75E08));
    }
    return &g_08D75E10;
}

GT_FUNCTION(0x08BA49E4u, Class_08CC1258_call_child_virtual_method, Word, (Game &game, Ptr<Object_08BA49E4> self)) {
    const Ptr<Object_08BA47E0> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BA49E4_table> table = child->method_table;
        const u32 method = table->method_address;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BA4A08u, func_08BA4A08, Word, (Game &game, Ptr<Object_08BA4900> self)) {
    self->method_table = methods_08CC1288;
    return methods_08CC1288;
}

GT_FUNCTION(0x08BA4A18u, func_08BA4A18, Void, (Game &game, Ptr<Object_08BA4900> self)) {
    self->method_table = methods_08CC1288;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA4A28u, func_08BA4A28, Word, (Game &game, Ptr<Object_08BA47E0> self)) {
    self->method_table = pointer_cast<Object_08BA49E4_table>(methods_08CC1238);
    return methods_08CC1238;
}

GT_FUNCTION(0x08BA4A38u, func_08BA4A38, Void, (Game &game, Ptr<Object_08BA47E0> self)) {
    self->method_table = pointer_cast<Object_08BA49E4_table>(methods_08CC1238);
    operator_delete(game, self);
}

// Adjustor thunk: moves the second argument back to the object start.
GT_FUNCTION(0x08BA4A48u, func_08BA4A48, Word, (Game &game, u32 object, u32 owner_part, u32 value)) {
    const Ptr<Object_0887FA54_1> owner = owner_part - 0x70u;
    return Class_08CC11C8_construct(game, object, owner, value);
}

GT_FUNCTION(0x08BA4A50u, Class_08CC11C8_destroy_from_part, Word, (Game &game, u32 self)) {
    return Class_08CC11C8_destroy(game, self + 0xFFFFFF90u);
}

GT_FUNCTION(0x08BA4A58u, func_08BA4A58, Word, (Game &game, Ptr<Object_08BA49E4> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BA4A68u, func_08BA4A68, Void, (Game &game, Ptr<Object_08BA49E4> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA4BCCu, func_08BA4BCC, Word, (Game &, Ptr<Object_08880468> first)) {
    return first;
}

GT_FUNCTION(0x08BA4BD4u, func_08BA4BD4, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08BA4BDCu, func_08BA4BDC, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BA4BE4u, func_08BA4BE4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4BECu, func_08BA4BEC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4BF4u, func_08BA4BF4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4BFCu, func_08BA4BFC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C04u, func_08BA4C04, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C0Cu, func_08BA4C0C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C14u, func_08BA4C14, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C1Cu, func_08BA4C1C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C24u, func_08BA4C24, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C2Cu, func_08BA4C2C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C34u, func_08BA4C34, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C3Cu, func_08BA4C3C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C44u, func_08BA4C44, DoubleWord, (Game &game, Ptr<Object_08BA4BE4> self)) {
    return pair(self->f8, self->fC);
}

GT_FUNCTION(0x08BA4C50u, func_08BA4C50, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C58u, func_08BA4C58, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C60u, func_08BA4C60, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C68u, func_08BA4C68, Word, (Game &)) {
    return 3u;
}

GT_FUNCTION(0x08BA4C70u, func_08BA4C70, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C78u, func_08BA4C78, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C80u, func_08BA4C80, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4C88u, func_08BA4C88, Word, (Game &)) {
    return 0u;
}

// The 64-bit value 1.
GT_FUNCTION(0x08BA4C90u, func_08BA4C90, DoubleWord, (Game &)) {
    return pair(0x1u, 0x0u);
}

GT_FUNCTION(0x08BA4C9Cu, func_08BA4C9C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4CA4u, func_08BA4CA4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4CACu, func_08BA4CAC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4CB4u, func_08BA4CB4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BA4CBCu, func_08BA4CBC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BA4CC4u, func_08BA4CC4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BA4CCCu, func_08BA4CCC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA4CD4u, func_08BA4CD4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BA4CDCu, func_08BA4CDC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BA4CE4u, func_08BA4CE4, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08BA4CF0u, func_08BA4CF0, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BA4CF8u, func_08BA4CF8, Word, (Game &game, Ptr<Object_08BA4BE4> self)) {
    self->method_table = methods_08CBF368;
    return methods_08CBF368;
}

GT_FUNCTION(0x08BA4D08u, func_08BA4D08, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08BA4D20u, func_08BA4D20, Void, (Game &game, Ptr<Object_088813A8> context, u32 target)) {
    submit_scaled_request_to_device(game, context, target);
}

GT_FUNCTION(0x08BA4D28u, func_08BA4D28, Word, (Game &game, Ptr<Object_0888062C> self, u32 item)) {
    return forward_item_to_hook(game, self, item);
}

GT_FUNCTION(0x08BA4D30u, func_08BA4D30, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1390;
    return methods_08CC1390;
}

GT_FUNCTION(0x08BA4D40u, func_08BA4D40, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1390;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA4DC8u, Class_08CC13A8_call_child_virtual_method, Word, (Game &game, Ptr<Object_08BA4DC8> self)) {
    const Ptr<Object_088FBC1C> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BA4DC8_table> table = child->method_table;
        const u32 method = table->method_address;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BA4DECu, func_08BA4DEC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1390;
    return methods_08CC1390;
}

GT_FUNCTION(0x08BA4DFCu, func_08BA4DFC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1390;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA4E0Cu, func_08BA4E0C, Void, (Game &game, Ptr<Object_08BA4BE4> self)) {
    self->method_table = methods_08CBF368;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA4E1Cu, func_08BA4E1C, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x08BA4E2Cu, func_08BA4E2C, Void, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA4E3Cu, func_08BA4E3C, Word, (Game &game, Ptr<Object_08BA4DC8> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BA4E4Cu, func_08BA4E4C, Void, (Game &game, Ptr<Object_08BA4DC8> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA4E5Cu, func_08BA4E5C, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x08BA4E6Cu, func_08BA4E6C, Void, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    operator_delete(game, self);
}

// Builds two type-information style static objects once, the first one's base before it.
GT_FUNCTION(0x08BA4E7Cu, build_type_info_pair, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_type_info_pair_is_ready_b->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_type_info_pair_is_ready_b))) != 0u) {
        if (g_static_type_info_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready))) != 0u) {
            g_08D752B0 = data_static_type_info_table;
            g_08D752AC = data_shared_type_name;
            g_static_type_info_record->f0 = 0u;
            cxa_guard_release(game, &g_static_type_info_is_ready);
        }
        g_type_info_pair_target = &g_static_type_info_record;
        cxa_guard_release(game, &g_type_info_pair_is_ready_b);
    }
    if (g_type_info_pair_is_ready_a->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_type_info_pair_is_ready_a))) != 0u) {
        g_type_info_pair_data = data_type_info_descriptor;
        g_type_info_pair_next = &g_type_info_pair_target;
        g_type_info_pair = 0u;
        cxa_guard_release(game, &g_type_info_pair_is_ready_a);
    }
    return &g_type_info_pair;
}

GT_FUNCTION(0x08BA4FE8u, func_08BA4FE8, Word, (Game &game)) {
    return get_named_type_info(game);
}

// Builds two type-information style static objects once, the first one's base before it.
GT_FUNCTION(0x08BA4FF0u, build_type_info_pair_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_type_info_pair_is_ready_b->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_type_info_pair_is_ready_b))) != 0u) {
        if (g_static_type_info_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready))) != 0u) {
            g_08D752B0 = data_static_type_info_table;
            g_08D752AC = data_shared_type_name;
            g_static_type_info_record->f0 = 0u;
            cxa_guard_release(game, &g_static_type_info_is_ready);
        }
        g_type_info_pair_target = &g_static_type_info_record;
        cxa_guard_release(game, &g_type_info_pair_is_ready_b);
    }
    if (g_type_info_pair_is_ready_a->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_type_info_pair_is_ready_a))) != 0u) {
        g_type_info_pair_data = data_type_info_descriptor;
        g_type_info_pair_next = &g_type_info_pair_target;
        g_type_info_pair = 0u;
        cxa_guard_release(game, &g_type_info_pair_is_ready_a);
    }
    return &g_type_info_pair;
}

GT_FUNCTION(0x08BA50E8u, func_08BA50E8, Word, (Game &game)) {
    return build_type_info_pair_2(game);
}

GT_FUNCTION(0x08BA5134u, Class_08CC16A0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC16A0;
    return methods_08CC16A0;
}

GT_FUNCTION(0x08BA5144u, Class_08CC16A0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC16A0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA5154u, func_08BA5154, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BA515Cu, func_08BA515C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BA5164u, func_08BA5164, Word, (Game &, Ptr<Object_08881A4C> first)) {
    return first;
}

GT_FUNCTION(0x08BA516Cu, func_08BA516C, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08BA5174u, copy_vector3, Void, (Game &game, Ptr<Vector3> self, Ptr<Vector3> object)) {
    float xz_value = object->x;
    bits(self->x) = bits_of(xz_value);
    const float y_value = object->y;
    bits(self->y) = bits_of(y_value);
    xz_value = object->z;
    bits(self->z) = bits_of(xz_value);
}

GT_FUNCTION(0x08BA5190u, func_08BA5190, Word, (Game &game, Ptr<Object_08883B7C> self, Ptr<Object_08883B7C_1> a1)) {
    return update_camera_record(game, self, a1);
}

GT_FUNCTION(0x08BA5198u, func_08BA5198, Void, (Game &game, Ptr<Object_08881F18> self, Ptr<Object_08881F18_1> a1)) {
    submit_source_if_ready(game, self, a1);
}

GT_FUNCTION(0x08BA51A0u, func_08BA51A0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC14D8;
    return methods_08CC14D8;
}

GT_FUNCTION(0x08BA51B0u, func_08BA51B0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC14D8;
    operator_delete(game, self);
}

// 0x08BA5310
GT_FUNCTION(0x08BA5310u, func_08BA5310, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_override_node_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_override_node_is_ready)) != 0u) {
        g_override_node = methods_08CC14C0;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_override_node_is_ready));
    }
    return &g_override_node;
}

// The begin pointer of a word vector, or null when it is empty.
GT_FUNCTION(0x08BA5388u, func_08BA5388, Word, (Game &game, Ptr<Object_08BA5388> self)) {
    const Ptr<u8> begin = pointer_cast<u8>(self->point_list.begin);
    const u32 end = self->point_list.end;
    const s32 count = static_cast<s32>(end - begin) >> 2;
    return count != 0 ? begin.address : 0u;
}

GT_FUNCTION(0x08BA53A0u, Class_08CC1488_copy_matrix_from_offset, Word, (Game &game, Ptr<Object_08BA5388> self, u32 base_address)) {
    GT_FRAME(0x10u);
    copy_matrix4_vfpu(game, self, base_address + 0x10u);
    return self;
}

GT_FUNCTION(0x08BA53CCu, copy_three_floats_2, Void, (Game &game, Ptr<Object_08BA53CC> self, Ptr<Object_08BA53CC_1> object)) {
    float xz_value = object->xz_value;
    self->f0 = bits_of(xz_value);
    const float y_value = object->y_value;
    self->y_value = bits_of(y_value);
    xz_value = object->f38;
    self->f8 = bits_of(xz_value);
}

GT_FUNCTION(0x08BA53E8u, Class_08CC14A8_call_child_virtual_method, Word, (Game &game, Ptr<Object_08BA53E8> self)) {
    const Ptr<Object_08BA5388> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BA53E8_table> table = child->method_table;
        const u32 method = table->method_address;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BA540Cu, func_08BA540C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC14D8;
    return methods_08CC14D8;
}

GT_FUNCTION(0x08BA541Cu, func_08BA541C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC14D8;
    operator_delete(game, self);
}

// Number of 12-byte elements between +0x50 and +0x54.
GT_FUNCTION(0x08BA56C0u, Class_08CC1488_get_element_count, Word, (Game &game, Ptr<Object_08BA5388> self)) {
    const Ptr<u8> begin = pointer_cast<u8>(self->point_list.begin);
    const s32 bytes = static_cast<s32>(self->point_list.end - begin);
    const s32 words = bytes >> 2;
    const auto product = static_cast<s64>(words) * 0x55555556;
    return static_cast<u32>(product >> 32) - static_cast<u32>(bytes >> 31);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BA57ACu, func_08BA57AC, Word, (Game &game, u32 self)) {
    return Class_08CC14D8_set_vtable_pointers(game, self - 0x4u);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BA57D0u, Class_08CC14D8_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CC14D8_destroy_and_free(game, self - 0x4u);
}

// Thunk for the base at -4: sets its two vtables and goes on with operator_delete.
GT_FUNCTION(0x08BA57D8u, Class_08CC14D8_destroy_and_free, Void, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    self->secondary_method_table = methods_08CC16A0;
    operator_delete(game, self);
}

// Builds two type-information style static objects once, the first one's base before it.
GT_FUNCTION(0x08BA57F4u, init_static_type_info, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75058->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75058))) != 0u) {
        if (g_static_type_info_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready))) != 0u) {
            g_08D752B0 = data_static_type_info_table;
            g_08D752AC = data_shared_type_name;
            g_static_type_info_record->f0 = 0u;
            cxa_guard_release(game, &g_static_type_info_is_ready);
        }
        g_static_type_info_target = &g_static_type_info_record;
        cxa_guard_release(game, &g_08D75058);
    }
    if (g_static_type_info_is_ready_a->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready_a))) != 0u) {
        g_static_type_info_data = data_static_type_info_entry;
        g_static_type_info_next = &g_static_type_info_target;
        g_static_type_info = 0u;
        cxa_guard_release(game, &g_static_type_info_is_ready_a);
    }
    return &g_static_type_info;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BA58ECu, func_08BA58EC, Word, (Game &game, u32 self)) {
    return Class_08CC14D8_set_vtable_pointers_2(game, self - 0x4u);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BA5910u, Class_08CC14D8_destroy_and_free_from_part_2, Void, (Game &game, u32 self)) {
    Class_08CC14D8_destroy_and_free_2(game, self - 0x4u);
}

// Class_08CC14D8_destroy_and_free_from_part with other constants:
GT_FUNCTION(0x08BA5918u, Class_08CC14D8_destroy_and_free_2, Void, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    self->secondary_method_table = methods_08CC16A0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA5934u, func_08BA5934, Word, (Game &game, Ptr<Object_08BA53E8> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BA5944u, func_08BA5944, Void, (Game &game, Ptr<Object_08BA53E8> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

// Builds two type-information style static objects once, the first one's base before it.
GT_FUNCTION(0x08BA5954u, init_static_type_info_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75058->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75058))) != 0u) {
        if (g_static_type_info_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready))) != 0u) {
            g_08D752B0 = data_static_type_info_table;
            g_08D752AC = data_shared_type_name;
            g_static_type_info_record->f0 = 0u;
            cxa_guard_release(game, &g_static_type_info_is_ready);
        }
        g_static_type_info_target = &g_static_type_info_record;
        cxa_guard_release(game, &g_08D75058);
    }
    if (g_static_type_info_is_ready_a->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready_a))) != 0u) {
        g_static_type_info_data = data_static_type_info_entry;
        g_static_type_info_next = &g_static_type_info_target;
        g_static_type_info = 0u;
        cxa_guard_release(game, &g_static_type_info_is_ready_a);
    }
    return &g_static_type_info;
}

GT_FUNCTION(0x08BA5A4Cu, func_08BA5A4C, Word, (Game &game)) {
    return init_static_type_info_2(game);
}

GT_FUNCTION(0x08BA5C24u, func_08BA5C24, Word, (Game &game)) {
    return initialize_static_tables_2(game);
}

// One-time construction of guarded static objects and their links.
GT_FUNCTION(0x08BA5C2Cu, initialize_static_objects, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (g_08D75158->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75158))) != 0u) {
        if (g_linked_static_object_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_static_object_is_ready))) != 0u) {
            g_08D75254 = data_static_type_info;
            g_08D75250 = data_type_name;
            g_08D7524C->f0 = 0u;
            cxa_guard_release(game, &g_linked_static_object_is_ready);
        }
        g_08D75270 = &g_08D7524C;
        if (g_08D75138->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75138))) != 0u) {
            g_08D75248 = 0x00000000u;
            g_08D75244 = 0x00000000u;
            g_08D75240 = 0u;
            cxa_guard_release(game, &g_08D75138);
        }
        g_08D75274 = &g_08D75240;
        cxa_guard_release(game, &g_08D75158);
    }
    if (g_08D75150->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75150))) != 0u) {
        g_08D7526C = data_static_type_info;
        g_08D75268 = &g_08D75270;
        g_08D75264->f0 = 0u;
        cxa_guard_release(game, &g_08D75150);
    }
    return &g_08D75264;
}

GT_FUNCTION(0x08BA5D74u, func_08BA5D74, Word, (Game &game)) {
    return initialize_static_objects(game);
}

GT_FUNCTION(0x08BA5D7Cu, func_08BA5D7C, Word, (Game &, Ptr<u32> first)) {
    return first;
}

GT_FUNCTION(0x08BA5D84u, func_08BA5D84, Word, (Game &)) {
    return 3u;
}

GT_FUNCTION(0x08BA5E84u, func_08BA5E84, Word, (Game &game)) {
    return initialize_static_pair(game);
}

GT_FUNCTION(0x08BA5E8Cu, func_08BA5E8C, Word, (Game &, Ptr<Object_0886AAA4_1> first)) {
    return first;
}

GT_FUNCTION(0x08BA5E94u, func_08BA5E94, Word, (Game &)) {
    return 2u;
}

// Address of the member at +4, building it unless bit 1 of +0x14 is set.
GT_FUNCTION(0x08BA5E9Cu, Class_08CC1798_get_or_build_member, Word, (Game &game, Ptr<Object_08BA5E9C> self)) {
    const u32 ready = (self->ready_flags >> 1) & 1u;
    if (ready == 0u) return func_08AF8738(game);
    return self + 0x4u;
}

// The word at +0x10, computed on demand unless bit 0 of +0x14 is set.
GT_FUNCTION(0x08BA5EBCu, Class_08CC1798_get_or_compute_value, Word, (Game &game, Ptr<Object_08BA5E9C> self, float value)) {
    const u32 ready = self->ready_flags & 1u;
    if (ready == 0u) {
        return func_08AF8740(game, value);
    } else {
        return self->f10;
    }
}

GT_FUNCTION(0x08BA5EDCu, func_08BA5EDC, Word, (Game &)) {
    return 196u;
}

GT_FUNCTION(0x08BA5EE4u, func_08BA5EE4, Word, (Game &, Ptr<Object_08AF8590> self)) {
    return self + 40u;
}

GT_FUNCTION(0x08BA5F14u, Class_08CC17C0_get_virtual_minus_cached, Word, (Game &game, Ptr<Object_08AF8590> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08AF8590> self = value;
        u32 result = 0u;
        const u32 answer = self->cached_value;
        if (answer != 0u) {
            const u32 reported = call_pointer(game, self->method_table->target, {self}).v0;
            result = reported - self->cached_value;
        }
        return result;
    }
}

GT_FUNCTION(0x08BA5F5Cu, Class_08CC1798_destroy, Word, (Game &game, Ptr<Object_08BA5E9C> self)) {
    self->method_table = methods_08CC1798;
    return func_08AF86DC(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BA5F6Cu, Class_08CC1798_destroy_and_free, Void, (Game &game, Ptr<Object_08BA5E9C> self)) {
    self->method_table = methods_08CC1798;
    {
        GT_FRAME(0x10u);
        func_08AF86DC(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA6068u, func_08BA6068, Word, (Game &game, Ptr<Object_08BA6068> self)) {
    self->method_table = methods_08CC1730;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BA6078u, Class_08CC1730_destroy_and_free, Void, (Game &game, Ptr<Object_08BA6068> self)) {
    self->method_table = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA60ACu, func_08BA60AC, Word, (Game &game, Ptr<Object_08885558> self)) {
    return call_if_child_exists(game, self);
}

GT_FUNCTION(0x08BA60B4u, func_08BA60B4, Void, (Game &game, Ptr<Object_0888654C> self, u32 query)) {
    refresh_from_query_result(game, self, query);
}

GT_FUNCTION(0x08BA60BCu, func_08BA60BC, Void, (Game &)) {
}

GT_FUNCTION(0x08BA60C4u, func_08BA60C4, Word, (Game &game, Ptr<Object_08BA60C4> self)) {
    return self->f8;
}

GT_FUNCTION(0x08BA60CCu, func_08BA60CC, Word, (Game &game, Ptr<Object_08BA60CC> self)) {
    return self->f24;
}

GT_FUNCTION(0x08BA60D4u, func_08BA60D4, Word, (Game &game, Ptr<Object_08BA60D4> self)) {
    return self->f4;
}

GT_FUNCTION(0x08BA60DCu, func_08BA60DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA60E4u, func_08BA60E4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA60ECu, func_08BA60EC, Word, (Game &game, Ptr<Object_08BA60DC> self)) {
    const Ptr<Object_08BA60EC_vtable> vtable = self->method_table;
    const u32 method = vtable->method_address;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08BA6100u, func_08BA6100, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA6108u, set_spare_slot_value, Word, (Game &game, Ptr<Object_08BA6108> self, u32 value)) {
    const u32 current = self->current_index;
    const Ptr<Object_08BA6108_result> object = self->spare_slots[1u - current].f0;
    if (object != 0u) object->f4 = value;
    return object;
}

GT_FUNCTION(0x08BA6130u, get_spare_slot_value, Word, (Game &game, Ptr<Object_08BA6130> self)) {
    const u32 current = self->current_index;
    const Ptr<Object_08BA6130_buffer> buffer = self->f14[1u - current].f0;
    u32 value = 0u;
    if (buffer != 0u) value = buffer->f4;
    return value;
}

GT_FUNCTION(0x08BA615Cu, func_08BA615C, Word, (Game &game, Ptr<Object_08BA615C> self, u32 index)) {
    return self->fC[index];
}

GT_FUNCTION(0x08BA62A8u, Class_08CC1780_call_child_virtual, Word, (Game &game, Ptr<Object_08BA62A8> self)) {
    const Ptr<Object_08BA616C> object = self->child;
    if (object == 0u) return object;
    low_word_before(game, object->method_table);
    const Ptr<Object_08BA62A8_answer> answer = object->method_table;
    const u32 method_address = answer->method_address;
    low_word_before(game, answer);
    return call_address(game, method_address, {object}).v0;
}

GT_FUNCTION(0x08BA62CCu, Class_08CC1840_call_child_virtual, Word, (Game &game, Ptr<Object_08BA62CC> self)) {
    const Ptr<Object_08AF8590> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BA5EEC_table> table = child->method_table;
        const u32 method = table->child_method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

// 0x08BA6470 (a0 = object, a1 / a2 = arguments): 0x08B569A0, then for each index below the count the node at +8 reports
// (its +0x48 counter's virtual at +0x48, else the half at +0x10 of its +0x40 table) a hit through 0x08884D6C sends
// +0x10 / +0x14 too; the tail 0x08B56940 unlocks and ignores the a0 it is handed.
// The node is read again for 0x08884D6C, after the count.
GT_FUNCTION(0x08BA6470u, Class_08CC1710_draw_flagged_node_entries, Word, (Game &game, Ptr<Object_08BA61DC> self, u32, u32 arg2)) {
    GT_FRAME(0x20u);
    render::push_matrix(game);
    render::multiply_matrix(game, self->slot.matrix);
    u32 index = 0u;
    Ptr<Object_088737EC> node = self->slot.matrix;
    for (;;) {
        const Ptr<Object_08884B98_object> counter = bits(node->f48.f0);
        u32 limit;
        if (counter != 0u) {
            limit = call_pointer(game, counter->method_table->method_address, {counter}).v0;
        } else {
            const Ptr<Object_088853F0_1> table = node->container.f8[0u];
            if (table == 0u) break;
            limit = table->entry_count;
        }
        if (index >= limit) break;
        node = self->slot.matrix;
        if (is_flag_set(game, node, index) != 0u) {
            run_entry_by_selector(game, self->slot.context.f4, arg2, 0u, index, self->slot.context.f8);
            node = self->slot.matrix;
        }
        ++index;
    }
    frame.close();
    return render::pop_matrix(game);
}

// Assigns the {value, shared block} pair at source to the spare one of the two slots of the object.
GT_FUNCTION(0x08BA68F0u, assign_spare_slot_pair, Word, (Game &game, Ptr<Object_08BA68F0> object, Ptr<Object_08BA68F0_1> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BA68F0_slot> slot = address_of(object->spare_slots[1u - object->current_index]);
    const Ptr<Object_08BA68F0_result> block = source->block;
    const u32 value = source->f0;
    retain_block(game, block);
    const Ptr<Object_08BA68F0_result> previous = slot->previous;
    slot->f0 = value;
    Ptr<Object_08BA68F0_result> left = previous;
    if (block != previous) {
        retain_block(game, block);
        if (block != 0u) left = 1u;
        const Ptr<Object_08BA68F0_result> old_block = slot->previous;
        if (old_block != 0u) {
            if (!count_down(game, old_block + 4u)) {
                left = 1u;
            } else {
                call_virtual(game, old_block, 8u, {old_block});
                left = 1u;
                if (count_down(game, old_block + 8u)) left = call_virtual(game, old_block, 0xCu, {old_block}).v0;
            }
        }
        slot->previous = block;
    }
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const Ptr<Object_08BA68F0_table> table = block->table;
    frame.close();
    low_word_before(game, table);
    return call_address(game, table->fC, {block}).v0;
}

GT_FUNCTION(0x08BA6B60u, func_08BA6B60, Word, (Game &game, Ptr<Object_08BA60BC> self)) {
    self->method_table = methods_08CC1730;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BA6B70u, Class_08CC1748_destroy_and_free, Void, (Game &game, Ptr<Object_08BA60BC> self)) {
    self->method_table = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA6C1Cu, func_08BA6C1C, Word, (Game &game, Ptr<Object_08BA61DC> self)) {
    self->method_table = methods_08CC1730;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BA6C2Cu, Class_08CC1710_destroy_and_free, Void, (Game &game, Ptr<Object_08BA61DC> self)) {
    self->method_table = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA7164u, func_08BA7164, Word, (Game &game)) {
    return initialize_static_pair_2(game);
}

GT_FUNCTION(0x08BA73E4u, func_08BA73E4, Word, (Game &game, Ptr<Object_08BA62CC> self)) {
    self->method_table = pointer_cast<Object_08885B90_again>(methods_08CBF488);
    return methods_08CBF488;
}

GT_FUNCTION(0x08BA73F4u, func_08BA73F4, Void, (Game &game, Ptr<Object_08BA62CC> self)) {
    self->method_table = pointer_cast<Object_08885B90_again>(methods_08CBF488);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA7650u, func_08BA7650, Word, (Game &game, Ptr<Object_08BA62A8> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BA7660u, func_08BA7660, Void, (Game &game, Ptr<Object_08BA62A8> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA7670u, func_08BA7670, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA7678u, func_08BA7678, Void, (Game &game, Ptr<Object_08886E88> self)) {
    self->method_table = methods_08CBF428;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA7688u, func_08BA7688, Word, (Game &game, Ptr<Object_08886E88> self)) {
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x08BA7698u, func_08BA7698, Void, (Game &)) {
}

GT_FUNCTION(0x08BA76A0u, func_08BA76A0, Void, (Game &)) {
}

GT_FUNCTION(0x08BA76A8u, func_08BA76A8, Void, (Game &)) {
}

GT_FUNCTION(0x08BA76B0u, func_08BA76B0, Void, (Game &)) {
}

// 0x08BA7990 (a0 = this): the vtable 0x08CC1918 is stored, the records of 0xC below this + 0x4C are walked from the end
// with 0x08BA76B8(record, record + 4, &flag) and each held object released with 0x08B35254; then the vtable 0x08CC18E0,
// the counts at node + 4 and node + 8 of word(this + 0x1C) (each virtual +8 / +0xC run when one drops to zero),
// 0x08B8E5D8(word + 8, word + 0xC, sp), 0x08B35254(word(this + 8)), the vtable 0x08CBF518 and 0x08B64654(this).
GT_FUNCTION(0x08BA7990u, Class_08CC1918_destroy_and_free, Void, (Game &game, Ptr<Object_0888712C> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08BA7D2C> begin = address_of(self->slot_element_lists[0u]);
    self->method_table = methods_08CC1918;
    if (begin != 0u) {
        u32 node = self + 0x40u;
        if (self + 0x4Cu != begin) {
            for (;;) {
                release_shared_handle_range(game, Ptr<Object_08BA7990_node>(node)->f0, Ptr<Object_08BA7990_node>(node)->f4, frame.at(1u));
                const u32 held = Ptr<Object_08BA7990_node>(node)->f0;
                if (held != 0u) gt_libc_free(game, held);
                if (node == begin) break;
                node -= 0xCu;
            }
        }
    }
    const Ptr<Object_08BA7990_element> element = self->element;
    self->method_table = methods_08CC18E0;
    if (element != 0u) {
        const u32 count = element->count;
        element->count = count - 1u;
        if (count == 1u) {
            call_pointer(game, element->f0->f8, {element});
            const u32 other = element->f8;
            element->f8 = other - 1u;
            if (other == 1u) call_pointer(game, element->f0->fC, {element});
        }
    }
    release_object_block_range_2(game, self->block_begin, self->block_end, frame.at(0u));
    const u32 member = self->block_begin;
    if (member != 0u) gt_libc_free(game, member);
    self->method_table = methods_08CBF518;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA7AC8u, destroy_ref_counted_element_range, Void, (Game &game, Ptr<Object_08BA7AC8> at, Ptr<Object_08BA7AC8_1> last, u32)) {
    if (last == at) return;
    GT_FRAME(0x10u);
    do {
        release_object_and_block(game, pointer_cast<Object_088875CC>(at));
        ++at;
    } while (last != at);
}

} // namespace gt::game
