// Functions from 089F4000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089F4630u, func_089F4630, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = word(game, 0x08D76EF4u + 0x8u);
    func_08BE9B60(game, 0x08D76EF4u, argument_value);
}

GT_FUNCTION(0x089F4680u, func_089F4680, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0896BF44> list = func_08C0B478(game);
    func_08BE9B60(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
    list->f4.fC.f0 = address_of(list->f4);
    list->f4.f10.f0 = 0u;
    list->f4.f8.f0 = address_of(list->f4);
    list->f4.f4.f0 = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089F46C4u, func_089F46C4, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C0B478(game);
    }
    func_089F450C(game, object);
}

GT_FUNCTION(0x089F5228u, func_089F5228, Word, (Game &)) {
    return 1u;
}

// func_089F5230(this) -> 1: the texture size (func_08AFAA04's +0x18 / +0x1C) as halves +0x12 / +0x14, scales 1.
GT_FUNCTION(0x089F5230u, func_089F5230, Word, (Game &game, Ptr<Object_089F51E4> self)) {
    u32 texture;
    {
        Frame frame(game, 0x10u);
        texture = func_08AFAA04(game);
    }
    self->f12 = static_cast<u16>(Ptr<Object_089F5230_texture>(texture)->f18);
    self->f1C = 1.0f;
    self->f14 = static_cast<u16>(Ptr<Object_089F5230_texture>(texture)->f1C);
    self->f18 = 1.0f;
    return 1u;
}

// Jumps to the virtual method at slot +0x17C of the object in a1.
GT_FUNCTION(0x089F527Cu, func_089F527C, Word, (Game &game, Ptr<Object_089F51E4>, Ptr<Object_089F527C_1> object)) {
    const Ptr<Object_089F527C_vtable> vtable = object->f0;
    const u32 method = vtable->f17C;
    low_word_before(game, vtable);
    return call_address(game, method, {object}).v0;
}

// func_088EB6C4 with other constants:
GT_FUNCTION(0x089F528Cu, func_089F528C, Word, (Game &game, Ptr<Object_089F51E4> a0)) {
    Frame frame(game, 0x10u);
    {
        Ptr<Object_089F528C_object> object = a0->f20;
        return call_pointer(game, object->f0->f178, {object}).v0;
    }
}

GT_FUNCTION(0x089F52B4u, func_089F52B4, Word, (Game &)) {
    return 0u;
}

// func_089F52BC(out, x): out = func_089E4C0C of a new 36-byte func_089F51E4(x).
GT_FUNCTION(0x089F52BCu, func_089F52BC, Void, (Game &game, Ptr<Object_08808608> out, Ptr<Object_089A41A8> x)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_089F51E4> object = func_08A5BC20(game, 36u, 4u);
    (void)func_089F51E4(game, object, x);
    put(game, frame.at(0u), object);
    func_089E4C0C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089F5360u, func_089F5360, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E4C0C(game, a0, a1);
}

GT_FUNCTION(0x089F5368u, func_089F5368, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E4C0C(game, a0, a1);
}

GT_FUNCTION(0x089F5370u, func_089F5370, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E4C1C(game, a0, a1);
}

GT_FUNCTION(0x089F5378u, func_089F5378, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E4C1C(game, a0, a1);
}

GT_FUNCTION(0x089F53E0u, func_089F53E0, Word, (Game &game, Ptr<Object_089F51E4> self)) {
    self->f0 = 0x08CCFB80u;
    return func_089E4C98(game, pointer_cast<Object_089E4AEC>(self));
}

GT_FUNCTION(0x089F53F0u, func_089F53F0, Word, (Game &game, Ptr<Object_089F51E4> self)) {
    self->f0 = 0x08CCFB80u;
    return func_089E4C98(game, pointer_cast<Object_089E4AEC>(self));
}

GT_FUNCTION(0x089F5400u, func_089F5400, Void, (Game &game, Ptr<Object_089F51E4> self)) {
    self->f0 = 0x08CCFB80u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x089E4C98u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089F543Cu, func_089F543C, Word, (Game &game)) {
    return word(game, 0x08CF59ACu);
}

GT_FUNCTION(0x089F5448u, func_089F5448, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF59ACu, answer);
    return result;
}

GT_FUNCTION(0x089F546Cu, func_089F546C, Word, (Game &game)) {
    put(game, 0x08CF59ACu, 0u);
    return ((0x08CF59ACu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089F5478u, func_089F5478, Word, (Game &game)) {
    return func_089F543C(game);
}

// func_089D4CE4 with other constants:
GT_FUNCTION(0x089F5480u, func_089F5480, Word, (Game &game, Ptr<Object_089F5480> self, u32 a1, Ptr<Object_089F5480_2> object)) {
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_089F5480_table> table = object->f0;
    const u32 target = table->f200;
    low_word_before(game, target);
    return call_pointer(game, target, {object, a1, self}).v0;
}

GT_FUNCTION(0x089F54ACu, func_089F54AC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF5998u, 0x08CA8278u, 0x24u, 0x089F5448u, 0x089F58A0u, 0x089F546Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089F5508u, func_089F5508, Word, (Game &game, u32 out, Ptr<Object_089F5508_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_089F5478(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089F5620u, func_089F5620, Void, (Game &game, u32 out, u32 source)) {
    func_089FF120(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089F5574(game, out, source);
}

// 0x0899AF8C: call 0x089948F4(this, 0x08CF6ED8); tail 0x0899AEA0(this, a1).
// 0x0899BAC4: call 0x08973D98; tail 0x0899B9D8.
// 0x089F0E20: call 0x089FDAB0; tail 0x089F0D34.
// 0x089F5748: call 0x089FF120; tail 0x089F5574.
GT_FUNCTION(0x089F5748u, func_089F5748, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_089FF120(game, object, 0x08CF6ED8u);
    }
    return func_089F5574(game, object, argument_value);
}

GT_FUNCTION(0x089F5788u, func_089F5788, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FF110(game, a0, a1);
}

GT_FUNCTION(0x089F5790u, func_089F5790, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FF110(game, a0, a1);
}

GT_FUNCTION(0x089F5798u, func_089F5798, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FF120(game, a0, a1);
}

GT_FUNCTION(0x089F57A0u, func_089F57A0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FF120(game, a0, a1);
}

GT_FUNCTION(0x089F58ACu, func_089F58AC, Void, (Game &game, Ptr<Object_089F5480> self)) {
    self->f0 = 0x08CC75A8u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    func_08A5BC54(game, self);
}

// 0x089F58E8: 0x08965984(a0) then the vtable 0x08CC8158 at +0.
GT_FUNCTION(0x089F58E8u, func_089F58E8, Word, (Game &game, Ptr<Object_089F5480> self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08965984(game, pointer_cast<Object_08965984>(self), a1, a2);
    self->f0 = 0x08CC8158u;
    return 0x08CC8158u;
}

GT_FUNCTION(0x089F5918u, func_089F5918, Void, (Game &game, Ptr<Object_089F5480> self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08965984(game, pointer_cast<Object_08965984>(self), a1, a2);
    self->f0 = 0x08CC8158u;
}

// func_089F5948: wrap_new2 (36 bytes, func_089F5918, func_089FF120).
GT_FUNCTION(0x089F5948u, func_089F5948, Void, (Game &game, u32 self, Ptr<Object_08809BB0_1> x, Ptr<Object_089F5948_2> y)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089F5480> object = func_08A5BC20(game, 36u, 4u);
    (void)func_089F5918(game, object, x, y);
    put(game, frame.at(0u), object);
    func_089FF120(game, self, frame.at(0u));
}

// 0x089F5948(slot, 0, 0) into a slot at sp + 0; then 0x08A5BAD8(self, word(slot)) unless self is the slot, then 0x08A5B9EC(slot).
GT_FUNCTION(0x089F59B8u, func_089F59B8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0u);
    func_089F5948(game, slot, 0u, 0u);
    if (self != slot) gt_core_holder_reset(game, self, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// 0x089F5A00 (a0 = this, a1, a2): a 0x24-byte record is allocated by 0x08A5BC20(0x24, 4), built by 0x089F5918(record, a1,
// a2), stored on the stack and handed to 0x089FF120(this, sp).
GT_FUNCTION(0x089F5A00u, func_089F5A00, Word, (Game &game, u32 self, u32 second, u32 third)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089F5480> record = func_08A5BC20(game, 0x24u, 4u);
    func_089F5918(game, record, second, third);
    put(game, frame.at(0u), record);
    return func_089FF120(game, self, frame.at(0u));
}

GT_FUNCTION(0x089F5A70u, func_089F5A70, Word, (Game &game, Ptr<Object_089F5A70> self)) {
    self->f0 = 0x08CC75A8u;
    return func_08965A3C(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089F5A80u, func_089F5A80, Word, (Game &game, Ptr<Object_089F5480> self)) {
    self->f0 = 0x08CC75A8u;
    return func_08965A3C(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089F5A90u, func_089F5A90, Word, (Game &game)) {
    return word(game, 0x08CF59C8u);
}

GT_FUNCTION(0x089F5A9Cu, func_089F5A9C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF59C8u, answer);
    return result;
}

GT_FUNCTION(0x089F5AC0u, func_089F5AC0, Word, (Game &game)) {
    put(game, 0x08CF59C8u, 0u);
    return ((0x08CF59C8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089F5ACCu, func_089F5ACC, Word, (Game &game)) {
    return func_089F5A90(game);
}

GT_FUNCTION(0x089F5AD4u, func_089F5AD4, Word, (Game &game, Ptr<Object_089F5AD4> self, u32 a1, Ptr<Object_089F5AD4_2> object)) {
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_089F5AD4_table> table = object->f0;
    const u32 target = table->f1FC;
    low_word_before(game, target);
    return call_pointer(game, target, {object, a1, self}).v0;
}

GT_FUNCTION(0x089F5B00u, func_089F5B00, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF59B4u, 0x08CA82F4u, 0x24u, 0x089F5A9Cu, 0x089F5EF4u, 0x089F5AC0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089F5B5Cu, func_089F5B5C, Word, (Game &game, u32 out, Ptr<Object_089F5B5C_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_089F5ACC(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089F5BC8u, func_089F5BC8, Word, (Game &game, u32 out, Ptr<Object_089F5BC8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089F5ACC(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x089F5C74u, func_089F5C74, Void, (Game &game, u32 out, u32 source)) {
    func_089FF120(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089F5BC8(game, out, source);
}

// func_089F5CB4(_, _, n, holder): with n == 2, the object func_089F5C74 gives takes the holder's context
// (func_089AB370, at +0x1C) and its retained value (func_08969244 of +0x4, at +0x20, the old one released).
GT_FUNCTION(0x089F5CB4u, func_089F5CB4, Void, (Game &game, u32, u32 a1, u32 a2, Ptr<Object_089F5CB4_3> holder)) {
    if (a2 != 2u) return;
    Frame frame(game, 0x30u);
    (void)func_089F5C74(game, frame.at(0u), a1);
    (void)func_089AB370(game, frame.at(4u), pointer_cast<Object_089AB2C4_1>(holder));
    (void)func_08969244(game, frame.at(8u), address_of(holder->f4));
    u32 object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    Ptr<Object_089F5CB4_object>(object)->f1C = word(game, frame.at(4u));
    object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    u32 retained = 0u;
    if (const u32 value = word(game, frame.at(8u)); value != 0u) {
        retained = value;
        (void)gt_core_object_retain_weak(game, value);
    }
    if (const u32 old = Ptr<Object_089F5CB4_object_v2>(object)->f20; old != 0u) (void)gt_core_object_release_weak(game, old);
    Ptr<Object_089F5CB4_object_v2>(object)->f20 = retained;
    for (const u32 slot : {8u, 4u, 0u}) gt_core_holder_destroy(game, frame.at(slot));
}

GT_FUNCTION(0x089F5D9Cu, func_089F5D9C, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_089FF120(game, object, 0x08CF6ED8u);
    }
    return func_089F5BC8(game, object, argument_value);
}

GT_FUNCTION(0x089F5DDCu, func_089F5DDC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FF110(game, a0, a1);
}

GT_FUNCTION(0x089F5DE4u, func_089F5DE4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FF110(game, a0, a1);
}

GT_FUNCTION(0x089F5DECu, func_089F5DEC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FF120(game, a0, a1);
}

GT_FUNCTION(0x089F5DF4u, func_089F5DF4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FF120(game, a0, a1);
}

GT_FUNCTION(0x089F5F00u, func_089F5F00, Void, (Game &game, Ptr<Object_089F5AD4> self)) {
    self->f0 = 0x08CC75A8u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    func_08A5BC54(game, self);
}

// 0x089F5F3C: 0x08965984(a0) then the vtable 0x08CC8028 at +0 (the sibling of 0x089F58E8).
GT_FUNCTION(0x089F5F3Cu, func_089F5F3C, Word, (Game &game, Ptr<Object_089F5AD4> self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08965984(game, pointer_cast<Object_08965984>(self), a1, a2);
    self->f0 = 0x08CC8028u;
    return 0x08CC8028u;
}

GT_FUNCTION(0x089F5F6Cu, func_089F5F6C, Void, (Game &game, Ptr<Object_089F5AD4> self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08965984(game, pointer_cast<Object_08965984>(self), a1, a2);
    self->f0 = 0x08CC8028u;
}

// func_089F5F9C: wrap_new2 (36 bytes, func_089F5F6C, func_089FF120).
GT_FUNCTION(0x089F5F9Cu, func_089F5F9C, Void, (Game &game, u32 self, Ptr<Object_08809BB0_1> x, Ptr<Object_08808D54> y)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089F5AD4> object = func_08A5BC20(game, 36u, 4u);
    (void)func_089F5F6C(game, object, x, y);
    put(game, frame.at(0u), object);
    func_089FF120(game, self, frame.at(0u));
}

// func_089F600C(holder *out): out = func_089F5F9C(0, 0).
GT_FUNCTION(0x089F600Cu, func_089F600C, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    (void)func_089F5F9C(game, frame.at(0u), 0u, 0u);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// 0x089F6054: the same shape as 0x089F5A00 with the builder 0x089F5F6C.
GT_FUNCTION(0x089F6054u, func_089F6054, Word, (Game &game, u32 self, u32 second, u32 third)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089F5AD4> record = func_08A5BC20(game, 0x24u, 4u);
    func_089F5F6C(game, record, second, third);
    put(game, frame.at(0u), record);
    return func_089FF120(game, self, frame.at(0u));
}

GT_FUNCTION(0x089F60C4u, func_089F60C4, Word, (Game &game, Ptr<Object_089F5A70> self)) {
    self->f0 = 0x08CC75A8u;
    return func_08965A3C(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089F60D4u, func_089F60D4, Word, (Game &game, Ptr<Object_089F5AD4> self)) {
    self->f0 = 0x08CC75A8u;
    return func_08965A3C(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089F60E4u, func_089F60E4, Word, (Game &game)) {
    return word(game, 0x08CF59F4u);
}

GT_FUNCTION(0x089F60F0u, func_089F60F0, Word, (Game &game)) {
    return func_089F60E4(game);
}

GT_FUNCTION(0x089F60F8u, func_089F60F8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF59F4u, answer);
    return result;
}

GT_FUNCTION(0x089F611Cu, func_089F611C, Word, (Game &game)) {
    put(game, 0x08CF59F4u, 0u);
    return ((0x08CF59F4u + 0x8000u) & 0xFFFF0000u);
}

// 0x089F6128 (a0 = this): the vtables, the 1.0 / 2.0 floats at +0x80 / +0x88, the zeroed fields. v0 = 0x08CC7E40.
GT_FUNCTION(0x089F6128u, func_089F6128, Word, (Game &game, Ptr<Object_089F6128> self)) {
    Frame frame(game, 0x10u);
    func_08A0FDD8(game, pointer_cast<Object_089FF574>(self));
    self->f0 = 0x08CC7E40u;
    self->f38 = 0x08CC800Cu;
    self->f80 = 1.0f;
    self->f88 = 2.0f;
    self->f9C = 0u;
    self->f78 = 0u;
    self->f7C = 0.0f;
    self->f84 = 0.0f;
    self->f8C = 0.0f;
    self->f90 = 0.0f;
    self->f94 = 0.0f;
    self->f98 = 0u;
    self->f99 = 0u;
    return 0x08CC7E40u;
}

GT_FUNCTION(0x089F6268u, func_089F6268, Word, (Game &game, Ptr<Object_089F6128> a0, u32 a1)) {
    return func_08A0FEC8(game, pointer_cast<Object_08A0FEC8>(a0), a1);
}

GT_FUNCTION(0x089F6270u, func_089F6270, Word, (Game &game, Ptr<Object_089F6128> self)) {
    // When flag 0x200 is set, refreshes the object through its virtuals.
    Frame frame(game, 0x10);
    const u32 flag = self->f60 & 0x200;
    if (flag == 0) return flag;
    const Ptr<Object_08808D54> value = func_08A0F8C8(game, pointer_cast<Object_08A0F8C8>(self));
    func_089F6218(game, self, value);
    Ptr<Object_089F6270_table> table = self->f0;
    call_pointer(game, table->f1A8, {self, 0});
    table = self->f0;
    call_pointer(game, table->f1A0, {self});
    table = self->f0;
    frame.close();
    return call_address(game, table->f1A8, {self, 1}).v0;
}

GT_FUNCTION(0x089F62F4u, func_089F62F4, Void, (Game &game, Ptr<Object_089F6128> a0, u32 a1)) {
    a0->f98 = static_cast<u8>(a1 ^ 0x1u);
}

GT_FUNCTION(0x089F6300u, func_089F6300, Word, (Game &game, Ptr<Object_089F6128> self, Ptr<Object_089F6300_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089F6300_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089F6300_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089F633Cu, func_089F633C, Void, (Game &game, Ptr<Object_089F6128> self, Ptr<Object_089F633C_1> source)) {
    // Assignment: the base part, then six floats and two bytes; clears the cache words.
    Frame frame(game, 0x10);
    func_08A0F560(game, pointer_cast<Object_089FF574>(self), pointer_cast<Object_08835168_1>(source));
    if (source == 0) return;
    const u32 second = source->f99;
    const u32 f0 = source->f80;
    const Ptr<Object_089F633C_f1> f1 = source->f84;
    const u32 f2 = source->f88;
    const u32 f3 = source->f8C;
    const u32 f4 = source->f90;
    const u32 f5 = source->f94;
    const u32 first = source->f98;
    self->f99 = second;
    bits(self->f80) = f0;
    bits(self->f84) = f1;
    bits(self->f88) = f2;
    bits(self->f8C) = f3;
    bits(self->f90) = f4;
    bits(self->f94) = f5;
    self->f98 = first;
    self->f78 = 0;
    self->f7C = 0.0f;
}

// Stores sixty times the magnitude at +0x88.
GT_FUNCTION(0x089F6624u, func_089F6624, Void, (Game &game, Ptr<Object_089F6624> a0, float f0)) {
    const float scaled = hot::psp_mul(std::fabs(f0), 60.0f);
    a0->f88 = scaled;
}

// Distance of the value from zero over the range (1.0 when the range is not positive), stored at +0x88.
GT_FUNCTION(0x089F663Cu, func_089F663C, Float, (Game &game, Ptr<Object_089F663C> self, float range)) {
    const float value = self->f84;
    if (range <= 0.0f) range = 1.0f;
    const float ratio = std::fabs(value - float(self->f80)) / range;
    self->f88 = ratio;
    return ratio;
}

// Aim point at +0x7C: the current side's value offset towards the other by the margin.
GT_FUNCTION(0x089F6670u, func_089F6670, Float, (Game &game, Ptr<Object_089F6128> self)) {
    const u32 reversed = self->f98;
    float aim;
    if (reversed == 0u) {
        const float value = self->f84;
        const bool below = self->f80 < value;
        const float margin = std::fabs(float(self->f90));
        aim = below ? value + margin : value - margin;
    } else {
        const float value = self->f80;
        const bool below = value < self->f84;
        const float margin = std::fabs(float(self->f94));
        aim = below ? value - margin : value + margin;
    }
    self->f7C = aim;
    return aim;
}

// Aim point at +0x7C, with the two sides swapped.
GT_FUNCTION(0x089F66DCu, func_089F66DC, Float, (Game &game, Ptr<Object_089F6128> self)) {
    const u32 reversed = self->f98;
    float aim;
    if (reversed != 0u) {
        const float value = self->f84;
        const bool below = self->f80 < value;
        const float margin = std::fabs(float(self->f90));
        aim = below ? value + margin : value - margin;
    } else {
        const float value = self->f80;
        const bool below = value < self->f84;
        const float margin = std::fabs(float(self->f94));
        aim = below ? value - margin : value + margin;
    }
    self->f7C = aim;
    return aim;
}

// func_089F6748(self, a1) -> v0: a scrolling value. step = self[0x88] * func_089A8E8C(a1) (f20); lo / hi = self[0x80], self[0x84]; with the byte self[0x98] set the limit is f3 = self[0x84] + |self[0x94]| and the step is f5 = +step when self[0x80] < self[0x84], else f3 = self[0x84] - |self[0x94]| and f5 = -step; with it clear f3 = self[0x80] -+ |self[0x90]| (- when self[0x80] < self[0x84], f5 = -step) and f5 = +step otherwise.
// Unless the flag word self[0x60] has bit 0x80000, self[0x7C] += f5. When the value has passed the limit (f5 < 0: self[0x7C] < f3; else f3 < self[0x7C]) self[0x7C] = f3, s1 = 1 and, when the byte self[0x99] is set, self[0x98] ^= 1 (it was a0) and s1 = 0; otherwise s1 = 0. Without bit 0x40000 nothing more happens and v0 = 1.
// With it, the clamp range [min(lo, hi), max(lo, hi)] is used on the value (the clamp keeps the asm's two compares: not above the minimum gives the minimum, then not below the maximum gives the maximum): when self[0x8C] is 0.0f or self[0x9C] is null func_08967538(self[0x78]; f12 = clamp(self[0x7C])) runs; otherwise the virtual slot 0x1B8 of o = self[0x9C] runs with (o, 0; clamp(v)), (o, 1; clamp(v +- |self[0x8C]|)), (o, 2; the same, both re-read from memory), (o, 3; clamp(self[0x7C] re-read)) where v = self[0x7C] and the sign is + when f5 < 0. v0 = s1.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (f4 < f2) {`; `} else if (f4 < f2) {`; `if (byte_u(rt, self + 0x99u) != 0u) {`; `const float lo = f4 < f2 ? f4 : f2, hi = f4 < f2 ? f2 : f4;`; `if (!(lo < value)) value = lo;`; `if (spread == 0.0f || word(rt, self + 0x9Cu) == 0u) {`; `const auto shifted = [&]() { return plus ? float_at(rt, self + 0x7Cu) + std::fabs(float_at(rt, self + ...`
GT_FUNCTION(0x089F6748u, func_089F6748, Word, (Game &game, Ptr<Object_089F6128> self, Ptr<Object_08809BB0_1> argument)) {
    float step = self->f88;  // the delay slot of the jal
    step = hot::psp_mul(step, func_089A8E8C(game, argument));
    const u32 byte98 = self->f98;
    const float f2 = self->f84, f4 = self->f80;
    float f5, f3;
    if (byte98 != 0u) {
        if (f4 < f2) {
            f5 = step;
            f3 = f2 + std::fabs(float(self->f94));
        } else {
            f5 = -step;
            f3 = f2 - std::fabs(float(self->f94));
        }
    } else if (f4 < f2) {
        f5 = -step;
        f3 = f4 - std::fabs(float(self->f90));
    } else {
        f5 = step;
        f3 = f4 + std::fabs(float(self->f90));
    }
    const u32 flags = self->f60;
    float f1 = self->f7C;
    if ((flags & 0x00080000u) == 0u) {
        f1 = f5 + f1;
        self->f7C = f1;
    }
    u32 s1 = 0u;
    const bool passed = f5 < 0.0f ? (f1 < f3) : (f3 < f1);
    if (passed) {
        self->f7C = f3;
        s1 = 1u;
        if (self->f99 != 0u) {
            self->f98 = byte98 ^ 1u;
            s1 = 0u;
        }
    }
    if ((flags & 0x00040000u) == 0u) {
        return 1u;
    }
    const float lo = f4 < f2 ? f4 : f2, hi = f4 < f2 ? f2 : f4;
    const auto clamp = [&](float value) {
        if (!(lo < value)) value = lo;
        if (!(value < hi)) value = hi;
        return value;
    };
    const float spread = self->f8C;
    if (spread == 0.0f || self->f9C == 0u) {
        func_08967538(game, self->f78, clamp(self->f7C));
    } else {
        const auto invoke = [&](u32 index, float value) {
            const Ptr<Object_08808D54> object = self->f9C;
            const u32 target = object->f0->f1B8;
            call_pointer(game, target, {object, index}, {clamp(value)});
        };
        const bool plus = f5 < 0.0f;
        invoke(0u, self->f7C);
        const auto shifted = [&]() { return plus ? self->f7C + std::fabs(float(self->f8C)) : self->f7C - std::fabs(float(self->f8C)); };
        invoke(1u, shifted());  // re-read after each call, like the asm
        invoke(2u, shifted());
        invoke(3u, self->f7C);
    }
    return s1;
}

GT_FUNCTION(0x089F6AE8u, func_089F6AE8, Word, (Game &game, u32 out, Ptr<Object_089F6AE8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089F60F0(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x089F6B94u, func_089F6B94, Void, (Game &game, u32 out, u32 source)) {
    func_08A0FD20(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089F6AE8(game, out, source);
}

GT_FUNCTION(0x089F6BD4u, func_089F6BD4, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A0FD20(game, self, 0x08CF6ED8u);
    }
    return func_089F6AE8(game, self, argument_value);
}

GT_FUNCTION(0x089F6C14u, func_089F6C14, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD30(game, a0, a1);
}

GT_FUNCTION(0x089F6C1Cu, func_089F6C1C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD30(game, a0, a1);
}

GT_FUNCTION(0x089F6C24u, func_089F6C24, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD20(game, a0, a1);
}

GT_FUNCTION(0x089F6C2Cu, func_089F6C2C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD20(game, a0, a1);
}

// With a positive argument count, builds a widget, reads up to two numbers and applies them to it.
GT_FUNCTION(0x089F6C34u, func_089F6C34, Void, (Game &game, u32, u32 a1, s32 count, Ptr<Object_089F6C34_3> arguments)) {
    const Frame frame(game, 0x40u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    func_089F6B94(game, holder, a1);
    const u32 text = frame.at(0x4u);
    func_08969244(game, text, address_of(arguments->f0));
    float first = 1.0f;
    if (count >= 2) {
        const Ptr<Object_089F6C34_object> object = arguments->f4;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089F6C34_table> table = object->f0;
        const float answer = call_pointer(game, table->f54, {object}).f0;
        first = answer;
    }
    float second = 0.0f;
    if (count >= 3) {
        const Ptr<Object_089F6C34_object_v2> object = arguments->f8;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089F6C34_table_v2> table = object->f0;
        const float answer_2 = call_pointer(game, table->f54, {object}).f0;
        second = answer_2;
    }
    u32 widget = word(game, frame.at(0u));
    if (widget == 0u) gt_core_null_object_check(game);
    func_089F6218(game, widget, word(game, frame.at(0x4u)));
    widget = word(game, frame.at(0u));
    if (widget == 0u) gt_core_null_object_check(game);
    Ptr<Object_089F6C34_widget>(widget)->f80 = first;
    widget = word(game, frame.at(0u));
    if (widget == 0u) gt_core_null_object_check(game);
    Ptr<Object_089F6C34_widget_v2>(widget)->f84 = second;
    widget = word(game, frame.at(0u));
    if (widget == 0u) gt_core_null_object_check(game);
    u32 table = Ptr<Object_089F6C34_widget_v3>(widget)->f0;
    call_pointer(game, Ptr<Object_089F6C34_table_v3>(table)->f1A8, {widget, 0u});
    widget = word(game, frame.at(0u));
    if (widget == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_089F6C34_widget_v4>(widget)->f0;
    call_pointer(game, Ptr<Object_089F6C34_table_v4>(table)->f1A0, {widget});
    widget = word(game, frame.at(0u));
    if (widget == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_089F6C34_widget_v5>(widget)->f0;
    call_pointer(game, Ptr<Object_089F6C34_table_v5>(table)->f1A8, {widget, 1u});
    gt_core_holder_destroy(game, text);
    gt_core_holder_destroy(game, holder);
}

GT_FUNCTION(0x089F6E50u, func_089F6E50, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_089F6128> object = func_08A5BC20(game, 0xA0u, 0x4u);
    func_089F61A0(game, object);
    put(game, frame.at(0u), object);
    func_08A0FD20(game, out, frame.at(0u));
}

GT_FUNCTION(0x089F6EA0u, func_089F6EA0, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089F6E50(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089F6EE0u, func_089F6EE0, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = word(game, 0x08D76F1Cu + 0x8u);
    func_08BE9B60(game, 0x08D76F1Cu, argument_value);
}

GT_FUNCTION(0x089F6F30u, func_089F6F30, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0896BF44> list = func_08C0C010(game);
    func_08BE9B60(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
    list->f4.fC.f0 = address_of(list->f4);
    list->f4.f10.f0 = 0u;
    list->f4.f8.f0 = address_of(list->f4);
    list->f4.f4.f0 = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089F7098u, func_089F7098, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C0C010(game);
    }
    func_089F6F74(game, object);
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
GT_FUNCTION(0x089F7540u, func_089F7540, Void, (Game &game, u32 self, Ptr<Object_089F7540_1> visitor)) {
    const Frame frame(game, 0x30u);
    const Ptr<Object_089F7540_table> table = visitor->f0;
    put(game, frame.at(0x8u), 0x08D74FD0u + 0xCu);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x4u), 0x08CCD9F0u);
    put(game, frame.at(0x10u), self + 0x80u);
    call_pointer(game, table->f8, {visitor, frame.at(0x4u), self + 0x80u, table});
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(game, frame.at(0x4u), 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, header);
}

GT_FUNCTION(0x089F7860u, func_089F7860, Word, (Game &game)) {
    return word(game, 0x08CF5AB0u);
}

GT_FUNCTION(0x089F786Cu, func_089F786C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF5AB0u, answer);
    return result;
}

GT_FUNCTION(0x089F7890u, func_089F7890, Word, (Game &game)) {
    put(game, 0x08CF5AB0u, 0u);
    return ((0x08CF5AB0u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089F789Cu, func_089F789C, Word, (Game &game)) {
    return func_089F7860(game);
}

// func_08B11A70 with other constants:
GT_FUNCTION(0x089F78A4u, func_089F78A4, Word, (Game &game, Ptr<Object_089F78A4> self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = func_08A105B8(game, pointer_cast<Object_08A105B8>(self));
    self->fB4 = 0u;
    return result;
}

GT_FUNCTION(0x089F78CCu, func_089F78CC, Word, (Game &game, Ptr<Object_089F78A4> self, Ptr<Object_089F78CC_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089F78CC_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089F78CC_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089F7908u, func_089F7908, Word, (Game &game, Ptr<Object_089F7908> self, Ptr<Object_089F7908_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089F7908_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089F7908_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089F7944u, func_089F7944, Word, (Game &game, u32 initialise, u32 priority)) {
    const Frame frame(game, 0x50u);
    if (initialise != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08A92114(game, 0x08CF5A9Cu, 0x08CA84B4u, 0xB8u, 0x089F786Cu, 0x089F9164u, 0x089F7890u);
    func_0897D534(game, 0x08CF5A8Cu, 0x08CA84B4u, 0x089F8B0Cu, 0x089F8AC8u);
    u32 first = word(game, 0x08C8DA88u);
    u32 second = word(game, 0x08C8DA88u + 0x4u);
    put(game, frame.at(0x20u), first);
    put(game, frame.at(0x24u), second);
    func_08C0C330(game, 0x08CF5AF8u, 0x08CA84CCu, frame.at(0x20u));
    first = word(game, 0x08C8DA80u);
    second = word(game, 0x08C8DA80u + 0x4u);
    put(game, frame.at(0x18u), first);
    put(game, frame.at(0x1Cu), second);
    func_08C0C330(game, 0x08CF5AE8u, 0x08CA84D8u, frame.at(0x18u));
    first = word(game, 0x08C8DA78u);
    second = word(game, 0x08C8DA78u + 0x4u);
    put(game, frame.at(0x10u), first);
    put(game, frame.at(0x14u), second);
    func_08C0C330(game, 0x08CF5AD8u, 0x08CA84E4u, frame.at(0x10u));
    func_0897D534(game, 0x08CF5A7Cu, 0x08CA84ECu, 0x089F8A68u, 0x089F8A24u);
    first = word(game, 0x08C8DA70u);
    second = word(game, 0x08C8DA70u + 0x4u);
    put(game, frame.at(0x8u), first);
    put(game, frame.at(0xCu), second);
    func_08C0C368(game, 0x08CF5AC8u, 0x08CA84CCu, frame.at(0x8u));
    first = word(game, 0x08C8DA68u);
    second = word(game, 0x08C8DA68u + 0x4u);
    put(game, frame.at(0u), first);
    put(game, frame.at(0x4u), second);
    return func_08C0C368(game, 0x08CF5AB8u, 0x08CA84D8u, frame.at(0u));
}

GT_FUNCTION(0x089F7B14u, func_089F7B14, Void, (Game &game, Ptr<Object_089F78A4> self, u32 a1)) {
    Frame frame(game, 0x40u);
    func_08A0FEC8(game, pointer_cast<Object_08A0FEC8>(self), a1);
    func_08A5D438(game, frame.at(0x4u));
    const Ptr<Object_089F7B14_object> object = func_08A0F8C8(game, pointer_cast<Object_08A0F8C8>(self));
    const Ptr<Object_089F7B14_table> table = object->f0;
    const Ptr<Object_08808D54> made = call_pointer(game, table->f24, {object}).v0;
    func_08A76724(game, frame.at(0x8u), self + 0x78u);
    func_08A7DA34(game, frame.at(0x0u), made, frame.at(0x4u), frame.at(0x8u));
    gt_core_holder_destroy(game, frame.at(0x0u));
    func_08A75A88(game, frame.at(0x8u));
    const Ptr<Object_089F7B14_result> result = word(game, frame.at(0x4u));
    if (result != 0u) {
        const Ptr<Object_089F7B14_resultTable> resultTable = result->f0;
        self->fB4 = call_pointer(game, resultTable->f24, {result}).v0;
    }
    gt_core_holder_destroy(game, frame.at(0x4u));
}

GT_FUNCTION(0x089F7D1Cu, func_089F7D1C, Word, (Game &game, Ptr<Object_089F7D1C> a0, u32 a1)) {
    return a0->fA8 + a1 * 64u + 0x20u;
}

GT_FUNCTION(0x089F7D30u, func_089F7D30, Word, (Game &game, Ptr<Object_089F7D30> a0, u32 a1)) {
    return a0->fA8 + a1 * 64u + 0x30u;
}

GT_FUNCTION(0x089F7E5Cu, func_089F7E5C, Void, (Game &game, Ptr<Object_089F7E5C> out, u32 source)) {
    func_089D8A60(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089F7DB0(game, out, source);
}

GT_FUNCTION(0x089F7E9Cu, func_089F7E9C, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_089D8A60(game, object, 0x08CF6ED8u);
    }
    return func_089F7DB0(game, object, argument_value);
}

GT_FUNCTION(0x089F7EDCu, func_089F7EDC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A70(game, a0, a1);
}

GT_FUNCTION(0x089F7EE4u, func_089F7EE4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A70(game, a0, a1);
}

GT_FUNCTION(0x089F7EECu, func_089F7EEC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A60(game, a0, a1);
}

GT_FUNCTION(0x089F7EF4u, func_089F7EF4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A60(game, a0, a1);
}

// func_089F7F64(self): blends the keyframes of an animation. self[0xB4] == 0 returns 0; func_089DA5C0(self, sp) == 0 (the blend factor t is the float at sp[0]) returns 0. The object at sp + 4 is filled by the slot 0x38 of self[0xB4]'s vtable (slot(sp + 4, self[0xB4], func_08A0F8C8(self))); s3 = func_089F7EFC(self), s5 = func_089F7CB4(self).
// With func_089FA8A0(s3) == 1 and func_089FA8A0(s5) == 1 (a single track): func_089FB168(sp + 4, 1), (1 - t) * P + t * Q for the four floats of func_089F9B54(s3, 0) = P and func_089F9B54(s5, 0) = Q go to sp[0x20..0x2C], sp[0x30] = -1 and by the mode self[0x7C] (== 1: add into / 2: multiply into / 0: copy to) func_089F9B34(sp + 4, 0). Otherwise (func_089FA8A0(sp + 4) == 4 skips the func_089FB168(sp + 4, 4)) the same for each of the four tracks i = 0..3 with (1 - t) * P_i + Q_i (Q is not scaled by t there, as the original does).
// The vtable slot 0x3C of self[0xB4] is then called with (self[0xB4], func_08A0F8C8(self), sp + 4) and func_089F9B74(sp + 4) ends it (v0 = its result).
GT_FUNCTION(0x089F7F64u, func_089F7F64, Void, (Game &game, Ptr<Object_089F78A4> self)) {
    Ptr<Object_089F7F64_answer> answer = 0u;
    Frame frame(game, 0x70u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    answer = self->fB4;
    if (answer == 0u) return;
    if (func_089DA5C0(game, pointer_cast<Object_089D83F4>(self), at(0u)) == 0u) return;
    Ptr<Object_089F7F64_answer> s0 = self->fB4;
    const Ptr<Object_089F9B34> s4 = at(4u);
    {
        const u32 slot = s0->f0->f38;
        const u32 arg = func_08A0F8C8(game, pointer_cast<Object_08A0F8C8>(self));
        call_address(game, slot, {s4, s0, arg});
    }
    const u32 s3 = func_089F7EFC(game, self);
    const u32 s5 = func_089F7CB4(game, self);
    const u32 tracks = func_089FA8A0(game, s3);
    // R op= sp[0x20..0x2C]: add (mode 1) or multiply (mode 2) the four floats of R.
    const auto combine = [&](u32 r, bool add) {
        for (u32 k = 0u; k != 0x10u; k += 4u) {
            const float a = float_at(game, r + k);
            const float b = float_at(game, at(0x20u + k));
            put_float(game, r + k, add ? a + b : hot::psp_mul(a, b));
        }
    };
    bool single = false;
    u32 s1 = 0u;
    if (tracks == 1u) {
        s1 = func_089FA8A0(game, s5);
        single = (s1 == tracks);
    }
    if (single) {
        func_089FB168(game, s4, 1u);
        const Ptr<Vector4> p = func_089F9B54(game, s3, 0u);
        float f20 = 1.0f - float_at(game, at(0u));
        float f23 = p->w;
        float f21 = p->x;
        const float f0p = p->z;
        float f22 = p->y;
        f23 = hot::psp_mul(f20, f23);
        f21 = hot::psp_mul(f20, f21);
        f22 = hot::psp_mul(f20, f22);
        const Ptr<Vector4> q = func_089F9B54(game, s5, 0u);
        f20 = hot::psp_mul(f20, f0p);
        const float f1 = q->w;
        const float f2 = q->x;
        const float f3 = q->y;
        const float f4 = q->z;
        const float f0 = float_at(game, at(0u));
        const u32 mode = self->f7C;
        f23 = f23 + hot::psp_mul(f0, f1);
        f21 = f21 + hot::psp_mul(f0, f2);
        f22 = f22 + hot::psp_mul(f0, f3);
        f20 = f20 + hot::psp_mul(f0, f4);
        put_float(game, at(0x2Cu), f23);
        put_float(game, at(0x20u), f21);
        put_float(game, at(0x24u), f22);
        put_float(game, at(0x28u), f20);
        put(game, at(0x30u), 0xFFFFFFFFu);
        if (mode == s1) {
            combine(func_089F9B34(game, s4, 0u), true);
        } else if (mode == 2u) {
            combine(func_089F9B34(game, s4, 0u), false);
        } else if (mode == 0u) {
            const Ptr<Object_089F7F64_r> r = func_089F9B34(game, s4, 0u);
            if (r != at(0x20u)) {
                func_089641C4(game, r, at(0x20u));
                r->f10 = word(game, at(0x30u));
            }
        }
    } else {
        u32 probe = func_089FA8A0(game, pointer_cast<Object_089FA8A0>(s4));
        if (probe != 4u) (void)func_089FB168(game, s4, 4u);
        const u32 s6 = at(0x20u);
        for (s1 = 0u; s1 != 4u; ++s1) {
            const Ptr<Vector4> p = func_089F9B54(game, s3, s1);
            float f20 = 1.0f - float_at(game, at(0u));
            float f23 = p->w;
            float f21 = p->x;
            const float f0p = p->z;
            float f22 = p->y;
            f23 = hot::psp_mul(f20, f23);
            f21 = hot::psp_mul(f20, f21);
            f22 = hot::psp_mul(f20, f22);
            const Ptr<Vector4> q = func_089F9B54(game, s5, s1);
            f20 = hot::psp_mul(f20, f0p);
            const float f3 = q->w;
            const float f0 = q->x;
            const float f1 = q->y;
            const float f2 = q->z;
            f21 = f21 + f0;
            f22 = f22 + f1;
            f20 = f20 + f2;
            f23 = f23 + f3;
            const u32 mode = self->f7C;
            put_float(game, at(0x20u), f21);
            put_float(game, at(0x24u), f22);
            put_float(game, at(0x28u), f20);
            put_float(game, at(0x2Cu), f23);
            put(game, at(0x30u), 0xFFFFFFFFu);
            if (mode == 1u) {
                combine(func_089F9B34(game, s4, s1), true);
            } else if (mode == 2u) {
                combine(func_089F9B34(game, s4, s1), false);
            } else if (mode == 0u) {
                const Ptr<Object_089F7F64_r_v2> r = func_089F9B34(game, s4, s1);
                if (r != s6) {
                    func_089641C4(game, r, s6);
                    r->f10 = word(game, at(0x30u));
                }
            }
        }
    }
    s0 = self->fB4;
    {
        const u32 slot = s0->f0->f3C;
        const u32 arg = func_08A0F8C8(game, pointer_cast<Object_08A0F8C8>(self));
        call_address(game, slot, {s0, arg, s4});
    }
    func_089F9B74(game, s4);
}

} // namespace gt::game
