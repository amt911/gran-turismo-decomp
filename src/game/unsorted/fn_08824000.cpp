// Functions from 08824000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0882462Cu, func_0882462C, Word, (Game &game)) {
    return word(game, 0x08CE2B34u);
}

GT_FUNCTION(0x08824638u, func_08824638, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CE2B34u, answer);
    return result;
}

GT_FUNCTION(0x0882465Cu, func_0882465C, Word, (Game &game)) {
    put(game, 0x08CE2B34u, 0u);
    return ((0x08CE2B34u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08824668u, func_08824668, Word, (Game &game)) {
    return func_0882462C(game);
}

// func_08886AB0 with other constants:
GT_FUNCTION(0x08824670u, func_08824670, Word, (Game &game, Ptr<Object_08824670> self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBD458u;
    const Ptr<Object_0885C3C8> block = static_cast<u32>(func_08B62344(game, 0x30u));
    result = func_0885C5C0(game, block);
    self->f14 = block;
    return result;
}

GT_FUNCTION(0x088246C0u, func_088246C0, Void, (Game &game, Ptr<Object_08824670> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBD458u;
    const Ptr<Object_0885C3C8> block = static_cast<u32>(func_08B62344(game, 0x30u));
    func_0885C5C0(game, block);
    self->f14 = block;
}

GT_FUNCTION(0x08824710u, func_08824710, Void, (Game &)) {
}

GT_FUNCTION(0x08824718u, func_08824718, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CE2B20u, 0x08C99B08u, 0x18u, 0x08824638u, 0x088257FCu, 0x0882465Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08824774u, func_08824774, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = a0;
        put(game, slot, word(game, 0x08CE2B3Cu));
        func_08A53224(game, self, slot);
    }
}

GT_FUNCTION(0x08824818u, func_08824818, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08824820u, func_08824820, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08824828u, func_08824828, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08824830u, func_08824830, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08824838u, func_08824838, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08824838_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08824668(game);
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

GT_FUNCTION(0x088248E4u, func_088248E4, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08824838(game, out, source);
}

GT_FUNCTION(0x08824AD0u, MRaceOperator_popSeriesCourseCode, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_088248E4(game, sp, a1);
    const Ptr<Object_08824AD0_guard> guard = word(game, sp);
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C88C> member = guard->f14;
    gt_core_holder_destroy(game, sp);
    return func_0885C88C(game, member);
}

GT_FUNCTION(0x08824B20u, MRaceOperator_writebackAccountParameters, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_088248E4(game, sp, a1);
    const Ptr<Object_08824B20_guard> guard = word(game, sp);
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C2C8> member = guard->f14;
    gt_core_holder_destroy(game, sp);
    return func_0885C2C8(game, member);
}

GT_FUNCTION(0x08824B70u, MRaceOperator_applyAccountParameters, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_088248E4(game, sp, a1);
    const Ptr<Object_08824B70_guard> guard = word(game, sp);
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885D110> member = guard->f14;
    gt_core_holder_destroy(game, sp);
    return func_0885D110(game, member);
}

GT_FUNCTION(0x08824BC0u, MRaceOperator_clearPersonalStatus, Void, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_088248E4(game, sp, a1);
    const Ptr<Object_08824BC0_guard> guard = word(game, sp);
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885BBE8> member = guard->f14;
    gt_core_holder_destroy(game, sp);
    func_0885BBE8(game, member);
}

GT_FUNCTION(0x08824C10u, MRaceOperator_returnToPaddock, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_088248E4(game, sp, a1);
    const Ptr<Object_08824C10_guard> guard = word(game, sp);
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885D07C> member = guard->f14;
    gt_core_holder_destroy(game, sp);
    return func_0885D07C(game, member);
}

GT_FUNCTION(0x08824C60u, MRaceOperator_disableReplay, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_088248E4(game, sp, a1);
    const Ptr<Object_08824C60_guard> guard = word(game, sp);
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885CBA4> member = guard->f14;
    gt_core_holder_destroy(game, sp);
    return func_0885CBA4(game, member);
}

GT_FUNCTION(0x08824D00u, MRaceOperator_clearResource, Void, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_088248E4(game, sp, a1);
    const Ptr<Object_08824D00_guard> guard = word(game, sp);
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C0D4> member = guard->f14;
    gt_core_holder_destroy(game, sp);
    func_0885C0D4(game, member);
}

GT_FUNCTION(0x08824D50u, MRaceOperator_checkOut, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_088248E4(game, sp, a1);
    const Ptr<Object_08824D50_guard> guard = word(game, sp);
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C3C8> member = guard->f14;
    gt_core_holder_destroy(game, sp);
    return func_0885C8A8(game, member);
}

GT_FUNCTION(0x08824E38u, MRaceOperator_destroyRace, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_088248E4(game, sp, a1);
    const Ptr<Object_08824E38_guard> guard = word(game, sp);
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C3C8> member = guard->f14;
    gt_core_holder_destroy(game, sp);
    return func_0885C538(game, member);
}

GT_FUNCTION(0x08824F70u, func_08824F70, Word, (Game &game, Ptr<Object_08808608> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08824670> block = func_08A5BC20(game, 0x18u, 4u);
    func_088246C0(game, block);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08824FC0u, func_08824FC0, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08824670> object = func_08A5BC20(game, 0x18u, 0x4u);
    func_088246C0(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08825010u, func_08825010, Word, (Game &game, Ptr<Object_08824670> self)) {
    self->f0 = 0x08CBD458u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08825020u, func_08825020, Word, (Game &game, Ptr<Object_08824670> self)) {
    self->f0 = 0x08CBD458u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// func_08835DA0 with other constants:
GT_FUNCTION(0x08825030u, func_08825030, Void, (Game &game, Ptr<Object_08824670> self)) {
    self->f0 = 0x08CBD458u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// Registers the script class of the race operator on `self`: stores its class name through virtual method 0x108, keeps a weak
// reference to the handle of func_08A76A94 at +0x38, then registers its constructor, destructor, methods and properties by name.
GT_FUNCTION(0x0882506Cu, func_0882506C, Word, (Game &game, Ptr<Object_08808D54> self)) {
    static constexpr u32 methods[][2] = {
        {0x08C99B94u, 0x08824E88u}, {0x08C99BA4u, 0x08825848u}, {0x08C99BB0u, 0x088258D4u}, {0x08C99BBCu, 0x08824E38u},
        {0x08C99BC8u, 0x08824DA0u}, {0x08C99BD8u, 0x08825960u}, {0x08C99BE8u, 0x08825AE8u}, {0x08C99BF0u, 0x08824D50u},
        {0x08C99BFCu, 0x08825B74u}, {0x08C99C10u, 0x08824D00u}, {0x08C99C20u, 0x08825C00u}, {0x08C99C30u, 0x08824CB0u},
        {0x08C99C38u, 0x08825FE4u}, {0x08C99C44u, 0x08824C60u}, {0x08C99C54u, 0x08826070u}, {0x08C99C60u, 0x08824C10u},
        {0x08C99C70u, 0x08824BC0u}, {0x08C99C84u, 0x08824B70u}, {0x08C99C9Cu, 0x08824B20u}, {0x08C99CB8u, 0x088260FCu},
        {0x08C99CD0u, 0x08824AD0u}, {0x08C99CE4u, 0x088261CCu}, {0x08C99CF8u, 0x0882629Cu}, {0x08C99D08u, 0x08826328u},
        {0x08C99D24u, 0x088263B4u}, {0x08C99D38u, 0x08826440u}, {0x08C99D4Cu, 0x0882650Cu}, {0x08C99D64u, 0x08826628u},
        {0x08C99D7Cu, 0x08826700u}, {0x08C99D94u, 0x088249F8u}, {0x08C99DACu, 0x088267D0u}, {0x08C99DBCu, 0x08824924u},
        {0x08C99DCCu, 0x0882689Cu}, {0x08C99DDCu, 0x08826968u}, {0x08C99DF4u, 0x08826A4Cu}, {0x08C99E0Cu, 0x08826B80u},
        {0x08C99E28u, 0x08826C50u}, {0x08C99E48u, 0x08826D9Cu}, {0x08C99E64u, 0x08826E68u}, {0x08C99E80u, 0x08826FB8u},
        {0x08C99E9Cu, 0x088270E8u}, {0x08C99EB8u, 0x08827200u}, {0x08C99ED4u, 0x0882736Cu}, {0x08C99EF0u, 0x088274C0u},
        {0x08C99F08u, 0x0882758Cu}, {0x08C99F24u, 0x08827658u}, {0x08C99F38u, 0x08827758u}, {0x08C99F4Cu, 0x08827890u},
        {0x08C99F60u, 0x088279A4u}, {0x08C99F7Cu, 0x08827AB4u}, {0x08C99F94u, 0x08827B98u}, {0x08C99FACu, 0x08827D0Cu},
        {0x08C99FC4u, 0x08827E7Cu}, {0x08C99FE0u, 0x08827F50u}, {0x08C99FFCu, 0x08828024u}, {0x08C9A018u, 0x088280F8u},
        {0x08C9A038u, 0x088281CCu}, {0x08C9A058u, 0x088282A0u},
    };
    static constexpr u32 properties[][2] = {
        {0x08C9A074u, 0x08828374u}, {0x08C9A080u, 0x08828494u}, {0x08C9A090u, 0x088285ACu}, {0x08C9A0A0u, 0x088286B8u},
        {0x08C9A0B4u, 0x088287C4u}, {0x08C9A0CCu, 0x088288DCu}, {0x08C9A0E0u, 0x0882897Cu}, {0x08C9A0F8u, 0x08828A1Cu},
        {0x08C9A108u, 0x08828ABCu}, {0x08C9A114u, 0x08828BA4u}, {0x08C9A124u, 0x08828C8Cu},
    };
    Frame frame(game, 0x20u);
    const u32 name = frame.at(4u);
    const u32 set_name = self->f0->f108;
    func_08B85EB8(game, name, 0x08C99B4Cu, frame.at(1u));
    call_pointer(game, set_name, {self, name});
    const u32 text = word(game, name);
    const u32 representation = text - 0xCu;
    if (representation != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, representation);
    }
    const Ptr<Object_08808D54> handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08825808u);
    func_08B8A004(game, self, 0x08CF6F24u, 0x08824710u);
    for (const auto &method : methods) func_08B87108(game, self, method[0], method[1]);
    u32 last = 0u;
    for (const auto &property : properties) last = func_08B878E8(game, self, property[0], property[1], property[1]);
    return last;
}

GT_FUNCTION(0x08825808u, func_08825808, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08824FC0(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// func_08825848(this): a holder made by func_088248E4 (func_08A5BB7C(message) when null); func_0885BD3C(the object's +0x14) goes to
// func_08A97A6C(&local, .) whose local is assigned to this and released.
GT_FUNCTION(0x08825848u, MRaceOperator_buildRace, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_088248E4(game, frame.at(4u), a1);
    const Ptr<Object_08825848_object> object = word(game, frame.at(4u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0885BD3C> inner = object->f14;
    (void)gt_core_holder_destroy(game, frame.at(4u));
    const u32 value = RaceOperator_build_race(game, inner);
    (void)adhoc_new_bool_object(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

// func_08825B74(out = a0): the resolver is func_0885BFE0.
GT_FUNCTION(0x08825B74u, MRaceOperator_allocateResource, Word, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20);
    const u32 holder = frame.at(4u);
    func_088248E4(game, holder, a1);
    Ptr<Object_08825B74_object> object = word(game, holder);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0885BFE0> field = object->f14;
    gt_core_holder_destroy(game, holder);
    const u32 answer = func_0885BFE0(game, field);
    adhoc_new_bool_object(game, frame.at(0u), answer);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// func_08826C50(out): func_088248E4(sp + 4); u = sp[4] (null: func_08A5BB7C(D_08C99B4C) first), s4 = u[0x14]; func_08A5B9EC(sp + 4); n = func_0885C2B4(s4); func_08A98C1C(sp + 8, n); then for i from 0 while i < n and i < 4 (n <= 0 skips the loop): item = func_0885C1AC(s4, i), func_08A98C1C(sp + 0xC, 2),
// the destination d = sp[8][0x14] + 4 * i gets func_08857EE4(sp, item, 0), the holder sp copied to d with func_08A5BAD8(d, sp[0]) unless d is sp, and func_08A5B9EC on sp and sp + 0xC. After the loop the holder sp + 8 is copied to `out` with func_08A5BAD8(out, sp[8]) unless it is `out`, and func_08A5B9EC(sp + 8) ends the function.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the null check of u (0x08826C90; D_08C99B4C), n <= 0 (0x08826CCC blez), the destination equal to sp (0x08826D2C beq), the loop ending by `i == n` (0x08826CE4 beq) rather than by `i == 4` (0x08826D4C) and `out` equal to sp + 8 (0x08826D54) never occurred.
GT_FUNCTION(0x08826C50u, MRaceOperator_getAccountFixedCarParameterList, Word, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x40u);
    const u32 p0 = frame.at(0u);
    const u32 p4 = frame.at(4u);
    const u32 p8 = frame.at(8u);
    const u32 pC = frame.at(0xCu);
    func_088248E4(game, p4, a1);
    const Ptr<Object_08826C50_unit> unit = word(game, p4);
    if (unit == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0885C2B4> list = unit->f14;
    gt_core_holder_destroy(game, p4);
    const u32 count = func_0885C2B4(game, list);
    func_08A98C1C(game, p8, count);
    if (signed_of(count) > 0) {
        u32 index = 0u;
        for (;;) {
            const Ptr<Object_08857B24_1> item = RaceOperator_get_account_fixed_car_parameter(game, list, index);
            func_08A98C1C(game, pC, 2u);
            const Ptr<Object_08826C50_array> array = word(game, p8);
            const u32 destination = array->f14 + (index << 2);
            func_08857EE4(game, p0, item, 0u);
            ++index;
            if (destination != p0) (void)gt_core_holder_reset(game, destination, word(game, p0));
            gt_core_holder_destroy(game, p0);
            gt_core_holder_destroy(game, pC);
            if (index == 4u) break;
            if (count == index) break;
        }
    }
      // the delay slot of the beq
    if (out != p8) (void)gt_core_holder_reset(game, out, word(game, p8));
    return gt_core_holder_destroy(game, p8);
}

// 0x08827200 (a0 = the object, a2 = the argument count, a3 = the two stream slots): when a2 >= 3, calls
// 0x088248E4 on a cell and the record it leaves, reads the stream at *a3 through its virtual +0x3C, and takes
// 0x0885BBF0 of that and the record's +0x14. If that is >= 0, the second stream feeds 0x0884D660 / 0x0884D3D8 and
// 0x0885C1D0; then 0x08A97A6C with the sign flag and the releases.
GT_FUNCTION(0x08827200u, MRaceOperator_setTargetDriverParameter, Void, (Game &game, u32 object, u32 a1, u32 a2, Ptr<Object_08827200_3> table)) {
    Frame frame(game, 0x30u);
    const u32 cell0 = frame.at(0x0u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    if (static_cast<s32>(a2) >= 3) {
        func_088248E4(game, cell8, a1);
        const Ptr<Object_08827200_record> record = word(game, cell8);
        if (record == 0u) gt_core_null_object_check(game);
        const u32 len = record->f14;
        gt_core_holder_destroy(game, cell8);
        const Ptr<Object_08827200_stream> stream = table->f0;
        if (stream == 0u) gt_core_null_object_check(game);
        const u32 method = stream->f0->f3C;
        const u32 first = call_pointer(game, method, {stream}).v0;
        const u32 r = RaceOperator_get_target_slot(game, len, first);
        if (static_cast<s32>(r) >= 0) {
            const Ptr<Object_08827200_stream2> stream2 = table->f4;
            if (stream2 == 0u) gt_core_null_object_check(game);
            const u32 method2 = stream2->f0->f3C;
            const u32 mid = call_pointer(game, method2, {stream2}).v0;
            func_0884D660(game, cell4, table + 8u);
            const u32 text_cell = word(game, cell4);
            if (text_cell == 0u) gt_core_null_object_check(game);
            const Ptr<Object_0885C1D0_3> text = func_0884D3D8(game, text_cell);
            gt_core_holder_destroy(game, cell4);
            func_0885C1D0(game, len, r, mid, text);
        }
        const u32 flag = (~r) >> 31;
        adhoc_new_bool_object(game, cell0, flag);
        const u32 released = word(game, cell0);
        if (object != cell0) gt_core_holder_reset(game, object, released);
        gt_core_holder_destroy(game, cell0);
    }
}

// With a positive count (a2): 0x088248E4 fills a temporary at sp+4 and the record it points to gives the handle (+0x14).
// The object in the slot at a3 gives the first value (its vtable's +0x3C method, called with the object), then 0x0885C2C0
// and 0x0885C164 work on handle and value, 0x08A97A6C runs on the temporary, and 0x08A5BAD8 / 0x08A5B9EC finish it.
GT_FUNCTION(0x08827AB4u, MRaceOperator_restoreSlotCarParameter, Void, (Game &game, u32 object, u32 a1, u32 count, Ptr<Object_08827AB4_3> slot)) {
    Frame frame(game, 0x30u);
    if (static_cast<s32>(count) > 0) {
        const u32 temp = frame.at(4u);
        func_088248E4(game, temp, a1);
        const Ptr<Object_08827AB4_record> record = word(game, temp);
        if (record == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0885C2C0> handle = record->f14;
        gt_core_holder_destroy(game, temp);
        const Ptr<Object_08827AB4_target> target = slot->f0;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 method = target->f0->f3C;
        const u32 first = call_pointer(game, method, {target}).v0;
        const u32 found = func_0885C2C0(game, handle, first);
        if (found != 0xFFFFFFFFu) func_0885C164(game, pointer_cast<Object_0885C164>(handle), found);
        adhoc_new_bool_object(game, frame.at(0u), (found + 1u) != 0u ? 1u : 0u);
        const u32 kept = word(game, frame.at(0u));
        if (object != frame.at(0u)) gt_core_holder_reset(game, object, kept);
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

// 0x08827D0C (a0 = the object, a2 = the argument count, a3 = the two stream slots): when a2 >= 2, calls 0x088248E4 on a
// cell and the record it leaves, takes 0x0885C2C0 of the stream's virtual +0x3C and the record's +0x14. If the result is
// not -1, a second stream's virtual feeds 0x0885C228; a non-zero answer releases cell +8 with 0x0884F674, otherwise cell
// +4 goes to 0x08A76AA0. Otherwise cell 0 goes to 0x08A76AA0. Then the chosen cell's word goes to 0x08A5BAD8 (with the
// object) when the cell is not the object, and the cell is released with 0x08A5B9EC.
GT_FUNCTION(0x08827D0Cu, MRaceOperator_getSlotDriverParameter, Void, (Game &game, u32 object, u32 a1, u32 a2, Ptr<Object_08827D0C_3> table)) {
    Frame frame(game, 0x30u);
    const u32 cell0 = frame.at(0x0u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    const u32 cell12 = frame.at(0xCu);
    if (static_cast<s32>(a2) >= 2) {
        func_088248E4(game, cell12, a1);
        const Ptr<Object_08827D0C_record> record = word(game, cell12);
        if (record == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0885C2C0> owner = record->f14;
        gt_core_holder_destroy(game, cell12);
        const Ptr<Object_08827D0C_stream> stream = table->f0;
        if (stream == 0u) gt_core_null_object_check(game);
        const u32 method = stream->f0->f3C;
        const u32 n = call_pointer(game, method, {stream}).v0;
        const u32 found = func_0885C2C0(game, owner, n);
        Ptr<Object_08808608> cell = cell0;
        if (found != 0xFFFFFFFFu) {
            const Ptr<Object_08827D0C_stream2> stream2 = table->f4;
            if (stream2 == 0u) gt_core_null_object_check(game);
            const u32 method2 = stream2->f0->f3C;
            const u32 m = call_pointer(game, method2, {stream2}).v0;
            const Ptr<Object_0884F2C4_1> hit = RaceOperator_get_account_driver_parameter(game, owner, found, m);
            if (hit != 0u) {
                func_0884F674(game, cell8, hit);
                cell = cell8;
            } else {
                func_08A76AA0(game, cell4);
                cell = cell4;
            }
        } else {
            func_08A76AA0(game, cell0);
        }
        const Ptr<Object_0881B068> released = cell->f0[0u];
        if (object != cell) gt_core_holder_reset(game, object, released);
        gt_core_holder_destroy(game, cell);
    }
}

} // namespace gt::game
