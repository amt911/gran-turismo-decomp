// Functions from 08C14000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C1433Cu, func_08C1433C, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C1433C_2> second, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 second_hi = second->f4;
    const u32 second_lo = second->f0;
    const u32 static_hi = g_08C8DF60;
    const u32 static_lo = method_08C8DF5C[0u];
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return func_08C14234(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C14490u, func_08C14490, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C14490_2> second, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 second_hi = second->f4;
    const u32 second_lo = second->f0;
    const u32 static_hi = g_08C8DF68;
    const u32 static_lo = method_08C8DF64[0u];
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C14388(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C145E4u, func_08C145E4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C145E4_2> second, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 second_hi = second->f4;
    const u32 second_lo = second->f0;
    const u32 static_hi = g_08C8DF70;
    const u32 static_lo = method_08C8DF6C[0u];
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C144DC(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C14630u, func_08C14630, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C14640u, Class_08CD01E8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C1467Cu, func_08C1467C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C1468Cu, Class_08CD01A0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C146C8u, func_08C146C8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C146D8u, Class_08CD0230_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C14714u, func_08C14714, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = g_node_list_head_6;
        g_node_list_head_6 = node;
    }
    return g_node_list_head_6;
}

// mBox_call_member for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C14730u, func_08C14730, Word, (Game &game, u32 subobject, Ptr<Object_08A0D090_1> pointer, u32 argument_value)) {
    return mBox_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C14754u, mBox_destroy_from_part, Word, (Game &game, u32 self)) {
    return mBox_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C1475Cu, mBox_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mBox_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C147E4u, func_08C147E4, Word, (Game &game, u32 self)) {
    return mBox_property_map(game, self + 0xFFFFFFC8u);
}

// Low bit of the halfword at self+0x62.
GT_FUNCTION(0x08C147ECu, mActor_get_initial_playing, Word, (Game &game, Ptr<Object_08C147EC> self)) {
    const u32 flags = self->flags;
    return flags & 0x1u;
}

// Sets flag bit 16 of the word at +0x60 from enabled.
GT_FUNCTION(0x08C147F8u, mActor_set_initial_playing, Word, (Game &game, Ptr<mActor> self, u32 enabled)) {
    const u32 flags = (self->flags & ~(1u << 16u)) | ((enabled & 1u) << 16u);
    self->flags = flags;
    return flags;
}

// Bit field of the word at self+0x60.
GT_FUNCTION(0x08C1480Cu, mActor_get_initial_pause, Word, (Game &game, Ptr<mActor> self)) {
    const u32 flags = self->flags;
    return (flags >> 17u) & 0x1u;
}

// mWidget_set_can_focus with other constants:
GT_FUNCTION(0x08C14818u, mActor_set_initial_pause, Word, (Game &game, Ptr<mActor> self, u32 enabled)) {
    const u32 flags = (self->flags & ~(1u << 17u)) | ((enabled & 1u) << 17u);
    self->flags = flags;
    return flags;
}

GT_FUNCTION(0x08C1482Cu, func_08C1482C, Word, (Game &game, Ptr<Object_08C1482C> node)) {
    if (node != 0u) {
        node->next = g_node_list_head_7;
        g_node_list_head_7 = node;
    }
    return g_node_list_head_7;
}

GT_FUNCTION(0x08C14848u, func_08C14848, Word, (Game &game, u32 self, Ptr<Object_08A0F080_1> pointer, u32 argument_value)) {
    return mActor_call_member(game, self + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C14850u, format_actor_constant, Word, (Game &game, Ptr<Object_08C1482C> self, u32 value, Ptr<Object_08C14850_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return func_08C1482C(game, self);
}

GT_FUNCTION(0x08C1486Cu, func_08C1486C, Word, (Game &)) {
    return data_08C8E084;
}

GT_FUNCTION(0x08C14878u, func_08C14878, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C14880u, func_08C14880, Word, (Game &)) {
    return data_08C8E084;
}

GT_FUNCTION(0x08C1488Cu, func_08C1488C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C14894u, func_08C14894, Word, (Game &)) {
    return data_08C8E084;
}

GT_FUNCTION(0x08C148A0u, func_08C148A0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C148A8u, func_08C148A8, Word, (Game &)) {
    return data_08C8E084;
}

GT_FUNCTION(0x08C148B4u, func_08C148B4, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C148BCu, func_08C148BC, Word, (Game &)) {
    return data_08C8E084;
}

GT_FUNCTION(0x08C148C8u, func_08C148C8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C14964u, func_08C14964, DoubleWord, (Game &game, Ptr<Object_08C14964> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C149ACu, get_mactor_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_mactor_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_mactor_property_map_is_ready)) != 0u) {
            g_08D770D4 = &g_08D770C8;
            g_08D770D8 = 0u;
            g_08D770C8 = 0u;
            g_mactor_map_root = 0u;
            g_08D770D0 = &g_08D770C8;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_mactor_property_map_is_ready));
            (void)libc_atexit(game, 0x08A10144u);
        }
    }
    return &g_mactor_property_map;
}

GT_FUNCTION(0x08C14A2Cu, func_08C14A2C, Word, (Game &game, u32 self)) {
    return mActor_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C14A34u, mActor_destroy_from_part, Word, (Game &game, u32 self)) {
    return mActor_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C14A3Cu, mActor_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mActor_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C14A44u, func_08C14A44, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C14A54u, Class_08CD02C0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C14A90u, func_08C14A90, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE9A0;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C14AA0u, Class_08CD0308_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE9A0;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C14ADCu, func_08C14ADC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C14AECu, Class_08CD0278_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C150A4u, register_native_void_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C150A4_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8E174;
    const u32 static_lo = method_08C8E170[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    make_native_void_method(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

// Calls a member-function pointer to get an object, then a second one on it with the byte.
GT_FUNCTION(0x08C151A8u, Class_08CD0398_call_chained_method_with_byte, Word, (Game &game, Ptr<Object_08C1486C> self, u32 object, u32 byte_word)) {
    const u32 byte = byte_word & 0xFFu;
    u32 method = 0u;
    Ptr<Object_08C151A8_receiver> receiver = 0u;
    Ptr<Object_08C151A8_slot> slot = 0u;  // left in v0 at the second call: the table entry of a virtual method, else 0
    {
        GT_FRAME(0x10u);
        const u32 flags = self->flags;
        const Ptr<Object_08C151A8_adjusted> adjusted = object + static_cast<u32>(static_cast<s32>(flags) >> 1);
        const u32 pointer = self->f14;
        u32 getter = pointer;
        if ((flags & 1u) != 0u) getter = word(game, adjusted->base + pointer);
        const u32 value = call_pointer(game, getter, {adjusted, object, pointer}).v0;
        const u32 second_flags = self->second_flags;
        receiver = value + static_cast<u32>(static_cast<s32>(second_flags) >> 1);
        if ((second_flags & 1u) != 0u) {
            const u32 offset = self->offset;
            slot = receiver->base + offset;
            method = slot->method;
        } else {
            method = self->offset;
        }
    }
    low_word_before(game, slot);
    return call_address(game, method, {receiver, byte}).v0;
}

GT_FUNCTION(0x08C15B1Cu, func_08C15B1C, Word, (Game &game, Ptr<Object_08C1486C> self)) {
    self->method_table = methods_08CBEA10;
    return func_08A982D4(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C15B2Cu, Class_08CD0398_destroy, Void, (Game &game, Ptr<Object_08C1486C> self)) {
    self->method_table = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C15C70u, register_actor_property_with_pair, Word, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 extra, Ptr<Object_08C15C70_3> pair)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C15B68_2, local_0, 0u);
    GT_LOCAL(Object_08C15B68_4, local_8, 8u);
    const u32 pair_second = pair->pair_second;
    const u32 pair_first = pair->pair_first;
    const u32 method_second = g_08C8E17C;
    const u32 method_first = method_08C8E178[0u];
    local_8.f4 = pair_second;
    local_8.f0 = pair_first;
    local_0.f0 = method_first;
    local_0.f4 = method_second;
    return register_24_byte_property(game, owner, source, &local_0, extra, &local_8);
}

GT_FUNCTION(0x08C15CBCu, func_08C15CBC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C15CCCu, Class_08CD0350_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C15D08u, func_08C15D08, Word, (Game &)) {
    return data_08C8E284;
}

GT_FUNCTION(0x08C15D14u, func_08C15D14, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C15D1Cu, func_08C15D1C, Word, (Game &)) {
    return data_08C8E288;
}

GT_FUNCTION(0x08C15D28u, func_08C15D28, Word, (Game &)) {
    return 1984u;
}

GT_FUNCTION(0x08C15D30u, Class_08CD04A0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD04A0;
    return func_08B24A0C(game, self);
}

GT_FUNCTION(0x08C15D40u, Class_08CD04A0_construct, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD9620_construct(game, pointer_cast<Object_08B248FC>(self));
    *self = methods_08CD04A0;
}

GT_FUNCTION(0x08C15D70u, Class_08CD04A0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD04A0;
    {
        GT_FRAME(0x10u);
        func_08B24A0C(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C15DA4u, mMenuGameObjectManager_empty_text, Word, (Game &)) {
    return data_empty_text_25;
}

GT_FUNCTION(0x08C15DB0u, mMenuGameObjectManager_object_size, Word, (Game &)) {
    return 432u;
}

GT_FUNCTION(0x08C15E14u, mMenuGameObjectManager_get_class, Word, (Game &game, Ptr<mMenuGameObjectManager> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mMenuGameObjectManager_the_class(game);
    return value;
}

// 0x08C15E30 (a0 = an object): writes the vtable 0x08CD04B0, clears +0x14, builds the members at +0xD8 and +0xAC
// (0x08B28BE0) and +0x18 (0x08A1A9A0), then tail-calls 0x08A2A4B0(object).
GT_FUNCTION(0x08C15E30u, mMenuGameObjectManager_destroy, Word, (Game &game, Ptr<mMenuGameObjectManager> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mMenuGameObjectManager;
        self->embedded_object_pointer = 0u;
        func_08B28BE0(game);
        func_08B28BE0(game);
        Class_08CD0698_destroy(game, address_of(self->embedded_object));
    }
    return func_08A2A4B0(game, pointer_cast<mGameObjectManager>(self));
}

GT_FUNCTION(0x08C15E7Cu, func_08C15E7C, Void, (Game &, u32 cursor, Ptr<Object_08A15800_1> last)) {
    while (cursor != last) cursor += 0x2Cu;
}

// 0x08C15E8C (a0 = this, a1 = a copy destination, a2 = a pointer into the vector): the 0x2C-byte records between a2 and
// word(this + 4) are copied to a1 (words at +0 and +4, eight floats at +8..+0x24, the word at +0x28), then
// 0x08C15E7C(the advanced copy pointer, word(this + 4), sp) runs and the vector's end word +4 drops by a2 - a1 with its
// low 2 bits cleared. v0 = a1.
GT_FUNCTION(0x08C15E8Cu, erase_44_byte_record_range, Void, (Game &game, Ptr<Object_08A15F08_1> self, Ptr<Object_08C15E8C_1> destination, Ptr<Object_08C15E8C_2> third)) {
    GT_FRAME(0x20u);
    const s32 words = static_cast<s32>(self->end - third) >> 2;
    const s32 count = static_cast<s32>(static_cast<u32>(words) * 0xBA2E8BA3u);  // mult / mflo, not a plain divide
    Ptr<Object_08C15E8C_1> call_argument = destination;  // a0 is set to s0 in the delay slot of the blez
    if (count > 0) {
        Ptr<Object_08C15E8C_1> target = destination;
        Ptr<Object_08C15E8C_2> origin = third;
        for (s32 index = 0; index < count; ++index) {
            const u32 first = origin->f0;
            const u32 second = origin->f4;
            target->f0 = first;
            target->f4 = second;
            if (target != origin) {
                // The first float block: four loads, then the stores in the original's order (0x14 first).
                const u32 at14 = origin->f14;
                const u32 at8 = origin->f8;
                const u32 atC = origin->fC;
                const u32 at10 = origin->f10;
                target->f14 = at14;
                target->f8 = at8;
                target->fC = atC;
                target->f10 = at10;
                // The second one, at +0x18..+0x24.
                const u32 at24 = origin->f24;
                const u32 at18 = origin->f18;
                const u32 at1C = origin->f1C;
                const u32 at20 = origin->f20;
                target->f24 = at24;
                target->f18 = at18;
                target->f1C = at1C;
                target->f20 = at20;
            }
            target->f28 = origin->f28;
            ++target;
            ++origin;
        }
        call_argument = target;  // a0 advanced by one record per iteration
    }
    func_08C15E7C(game, call_argument, self->end);
    const u32 distance = (third - destination) & ~3u;  // ins v0, zero, 0, 2
    self->end = self->end - distance;
}

GT_FUNCTION(0x08C16074u, func_08C16074, Void, (Game &, Ptr<Object_08C15F9C> cursor, Ptr<Object_08C15F9C> last)) {
    while (cursor != last) ++cursor;
}

} // namespace gt::game
