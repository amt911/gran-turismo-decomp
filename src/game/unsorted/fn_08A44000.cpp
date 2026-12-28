// Functions from 08A44000 on, in address order.
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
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
    self->f0 = methods_08CD0E60;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A44290u, func_08A44290, Word, (Game &game, Ptr<Object_08A43CD4> self)) {
    self->f0 = methods_08CD0E60;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A442A0u, func_08A442A0, Void, (Game &game, Ptr<Object_08A43CD4> self)) {
    self->f0 = methods_08CD0E60;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A443E0u, func_08A443E0, Word, (Game &game)) {
    return g_08CF68B0;
}

GT_FUNCTION(0x08A443ECu, func_08A443EC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF68B0 = answer;
    return result;
}

GT_FUNCTION(0x08A44410u, func_08A44410, Word, (Game &game)) {
    g_08CF68B0 = 0u;
    return ((data_08CFE8B0) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A4441Cu, func_08A4441C, Word, (Game &game)) {
    return func_08A443E0(game);
}

// func_08A44460 with other constants:
GT_FUNCTION(0x08A44424u, func_08A44424, Word, (Game &game, Ptr<Object_08A44424> self)) {
    GT_FRAME(0x10u);
    {
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f0 = pointer_cast<Object_0880D054_2>(methods_08CBE340);
    }
    self->f1C = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    return methods_08CBE340;
}

GT_FUNCTION(0x08A44460u, func_08A44460, Void, (Game &game, Ptr<Object_08A44424> self)) {
    GT_FRAME(0x10u);
    {
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f0 = pointer_cast<Object_0880D054_2>(methods_08CBE340);
    }
    self->f1C = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
}

// 0x08A4449C (a0 = self, a1 / a2 = words, a3 = a byte): 0x08A76ACC(self, a1, a2, a3); self+0x1C = a3 & 0xFF,
// self+0 = vtable 0x08CBE340, +0x14 = a1, +0x18 = a2. v0 = the vtable (the earlier draft left the base's 0x08CD3C58).
GT_FUNCTION(0x08A4449Cu, func_08A4449C, Word, (Game &game, Ptr<Object_08A44424> self, Ptr<Object_0880D054_2> a1, u32 a2, u32 a3)) {
    GT_FRAME(0x20u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f1C = a3 & 0xFFu;
    self->f0 = pointer_cast<Object_0880D054_2>(methods_08CBE340);
    self->f14 = a1;
    self->f18 = a2;
    return methods_08CBE340;
}

// 0x08A444FC: 0x08A76ACC(self), then the 0x08CBE340 vtable is installed (left in v0), self+0x14 = second, self+0x18 = third and the
// byte at self+0x1C = masked.
GT_FUNCTION(0x08A444FCu, func_08A444FC, Void, (Game &game, Ptr<Object_08A44424> self, Ptr<Object_0880D054_2> second, u32 third, u32 a3)) {
    GT_FRAME(0x20u);
    const u32 masked = a3 & 0xFFu;  // the asm's a3
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = pointer_cast<Object_0880D054_2>(methods_08CBE340);
    self->f1C = masked;
    self->f14 = second;
    self->f18 = third;
}

GT_FUNCTION(0x08A44598u, func_08A44598, Void, (Game &game, Ptr<Object_08A44424> self, Ptr<Object_0880D054_2> a1, u32 a2, u32 a3)) {
    GT_FRAME(0x20u);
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
        return func_08A92114(game, &g_08CF689C, text_08CADDFC, 0x20u, 0x08A443ECu, 0x08A45324u, 0x08A44410u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A44734u, func_08A44734, Word, (Game &game, u32 self, Ptr<Object_08A44734_1> arg)) {
    GT_FRAME(0x10u);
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

GT_FUNCTION(0x08A447A0u, func_08A447A0, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A447A0_1> source)) {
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
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    func_08A76AA0(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A44958u, func_08A44958, Word, (Game &game, Ptr<u32> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A44960u, func_08A44960, Void, (Game &game, Ptr<u32> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A44968u, func_08A44968, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A44970u, func_08A44970, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A44978u, func_08A44978, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A447A0(game, out, source);
}

GT_FUNCTION(0x08A449B8u, func_08A449B8, Void, (Game &game, Ptr<u32> self, u32 second)) {
    {
        GT_FRAME(0x10u);
        func_08A76AB4(game, self, &g_08CF6ED8);
    }
    func_08A447A0(game, self, second);
}

GT_FUNCTION(0x08A44C28u, func_08A44C28, Word, (Game &game, Ptr<Object_08A44424> out, Ptr<Object_08A44C28_1> source)) {
    GT_FRAME(0x20u);
    const u32 handle = source->f14;
    if (handle == 0u) out->f0 = pointer_cast<Object_0880D054_2>(&g_08D74FDC);
    else func_08C00AD4(game, out, handle, source->f18, frame.at(0x0u));
    return out;
}

// 0x08A44C7C (size 0x20): func_08A44460, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A44C7Cu, func_08A44C7C, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A44424> object = func_08A5BC20(game, 0x20u, 4u);
    func_08A44460(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

// A new 0x20-byte object (func_08A5BC20(0x20, 4), constructed by func_08A44460) handed to func_08A76AB4(self, &it).
GT_FUNCTION(0x08A44CCCu, func_08A44CCC, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A44424> object = func_08A5BC20(game, 0x20u, 4u);
    func_08A44460(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, self, frame.at(0u));
}

// 0x08A44D1C (a0 = this, a1, a2, a3 & 0xFF): a 0x20-byte record from 0x08A5BC20, filled by 0x08A444FC, then 0x08A76AB4 with the
// record in the stack word.
GT_FUNCTION(0x08A44D1Cu, func_08A44D1C, Word, (Game &game, Ptr<u32> object, Ptr<Object_0880D054_2> a1, u32 a2, u32 a3_given)) {
    const u32 a3 = a3_given & 0xFFu;
    GT_FRAME(0x30u);
    const Ptr<Object_08A44424> record = func_08A5BC20(game, 0x20u, 4u);
    func_08A444FC(game, record, a1, a2, a3);
    put(game, frame.at(0), record);
    return func_08A76AB4(game, object, frame.at(0));
}

// func_08A44D9C(this, a, b, flag): a new 32-byte object (func_08A5BC20) constructed by func_08A444FC(object, a, b, flag), handed in a local
// holder to func_08A76AB4(this, &holder).
GT_FUNCTION(0x08A44D9Cu, func_08A44D9C, Void, (Game &game, Ptr<u32> self, Ptr<Object_0880D054_2> a1, u32 a2, u32 a3)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A44424> object = func_08A5BC20(game, 32u, 4u);
    (void)func_08A444FC(game, object, a1, a2, a3 & 255u);
    put(game, frame.at(0u), object);
    (void)func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A4509Cu, func_08A4509C, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    func_08A44CCC(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A45110u, func_08A45110, Word, (Game &game, Ptr<Object_08A44424> self)) {
    self->f0 = pointer_cast<Object_0880D054_2>(methods_08CBE340);
    {
        GT_FRAME(0x10u);
        func_08A4455C(game, self);
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// func_08A45144(this): deleting destructor — vtable 0x08CBE340, func_08A4455C, base func_08A780B0, 32 bytes.
GT_FUNCTION(0x08A45144u, func_08A45144, Void, (Game &game, Ptr<Object_08A44424> self)) {
    self->f0 = pointer_cast<Object_0880D054_2>(methods_08CBE340);
    {
        GT_FRAME(0x10u);
        (void)func_08A4455C(game, self);
        (void)func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    }
    func_08A5BC54(game, self);
}

// func_08A467F0(holder = a0): the list build with message 0x08CAE464 and the 4 entries at 0x08CDF018. Written out
// here, not through build_list: the asm reports a null list or a null holder with 0x08CAE370 (not the message), and
// build_list (shared with func_08A4646C / func_08A46598) reports the message.
GT_FUNCTION(0x08A467F0u, func_08A467F0, Word, (Game &game, Ptr<Object_08A467F0> holder)) {
    constexpr u32 kMessage = text_08CAE464;
    constexpr u32 kTable = data_08CDF018;
    constexpr u32 kTableEnd = data_08CDF038;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    func_08A69B3C(game, &local_0, kMessage);
    const Ptr<Object_08A7D4E4> object = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, object, &local_0.f0);
    local_4 = object;
    func_08A76AB4(game, &local_C, address_of(local_4));
    func_08A69D68(game, &local_0.f0);
    Ptr<Object_08A467F0_entry> entry = kTable;
    do {
        const Ptr<Object_08808D54> list = local_C;
        if (list == 0u) (void)gt_core_null_object_check(game);
        const u32 name = entry->f0;
        const u32 argument_value = entry->f4;
        adhoc_new_integer_object(game, address_of(local_8), argument_value);
        func_08B86E98(game, list, name, &local_8);
        gt_core_holder_destroy(game, &local_8);
        ++entry;
    } while (entry != kTableEnd);
    const Ptr<Object_08808D54> member = holder->f0;
    if (member == 0u) (void)gt_core_null_object_check(game);
    func_08A7CE50(game, member, pointer_cast<Object_08A7CE50_1>(&local_C));
    return gt_core_holder_destroy(game, &local_C);
}

// func_08A47388(this): func_08B86FB0(the object *this, 0x08CAEB9C, 0x08A47638) (tail call; func_08A5BB7C(message)
// when the object is null).
GT_FUNCTION(0x08A47388u, func_08A47388, Void, (Game &game, Ptr<Object_08858E20> a0)) {
    const Ptr<Object_08808D54> object = a0->f0;
    if (object == 0u) {
        GT_FRAME(0x10u);
        (void)gt_core_null_object_check(game);
    }
    func_08B86FB0(game, object, text_08CAEB9C, 0x08A47638u);
}

} // namespace gt::game
