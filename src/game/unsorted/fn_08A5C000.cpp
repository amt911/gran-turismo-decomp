// Functions from 08A5C000 on, in address order.
#include "gt/types/0896.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_08A5CB28() -> the object of the current thread in the map at 0x08CFF120: found, or a new 8-byte object (func_08B62344, func_08AA4294) inserted
// under the key func_08B2E750() (func_08C1ED14 / func_08C1EEEC), all under the lock func_08A5BC88().
GT_FUNCTION(0x08A5CB28u, func_08A5CB28, Word, (Game &game)) {
    constexpr Ptr<Object_089BA6E8_2> kMap = 0x08CFF120u;
    constexpr u32 kEnd = 0x08CFF124u;
    Frame frame(game, 0x30u);
    put(game, frame.at(0u), func_08B2E750(game));
    const u32 lock = func_08A5BC88(game);
    (void)gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B5F174> node = func_08C1ECC0(game, pointer_cast<Object_08C1ECC0>(kMap), frame.at(0u));
    u32 object;
    if (node != kEnd) {
        object = node->f10.f4;
    } else {
        object = static_cast<u32>(func_08B62344(game, 8u));
        (void)func_08AA4294(game, object);
        const Ptr<Object_08B5F174> position = func_08C1ED14(game, kMap, frame.at(0u));
        const u32 key = word(game, frame.at(0u));
        if (position != kEnd && !(static_cast<s32>(key) < static_cast<s32>(position->f10.f0))) {
            position->f10.f4 = object;
        } else {
            put(game, frame.at(4u), key);
            put(game, frame.at(8u), 0u);
            const Ptr<Object_08C1EEEC_result> inserted = func_08C1EEEC(game, kMap, position, frame.at(4u));
            inserted->f14 = object;
        }
    }
    (void)gt_libc_page_heap_heap_unlock(game, lock);
    return object;
}

// func_08A5CC40(x) -> func_08A5CB28(x) + 4.
GT_FUNCTION(0x08A5CC40u, func_08A5CC40, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08A5CB28(game) + 4u;
}

// 0x08A5CC88: 0x08A5CB28(caller's a0) answers a slot; v0 = the word it holds.
GT_FUNCTION(0x08A5CC88u, func_08A5CC88, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08A5CC88_slot> slot = func_08A5CB28(game);
    return slot->f0;
}

GT_FUNCTION(0x08A5CF74u, func_08A5CF74, Word, (Game &game)) {
    return word(game, 0x08CFF17Cu);
}

GT_FUNCTION(0x08A5CF80u, func_08A5CF80, Word, (Game &game)) {
    return func_08A5CF74(game);
}

GT_FUNCTION(0x08A5CF88u, func_08A5CF88, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF17Cu, answer);
    return result;
}

GT_FUNCTION(0x08A5CFACu, func_08A5CFAC, Word, (Game &game)) {
    put(game, 0x08CFF17Cu, 0u);
    return ((0x08CFF17Cu + 0x8000u) & 0xFFFF0000u);
}

// func_08A5CFB8(this, x): func_08A76ACC(this, x), the vtable, then func_08A6972C(this + 0x14, x).
GT_FUNCTION(0x08A5CFB8u, func_08A5CFB8, Void, (Game &game, Ptr<Object_08A5CFB8> self, Ptr<Object_08808608> x)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->f0 = 0x08CCB870u;
    func_08A6972C(game, address_of(self->f14), x);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08A5CFFC (a0 = object, a1 = source): base 0x08A76ACC(object, source), the vtable 0x08CCB870 at +0, then the tail
// call 0x08A6972C(object + 0x14, source) whose answer is v0.
GT_FUNCTION(0x08A5CFFCu, func_08A5CFFC, Word, (Game &game, Ptr<Object_08A5CFB8> self, Ptr<Object_08808608> source)) {
    {
        Frame frame(game, 0x10u);
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f0 = 0x08CCB870u;
    }
    return func_08A6972C(game, address_of(self->f14), source);
}

GT_FUNCTION(0x08A5D040u, func_08A5D040, Word, (Game &game, Ptr<Object_08808608> a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A5D04Cu, func_08A5D04C, Word, (Game &, u32 self)) {
    return self + 20u;
}

// Field 0x4u of the object at +0x14.
GT_FUNCTION(0x08A5D054u, func_08A5D054, Word, (Game &game, Ptr<Object_08A5D054> a0)) {
    const Ptr<Object_08A5D054_object> object = a0->f14;
    return object->f4;
}

GT_FUNCTION(0x08A5D060u, func_08A5D060, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF168u, 0x08CB0008u, 0x18u, 0x08A5CF88u, 0x08A5D184u, 0x08A5CFACu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A5D190u, func_08A5D190, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A5D198u, func_08A5D198, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A5D1A0u, func_08A5D1A0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A5D1A8u, func_08A5D1A8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A5D1B0u, func_08A5D1B0, Word, (Game &game, Ptr<Object_08808608> a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A5D1BCu, func_08A5D1BC, Word, (Game &game, u32 out, Ptr<Object_08A5D1BC_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A5CF80(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A5D228u, func_08A5D228, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A5D228_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A5CF80(game);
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

GT_FUNCTION(0x08A5D2D4u, func_08A5D2D4, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A5D228(game, out, source);
}

GT_FUNCTION(0x08A5D314u, func_08A5D314, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A5D228(game, self, argument_value);
}

GT_FUNCTION(0x08A5D354u, func_08A5D354, Word, (Game &game, Ptr<Object_08A5CFB8> self)) {
    self->f0 = 0x08CCB870u;
    {
        Frame frame(game, 0x10u);
        func_08A69D68(game, address_of(self->f14));
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5D38Cu, func_08A5D38C, Word, (Game &game, Ptr<Object_08A5CFB8> self)) {
    self->f0 = 0x08CCB870u;
    {
        Frame frame(game, 0x10u);
        func_08A69D68(game, address_of(self->f14));
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5D3C4u, func_08A5D3C4, Void, (Game &game, Ptr<Object_08A5CFB8> self)) {
    {
        Frame frame(game, 0x10u);
        {
            self->f0 = 0x08CCB870u;
            func_08A69D68(game, address_of(self->f14));
            func_08A780B0(game, pointer_cast<Object_0881C378>(self));
        }
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A5D40Cu, func_08A5D40C, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x08A5D414u, func_08A5D414, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(a0), a1);
}

GT_FUNCTION(0x08A5D41Cu, func_08A5D41C, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x08A5D424u, func_08A5D424, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return gt_core_holder_copy(game, pointer_cast<Object_08A5BA78>(a0), a1);
}

GT_FUNCTION(0x08A5D42Cu, func_08A5D42C, Word, (Game &game, u32 a0)) {
    return gt_core_holder_copy_2(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A5D438u, func_08A5D438, Word, (Game &game, Ptr<Object_08808608> a0)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u; return gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(a0), kLookupTable); }

GT_FUNCTION(0x08A5D444u, func_08A5D444, Word, (Game &, u32 self)) {
    return self + 12u;
}

GT_FUNCTION(0x08A5D44Cu, func_08A5D44C, Void, (Game &)) {
}

GT_FUNCTION(0x08A5D454u, func_08A5D454, Word, (Game &game, Ptr<Object_08A5D454> a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = a0->fC;
    return word(game, kept_v1 + 4u);
}

// func_08A5D460(this, object): when this->+0x10 (if live) is `object`, resets the key at +0xC to the empty key.
GT_FUNCTION(0x08A5D460u, func_08A5D460, Void, (Game &game, Ptr<Object_08A5D460> self, u32 a1)) {
    constexpr u32 kEmptyKey = 0x08CF6FDCu;
    Ptr<Object_08A54104_height> link = word(game, self + 0x10u);
    if (link != 0u && link->f4 == 0u) link = 0u;
    if (link == a1) func_08A6A23C(game, self + 0xCu, kEmptyKey);
}

// func_08A5D4A0(this, object): this->+0x10 = object, retaining the new one and releasing the old.
GT_FUNCTION(0x08A5D4A0u, func_08A5D4A0, Word, (Game &game, Ptr<Object_08A5D4A0> self, u32 object)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        if (object != 0u) (void)gt_core_object_retain_weak(game, object);
        const u32 old = self->f10;
        result = old;  // v0 ends as the old object, or as the release's result
        if (old != 0u) result = gt_core_object_release_weak(game, old);
    }
    self->f10 = object;
    return result;
}

// func_08A5D50C(holder) -> whether the object it holds is live (func_08A5D4F4).
GT_FUNCTION(0x08A5D50Cu, func_08A5D50C, Word, (Game &game, Ptr<Object_08808608> a0)) {
    const Ptr<Object_08838DA8_1> object = a0->f0[0u];
    u32 result = 0u;
    if (object != 0u) {
        Frame frame(game, 0x10u);
        result = func_08A5D4F4(game, object) != 0u ? 1u : 0u;
    }
    return result;
}

// func_08A5D5A0(this, x): base func_08A5B828(this, x), the vtable, func_08A6972C(this + 0xC, x), clears +0x10.
GT_FUNCTION(0x08A5D5A0u, func_08A5D5A0, Void, (Game &game, Ptr<Object_08A5D544> self, Ptr<Object_08808608> x)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A5B828(game, pointer_cast<Object_08A5B828>(self));
        self->f0 = 0x08CD2578u;
        func_08A6972C(game, address_of(self->fC), x);
    }
    self->fC.f0[1u] = 0u;
}

// 0x08A5D5EC (76 B): base init, a sub-object at +0xC is set up by 0x08A6972C(a1), word +0x10 cleared; v0 = the callee's.
GT_FUNCTION(0x08A5D5ECu, func_08A5D5EC, Word, (Game &game, Ptr<Object_08A5D544> self, Ptr<Object_08808608> value)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08A5B828(game, pointer_cast<Object_08A5B828>(self));
    self->f0 = 0x08CD2578u;
    result = func_08A6972C(game, address_of(self->fC), value);
    self->fC.f0[1u] = 0u;
    return result;
}

// func_08A5D638(this): its destructor — vtable, release +0x10, destroy the holder at +0xC, base destructor.
GT_FUNCTION(0x08A5D638u, func_08A5D638, Word, (Game &game, Ptr<Object_08A5D638> self)) {
    constexpr u32 kVtable2578 = 0x08CD2578u;
    self->f0 = kVtable2578;
    {
        Frame frame(game, 0x10u);
        const u32 held = self->fC.f0[1u];
        if (held != 0u) (void)gt_core_object_release_weak(game, held);
        (void)func_08A69D68(game, address_of(self->fC));
    }
    return func_08A5BB5C(game, address_of(self->f0));
}

// func_08A5D6D0(this): func_08A5B8B8(this), then releases and clears the object at +0x10.
GT_FUNCTION(0x08A5D6D0u, func_08A5D6D0, Void, (Game &game, Ptr<Object_08A5D6D0> self)) {
    Frame frame(game, 0x10u);
    (void)func_08A5B8B8(game);
    const u32 held = self->f10;
    if (held != 0u) (void)gt_core_object_release_weak(game, held);
    self->f10 = 0u;
}

GT_FUNCTION(0x08A5D70Cu, func_08A5D70C, Word, (Game &game)) {
    return word(game, 0x08CFF19Cu);
}

GT_FUNCTION(0x08A5D718u, func_08A5D718, Word, (Game &game)) {
    return func_08A5D70C(game);
}

GT_FUNCTION(0x08A5D720u, func_08A5D720, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF19Cu, answer);
    return result;
}

GT_FUNCTION(0x08A5D744u, func_08A5D744, Word, (Game &game)) {
    put(game, 0x08CFF19Cu, 0u);
    return ((0x08CFF19Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A5D750u, func_08A5D750, Word, (Game &game, Ptr<Object_08A5D750> self, u32, Ptr<Object_08808608> second, u32 third)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f18 = second;
    self->f1C = third;
    self->f0 = 0x08CB8688u;
    return 0x08CB8688u;
}

// 0x08A5D7F0 (76 B): copies the +0x18/+0x1C pair of a1 into a0 and sets vtable 0x08CB8688; v0 = the copied first word.
GT_FUNCTION(0x08A5D7F0u, func_08A5D7F0, Word, (Game &game, Ptr<Object_08A5D750> dst, Ptr<Object_08A5D7F0_1> src)) {
    Frame frame(game, 0x10u);
    func_08A782D8(game, pointer_cast<Object_0881C378>(dst), src);
    const Ptr<Object_08808608> first = src->f18.f0[0u];
    const u32 second = src->f18.f0[1u];
    dst->f18 = first;
    dst->f1C = second;
    dst->f0 = 0x08CB8688u;
    return first;
}

// 0x08A5D83C (76 B): the same body as 0x08A5D7F0.
GT_FUNCTION(0x08A5D83Cu, func_08A5D83C, Word, (Game &game, Ptr<Object_08A5D750> dst, Ptr<Object_08A5D7F0_1> src)) {
    Frame frame(game, 0x10u);
    func_08A782D8(game, pointer_cast<Object_0881C378>(dst), src);
    const Ptr<Object_08808608> first = src->f18.f0[0u];
    const u32 second = src->f18.f0[1u];
    dst->f18 = first;
    dst->f1C = second;
    dst->f0 = 0x08CB8688u;
    return first;
}

GT_FUNCTION(0x08A5D8D4u, func_08A5D8D4, Void, (Game &game, Ptr<Object_08A5D8D4> a0, u32, u32 a2, u32 a3)) {
    a0->f18 = a2;
    a0->f1C = a3;
}

GT_FUNCTION(0x08A5D8E0u, func_08A5D8E0, Void, (Game &)) {
}

GT_FUNCTION(0x08A5D8E8u, func_08A5D8E8, DoubleWord, (Game &game, Ptr<Object_08A5D8E8> a0)) {
    return pair(a0->f18, a0->f1C);
}

// Whether either of the words at +0x18 and +0x1C is non-zero.
GT_FUNCTION(0x08A5D8F4u, func_08A5D8F4, Word, (Game &game, Ptr<Object_08A5D750> a0)) {
    const u32 high = a0->f1C;
    const Ptr<Object_08808608> low = a0->f18;
    return (low | high) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A5D918u, func_08A5D918, Word, (Game &game, Ptr<Object_08A5D750> self)) {
    return self->f18;
}

// func_08931970 with other constants:
GT_FUNCTION(0x08A5D920u, func_08A5D920, DoubleWord, (Game &game, Ptr<Object_08A5D750> a0)) {
    return pair(a0->f18, a0->f1C);
}

GT_FUNCTION(0x08A5D92Cu, func_08A5D92C, Word, (Game &game, Ptr<Object_08A5D750> self)) {
    return u8_at(game, self + 24u);
}

// The halfword at +0x18.
GT_FUNCTION(0x08A5D934u, func_08A5D934, Word, (Game &game, Ptr<Object_08A5D750> a0)) {
    return u16_at(game, a0 + 0x18u);
}

GT_FUNCTION(0x08A5D93Cu, func_08A5D93C, Word, (Game &game, Ptr<Object_08A5D750> self)) {
    return self->f18;
}

GT_FUNCTION(0x08A5D944u, func_08A5D944, DoubleWord, (Game &game, Ptr<Object_08A5D750> a0)) {
    return pair(a0->f18, a0->f1C);
}

// Templates of their families (the members are the batch 148 rows below).
GT_FUNCTION(0x08A5DA68u, func_08A5DA68, Word, (Game &game, Ptr<Object_08A5D750> self, u32 index)) {
    u32 kept_v1 = 0u;
    u32 count;
    {
        Frame frame(game, 0x10u);
        count = call_pointer(game, self->f0->fD8, {self, index}).v0;
    }
    kept_v1 = index < count ? self + 24u + index : 0u;
    return kept_v1;
}

GT_FUNCTION(0x08A5DB74u, func_08A5DB74, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF188u, 0x08CB0088u, 0x20u, 0x08A5D720u, 0x08A5F244u, 0x08A5D744u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A5DBD0u, func_08A5DBD0, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A5DBD8u, func_08A5DBD8, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A5DBE0u, func_08A5DBE0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A5DBE8u, func_08A5DBE8, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A5DC48u, func_08A5DC48, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A5DC48_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A5D718(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08AA2330(game, made, source);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A5DDCCu, func_08A5DDCC, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A5DC48(game, self, argument_value);
}

// 0x08A5DE78 (a0 = self, a1 kept by the allocator's a1 = 4, a2, a3): allocate 0x20, construct, store the block, consume.
GT_FUNCTION(0x08A5DE78u, func_08A5DE78, Word, (Game &game, Ptr<Object_08808608> self, u32, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08A5D7A0> block = func_08A5BC20(game, 0x20u, 4u);
    adhoc_construct_long(game, block, 4u, a2, a3);
    put(game, sp, block);
    return func_08A76AB4(game, self, sp);
}

// 0x08A5E018 (a0 = container): allocates 0x20 bytes (alignment 4), constructs with 0x08A5D7A0(block, 0, 0, 0), then
// 0x08A76AB4(this, &block). v0 = that last call's answer.
GT_FUNCTION(0x08A5E018u, func_08A5E018, Word, (Game &game, Ptr<Object_08808608> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A5D7A0> allocated = func_08A5BC20(game, 0x20u, 4u);
    adhoc_construct_long(game, allocated, 0u, 0u, 0u);
    put(game, frame.at(0u), allocated);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A5E070u, func_08A5E070, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<Object_08A5D7A0> node = func_08A5BC20(game, 0x20u, 4u);
    adhoc_construct_long(game, node, 4u, 0u, 0u);
    put(game, slot, node);
    func_08A76AB4(game, out, slot);
}

GT_FUNCTION(0x08A5E0C8u, func_08A5E0C8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A5E070(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A5E108u, func_08A5E108, Word, (Game &game, Ptr<Object_08A5D750> self)) {
    self->f0 = 0x08CB8688u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5E118u, func_08A5E118, Word, (Game &game, Ptr<Object_08A5D750> self)) {
    self->f0 = 0x08CB8688u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5E128u, func_08A5E128, Void, (Game &game, Ptr<Object_08A5D750> self)) {
    self->f0 = 0x08CB8688u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A5E680u, func_08A5E680, Void, (Game &game, Ptr<Object_08A5E680> self, u32 out, u32, Ptr<Object_08A5E680_3> a3)) {
    char mode = '=';
    const Ptr<Object_08A5E680_object> object = a3->f0;
    const u32 low = self->f18;
    const u32 high = self->f1C;
    Frame frame(game, 0x30u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    high_word_before(game, object->f0);  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult other = call_pointer(game, object->f0->f50, {object});
    const bool same = other.v0 == low && other.v1 == high;
    const bool flag = mode == '=' ? same : mode == '!' ? !same : high < other.v1 || (high == other.v1 && low < other.v0);
    (void)adhoc_new_bool_object(game, frame.at(0u), flag ? 1u : 0u);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// 64-bit comparison (compare_u64_value): func_08A5E71C (not equal).
GT_FUNCTION(0x08A5E71Cu, func_08A5E71C, Void, (Game &game, Ptr<Object_08A5E71C> self, u32 out, u32, Ptr<Object_08A5E71C_3> a3)) {
    char mode = '!';
    const Ptr<Object_08A5E71C_object> object = a3->f0;
    const u32 low = self->f18;
    const u32 high = self->f1C;
    Frame frame(game, 0x30u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    high_word_before(game, object->f0);  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult other = call_pointer(game, object->f0->f50, {object});
    const bool same = other.v0 == low && other.v1 == high;
    const bool flag = mode == '=' ? same : mode == '!' ? !same : high < other.v1 || (high == other.v1 && low < other.v0);
    (void)adhoc_new_bool_object(game, frame.at(0u), flag ? 1u : 0u);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// 64-bit comparisons (compare_u64_value): func_08A5E91C (less), func_08A5E680 (equal).
GT_FUNCTION(0x08A5E91Cu, func_08A5E91C, Void, (Game &game, Ptr<Object_08A5E91C> self, u32 out, u32, Ptr<Object_08A5E91C_3> a3)) {
    char mode = 'l';
    const Ptr<Object_08A5E91C_object> object = a3->f0;
    const u32 low = self->f18;
    const u32 high = self->f1C;
    Frame frame(game, 0x30u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    high_word_before(game, object->f0);  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult other = call_pointer(game, object->f0->f50, {object});
    const bool same = other.v0 == low && other.v1 == high;
    const bool flag = mode == '=' ? same : mode == '!' ? !same : high < other.v1 || (high == other.v1 && low < other.v0);
    (void)adhoc_new_bool_object(game, frame.at(0u), flag ? 1u : 0u);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A5EACCu, func_08A5EACC, Word, (Game &game, Ptr<Object_08A5EACC> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 negated_low = 0u - self->f18;
    const u32 borrow = negated_low != 0u ? 1u : 0u;
    const u32 negated_high = 0u - self->f1C - borrow;
    adhoc_new_long_object(game, slot, borrow, negated_low, negated_high);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// 0x08A5DEE8(slot, a1, word(self + 0x18), word(self + 0x1C)) fills the frame slot; then out is rebuilt from the slot
// (unless it is the slot) and the slot released.
GT_FUNCTION(0x08A5EB24u, func_08A5EB24, Word, (Game &game, Ptr<Object_08A5EB24> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    adhoc_new_long_object(game, slot, out, self->f18, self->f1C);
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// 0x08A5EB6C: bumps the 64-bit counter at self+0x18 / self+0x1C, passes (carry, low, high) to 0x08A5DEE8 over the local frame, pushes
// the frame value into holder (0x08A5BAD8 when holder is not the frame) and releases the frame with 0x08A5B9EC.
GT_FUNCTION(0x08A5EB6Cu, func_08A5EB6C, Word, (Game &game, Ptr<Object_08A5EB6C> self, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 low = self->f18;
    const u32 next = low + 1u;
    const u32 carry = next < low ? 1u : 0u;
    const u32 high = carry + self->f1C;
    self->f18 = next;
    self->f1C = high;
    adhoc_new_long_object(game, frame.at(0u), carry, next, high);
    if (holder != frame.at(0u)) gt_core_holder_reset(game, holder, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A5ECF4 (a0 = the object, a1 = the destination, a3 = the source): the 64-bit word at +0x18 of the object ANDed
// with what the object at *a3 returns from its virtual at +0x50 (v0 / v1); 0x08A5DEE8(sp, a1, low, high) builds the
// value, then it is assigned into *a1 and destroyed.
GT_FUNCTION(0x08A5ECF4u, func_08A5ECF4, Word, (Game &game, Ptr<Object_08A5ECF4> self, u32 destination, u32, Ptr<Object_08A5ECF4_3> source)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08A5ECF4_object> object = source->f0;
    const u32 low = self->f18;
    const u32 high = self->f1C;
    if (object == 0u) gt_core_null_object_check(game);
    high_word_before(game, object->f0);  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult limits = call_pointer(game, object->f0->f50, {object});
    adhoc_new_long_object(game, frame.at(0u), limits.a1, low & limits.v0, high & limits.v1);
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A5EE14: the same with an exclusive OR.
GT_FUNCTION(0x08A5EE14u, func_08A5EE14, Word, (Game &game, Ptr<Object_08A5EE14> self, u32 destination, u32, Ptr<Object_08A5EE14_3> source)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08A5EE14_object> object = source->f0;
    const u32 low = self->f18;
    const u32 high = self->f1C;
    if (object == 0u) gt_core_null_object_check(game);
    high_word_before(game, object->f0);  // the vtable: the high word of a method that returns none
    const GuestResult limits = call_pointer(game, object->f0->f50, {object});
    adhoc_new_long_object(game, frame.at(0u), limits.a1, low ^ limits.v0, high ^ limits.v1);
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A5EEA4 (a0 = object with a 64-bit value at +0x18/+0x1C, a1 = output, a3 = pointer to a source): the source's
// virtual +0x50 is the shift amount, the value is shifted left into (low, high), 0x08B6EE4C runs, and 0x08A5DEE8 builds
// the result at sp, which is assigned to a1 when a1 is not sp and destroyed. v0 = the destroy's.
GT_FUNCTION(0x08A5EEA4u, func_08A5EEA4, Word, (Game &game, Ptr<Object_08A5EEA4> self, u32 out, u32, Ptr<Object_08A5EEA4_3> a3)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08A5EEA4_source> source = a3->f0;
    const u32 low = self->f18;
    const u32 high = self->f1C;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 shift = call_pointer(game, source->f0->f50, {source}).v0;
    const u32 upper = (high << (shift & 31u)) | ((low >> 1) >> ((~shift) & 31u));
    const u32 lower = low << (shift & 31u);
    const u32 answer = func_08B6EE4C(game, shift & 0x20u, 0u, 0u, 0u);
    u32 second = lower;
    u32 first = upper;
    if ((answer ^ 1u) != 0u) {
        first = lower;
        second = 0u;
    }
    adhoc_new_long_object(game, frame.at(0u), 0u, second, first);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A5EF7C (a0 = the source object, a1 = the destination value, a3 = the shift object): the shift-right twin of
// 0x08A5EEA4. The 64-bit value at source + 0x18 (low) and + 0x1C (high) is shifted right by the count a virtual call on
// the shift object's word returns (vtable slot 0x50; 0x08A5BB7C(0x08CB0080) when the word is null). The shifted pair is
// built on the frame by 0x08A5DEE8(frame, 0, low, high), copied into the destination by 0x08A5BAD8 unless the destination
// is the frame itself, and the temporary is destroyed by 0x08A5B9EC. A count of 32 or more moves the shifted high word
// into the low word and clears the high one; 0x08B6EE4C tests that on the count's bit 5, as the original does.
GT_FUNCTION(0x08A5EF7Cu, func_08A5EF7C, Word, (Game &game, Ptr<Object_08A5EF7C> source, u32 destination, u32, Ptr<Object_08A5EF7C_3> shift_source)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08A5EF7C_shift_object> shift_object = shift_source->f0;
    const u32 value_low = source->f18;
    const u32 value_high = source->f1C;
    if (shift_object == 0u) gt_core_null_object_check(game);
    const u32 count = call_pointer(game, shift_object->f0->f50, {shift_object}).v0;
    const u32 shift = count & 31u;
    const u32 moved_low = ((value_high << 1u) << ((~count) & 31u)) | (value_low >> shift);
    const u32 moved_high = value_high >> shift;
    const u32 high_bit = func_08B6EE4C(game, count & 0x20u, 0u, 0u, 0u);
    u32 low = moved_low;
    u32 high = moved_high;
    if ((high_bit ^ 1u) != 0u) {
        low = moved_high;
        high = 0u;
    }
    adhoc_new_long_object(game, frame.at(0u), 0u, low, high);
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A5F374u, func_08A5F374, Word, (Game &game)) {
    return word(game, 0x08CFF1B8u);
}

GT_FUNCTION(0x08A5F380u, func_08A5F380, Word, (Game &game)) {
    return func_08A5F374(game);
}

GT_FUNCTION(0x08A5F388u, func_08A5F388, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF1B8u, answer);
    return result;
}

GT_FUNCTION(0x08A5F3ACu, func_08A5F3AC, Word, (Game &game)) {
    put(game, 0x08CFF1B8u, 0u);
    return ((0x08CFF1B8u + 0x8000u) & 0xFFFF0000u);
}

// 0x08A5F3B8: func_272ACC(this, a1); this+0x14 = a1; this+0 = 0x08CBDFD0; v0 = 0x08CBDFD0.
GT_FUNCTION(0x08A5F3B8u, func_08A5F3B8, Word, (Game &game, Ptr<Object_08A5F3B8> self, Ptr<u8> value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->f14 = value;
    self->f0 = 0x08CBDFD0u;
    return 0x08CBDFD0u;
}

GT_FUNCTION(0x08A5F3F8u, func_08A5F3F8, Void, (Game &game, Ptr<Object_08A5F3B8> a0, Ptr<u8> a1)) {
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_08A5F3B8> self = a0;
        const Ptr<u8> value = a1;
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f14 = value;
        self->f0 = 0x08CBDFD0u;
    }
}

GT_FUNCTION(0x08A5F438u, func_08A5F438, Word, (Game &game, Ptr<Object_08A5F3B8> self, Ptr<Object_08A5D7F0_1> src)) {
    {
        Frame frame(game, 0x10u);
        func_08A782D8(game, pointer_cast<Object_0881C378>(self), src);
    }
    self->f14 = src->f14;
    self->f0 = 0x08CBDFD0u;
    return 0x08CBDFD0u;
}

GT_FUNCTION(0x08A5F47Cu, func_08A5F47C, Word, (Game &game, Ptr<Object_08A5F3B8> self, Ptr<Object_08A5D7F0_1> src)) {
    {
        Frame frame(game, 0x10u);
        func_08A782D8(game, pointer_cast<Object_0881C378>(self), src);
    }
    self->f14 = src->f14;
    self->f0 = 0x08CBDFD0u;
    return 0x08CBDFD0u;
}

GT_FUNCTION(0x08A5F504u, func_08A5F504, Void, (Game &game, Ptr<Object_08A5F504> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08A5F50Cu, func_08A5F50C, Void, (Game &)) {
}

GT_FUNCTION(0x08A5F514u, func_08A5F514, Word, (Game &game, Ptr<Object_08A5F514> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A5F51Cu, func_08A5F51C, Word, (Game &game, Ptr<Object_08A5F3B8> a0)) {
    return a0->f14 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A5F538u, func_08A5F538, Word, (Game &game, Ptr<Object_08A5F3B8> self)) {
    return self->f14;
}

// func_08A12C40 with other constants:
GT_FUNCTION(0x08A5F540u, func_08A5F540, DoubleWord, (Game &game, Ptr<Object_08A5F3B8> a0)) {
    return pair(a0->f14, 0x0u);
}

GT_FUNCTION(0x08A5F54Cu, func_08A5F54C, Word, (Game &game, Ptr<Object_08A5F3B8> self)) {
    return u8_at(game, self + 20u);
}

// func_08A5D934 with other constants:
GT_FUNCTION(0x08A5F554u, func_08A5F554, Word, (Game &game, Ptr<Object_08A5F3B8> a0)) {
    return u16_at(game, a0 + 0x14u);
}

GT_FUNCTION(0x08A5F55Cu, func_08A5F55C, Word, (Game &game, Ptr<Object_08A5F3B8> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A5F564u, func_08A5F564, DoubleWord, (Game &game, Ptr<Object_08A5F3B8> a0)) {
    return pair(a0->f14, 0x0u);
}

// The unsigned word at +0x14 as a float.
GT_FUNCTION(0x08A5F570u, func_08A5F570, Float, (Game &game, Ptr<Object_08A5F3B8> a0)) {
    const Ptr<u8> value = a0->f14;
    const u32 halved = (value & 1u) | (value >> 1);
    float result = static_cast<float>(static_cast<s32>(value));
    if (static_cast<s32>(value) < 0) {
        result = static_cast<float>(static_cast<s32>(halved));
        result += result;
    }
    return result;
}

GT_FUNCTION(0x08A5F5E4u, func_08A5F5E4, Void, (Game &game, Ptr<Object_08A5F3B8> a0, Ptr<Object_0896E9F4_1> a1)) {
    Ptr<u8> answer = 0u;
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_08A5F3B8> self = a0;
        const Ptr<Object_0896E9F4_1> source = a1;
        func_08A7A3D4(game, pointer_cast<Object_08A7A3D4>(self), a1);
        if (source != 0u) {
            answer = source->f14.f0[0u];
            self->f14 = answer;
        }
    }
}

GT_FUNCTION(0x08A5F624u, func_08A5F624, Word, (Game &game, Ptr<Object_08A5F3B8> self, u32 index)) {
    u32 kept_v1 = 0u;
    u32 count;
    {
        Frame frame(game, 0x10u);
        count = call_pointer(game, self->f0->fD8, {self, index}).v0;
    }
    kept_v1 = index < count ? self + 20u + index : 0u;
    return kept_v1;
}

GT_FUNCTION(0x08A5F730u, func_08A5F730, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF1A4u, 0x08CB0100u, 0x18u, 0x08A5F388u, 0x08A60A84u, 0x08A5F3ACu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A5F78Cu, func_08A5F78C, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A5F794u, func_08A5F794, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A5F79Cu, func_08A5F79C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A5F7A4u, func_08A5F7A4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A5F800u, func_08A5F800, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A5F800_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A5F380(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08AA2420(game, made, source);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A5F8B0u, func_08A5F8B0, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A5F800(game, out, source);
}

GT_FUNCTION(0x08A5F980u, func_08A5F980, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A5F800(game, self, argument_value);
}

// 0x08A5FA2C: the same shape with a 0x18 block, construct 0x08A5F3F8 and init 0x08A76AB4.
GT_FUNCTION(0x08A5FA2Cu, func_08A5FA2C, Word, (Game &game, Ptr<Object_08808608> out, u32 holder)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A5F3B8> object = func_08A5BC20(game, 0x18u, 4u);
    func_08A5F3F8(game, object, holder);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, out, frame.at(0u));
}

// func_08A5FB60(result, source) -> result: a value object built in the frame by func_08A5FA8C(temp, source->+0x14) is
// handed to func_08A76ABC(result, temp), then destroyed.
GT_FUNCTION(0x08A5FB60u, func_08A5FB60, Word, (Game &game, Ptr<Object_08A5F3B8> result, Ptr<Object_08A5FB60_1> source)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    func_08A5FA8C(game, temporary, source->f14);
    func_08A76ABC(game, result, temporary);
    gt_core_holder_destroy(game, temporary);
    return result;
}

// 0x08A5FBA4 (a0 = container): allocates 0x18 bytes (alignment 4), runs 0x08A5F3F8 on the fresh block with a1 = 0,
// then hands the block to 0x08A76AB4(this, &block). v0 = that last call's answer.
GT_FUNCTION(0x08A5FBA4u, func_08A5FBA4, Word, (Game &game, Ptr<Object_08808608> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A5F3B8> allocated = func_08A5BC20(game, 0x18u, 4u);
    func_08A5F3F8(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A5FBF8u, func_08A5FBF8, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<Object_08A5F3B8> node = func_08A5BC20(game, 0x18u, 4u);
    func_08A5F3F8(game, node, 0u);
    put(game, slot, node);
    func_08A76AB4(game, out, slot);
}

GT_FUNCTION(0x08A5FC4Cu, func_08A5FC4C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A5FBF8(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A5FC8Cu, func_08A5FC8C, Word, (Game &game, Ptr<Object_08A5F3B8> self)) {
    self->f0 = 0x08CBDFD0u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5FC9Cu, func_08A5FC9C, Word, (Game &game, Ptr<Object_08A5F3B8> self)) {
    self->f0 = 0x08CBDFD0u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5FCACu, func_08A5FCAC, Void, (Game &game, Ptr<Object_08A5F3B8> self)) {
    self->f0 = 0x08CBDFD0u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A5FDE8u, func_08A5FDE8, Word, (Game &game, Ptr<Object_08A5FDE8> a0, u32 result_holder, u32, Ptr<Object_08A5FDE8_3> a3)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A5FDE8_object> object = a3->f0;
    const u32 field = a0->f14;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 count = call_pointer(game, object->f0->f4C, {object}).v0;
    func_08A5FA8C(game, frame.at(0u), field * count);
    if (result_holder != frame.at(0u)) (void)gt_core_holder_reset(game, result_holder, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
