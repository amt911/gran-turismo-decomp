// Functions from 08970000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Notifies a matching item through the owner, then optionally builds and attaches the flagged object.
// Arguments: self is the gate object, item is the candidate, owner is the object holding the callback slot.
GT_FUNCTION(0x089702C8u, func_089702C8, Word, (Game &game, u32 self, u32 item, u32 owner)) {
    Frame frame(game, 0x50u);
    const GuestResult answer = call_virtual(game, owner, 0x118u, {owner});
    if (answer.v0 == self && item != 0u) {
        func_08968B00(game, item, self);
    }
    if ((word(game, self + 0x60u) & 4u) == 0u || (word(game, self + 0xE0u) & 0x20000000u) == 0u) {
        return 0u;
    }
    const u32 first = frame.at(0x14u);
    const u32 second = frame.at(0x18u);
    const u32 array = frame.at(0x1Cu);
    const u32 array_end = frame.at(0x24u);
    func_08A76AA0(game, first);
    func_08A69B3C(game, frame.at(0x10u), 0x08CA2B64u);
    func_08A7BFD0(game, self, first, frame.at(0x10u));
    func_08A69D68(game, frame.at(0x10u));
    const u32 made = word(game, first);
    if (made == 0u) {
        put(game, self + 0xE0u, word(game, self + 0xE0u) & ~0x20000000u);
        gt_core_holder_destroy(game, first);
        return 0u;
    }
    func_08A76AA0(game, second);
    func_08A76AA0(game, array);
    func_08A76AA0(game, array + 4u);
    put(game, frame.at(8u), item);
    func_08A76AAC(game, frame.at(0xCu), frame.at(8u));
    if (array != frame.at(0xCu)) {
        gt_core_holder_reset(game, array, word(game, frame.at(0xCu)));
    }
    gt_core_holder_destroy(game, frame.at(0xCu));
    put(game, frame.at(0u), owner);
    func_08A76AAC(game, frame.at(4u), frame.at(0u));
    if (frame.at(0x20u) != frame.at(4u)) {
        gt_core_holder_reset(game, frame.at(0x20u), word(game, frame.at(4u)));
    }
    gt_core_holder_destroy(game, frame.at(4u));
    const u32 object = word(game, first);
    if (object == 0u) {
        gt_core_null_object_check(game);
    }
    call_virtual(game, object, 0xCCu, {object, second, 2u, array});
    const u32 child = word(game, second);
    if (child == 0u) {
        for (u32 cursor = array_end - 4u;; cursor -= 4u) {
            gt_core_holder_destroy(game, cursor);
            if (cursor == array) break;
        }
        gt_core_holder_destroy(game, second);
        gt_core_holder_destroy(game, first);
        return 0u;
    }
    const u32 result = call_virtual(game, child, 0x3Cu, {child}).v0;
    for (u32 cursor = array_end - 4u;; cursor -= 4u) {
        gt_core_holder_destroy(game, cursor);
        if (cursor == array) break;
    }
    gt_core_holder_destroy(game, second);
    gt_core_holder_destroy(game, first);
    return result;
}

GT_FUNCTION(0x08973B48u, func_08973B48, Word, (Game &game)) {
    return word(game, 0x08CF3F7Cu);
}

GT_FUNCTION(0x08973B54u, func_08973B54, Word, (Game &game)) {
    return func_08973B48(game);
}

GT_FUNCTION(0x08973B5Cu, func_08973B5C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF3F7Cu, answer);
    return result;
}

GT_FUNCTION(0x08973B80u, func_08973B80, Word, (Game &game)) {
    put(game, 0x08CF3F7Cu, 0u);
    return ((0x08CF3F7Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08973B8Cu, func_08973B8C, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 24u, value);
}

// func_08973B94(this): constructor — base func_08A76ACC, vtable 0x08CBA718, the stamp +0x20 cleared, +0x14 = 1.
GT_FUNCTION(0x08973B94u, func_08973B94, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A76ACC(game, self);
    }
    put(game, self, 0x08CBA718u);
    put(game, self + 32u, 0u);
    put(game, self + 36u, 0u);
    put8(game, self + 20u, 1u);
    put(game, self + 24u, 0u);
}

// func_08973C2C(this) -> 1 (and the stamp +0x20 = now) once more than the period +0x18 (in 60 Hz frames of
// 16666 us) has passed since the stamp; 1 when there is no period; else 0.
GT_FUNCTION(0x08973C2Cu, func_08973C2C, Word, (Game &game, u32 self)) {
    const auto period = static_cast<s32>(word(game, self + 0x18u));
    if (period <= 0) return 1u;
    GuestResult now;
    {
        Frame frame(game, 0x10u);
        now = call_address(game, 0x08B2E05Cu, {});
    }
    const auto limit = static_cast<s64>(static_cast<s32>(static_cast<u32>(period) * 16666u));
    const u64 then = (static_cast<u64>(word(game, self + 0x24u)) << 32) | word(game, self + 0x20u);
    const auto elapsed = static_cast<s64>(((static_cast<u64>(now.v1) << 32) | now.v0) - then);
    const auto limit_high = static_cast<s32>(static_cast<u64>(limit) >> 32);
    const auto elapsed_high = static_cast<s32>(static_cast<u64>(elapsed) >> 32);
    const bool passed = limit_high < elapsed_high ||
                        (limit_high == elapsed_high && static_cast<u32>(limit) < static_cast<u32>(elapsed));
    if (!passed) return 0u;
    put(game, self + 0x20u, now.v0);
    put(game, self + 0x24u, now.v1);
    return 1u;
}

GT_FUNCTION(0x08973CC4u, func_08973CC4, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 0x14u, 1u);
    return 1u;
}

GT_FUNCTION(0x08973CD0u, func_08973CD0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF3F68u, 0x08CA2BACu, 0x28u, 0x08973B5Cu, 0x08974298u, 0x08973B80u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08973D2Cu, func_08973D2C, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08973B54(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08973D98u, func_08973D98, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08973DA0u, func_08973DA0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08973DA8u, func_08973DA8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08973DB0u, func_08973DB0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08973DB8u, func_08973DB8, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08973DC4u, func_08973DC4, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

// func_08973DD0(this): marks this pending (+0x14 = 0), stamps it (+0x20 = func_08B2E05C()) and queues it
// (func_089788CC) on the shared object's func_089C4FD4.
GT_FUNCTION(0x08973DD0u, func_08973DD0, Void, (Game &game, u32 self)) {
    put8(game, self + 20u, 0u);
    Frame frame(game, 0x20u);
    (void)func_089C9C34(game, frame.at(0u));
    const u32 shared = word(game, frame.at(0u));
    if (shared == 0u) (void)gt_core_null_object_check(game);
    const u32 queue = func_089C4FD4(game, shared);
    (void)gt_core_holder_destroy(game, frame.at(0u));
    const u64 now = func_08B2E05C(game);
    put(game, self + 32u, static_cast<u32>(now));
    put(game, self + 36u, static_cast<u32>(now >> 32));
    func_089788CC(game, queue, self);
}

GT_FUNCTION(0x08973E4Cu, func_08973E4C, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08973B54(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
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

GT_FUNCTION(0x08973EF8u, func_08973EF8, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08973E4C(game, out, source);
}

// func_08973F38(_, _, n, holder): for positive n, func_08973B8C(the object func_08973EF8 gives, the held
// object's virtual +0x3C).
GT_FUNCTION(0x08973F38u, func_08973F38, Void, (Game &game, u32, u32 a1, u32 a2, u32 holder)) {
    if (static_cast<s32>(a2) <= 0) return;
    Frame frame(game, 0x20u);
    (void)func_08973EF8(game, frame.at(0u), a1);
    const u32 target = word(game, frame.at(0u));
    if (target == 0u) (void)gt_core_null_object_check(game);
    const u32 object = word(game, holder);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
    (void)func_08973B8C(game, target, value);
    gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08973FC4: the same shape, another assign tail.
GT_FUNCTION(0x08973FC4u, func_08973FC4, Word, (Game &game, u32 self, u32 handle)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08973E4C(game, self, handle);
}

} // namespace gt::game
