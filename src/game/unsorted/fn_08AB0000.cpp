// Functions from 08AB0000 on, in address order.
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08AB0068u, func_08AB0068, Void, (Game &game, Ptr<u32> out, Ptr<Object_08AA2508_1> source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08AAFFB8(game, out, source);
}

GT_FUNCTION(0x08AB00A8u, func_08AB00A8, Word, (Game &game, Ptr<u32> self, Ptr<Object_08AA2508_1> arg)) {
    {
        GT_FRAME(0x10u);
        func_08A76AB4(game, self, &g_08CF6ED8);
    }
    return func_08AAFFB8(game, self, arg);
}

// 0x08AB01CC: allocate 0x18, construct with arg_word & 0xFFFF, sink 0x08A76AB4.
GT_FUNCTION(0x08AB01CCu, func_08AB01CC, Word, (Game &game, Ptr<u32> self, u32 arg_word)) {
    u32 arg = arg_word & 0xFFFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_08AAFBB8> block = func_08A5BC20(game, 0x18u, 4u);
    func_08AAFBF8(game, block, arg);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB028Cu, func_08AB028C, Word, (Game &game, Ptr<Object_08AAFBB8> self, u32, Ptr<Object_08AB028C_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB028C_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->f0->f48, {object}).v0;
    func_08AB022C(game, &local_0, value);
    func_08A76ABC(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

GT_FUNCTION(0x08AB0300u, func_08AB0300, Word, (Game &game, Ptr<Object_08AAFBB8> value, Ptr<Object_08AB0300_1> object)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        u32 key = object->f14;
        const Ptr<Object_08AAFBB8> self = value;
        func_08AB022C(game, slot, key);
        func_08A76ABC(game, self, slot);
        gt_core_holder_destroy(game, slot);
        return self;
    }
}

// 0x08AB0344: the same allocation shape, with 0x08AAFBF8 as the constructor.
GT_FUNCTION(0x08AB0344u, func_08AB0344, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AAFBB8> allocated = func_08A5BC20(game, 0x18u, 4u);
    func_08AAFBF8(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB0398u, func_08AB0398, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<Object_08AAFBB8> node = func_08A5BC20(game, 0x18u, 4u);
    func_08AAFBF8(game, node, 0u);
    put(game, slot, node);
    func_08A76AB4(game, out, slot);
}

GT_FUNCTION(0x08AB03ECu, func_08AB03EC, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    func_08AB0398(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08AB042Cu, func_08AB042C, Word, (Game &game, Ptr<Object_08AAFBB8> self)) {
    self->f0 = pointer_cast<Object_08AAFBB8_0>(methods_08CD3838);
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08AB043Cu, func_08AB043C, Word, (Game &game, Ptr<Object_08AAFBB8> self)) {
    self->f0 = pointer_cast<Object_08AAFBB8_0>(methods_08CD3838);
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08AB044Cu, func_08AB044C, Void, (Game &game, Ptr<Object_08AAFBB8> self)) {
    self->f0 = pointer_cast<Object_08AAFBB8_0>(methods_08CD3838);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08AB0588u, func_08AB0588, Word, (Game &game, Ptr<Object_08AB0588> self, u32 result_holder, u32, Ptr<Object_08AB0588_3> a3)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB0588_object> object = a3->f0;
    const u32 field = self->f14;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 count = call_pointer(game, object->f0->f48, {object}).v0;
    adhoc_new_integer_object(game, address_of(local_0), field * count);
    if (result_holder != address_of(local_0)) (void)gt_core_holder_reset(game, result_holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB0BC4u, func_08AB0BC4, Word, (Game &game, Ptr<Object_08AB0BC4> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), self->f14);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB0C0Cu, func_08AB0C0C, Word, (Game &game, Ptr<Object_08AB0C0C> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 2u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((2u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 1u) & mask;
    if (false) value = 2u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (2u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08AB0C64u, func_08AB0C64, Word, (Game &game, Ptr<Object_08AB0C64> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 2u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((2u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 0xFFFFFFFFu) & mask;
    if (false) value = 2u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (2u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08AB0FE4u, func_08AB0FE4, Word, (Game &game, Ptr<Object_08AB0FE4> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), ~u32(self->f14));
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB11D8u, func_08AB11D8, Word, (Game &game, Ptr<Object_08AAFBB8> result, Ptr<Object_08AB11D8_1> source)) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, stream, 4u);
    func_08AAB5DC(game, &stream);
    func_08AAB850(game, address_of(stream), source->f14);
    const Ptr<u32> text = func_08AAB540(game, &stream);
    func_08B88F44(game, pointer_cast<Object_08B88F44>(result), text);
    const u32 data = stream;
    const u32 header = data - 0xCu;
    if (header != &g_08D74FD0) {
        const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
    }
    return result;
}

GT_FUNCTION(0x08AB12F8u, func_08AB12F8, Word, (Game &game)) {
    return g_08CFF8D0;
}

GT_FUNCTION(0x08AB1304u, func_08AB1304, Word, (Game &game)) {
    return func_08AB12F8(game);
}

GT_FUNCTION(0x08AB130Cu, func_08AB130C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CFF8D0 = answer;
    return result;
}

GT_FUNCTION(0x08AB1330u, func_08AB1330, Word, (Game &game)) {
    g_08CFF8D0 = 0u;
    return ((data_08D078D0) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AB137Cu, func_08AB137C, Void, (Game &game, Ptr<Object_08AB133C> a0, u32 value_word)) {
    GT_FRAME(0x10u);
    {
        u32 value = value_word & 0xFFu;
        const Ptr<Object_08AB133C> self = a0;
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        if (1u == 2u) put16(game, self + 0x14u, static_cast<u16>(value));
        else self->f14 = static_cast<u8>(value);
        self->f0 = pointer_cast<Object_08AB133C_0>(methods_08CD3728);
    }
}

// ---- 0x08AB1444: as 0x08AAFCC0 with the byte at +0x14 (lbu / sb). ----
GT_FUNCTION(0x08AB1444u, func_08AB1444, Word, (Game &game, Ptr<Object_08AB1444> self, Ptr<Object_08AB1444_1> other)) {
    GT_FRAME(0x10u);
    if (self != other) {
        func_08A781D4(game, pointer_cast<Object_08A5B8B0>(self), pointer_cast<Object_08A5D888_1>(other));
        self->f14 = other->f14;
    }
    return self;
}

GT_FUNCTION(0x08AB1488u, func_08AB1488, Void, (Game &game, Ptr<Object_08AB1488> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08AB1490u, func_08AB1490, Void, (Game &)) {
}

GT_FUNCTION(0x08AB1498u, func_08AB1498, Word, (Game &game, Ptr<Object_08AB1498> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14A0u, func_08AB14A0, Word, (Game &game, Ptr<Object_08AB133C> self)) {
    return self->f14 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AB14B4u, func_08AB14B4, Word, (Game &game, Ptr<Object_08AB133C> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14BCu, func_08AB14BC, Word, (Game &game, Ptr<Object_08AB133C> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14C4u, func_08AB14C4, DoubleWord, (Game &game, Ptr<Object_08AB133C> self)) {
    return pair(self->f14, 0x0u);
}

GT_FUNCTION(0x08AB14D0u, func_08AB14D0, Word, (Game &game, Ptr<Object_08AB133C> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14D8u, func_08AB14D8, Word, (Game &game, Ptr<Object_08AB133C> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14E0u, func_08AB14E0, Word, (Game &game, Ptr<Object_08AB133C> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14E8u, func_08AB14E8, DoubleWord, (Game &game, Ptr<Object_08AB133C> self)) {
    return pair(self->f14, 0x0u);
}

// func_08A97524 with other constants:
GT_FUNCTION(0x08AB14F4u, func_08AB14F4, Float, (Game &game, Ptr<Object_08AB133C> self)) {
    const s32 value = self->f14;
    return static_cast<float>(value);
}

GT_FUNCTION(0x08AB1548u, func_08AB1548, Word, (Game &game, Ptr<Object_08AB133C> self, u32 index)) {
    u32 kept_v1 = 0u;
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->f0->fD8, {self, index}).v0;
    }
    kept_v1 = index < count ? self + 20u + index : 0u;
    return kept_v1;
}

GT_FUNCTION(0x08AB1654u, func_08AB1654, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CFF8BC, text_08CB3AF8, 0x18u, 0x08AB130Cu, 0x08AB2978u, 0x08AB1330u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AB16B0u, func_08AB16B0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08AB16B8u, func_08AB16B8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08AB16C0u, func_08AB16C0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08AB16C8u, func_08AB16C8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08AB16D0u, func_08AB16D0, Word, (Game &game, u32 out, Ptr<Object_08AB16D0_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08AB1304(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08AB17ECu, func_08AB17EC, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08AB173C(game, out, source);
}

// 0x08AB182C (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08AB173C(a0, a1).
GT_FUNCTION(0x08AB182Cu, func_08AB182C, Word, (Game &game, Ptr<u32> object, u32 second)) {
    {
        GT_FRAME(0x10u);
        func_08A76AB4(game, object, &g_08CF6ED8);
    }
    return func_08AB173C(game, object, second);
}

// 0x08AB1950: allocate 0x18, construct with arg_word & 0xFF, sink 0x08A76AB4.
GT_FUNCTION(0x08AB1950u, func_08AB1950, Word, (Game &game, Ptr<u32> self, u32 arg_word)) {
    u32 arg = arg_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_08AB133C> block = func_08A5BC20(game, 0x18u, 4u);
    func_08AB137C(game, block, arg);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB1A10u, func_08AB1A10, Word, (Game &game, Ptr<Object_08AB133C> self, u32, Ptr<Object_08AB1A10_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB1A10_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->f0->f44, {object}).v0;
    func_08AB19B0(game, &local_0, value);
    func_08A76ABC(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

GT_FUNCTION(0x08AB1A84u, func_08AB1A84, Word, (Game &game, Ptr<Object_08AB133C> value, Ptr<Object_08AB1A84_1> object)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        u32 key = object->f14;
        const Ptr<Object_08AB133C> self = value;
        func_08AB19B0(game, slot, key);
        func_08A76ABC(game, self, slot);
        gt_core_holder_destroy(game, slot);
        return self;
    }
}

// 0x08AB1AC8: the same allocation shape, with 0x08AB137C as the constructor.
GT_FUNCTION(0x08AB1AC8u, func_08AB1AC8, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AB133C> allocated = func_08A5BC20(game, 0x18u, 4u);
    func_08AB137C(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB1B1Cu, func_08AB1B1C, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<Object_08AB133C> node = func_08A5BC20(game, 0x18u, 4u);
    func_08AB137C(game, node, 0u);
    put(game, slot, node);
    func_08A76AB4(game, out, slot);
}

GT_FUNCTION(0x08AB1B70u, func_08AB1B70, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    func_08AB1B1C(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08AB1BB0u, func_08AB1BB0, Word, (Game &game, Ptr<Object_08AB133C> self)) {
    self->f0 = pointer_cast<Object_08AB133C_0>(methods_08CD3728);
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08AB1BC0u, func_08AB1BC0, Word, (Game &game, Ptr<Object_08AB133C> self)) {
    self->f0 = pointer_cast<Object_08AB133C_0>(methods_08CD3728);
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08AB1BD0u, func_08AB1BD0, Void, (Game &game, Ptr<Object_08AB133C> self)) {
    self->f0 = pointer_cast<Object_08AB133C_0>(methods_08CD3728);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08AB22E0u, func_08AB22E0, Word, (Game &game, Ptr<Object_08AB22E0> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_bool_object(game, address_of(slot), self->f14 < 1u ? 1u : 0u);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB2328u, func_08AB2328, Word, (Game &game, Ptr<Object_08AB2328> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), 0u - self->f14);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB2370u, func_08AB2370, Word, (Game &game, Ptr<Object_08AB2370> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), self->f14);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB23B8u, func_08AB23B8, Word, (Game &game, Ptr<Object_08AB23B8> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 1u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((1u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 1u) & mask;
    if (false) value = 1u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (1u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08AB2410u, func_08AB2410, Word, (Game &game, Ptr<Object_08AB2410> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 1u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((1u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 0xFFFFFFFFu) & mask;
    if (false) value = 1u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (1u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08AB2790u, func_08AB2790, Word, (Game &game, Ptr<Object_08AB2790> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), ~u32(self->f14));
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB2984u, func_08AB2984, Word, (Game &game, Ptr<Object_08AB133C> result, Ptr<Object_08AB2984_1> source)) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, stream, 4u);
    func_08AAB5DC(game, &stream);
    func_08AAB7B0(game, address_of(stream), source->f14);
    const Ptr<u32> text = func_08AAB540(game, &stream);
    func_08B88F44(game, pointer_cast<Object_08B88F44>(result), text);
    const u32 data = stream;
    const u32 header = data - 0xCu;
    if (header != &g_08D74FD0) {
        const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
    }
    return result;
}

GT_FUNCTION(0x08AB2AA4u, func_08AB2AA4, Word, (Game &game)) {
    return g_08CFF8EC;
}

GT_FUNCTION(0x08AB2AB0u, func_08AB2AB0, Word, (Game &game)) {
    return func_08AB2AA4(game);
}

GT_FUNCTION(0x08AB2AB8u, func_08AB2AB8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CFF8EC = answer;
    return result;
}

GT_FUNCTION(0x08AB2ADCu, func_08AB2ADC, Word, (Game &game)) {
    g_08CFF8EC = 0u;
    return ((data_08D078EC) & 0xFFFF0000u);
}

// 0x08AB2AE8: base constructor, vtable 0x08CD5010 at +0, zero at +0x24; v0 = the vtable.
GT_FUNCTION(0x08AB2AE8u, func_08AB2AE8, Word, (Game &game, Ptr<Object_08AB2AE8> self, u32 source)) {
    GT_FRAME(0x10u);
    func_08A717EC(game, pointer_cast<Object_08A7161C>(self), source);
    self->f0 = methods_08CD5010;
    self->f24 = 0u;
    return methods_08CD5010;
}

GT_FUNCTION(0x08AB2B1Cu, func_08AB2B1C, Void, (Game &game, Ptr<Object_08AB2AE8> self, u32 source)) {
    GT_FRAME(0x10u);
    {
        func_08A717EC(game, pointer_cast<Object_08A7161C>(self), source);
        self->f0 = methods_08CD5010;
    }
    self->f24 = 0u;
}

// Counts down on message 10, then jumps to the common handler.
GT_FUNCTION(0x08AB2BECu, func_08AB2BEC, Word, (Game &game, Ptr<Object_08A70D40> self, u32 value_word)) {
    if (value_word == 10u) {
        const u32 count = self->f24 - 1u;
        self->f24 = count;
    }
    return func_08A70D40(game, self, value_word);
}

GT_FUNCTION(0x08AB2C0Cu, func_08AB2C0C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CFF8D8, text_08CB3B68, 0x28u, 0x08AB2AB8u, 0x08AB315Cu, 0x08AB2ADCu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AB2C68u, func_08AB2C68, Word, (Game &game, u32 out, Ptr<Object_08AB2C68_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08AB2AB0(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08AB2CD4u, func_08AB2CD4, Word, (Game &game, u32 out, Ptr<Object_08AB2CD4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08AB2AB0(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    func_08A76AA0(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08AB2E00u, func_08AB2E00, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70ED8(game, target, source);
}

GT_FUNCTION(0x08AB2E08u, func_08AB2E08, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70ED8(game, target, source);
}

GT_FUNCTION(0x08AB2E10u, func_08AB2E10, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70EC8(game, target, source);
}

GT_FUNCTION(0x08AB2E18u, func_08AB2E18, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70EC8(game, target, source);
}

// 0x08AB2EB0: allocate 0x28, construct with a1, sink 0x08A70EC8.
GT_FUNCTION(0x08AB2EB0u, func_08AB2EB0, Word, (Game &game, u32 self, u32 arg)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AB2AE8> block = func_08A5BC20(game, 0x28u, 4u);
    func_08AB2B1C(game, block, arg);
    put(game, frame.at(0u), block);
    return func_08A70EC8(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB2F70u, func_08AB2F70, Word, (Game &game, u32 object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, second, 4u);
    func_08A71E18(game, &local_0, &g_08CF6ED8);
    func_08AB2F10(game, address_of(second), address_of(local_0));
    if (object != address_of(second)) gt_core_holder_reset(game, object, second);
    gt_core_holder_destroy(game, &second);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB2FD8u, func_08AB2FD8, Word, (Game &game, Ptr<Object_08AB2AE8> self)) {
    self->f0 = methods_08CD5010;
    return func_08A7171C(game, pointer_cast<Object_08A7161C>(self));
}

GT_FUNCTION(0x08AB2FE8u, func_08AB2FE8, Word, (Game &game, Ptr<Object_08AB2AE8> self)) {
    self->f0 = methods_08CD5010;
    return func_08A7171C(game, pointer_cast<Object_08A7161C>(self));
}

GT_FUNCTION(0x08AB2FF8u, func_08AB2FF8, Void, (Game &game, Ptr<Object_08AB2AE8> self)) {
    self->f0 = methods_08CD5010;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7171Cu, {self});
    }
    func_08A5BC54(game, self);
}

// Runs func_08A9E820 on the object, sets its vtable to 0x08CD5768, stores the three arguments at +0x20..+0x28 and 0 at +0x2C; returns the vtable word.
GT_FUNCTION(0x08AB34FCu, func_08AB34FC, Word, (Game &game, Ptr<Object_08AB34FC> self, u32 first, u32 second, Ptr<u32> third)) {
    GT_FRAME(0x20u);
    func_08A9E820(game, pointer_cast<Object_08A9E820>(self));
    self->f0 = methods_08CD5768;
    self->f20 = first;
    self->f24 = second;
    self->f28 = third;
    self->f2C = 0u;
    return methods_08CD5768;
}

GT_FUNCTION(0x08AB35C4u, func_08AB35C4, Word, (Game &game, Ptr<Object_08AB34FC> self)) {
    self->f0 = methods_08CD5768;
    return func_08A9E848(game, address_of(self->f0));
}

GT_FUNCTION(0x08AB35D4u, func_08AB35D4, Word, (Game &game, Ptr<Object_08AB34FC> self)) {
    self->f0 = methods_08CD5768;
    return func_08A9E848(game, address_of(self->f0));
}

GT_FUNCTION(0x08AB35E4u, func_08AB35E4, Void, (Game &game, Ptr<Object_08AB34FC> self)) {
    self->f0 = methods_08CD5768;
    {
        GT_FRAME(0x10u);
        func_08A9E848(game, address_of(self->f0));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AB3618u, func_08AB3618, Word, (Game &)) {
    return 1u;
}

// func_08AB3620(this) -> the next item of the cursor (+0x2C into the +0x28 array, +0x24 items): its virtual
// +0x3C, or 0 past the end or at a null; the cursor advances either way.
GT_FUNCTION(0x08AB3620u, func_08AB3620, Word, (Game &game, Ptr<Object_08AB34FC> self)) {
    u32 index = self->f2C;
    u32 result = 0u;
    const Ptr<Object_08AB3620_item> item = self->f28[index];
    if (item != 0u && static_cast<s32>(index) < static_cast<s32>(self->f24)) {
        GT_FRAME(0x10u);
        result = call_pointer(game, item->f0->f3C, {item}).v0;
        index = self->f2C;
    }
    self->f2C = index + 1u;
    return result;
}

// func_08AB3D1C(this, a, x) -> x, after func_08BEED1C(the word at +0x20, a, x).
GT_FUNCTION(0x08AB3D1Cu, func_08AB3D1C, Word, (Game &game, Ptr<Object_08AB34FC> self, Ptr<u8> text, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)func_08BEED1C(game, self->f20, text, x);
    }
    return x;
}

GT_FUNCTION(0x08AB3D48u, func_08AB3D48, Word, (Game &game)) {
    return g_08CFF90C;
}

GT_FUNCTION(0x08AB3D54u, func_08AB3D54, Word, (Game &game)) {
    return func_08AB3D48(game);
}

GT_FUNCTION(0x08AB3D5Cu, func_08AB3D5C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CFF90C = answer;
    return result;
}

GT_FUNCTION(0x08AB3D80u, func_08AB3D80, Word, (Game &game)) {
    g_08CFF90C = 0u;
    return ((data_08D0790C) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AB3D8Cu, func_08AB3D8C, Void, (Game &)) {
}

GT_FUNCTION(0x08AB3D94u, func_08AB3D94, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CFF8F8, text_08CB3D14, 0x28u, 0x08AB3D5Cu, 0x08AB43A8u, 0x08AB3D80u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AB3DF0u, func_08AB3DF0, Word, (Game &game, Ptr<Object_08AB3DF0> self)) {
    return self->f18;
}

GT_FUNCTION(0x08AB3DF8u, func_08AB3DF8, Void, (Game &game, Ptr<Object_08AB3DF8> first, Ptr<Object_08AB3DF8_1> second)) {
    (void)first;
    (void)second;
    func_08B1EB50(game, address_of(first->f14), second->f0);
}

// ---- 0x08AB3E04: 0x08B855E0(this + 0x24); v0 = 0x08B1EA48(this + 0x14, *a1) & 0xFF. ----
GT_FUNCTION(0x08AB3E04u, func_08AB3E04, Word, (Game &game, Ptr<Object_08AB3E04> self, Ptr<u32> arg)) {
    GT_FRAME(0x10u);
    func_08B855E0(game, address_of(self->f24), arg);
    const u32 result = func_08B1EA48(game, address_of(self->f14), *arg);
    return result & 0xFFu;
}

GT_FUNCTION(0x08AB3EB4u, func_08AB3EB4, Void, (Game &game, Ptr<u32> out, Ptr<Object_08AB3EB4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08AB3D54(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    func_08A76AA0(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08AB3F60u, func_08AB3F60, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08AB3F68u, func_08AB3F68, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08AB3F70u, func_08AB3F70, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08AB3F78u, func_08AB3F78, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08AB3F80u, func_08AB3F80, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08AB3EB4(game, out, source);
}

} // namespace gt::game
