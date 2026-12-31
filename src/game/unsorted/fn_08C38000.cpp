// Functions from 08C38000 on, in address order.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08C3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C387A8u, func_08C387A8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C387B8u, Class_08CD5AD0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C388FCu, func_08C388FC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB3FE0, Ptr<Object_08C388FC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90310;
    const u32 static_lo = method_08C9030C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C387F4(game, owner, text_08CB3FE0, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C38944u, func_08C38944, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C38954u, Class_08CD5A88_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C38A98u, func_08C38A98, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB3FD4, Ptr<Object_08C38A98_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C90318;
    const u32 static_lo = method_08C90314[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C38990(game, owner, text_08CB3FD4, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C38AE0u, func_08C38AE0, Word, (Game &game, Ptr<Object_08C37DC4> self)) {
    self->method_table = methods_08CD4580;
    return func_08A8036C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C38AF0u, Class_08CD5A40_destroy, Void, (Game &game, Ptr<Object_08C37DC4> self)) {
    self->method_table = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C38C34u, set_two_pair_property, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, Ptr<Object_08C38C34_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C38B2C_2, local_0, 0u);
    GT_LOCAL(Object_08C38B2C_3, local_8, 8u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90320;
    const u32 static_lo = method_08C9031C[0u];
    local_8.f4 = arg_hi;
    local_8.f0 = arg_lo;
    local_0.f0 = static_lo;
    local_0.f4 = static_hi;
    set_two_pair_object(game, self, name, &local_0, &local_8);
}

GT_FUNCTION(0x08C38C7Cu, func_08C38C7C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C38C8Cu, Class_08CD59F8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C38DD0u, func_08C38DD0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB3FBC, Ptr<Object_08C38DD0_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90328;
    const u32 static_lo = method_08C90324[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C38CC8(game, owner, text_08CB3FBC, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C38E18u, func_08C38E18, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C38E28u, Class_08CD59B0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C38F6Cu, func_08C38F6C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB3FB0, Ptr<Object_08C38F6C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C90330;
    const u32 static_lo = method_08C9032C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C38E64(game, owner, text_08CB3FB0, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C38FB4u, func_08C38FB4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C38FC4u, Class_08CD5968_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C39108u, add_paired_method_from_pairs, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB3FA4, Ptr<Object_08C39108_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C90338;
    const u32 static_lo = method_08C90334[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    add_paired_method_object(game, owner, text_08CB3FA4, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C39150u, func_08C39150, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C39160u, Class_08CD5920_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C392A4u, func_08C392A4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB3F98, Ptr<Object_08C392A4_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90340;
    const u32 static_lo = method_08C9033C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C3919C(game, owner, text_08CB3F98, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C392ECu, func_08C392EC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C392FCu, Class_08CD58D8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C39440u, func_08C39440, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB3F8C, Ptr<Object_08C39440_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C90348;
    const u32 static_lo = method_08C90344[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C39338(game, owner, text_08CB3F8C, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C39488u, func_08C39488, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C39498u, Class_08CD5890_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C395DCu, func_08C395DC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C395DC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90350;
    const u32 static_lo = method_08C9034C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C394D4(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C39624u, func_08C39624, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C39634u, Class_08CD5848_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C39778u, func_08C39778, Void, (Game &game, Ptr<Object_08808D54> self, u32 text_08CB3F74, Ptr<Object_08C39778_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90358;
    const u32 static_lo = method_08C90354[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    build_record_object_2(game, self, text_08CB3F74, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C397C0u, func_08C397C0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C397D0u, Class_08CD5800_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C39914u, func_08C39914, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C39914_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90360;
    const u32 static_lo = method_08C9035C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C3980C(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3995Cu, func_08C3995C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3996Cu, Class_08CD57B8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C39AB0u, func_08C39AB0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C39AB0_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90368;
    const u32 static_lo = method_08C90364[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C399A8(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

// Reads a 4-byte word through the object's vtable slot 0x108 and assembles it (helper read_four_bytes).
GT_FUNCTION(0x08C39BB4u, read_int32, Word, (Game &game, Ptr<Object_08AB5F54> self)) {
    GT_FRAME(0x20u);
    const u32 buffer = frame.at(0u);
    const u32 read_count = call_pointer(game, self->method_table->f108, {self, buffer, 4u}).v0;
    u32 value = 0u;
    if (read_count == 4u) {
        const bool reversed = self->is_reversed != 0u;
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 shift = (reversed ? 3u - index : index) * 8u;
            value |= static_cast<u32>(u8_at(game, buffer + index)) << shift;
        }
    }
    return value;
}

// Same as read_int32 (helper read_four_bytes).
GT_FUNCTION(0x08C39D94u, read_unsigned_int_with_byte_order, Word, (Game &game, Ptr<Object_08AB5F9C> self)) {
    GT_FRAME(0x20u);
    const u32 buffer = frame.at(0u);
    const u32 read_count = call_pointer(game, self->method_table->f108, {self, buffer, 4u}).v0;
    u32 value = 0u;
    if (read_count == 4u) {
        const bool reversed = self->is_reversed != 0u;
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 shift = (reversed ? 3u - index : index) * 8u;
            value |= static_cast<u32>(u8_at(game, buffer + index)) << shift;
        }
    }
    return value;
}

GT_FUNCTION(0x08C39EB8u, func_08C39EB8, Word, (Game &)) {
    return data_08C903CC;
}

GT_FUNCTION(0x08C39EC4u, func_08C39EC4, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39ECCu, func_08C39ECC, Word, (Game &)) {
    return data_08C903CC;
}

GT_FUNCTION(0x08C39ED8u, func_08C39ED8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39EE0u, func_08C39EE0, Word, (Game &)) {
    return data_08C903CC;
}

GT_FUNCTION(0x08C39EECu, func_08C39EEC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39EF4u, func_08C39EF4, Word, (Game &)) {
    return data_08C903CC;
}

GT_FUNCTION(0x08C39F00u, func_08C39F00, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F08u, func_08C39F08, Word, (Game &)) {
    return data_08C903CC;
}

GT_FUNCTION(0x08C39F14u, func_08C39F14, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F1Cu, func_08C39F1C, Word, (Game &)) {
    return data_08C903CC;
}

GT_FUNCTION(0x08C39F28u, func_08C39F28, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F30u, func_08C39F30, Word, (Game &)) {
    return data_08C903CC;
}

GT_FUNCTION(0x08C39F3Cu, func_08C39F3C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F44u, func_08C39F44, Word, (Game &)) {
    return data_08C903CC;
}

GT_FUNCTION(0x08C39F50u, func_08C39F50, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F58u, func_08C39F58, Word, (Game &)) {
    return data_08C903CC;
}

GT_FUNCTION(0x08C39F64u, func_08C39F64, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F6Cu, func_08C39F6C, Word, (Game &)) {
    return data_08C903CC;
}

GT_FUNCTION(0x08C39F78u, func_08C39F78, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F80u, func_08C39F80, Word, (Game &)) {
    return data_08C903CC;
}

GT_FUNCTION(0x08C39F8Cu, func_08C39F8C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C3A060u, func_08C3A060, DoubleWord, (Game &game, Ptr<Object_08C3A060> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

// 0x08C3A1A4 (a0 = object, a1 = the output, object = a pointer to a base, a3 unused): two indexed lookups through the
// size/pointer pairs at a0+0x14/+0x18 and a0+0x1C/+0x20 (an odd size selects the word at [at + pointer]), then
// assign_double_value_2 builds a temporary at sp; the temporary is assigned to a1 when a1 is not sp and released with
// gt_core_holder_destroy. v0 = that last answer.
GT_FUNCTION(0x08C3A1A4u, Class_08CD5DA0_get_chained_double_value, Word, (Game &game, Ptr<Object_08C3A1A4> self, u32 out, Ptr<Object_08C3A1A4_2> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 base = object->base;
    const u32 size1 = self->f18;
    const u32 value1 = self->f14;
    const Ptr<Object_08C3A1A4_at1> at1 = base + static_cast<u32>(static_cast<s32>(size1) >> 1);
    high_word_before(game, size1 & 1u);
    const u32 target1 = (size1 & 1u) != 0u ? word(game, at1->method_table + value1) : value1;
    const u32 first = call_pointer(game, target1, {at1, value1}).v0;
    const u32 size2 = self->size2;
    const u32 inner2 = self->inner2;
    const Ptr<Object_08C3A1A4_at2> at2 = first + static_cast<u32>(static_cast<s32>(size2) >> 1);
    high_word_before(game, (size2 & 1u) != 0u ? inner2 : static_cast<u32>(static_cast<s32>(size2) >> 1));
    const u32 target2 = (size2 & 1u) != 0u ? word(game, at2->method_table + inner2) : inner2;
    const GuestResult second = call_pointer(game, target2, {at2, first});
    assign_double_value_2(game, address_of(local_0), first, second.v0, second.v1);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C3A8DCu, func_08C3A8DC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3A8ECu, Class_08CD5DE8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3AA30u, func_08C3AA30, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C3AA30_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C903FC;
    const u32 static_lo = method_08C903F8[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C3A928(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3AA78u, func_08C3AA78, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3AA88u, Class_08CD5DA0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3ABCCu, func_08C3ABCC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C3ABCC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C90404;
    const u32 static_lo = method_08C90400[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C3AAC4(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3AC14u, func_08C3AC14, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3AC24u, Class_08CD5D58_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3AD68u, func_08C3AD68, Void, (Game &game, Ptr<Object_08808D54> self, u32 text_08CB412C, Ptr<Object_08C3AD68_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C9040C;
    const u32 static_lo = method_08C90408[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    build_record_object_3(game, self, text_08CB412C, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3ADB0u, func_08C3ADB0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3ADC0u, Class_08CD5D10_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3AF04u, func_08C3AF04, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C3AF04_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90414;
    const u32 static_lo = method_08C90410[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C3ADFC(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3AF4Cu, func_08C3AF4C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3AF5Cu, Class_08CD5CC8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3B0A0u, func_08C3B0A0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C3B0A0_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C9041C;
    const u32 static_lo = method_08C90418[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C3AF98(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3B0E8u, func_08C3B0E8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B0F8u, Class_08CD5C80_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3B23Cu, func_08C3B23C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB4108, Ptr<Object_08C3B23C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90424;
    const u32 static_lo = method_08C90420[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    make_paired_object_4(game, owner, text_08CB4108, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3B284u, func_08C3B284, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B294u, Class_08CD5C38_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3B3D8u, func_08C3B3D8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C3B3D8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C9042C;
    const u32 static_lo = method_08C90428[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C3B2D0(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3B420u, func_08C3B420, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B430u, Class_08CD5BF0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3B574u, func_08C3B574, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C3B574_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90434;
    const u32 static_lo = method_08C90430[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C3B46C(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3B5BCu, func_08C3B5BC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B5CCu, Class_08CD5BA8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3B710u, func_08C3B710, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C3B710_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C9043C;
    const u32 static_lo = method_08C90438[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C3B608(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3B758u, func_08C3B758, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B768u, Class_08CD5B60_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3B8ACu, func_08C3B8AC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C3B8AC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C90444;
    const u32 static_lo = method_08C90440[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C3B7A4(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3B8F4u, func_08C3B8F4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B904u, Class_08CD5B18_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C3BA48u, func_08C3BA48, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C3BA48_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C9044C;
    const u32 static_lo = method_08C90448[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C3B940(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C3BA90u, func_08C3BA90, Word, (Game &)) {
    return data_08C904B0;
}

GT_FUNCTION(0x08C3BA9Cu, func_08C3BA9C, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C3BAA4u, func_08C3BAA4, Word, (Game &)) {
    return data_08C904B0;
}

GT_FUNCTION(0x08C3BAB0u, func_08C3BAB0, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C3BAB8u, func_08C3BAB8, Word, (Game &)) {
    return data_08C904B0;
}

GT_FUNCTION(0x08C3BAC4u, func_08C3BAC4, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C3BD78u, Class_08CD5E30_destroy, Word, (Game &game, Ptr<Object_08AB7190> self)) {
    self->method_table = methods_08CD5E30;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->fC));
    }
    return func_08A5BB5C(game, address_of(self->method_table));
}

} // namespace gt::game
