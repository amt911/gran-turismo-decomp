// Functions from 08A0C000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <array>
#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A0C060u, func_08A0C060, Word, (Game &game)) {
    return word(game, 0x08CF5FF4u);
}

GT_FUNCTION(0x08A0C06Cu, func_08A0C06C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF5FF4u, answer);
    return result;
}

GT_FUNCTION(0x08A0C090u, func_08A0C090, Word, (Game &game)) {
    put(game, 0x08CF5FF4u, 0u);
    return ((0x08CF5FF4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0C09Cu, func_08A0C09C, Word, (Game &game)) {
    return func_08A0C060(game);
}

GT_FUNCTION(0x08A0C124u, func_08A0C124, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF5FE0u, 0x08CA92F8u, 0x34u, 0x08A0C06Cu, 0x08A0C418u, 0x08A0C090u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A0C180u, func_08A0C180, Word, (Game &game, u32 out, Ptr<Object_08A0C180_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A0C09C(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A0C298u, func_08A0C298, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0CB9C(game, a0, a1);
}

GT_FUNCTION(0x08A0C2A0u, func_08A0C2A0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0CB9C(game, a0, a1);
}

GT_FUNCTION(0x08A0C2A8u, func_08A0C2A8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0CB8C(game, a0, a1);
}

GT_FUNCTION(0x08A0C2B0u, func_08A0C2B0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0CB8C(game, a0, a1);
}

GT_FUNCTION(0x08A0C2B8u, func_08A0C2B8, Void, (Game &game, u32 out, u32 source)) {
    func_08A0CB9C(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A0C1EC(game, out, source);
}

GT_FUNCTION(0x08A0C2F8u, func_08A0C2F8, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A0CB9C(game, self, 0x08CF6ED8u);
    }
    return func_08A0C1EC(game, self, argument_value);
}

GT_FUNCTION(0x08A0C424u, func_08A0C424, Word, (Game &game, u32 out)) {
    // Creates a 0x34-byte object and returns it through a smart pointer assigned to a0.
    Frame frame(game, 0x20u);
    const Ptr<Object_08A0C0A4> object = func_08A5BC20(game, 0x34u, 4u);
    func_08965984(game, pointer_cast<Object_08965984>(object), 0u, 0u);
    object->f0 = 0x08CC6F40u;
    object->f24 = 0u;
    object->f28 = 0u;
    object->f2C = 0u;
    object->f30 = 0u;
    put(game, frame.at(0u), object);
    func_08A0CB9C(game, frame.at(4u), frame.at(0u));
    if (out != frame.at(4u)) gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    return gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x08A0C4BCu, func_08A0C4BC, Word, (Game &game)) {
    return word(game, 0x08CF6010u);
}

GT_FUNCTION(0x08A0C4C8u, func_08A0C4C8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6010u, answer);
    return result;
}

GT_FUNCTION(0x08A0C4ECu, func_08A0C4EC, Word, (Game &game)) {
    put(game, 0x08CF6010u, 0u);
    return ((0x08CF6010u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0C4F8u, func_08A0C4F8, Word, (Game &game)) {
    return func_08A0C4BC(game);
}

GT_FUNCTION(0x08A0C580u, func_08A0C580, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF5FFCu, 0x08CA9378u, 0x34u, 0x08A0C4C8u, 0x08A0C874u, 0x08A0C4ECu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A0C5DCu, func_08A0C5DC, Word, (Game &game, u32 out, Ptr<Object_08A0C5DC_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A0C4F8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A0C6F4u, func_08A0C6F4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0CB9C(game, a0, a1);
}

GT_FUNCTION(0x08A0C6FCu, func_08A0C6FC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0CB9C(game, a0, a1);
}

GT_FUNCTION(0x08A0C704u, func_08A0C704, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0CB8C(game, a0, a1);
}

GT_FUNCTION(0x08A0C70Cu, func_08A0C70C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0CB8C(game, a0, a1);
}

GT_FUNCTION(0x08A0C714u, func_08A0C714, Void, (Game &game, u32 out, u32 source)) {
    func_08A0CB9C(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A0C648(game, out, source);
}

GT_FUNCTION(0x08A0C754u, func_08A0C754, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A0CB9C(game, self, 0x08CF6ED8u);
    }
    return func_08A0C648(game, self, argument_value);
}

// func_08A0C424 with other constants:
GT_FUNCTION(0x08A0C880u, func_08A0C880, Word, (Game &game, u32 out)) {
    // Creates a 0x34-byte object and returns it through a smart pointer assigned to a0.
    Frame frame(game, 0x20u);
    const Ptr<Object_08A0C500> object = func_08A5BC20(game, 0x34u, 4u);
    func_08965984(game, pointer_cast<Object_08965984>(object), 0u, 0u);
    object->f0 = 0x08CC6E10u;
    object->f24 = 0u;
    object->f28 = 0u;
    object->f2C = 0u;
    object->f30 = 0u;
    put(game, frame.at(0u), object);
    func_08A0CB9C(game, frame.at(4u), frame.at(0u));
    if (out != frame.at(4u)) gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    return gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x08A0C918u, func_08A0C918, Word, (Game &game)) {
    return word(game, 0x08CF602Cu);
}

// Function-local statics (func_08A9212C() stored in a word, static_init_store).
GT_FUNCTION(0x08A0C924u, func_08A0C924, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF602Cu, answer);
    return result;
}

GT_FUNCTION(0x08A0C948u, func_08A0C948, Word, (Game &game)) {
    put(game, 0x08CF602Cu, 0u);
    return ((0x08CF602Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0C954u, func_08A0C954, Word, (Game &game)) {
    return func_08A0C918(game);
}

// Passes what 08A0C918 answers to 089A930C, on the object at +0x1C.
GT_FUNCTION(0x08A0C95Cu, func_08A0C95C, Word, (Game &game, Ptr<Object_08A0C95C> self)) {
    Ptr<Object_089A930C> object = 0u;
    u32 value = 0u;
    {
        Frame frame(game, 0x10u);
        object = self->f1C;
        value = func_08A0C918(game);
    }
    return func_089A930C(game, object, value);
}

GT_FUNCTION(0x08A0C988u, func_08A0C988, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A0C990u, func_08A0C990, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6018u, 0x08CA93F4u, 0x34u, 0x08A0C924u, 0x08A0CF74u, 0x08A0C948u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A0C9ECu, func_08A0C9EC, Word, (Game &game, u32 out, Ptr<Object_08A0C9EC_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A0C954(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A0CA58u, func_08A0CA58, Word, (Game &game, u32 out, Ptr<Object_08A0CA58_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A0C954(game);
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

GT_FUNCTION(0x08A0CB04u, func_08A0CB04, Void, (Game &game, u32 out, u32 source)) {
    func_08965854(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A0CA58(game, out, source);
}

GT_FUNCTION(0x08A0CB44u, func_08A0CB44, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08965854(game, self, 0x08CF6ED8u);
    }
    return func_08A0CA58(game, self, argument_value);
}

GT_FUNCTION(0x08A0CB84u, func_08A0CB84, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965844(game, a0, a1);
}

GT_FUNCTION(0x08A0CB8Cu, func_08A0CB8C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965844(game, a0, a1);
}

GT_FUNCTION(0x08A0CB94u, func_08A0CB94, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965854(game, a0, a1);
}

GT_FUNCTION(0x08A0CB9Cu, func_08A0CB9C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965854(game, a0, a1);
}

// Builds three strings from a definition and copies them, and four of its virtual results, into an object.
GT_FUNCTION(0x08A0CBA4u, func_08A0CBA4, Word, (Game &game, u32, u32 a1, u32 kind, Ptr<Object_08A0CBA4_3> source)) {
    if (kind != 6u) {
        return 6u;
    }
    Frame frame(game, 0x30u);
    const u32 object = frame.at(0);
    const u32 first = frame.at(4);
    const u32 second = frame.at(8);
    func_08A0CB04(game, object, a1);
    func_089AB370(game, first, pointer_cast<Object_089AB2C4_1>(source));
    func_08969244(game, second, address_of(source->f4));
    u32 target = word(game, object);
    u32 value = word(game, first);
    if (target == 0u) {
        gt_core_null_object_check(game);
        value = word(game, first);
    }
    Ptr<Object_08A0CBA4_target>(target)->f1C = value;
    target = word(game, object);
    value = word(game, second);
    if (target == 0u) {
        gt_core_null_object_check(game);
        value = word(game, second);
    }
    u32 copy = 0u;
    if (value != 0u) {
        copy = value;
        gt_core_object_retain_weak(game, value);
    }
    const u32 old = Ptr<Object_08A0CBA4_target_v2>(target)->f20;
    if (old != 0u) gt_core_object_release_weak(game, old);
    Ptr<Object_08A0CBA4_target_v2>(target)->f20 = copy;

    u32 out = word(game, object);
    if (out == 0u) gt_core_null_object_check(game);
    u32 item = source->f8;
    if (item == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A0CBA4_out>(out)->f24 = call_pointer(game, Ptr<Object_08A0CBA4_item>(item)->f0->f3C, {item}).v0;

    out = word(game, object);
    if (out == 0u) gt_core_null_object_check(game);
    item = source->fC;
    if (item == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A0CBA4_out_v2>(out)->f28 = call_pointer(game, Ptr<Object_08A0CBA4_item_v2>(item)->f0->f3C, {item}).v0;

    out = word(game, object);
    if (out == 0u) gt_core_null_object_check(game);
    item = source->f10;
    if (item == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A0CBA4_out_v3>(out)->f2C = call_pointer(game, Ptr<Object_08A0CBA4_item_v3>(item)->f0->f54, {item}).f0;

    out = word(game, object);
    if (out == 0u) gt_core_null_object_check(game);
    item = source->f14;
    if (item == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A0CBA4_out_v4>(out)->f30 = call_pointer(game, Ptr<Object_08A0CBA4_item_v4>(item)->f0->f54, {item}).f0;

    gt_core_holder_destroy(game, second);
    gt_core_holder_destroy(game, first);
    return gt_core_holder_destroy(game, object);
}

GT_FUNCTION(0x08A0CF80u, func_08A0CF80, Word, (Game &game)) {
    return word(game, 0x08CF6058u);
}

GT_FUNCTION(0x08A0CF8Cu, func_08A0CF8C, Word, (Game &game)) {
    return func_08A0CF80(game);
}

GT_FUNCTION(0x08A0CF94u, func_08A0CF94, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6058u, answer);
    return result;
}

GT_FUNCTION(0x08A0CFB8u, func_08A0CFB8, Word, (Game &game)) {
    put(game, 0x08CF6058u, 0u);
    return ((0x08CF6058u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0D024u, func_08A0D024, Word, (Game &game, Ptr<Object_08976D14> self, u32 value)) {
    const u32 current = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->f11E)));
    if (current != value) {
        const u32 flags = self->fE4 | 8u;
        self->f11E = value;
        self->fE4 = flags;
        return flags;
    }
    return current;
}

GT_FUNCTION(0x08A0D090u, func_08A0D090, Word, (Game &game, u32 self, Ptr<Object_08A0D090_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08A0D090_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_08A0D090_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// func_08A0D0CC(this, other): func_08A013D8(this, other), then other's halfwords +0x118..+0x11E.
GT_FUNCTION(0x08A0D0CCu, func_08A0D0CC, Void, (Game &game, u32 self, Ptr<Object_0896E9F4_1> other)) {
    {
        Frame frame(game, 0x10u);
        func_08A013D8(game, self, other);
    }
    if (other == 0u) return;
    for (u32 offset = 0x118u; offset < 0x120u; offset += 2u) put16(game, self + offset, u16_at(game, other + offset));
}

// func_08A0D124(_, node, x, y, w, h): each of the four layout values the node allows (func_08966FB0,
// func_08966FEC, func_08967028, func_08967064) set through func_0896A9C4 in its slot.
GT_FUNCTION(0x08A0D124u, func_08A0D124, Void, (Game &game, Ptr<Object_08966DA4>, Ptr<Object_08808D54> node, float f0, float f1, float f2, float f3)) {
    const float values[4] = {f0, f1, f2, f3};
    constexpr u32 kAllows[4] = {0x08966FB0u, 0x08966FECu, 0x08967028u, 0x08967064u};
    Frame frame(game, 0x30u);
    for (unsigned i = 0; i < 4u; ++i) {
        if (call_address(game, kAllows[i], {node}).v0 == 0u) continue;
        put(game, frame.at(0u), std::bit_cast<u32>(values[i]));
        u32 slots[4] = {0u, 0u, 0u, 0u};
        slots[i] = frame.at(0u);
        (void)func_0896A9C4(game, node, slots[0], slots[1], slots[2], slots[3]);
    }
}

GT_FUNCTION(0x08A0D4B0u, func_08A0D4B0, Word, (Game &game, Ptr<Object_08976D14> self, u32 value)) {
    const u32 current = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->f118)));
    if (current != value) {
        const u32 flags = self->fE4 | 8u;
        self->f118 = value;
        self->fE4 = flags;
        return flags;
    }
    return current;
}

GT_FUNCTION(0x08A0D4D4u, func_08A0D4D4, Word, (Game &game, Ptr<Object_08976D14> self, u32 value)) {
    const u32 current = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->f11A)));
    if (current != value) {
        const u32 flags = self->fE4 | 8u;
        self->f11A = value;
        self->fE4 = flags;
        return flags;
    }
    return current;
}

GT_FUNCTION(0x08A0D4F8u, func_08A0D4F8, Word, (Game &game, Ptr<Object_08976D14> self, u32 value)) {
    const u32 current = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->f11C)));
    if (current != value) {
        const u32 flags = self->fE4 | 8u;
        self->f11C = value;
        self->fE4 = flags;
        return flags;
    }
    return current;
}

// func_08A0D658(this): base func_08A02B98, vtables at +0x0 / +0x38, bit 0 of +0x110, the halfwords
// +0x118..+0x11E cleared, then func_0896A824(this, 1).
GT_FUNCTION(0x08A0D658u, func_08A0D658, Void, (Game &game, Ptr<Object_089A2528> self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A02B98(game, pointer_cast<Object_08970758>(self));
    }
    const u32 flags = self->f110 | 1u;
    self->f0 = 0x08CBA830u;
    self->f38 = 0x08CBAA88u;
    self->f110 = flags;
    for (u32 offset = 0x118u; offset < 0x120u; offset += 2u) put16(game, self + offset, 0u);
    func_0896A824(game, pointer_cast<Object_08808D54>(self), 1u);
}

GT_FUNCTION(0x08A0D724u, func_08A0D724, Word, (Game &game, u32 out, Ptr<Object_08A0D724_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A0CF8C(game);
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

GT_FUNCTION(0x08A0D7D0u, func_08A0D7D0, Void, (Game &game, u32 out, u32 source)) {
    func_08A013D0(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A0D724(game, out, source);
}

GT_FUNCTION(0x08A0D810u, func_08A0D810, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A013D0(game, self, 0x08CF6ED8u);
    }
    return func_08A0D724(game, self, argument_value);
}

GT_FUNCTION(0x08A0D850u, func_08A0D850, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A013C0(game, a0, a1);
}

GT_FUNCTION(0x08A0D858u, func_08A0D858, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A013C0(game, a0, a1);
}

GT_FUNCTION(0x08A0D860u, func_08A0D860, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A013D0(game, a0, a1);
}

GT_FUNCTION(0x08A0D868u, func_08A0D868, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A013D0(game, a0, a1);
}

GT_FUNCTION(0x08A0D9BCu, func_08A0D9BC, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_089A2528> object = func_08A5BC20(game, 0x120u, 0x4u);
    func_08A0CFC4(game, object);
    put(game, frame.at(0u), object);
    func_08A013D0(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A0DA0Cu, func_08A0DA0C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A0D9BC(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A0DD78u, func_08A0DD78, Void, (Game &game, Ptr<Object_089A2528> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CBA830u;
        self->f38 = 0x08CBAA88u;
        func_08A0298C(game, pointer_cast<Object_08970758>(self));
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A0E040u, func_08A0E040, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = word(game, 0x08D7709Cu + 0x8u);
    func_08BE9B60(game, 0x08D7709Cu, argument_value);
}

GT_FUNCTION(0x08A0E090u, func_08A0E090, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0896BF44> list = func_08C14764(game);
    func_08BE9B60(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
    list->f4.fC.f0 = address_of(list->f4);
    list->f4.f10.f0 = 0u;
    list->f4.f8.f0 = address_of(list->f4);
    list->f4.f4.f0 = 0u;
    return list + 4u;
}

// Singleton forwarders: the guarded static getter `getter(...)` runs, then `target(object)` (tail call).
GT_FUNCTION(0x08A0E0D4u, func_08A0E0D4, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C14764(game);
    }
    func_08A0DF1C(game, object);
}

GT_FUNCTION(0x08A0E844u, func_08A0E844, Word, (Game &game)) {
    return word(game, 0x08CF6114u);
}

GT_FUNCTION(0x08A0E850u, func_08A0E850, Word, (Game &game)) {
    return func_08A0E844(game);
}

GT_FUNCTION(0x08A0E858u, func_08A0E858, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6114u, answer);
    return result;
}

GT_FUNCTION(0x08A0E87Cu, func_08A0E87C, Word, (Game &game)) {
    put(game, 0x08CF6114u, 0u);
    return ((0x08CF6114u + 0x8000u) & 0xFFFF0000u);
}

// func_08A0E918(this, start, end, length, margin): a fade window of a track — +0x14 / +0x18 = start / end
// over length, with flags +0x1C (fade in) and +0x1D (fade out) cleared when the window leaves no room
// for them; reset (0, 1, no fades) for an empty or inverted window.
GT_FUNCTION(0x08A0E918u, func_08A0E918, Void, (Game &game, Ptr<Object_08A0E918> self, float start, float end, float length, float margin)) {
    if (length <= 0.0f || end <= 0.0f || length <= end) {
        self->f18 = 1.0f;
        self->f1D = 0u;
        self->f14 = 0.0f;
        self->f1C = 0u;
        return;
    }
    float half = hot::psp_mul(margin, 0.5f) / length;
    const float from = start / length, to = end / length;
    self->f1C = 1u;
    half = half + std::bit_cast<float>(0x34000000u);
    self->f14 = from;
    self->f18 = to;
    if (from <= half) {
        self->f14 = 0.0f;
        self->f1C = 0u;
    }
    const float rest = 1.0f - self->f18;
    self->f1D = 1u;
    if (rest - half <= self->f14) {
        self->f14 = rest;
        self->f1D = 0u;
    }
}

GT_FUNCTION(0x08A0E9E0u, func_08A0E9E0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6100u, 0x08CA9588u, 0x20u, 0x08A0E858u, 0x08A0F030u, 0x08A0E87Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A0EA3Cu, func_08A0EA3C, Word, (Game &game, u32 out, Ptr<Object_08A0EA3C_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A0E850(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A0EAA8u, func_08A0EAA8, Void, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A0EAA8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08A0E850(game);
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

GT_FUNCTION(0x08A0EB54u, func_08A0EB54, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A0EB5Cu, func_08A0EB5C, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A0EB64u, func_08A0EB64, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A0EB6Cu, func_08A0EB6C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A0EB74u, func_08A0EB74, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A0EAA8(game, out, source);
}

GT_FUNCTION(0x08A0EBB4u, func_08A0EBB4, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A0EAA8(game, out, source);
}

GT_FUNCTION(0x08A0EE4Cu, func_08A0EE4C, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A0E888> object = func_08A5BC20(game, 0x20u, 0x4u);
    func_08A0E8D0(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A0EE9Cu, func_08A0EE9C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A0EE4C(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A0EEDCu, func_08A0EEDC, Word, (Game &game, Ptr<Object_08A0E888> self)) {
    self->f0 = 0x08CC6BD0u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A0EEECu, func_08A0EEEC, Word, (Game &game, Ptr<Object_08A0E888> self)) {
    self->f0 = 0x08CC6BD0u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A0EEFCu, func_08A0EEFC, Void, (Game &game, Ptr<Object_08A0E888> self)) {
    self->f0 = 0x08CC6BD0u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A0F03Cu, func_08A0F03C, Word, (Game &game)) {
    return word(game, 0x08CF6140u);
}

GT_FUNCTION(0x08A0F048u, func_08A0F048, Word, (Game &game)) {
    return func_08A0F03C(game);
}

GT_FUNCTION(0x08A0F050u, func_08A0F050, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6140u, answer);
    return result;
}

GT_FUNCTION(0x08A0F074u, func_08A0F074, Word, (Game &game)) {
    put(game, 0x08CF6140u, 0u);
    return ((0x08CF6140u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0F080u, func_08A0F080, Word, (Game &game, u32 self, Ptr<Object_08A0F080_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08A0F080_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_08A0F080_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x08A0F0CCu, func_08A0F0CC, Word, (Game &game, Ptr<Object_089D83F4> self)) {
    Ptr<Object_089D842C_table> kept_v1 = 0u;
    {
        Frame frame(game, 0x10u);
        (void)call_slot(game, self, 0x1B8u, {self});
        call_pointer(game, self->f0->f19C, {self});
    }
    kept_v1 = self->f0;
    return call_address(game, word(game, kept_v1 + 0x1B0u), {self}).v0;
}

// func_08A0F114 / func_08A0F0CC(this): the virtuals +0x1B8 and +0x19C, then +0x1B4 / +0x1B0.
GT_FUNCTION(0x08A0F114u, func_08A0F114, Word, (Game &game, Ptr<Object_089D83F4> self)) {
    Ptr<Object_089D842C_table> kept_v1 = 0u;
    {
        Frame frame(game, 0x10u);
        (void)call_slot(game, self, 0x1B8u, {self});
        call_pointer(game, self->f0->f19C, {self});
    }
    kept_v1 = self->f0;
    return call_address(game, word(game, kept_v1 + 0x1B4u), {self}).v0;
}

// func_08A0F4D4(this, on): this's virtual +0x1A8(!on), then its virtual +0x1B0.
GT_FUNCTION(0x08A0F4D4u, func_08A0F4D4, Void, (Game &game, Ptr<Object_08A0F4D4> self, u32 a1)) {
    const u32 off = (a1 & 0xFFu) ^ 1u;
    {
        Frame frame(game, 0x10u);
        call_pointer(game, self->f0->f1A8, {self, off});
    }
    call_address(game, self->f0->f1B0, {self, off});
}

// func_08A0F514(this): the virtual +0x1B8 when the virtual +0x1AC holds.
GT_FUNCTION(0x08A0F514u, func_08A0F514, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08809BB0_1> a1)) {
    u32 holds;
    {
        Frame frame(game, 0x10u);
        holds = call_pointer(game, self->f0->f1AC, {self, a1}).v0;
    }
    if (holds != 0u) call_slot(game, self, 0x1B8u, {self});
}

// func_08A0F560(this, other): func_089BD1E0(this, other), then other's flag bits 16, 17, 20..23 and 24..27
// (from +0x62, +0x60 and +0x63).
GT_FUNCTION(0x08A0F560u, func_08A0F560, Void, (Game &game, Ptr<Object_089FF574> self, Ptr<Object_08835168_1> other)) {
    u32 kept_v1 = 0u;
    {
        Frame frame(game, 0x10u);
        func_089BD1E0(game, pointer_cast<Object_0896BA38>(self), pointer_cast<Object_0896E9F4_1>(other));
    }
    if (other == 0u) return;
    u32 flags = (self->f60 & ~0x10000u) | ((u16_at(game, other + 0x62u) & 1u) << 16);
    self->f60 = flags;
    flags = (flags & ~0x20000u) | (((other->f60 >> 17) & 1u) << 17);
    self->f60 = flags;
    flags = (flags & ~0x00F00000u) | (((other->f60 >> 20) & 15u) << 20);
    self->f60 = flags;
    kept_v1 = u8_at(game, other + 0x63u);
    flags = (flags & ~0x0F000000u) | ((kept_v1 & 15u) << 24);
    self->f60 = flags;
}

// --- 0x08A0F5D4 ---
// a0 = a mode, a1 = a selector: mode 1 with selector 0xFFFF runs the init batch (0x08A92114 with six arguments,
// 0x08B28DCC, 0x08B2095C, 0x0897D534, then six 64-bit constants copied to the frame and formatted by 0x08C14850);
// mode 0 with selector 0xFFFF ends in a tail call of 0x08B28DC4 with the state 0x08CF61B0; every other combination
// returns 0xFFFF (the init batch returns the last 0x08C14850's result).
GT_FUNCTION(0x08A0F5D4u, func_08A0F5D4, Word, (Game &game, u32 mode, u32 selector)) {
    u32 result = 0u;
    Frame frame(game, 0x40u);
    if (mode == 1u) {
        if (selector != 0xFFFFu) {
            return 0xFFFFu;
        }
        func_08A92114(game, 0x08CF612Cu, 0x08CA96B4u, 0x78u, 0x08A0F050u, 0x08A11700u, 0x08A0F074u);
        func_08B28DCC(game, 0x08CF61B0u);
        func_08B2095C(game, 0x08CF61A8u, 0x08C8E004u, 0x10u);
        result = func_0897D534(game, 0x08CF611Cu, 0x08CA96B4u, 0x08A101D8u, 0x08A10194u);
        static constexpr u32 kValues[] = {0x08C8E138u, 0x08C8E130u, 0x08C8E128u,
                                          0x08C8E120u, 0x08C8E118u, 0x08C8E110u};
        static constexpr u32 kDestinations[] = {0x08CF6198u, 0x08CF6188u, 0x08CF6178u,
                                                0x08CF6168u, 0x08CF6158u, 0x08CF6148u};
        static constexpr u32 kFormats[] = {0x08CA96BCu, 0x08CA96CCu, 0x08CA96D4u,
                                           0x08CA9604u, 0x08CA96E4u, 0x08CA96FCu};
        static constexpr u32 kSlots[] = {0x28u, 0x20u, 0x18u, 0x10u, 0x8u, 0x0u};
        for (unsigned i = 0; i < 6u; ++i) {
            put(game, frame.at(kSlots[i]), word(game, kValues[i]));
            put(game, frame.at(kSlots[i]) + 4u, word(game, kValues[i] + 4u));
            result = func_08C14850(game, kDestinations[i], kFormats[i], frame.at(kSlots[i]));
        }
        return result;
    }
    if (mode == 0u && selector == 0xFFFFu) { frame.close(); return func_08B28DC4(game, 0x08CF61B0u); }
    return 0xFFFFu;
}

// func_08A0F8C8(this) -> the virtual +0x16C of the first object in the chain from +0x4C (next +0x4C)
// whose virtual +0x178 is 0; 0 when none.
GT_FUNCTION(0x08A0F8C8u, func_08A0F8C8, Word, (Game &game, Ptr<Object_08A0F8C8> a0)) {
    u32 answer = 0u;
    Ptr<Object_08A0F8C8_kept_v1> kept_v1 = 0u;
    Ptr<Object_08A0F8C8_object> object = a0->f4C;
    {
        Frame frame(game, 0x10u);
        for (; object != 0u; object = object->f4C)
            if (call_pointer(game, object->f0->f178, {object}).v0 == 0u) break;
    }
    if (object == 0u) {
        return 0u;
    }
    kept_v1 = object->f0;
    low_word_before(game, word(game, kept_v1 + 0x16Cu)); answer = word(game, kept_v1 + 0x16Cu);
    return call_pointer(game, answer, {object}).v0;
}

// func_08A0F938(this, p) -> func_08B20A54(&f, *p, 0) after func_08B20920(&f, 0x08C8E004); its low 4 bits go to bits
// 20-23 of this->+0x60.
GT_FUNCTION(0x08A0F938u, func_08A0F938, Word, (Game &game, Ptr<Object_08A0F938> self, Ptr<Object_08A0F938_1> p)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x20u);
    func_08B20920(game, frame.at(0u), 0x08C8E004u);
    const u32 value = func_08B20A54(game, frame.at(0u), p->f0, 0u);
    kept_v1 = (self->f60 & ~(0xFu << 20)) | (value & 0xFu) << 20;
    self->f60 = kept_v1;
    return value;
}

GT_FUNCTION(0x08A0FAA8u, func_08A0FAA8, Word, (Game &game, u32 self, Ptr<Object_08A0FAA8_1> a1)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF61B0u);
    func_08A76ABC(game, self, address_of(a1->f64));
    gt_libc_page_heap_heap_unlock(game, 0x08CF61B0u);
    return self;
}

GT_FUNCTION(0x08A0FB00u, func_08A0FB00, Word, (Game &game, u32 self, Ptr<Object_08A0FB00_1> a1)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF61B0u);
    func_08A76ABC(game, self, address_of(a1->f68));
    gt_libc_page_heap_heap_unlock(game, 0x08CF61B0u);
    return self;
}

GT_FUNCTION(0x08A0FB58u, func_08A0FB58, Word, (Game &game, u32 self, Ptr<Object_08A0FB58_1> a1)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF61B0u);
    func_08A76ABC(game, self, address_of(a1->f6C));
    gt_libc_page_heap_heap_unlock(game, 0x08CF61B0u);
    return self;
}

GT_FUNCTION(0x08A0FBB0u, func_08A0FBB0, Word, (Game &game, u32 self, Ptr<Object_08A0FBB0_1> a1)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF61B0u);
    func_08A76ABC(game, self, address_of(a1->f70));
    gt_libc_page_heap_heap_unlock(game, 0x08CF61B0u);
    return self;
}

GT_FUNCTION(0x08A0FC74u, func_08A0FC74, Void, (Game &game, u32 out, Ptr<Object_08A0FC74_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = func_08A0F048(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A0FD20u, func_08A0FD20, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BAC44(game, a0, a1);
}

GT_FUNCTION(0x08A0FD28u, func_08A0FD28, Void, (Game &game, u32 a0, u32 a1)) {
    func_089BAC44(game, a0, a1);
}

GT_FUNCTION(0x08A0FD30u, func_08A0FD30, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BAC34(game, a0, a1);
}

GT_FUNCTION(0x08A0FD38u, func_08A0FD38, Void, (Game &game, u32 a0, u32 a1)) {
    func_089BAC34(game, a0, a1);
}

GT_FUNCTION(0x08A0FD40u, func_08A0FD40, Void, (Game &game, u32 out, u32 source)) {
    func_089BAC44(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A0FC74(game, out, source);
}

GT_FUNCTION(0x08A0FD80u, func_08A0FD80, Void, (Game &game, u32 out, Ptr<Object_08969500_3> source)) {
    func_089BAC44(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A0FC74(game, out, pointer_cast<Object_08A0FC74_1>(source));
}

GT_FUNCTION(0x08A0FDC0u, func_08A0FDC0, Word, (Game &game, u32 a0)) {
    return func_089BAC44(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A0FDCCu, func_08A0FDCC, Word, (Game &game, u32 a0)) {
    return func_089BAC44(game, a0, 0x08CF6ED8u);
}

// func_08A0FDD8(this): base func_089BB804, two vtables, flags at +0x60 (bit 16 set, bits 17..23 and
// 24..27 cleared), the four values +0x64..+0x70 emptied (func_08A76AA0), +0x74 cleared.
GT_FUNCTION(0x08A0FDD8u, func_08A0FDD8, Void, (Game &game, Ptr<Object_089FF574> self)) {
    Frame frame(game, 0x10u);
    (void)func_089BB804(game, pointer_cast<Object_0896BA38>(self));
    const u32 flags = ((self->f60 | 0x10000u) & ~0x00FE0000u) & ~0x0F000000u;
    self->f0 = 0x08CB9110u;
    self->f38 = 0x08CB92DCu;
    self->f60 = flags;
    for (const u32 member : {0x64u, 0x68u, 0x6Cu, 0x70u}) func_08A76AA0(game, self + member);
    put(game, self + 0x74u, 0u);
}

// 0x08A0FE50 (a0 = this): the flags word at +0x60 gets bit 16 set and bits 17..23 and 24..27 cleared; four 0x08A76AA0
// calls on the sub-objects at +0x64..+0x70; +0x74 zeroed. v0 = the last call's result.
GT_FUNCTION(0x08A0FE50u, func_08A0FE50, Word, (Game &game, Ptr<Object_089FF574> self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_089BB804(game, pointer_cast<Object_0896BA38>(self));
    u32 flags = self->f60 | 0x10000u;
    flags &= ~(0x7Fu << 17);
    flags &= ~(0xFu << 24);
    self->f0 = 0x08CB9110u;
    self->f38 = 0x08CB92DCu;
    self->f60 = flags;
    func_08A76AA0(game, self + 0x64u);
    func_08A76AA0(game, self + 0x68u);
    func_08A76AA0(game, self + 0x6Cu);
    result = func_08A76AA0(game, self + 0x70u);
    put(game, self + 0x74u, 0u);
    return result;
}

// func_08A0FEC8(this, style): with flag 4 of +0x60, the four style slots +0x64..+0x70 are reloaded from
// their names (0x08CA976C, ...; func_08A69B3C / func_08A7BFD0); the style (+0x74) is replaced (retained),
// bits 16 / 17 of +0x60 copied to 18 / 19, and the virtual +0x198 refreshes this.
GT_FUNCTION(0x08A0FEC8u, func_08A0FEC8, Word, (Game &game, Ptr<Object_08A0FEC8> self, u32 style)) {
    Frame frame(game, 0x30u);
    if ((self->f60 & 4u) != 0u) {
        for (const auto [member, slot, name] : {std::array<u32, 3>{100u, 12u, 0x08CA976Cu}, std::array<u32, 3>{104u, 8u, 0x08CA977Cu},
                                                std::array<u32, 3>{108u, 4u, 0x08CA9788u}, std::array<u32, 3>{112u, 0u, 0x08CA9798u}}) {
            (void)func_08A69B3C(game, frame.at(slot), name);
            (void)func_08A7BFD0(game, pointer_cast<Object_08A7BFD0>(self), self + member, frame.at(slot));
            (void)func_08A69D68(game, frame.at(slot));
        }
    }
    if (style != 0u) (void)gt_core_object_retain_weak(game, style);
    if (const u32 old = self->f74; old != 0u) (void)gt_core_object_release_weak(game, old);
    u32 flags = self->f60;
    const u32 refresh = self->f0->f198;
    self->f74 = style;
    flags = (flags & ~0x80000u) | (((flags >> 17) & 1u) << 19);
    flags = (flags & ~0x40000u) | (((flags >> 16) & 1u) << 18);
    self->f60 = flags;
    return call_pointer(game, refresh, {self}).v0;
}

} // namespace gt::game
