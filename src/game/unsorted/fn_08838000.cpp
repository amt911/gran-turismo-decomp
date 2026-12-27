// Functions from 08838000 on, in address order.
#include "gt/types/0883.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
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

GT_FUNCTION(0x08838D64u, func_08838D64, Word, (Game &game)) {
    return word(game, 0x08CE2C14u);
}

GT_FUNCTION(0x08838D70u, func_08838D70, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CE2C14u, answer);
    return result;
}

GT_FUNCTION(0x08838D94u, func_08838D94, Word, (Game &game)) {
    put(game, 0x08CE2C14u, 0u);
    return ((0x08CE2C14u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08838DA0u, func_08838DA0, Word, (Game &game)) {
    return func_08838D64(game);
}

GT_FUNCTION(0x08838DA8u, func_08838DA8, Word, (Game &game, Ptr<Object_08838DA8> a0, Ptr<Object_08838DA8_1> a1)) {
    Frame frame(game, 0x10u);
    return func_08931E54(game, a0, a1);
}

GT_FUNCTION(0x08838DC4u, func_08838DC4, Word, (Game &game, Ptr<Object_08838DC4> self)) {
    return self->f14;
}

GT_FUNCTION(0x08838DCCu, func_08838DCC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CE2C00u, 0x08C9BB9Cu, 0x1Cu, 0x08838D70u, 0x08839FD0u, 0x08838D94u);
    }
    return 0xFFFFu;
}

// Batch 158: more members of the load_then_call family (tools.family_rows), verified by synthetic cases.
GT_FUNCTION(0x08838E28u, func_08838E28, Word, (Game &game, Ptr<Object_08838DC4> a0, Ptr<Object_08838DA8_1> a1)) {
    const Ptr<Object_08838DA8> object = a0->f14;
    Frame frame(game, 0x10u);
    return func_08838DA8(game, object, a1);
}

GT_FUNCTION(0x08838E44u, func_08838E44, Word, (Game &game, Ptr<Object_08838E44> self)) {
    return self->f14;
}

GT_FUNCTION(0x08838E4Cu, func_08838E4C, Word, (Game &game, Ptr<Object_08838DA8> a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    return func_08931D70(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08838E68u, func_08838E68, Word, (Game &game, Ptr<Object_08838E68> a0, u32 a1, u32 a2, u32 a3)) {
    const Ptr<Object_08838DA8> object = a0->f14;
    Frame frame(game, 0x10u);
    return func_08838E4C(game, object, a1, a2, a3);
}

GT_FUNCTION(0x08838E84u, func_08838E84, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08838E8Cu, func_08838E8C, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08838E94u, func_08838E94, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08838E9Cu, func_08838E9C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08838EA4u, func_08838EA4, Word, (Game &game, u32 out, Ptr<Object_08838EA4_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08838DA0(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08838F10u, func_08838F10, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08838F10_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08838DA0(game);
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

GT_FUNCTION(0x08838FBCu, func_08838FBC, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08838F10(game, out, source);
}

// 0x08838FFC: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08838F10(a0, a1).
GT_FUNCTION(0x08838FFCu, func_08838FFC, Word, (Game &game, Ptr<Object_08808608> self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08838F10(game, self, other);
}

GT_FUNCTION(0x08839A44u, MRaceSpec_getShuffleParams, Word, (Game &game, u32 result, u32 a1)) {
    Frame frame(game, 0x50u);
    const u32 cast = frame.at(0x20u);
    func_08838FBC(game, cast, a1);
    const Ptr<Object_08838DC4> self = word(game, cast);
    if (self == 0u) gt_core_null_object_check(game);
    const u32 record = func_08838DC4(game, self);
    gt_core_holder_destroy(game, cast);
    const u32 outer = frame.at(0x24u);  // the Array of four
    const u32 inner = frame.at(0x28u);  // the Array of two, rebuilt for every pair_value
    func_08A98C1C(game, outer, 4u);
    static constexpr u32 kFirst[4] = {0x08931724u, 0x08931730u, 0x0893173Cu, 0x08931748u};
    static constexpr u32 kSecond[4] = {0x08931754u, 0x08931760u, 0x0893176Cu, 0x08931778u};
    static constexpr u32 kFirstTemp[4] = {0x1Cu, 0x14u, 0x0Cu, 0x04u};
    static constexpr u32 kSecondTemp[4] = {0x18u, 0x10u, 0x08u, 0x00u};
    for (u32 pair_value = 0; pair_value < 4u; ++pair_value) {
        func_08A98C1C(game, inner, 2u);
        {
            u32 element = word(game, word(game, inner) + 0x14u);
            u32 temporary = frame.at(kFirstTemp[pair_value]);
            u32 accessor = kFirst[pair_value];
            const u32 flag = call_address(game, accessor, {record}).v0;
            adhoc_new_integer_object(game, temporary, flag);
            if (element != temporary) gt_core_holder_reset(game, element, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        {
            u32 element = word(game, word(game, inner) + 0x14u) + 4u;
            u32 temporary = frame.at(kSecondTemp[pair_value]);
            u32 accessor = kSecond[pair_value];
            const u32 flag = call_address(game, accessor, {record}).v0;
            adhoc_new_integer_object(game, temporary, flag);
            if (element != temporary) gt_core_holder_reset(game, element, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        const u32 slot = word(game, word(game, outer) + 0x14u) + pair_value * 4u;
        if (slot != inner) gt_core_holder_reset(game, slot, word(game, inner));
        gt_core_holder_destroy(game, inner);
    }
    if (result != outer) gt_core_holder_reset(game, result, word(game, outer));
    return gt_core_holder_destroy(game, outer);
}

// Appends a text for a key when the count is positive: from the object's own value or a looked-up one.
GT_FUNCTION(0x08839FDCu, MRaceSpec_initialize, Void, (Game &game, u32 out, u32 key, u32 a2, Ptr<Object_08839FDC_3> args)) {
    const s32 count = s32(a2);
    Frame frame(game, 0x40u);
    if (count <= 0) return;
    Ptr<Object_08839FDC_object> object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 probe = func_08A6BF34(game);
    u32 text = 0u;
    if (gt_game_isInstanceOf(game, object, probe) == 0u) {
        func_08838FBC(game, frame.at(0xCu), key);
        const Ptr<Object_08838E68> table = word(game, frame.at(0xCu));
        if (table == 0u) gt_core_null_object_check(game);
        object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const GuestResult both = call_virtual(game, object, 0x50u, {object});
        const u32 low = both.v0;
        const u32 high = both.v1;
        text = func_08838E68(game, table, key, low, high);
        gt_core_holder_destroy(game, frame.at(0xCu));
    } else {
        object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_pointer(game, object->f0->fC, {frame.at(0x10u), object});
        func_08838FBC(game, frame.at(8u), key);
        const Ptr<Object_08838DC4> table = word(game, frame.at(8u));
        if (table == 0u) gt_core_null_object_check(game);
        text = func_08838E28(game, table, word(game, frame.at(0x10u)));
        gt_core_holder_destroy(game, frame.at(8u));
        const u32 data = word(game, frame.at(0x10u));
        if (data - 0xCu != 0x08D74FD0u) {
            if (s32(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, data - 0xCu);
        }
    }
    adhoc_new_integer_object(game, frame.at(4u), text);
    if (out != frame.at(4u)) gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, frame.at(4u));
}

// Constructor: vtable 0x08CBDAB8u at +0; a member of 0x20u bytes from 0x08B62344, built by 0x08931B74u, at +0x14u.
// Its function-local static at 0x08D75178u (guard byte 0x08D75170u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEBA8u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x0883A244u, func_0883A244, Void, (Game &game, Ptr<Object_0883909C> self)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->f0 = 0x08CBDAB8u;
    const Ptr<Object_08838DA8> member = static_cast<u32>(func_08B62344(game, 0x20u));
    func_08931B74(game, member);
    self->f14.f0 = member;
    const Ptr<Object_0883A244_handle> handle = address_of(self->f14);
    const Ptr<s8> guard = 0x08D75170u;
    const Ptr<u32> object = 0x08D75178u;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(func_08B6441C(game, guard));
        if (acquired != 0u) {
            *object = 0x08CBEBA8u;
            func_08B64494(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x0883A2F4u, func_0883A2F4, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_0883909C> object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_0883A244(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x0883A344u, func_0883A344, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_0883A2F4(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x0883A384u, func_0883A384, Word, (Game &game, Ptr<Object_08808608> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_0883909C> block = func_08A5BC20(game, 0x1Cu, 4u);
    func_0883A244(game, block);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x0883A3D4u, MSpecDB_finalize, Word, (Game &game)) {
    return func_0892EE4C(game);
}

// func_0883B7F8(...): func_0883B6D4(a, b, &p, &q), then func_0892C8B8(q).
GT_FUNCTION(0x0883B7F8u, func_0883B7F8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_0883B6D4(game, a0, a1, frame.at(0u), frame.at(4u));
    return func_0892C8B8(game, word(game, frame.at(4u)));
}

GT_FUNCTION(0x0883BA58u, MSpecDB_getDataVersion, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 value = func_08936408(game);
    adhoc_new_integer_object(game, temporary, value);
    if (self != temporary) gt_core_holder_reset(game, self, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

// func_088DA57C with other constants:
GT_FUNCTION(0x0883BB48u, MSpecDB_getDataDir, Void, (Game &game, u32 a0)) {
    MSpecDB_getVersionDir(game, a0);
}

} // namespace gt::game
