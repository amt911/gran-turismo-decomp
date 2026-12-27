// Functions from 08A60000 on, in address order.
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08A97A6C(slot, word(self + 0x14) == 0) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A603F4u, func_08A603F4, Word, (Game &game, Ptr<Object_08A603F4> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 value = self->f14;
    adhoc_new_bool_object(game, slot, value < 1u ? 1u : 0u);
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// 0x08A5FA8C(slot, -word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A6043Cu, func_08A6043C, Word, (Game &game, Ptr<Object_08A6043C> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 value = self->f14;
    func_08A5FA8C(game, slot, 0u - value);
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// 0x08A5FA8C(slot, word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A60484u, func_08A60484, Word, (Game &game, Ptr<Object_08A60484> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 value = self->f14;
    func_08A5FA8C(game, slot, value);
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

GT_FUNCTION(0x08A604CCu, func_08A604CC, Word, (Game &game, Ptr<Object_08A604CC> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = 4u == 4u ? self->f14
                  : 4u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 1u;
    if (4u == 4u) self->f14 = stepped;
    else if (4u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    func_08A5FA8C(game, slot, true ? stepped : old);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A60520u, func_08A60520, Word, (Game &game, Ptr<Object_08A60520> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = 4u == 4u ? self->f14
                  : 4u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 0xFFFFFFFFu;
    if (4u == 4u) self->f14 = stepped;
    else if (4u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    func_08A5FA8C(game, slot, true ? stepped : old);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A60574u, func_08A60574, Word, (Game &game, Ptr<Object_08A60574> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = 4u == 4u ? self->f14
                  : 4u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 1u;
    if (4u == 4u) self->f14 = stepped;
    else if (4u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    func_08A5FA8C(game, slot, false ? stepped : old);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A605C8u, func_08A605C8, Word, (Game &game, Ptr<Object_08A605C8> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = 4u == 4u ? self->f14
                  : 4u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 0xFFFFFFFFu;
    if (4u == 4u) self->f14 = stepped;
    else if (4u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    func_08A5FA8C(game, slot, false ? stepped : old);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// 0x08A5FA8C(slot, ~word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A6089Cu, func_08A6089C, Word, (Game &game, Ptr<Object_08A6089C> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 value = self->f14;
    func_08A5FA8C(game, slot, ~value);
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

GT_FUNCTION(0x08A60A90u, func_08A60A90, Word, (Game &game, Ptr<Object_08A5F3B8> out, Ptr<Object_08A60A90_1> source)) {
    // Returns in a0 a string built from a1's field, releasing the temporary.
    Frame frame(game, 0x20u);
    func_08AAB5DC(game, frame.at(4u));
    func_08AAB8F0(game, frame.at(4u), source->f14);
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

GT_FUNCTION(0x08A60BB0u, func_08A60BB0, Word, (Game &game)) {
    return word(game, 0x08CFF1D4u);
}

GT_FUNCTION(0x08A60BBCu, func_08A60BBC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF1D4u, answer);
    return result;
}

GT_FUNCTION(0x08A60BE0u, func_08A60BE0, Word, (Game &game)) {
    put(game, 0x08CFF1D4u, 0u);
    return ((0x08CFF1D4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A60BECu, func_08A60BEC, Word, (Game &game)) {
    return func_08A60BB0(game);
}

GT_FUNCTION(0x08A60BF4u, func_08A60BF4, Word, (Game &, Ptr<Object_08A60BF4> self)) {
    return self + 20u;
}

GT_FUNCTION(0x08A60BFCu, func_08A60BFC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF1C0u, 0x08CB017Cu, 0x20u, 0x08A60BBCu, 0x08A61438u, 0x08A60BE0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A60C58u, func_08A60C58, Word, (Game &game, u32 out, Ptr<Object_08A60C58_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A60BEC(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A60CC4u, func_08A60CC4, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A60CCCu, func_08A60CCC, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A60CD4u, func_08A60CD4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A60CDCu, func_08A60CDC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A60CE4u, func_08A60CE4, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A60CE4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A60BEC(game);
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

GT_FUNCTION(0x08A60D90u, func_08A60D90, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A60CE4(game, out, source);
}

GT_FUNCTION(0x08A60DD0u, func_08A60DD0, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A60CE4(game, self, argument_value);
}

GT_FUNCTION(0x08A60ED0u, func_08A60ED0, Word, (Game &game, Ptr<Object_08808608> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A60E10> block = func_08A5BC20(game, 0x20u, 4u);
    func_08A60E10(game, block);
    put(game, frame.at(0u), block);
    const u32 result = func_08A76AB4(game, self, frame.at(0u));
    return result;
}

GT_FUNCTION(0x08A60F20u, func_08A60F20, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A60E10> object = func_08A5BC20(game, 0x20u, 0x4u);
    func_08A60E10(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A60F70u, func_08A60F70, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A60F20(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// ---- 0x08A61240 ----
// vtable 0x08CD2468 at +0; 0x08C1F510(this + 0x18), 0x08A5B9EC(this + 0x14), then 0x08A780B0(this).
GT_FUNCTION(0x08A61240u, func_08A61240, Word, (Game &game, Ptr<Object_08A60E10> self)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CD2468u;
    func_08C1F510(game, self + 0x18u);
    gt_core_holder_destroy(game, address_of(self->f14));
    frame.close();
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// 0x08A612C0 (a0 = this): the vtable at +0, 0x08C1F510(this + 0x18), 0x08A5B9EC(this + 0x14), 0x08A780B0(this), then
// the release of the whole object in a tail call.
GT_FUNCTION(0x08A612C0u, func_08A612C0, Void, (Game &game, Ptr<Object_08A60E10> self)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CD2468u;
    func_08C1F510(game, self + 0x18u);
    gt_core_holder_destroy(game, address_of(self->f14));
    func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    frame.close();
    func_08A5BC54(game, self);
}

// 0x08A6152C (76 B): base init, a list head at +0x18 that points to itself; v0 = a0 + 0x18.
GT_FUNCTION(0x08A6152Cu, func_08A6152C, Word, (Game &game, Ptr<Object_08A60E10> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CD2468u;
    func_08A61BC0(game, address_of(self->f14), 0x08CF6ED8u);
    const Ptr<Object_08C1F510> head = self + 0x18u;
    self->f14.f0[1u] = head;
    head->f4 = head;
    return head;
}

GT_FUNCTION(0x08A61578u, func_08A61578, Word, (Game &game)) {
    return word(game, 0x08CFF1F4u);
}

GT_FUNCTION(0x08A61584u, func_08A61584, Word, (Game &game, Ptr<Object_08A61584> self, Ptr<Object_08A61584_1> a1)) {
    return func_08A728A0(game, self->f3C, a1);
}

GT_FUNCTION(0x08A6158Cu, func_08A6158C, Word, (Game &game, Ptr<Object_08A61584> self)) {
    return func_08A72708(game, self->f3C);
}

GT_FUNCTION(0x08A61594u, func_08A61594, Word, (Game &game, Ptr<Object_08A61584> self)) {
    return func_08A72724(game, self->f3C);
}

GT_FUNCTION(0x08A6159Cu, func_08A6159C, Word, (Game &game, Ptr<Object_08A61584> a0, u32 a1)) {
    if (static_cast<s32>(a1) <= 0) {
        return 0u;
    }
    return func_08A7273C(game, a0->f3C, a1);
}

GT_FUNCTION(0x08A615B4u, func_08A615B4, Void, (Game &game, Ptr<Object_08A615B4> self, u32 a1)) {
    func_08A728FC(game, self->f3C, a1);
}

GT_FUNCTION(0x08A615BCu, func_08A615BC, Void, (Game &game, Ptr<Object_08A615B4> self, u32 a1)) {
    func_08A729F8(game, self->f3C, a1);
}

GT_FUNCTION(0x08A615C4u, func_08A615C4, Word, (Game &, Ptr<Object_08A615C4> self)) {
    return self + 76u;
}

GT_FUNCTION(0x08A615CCu, func_08A615CC, Word, (Game &game, Ptr<Object_08A615CC> self)) {
    return self->f50;
}

GT_FUNCTION(0x08A615D4u, func_08A615D4, Void, (Game &game, Ptr<Object_08A61584> self, Ptr<Object_08A61584> value)) {
    self->f50 = value;
}

GT_FUNCTION(0x08A615DCu, func_08A615DC, Word, (Game &game)) {
    return func_08A61578(game);
}

GT_FUNCTION(0x08A615E4u, func_08A615E4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF1F4u, answer);
    return result;
}

GT_FUNCTION(0x08A61608u, func_08A61608, Word, (Game &game)) {
    put(game, 0x08CFF1F4u, 0u);
    return ((0x08CFF1F4u + 0x8000u) & 0xFFFF0000u);
}

// func_08B1A8D4 with other constants:
GT_FUNCTION(0x08A61614u, func_08A61614, Word, (Game &game)) {
    put8(game, 0x08CFF20Cu, 1u);
    return ((0x08CFF20Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A61624u, func_08A61624, Word, (Game &game, Ptr<Object_08A61584> self)) {
    return self->f30;
}

GT_FUNCTION(0x08A6162Cu, func_08A6162C, Word, (Game &game, Ptr<Object_08A6162C> a0, u32 a1)) {
    return func_08AA6404(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A6163Cu, func_08A6163C, Void, (Game &)) {
}

GT_FUNCTION(0x08A61644u, func_08A61644, Word, (Game &game, Ptr<Object_08A61644> a0, u32 a1)) {
    return func_08AA6404(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A61654u, func_08A61654, Void, (Game &)) {
}

GT_FUNCTION(0x08A6165Cu, func_08A6165C, Word, (Game &game, Ptr<Object_08A6165C> a0, u32 a1)) {
    return func_08AA6394(game, a1, address_of(a0->f8));
}

// func_08908EF0 with other constants:
GT_FUNCTION(0x08A6166Cu, func_08A6166C, Word, (Game &game, Ptr<Object_08A6166C> a0, u32 a1)) {
    return func_08AA6404(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A6167Cu, func_08A6167C, Word, (Game &game, Ptr<Object_08A6167C> a0, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A6168Cu, func_08A6168C, Word, (Game &game, Ptr<Object_08A6168C> a0, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A6169Cu, func_08A6169C, Word, (Game &game, Ptr<Object_08A6169C> a0, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A616ACu, func_08A616AC, Word, (Game &game, Ptr<Object_08A616AC> a0, u32 a1)) {
    return func_08AA6404(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A616BCu, func_08A616BC, Word, (Game &game, Ptr<Object_08A616BC> a0, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A616CCu, func_08A616CC, Word, (Game &game, Ptr<Object_08A616CC> a0, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A616DCu, func_08A616DC, Void, (Game &game, Ptr<Object_08A616DC> a0, Ptr<Object_08A616DC_1> a1)) {
    func_08A75F54(game, address_of(a0->f8), a1);
}

GT_FUNCTION(0x08A616E4u, func_08A616E4, Void, (Game &)) {
}

GT_FUNCTION(0x08A616ECu, func_08A616EC, Void, (Game &)) {
}

GT_FUNCTION(0x08A616F4u, func_08A616F4, Void, (Game &)) {
}

GT_FUNCTION(0x08A616FCu, func_08A616FC, Word, (Game &game, Ptr<Object_08A616FC> a0, u32 a1)) {
    return func_08AA6404(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A6170Cu, func_08A6170C, Void, (Game &)) {
}

// 0x08A17E90: a tail call (a1, a2, a3) or (a1, a3, a2) depending on whether the word under *a0 is non-zero.
// 0x08A61714: stores func_08AA64DC(a1) at +8.
GT_FUNCTION(0x08A61714u, func_08A61714, Word, (Game &game, Ptr<Object_08A61714> self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 value = func_08AA64DC(game, a1);
    self->f8 = value;
    return value;
}

GT_FUNCTION(0x08A61740u, func_08A61740, Word, (Game &game, Ptr<Object_08A61740> a0, Ptr<Object_08A616DC_1> a1)) {
    return func_08AA69A0(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A61750u, func_08A61750, Word, (Game &game, Ptr<Object_08A61750> a0, u32 a1)) {
    return func_08AA6404(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A61760u, func_08A61760, Void, (Game &)) {
}

GT_FUNCTION(0x08A61768u, func_08A61768, Word, (Game &game, Ptr<Object_08A61768> a0, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A61778u, func_08A61778, Void, (Game &game, Ptr<Object_08A61778> a0, Ptr<Object_08A616DC_1> a1)) {
    func_08A75F54(game, address_of(a0->f8), a1);
}

GT_FUNCTION(0x08A617BCu, func_08A617BC, Void, (Game &game, Ptr<Object_08A617BC> a0, Ptr<Object_08A616DC_1> a1)) {
    func_08A75F54(game, address_of(a0->f8), a1);
}

GT_FUNCTION(0x08A61800u, func_08A61800, Word, (Game &game, Ptr<Object_08A61800> a0, Ptr<Object_08A616DC_1> a1)) {
    return func_08AA69A0(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A61810u, func_08A61810, Word, (Game &game, Ptr<Object_08A61810> a0, u32 a1)) {
    return func_08AA6404(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A61820u, func_08A61820, Word, (Game &game, Ptr<Object_08A61820> a0, u32 a1)) {
    return func_08AA6310(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A61830u, func_08A61830, Void, (Game &)) {
}

// func_08A61838(this, x): func_08AA6404(x, this + 0x8); from x's level 12 (+0x28) on, the byte +0xC =
// whether func_08AA64DC(x) is 1.
GT_FUNCTION(0x08A61838u, func_08A61838, Void, (Game &game, Ptr<Object_08A61838> self, Ptr<Object_08A61838_1> x)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    (void)func_08AA6404(game, x, address_of(self->f8));
    answer = static_cast<s32>(x->f28) < 12 ? 1u : 0u;
    if (answer != 0u) return;
    answer_2 = func_08AA64DC(game, x) == 1u ? 1u : 0u;
    self->fC = static_cast<u8>(answer_2);
}

GT_FUNCTION(0x08A61894u, func_08A61894, Word, (Game &game, Ptr<Object_08A61894> a0, u32 a1)) {
    return func_08AA6404(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A618A4u, func_08A618A4, Void, (Game &)) {
}

GT_FUNCTION(0x08A618ACu, func_08A618AC, Word, (Game &game, Ptr<Object_08A618AC> self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08AA6404(game, x, address_of(self->f8));
    }
    return func_08AA6404(game, x, address_of(self->fC));
}

GT_FUNCTION(0x08A618ECu, func_08A618EC, Word, (Game &game, Ptr<Object_08A618EC> a0, u32 a1)) {
    return func_08AA6404(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A618FCu, func_08A618FC, Void, (Game &)) {
}

GT_FUNCTION(0x08A61904u, func_08A61904, Void, (Game &)) {
}

GT_FUNCTION(0x08A6190Cu, func_08A6190C, Void, (Game &)) {
}

GT_FUNCTION(0x08A61914u, func_08A61914, Void, (Game &)) {
}

// func_08A6191C(this, x): the word at +0x8 = func_08AA64DC(x).
GT_FUNCTION(0x08A6191Cu, func_08A6191C, Word, (Game &game, Ptr<Object_08A6191C> self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 value = func_08AA64DC(game, a1);
    self->f8 = value;
    return value;
}

GT_FUNCTION(0x08A61948u, func_08A61948, Void, (Game &)) {
}

GT_FUNCTION(0x08A61950u, func_08A61950, Void, (Game &)) {
}

GT_FUNCTION(0x08A61958u, func_08A61958, Word, (Game &game, Ptr<Object_08A61958> a0, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A61968u, func_08A61968, Word, (Game &game, Ptr<Object_08A61968> a0, u32 a1)) {
    return func_08AA62D4(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A61978u, func_08A61978, Word, (Game &game, Ptr<Object_08A61978> a0, u32 a1)) {
    return func_08AA6298(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A61988u, func_08A61988, Void, (Game &)) {
}

GT_FUNCTION(0x08A61990u, func_08A61990, Void, (Game &)) {
}

GT_FUNCTION(0x08A61998u, func_08A61998, Word, (Game &game, Ptr<Object_08A61998> a0, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A619A8u, func_08A619A8, Word, (Game &game, Ptr<Object_08A619A8> a0, u32 a1)) {
    return func_08AA63CC(game, a1, address_of(a0->f8));
}

GT_FUNCTION(0x08A619B8u, func_08A619B8, Word, (Game &game, Ptr<Object_08A619B8> a0, u32 a1)) {
    return func_08AA65A8(game, a1, address_of(a0->f8));
}

// Sets the vtable and continues with size 8.
GT_FUNCTION(0x08A619C8u, func_08A619C8, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->f0 = 0x08CD3638u;
    func_08A5BB84(game, self);
}

GT_FUNCTION(0x08A619DCu, func_08A619DC, Void, (Game &)) {
}

GT_FUNCTION(0x08A619E4u, func_08A619E4, Word, (Game &game, Ptr<Object_08A619E4> self)) {
    return self->f30;
}

GT_FUNCTION(0x08A619ECu, func_08A619EC, Void, (Game &)) {
}

GT_FUNCTION(0x08A619F4u, func_08A619F4, Void, (Game &)) {
}

// Copies three fields into the output record.
GT_FUNCTION(0x08A61A84u, func_08A61A84, Word, (Game &game, Ptr<Object_08A61A84> self, Ptr<Object_08A61A84_1> out)) {
    const u32 third = self->f3C;
    const u32 first = self->f18;
    const u32 second = self->f34;
    out->f8 = third;
    out->f0 = first;
    out->f4 = second;
    return first;
}

GT_FUNCTION(0x08A61AA0u, func_08A61AA0, Word, (Game &game, u32 self, Ptr<Object_08A61AA0_1> arg)) {
    Frame frame(game, 0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A615DC(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A61B0Cu, func_08A61B0C, Void, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A61B0C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08A615DC(game);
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

GT_FUNCTION(0x08A61BB8u, func_08A61BB8, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A61BC0u, func_08A61BC0, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A61BC8u, func_08A61BC8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A61BD0u, func_08A61BD0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A61BD8u, func_08A61BD8, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A61B0C(game, out, source);
}

GT_FUNCTION(0x08A61C18u, func_08A61C18, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A61B0C(game, out, source);
}

// func_08A61DD4(this, i): +0x38 = &slot i of the table at +0x1C of the object behind +0x34's +0x30 (0
// without +0x34).
GT_FUNCTION(0x08A61DD4u, func_08A61DD4, Word, (Game &game, Ptr<Object_08A61584> self, u32 i)) {
    Ptr<Object_08A61DD4_result> result = 0u;
    Ptr<Object_08A61DD4_result> slot = 0u;
    if (const Ptr<Object_08A905B4> holder = self->f34; holder != 0u) {
        const Ptr<Object_08A61DD4_object> object = holder->f30;
        if (object == 0u) {
            Frame frame(game, 0x10u);
            (void)gt_core_null_object_check(game);
        }
        slot = object->f1C + (i << 2);
    }
    result = slot;
    self->f38 = slot;
    return result;
}

// func_08A61E3C(this, const holder *h): the holder at +0x4C = *h (unless it is that holder).
GT_FUNCTION(0x08A61E3Cu, func_08A61E3C, Word, (Game &game, Ptr<Object_08A61584> a0, Ptr<Object_08A61E3C_1> a1)) {
    const Ptr<Object_08A61E3C_mine> mine = address_of(a0->f4C);
      // v0 holds the address when it returns, and at the tail call
    if (mine != a1) return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(mine), a1->f0);
    return mine;
}

// 0x08A61E58 (a0 = the caller's holder): builds a temporary at sp, and when the object its word 0 points to has a
// non-zero word at +0x50, emits a true bool into sp + 4; then resets a0 and destroys both holders.
GT_FUNCTION(0x08A61E58u, func_08A61E58, Word, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 temp = frame.at(0u) + 4u;
    func_08A61C18(game, frame.at(0u), a1);
    const Ptr<Object_08A61E58_object> object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_bool_object(game, temp, object->f50 != 0u ? 1u : 0u);
    if (out != temp) gt_core_holder_reset(game, out, word(game, temp));
    gt_core_holder_destroy(game, temp);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A62908 (a0 = the object, a1 = the destination): walks the object's list from its end back to its begin (the words at +0x28 and +0x24).
// Each entry's slot 0x14 is called with the stack vector at sp+8; when it returns nonzero, 0x08A93500 and 0x08A767EC (with the destination and
// the text 0x08CB0360) take the vector's text, and the text is released by 0x08B60804 and 0x08B8542C unless it is the empty sentinel 0x08D74FD0.
GT_FUNCTION(0x08A62908u, func_08A62908, Void, (Game &game, Ptr<Object_08A62908> object, Ptr<Object_08A62908_1> destination)) {
    Frame frame(game, 0x40u);
    const u32 begin = object->f24;
    const Ptr<u32> end = object->f28;
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    if (end == begin) return;
    const u32 vector = frame.at(8u);
    constexpr u32 empty_header = 0x08D74FD0u;
    u32 position = end;
    do {
        position -= 4u;
        const Ptr<Object_08A62908_element> element = *Ptr<u32>{position};
        const Ptr<Object_08A62908_vtable> vtable = element->f0;
        const u32 method = vtable->f14;
        if (call_pointer(game, method, {element, vector}).v0 != 0u) {
            func_08A93500(game, frame.at(4u), vector);
            func_08A767EC(game, destination, 0x08CB0360u, word(game, frame.at(4u)), word(game, frame.at(8u)));
            const u32 text = word(game, frame.at(4u));
            const u32 header = text - 0xCu;
            if (header != empty_header) {
                if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
                    func_08B8542C(game, header);
                }
            }
        }
    } while (begin != position);
}

GT_FUNCTION(0x08A62AB8u, func_08A62AB8, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A629FC> object = func_08A5BC20(game, 0x5Cu, 0x4u);
    func_08A629FC(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A62B08u, func_08A62B08, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A62AB8(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A62B48u, func_08A62B48, Word, (Game &game, Ptr<Object_08808608> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A629FC> block = func_08A5BC20(game, 0x5Cu, 4u);
    func_08A629FC(game, block);
    put(game, frame.at(0u), block);
    const u32 result = func_08A76AB4(game, self, frame.at(0u));
    return result;
}

// func_08A62C54(this, x) -> the index of a new 8-byte scope {0x08CD36A0, the previous +0x30} pushed on the
// vector at +0x24 (func_08C22ED8 grows it); +0x30 = x, then func_08A615D4(this, 3).
GT_FUNCTION(0x08A62C54u, func_08A62C54, Void, (Game &game, Ptr<Object_08A61584> self, u32 x)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08C1F65C> scope = func_08A5BC20(game, 8u, 4u);
    scope->f0 = 0x08CD36A0u;
    scope->f4 = self->f30;
    self->f30 = x;
    const Ptr<Object_08A62C54_end> end = pointer_cast<Object_08A62C54_end>(self->f24.f4);
    const auto index = static_cast<u32>(static_cast<s32>(end - self->f24.f0) >> 2);
    put(game, frame.at(0u), scope);
    if (end == self->f24.f8) {
        (void)func_08C22ED8(game, address_of(self->f24), pointer_cast<Object_08C22ED8_1>(end), frame.at(0u));
    } else {
        if (end != 0u) end->f0 = scope;
        self->f24.f4 = end + 4u;
    }
    (void)func_08A615D4(game, self, 3u);
}

// func_08A62DC8(vm, holder, self_value, argc, argv): the script VM calls the function in `holder` (its first word).
// A 0x24-byte call frame (vtable D_08CD36C0, func_08A5BC20) keeps the VM's state: +0x30 code, +0x34 function, +0x38,
// +0x3C locals, +0x48 stack mark, +0x18, and two empty strings. The VM then takes the function (+0x30 = its code
// object +0x14 when that has a +4, else 0; +0x34 = the function, func_08A5BA28), func_08A61DD4(vm, 0), new locals
// func_08A72818(code+0x18, captures, code+0x14, code+0x10) at +0x3C, depth +0x40 + 1, stack mark +0x48 and an empty
// result at +0x4C (func_08A76AA0). Each parameter (12-byte entries at function+0x18: +4 the local's index, +8 the
// default) gets its argument (func_08A84910(value, parameter, &argument, &scratch), func_08A729A4(locals, index,
// value)), or its default when the call is short; with the code's varargs flag (+0x39) the last one gets an array of
// the remaining arguments (func_08A98C1C / func_08A98A70). `self_value` goes to the local code+0xC and each capture
// (function+0x24) its value; +0x14 = the code's entry (+0x28). The frame is pushed on the vector vm+0x24
// (func_08C22ED8 when full) and func_08A615D4(vm, 3) runs it. Answers the frame's index.
GT_FUNCTION(0x08A62DC8u, func_08A62DC8, Word, (Game &game, Ptr<Object_08A61584> vm, Ptr<Object_08808608> holder, u32 self_value, s32 argc, u32 argv)) {
    Frame frame(game, 0xB0u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    const auto checked = [&](u32 object, u32 message) {
        if (object == 0u) (void)gt_core_null_object_check(game);
        return object;
    };
    constexpr u32 kFunctionMessage = 0x08CB02F0u;
    constexpr u32 kCodeMessage = 0x08CB02A4u;
    const auto function = [&] { return checked(holder->f0[0u], kFunctionMessage); };
    const auto code_of = [&](Ptr<Object_08A905B4> object) { return checked(object->f30, kCodeMessage); };
    const Ptr<Object_08C1F654> saved = func_08A5BC20(game, 0x24u, 4u);
    put(game, sp(0x5Cu), saved);
    saved->f0 = 0x08CD36C0u;
    saved->f4 = vm->f30;
    saved->f8 = vm->f34;
    saved->fC = vm->f38;
    saved->f10 = vm->f3C;
    saved->f1C = 0x08D74FDCu;
    saved->f14 = vm->f48;
    saved->f18 = 0x08D74FDCu;
    saved->f20 = vm->f18;
    {
        const Ptr<Object_08A62DC8_entry> entry = word(game, function() + 0x14u);
        vm->f30 = entry != 0u && entry->f4 != 0u ? entry.address : 0u;
    }
    {
        const Ptr<Object_08A905B4> taken = function();
        vm->f34 = taken;
        gt_core_object_retain(game, taken);
    }
    func_08A61DD4(game, vm, 0u);
    const Ptr<Object_08A62DC8_captures> captures = function() + 0x24u;  // a vector of 12-byte entries
    put(game, sp(0x58u), captures);
    {
        const Ptr<Object_08A62DC8_code_a> code_a = code_of(vm->f34);
        const u32 count = static_cast<u32>(signed_of(captures->f4 - captures->f0) >> 2) * 0xAAAAAAABu;
        const Ptr<Object_08A62DC8_code_b> code_b = code_of(vm->f34);
        const Ptr<Object_08A62DC8_code_c> code_c = code_of(vm->f34);
        vm->f3C = func_08A72818(game, code_a->f18, count, code_b->f14, code_c->f10);
    }
    vm->f40 += 1u;
    const Ptr<Object_08C22ED8> stack = address_of(vm->f24);
    put(game, sp(0x60u), stack);
    vm->f48 = static_cast<u32>(signed_of(stack->f4 - vm->f24.f0) >> 2) + 1u;
    func_08A76AA0(game, sp(0x44u));
    if (vm + 0x4Cu != sp(0x44u)) (void)gt_core_holder_reset(game, vm + 0x4Cu, word(game, sp(0x44u)));
    gt_core_holder_destroy(game, sp(0x44u));
    // local `index` of the locals = func_08A84910(parameter, source, scratch): the value built in `value`
    const auto bind = [&](Ptr<Object_08A84910_1> parameter, u32 source, u32 value, u32 scratch) {
        const Ptr<Object_08A726B0> locals = vm->f3C;
        const u32 index = parameter->f4;
        func_08A76AA0(game, scratch);
        func_08A84910(game, value, parameter, source, scratch);
        func_08A729A4(game, locals, index, value);
    };
    const auto release = [&](std::initializer_list<u32> slots) {
        for (const u32 slot : slots) (void)gt_core_holder_destroy(game, slot);
    };
    const Ptr<Object_08A62DC8_parameters> parameters = address_of(vm->f34->f18);
    put(game, sp(0x54u), parameters);
    if (parameters->f0 != parameters->f4) {
        const s32 count = signed_of(static_cast<u32>(signed_of(parameters->f4 - parameters->f0) >> 2) * 0xAAAAAAABu);
        const s32 last = count - 1;
        put(game, sp(0x50u), static_cast<u32>(last));
        const auto parameter = [&](s32 i) { return parameters->f0 + static_cast<u32>(i) * 12u; };
        const auto varargs = [&] {
            (void)function();
            return u8_at(game, code_of(holder->f0[0u]) + 0x39u) != 0u;
        };
        if (argc >= count) {
            for (s32 i = 0; i < last; ++i) {
                bind(parameter(i), argv + static_cast<u32>(i) * 4u, sp(0x40u), sp(0x3Cu));
                release({sp(0x40u), sp(0x3Cu)});
            }
            if (varargs()) {
                const u32 extra = static_cast<u32>(argc - last);
                func_08A98C1C(game, sp(0x48u), extra);
                for (u32 k = 0u; signed_of(extra) > 0 && k != extra; ++k) {
                    const Ptr<Object_08808608> slot = word(game, word(game, sp(0x48u)) + 0x14u) + k * 4u;
                    const Ptr<Object_08A62DC8_source> source = argv + static_cast<u32>(last) * 4u + k * 4u;
                    if (source != slot) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), source->f0);
                }
                bind(parameter(last), sp(0x48u), sp(0x30u), sp(0x2Cu));
                release({sp(0x30u), sp(0x2Cu), sp(0x48u)});
            } else {
                bind(parameter(last), argv + static_cast<u32>(last) * 4u, sp(0x38u), sp(0x34u));
                release({sp(0x38u), sp(0x34u)});
            }
        } else {
            for (s32 i = 0; i < argc; ++i) {
                bind(parameter(i), argv + static_cast<u32>(i) * 4u, sp(0x28u), sp(0x24u));
                release({sp(0x28u), sp(0x24u)});
            }
            for (s32 i = argc; i < last; ++i) {
                bind(parameter(i), parameter(i) + 8u, sp(0x20u), sp(0x1Cu));
                release({sp(0x20u), sp(0x1Cu)});
            }
            if (varargs()) {
                func_08A98A70(game, sp(0xCu));
                bind(parameter(last), sp(0xCu), sp(0x10u), sp(8u));
                release({sp(0x10u), sp(8u), sp(0xCu)});
            } else {
                bind(parameter(last), parameter(last) + 8u, sp(0x18u), sp(0x14u));
                release({sp(0x18u), sp(0x14u)});
            }
        }
    }
    {
        const Ptr<Object_08A726B0> locals = vm->f3C;
        func_08A729A4(game, locals, word(game, code_of(vm->f34) + 0xCu), self_value);
    }
    if (captures->f0 != captures->f4) {
        const s32 count = signed_of(static_cast<u32>(signed_of(captures->f4 - captures->f0) >> 2) * 0xAAAAAAABu);
        for (s32 k = 0; k < count; ++k) {
            const Ptr<Object_08A84910_1> capture = captures->f0 + static_cast<u32>(k) * 12u;
            bind(capture, capture + 8u, sp(4u), sp(0u));
            release({sp(4u), sp(0u)});
        }
    }
    vm->f14 = word(game, code_of(vm->f34) + 0x28u);
    put(game, sp(0x4Cu), saved);
    const Ptr<Object_08C1FC00_1> end = stack->f4;
    const u32 index = static_cast<u32>(signed_of(end - stack->f0) >> 2);
    if (end == stack->f8) {
        func_08C22ED8(game, stack, pointer_cast<Object_08C22ED8_1>(end), sp(0x4Cu));
    } else {
        if (end != 0u) end->f0 = saved;
        stack->f4 = stack->f4 + 4u;
    }
    func_08A615D4(game, vm, 3u);
    return index;
}

} // namespace gt::game
