// Functions from 08A84000 on, in address order.
#include "gt/types/0881.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08A840F4 (a0 = the counted value's low word at +0x18 / high word at +0x1C, a1 = destination, a3 = holder
// pointer): the holder's virtual +0x4C is the shift count; the 64-bit value is shifted right by it (the asm's
// sllv/srlv/srav with the movn pair for counts >= 32) and func_08A83160(sp, count & 0x20, low, high) builds a
// value object that func_08A5BAD8 assigns to a1 unless it is the frame address; func_08A5B9EC releases it.
GT_FUNCTION(0x08A840F4u, func_08A840F4, Word, (Game &game, Ptr<Object_08A840F4> pair_value, u32 out, u32, Ptr<Object_08A840F4_3> holder_ref)) {
    Frame frame(game, 0x30u);
    const u32 low = pair_value->f18;
    const u32 high = pair_value->f1C;
    const Ptr<Object_08A840F4_holder> holder = holder_ref->f0;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 shift = call_pointer(game, holder->f0->f4C, {holder}).v0;
    const u32 amount = shift & 31u;
    u32 result_low = (low >> amount) | ((high << 1u) << ((~shift) & 31u));
    u32 result_high = static_cast<u32>(static_cast<s32>(high) >> amount);
    if ((shift & 0x20u) != 0u) {
        result_low = static_cast<u32>(static_cast<s32>(high) >> amount);
        result_high = static_cast<u32>(static_cast<s32>(high) >> 31);
    }
    func_08A83160(game, frame.at(0u), shift & 0x20u, result_low, result_high);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A841A4u, func_08A841A4, Word, (Game &game, Ptr<Object_08A841A4> self, u32 argument_value)) {
    Frame frame(game, 0x20u);
    const u32 record = frame.at(0u);
    func_08A83160(game, record, argument_value, ~self->f18, ~self->f1C);
    if (argument_value != record) gt_core_holder_reset(game, argument_value, word(game, record));
    return gt_core_holder_destroy(game, record);
}

GT_FUNCTION(0x08A844C4u, func_08A844C4, Word, (Game &game)) {
    return word(game, 0x08CFF4E4u);
}

GT_FUNCTION(0x08A844D0u, func_08A844D0, Word, (Game &game)) {
    return func_08A844C4(game);
}

GT_FUNCTION(0x08A844D8u, func_08A844D8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF4E4u, answer);
    return result;
}

GT_FUNCTION(0x08A844FCu, func_08A844FC, Word, (Game &game)) {
    put(game, 0x08CFF4E4u, 0u);
    return ((0x08CFF4E4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A84508u, func_08A84508, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08A84510u, func_08A84510, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF4D0u, 0x08CB1710u, 0x20u, 0x08A844D8u, 0x08A84C80u, 0x08A844FCu);
    }
    return 0xFFFFu;
}

// func_08A7B030 with other constants:
GT_FUNCTION(0x08A8456Cu, func_08A8456C, Word, (Game &game, Ptr<Object_08A84508> self, u32 a1, Ptr<Object_08808608> a2, Ptr<Object_08808608> a3)) {
    {
        Frame frame(game, 0x10u);
        func_08A5CFB8(game, pointer_cast<Object_08A5CFB8>(self), a1);
        self->f0 = 0x08CD2648u;
        func_08A76ABC(game, self + 0x18u, a2);
    }
    return func_08A76ABC(game, self + 0x1Cu, a3);
}

GT_FUNCTION(0x08A84624u, func_08A84624, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D190(game, a0, a1);
}

GT_FUNCTION(0x08A8462Cu, func_08A8462C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D190(game, a0, a1);
}

GT_FUNCTION(0x08A84634u, func_08A84634, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D1A0(game, a0, a1);
}

GT_FUNCTION(0x08A8463Cu, func_08A8463C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D1A0(game, a0, a1);
}

// 0x08A846F0: call 0x08A5D190; tail 0x08A84644.
GT_FUNCTION(0x08A846F0u, func_08A846F0, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A5D190(game, object, 0x08CF6ED8u);
    }
    return func_08A84644(game, object, argument_value);
}

GT_FUNCTION(0x08A84730u, func_08A84730, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A5D190(game, object, 0x08CF6ED8u);
    }
    return func_08A84644(game, object, argument_value);
}

GT_FUNCTION(0x08A84770u, func_08A84770, Word, (Game &game, u32 self, Ptr<Object_08A84770_1> slot)) {
    u32 result = 0u;
    result = 0u;
    Frame frame(game, 0x10u);
    const u32 obj = slot->f0;
    if (obj != 0u) {
        const u32 r = func_08A844D0(game);
        if ((result = gt_game_isInstanceOf(game, obj, r)) != 0u) {
            gt_core_holder_reset(game, self, slot->f0);
            return 1u;
        }
    }
    return result;
}

// func_08A847DC(this): the held object (+0x1C, refreshed by func_08A774B0 from the owner +0x18) gets its
// virtual +0x20 when its virtual +0xC8 holds.
GT_FUNCTION(0x08A847DCu, func_08A847DC, Void, (Game &game, Ptr<Object_08A84508> self)) {
    u32 answer = 0u;
    Ptr<Object_08A847DC_object> object = self->f18.f0[1u];
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        if (const u32 owner = self->f18.f0[0u]; owner != 0u) {
            (void)func_08A774B0(game, owner, self + 0x1Cu, 0x08CF7014u);
            object = self->f18.f0[1u];
        }
        if (object == 0u) (void)gt_core_null_object_check(game);
        answer = call_pointer(game, object->f0->fC8, {object}).v0;
        if (answer == 0u) return;
        object = self->f18.f0[1u];
        if (object == 0u) (void)gt_core_null_object_check(game);
    }
    call_slot(game, object, 0x20u, {object});
}

GT_FUNCTION(0x08A84890u, func_08A84890, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08A84508> block = func_08A5BC20(game, 0x20u, 4u);
    func_08A845C8(game, block, a1, a2, a3);
    put(game, frame.at(0u), block);
    return func_08A5D190(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A84910u, func_08A84910, Void, (Game &game, u32 self, Ptr<Object_08A84910_1> x, u32 y, u32 z)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08A84508> object = func_08A5BC20(game, 32u, 4u);
    (void)func_08A845C8(game, object, x, y, z);
    put(game, frame.at(0u), object);
    func_08A5D190(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A849B0u, func_08A849B0, Word, (Game &game, Ptr<Object_08A84508> a0, Ptr<Object_08A849B0_1> a1)) {
    const Ptr<Object_08808608> member = address_of(a0->f18);
    if (member == a1) return member;
    return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(member), a1->f0);
}

// func_08A849CC(this): empties the values at +0x1C and +0x18 (func_08A76AA0 locals assigned), then
// func_08A77FF8(this).
GT_FUNCTION(0x08A849CCu, func_08A849CC, Void, (Game &game, Ptr<Object_08A84508> self)) {
    Frame frame(game, 0x30u);
    // v0 is chained through the calls: func_08A77FF8 can return without writing it.
    for (const auto [offset, local] : {std::pair{0x1Cu, 4u}, std::pair{0x18u, 0u}}) {
        func_08A76AA0(game, frame.at(local));
        if (self + offset != frame.at(local)) gt_core_holder_reset(game, self + offset, word(game, frame.at(local)));
        gt_core_holder_destroy(game, frame.at(local));
    }
    func_08A77FF8(game, pointer_cast<Object_08A77FF8>(self));
}

GT_FUNCTION(0x08A84A58u, func_08A84A58, Word, (Game &game, Ptr<Object_08A84508> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CD2648u;
        gt_core_holder_destroy(game, self + 0x1Cu);
        gt_core_holder_destroy(game, address_of(self->f18));
    }
    return func_08A5D354(game, pointer_cast<Object_08A5CFB8>(self));
}

GT_FUNCTION(0x08A84A98u, func_08A84A98, Word, (Game &game, Ptr<Object_08A84508> self)) {
    {
        Frame frame(game, 0x10u);
        {
            self->f0 = 0x08CD2648u;
            gt_core_holder_destroy(game, self + 0x1Cu);
            gt_core_holder_destroy(game, self + 0x1Cu - 4u);
        }
    }
    return func_08A5D354(game, pointer_cast<Object_08A5CFB8>(self));
}

GT_FUNCTION(0x08A84AD8u, func_08A84AD8, Void, (Game &game, Ptr<Object_08A84508> self)) {
    self->f0 = 0x08CD2648u;
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 0x1Cu);
        (void)gt_core_holder_destroy(game, address_of(self->f18));
        func_08A5D354(game, pointer_cast<Object_08A5CFB8>(self));
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A84C8Cu, func_08A84C8C, Word, (Game &game)) {
    return word(game, 0x08CFF500u);
}

GT_FUNCTION(0x08A84C98u, func_08A84C98, Word, (Game &game)) {
    return func_08A84C8C(game);
}

GT_FUNCTION(0x08A84CA0u, func_08A84CA0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF500u, answer);
    return result;
}

GT_FUNCTION(0x08A84CC4u, func_08A84CC4, Word, (Game &game)) {
    put(game, 0x08CFF500u, 0u);
    return ((0x08CFF500u + 0x8000u) & 0xFFFF0000u);
}

// 0x08A84730: call 0x08A5D190; tail 0x08A84644.
// 0x08A84CD0: object initialiser, vtable 0x08CBEA58.
GT_FUNCTION(0x08A84CD0u, func_08A84CD0, Word, (Game &game, Ptr<Object_08A84CD0> object, Ptr<Object_08A84CD0_1> value)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(object));
    object->f14 = value;
    object->f0 = 0x08CBEA58u;
    return 0x08CBEA58u;
}

GT_FUNCTION(0x08A84D10u, func_08A84D10, Void, (Game &game, Ptr<Object_08A84CD0> a0, Ptr<Object_08A84CD0_1> a1)) {
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_08A84CD0> self = a0;
        const Ptr<Object_08A84CD0_1> value = a1;
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f14 = value;
        self->f0 = 0x08CBEA58u;
    }
}

// func_08A84D50(this): after func_08A77FF8, the virtual +0x4 (a deleting destructor) of the object at
// +0x14, then clears it.
GT_FUNCTION(0x08A84D50u, func_08A84D50, Void, (Game &game, Ptr<Object_08A84CD0> self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A77FF8(game, pointer_cast<Object_08A77FF8>(self));
        const Ptr<Object_08A84CD0_1> object = self->f14;
        low_word_before(game, object);
        if (object != 0u) (void)call_address(game, object->f0->f4, {object});
    }
    self->f14 = 0u;
}

GT_FUNCTION(0x08A84D94u, func_08A84D94, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF4ECu, 0x08CB1794u, 0x18u, 0x08A84CA0u, 0x08A84ED4u, 0x08A84CC4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A84EE0u, func_08A84EE0, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A84EE8u, func_08A84EE8, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A84EF0u, func_08A84EF0, Word, (Game &game, Ptr<Object_08A84CD0> self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A84EE8(game, pointer_cast<Object_08808608>(self), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08A84F20u, func_08A84F20, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A84F28u, func_08A84F28, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A84F30u, func_08A84F30, Word, (Game &game, u32 out, Ptr<Object_08A84F30_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A84C98(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A84F9Cu, func_08A84F9C, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A84F9C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A84C98(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A85048u, func_08A85048, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A84F9C(game, out, source);
}

// 0x08A85088: call 0x08A76AB4; tail 0x08A84F9C.
GT_FUNCTION(0x08A85088u, func_08A85088, Word, (Game &game, Ptr<Object_08808608> object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, object, 0x08CF6ED8u);
    }
    return func_08A84F9C(game, object, argument_value);
}

// func_08A850C8(this, holder): a local null value (func_08A76AA0) that, when the source +0x14 is ready
// (virtual +0x8), it fills (its virtual +0xC, then this's virtual +0xC0); the held object takes it
// (func_08A61584).
GT_FUNCTION(0x08A850C8u, func_08A850C8, Void, (Game &game, Ptr<Object_08A84CD0> self, Ptr<Object_08A850C8_1> holder)) {
    Frame frame(game, 0x20u);
    (void)func_08A76AA0(game, frame.at(0u));
    const Ptr<Object_08A84CD0_1> source = self->f14;
    if (call_pointer(game, source->f0->f8, {source}).v0 != 0u) {
        const Ptr<Object_08A84CD0_1> again = self->f14;
        call_pointer(game, again->f0->fC, {again});
        call_pointer(game, self->f0->fC0, {self, frame.at(0u)});
    }
    const Ptr<Object_08A61584> held = holder->f0;
    if (held == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A61584(game, held, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A8516Cu, func_08A8516C, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A84CD0> block = func_08A5BC20(game, 0x18u, 4u);
    func_08A84D10(game, block, argument_value);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A851CCu, func_08A851CC, Void, (Game &game, Ptr<Object_08808608> self, u32 a1)) {
    const u32 x = false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(a1))) : a1;
    Frame frame(game, 0x20u);
    const Ptr<Object_08A84CD0> object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A84D10(game, object, x);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, self, frame.at(0u));
}

// 0x08A8522C (a0 = object): *object = 0x08CBEA58; when the word at +0x14 (member) exists, calls its virtual at +4 with member; then tail
// call 0x08A780B0 with object. v0 is the vtable word when no call is made.
GT_FUNCTION(0x08A8522Cu, func_08A8522C, Word, (Game &game, Ptr<Object_08A84CD0> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CBEA58u;
        const Ptr<Object_08A84CD0_1> member = self->f14;
        if (member != 0u) {
            call_pointer(game, member->f0->f4, {member});
        }
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A852C4u, func_08A852C4, Void, (Game &game, Ptr<Object_08A84CD0> self)) {
    const Ptr<Object_08A84CD0_1> object = self->f14;
    self->f0 = 0x08CBEA58u;
    {
        Frame frame(game, 0x10u);
        if (object != 0u) (void)call_slot(game, object, 0x4u, {object});
        func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    }
    func_08A5BC54(game, self);
}

// func_08A85320(holder *out): out = a bool value of whether the +0x14 member of func_08A85048's object
// answers virtual +0x8 (then also running its virtual +0xC).
GT_FUNCTION(0x08A85320u, func_08A85320, Void, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A85048(game, frame.at(0u), a1);
    const Ptr<Object_08A85320_object> object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    u32 flag = 0u;
    const Ptr<Object_08A85320_again> member = object->f14;
    if (call_pointer(game, member->f0->f8, {member}).v0 != 0u) {
        const Ptr<Object_08A85320_again> again = object->f14;
        call_pointer(game, again->f0->fC, {again});
        flag = 1u;
    }
    (void)adhoc_new_bool_object(game, frame.at(4u), flag);
    if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A85448u, func_08A85448, Word, (Game &game)) {
    return word(game, 0x08CFF51Cu);
}

GT_FUNCTION(0x08A85454u, func_08A85454, Word, (Game &game)) {
    return func_08A85448(game);
}

GT_FUNCTION(0x08A8545Cu, func_08A8545C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF51Cu, answer);
    return result;
}

GT_FUNCTION(0x08A85480u, func_08A85480, Word, (Game &game)) {
    put(game, 0x08CFF51Cu, 0u);
    return ((0x08CFF51Cu + 0x8000u) & 0xFFFF0000u);
}

// 0x08A8548C: object initialiser, vtable 0x08CB8578.
GT_FUNCTION(0x08A8548Cu, func_08A8548C, Word, (Game &game, Ptr<Object_08A8548C> object, Ptr<u8> value)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(object));
    object->f14 = value;
    object->f0 = 0x08CB8578u;
    return 0x08CB8578u;
}

// ---- 0x08A85594: as 0x08A5F4C0 with the word at +0x14 (byte-identical body to 0x08A5F4C0). ----
GT_FUNCTION(0x08A85594u, func_08A85594, Word, (Game &game, Ptr<Object_08A5B8B0> self, Ptr<Object_08A5D888_1> other)) {
    Frame frame(game, 0x10u);
    if (self != other) {
        func_08A781D4(game, self, other);
        self->f14.f0 = pointer_cast<Object_08808608>(other->f14.f0);
    }
    return self;
}

GT_FUNCTION(0x08A855D8u, func_08A855D8, Void, (Game &game, Ptr<Object_08A855D8> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08A855E0u, func_08A855E0, Void, (Game &)) {
}

GT_FUNCTION(0x08A855E8u, func_08A855E8, Word, (Game &game, Ptr<Object_0881B068> self)) {
    return self->f0[1u].f0;
}

GT_FUNCTION(0x08A855F0u, func_08A855F0, Word, (Game &game, Ptr<Object_08A8548C> a0)) {
    return a0->f14 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A8560Cu, func_08A8560C, Word, (Game &game, Ptr<Object_08A8548C> self)) {
    return self->f14;
}

// Signed field as a 64-bit result.
GT_FUNCTION(0x08A85614u, func_08A85614, DoubleWord, (Game &game, Ptr<Object_08A8548C> a0)) {
    const s32 value = static_cast<s32>(a0->f14);
    return pair(static_cast<u32>(value), static_cast<u32>(value >> 31));
}

GT_FUNCTION(0x08A85624u, func_08A85624, Word, (Game &game, Ptr<Object_08A8548C> self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x08A8562Cu, func_08A8562C, Word, (Game &game, Ptr<Object_08A8548C> a0)) {
    return u16_at(game, a0 + 0x14u);
}

GT_FUNCTION(0x08A85634u, func_08A85634, Word, (Game &game, Ptr<Object_08A8548C> self)) {
    return self->f14;
}

// Unsigned word field as a 64-bit result.
GT_FUNCTION(0x08A8563Cu, func_08A8563C, DoubleWord, (Game &game, Ptr<Object_08A8548C> a0)) {
    const Ptr<u8> value = a0->f14;
    return pair(value, 0u);
}

// The integer at +0x14 as a float.
GT_FUNCTION(0x08A8564Cu, func_08A8564C, Float, (Game &game, Ptr<Object_08A8548C> a0)) {
    const auto value = static_cast<s32>(a0->f14);
    return static_cast<float>(value);
}

GT_FUNCTION(0x08A85658u, func_08A85658, Word, (Game &game, Ptr<Object_08A8548C> a0)) {
    const Ptr<u8> object = a0->f14;
    Frame frame(game, 0x10u);
    return static_cast<u32>(func_08B71CE0(game, object));
}

GT_FUNCTION(0x08A85674u, func_08A85674, Void, (Game &game, Ptr<Object_08A8548C> a0, Ptr<Object_0896E9F4_1> a1)) {
    Ptr<u8> answer = 0u;
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_08A8548C> self = a0;
        const Ptr<Object_0896E9F4_1> source = a1;
        func_08A7A3D4(game, pointer_cast<Object_08A7A3D4>(self), a1);
        if (source != 0u) {
            answer = source->f14.f0[0u];
            self->f14 = answer;
        }
    }
}

GT_FUNCTION(0x08A856B4u, func_08A856B4, Word, (Game &game, Ptr<Object_08A8548C> self, u32 index)) {
    u32 kept_v1 = 0u;
    u32 count;
    {
        Frame frame(game, 0x10u);
        count = call_pointer(game, self->f0->fD8, {self, index}).v0;
    }
    kept_v1 = index < count ? self + 20u + index : 0u;
    return kept_v1;
}

GT_FUNCTION(0x08A857C0u, func_08A857C0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF508u, 0x08CB1824u, 0x18u, 0x08A8545Cu, 0x08A86AB0u, 0x08A85480u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A8581Cu, func_08A8581C, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A85824u, func_08A85824, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A8582Cu, func_08A8582C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A85834u, func_08A85834, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A85890u, func_08A85890, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A85890_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A85454(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08AA2494(game, made, source);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A85940u, func_08A85940, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A85890(game, out, source);
}

// 0x08A85A10: call 0x08A76AB4; tail 0x08A85890.
GT_FUNCTION(0x08A85A10u, func_08A85A10, Word, (Game &game, Ptr<Object_08808608> object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, object, 0x08CF6ED8u);
    }
    return func_08A85890(game, object, argument_value);
}

GT_FUNCTION(0x08A85A50u, func_08A85A50, Word, (Game &game, u32 self, Ptr<Object_08A85A50_1> arg)) {
    Frame frame(game, 0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A85454(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A85ABCu, func_08A85ABC, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A854CC> block = func_08A5BC20(game, 0x18u, 4u);
    adhoc_construct_integer(game, block, argument_value);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

// func_08A85B7C(value *out, _, holder) -> out: out = an int value of the held object's virtual +0x3C.
GT_FUNCTION(0x08A85B7Cu, func_08A85B7C, Word, (Game &game, Ptr<Object_08A8548C> out, u32, Ptr<Object_08A85B7C_2> a2)) {
    const Ptr<Object_08A85B7C_object> object = a2->f0;
    Frame frame(game, 0x20u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->f0->f3C, {object}).v0;
    (void)adhoc_new_integer_object(game, frame.at(0u), value);
    (void)func_08A76ABC(game, out, frame.at(0u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    return out;
}

// 0x08A85C34: the same allocation shape, with 0x08A854CC as the constructor.
GT_FUNCTION(0x08A85C34u, func_08A85C34, Word, (Game &game, Ptr<Object_08808608> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A854CC> allocated = func_08A5BC20(game, 0x18u, 4u);
    adhoc_construct_integer(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A85C88u, func_08A85C88, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<Object_08A854CC> node = func_08A5BC20(game, 0x18u, 4u);
    adhoc_construct_integer(game, node, 0u);
    put(game, slot, node);
    func_08A76AB4(game, out, slot);
}

GT_FUNCTION(0x08A85CDCu, func_08A85CDC, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A85C88(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A85D1Cu, func_08A85D1C, Word, (Game &game, Ptr<Object_08A8548C> self)) {
    self->f0 = 0x08CB8578u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A85D2Cu, func_08A85D2C, Word, (Game &game, Ptr<Object_08A8548C> self)) {
    self->f0 = 0x08CB8578u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A85D3Cu, func_08A85D3C, Void, (Game &game, Ptr<Object_08A8548C> self)) {
    self->f0 = 0x08CB8578u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// func_08A86110(this, out, _, p): out = func_08A85B1C(whether +0x14 equals *p's virtual +0x3C).
GT_FUNCTION(0x08A86110u, func_08A86110, Void, (Game &game, Ptr<Object_08A86110> self, u32 a1, u32, Ptr<Object_08A86110_3> a3)) {
    const Ptr<Object_08A86110_object> object = a3->f0;
    const u32 value = self->f14;
    u32 other;
    {
        Frame frame(game, 0x20u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        other = call_pointer(game, object->f0->f3C, {object}).v0;
    }
    {
        u32 x = value == other ? 1u : 0u;
        const u32 out = a1;
        Frame frame(game, 0x20u);
        (void)adhoc_new_integer_object(game, frame.at(0u), x);
        if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

// func_08A8631C(this, out, _, p): out = func_08A85B1C(whether +0x14 is below *p's virtual +0x3C).
GT_FUNCTION(0x08A8631Cu, func_08A8631C, Void, (Game &game, Ptr<Object_08A8631C> self, u32 a1, u32, Ptr<Object_08A8631C_3> a3)) {
    const Ptr<Object_08A8631C_object> object = a3->f0;
    const auto value = static_cast<s32>(self->f14);
    u32 limit;
    {
        Frame frame(game, 0x20u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        limit = call_pointer(game, object->f0->f3C, {object}).v0;
    }
    {
        u32 x = value < static_cast<s32>(limit) ? 1u : 0u;
        const u32 out = a1;
        Frame frame(game, 0x20u);
        (void)adhoc_new_integer_object(game, frame.at(0u), x);
        if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

// Values assigned to *out built by func_08A85B1C: func_08A86420(this, out) (whether +0x14 is 0),
// func_08A86468 (its negation).
GT_FUNCTION(0x08A86420u, func_08A86420, Void, (Game &game, Ptr<Object_08A86420> a0, u32 out)) {
    u32 x = a0->f14 == 0u ? 1u : 0u;
    Frame frame(game, 0x20u);
    (void)adhoc_new_integer_object(game, frame.at(0u), x);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A86468u, func_08A86468, Void, (Game &game, Ptr<Object_08A86468> a0, u32 out)) {
    u32 x = 0u - a0->f14;
    Frame frame(game, 0x20u);
    (void)adhoc_new_integer_object(game, frame.at(0u), x);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A85B1C(slot, word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A864B0u, func_08A864B0, Word, (Game &game, Ptr<Object_08A864B0> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 value = self->f14;
    adhoc_new_integer_object(game, slot, value);
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// func_08A864F8(this, out): out = an int value of the incremented counter +0x14.
GT_FUNCTION(0x08A864F8u, func_08A864F8, Void, (Game &game, Ptr<Object_08A864F8> self, u32 out)) {
    const u32 value = self->f14 + 1u;
    self->f14 = value;
    Frame frame(game, 0x20u);
    (void)adhoc_new_integer_object(game, frame.at(0u), value);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A8654Cu, func_08A8654C, Word, (Game &game, Ptr<Object_08A8654C> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = 4u == 4u ? self->f14
                  : 4u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 0xFFFFFFFFu;
    if (4u == 4u) self->f14 = stepped;
    else if (4u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    adhoc_new_integer_object(game, slot, true ? stepped : old);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// func_08A865A0(this, out): out = a value func_08A85B1C builds from the counter at +0x14, post-incremented.
GT_FUNCTION(0x08A865A0u, func_08A865A0, Void, (Game &game, Ptr<Object_08A865A0> a0, u32 a1)) {
    const u32 count = a0->f14;
    a0->f14 = count + 1u;
    {
        const u32 out = a1;
        Frame frame(game, 0x20u);
        (void)adhoc_new_integer_object(game, frame.at(0u), count);
        if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

// func_08A865F4(this, holder *out): out = the value func_08A85B1C makes of the counter +0x14, which is then
// decremented (post-decrement).
GT_FUNCTION(0x08A865F4u, func_08A865F4, Void, (Game &game, Ptr<Object_08A865F4> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 count = self->f14;
    self->f14 = count - 1u;
    (void)adhoc_new_integer_object(game, frame.at(0u), count);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A868C8(this, holder *out): out = the value func_08A85B1C makes of ~+0x14.
GT_FUNCTION(0x08A868C8u, func_08A868C8, Void, (Game &game, Ptr<Object_08A868C8> self, u32 out)) {
    Frame frame(game, 0x20u);
    (void)adhoc_new_integer_object(game, frame.at(0u), ~self->f14);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A60A90 with other constants:
GT_FUNCTION(0x08A86ABCu, func_08A86ABC, Word, (Game &game, Ptr<Object_08A8548C> out, Ptr<Object_08A86ABC_1> source)) {
    // Returns in a0 a string built from a1's field, releasing the temporary.
    Frame frame(game, 0x20u);
    func_08AAB5DC(game, frame.at(4u));
    func_08AAB8A0(game, frame.at(4u), source->f14);
    const Ptr<Object_08808608> text = func_08AAB540(game, frame.at(4u));
    func_08B88F44(game, pointer_cast<Object_08B88F44>(out), text);
    const u32 data = word(game, frame.at(4u));
    const u32 rep = data - 0xCu;
    if (rep != 0x08D74FD0u) {
        const u32 left = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(left) <= 0) func_08B8542C(game, rep);
    }
    return out;
}

GT_FUNCTION(0x08A86BDCu, func_08A86BDC, Void, (Game &game, Ptr<u32> self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A5D5A0(game, pointer_cast<Object_08A5D544>(self), a1);
    *self = 0x08CD42B8u;
}

// 0x08A86C0C: 0x08A5D5A0(this, a1), vtable 0x08CD42B8.
GT_FUNCTION(0x08A86C0Cu, func_08A86C0C, Word, (Game &game, Ptr<u32> self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08A5D5A0(game, pointer_cast<Object_08A5D544>(self), a1);
        *self = 0x08CD42B8u;
        return 0x08CD42B8u;
    }
}

GT_FUNCTION(0x08A86C3Cu, func_08A86C3C, Word, (Game &game, u32 a0)) {
    return func_08A5D40C(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A86C48u, func_08A86C48, Void, (Game &)) {
}

GT_FUNCTION(0x08A86C50u, func_08A86C50, Word, (Game &game, u32 first, Ptr<Object_08A192D4_1> second)) {
    u32 answer;
    {
        Frame frame(game, 0x10u);
        answer = func_08A5D444(game, first);
    }
    return func_08A8DBF8(game, second, answer);
}

// Values stored through a new object: func_08A86C7C(x, out) (24 bytes, func_08A86FA8(object, x),
// func_08A87328), func_0898D52C(out) (512, func_0898D484, func_08969190), func_08A78964(out) (20,
// func_08A76B04, func_08A76AAC).
GT_FUNCTION(0x08A86C7Cu, func_08A86C7C, Void, (Game &game, u32 arg, u32 out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A86E70> object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A86FA8(game, object, arg);
    put(game, frame.at(0u), object);
    (void)func_08A87328(game, frame.at(4u), frame.at(0u));
    if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x08A86CF8u, func_08A86CF8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D40C(game, a0, a1);
}

GT_FUNCTION(0x08A86D00u, func_08A86D00, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A5D40C(game, a0, a1);
}

GT_FUNCTION(0x08A86D08u, func_08A86D08, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D41C(game, a0, a1);
}

GT_FUNCTION(0x08A86D10u, func_08A86D10, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A5D41C(game, a0, a1);
}

GT_FUNCTION(0x08A86D18u, func_08A86D18, Word, (Game &game, u32 a0)) {
    return func_08A5D40C(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A86D24u, func_08A86D24, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD42B8u;
    return func_08A5D638(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A86D34u, func_08A86D34, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD42B8u;
    return func_08A5D638(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A86D44u, func_08A86D44, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD42B8u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A5D638u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A86D80u, func_08A86D80, Word, (Game &game)) {
    return word(game, 0x08CFF53Cu);
}

GT_FUNCTION(0x08A86D8Cu, func_08A86D8C, Word, (Game &game)) {
    return func_08A86D80(game);
}

GT_FUNCTION(0x08A86D94u, func_08A86D94, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF53Cu, answer);
    return result;
}

GT_FUNCTION(0x08A86DB8u, func_08A86DB8, Word, (Game &game)) {
    put(game, 0x08CFF53Cu, 0u);
    return ((0x08CFF53Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A86DC4u, func_08A86DC4, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF528u, 0x08CB18A4u, 0x18u, 0x08A86D94u, 0x08A87678u, 0x08A86DB8u);
    }
    return 0xFFFFu;
}

// Whether the object and the one *a1 points at differ in +0x14 (a null one is reported).
GT_FUNCTION(0x08A86E20u, func_08A86E20, Word, (Game &game, Ptr<Object_08A86E20> self, Ptr<Object_08A86E20_1> a1)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08A86E20_other> other = a1->f0;
    if (other == 0u) {
        gt_core_null_object_check(game);
    }
    const u32 mine = self->f14;
    const u32 theirs = other->f14;
    return (mine ^ theirs) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A86F58u, func_08A86F58, Word, (Game &game, Ptr<Object_08A86F58> self, Ptr<Object_08A86F58_1> a1)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08A86F58_object> object = a1->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 other = object->f14;
    return (self->f14 ^ other) == 0u ? 1u : 0u;
}

// func_08A86FA8(this, x): base func_08A76ACC(this, x), the vtable, then func_08A86D00(this + 0x14, &x).
GT_FUNCTION(0x08A86FA8u, func_08A86FA8, Void, (Game &game, Ptr<Object_08A86E70> self, u32 x)) {
    Frame frame(game, 0x20u);
    (void)func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBEF70u;
    put(game, frame.at(0u), x);
    func_08A86D00(game, address_of(self->f14), frame.at(0u));
}

// 0x08A86FF4: base constructor, vtable at +0, then the word from a1 is written to the local at sp+0 and the sub-object at
// +0x14 is initialised from it (its own call's result is what comes back).
GT_FUNCTION(0x08A86FF4u, func_08A86FF4, Word, (Game &game, Ptr<Object_08A86E70> self, u32 value)) {
    Frame frame(game, 0x20u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBEF70u;
    put(game, frame.at(0u), value);
    const u32 result = func_08A86D00(game, address_of(self->f14), frame.at(0u));
    return result;
}

// func_08A87040(this, x): constructor — base func_08A76ACC, vtable 0x08CBEF70, then func_08A86D10(this + 0x14,
// x).
GT_FUNCTION(0x08A87040u, func_08A87040, Void, (Game &game, Ptr<Object_08A86E70> self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->f0 = 0x08CBEF70u;
    func_08A86D10(game, address_of(self->f14), x);
}

// 0x08A8712C (a0 = out, a1, a2, a3 = arguments): builds a three-word object, runs the chain of calls on it and returns a0.
GT_FUNCTION(0x08A8712Cu, func_08A8712C, Word, (Game &game, Ptr<Object_08A86E70> self, u32 a1in, u32 a2in, u32 a3in)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 p4 = frame.at(4u);
    const u32 p8v = frame.at(8u);
    (void)p8v;
    put(game, sp, a1in);
    func_08A76AAC(game, p4, sp);
    const Ptr<Object_08C2822C> obj = static_cast<u32>(func_08B62344(game, 0xCu));
    obj->f0 = 0x08CD1F30u;
    func_08A76AA0(game, obj + 4u);
    obj->f0 = 0x08CD4168u;
    func_08A62AB8(game, obj + 8u);
    const Ptr<Object_08A61584> s1 = obj->f4.f0[1u];
    if (s1 == 0u) (void)gt_core_null_object_check(game);
    func_08A641F4(game, s1, p4, a2in, a3in);
    func_08A851CC(game, pointer_cast<Object_08808608>(self), obj);
    gt_core_holder_destroy(game, p4);
    return self;
}

GT_FUNCTION(0x08A87274u, func_08A87274, Void, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A87274_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08A86D8C(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A87320u, func_08A87320, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A87328u, func_08A87328, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A87330u, func_08A87330, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A87338u, func_08A87338, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A87340u, func_08A87340, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A87274(game, out, source);
}

GT_FUNCTION(0x08A87380u, func_08A87380, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A87274(game, out, source);
}

// func_08A873C0(this, a, b, c) -> the virtual +0x34 (object, a, b, c) of the object at +0x14.
GT_FUNCTION(0x08A873C0u, func_08A873C0, Word, (Game &game, Ptr<Object_08A86E70> a0, u32 a, u32 b, u32 c)) {
    Ptr<Object_08A873C0_answer> answer = 0u;
    const Ptr<Object_08A870C8_object> object = a0->f14.f0[0u];
    if (object == 0u) {
        Frame frame(game, 0x20u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, object->f0); answer = object->f0;
    low_word_before(game, answer);
    return call_address(game, answer->f34, {object, a, b, c}).v0;
}

// func_08A873C0 with other constants:
GT_FUNCTION(0x08A87430u, func_08A87430, Word, (Game &game, Ptr<Object_08A86E70> a0, u32 a, u32 b, u32 c)) {
    Ptr<Object_08A873C0_answer> answer = 0u;
    const Ptr<Object_08A870C8_object> object = a0->f14.f0[0u];
    if (object == 0u) {
        Frame frame(game, 0x20u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, object->f0); answer = object->f0;
    low_word_before(game, answer);
    return call_address(game, answer->f38, {object, a, b, c}).v0;
}

GT_FUNCTION(0x08A874A0u, func_08A874A0, Word, (Game &game, Ptr<Object_08A86E70> self)) {
    self->f0 = 0x08CBEF70u;
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, address_of(self->f14));
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A874D8u, func_08A874D8, Word, (Game &game, Ptr<Object_08A86E70> self)) {
    self->f0 = 0x08CBEF70u;
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, address_of(self->f14));
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// Deleting destructors that release the member at +0x14 then run a base destructor, freeing 24 bytes
// aligned to 4: func_08A87510 (func_08A780B0), func_08A19134 (func_08A5D638), func_08A74E24
// (func_08A8036C), func_08A752D4 (func_08A86D24), func_08A74660 (func_08A72654); and with the member at
// +0xC over func_08A64554, freeing 16: func_08A646A0, func_08A6494C.
GT_FUNCTION(0x08A87510u, func_08A87510, Void, (Game &game, Ptr<Object_08A86E70> self)) {
    self->f0 = 0x08CBEF70u;
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->f14));
        func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    }
    if (true) func_08A5BC54(game, self);
    else func_08A5BB84(game, self);
}

GT_FUNCTION(0x08A87684u, func_08A87684, Word, (Game &game)) {
    return word(game, 0x08CFF558u);
}

GT_FUNCTION(0x08A87690u, func_08A87690, Word, (Game &game)) {
    return func_08A87684(game);
}

GT_FUNCTION(0x08A87698u, func_08A87698, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF558u, answer);
    return result;
}

GT_FUNCTION(0x08A876BCu, func_08A876BC, Word, (Game &game)) {
    put(game, 0x08CFF558u, 0u);
    return ((0x08CFF558u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A87814u, func_08A87814, Void, (Game &game, Ptr<Object_08A87814> a0, float f0)) {
    a0->f14 = std::bit_cast<u32>(f0);
}

GT_FUNCTION(0x08A8781Cu, func_08A8781C, Void, (Game &)) {
}

GT_FUNCTION(0x08A87824u, func_08A87824, Float, (Game &game, Ptr<Object_08A87824> self)) {
    return self->f14;
}

// Whether the float at +0x14 is further than 2^-23 from zero.
GT_FUNCTION(0x08A8782Cu, func_08A8782C, Word, (Game &game, Ptr<Object_08A876C8> a0)) {
    const float value = a0->f14;
    return (value <= std::bit_cast<float>(0xB4000000u) || std::bit_cast<float>(0x34000000u) <= value) ? 1u : 0u;
}

// The float at +0x14 truncated to a signed byte.
GT_FUNCTION(0x08A8786Cu, func_08A8786C, Word, (Game &game, Ptr<Object_08A876C8> a0)) {
    const u32 whole = truncated_word(a0->f14);
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(whole)));
}

// The float at +0x14 truncated to a signed halfword.
GT_FUNCTION(0x08A87880u, func_08A87880, Word, (Game &game, Ptr<Object_08A876C8> a0)) {
    const u32 whole = truncated_word(a0->f14);
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(whole)));
}

GT_FUNCTION(0x08A878A4u, func_08A878A4, Void, (Game &game, Ptr<Object_08A876C8> a0)) {
    const float next_f0 = a0->f14;
    {
                                                Frame frame(game, 0x10u);
                                                {
                                                    func_08B6F4D0(game, next_f0);
                                                }
                                            }
}

GT_FUNCTION(0x08A87968u, func_08A87968, Void, (Game &game, Ptr<Object_08A876C8> a0)) {
    const float next_f0 = a0->f14;
    {
                                                Frame frame(game, 0x10u);
                                                {
                                                    func_08B6F37C(game, next_f0);
                                                }
                                            }
}

GT_FUNCTION(0x08A87984u, func_08A87984, Float, (Game &game, Ptr<Object_08A876C8> self)) {
    return self->f14;
}

// func_08A8798C(object = a0): func_08B70F28(f12 = object[0x14]); v0 / f0 are its answers.
GT_FUNCTION(0x08A8798Cu, func_08A8798C, Word, (Game &game, Ptr<Object_08A876C8> a0)) {
    return static_cast<u32>(func_08B70F28(game, a0->f14));
}

GT_FUNCTION(0x08A879E8u, func_08A879E8, Word, (Game &game, Ptr<Object_08A876C8> self, u32 index)) {
    u32 kept_v1 = 0u;
    u32 count;
    {
        Frame frame(game, 0x10u);
        count = call_pointer(game, self->f0->fD8, {self, index}).v0;
    }
    kept_v1 = index < count ? self + 20u + index : 0u;
    return kept_v1;
}

GT_FUNCTION(0x08A87AF4u, func_08A87AF4, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF544u, 0x08CB1964u, 0x18u, 0x08A87698u, 0x08A88B74u, 0x08A876BCu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A87BB4u, func_08A87BB4, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A87BBCu, func_08A87BBC, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A87BC4u, func_08A87BC4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A87BCCu, func_08A87BCC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A87CD8u, func_08A87CD8, Void, (Game &game, Ptr<Object_08808608> self, u32 second)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    func_08A87C28(game, self, second);
}

GT_FUNCTION(0x08A87D18u, func_08A87D18, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    constexpr u32 kTableArgument = 0x08CF6ED8u;
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, kTableArgument);
    }
    return func_08A87C28(game, self, argument_value);
}

GT_FUNCTION(0x08A87D58u, func_08A87D58, Word, (Game &game, u32 self, Ptr<Object_08A87D58_1> arg)) {
    Frame frame(game, 0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A87690(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

// 0x08A87E8C (a0 = self, f12 = float): block = allocate(0x18, 4); 0x08A87708(block, f12); local = block;
// 0x08A76AB4(self, &local). As in 0x0881A708 the delay slot of the constructor's jal captures the allocator's answer in
// s0, so the local is the block, not the constructor's v0 (0x08CBBF20, the new object's vtable: the gate saw that vtable
// at self+0 and a counter bumped inside .rodata).
GT_FUNCTION(0x08A87E8Cu, func_08A87E8C, Word, (Game &game, Ptr<Object_08808608> self, float value)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08A87708> block = func_08A5BC20(game, 0x18u, 4u);
    adhoc_construct_float(game, block, value);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

// func_08A87F4C(holder *out, _, holder) -> out: out = a float value (func_08A87EEC) of what the held object's
// virtual +0x54 returns.
GT_FUNCTION(0x08A87F4Cu, func_08A87F4C, Word, (Game &game, Ptr<Object_08A876C8> out, u32, Ptr<Object_08A87F4C_2> a2)) {
    const Ptr<Object_08A87F4C_object> object = a2->f0;
    Frame frame(game, 0x20u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float value = call_pointer(game, object->f0->f54, {object}).f0;
    (void)adhoc_new_float_object(game, frame.at(0u), value);
    (void)func_08A76ABC(game, out, frame.at(0u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    return out;
}

} // namespace gt::game
