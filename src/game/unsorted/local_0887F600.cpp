// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool once_begin(Game &game, u32 object) {
    if (u8_at(game, object) != 0) return false;
    return static_cast<u32>(cxa_guard_acquire(game, object)) != 0u;
}

void init_node(Game &game, u32 node, u32 vtable, u32 payload) {
    put(game, node + 8u, vtable);
    put(game, node + 4u, payload);
    put(game, node, 0u);
}

u32 init_family(Game &game, u32 g, u32 tail, u32 x, u32 y, u32 y_vtable, u32 y_payload) {
    constexpr u32 kP = &g_static_type_info_is_ready;
    constexpr u32 kA = &g_static_type_info_record;
    if (once_begin(game, g)) {
        if (once_begin(game, kP)) {
            init_node(game, kA, data_static_type_info_table, data_shared_type_name);
            cxa_guard_release(game, kP);
        }
        put(game, tail, kA);
        cxa_guard_release(game, g);
    }
    if (once_begin(game, x)) {
        init_node(game, y, y_vtable, y_payload);
        cxa_guard_release(game, x);
    }
    return y;
}

// 0x08A8C828 / 0x08A8C72C (a0 = this, a1 = the argument): for each element of the vector at (*(this + slot) + 0xC) call
// 0x08A65A54(arg, element) and 0x08A8C5D0(this, *element, result); then build the pointed-to record's list and return the
// result of 0x08A5BC54.
void walk_list(Game &game, u32 self, u32 arg, u32 s5_off) {
    GT_FRAME(0x30u);
    const u32 vec = word(game, self + s5_off + 0x4u) + 0xCu;
    u32 i = 0;
    for (;;) {
        const u32 begin = word(game, vec);
        const u32 end = word(game, vec + 0x4u);
        const u32 elem = begin + i * 4u;
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        const bool more = i < count;
        ++i;
        if (!more) break;
        const u32 value = word(game, elem);
        const u32 result = func_08A65A54(game, arg);
        replace_table_entry_2(game, self, value, result);
    }
    const u32 p = word(game, self + s5_off + 0x4u);
    func_08B5C094(game, p);
    const u32 q = p + 0xCu;
    func_08C2AA40(game, word(game, p + 0xCu), word(game, q + 0x4u));
    const u32 begin2 = word(game, p + 0xCu);
    if (begin2 != 0u) free_memory(game, begin2);
    Symbol_release(game, p + 0x8u);
    free_memory(game, p);
}

} // namespace

// 0x0887F600 (a0 = this): the vtables at +0 and +0x70, a 0x54-byte object at +0x74 built by four calls, the one-time entry
// 0x08D75E00 (vtable 0x08CC1198 on the first init) at +0x78; then two calls on this and the object, and a tail call.
GT_FUNCTION(0x0887F600u, func_0887F600, Void, (Game &game, Ptr<Object_08875418_1> self, Ptr<u8> name, u32 index)) {
    GT_FRAME(0x20u);
    Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(self), name, index);
    self->method_table = pointer_cast<Object_08BA5388>(methods_08CC1130);
    self->secondary_method_table = methods_08CC116C;
    const Ptr<Object_0887E1B0> node = static_cast<u32>(operator_new(game, 0x54u));
    construct_node_with_overrides(game, node);
    Class_08CBF868_construct_2(game, node + 0x14u);
    func_088710DC(game, node + 0x28u);
    Class_08CC16C0_construct_2(game, node + 0x3Cu);
    self->member_holder.f0 = node;
    const Ptr<Object_08BA46C4> obj = pointer_cast<Object_08BA46C4>(&g_argument_child);
    if (once_begin(game, &g_argument_child_is_ready)) {
        obj->method_table = pointer_cast<Object_08BA46C4_0>(methods_08CC1198);
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_argument_child_is_ready));
    }
    self->member_holder.inner = pointer_cast<Object_0887F458_inner>(obj);
    attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), self->member_holder.f0 + 0x3Cu);
    attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), self->member_holder.f0);
    frame.close();
    attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), self->member_holder.f0 + 0x28u);
}

// 0x088FF120 (a0 = out): a 0x64-byte object (vtable at its +0 from the one-time entry 0x08D76988 / 0x08D76990) is cleared
// (memset 0x08B36018 on its +0x44, 0x20 bytes), stored at *out, and the object's flags are set; then a tail call 0x08B28DCC.
GT_FUNCTION(0x088FF120u, Class_08CC5370_construct_2, Word, (Game &game, Ptr<Object_088FF120> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088FF120_node> node = static_cast<u32>(operator_new(game, 0x64u));
    node->f30 = 0xFFFFFFFFu;
    for (u32 offset = 0; offset <= 0x2Cu; offset += 4u) put(game, node + offset, 0u);
    node->f34 = 0u;
    node->f38 = 0u;
    node->f3C = 0u;
    node->f40 = 0u;
    gt_libc_memset(game, address_of(node->f44), 0u, 0x20u);
    self->node = node;
    const Ptr<u32> obj = table_08D76990;
    if (once_begin(game, &g_08D76988)) {
        *obj = methods_08CC5370;
        cxa_guard_release(game, &g_08D76988);
    }
    self->obj = obj;
    self->f9 = 1u;
    self->f8 = 0u;
    self->fA = 0u;
    self->fB = 0u;
    self->fC = 0u;
    frame.close();
    return LightMutex_create(game, address_of(self->mutex));
}

// 0x0892BD4C (a0 = this): the object at this+0x260 (0x9C bytes, vtable 0x08CC6740) is set up; the one-time entry 0x08D76A20
// gets its vtable on the first init; the record's word 0x98 becomes -1 and v0 = -1.
GT_FUNCTION(0x0892BD4Cu, construct_input_object_returning_minus_one, Word, (Game &game, Ptr<Object_0892B974> self)) {
    GT_FRAME(0x20u);
    Class_08CD9560_construct_3(game, pointer_cast<Object_08B21A98>(self));
    self->method_table = methods_08CC6740;
    const Ptr<Object_0892BB9C_record> node = static_cast<u32>(operator_new(game, 0x9Cu));
    reset_input_and_fields(game, address_of(node->input));
    func_0892B758(game, address_of(node->f78));
    node->f90.f0 = 0u;
    node->f90.f4 = 0u;
    const Ptr<u32> obj = table_input_object_instance;
    self->member.f0 = node;
    if (once_begin(game, &g_input_object_is_ready)) {
        *obj = methods_08CC6768;
        cxa_guard_release(game, &g_input_object_is_ready);
    }
    const auto head = [&]() { return Ptr<Object_0892BB9C_record>(self->member.f0); };  // read again at each use, as the original
    const Ptr<Object_0892BB9C_record> first = head();
    self->member.held = obj;
    first->f0 = 0u;
    clear_input_record(game, address_of(head()->input));
    initialize_halfword_header(game, address_of(head()->f40));
    initialize_halfword_header(game, address_of(head()->f5C));
    head()->kind = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08A8C828u, walk_list_3, Void, (Game &game, Ptr<Object_08A8C5D0> self, u32 arg)) {
    walk_list(game, self, arg, 0x3Cu);
}

// 0x08B9363C: the family with its tail at 0x08D752C4 and the second node at 0x08D752B8.
GT_FUNCTION(0x08B9363Cu, initialize_static_node_family, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return init_family(game, &g_static_node_family_is_ready_b, &g_08D752C4, &g_static_node_family_is_ready_a, &g_08D752B8, data_static_type_info_table, &g_08D752C4);
}

// 0x08B95B58: the family with its tail at 0x08D7531C and the second node at 0x08D75310.
GT_FUNCTION(0x08B95B58u, func_08B95B58, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return init_family(game, &g_08D750C8, &g_08D7531C, &g_08D750C0, &g_08D75310, data_static_family_table, &g_08D7531C);
}

// 0x08B95D48: the family with its tail at 0x08D75344 and the second node at 0x08D75338.
GT_FUNCTION(0x08B95D48u, func_08B95D48, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return init_family(game, &g_08D75098, &g_static_chain_node, &g_08D75090, &g_static_chain_zero_node, data_static_chain_family, &g_static_chain_node);
}

// 0x08B96C44: the family with its tail at 0x08D7538C and the second node at 0x08D75380.
GT_FUNCTION(0x08B96C44u, func_08B96C44, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return init_family(game, data_08D75078, table_08D7538C, data_08D75070, data_08D75380, data_08CBF9F0, table_08D7538C);
}

// 0x08B980D0: the family with its tail at 0x08D753E0 and the second node at 0x08D753D4.
GT_FUNCTION(0x08B980D0u, func_08B980D0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return init_family(game, data_08D750B8, table_08D753E0, data_08D750B0, data_08D753D4, data_static_pair_descriptor, table_08D753E0);
}

// 0x08BA4064: the family with its tail at 0x08D75DE0 and the second node at 0x08D75DD4.
GT_FUNCTION(0x08BA4064u, init_family_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return init_family(game, data_08D750D8, table_family_chain, data_08D750D0, data_08D75DD4, data_08CC0FD8, table_family_chain);
}

// 0x08BA6A68: the family with its tail at 0x08D75E64 and the second node at 0x08D75E58.
GT_FUNCTION(0x08BA6A68u, initialize_static_family, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return init_family(game, data_08D750E8, table_08D75E64, data_08D750E0, data_08D75E58, data_08CC1850, table_08D75E64);
}

} // namespace gt::game
