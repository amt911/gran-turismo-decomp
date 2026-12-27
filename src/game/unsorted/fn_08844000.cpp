// Functions from 08844000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Constructor: vtable 0x08CBD898u at +0; a member of 0x88u bytes from 0x08B62344, built by 0x088D441Cu, at +0x14u.
// Its function-local static at 0x08D75198u (guard byte 0x08D75190u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEC08u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08844238u, func_08844238, Void, (Game &game, Ptr<Object_08843B00> self)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->f0 = 0x08CBD898u;
    const Ptr<Object_088D43A8> member = static_cast<u32>(func_08B62344(game, 0x88u));
    func_088D441C(game, member);
    self->f14.f0 = member;
    const Ptr<Object_08844238_handle> handle = address_of(self->f14);
    const Ptr<s8> guard = 0x08D75190u;
    const Ptr<u32> object = 0x08D75198u;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(func_08B6441C(game, guard));
        if (acquired != 0u) {
            *object = 0x08CBEC08u;
            func_08B64494(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x088442E8u, func_088442E8, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08843B00> object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_08844238(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08844338u, func_08844338, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_088442E8(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08844378u, func_08844378, Word, (Game &game, Ptr<Object_08808608> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08843B00> block = func_08A5BC20(game, 0x1Cu, 4u);
    func_08844238(game, block);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x088445F0u, func_088445F0, Word, (Game &game)) {
    return word(game, 0x08CE2C70u);
}

GT_FUNCTION(0x088445FCu, func_088445FC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CE2C70u, answer);
    return result;
}

GT_FUNCTION(0x08844620u, func_08844620, Word, (Game &game)) {
    put(game, 0x08CE2C70u, 0u);
    return ((0x08CE2C70u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x0884462Cu, func_0884462C, Word, (Game &game)) {
    return func_088445F0(game);
}

GT_FUNCTION(0x08844634u, func_08844634, Word, (Game &game, Ptr<Object_08844634> self)) {
    return self->f14;
}

GT_FUNCTION(0x0884463Cu, MGadgetCondition_initialize, Void, (Game &)) {
}

GT_FUNCTION(0x08844644u, MGadgetCondition_finalize, Void, (Game &)) {
}

GT_FUNCTION(0x0884464Cu, func_0884464C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CE2C5Cu, 0x08C9C910u, 0x1Cu, 0x088445FCu, 0x08845090u, 0x08844620u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x088446A8u, func_088446A8, Word, (Game &game, Ptr<Object_088446A8> self)) {
    return self->f14;
}

GT_FUNCTION(0x088446B0u, func_088446B0, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x088446B8u, func_088446B8, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x088446C0u, func_088446C0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x088446C8u, func_088446C8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x088446D0u, func_088446D0, Word, (Game &game, u32 out, Ptr<Object_088446D0_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_0884462C(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x0884473Cu, func_0884473C, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_0884473C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_0884462C(game);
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

GT_FUNCTION(0x088447E8u, func_088447E8, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_0884473C(game, out, source);
}

GT_FUNCTION(0x088448E4u, func_088448E4, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_0884473C(game, self, argument_value);
}

// 0x08844EF0 (a0 = an object): fills a string holder on the frame with 0x08B85EB8(holder, 0x08C9C948, frame + 1), runs the
// object's vtable slot 0x108 on it (the slot is read before that call), releases the holder's buffer unless it is the shared
// empty one (0x08D74FD0; 0x08B60804 / 0x08B8542C), replaces the object's word at +0x38 with the object 0x08A76A94 returns
// (0x08A5BA08 takes a reference to the new one, 0x08A5B930 drops the old) and registers one property (0x08B8850C) and eight
// handlers (0x08B87108) on it. v0 = the last call's.
GT_FUNCTION(0x08844EF0u, func_08844EF0, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    const u32 target = self->f0->f108;
    func_08B85EB8(game, frame.at(4), 0x08C9C948u, frame.at(1));
    call_pointer(game, target, {self, frame.at(4)});
    const u32 text = word(game, frame.at(4));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 count = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (!(count > 0)) func_08B8542C(game, header);
    }
    const Ptr<Object_08808D54> created = func_08A76A94(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, created);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08845494u);
    func_08B87108(game, self, 0x08C9C9A0u, 0x0884463Cu);
    func_08B87108(game, self, 0x08C9C9ACu, 0x08844644u);
    func_08B87108(game, self, 0x08C9C9B8u, 0x08844924u);
    func_08B87108(game, self, 0x08C9C9C0u, 0x08844C88u);
    func_08B87108(game, self, 0x08C9C9CCu, 0x08844D1Cu);
    func_08B87108(game, self, 0x08C9C9D4u, 0x08844828u);
    func_08B87108(game, self, 0x08C9C9E0u, 0x088451C0u);
    return func_08B87108(game, self, 0x08C9C9F8u, 0x0884509Cu);
}

// Looks up an object's name in a table and copies the resulting string into the output.
GT_FUNCTION(0x0884509Cu, MGadgetCondition_getGadgetNameFromDBID, Void, (Game &game, u32 output, u32 a1, s32 count, Ptr<Object_0884509C_3> holder)) {
    Frame frame(game, 0x30u);
    if (count <= 0) return;
    const u32 guard = frame.at(0xCu);
    func_088447E8(game, guard, a1);
    const Ptr<Object_08844634> table = word(game, guard);
    if (table == 0u) gt_core_null_object_check(game);
    const u32 entry = func_08844634(game, table);
    gt_core_holder_destroy(game, guard);
    const Ptr<Object_0884509C_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 name = call_pointer(game, object->f0->f3C, {object}).v0;
    const u32 source = frame.at(4u);
    const u32 copy = frame.at(8u);
    const Ptr<u8> found = func_08893B80(game, entry, name);
    func_08B85EB8(game, source, found, frame.at(1u));
    func_08A6D2D4(game, copy, source);
    const u32 value = word(game, copy);
    if (output != copy) gt_core_holder_reset(game, output, value);
    gt_core_holder_destroy(game, copy);
    const u32 data = word(game, source);
    const u32 rep = data - 0xCu;
    if (rep == 0x08D74FD0u) {
        return;
    }
    const s32 refs = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
    if (refs <= 0) func_08B8542C(game, rep);
}

// Constructor: vtable 0x08CBD788u at +0; a member of 0x8u bytes from 0x08B62344, built by 0x08893F7Cu, at +0x14u.
// Its function-local static at 0x08D751A8u (guard byte 0x08D751A0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEC38u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08845394u, func_08845394, Void, (Game &game, Ptr<Object_08844BB8> self)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->f0 = 0x08CBD788u;
    const u32 member = static_cast<u32>(func_08B62344(game, 0x8u));
    func_08893F7C(game, member);
    self->f14.f0 = member;
    const Ptr<Object_08845394_handle> handle = address_of(self->f14);
    const Ptr<s8> guard = 0x08D751A0u;
    const Ptr<u32> object = 0x08D751A8u;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(func_08B6441C(game, guard));
        if (acquired != 0u) {
            *object = 0x08CBEC38u;
            func_08B64494(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x08845444u, func_08845444, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08844BB8> object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_08845394(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08845494u, func_08845494, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08845444(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x088454D4u, func_088454D4, Word, (Game &game, Ptr<Object_08808608> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08844BB8> block = func_08A5BC20(game, 0x1Cu, 4u);
    func_08845394(game, block);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08845754u, func_08845754, Word, (Game &game)) {
    return word(game, 0x08CE2C8Cu);
}

GT_FUNCTION(0x08845760u, func_08845760, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CE2C8Cu, answer);
    return result;
}

GT_FUNCTION(0x08845784u, func_08845784, Word, (Game &game)) {
    put(game, 0x08CE2C8Cu, 0u);
    return ((0x08CE2C8Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08845790u, func_08845790, Word, (Game &game)) {
    return func_08845754(game);
}

GT_FUNCTION(0x08845798u, func_08845798, Word, (Game &game, Ptr<Object_08845798> self)) {
    return self->f14;
}

GT_FUNCTION(0x088457A0u, func_088457A0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CE2C78u, 0x08C9CA5Cu, 0x1Cu, 0x08845760u, 0x08846070u, 0x08845784u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x088457FCu, func_088457FC, Word, (Game &game, Ptr<Object_088457FC> self)) {
    return self->f14;
}

GT_FUNCTION(0x08845804u, func_08845804, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x0884580Cu, func_0884580C, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08845814u, func_08845814, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x0884581Cu, func_0884581C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08845824u, func_08845824, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08845824_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08845790(game);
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

GT_FUNCTION(0x088458D0u, func_088458D0, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08845824(game, out, source);
}

GT_FUNCTION(0x088459CCu, func_088459CC, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08845824(game, self, argument_value);
}

// Constructor: vtable 0x08CBD678u at +0; a member of 0x8u bytes from 0x08B62344, built by 0x08894444u, at +0x14u.
// Its function-local static at 0x08D751B8u (guard byte 0x08D751B0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBED68u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08846134u, func_08846134, Void, (Game &game, Ptr<Object_08845A78> self)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->f0 = 0x08CBD678u;
    const Ptr<Object_08894574> member = static_cast<u32>(func_08B62344(game, 0x8u));
    func_08894444(game, pointer_cast<Object_08890448_1>(member));
    self->f14.f0 = member;
    const Ptr<Object_08846134_handle> handle = address_of(self->f14);
    const Ptr<s8> guard = 0x08D751B0u;
    const Ptr<u32> object = 0x08D751B8u;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(func_08B6441C(game, guard));
        if (acquired != 0u) {
            *object = 0x08CBED68u;
            func_08B64494(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x088461E4u, func_088461E4, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08845A78> object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_08846134(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08846234u, func_08846234, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_088461E4(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08846274u, func_08846274, Word, (Game &game, Ptr<Object_08808608> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08845A78> block = func_08A5BC20(game, 0x1Cu, 4u);
    func_08846134(game, block);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

// func_0884642C / func_08A951B8(this, x[, y]): a new 28 / 36-byte object (func_08A5BC20(n, 4)) constructed by func_08846374 /
// func_08A94564, handed in a local holder to func_08A76AB4(this, &holder).
GT_FUNCTION(0x0884642Cu, func_0884642C, Void, (Game &game, Ptr<Object_08808608> self, Ptr<Object_08846374_1> x)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08845A78> object = func_08A5BC20(game, 28u, 4u);
    (void)func_08846374(game, object, x);
    put(game, frame.at(0u), object);
    (void)func_08A76AB4(game, self, frame.at(0u));
}

// func_088467D4(out, owner, set, value): a script property of the game condition (literal "MGameCondition"): a record of
// a kind and three integers, func_08894100 (read) / func_0889410C (write) of func_08845798 on func_088458D0's
// object. Reading (`set` 0) builds [kind, [v1, v2, v3]] (func_08A98C1C arrays of func_08A85B1C integers; the inner
// array only for kinds 1-4) into `out`. Writing takes the array `value` (func_08A98674): the kind from its element 0
// and, for kinds 1-4 and a non-empty element 1, up to three integers from element 1 through slot 0x3C of each.
GT_FUNCTION(0x088467D4u, func_088467D4, Word, (Game &game, u32 out, u32 owner, u32 set, Ptr<Object_0881E0AC_3> value)) {
    Frame frame(game, 0x70u);
    const auto checked = [&](u32 object, u32 message) {
        if (object == 0u) (void)gt_core_null_object_check(game);
        return object;
    };
    const auto condition = [&](Ptr<Object_08808608> holder) {
        const Ptr<Object_08845798> object = checked(holder->f0[0u], 0x08C9CA90u);
        const u32 result = func_08845798(game, object);
        gt_core_holder_destroy(game, holder);
        return result;
    };
    // array element `slot` = an integer value of `number`, built in the temporary at `temp`
    const auto store_int = [&](u32 slot, u32 number, Ptr<Object_08808608> temp) {
        adhoc_new_integer_object(game, temp, number);
        if (slot != temp) (void)gt_core_holder_reset(game, slot, temp->f0[0u]);
        gt_core_holder_destroy(game, temp);
    };
    if (set == 0u) {
        func_088458D0(game, frame.at(0x38u), owner);
        const Ptr<Object_08894100> source = condition(frame.at(0x38u));
        const u32 outer = frame.at(0x40u);
        const Ptr<Object_08894100_result> record = func_08894100(game, source);
        func_08A98C1C(game, outer, 2u);
        store_int(word(game, word(game, outer) + 0x14u), record->f0, frame.at(0x34u));
        const u32 kind = record->f0;
        if (kind - 1u < 4u) {
            static constexpr u32 kTemps[4][3] = {{0x30u, 0x2Cu, 0x28u}, {0x24u, 0x20u, 0x1Cu}, {0x18u, 0x14u, 0x10u}, {0xCu, 8u, 4u}};
            const u32 inner = frame.at(0x3Cu);
            func_08A98C1C(game, inner, 3u);
            for (u32 k = 0u; k != 3u; ++k) {
                const u32 slot = word(game, word(game, inner) + 0x14u) + 4u * k;
                store_int(slot, record->f4[k], frame.at(kTemps[kind - 1u][k]));
            }
            const u32 slot = word(game, word(game, outer) + 0x14u) + 4u;
            if (slot != inner) (void)gt_core_holder_reset(game, slot, word(game, inner));
            gt_core_holder_destroy(game, inner);
        }
        if (out != outer) (void)gt_core_holder_reset(game, out, word(game, outer));
        return gt_core_holder_destroy(game, outer);
    }
    const u32 array = frame.at(0x3Cu);
    func_08A98674(game, array, value);
    func_088458D0(game, frame.at(0u), owner);
    const u32 source = condition(frame.at(0u));
    const Ptr<Object_088467D4_record> record = func_0889410C(game, source);
    const auto integer = [&](u32 element) {
        const Ptr<Object_088467D4_object> object = checked(element, 0x08C9CA54u);
        return call_pointer(game, object->f0->f3C, {object}).v0;
    };
    const u32 kind = integer(word(game, word(game, word(game, array) + 0x14u)));
    record->f0 = kind;
    const Ptr<Object_088467D4_data> data = word(game, word(game, array) + 0x14u);
    if (data->f4.f0 != 0u && kind - 1u < 4u) {
        const u32 inner = frame.at(0x40u);
        func_08A98674(game, inner, address_of(data->f4));
        for (u32 k = 0u; k != 3u; ++k) {
            const Ptr<Object_088467D4_holder> holder = checked(word(game, inner), 0x08C9CB60u);
            const u32 items = static_cast<u32>(signed_of(holder->f18 - holder->f14) >> 2);
            if (items <= k) continue;
            put(game, record + 4u + 4u * k, integer(word(game, word(game, word(game, inner) + 0x14u) + 4u * k)));
        }
        gt_core_holder_destroy(game, inner);
    }
    return gt_core_holder_destroy(game, array);
}

GT_FUNCTION(0x08846E0Cu, func_08846E0C, Word, (Game &game)) {
    return word(game, 0x08CE2CA8u);
}

GT_FUNCTION(0x08846E18u, func_08846E18, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CE2CA8u, answer);
    return result;
}

GT_FUNCTION(0x08846E3Cu, func_08846E3C, Word, (Game &game)) {
    put(game, 0x08CE2CA8u, 0u);
    return ((0x08CE2CA8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08846E48u, func_08846E48, Word, (Game &game)) {
    return func_08846E0C(game);
}

GT_FUNCTION(0x08846E50u, func_08846E50, Word, (Game &game, Ptr<Object_08846E50> self)) {
    return self->f14;
}

GT_FUNCTION(0x08846E58u, func_08846E58, Void, (Game &)) {
}

GT_FUNCTION(0x08846E60u, func_08846E60, Word, (Game &game)) {
    return word(game, 0x08CDF7C4u);
}

GT_FUNCTION(0x08846E6Cu, func_08846E6C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CE2C94u, 0x08C9CB88u, 0x1Cu, 0x08846E18u, 0x0884838Cu, 0x08846E3Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08846EC8u, func_08846EC8, Word, (Game &game, Ptr<Object_08846EC8> self)) {
    return self->f14;
}

GT_FUNCTION(0x08846F3Cu, func_08846F3C, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08846F44u, func_08846F44, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08846F4Cu, func_08846F4C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08846F54u, func_08846F54, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08846F5Cu, func_08846F5C, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08846F5C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08846E48(game);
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

GT_FUNCTION(0x08847008u, func_08847008, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08846F5C(game, out, source);
}

GT_FUNCTION(0x08847048u, func_08847048, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08846F5C(game, self, argument_value);
}

// 0x08847580: 0x08847008(scope), 0x08846E50(scope) -> 0x088D5AFC.
GT_FUNCTION(0x08847580u, MRaceParameter_setDefault, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    func_08847008(game, frame.at(0), a1);
    const u32 object = word(game, frame.at(0));
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08861CB0_1> value = func_08846E50(game, object);
    gt_core_holder_destroy(game, frame.at(0));
    return func_088D5AFC(game, value);
}

// 0x08847958: action 0x088D4D24.
GT_FUNCTION(0x08847958u, MRaceParameter_clearDelayStartSecond, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    func_08847008(game, frame.at(0), a1);
    const u32 object = word(game, frame.at(0));
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08861CB0_1> value = func_08846E50(game, object);
    gt_core_holder_destroy(game, frame.at(0));
    return func_088D4D24(game, value);
}

// 0x088479B0: action 0x088D59B8.
GT_FUNCTION(0x088479B0u, MRaceParameter_clearGridList, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    func_08847008(game, frame.at(0), a1);
    const u32 object = word(game, frame.at(0));
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088D59B8> value = func_08846E50(game, object);
    gt_core_holder_destroy(game, frame.at(0));
    return func_088D59B8(game, value);
}

// Pair owners (delete_pair_owner): func_08847AC8 (vtable 0x08CBD568).
GT_FUNCTION(0x08847AC8u, func_08847AC8, Void, (Game &game, Ptr<Object_08846E60> self)) {
    self->f0 = 0x08CBD568u;
    {
        Frame frame(game, 0x10u);
        if (const Ptr<Object_08B8DDF4> owner = self->f14.f4; owner != 0u) {
            call_pointer(game, *owner->f0, {owner, self->f14.f0});
            self->f14.f4 = 0u;
            self->f14.f0 = 0u;
        }
        func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    }
    func_08A5BC54(game, self);
}

// Script registration of the MRaceParameter class on `object`: keeps a weak reference to the shared handle at object+0x38,
// then binds every method and property by name. Returns what the last binding returns.
GT_FUNCTION(0x08847C90u, func_08847C90, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    const u32 name = frame.at(4u);
    const u32 set_name = object->f0->f108;
    func_08B85EB8(game, name, 0x08C9CBBCu, frame.at(1u));
    call_pointer(game, set_name, {object, name});
    const u32 text = word(game, name);
    const u32 representation = text - 0xCu;
    if (representation != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, representation);
    }
    const Ptr<Object_08808D54> handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08848E78u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08846E58u);
    func_08B87108(game, object, 0x08C9CC00u, 0x08847088u);
    func_08B878E8(game, object, 0x08C9CC0Cu, 0x08848EB8u, 0x08848EB8u);
    func_08B878E8(game, object, 0x08C9CC18u, 0x08848FC8u, 0x08848FC8u);
    func_08B878E8(game, object, 0x08C9CC24u, 0x088490D8u, 0x088490D8u);
    func_08B878E8(game, object, 0x08C9CC34u, 0x088491E8u, 0x088491E8u);
    func_08B878E8(game, object, 0x08C9CC40u, 0x088492F8u, 0x088492F8u);
    func_08B878E8(game, object, 0x08C9CC50u, 0x08849408u, 0x08849408u);
    func_08B878E8(game, object, 0x08C9CC64u, 0x08849518u, 0x08849518u);
    func_08B878E8(game, object, 0x08C9CC74u, 0x08849628u, 0x08849628u);
    func_08B878E8(game, object, 0x08C9CC84u, 0x08849738u, 0x08849738u);
    func_08B878E8(game, object, 0x08C9CC94u, 0x08849848u, 0x08849848u);
    func_08B878E8(game, object, 0x08C9CCA0u, 0x0884996Cu, 0x0884996Cu);
    func_08B878E8(game, object, 0x08C9CCACu, 0x08849A7Cu, 0x08849A7Cu);
    func_08B878E8(game, object, 0x08C9CCB8u, 0x08849B8Cu, 0x08849B8Cu);
    func_08B878E8(game, object, 0x08C9CCC4u, 0x08849D4Cu, 0x08849D4Cu);
    func_08B878E8(game, object, 0x08C9CCD8u, 0x08849E5Cu, 0x08849E5Cu);
    func_08B878E8(game, object, 0x08C9CCE8u, 0x08849F6Cu, 0x08849F6Cu);
    func_08B878E8(game, object, 0x08C9CD00u, 0x0884A07Cu, 0x0884A07Cu);
    func_08B878E8(game, object, 0x08C9CD20u, 0x0884A18Cu, 0x0884A18Cu);
    func_08B878E8(game, object, 0x08C9CD34u, 0x0884A29Cu, 0x0884A29Cu);
    func_08B878E8(game, object, 0x08C9CD44u, 0x0884A3ACu, 0x0884A3ACu);
    func_08B878E8(game, object, 0x08C9CD50u, 0x0884A4BCu, 0x0884A4BCu);
    func_08B878E8(game, object, 0x08C9CD58u, 0x0884A5CCu, 0x0884A5CCu);
    func_08B878E8(game, object, 0x08C9CD60u, 0x0884A6DCu, 0x0884A6DCu);
    func_08B878E8(game, object, 0x08C9CD6Cu, 0x0884A7ECu, 0x0884A7ECu);
    func_08B878E8(game, object, 0x08C9CD80u, 0x0884A8FCu, 0x0884A8FCu);
    func_08B878E8(game, object, 0x08C9CD90u, 0x0884AA0Cu, 0x0884AA0Cu);
    func_08B878E8(game, object, 0x08C9CDA4u, 0x0884AB1Cu, 0x0884AB1Cu);
    func_08B878E8(game, object, 0x08C9CDB4u, 0x0884AC2Cu, 0x0884AC2Cu);
    func_08B878E8(game, object, 0x08C9CDC8u, 0x0884AD3Cu, 0x0884AD3Cu);
    func_08B878E8(game, object, 0x08C9CDE0u, 0x0884AE4Cu, 0x0884AE4Cu);
    func_08B878E8(game, object, 0x08C9CDF8u, 0x0884AF5Cu, 0x0884AF5Cu);
    func_08B87108(game, object, 0x08C9CE0Cu, 0x08847144u);
    func_08B87108(game, object, 0x08C9CE1Cu, 0x0884B06Cu);
    func_08B87108(game, object, 0x08C9CE2Cu, 0x088471E4u);
    func_08B87108(game, object, 0x08C9CE3Cu, 0x0884B148u);
    func_08B87108(game, object, 0x08C9CE50u, 0x088472C0u);
    func_08B87108(game, object, 0x08C9CE64u, 0x0884B224u);
    func_08B87108(game, object, 0x08C9CE74u, 0x0884739Cu);
    func_08B87108(game, object, 0x08C9CE84u, 0x08847580u);
    func_08B87108(game, object, 0x08C9CE90u, 0x0884865Cu);
    func_08B87108(game, object, 0x08C9CEA8u, 0x08848398u);
    func_08B878E8(game, object, 0x08C9CEC4u, 0x0884B478u, 0x0884B478u);
    func_08B87108(game, object, 0x08C9CEDCu, 0x088475D8u);
    func_08B87108(game, object, 0x08C9CEF0u, 0x088476BCu);
    func_08B878E8(game, object, 0x08C9CF00u, 0x0884B8C0u, 0x0884B8C0u);
    func_08B87108(game, object, 0x08C9CF10u, 0x0884B9D0u);
    func_08B87108(game, object, 0x08C9CF18u, 0x0884BA94u);
    func_08B87108(game, object, 0x08C9CF24u, 0x0884BB28u);
    func_08B878E8(game, object, 0x08C9CF3Cu, 0x0884BBBCu, 0x0884BBBCu);
    func_08B87108(game, object, 0x08C9CF4Cu, 0x0884BCCCu);
    func_08B87108(game, object, 0x08C9CF58u, 0x088477A0u);
    func_08B87108(game, object, 0x08C9CF64u, 0x0884787Cu);
    func_08B87108(game, object, 0x08C9CF78u, 0x0884BDA8u);
    func_08B87108(game, object, 0x08C9CF8Cu, 0x08847958u);
    func_08B87108(game, object, 0x08C9CFA4u, 0x0884BE84u);
    func_08B87108(game, object, 0x08C9CFB0u, 0x0884BF60u);
    func_08B87108(game, object, 0x08C9CFC0u, 0x088479B0u);
    return func_08B87108(game, object, 0x08C9CFD0u, 0x08847B38u);
}

} // namespace gt::game
