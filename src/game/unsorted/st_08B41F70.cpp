// Structured rewrites of functions from 08B41F70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For event kind 0x58 (argument 4): the child at +0xB0 gets the record (argument 3) through its virtual +0x50, then 0x08B41F70 and 0x08B402AC run.
GT_FUNCTION(0x08B42060u, func_08B42060, Void, (Game &game, u32 self, u32, u32, u32 record, u32 kind, u32 a5, u32 a6, u32 a7)) {
    {
        Frame frame(game, 0x10u);
        if (kind != 0x58u) return;
        const u32 child = word(game, self + 0xB0u);
        const u32 method = word(game, word(game, child) + 0x50u);
        call_virtual(game, child, 0x50u, {child, record + 0x1Au, method, record, kind, a5, a6, a7});
        func_08B41F70(game, self, u16_at(game, record + 8u));
    }
    func_08B402AC(game, self);
}

// For event kind 0xC (argument 4): tail-calls 0x08B41AF4 with the signed half-word at +8 of the record (argument 3).
GT_FUNCTION(0x08B42100u, func_08B42100, Void, (Game &game, u32 a0, u32, u32, u32 a3, u32 a4)) {
    if (a4 != 0xCu) return;
    func_08B41AF4(game, a0, static_cast<u32>(s16_at(game, a3 + 8u)));
}

// One past the highest item number: starts from (virtual +0x90) * (half-word +0x934), and in the first used list of the table at +0x454
// takes the largest number (+0) of the items whose group (+0x16) equals the virtual +0x90 result.
GT_FUNCTION(0x08B42204u, func_08B42204, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 groups = call_virtual(game, self, 0x90u, {self}).v0;
    const u32 per_group = u16_at(game, self + 0x934u);
    const u32 table = self + 0x454u;
    const u32 count = word(game, table + 0x480u);
    s32 highest = signed_of(groups * per_group - 1u);
    u32 index = 0u;
    while (index != count && u8_at(game, table + 0x400u + index) == 0u) ++index;
    if (index != count) {
        for (u32 node = word(game, table + index * 4u); node != 0u; node = word(game, node + 8u)) {
            const u32 item = word(game, node);
            if (item == 0u) continue;
            const s32 group = s16_at(game, item + 0x16u);
            const u32 wanted = call_virtual(game, self, 0x90u, {self}).v0;
            if (static_cast<u32>(group) != wanted) continue;
            const s32 number = s16_at(game, item);
            if (number > highest) highest = number;
        }
    }
    return static_cast<u32>(highest) + 1u;
}

// Builds a local block from argument 2 (0x08B3FF90, then 0x08B3FA3C with 0x4E9C) and passes it to the virtual +0x60 of the helper at +0xB0.
GT_FUNCTION(0x08B4257Cu, func_08B4257C, Void, (Game &game, u32 self, u32, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 block = frame.at(0u);
    func_08B3FF90(game, block, source);
    func_08B3FA3C(game, block, 0x4E9Cu);
    const u32 helper = word(game, self + 0xB0u);
    call_virtual(game, helper, 0x60u, {helper, 0x2714u, self + 0x990u, 0x348u, block, 1u});
}

// If the virtual +0xA4 allows it, looks up a record with 0x08B4043C and returns its first half-word; -1 otherwise.
GT_FUNCTION(0x08B42974u, func_08B42974, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x60u);
    u32 result = 0xFFFFFFFFu;
    if (call_virtual(game, self, 0xA4u, {self}).v0 != 0u) {
        const u32 record = frame.at(0u);
        func_08B3F478(game, record);
        const u32 found = func_08B4043C(game, self, record);
        const u32 number = u16_at(game, record);
        if (found != 0u) result = number;
    }
    return result;
}

// When virtual +0xA4 is true and +0xA0 false, looks up a record and passes it with arguments 1-3 and the low byte of argument 4 to 0x08B40950.
GT_FUNCTION(0x08B429D0u, func_08B429D0, Word, (Game &game, u32 self, u32 event, u32 data, u32 size, u32 a4)) {
    const u32 flag = a4 & 0xFFu;
    Frame frame(game, 0x70u);
    if (call_virtual(game, self, 0xA4u, {self}).v0 != 0u && call_virtual(game, self, 0xA0u, {self}).v0 == 0u) {
        const u32 record = frame.at(0u);
        func_08B3F478(game, record);
        if (func_08B4043C(game, self, record) != 0u) {
            return func_08B40950(game, self, record, event, data, size, flag);
        }
    }
    return 0u;
}

// For a 0x10-byte message (argument 4) with a timestamp at +8 (argument 3): finds the sender's slot by the key in arguments 6-7, answers it
// with both clocks, sends it every matching item of the first used list, and finishes with event 0x4E26.
GT_FUNCTION(0x08B43FC8u, func_08B43FC8, Void, (Game &game, u32 self, u32 a1, u32, u32 message, u32 a4, u32, u32 a6, u32 a7)) {
    Frame frame(game, 0x70u);
    if (a4 != 0x10u) return;
    const u32 slot = func_08B3F098(game, self + 0x8DCu, a1, a6, a7);
    if (slot == 0u) return;
    put8(game, slot + 5u, 1u);
    const GuestResult both = call_virtual(game, self, 0x8Cu, {self, 0u});
    const u32 now_low = both.v0;
    const u32 now_high = both.v1;

    const u32 sent_low = word(game, message + 8u);
    const u32 sent_high = word(game, message + 0xCu);
    const u64 elapsed = (static_cast<u64>(now_high) << 32 | now_low) - (static_cast<u64>(sent_high) << 32 | sent_low);

    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x30u), sent_low);
    put(game, frame.at(0x34u), sent_high);
    put(game, frame.at(0x38u), now_low);
    put(game, frame.at(0x3Cu), now_high);
    put(game, frame.at(0x40u), static_cast<u32>(elapsed));
    put(game, frame.at(0x44u), static_cast<u32>(elapsed >> 32));
    put(game, frame.at(0x48u), 1u);
    put(game, frame.at(0x4Cu), 0u);
    func_08B40950(game, self, slot, 0x2713u, frame.at(0x28u), 0x28u, 1u);

    const u32 table = self + 0x454u;
    const u32 count = word(game, table + 0x480u);
    u32 index = 0u;
    while (index != count && u8_at(game, table + 0x400u + index) == 0u) ++index;
    if (index != count) {
        for (u32 node = word(game, table + index * 4u); node != 0u; node = word(game, node + 8u)) {
            const u32 item = word(game, node);
            if (item == 0u || func_08B3E6E8(game, item) == 0u) continue;
            const u32 field_8 = u8_at(game, item + 8u);
            const u32 number = static_cast<u32>(s16_at(game, item));
            const u32 field_28 = static_cast<u32>(s16_at(game, item + 0x28u));
            const u32 group = static_cast<u32>(s16_at(game, item + 0x16u));
            const u32 field_18 = word(game, item + 0x18u);
            const u32 field_1C = word(game, item + 0x1Cu);
            const u32 field_4 = word(game, item + 4u);
            const u32 slot_id = u16_at(game, slot);
            put(game, frame.at(0u), slot_id);
            func_08B42E74(game, self, number, field_28, group, field_18, field_1C, field_4, field_8);
        }
    }

    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x24u), 0u);
    put(game, frame.at(0x20u), u16_at(game, slot));
    put(game, frame.at(0x18u), word(game, slot + 0x38u));
    put(game, frame.at(0x1Cu), word(game, slot + 0x3Cu));
    const u32 key_low = word(game, slot + 0x38u);
    const u32 key_high = word(game, slot + 0x3Cu);
    func_08B42A90(game, self, 0x4E26u, frame.at(0x10u), 0x18u, 0u, 1u, key_low, key_high);
}

// Compares the clock of the member at +0xB0 with the stamp at +0x910; unless it is too recent (and argument 1's low byte is 0), stores the
// new stamp and calls 0x08B429D0 with a cleared 12-byte block.
GT_FUNCTION(0x08B4485Cu, func_08B4485C, Void, (Game &game, u32 self, u32 flags)) {
    Frame frame(game, 0x20u);
    const u32 member = word(game, self + 0xB0u);
    const GuestResult both = call_virtual(game, member, 0x1Cu, {member, flags});
    const u32 now_low = both.v0;
    const u32 now_high = both.v1;
    const u32 stamp_low = word(game, self + 0x910u);
    const u32 stamp_high = word(game, self + 0x914u);
    const u64 difference =
        (static_cast<u64>(now_high) << 32 | now_low) - (static_cast<u64>(stamp_high) << 32 | stamp_low);
    const u64 distance = static_cast<s64>(difference) < 0 ? 0u - difference : difference;
    const u32 distance_low = static_cast<u32>(distance);
    const s32 distance_high = signed_of(static_cast<u32>(distance >> 32));
    const bool forced = (flags & 0xFFu) != 0u;
    if (!forced && (distance_high < 0 || (distance_high == 0 && distance_low < 0xBB9u))) {
        const u32 state = word(game, self + 0x930u);
        if (word(game, state + 0x644u) == 0x64u) {
            return;
        }
        if (distance_high < 0 || distance_low < 0xC9u) {
            return;
        }
    }
    put(game, self + 0x910u, now_low);
    put(game, self + 0x914u, now_high);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    func_08B429D0(game, self, 1u, frame.at(0u), 0xCu, 1u);
}

// With the flag at +0xAD set and a member at +0xB0: under the lock at +0x12C, records the clock (virtual +0x8C), runs the update
// calls and the member's virtual +0x10, and counts the pass at +0xC4.
GT_FUNCTION(0x08B44B24u, func_08B44B24, Word, (Game &game, u32 self)) {
    const u32 lock = self + 0x12Cu;
    {
        Frame frame(game, 0x10u);
        if (u8_at(game, self + 0xADu) == 0u) {
            return 0u;
        }
        if (word(game, self + 0xB0u) == 0u) {
            return 0u;
        }
        gt_libc_page_heap_heap_lock(game, lock);
        if (word(game, self + 0xB0u) != 0u) {
            const GuestResult both = call_virtual(game, self, 0x8Cu, {self, 0u});
            const u32 now_low = both.v0;
            const u32 now_high = both.v1;
            put(game, self + 0x928u, now_low);
            put(game, self + 0x92Cu, now_high);
            func_08B44948(game, self, 0u, now_low, now_high);
            func_08B43A38(game, self);
            if (call_virtual(game, self, 0xBCu, {self}).v0 != 0u) {
                func_08B43B3C(game, self, 0u, word(game, self + 0x928u), word(game, self + 0x92Cu));
            }
            const u32 member = word(game, self + 0xB0u);
            call_virtual(game, member, 0x10u, {member});
        }
        func_08B084F0(game, self);
        const u32 passes = word(game, self + 0xC4u) + 1u;
        put(game, self + 0xC4u, passes);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Runs the object's virtual +0x14, clears the byte at +0x8C, runs virtual +0x4C (with the table as argument 1) and tail-calls virtual +0x18.
GT_FUNCTION(0x08B46328u, func_08B46328, Word, (Game &game, u32 self)) {
    u32 last_method = 0u;
    {
        Frame frame(game, 0x10u);
        call_virtual(game, self, 0x14u, {self});
        const u32 table = word(game, self);
        put8(game, self + 0x8Cu, 0u);
        call_pointer(game, word(game, table + 0x4Cu), {self, table});
        last_method = word(game, word(game, self) + 0x18u);
    }
    return call_address(game, last_method, {self}).v0;
}

} // namespace gt::game
