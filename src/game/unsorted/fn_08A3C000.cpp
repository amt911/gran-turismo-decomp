// Functions from 08A3C000 on, in address order.
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A3CB38u, func_08A3CB38, Word, (Game &game)) {
    return g_08CF67BC;
}

GT_FUNCTION(0x08A3CB44u, func_08A3CB44, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF67BC = answer;
    return result;
}

GT_FUNCTION(0x08A3CB68u, func_08A3CB68, Word, (Game &game)) {
    g_08CF67BC = 0u;
    return ((data_08CFE7BC) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3CB74u, func_08A3CB74, Word, (Game &game)) {
    return func_08A3CB38(game);
}

GT_FUNCTION(0x08A3CB7Cu, func_08A3CB7C, Void, (Game &game, Ptr<Object_08A3CB7C> self)) {
    {
        GT_FRAME(0x10u);
        {
            func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
            self->f0 = methods_08CD1A10;
        }
    }
    func_08B28D34(game, address_of(self->f14));
}

// 0x08A3CBB0: 0x08A76ACC(a0), the vtable 0x08CD1A10 at +0, then a tail call of 0x08B28D34(a0 + 0x14).
GT_FUNCTION(0x08A3CBB0u, func_08A3CBB0, Word, (Game &game, Ptr<Object_08A3CB7C> self)) {
    GT_FRAME(0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = methods_08CD1A10;
    frame.close();
    return func_08B28D34(game, address_of(self->f14));
}

GT_FUNCTION(0x08A3CBE4u, func_08A3CBE4, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF67A8, text_08CAD6FC, 0x40u, 0x08A3CB44u, 0x08A3D388u, 0x08A3CB68u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A3CC40u, func_08A3CC40, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3CC48u, func_08A3CC48, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3CC50u, func_08A3CC50, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3CC58u, func_08A3CC58, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3CC60u, func_08A3CC60, Word, (Game &game, u32 out, Ptr<Object_08A3CC60_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A3CB74(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A3CCCCu, func_08A3CCCC, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A3CCCC_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A3CB74(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    func_08A76AA0(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A3CD78u, func_08A3CD78, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A3CCCC(game, out, source);
}

// The MMonitor family (0x08A3CDB8 .. 0x08A3D018): the action is one of the monitor's thread helpers at 0x08B3xxxx and
// gets the member at object + 0x14, not the object itself.
// --- 0x08A3CDB8: MMonitor::puls2 (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CDB8u, MMonitor_puls2, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A3CD78(game, &holder, source);
                                    const Ptr<Object_08A3CDB8_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08B28C74(game, address_of(object->f14));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// The MMonitor family (0x08A3CDB8 .. 0x08A3D018): the action is one of the monitor's thread helpers at 0x08B3xxxx and
// gets the member at object + 0x14, not the object itself.
// --- 0x08A3CE04: MMonitor::wait2 (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CE04u, MMonitor_wait2, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A3CD78(game, &holder, source);
                                    const Ptr<Object_08A3CE04_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08B28C44(game, address_of(object->f14));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3CE50: MMonitor::clear2 (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CE50u, MMonitor_clear2, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A3CD78(game, &holder, source);
                                    const Ptr<Object_08A3CE50_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08B28D94(game, address_of(object->f14));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// The MMonitor family (0x08A3CDB8 .. 0x08A3D018): the action is one of the monitor's thread helpers at 0x08B3xxxx and
// gets the member at object + 0x14, not the object itself.
// --- 0x08A3CE9C: MMonitor::pulsAll (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CE9Cu, MMonitor_pulsAll, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A3CD78(game, &holder, source);
                                    const Ptr<Object_08A3CE9C_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08B34CA0(game, address_of(object->f14));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3CEE8: MMonitor::puls (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CEE8u, MMonitor_puls, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A3CD78(game, &holder, source);
                                    const Ptr<Object_08A3CEE8_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08B34C1C(game, address_of(object->f14));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// The MMonitor family (0x08A3CDB8 .. 0x08A3D018): the action is one of the monitor's thread helpers at 0x08B3xxxx and
// gets the member at object + 0x14, not the object itself.
// --- 0x08A3CF34: MMonitor::wait (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CF34u, MMonitor_wait, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A3CD78(game, &holder, source);
                                    const Ptr<Object_08A3CF34_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08B34B2C(game, address_of(object->f14));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3CF80: MMonitor::unlock (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CF80u, MMonitor_unlock, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A3CD78(game, &holder, source);
                                    const Ptr<Object_08A3CF80_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08B34B24(game, address_of(object->f14));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3CFCC: MMonitor::trylock (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3CFCCu, MMonitor_trylock, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A3CD78(game, &holder, source);
                                    const Ptr<Object_08A3CFCC_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08B349A8(game, address_of(object->f14));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3D018: MMonitor::lock (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3D018u, MMonitor_lock, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A3CD78(game, &holder, source);
                                    const Ptr<Object_08A3D018_object> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08B34888(game, address_of(object->f14));
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

GT_FUNCTION(0x08A3D064u, func_08A3D064, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        func_08A76AB4(game, slot, &g_08CF6ED8);
    }
    return func_08A3CCCC(game, slot, object);
}

GT_FUNCTION(0x08A3D118u, func_08A3D118, Word, (Game &game, Ptr<Object_08A3CB7C> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = methods_08CD1A10;
        func_08B28BE0(game);
    }
    return func_08A780B0(game, self + 0x0u);
}

GT_FUNCTION(0x08A3D150u, func_08A3D150, Word, (Game &game, Ptr<Object_08A3CB7C> self)) {
    self->f0 = methods_08CD1A10;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A3D188u, func_08A3D188, Void, (Game &game, Ptr<Object_08A3CB7C> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->f0 = methods_08CD1A10;
            func_08B28BE0(game);
            func_08A780B0(game, pointer_cast<Object_0881C378>(self));
        }
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A3D6CCu, func_08A3D6CC, Word, (Game &game)) {
    return g_08CF67DC;
}

GT_FUNCTION(0x08A3D6D8u, func_08A3D6D8, Word, (Game &game)) {
    return func_08A3D6CC(game);
}

GT_FUNCTION(0x08A3D6E0u, func_08A3D6E0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF67DC = answer;
    return result;
}

GT_FUNCTION(0x08A3D704u, func_08A3D704, Word, (Game &game)) {
    g_08CF67DC = 0u;
    return ((data_08CFE7DC) & 0xFFFF0000u);
}

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw self, 4(self)
// 0x0885F428: j 0x0885F3FC; lw self, 0(self)
// 0x08891560: j 0x088910E4; lw self, 0(self)
// 0x088A3710: j 0x088A5E5C; addiu self, self, 8
// 0x089F0AF4: j 0x08B0B8CC; addiu self, self, 0xC
// 0x08A3D710: j 0x08B0B8CC; nop
GT_FUNCTION(0x08A3D710u, func_08A3D710, Word, (Game &game, Ptr<Object_08A3D710> self, u32 source)) {
    return func_08B0B8CC(game, self, source);
}

GT_FUNCTION(0x08A3D718u, func_08A3D718, Void, (Game &game, Ptr<Object_08A3D710> self)) {
    func_08B0B630(game, self);
}

GT_FUNCTION(0x08A3D788u, func_08A3D788, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF67C8, text_08CAD8A0, 0x1Cu, 0x08A3D6E0u, 0x08A3DE10u, 0x08A3D704u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A3D7E4u, func_08A3D7E4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3D7ECu, func_08A3D7EC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3D7F4u, func_08A3D7F4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3D7FCu, func_08A3D7FC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3D804u, func_08A3D804, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A3D804_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A3D6D8(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    func_08A76AA0(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A3D8F0u, MGpb_endDecrypt, Void, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    func_08A3D8B0(game, &sp, source);
    const Ptr<Object_08A3D8F0_guard> guard = sp;
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08B0B120> member = guard->f14;
    gt_core_holder_destroy(game, &sp);
    func_08B0B120(game, member);
}

// 0x08A3DA14: the same accessor with 0x08A3D8B0 / 0x08CAD8CC / 0x08A3D718 and the member at +0x14.
GT_FUNCTION(0x08A3DA14u, MGpb_unload, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    func_08A3D8B0(game, &local_0, source);
    const Ptr<Object_08A3DA14_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    func_08A3D718(game, object->f14);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A3DA60u, func_08A3DA60, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        func_08A76AB4(game, slot, &g_08CF6ED8);
    }
    return func_08A3D804(game, slot, object);
}

GT_FUNCTION(0x08A3DAA0u, func_08A3DAA0, Word, (Game &game, u32 self, Ptr<Object_08A3DAA0_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A3D6D8(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

// Builds a resource name from three or four script arguments and stores it in the destination string.
GT_FUNCTION(0x08A3DE1Cu, MGpb_distribute, Void, (Game &game, u32 destination, u32 source, s32 count, Ptr<Object_08A3DE1C_3> arguments)) {
    if (count < 3) {
        return;
    }
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, holder, 8u);
    func_08A3D8B0(game, &holder, source);
    const Ptr<Object_08A3DE1C_owner> owner = holder;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08B0B294> key = owner->f14;
    gt_core_holder_destroy(game, &holder);

    u32 item = arguments->f0;
    if (item == 0u) gt_core_null_object_check(game);
    call_pointer(game, Ptr<Object_08A3DE1C_item>(item)->f0->fC, {address_of(local_C), item});
    item = arguments->f4;
    if (item == 0u) gt_core_null_object_check(game);
    call_pointer(game, Ptr<Object_08A3DE1C_item_v2>(item)->f0->fC, {address_of(local_10), item});
    item = arguments->f8;
    if (item == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A3DE1C_table> table = Ptr<Object_08A3DE1C_item_v3>(item)->f0;
    const u32 method = table->fC;
    call_address(game, method, {frame.at(0x14), item});
    u32 size = 0x400u;
    if (count >= 4) {
        item = arguments->fC;
        if (item == 0u) gt_core_null_object_check(game);
        size = call_pointer(game, Ptr<Object_08A3DE1C_item_v3>(item)->f0->f3C, {item}).v0;
    }
    const u32 built = func_08B0BCBC(game, key, local_C, local_10, word(game, frame.at(0x14)), size);
    GT_LOCAL(u32, result, 4u);
    adhoc_new_integer_object(game, address_of(result), built);
    if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
    gt_core_holder_destroy(game, &result);

    u32 text = word(game, frame.at(0x14));
    u32 rep = text - 0xCu;
    if (rep != &g_08D74FD0) {
        const s32 left = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) func_08B8542C(game, rep);
    }
    text = local_10;
    rep = text - 0xCu;
    if (rep != &g_08D74FD0) {
        const s32 left = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) func_08B8542C(game, rep);
    }
    text = local_C;
    rep = text - 0xCu;
    if (rep != &g_08D74FD0) {
        const s32 left = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) func_08B8542C(game, rep);
    }
}

// 0x08A3E4F8 (a0 = this, a1 = arg): base 0x08A76ACC, vtable 0x08CD13B0, an 0x1C-byte allocation kept at this+0x14,
// then the 0x08D77170 one-time init (byte flag, table 0x08D77178, hook 0x08B64494), this+0x18 = 0x08D77178, and a
// tail call 0x08A3D710(word(this+0x14), a1). v0 at the tail call is the callee's.
GT_FUNCTION(0x08A3E4F8u, func_08A3E4F8, Word, (Game &game, Ptr<Object_08A3DB0C> self, u32 arg)) {
    GT_FRAME(0x20u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = methods_08CD13B0;
    const Ptr<Object_08A3D710> allocated = static_cast<u32>(func_08B62344(game, 0x1Cu));
    func_08B0B06C(game, pointer_cast<Object_08B0B06C>(allocated));
    const Ptr<Object_08A3E4F8_inner> inner = address_of(self->f14);
    inner->f0 = allocated;
    if (g_08D77170->f0 == 0u) {
        if (static_cast<u32>(func_08B6441C(game, pointer_cast<s8>(&g_08D77170))) != 0u) {
            g_08D77178 = methods_08CD1E80;
            func_08B64494(game, &g_08D77170);
        }
    }
    const Ptr<Object_08A3D710> member = inner->f0;
    inner->f4 = pointer_cast<Object_08C1B6D0>(&g_08D77178);
    frame.close();
    return func_08A3D710(game, member, arg);
}

// Constructor: vtable 0x08CD13B0u at +0; a member of 0x1Cu bytes from 0x08B62344, built by 0x08B0B06Cu, at +0x14u.
// Its function-local static at 0x08D77178u (guard byte 0x08D77170u; first use: 0x08B6441C takes the guard, then vtable 0x08CD1E80u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08A3E5BCu, func_08A3E5BC, Void, (Game &game, Ptr<Object_08A3DB0C> self)) {
    GT_FRAME(0x10u);
    {
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->f0 = methods_08CD13B0;
    const Ptr<Object_08A3D710> member = static_cast<u32>(func_08B62344(game, 0x1Cu));
    func_08B0B06C(game, pointer_cast<Object_08B0B06C>(member));
    self->f14.f0 = member;
    const Ptr<Object_08A3E4F8_inner> handle = address_of(self->f14);
    const Ptr<s8> guard = pointer_cast<s8>(&g_08D77170);
    const Ptr<Object_08C1B6D0> object = pointer_cast<Object_08C1B6D0>(&g_08D77178);
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(func_08B6441C(game, guard));
        if (acquired != 0u) {
            object->f0 = methods_08CD1E80;
            func_08B64494(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x08A3E66Cu, func_08A3E66C, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A3DB0C> object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_08A3E5BC(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A3E6BCu, func_08A3E6BC, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    func_08A3E66C(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x08A3E6FC (size 0x1C): func_08A3E5BC, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A3E6FCu, func_08A3E6FC, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A3DB0C> object = func_08A5BC20(game, 0x1Cu, 4u);
    func_08A3E5BC(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A3E980u, func_08A3E980, Word, (Game &game)) {
    return g_08CF6840;
}

GT_FUNCTION(0x08A3E98Cu, func_08A3E98C, Word, (Game &game)) {
    return g_08CF6828;
}

GT_FUNCTION(0x08A3E998u, func_08A3E998, Word, (Game &game)) {
    return g_08CF6810;
}

GT_FUNCTION(0x08A3E9A4u, func_08A3E9A4, Word, (Game &game)) {
    return g_08CF67F8;
}

GT_FUNCTION(0x08A3E9B0u, func_08A3E9B0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF6840 = answer;
    return result;
}

GT_FUNCTION(0x08A3E9D4u, func_08A3E9D4, Word, (Game &game)) {
    g_08CF6840 = 0u;
    return ((data_08CFE840) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3E9E0u, func_08A3E9E0, Void, (Game &)) {
}

// 0x08A3E9E8 (a0 = object): base constructor 0x08A76ACC(this), vtable 0x08CD0F70 at +0, then the tail call
// 0x08B36018(this + 0x14, 0, 0x82) that clears the 130-byte member; v0 = 0x08CD0F70.
GT_FUNCTION(0x08A3E9E8u, func_08A3E9E8, Word, (Game &game, Ptr<Object_08A3E9E0> self)) {
    GT_FRAME(0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = methods_08CD0F70;
    frame.close();
    return gt_libc_memset(game, address_of(self->f14), 0u, 0x82u);
}

GT_FUNCTION(0x08A3EA24u, func_08A3EA24, Word, (Game &game, Ptr<Object_08A3E9E0> self)) {
    {
        GT_FRAME(0x10u);
        {
            func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
            self->f0 = methods_08CD0F70;
        }
    }
    return gt_libc_memset(game, address_of(self->f14), 0u, 0x82u);
}

GT_FUNCTION(0x08A3EA60u, func_08A3EA60, Word, (Game &game)) {
    return func_08A3E980(game);
}

GT_FUNCTION(0x08A3EA68u, func_08A3EA68, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF6828 = answer;
    return result;
}

GT_FUNCTION(0x08A3EA8Cu, func_08A3EA8C, Word, (Game &game)) {
    g_08CF6828 = 0u;
    return ((data_08CFE828) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3EA98u, func_08A3EA98, Void, (Game &)) {
}

// 0x08A3EAA0: byte-identical shape to 0x08A3E9E8 with vtable 0x08CD1080 and the 0x24-byte member.
GT_FUNCTION(0x08A3EAA0u, func_08A3EAA0, Word, (Game &game, Ptr<Object_08A3EA98> self)) {
    GT_FRAME(0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = methods_08CD1080;
    frame.close();
    return gt_libc_memset(game, address_of(self->f14), 0u, 0x24u);
}

GT_FUNCTION(0x08A3EADCu, func_08A3EADC, Word, (Game &game, Ptr<Object_08A3EA98> self)) {
    {
        GT_FRAME(0x10u);
        {
            func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
            self->f0 = methods_08CD1080;
        }
    }
    return gt_libc_memset(game, address_of(self->f14), 0u, 0x24u);
}

GT_FUNCTION(0x08A3EB18u, func_08A3EB18, Word, (Game &game)) {
    return func_08A3E98C(game);
}

GT_FUNCTION(0x08A3EB20u, func_08A3EB20, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF6810 = answer;
    return result;
}

GT_FUNCTION(0x08A3EB44u, func_08A3EB44, Word, (Game &game)) {
    g_08CF6810 = 0u;
    return ((data_08CFE810) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3EBD8u, func_08A3EBD8, Word, (Game &game)) {
    return func_08A3E998(game);
}

GT_FUNCTION(0x08A3EBE0u, func_08A3EBE0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF67F8 = answer;
    return result;
}

GT_FUNCTION(0x08A3EC04u, func_08A3EC04, Word, (Game &game)) {
    g_08CF67F8 = 0u;
    return ((data_08CFE7F8) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3ED6Cu, func_08A3ED6C, Word, (Game &game)) {
    return func_08A3E9A4(game);
}

GT_FUNCTION(0x08A3ED74u, func_08A3ED74, Word, (Game &game, Ptr<Object_08A3ED74> self, u32 a1)) {
    return func_08B21590(game, address_of(self->f14), a1);
}

// func_0889DDB4 with other constants:
GT_FUNCTION(0x08A3ED7Cu, func_08A3ED7C, Word, (Game &game, u32 a0, u32 value)) {
    const u32 next_a0 = a0 + (20u);
    {
                   GT_FRAME(0x10u);
                   {
                       const u32 result = func_08B21410(game, next_a0, value);
                       return result;
                   }
               }
}

GT_FUNCTION(0x08A3EF10u, func_08A3EF10, Word, (Game &game, u32 out, Ptr<Object_08A3EF10_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A3EA60(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A3EF7Cu, func_08A3EF7C, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A3EF7C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08A3EA60(game);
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

GT_FUNCTION(0x08A3F028u, func_08A3F028, Word, (Game &game, u32 self, Ptr<Object_08A3F028_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A3EB18(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A3F094u, func_08A3F094, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A3F094_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08A3EB18(game);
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

GT_FUNCTION(0x08A3F140u, func_08A3F140, Word, (Game &game, u32 self, Ptr<Object_08A3F140_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A3EBD8(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A3F1ACu, func_08A3F1AC, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A3F1AC_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08A3EBD8(game);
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

GT_FUNCTION(0x08A3F2B4u, func_08A3F2B4, Word, (Game &game, u32 self, Ptr<Object_08A3F2B4_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A3ED6C(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A3F320u, func_08A3F320, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A3F320_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08A3ED6C(game);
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

// 0x08A3F458 (a0 = the destination, a1 = the record whose byte table sits at +0x14, a2 = the holder of the object):
// the virtual slot 0x3C of *a2 is looked up in the byte table of a1+0x14 by func_08B21590, func_08A85B1C formats the
// answer into the string at sp, func_08A76ABC hands that string to a0 and it is destroyed. v0 = a0. A null *a2 trips
// the assert at 0x08CADA48.
GT_FUNCTION(0x08A3F458u, func_08A3F458, Word, (Game &game, Ptr<Object_08A3E9E0> target, u32 a1, Ptr<Object_08A3F458_2> a2)) {
    u32 kept_v1 = 0u;
    const u32 member = a1 + 0x14u;
    const Ptr<Object_08A3F458_object> object = a2->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) gt_core_null_object_check(game);
    kept_v1 = object->f0;
    const u32 slot = word(game, kept_v1 + 0x3Cu);
    const u32 raw = call_pointer(game, slot, {object}).v0;
    const u32 text = func_08B21590(game, member, raw);
    adhoc_new_integer_object(game, address_of(local_0), text);
    func_08A76ABC(game, target, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return target;
}

GT_FUNCTION(0x08A3F4E4u, func_08A3F4E4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3F4ECu, func_08A3F4EC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3F4F4u, func_08A3F4F4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3F4FCu, func_08A3F4FC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3F504u, func_08A3F504, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A3EF7C(game, out, source);
}

GT_FUNCTION(0x08A3F544u, func_08A3F544, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A3EF7C(game, out, source);
}

GT_FUNCTION(0x08A3F584u, func_08A3F584, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3F58Cu, func_08A3F58C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3F594u, func_08A3F594, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3F59Cu, func_08A3F59C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3F5A4u, func_08A3F5A4, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A3F094(game, out, source);
}

GT_FUNCTION(0x08A3F5E4u, func_08A3F5E4, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A3F094(game, out, source);
}

GT_FUNCTION(0x08A3F624u, func_08A3F624, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3F62Cu, func_08A3F62C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3F634u, func_08A3F634, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3F63Cu, func_08A3F63C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3F644u, func_08A3F644, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A3F1AC(game, out, source);
}

GT_FUNCTION(0x08A3F6C4u, MGamePort_GetLogitechAssignMode, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 value = func_08B213F8(game);
    adhoc_new_integer_object(game, address_of(temporary), value);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

GT_FUNCTION(0x08A3F70Cu, func_08A3F70C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3F714u, func_08A3F714, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3F71Cu, func_08A3F71C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3F724u, func_08A3F724, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3F72Cu, func_08A3F72C, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A3F320(game, out, source);
}

// --- 0x08A3F7AC: MGamePort::update (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3F7ACu, MGamePort_update, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A3F76C(game, &holder, source);
                                    const Ptr<Object_08A3EC10> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A3EC10(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// 0x08A3F7F8 (size 0x98): func_08A3EA24, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A3F7F8u, func_08A3F7F8, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A3E9E0> object = func_08A5BC20(game, 0x98u, 4u);
    func_08A3EA24(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A3F848u, func_08A3F848, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A3E9E0> object = func_08A5BC20(game, 0x98u, 0x4u);
    func_08A3EA24(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

// 0x08A3F898 (size 0x38): func_08A3EADC, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A3F898u, func_08A3F898, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A3EA98> object = func_08A5BC20(game, 0x38u, 4u);
    func_08A3EADC(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A3F8E8u, func_08A3F8E8, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A3EA98> object = func_08A5BC20(game, 0x38u, 0x4u);
    func_08A3EADC(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

// 0x08A3F938 (size 0x108): func_08A3EB94, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A3F938u, func_08A3F938, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A3EB50> object = func_08A5BC20(game, 0x108u, 4u);
    func_08A3EB94(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A3F988u, func_08A3F988, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A3EB50> object = func_08A5BC20(game, 0x108u, 0x4u);
    func_08A3EB94(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A3FF6Cu, func_08A3FF6C, Word, (Game &game, Ptr<Object_08A3E9E0> self)) {
    self->f0 = methods_08CD0F70;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A3FF7Cu, func_08A3FF7C, Word, (Game &game, Ptr<Object_08A3E9E0> self)) {
    self->f0 = methods_08CD0F70;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A3FF8Cu, func_08A3FF8C, Void, (Game &game, Ptr<Object_08A3E9E0> self)) {
    self->f0 = methods_08CD0F70;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A3FFC8u, func_08A3FFC8, Word, (Game &game, Ptr<Object_08A3EA98> self)) {
    self->f0 = methods_08CD1080;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A3FFD8u, func_08A3FFD8, Word, (Game &game, Ptr<Object_08A3EA98> self)) {
    self->f0 = methods_08CD1080;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A3FFE8u, func_08A3FFE8, Void, (Game &game, Ptr<Object_08A3EA98> self)) {
    self->f0 = methods_08CD1080;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game
