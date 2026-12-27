// Functions from 08A44000 on, in address order.
#include "gt/types/0885.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A44280u, func_08A44280, Word, (Game &game, Ptr<Object_08A43CD4> self)) {
    self->f0 = 0x08CD0E60u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A44290u, func_08A44290, Word, (Game &game, Ptr<Object_08A43CD4> self)) {
    self->f0 = 0x08CD0E60u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A442A0u, func_08A442A0, Void, (Game &game, Ptr<Object_08A43CD4> self)) {
    self->f0 = 0x08CD0E60u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A443E0u, func_08A443E0, Word, (Game &game)) {
    return word(game, 0x08CF68B0u);
}

GT_FUNCTION(0x08A443ECu, func_08A443EC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF68B0u, answer);
    return result;
}

GT_FUNCTION(0x08A44410u, func_08A44410, Word, (Game &game)) {
    put(game, 0x08CF68B0u, 0u);
    return ((0x08CF68B0u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A4441Cu, func_08A4441C, Word, (Game &game)) {
    return func_08A443E0(game);
}

// func_08A44460 with other constants:
GT_FUNCTION(0x08A44424u, func_08A44424, Word, (Game &game, Ptr<Object_08A44424> self)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f0 = 0x08CBE340u;
    }
    self->f1C = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    return 0x08CBE340u;
}

GT_FUNCTION(0x08A44460u, func_08A44460, Void, (Game &game, Ptr<Object_08A44424> self)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f0 = 0x08CBE340u;
    }
    self->f1C = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
}

// 0x08A4449C (a0 = self, a1 / a2 = words, a3 = a byte): 0x08A76ACC(self, a1, a2, a3); self+0x1C = a3 & 0xFF,
// self+0 = vtable 0x08CBE340, +0x14 = a1, +0x18 = a2. v0 = the vtable (the earlier draft left the base's 0x08CD3C58).
GT_FUNCTION(0x08A4449Cu, func_08A4449C, Word, (Game &game, Ptr<Object_08A44424> self, Ptr<Object_0880D054_2> a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f1C = a3 & 0xFFu;
    self->f0 = 0x08CBE340u;
    self->f14 = a1;
    self->f18 = a2;
    return 0x08CBE340u;
}

// 0x08A444FC: 0x08A76ACC(self), then the 0x08CBE340 vtable is installed (left in v0), self+0x14 = second, self+0x18 = third and the
// byte at self+0x1C = masked.
GT_FUNCTION(0x08A444FCu, func_08A444FC, Void, (Game &game, Ptr<Object_08A44424> self, Ptr<Object_0880D054_2> second, u32 third, u32 a3)) {
    Frame frame(game, 0x20u);
    const u32 masked = a3 & 0xFFu;  // the asm's a3
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBE340u;
    self->f1C = masked;
    self->f14 = second;
    self->f18 = third;
}

GT_FUNCTION(0x08A44598u, func_08A44598, Void, (Game &game, Ptr<Object_08A44424> self, Ptr<Object_0880D054_2> a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    func_08A4455C(game, self);
    self->f1C = a3 & 0xFFu;
    self->f14 = a1;
    self->f18 = a2;
}

GT_FUNCTION(0x08A445ECu, func_08A445EC, Word, (Game &game, Ptr<Object_08A44424> self)) {
    return self->f18;
}

// Address of byte `a1` of the buffer at +0x14, or 0 past its size at +0x18.
GT_FUNCTION(0x08A445F4u, func_08A445F4, Word, (Game &game, Ptr<Object_08A44424> self, u32 index)) {
    u32 address = 0u;
    if (index < self->f18) address = self->f14 + index;
    return address;
}

GT_FUNCTION(0x08A446B4u, func_08A446B4, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF689Cu, 0x08CADDFCu, 0x20u, 0x08A443ECu, 0x08A45324u, 0x08A44410u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A44734u, func_08A44734, Word, (Game &game, u32 self, Ptr<Object_08A44734_1> arg)) {
    Frame frame(game, 0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A4441C(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A447A0u, func_08A447A0, Void, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A447A0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08A4441C(game);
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

GT_FUNCTION(0x08A44958u, func_08A44958, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A44960u, func_08A44960, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A44968u, func_08A44968, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A44970u, func_08A44970, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A44978u, func_08A44978, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A447A0(game, out, source);
}

GT_FUNCTION(0x08A449B8u, func_08A449B8, Void, (Game &game, Ptr<Object_08808608> self, u32 second)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    func_08A447A0(game, self, second);
}

GT_FUNCTION(0x08A44C28u, func_08A44C28, Word, (Game &game, Ptr<Object_08A44424> out, Ptr<Object_08A44C28_1> source)) {
    Frame frame(game, 0x20u);
    const Ptr<u8> handle = source->f14;
    if (handle == 0u) out->f0 = 0x08D74FDCu;
    else func_08C00AD4(game, out, handle, source->f18, frame.at(0x0u));
    return out;
}

// 0x08A44C7C (size 0x20): func_08A44460, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A44C7Cu, func_08A44C7C, Word, (Game &game, Ptr<Object_08808608> container)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A44424> object = func_08A5BC20(game, 0x20u, 4u);
    func_08A44460(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

// A new 0x20-byte object (func_08A5BC20(0x20, 4), constructed by func_08A44460) handed to func_08A76AB4(self, &it).
GT_FUNCTION(0x08A44CCCu, func_08A44CCC, Void, (Game &game, Ptr<Object_08808608> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A44424> object = func_08A5BC20(game, 0x20u, 4u);
    func_08A44460(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, self, frame.at(0u));
}

// 0x08A44D1C (a0 = this, a1, a2, a3 & 0xFF): a 0x20-byte record from 0x08A5BC20, filled by 0x08A444FC, then 0x08A76AB4 with the
// record in the stack word.
GT_FUNCTION(0x08A44D1Cu, func_08A44D1C, Word, (Game &game, Ptr<Object_08808608> object, Ptr<Object_0880D054_2> a1, u32 a2, u32 a3_given)) {
    const u32 a3 = a3_given & 0xFFu;
    Frame frame(game, 0x30u);
    const Ptr<Object_08A44424> record = func_08A5BC20(game, 0x20u, 4u);
    func_08A444FC(game, record, a1, a2, a3);
    put(game, frame.at(0), record);
    return func_08A76AB4(game, object, frame.at(0));
}

// func_08A44D9C(this, a, b, flag): a new 32-byte object (func_08A5BC20) constructed by func_08A444FC(object, a, b, flag), handed in a local
// holder to func_08A76AB4(this, &holder).
GT_FUNCTION(0x08A44D9Cu, func_08A44D9C, Void, (Game &game, Ptr<Object_08808608> self, Ptr<Object_0880D054_2> a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08A44424> object = func_08A5BC20(game, 32u, 4u);
    (void)func_08A444FC(game, object, a1, a2, a3 & 255u);
    put(game, frame.at(0u), object);
    (void)func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A4509Cu, func_08A4509C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A44CCC(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A45110u, func_08A45110, Word, (Game &game, Ptr<Object_08A44424> self)) {
    self->f0 = 0x08CBE340u;
    {
        Frame frame(game, 0x10u);
        func_08A4455C(game, self);
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// func_08A45144(this): deleting destructor — vtable 0x08CBE340, func_08A4455C, base func_08A780B0, 32 bytes.
GT_FUNCTION(0x08A45144u, func_08A45144, Void, (Game &game, Ptr<Object_08A44424> self)) {
    self->f0 = 0x08CBE340u;
    {
        Frame frame(game, 0x10u);
        (void)func_08A4455C(game, self);
        (void)func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    }
    func_08A5BC54(game, self);
}

// func_08A467F0(holder = a0): the list build with message 0x08CAE464 and the 4 entries at 0x08CDF018. Written out
// here, not through build_list: the asm reports a null list or a null holder with 0x08CAE370 (not the message), and
// build_list (shared with func_08A4646C / func_08A46598) reports the message.
GT_FUNCTION(0x08A467F0u, func_08A467F0, Word, (Game &game, Ptr<Object_08A467F0> holder)) {
    constexpr u32 kMessage = 0x08CAE464u;
    constexpr u32 kTable = 0x08CDF018u;
    constexpr u32 kTableEnd = 0x08CDF038u;
    Frame frame(game, 0x40u);
    func_08A69B3C(game, frame.at(0u), kMessage);
    const Ptr<Object_08A7D4E4> object = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, object, frame.at(0u));
    put(game, frame.at(4u), object);
    func_08A76AB4(game, frame.at(0xCu), frame.at(4u));
    func_08A69D68(game, frame.at(0u));
    Ptr<Object_08A467F0_entry> entry = kTable;
    do {
        const Ptr<Object_08808D54> list = word(game, frame.at(0xCu));
        if (list == 0u) (void)gt_core_null_object_check(game);
        const Ptr<u8> name = entry->f0;
        const u32 argument_value = entry->f4;
        adhoc_new_integer_object(game, frame.at(8u), argument_value);
        func_08B86E98(game, list, name, frame.at(8u));
        gt_core_holder_destroy(game, frame.at(8u));
        ++entry;
    } while (entry != kTableEnd);
    const Ptr<Object_08808D54> member = holder->f0;
    if (member == 0u) (void)gt_core_null_object_check(game);
    func_08A7CE50(game, member, frame.at(0xCu));
    return gt_core_holder_destroy(game, frame.at(0xCu));
}

// func_08A47388(this): func_08B86FB0(the object *this, 0x08CAEB9C, 0x08A47638) (tail call; func_08A5BB7C(message)
// when the object is null).
GT_FUNCTION(0x08A47388u, func_08A47388, Void, (Game &game, Ptr<Object_08858E20> a0)) {
    const Ptr<Object_08808D54> object = a0->f0;
    if (object == 0u) {
        Frame frame(game, 0x10u);
        (void)gt_core_null_object_check(game);
    }
    func_08B86FB0(game, object, 0x08CAEB9Cu, 0x08A47638u);
}

} // namespace gt::game
