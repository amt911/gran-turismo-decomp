// Structured rewrites of functions from 08A8A034 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = cursor, a1 = name, a2 = selector, a3 = pointer. The stack slot at frame+8 starts as the empty-string marker.
// With selector 1: the pointer's virtual +0xC(frame+4, pointer) runs, 0x08B855E0(frame+8, frame+4), and the node at
// frame+4 is released unless it is the empty marker. Then 0x08A89AA0(frame+0xC, name) fills a holder (null is
// reported to 0x08A5BB7C), 0x08A89F54(holder, frame+8) runs, the holder is destroyed, and the node at frame+8 is
// released the same way.
GT_FUNCTION(0x08A8A034u, func_08A8A034, Void, (Game &game, u32, u32 name, u32 selector, u32 pointer_address)) {
    Frame frame(game, 0x30u);
    const u32 string_slot = frame.at(8u);
    const u32 scratch = frame.at(4u);
    put(game, string_slot, 0x08D74FDCu);
    if (selector == 1u) {
        const u32 pointer = word(game, pointer_address);
        if (pointer == 0u) gt_core_null_object_check(game);
        call_virtual(game, pointer, 0xCu, {scratch, pointer});
        func_08B855E0(game, string_slot, scratch);
        const u32 head = word(game, scratch);
        if (head - 0xCu != 0x08D74FD0u) {
            if (static_cast<s32>(func_08B60804(game, head - 4u, 0xFFFFFFFFu)) <= 0)
                func_08B8542C(game, head - 0xCu);
        }
    }
    func_08A89AA0(game, frame.at(0xCu), name);
    const u32 holder = word(game, frame.at(0xCu));
    if (holder == 0u) gt_core_null_object_check(game);
    func_08A89F54(game, holder, string_slot);
    gt_core_holder_destroy(game, frame.at(0xCu));
    const u32 head = word(game, string_slot);
    if (head - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, head - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, head - 0xCu);
    }
}

// self = a0, arg = a1. Calls virtual +8 of the object at arg with (arg, word(self+0x78)), then takes word(self+0x30)
// (reports 0x08CB1CC0 when null) and tail-calls 0x08A907CC(object, arg).
GT_FUNCTION(0x08A8C628u, func_08A8C628, Word, (Game &game, u32 self, u32 arg)) {
    u32 next;
    {
        Frame frame(game, 0x10u);
        call_virtual(game, arg, 8u, {arg, word(game, self + 0x78u)});
        next = word(game, self + 0x30u);
        if (next == 0u) gt_core_null_object_check(game);
    }
    return func_08A907CC(game, next, arg);
}

// self = a0, value = a1. Appends value to the vector at object+0x1C (object = word(self+0x30), reporting 0x08CB1E08
// when null) and returns the old element count (end - begin) / 4.
GT_FUNCTION(0x08A907CCu, func_08A907CC, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0u);
    put(game, slot, value);
    const u32 probe = word(game, self + 0x30u);
    if (probe == 0u) gt_core_null_object_check(game);
    const u32 begin = word(game, probe + 0x1Cu);
    const u32 range_end = word(game, probe + 0x20u);
    const u32 count = static_cast<u32>(static_cast<s32>(range_end - begin) >> 2);
    const u32 object = word(game, self + 0x30u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 vec = object + 0x1Cu;
    const u32 storage_end = word(game, vec + 4u);
    const u32 capacity = word(game, vec + 8u);
    if (storage_end == capacity) {
        func_08C2C09C(game, vec, storage_end, slot);
    } else {
        u32 next_end = storage_end;
        if (next_end != 0u) {
            put(game, next_end, word(game, slot));
            next_end = word(game, vec + 4u);
        }
        put(game, vec + 4u, next_end + 4u);
    }
    return count;
}

// Appends the entry for range (the range's count is (end - first) / 4) to the object keyed by the third argument's word, then creates an integer
// object (0x08A85B1C) for the owner; answers the owner.
GT_FUNCTION(0x08A9A048u, func_08A9A048, Void, (Game &game, u32 owner, u32 range, u32 key_address)) {
    Frame frame(game, 0x10u);
    const u32 first = word(game, range + 0x14u);
    const u32 last = word(game, range + 0x18u);
    const u32 answer = func_08A98CDC(game, range, word(game, key_address), 0u, static_cast<u32>(signed_of(last - first) >> 2));
    adhoc_new_integer_object(game, owner, answer);
}

// Copies the current singleton (0x08A9DCB0(0)) into self (0x08A5BAB8), then answers the singleton when its byte +0x7C is
// nonzero, otherwise answers 0x08A9C340(singleton).
GT_FUNCTION(0x08A9DD70u, func_08A9DD70, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 first = func_08A9DCB0(game, 0u);
    put(game, frame.at(0u), first);
    gt_core_holder_copy_2(game, self, frame.at(0u));
    const u32 probe = func_08A9DCB0(game, 0u);
    if (u8_at(game, probe + 0x7Cu) != 0u) {
        return probe;
    }
    const u32 made = func_08A9DCB0(game, 0u);
    return func_08A9C340(game, made);
}

} // namespace gt::game
