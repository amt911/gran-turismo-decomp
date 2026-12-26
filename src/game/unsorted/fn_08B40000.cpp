// Functions from 08B40000 on, in address order.
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B40140u, func_08B40140, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 2444u, value);
}

// Allocates a 0x4000-byte buffer, then creates and starts the object that uses it.
GT_FUNCTION(0x08B40158u, func_08B40158, Word, (Game &game, u32 argument_value)) {
    const Frame frame(game, 0x20u);
    const u32 buffer = func_08B2B4D8(game, 0x10u, 0x4000u);
    put(game, 0x08D694FCu, buffer);
    put(game, frame.at(0x0u), buffer);
    put(game, frame.at(0x8u), 0x08B40860u);
    put(game, frame.at(0xCu), argument_value);
    put(game, frame.at(0x4u), 0x4000u);
    const u32 first = func_08B2E314(game, 0x5u, 0x1u);
    const u32 second = func_08B2E134(game, first);
    const u32 object = func_08B2E7DC(game, frame.at(0x8u), frame.at(0x0u), second);
    put(game, 0x08D69500u, object);
    return func_08B2E214(game, object);
}

// Clears the state word at 0x08D6CE00-based global (0x0900 bank: -0x3000 / -0x3004 slots) and releases each non-null
// object through func_08B1B99C and func_08B35254.
GT_FUNCTION(0x08B401DCu, func_08B401DC, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 first = word(game, 0x08D69500u);
    put(game, 0x08D69500u, 0u);
    if (first != 0u) func_08B1B99C(game, first);
    const u32 second = word(game, 0x08D694FCu);
    if (second != 0u) {
        gt_libc_free(game, second);
        put(game, 0x08D694FCu, 0u);
    }
}

GT_FUNCTION(0x08B40230u, func_08B40230, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B402D4u, func_08B402D4, Word, (Game &game, u32 a0)) {
    return gt_libc_page_heap_heap_lock(game, a0 + 0x12Cu);
}

GT_FUNCTION(0x08B402DCu, func_08B402DC, Word, (Game &game, u32 a0)) {
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, a0 + 0x12Cu));
}

GT_FUNCTION(0x08B404A8u, func_08B404A8, Word, (Game &game, u32 self)) {
    return word(game, self + 2368u);
}

GT_FUNCTION(0x08B404B0u, func_08B404B0, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 182u);
}

GT_FUNCTION(0x08B404B8u, func_08B404B8, Word, (Game &game, u32 self)) {
    return word(game, self + 188u);
}

GT_FUNCTION(0x08B404C0u, func_08B404C0, Word, (Game &)) {
    return 0u;
}

// Releases the member at +0xCC when its +4 word is set, then clears +0xC8 when that is set; answers the old +0xC8.
GT_FUNCTION(0x08B404C8u, func_08B404C8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        if (word(game, self + 0xD0u) != 0u) func_08B2C4DC(game, self + 0xCCu);
        const u32 value = word(game, self + 0xC8u);
        if (value != 0u) put(game, self + 0xC8u, 0u);
    }
}

GT_FUNCTION(0x08B4050Cu, func_08B4050C, Void, (Game &)) {
}

// --- 0x08B40514: reload a 0x230-byte parameter block into this ------------------------------------------------------------
// a0 = this, a1 = the block. The virtual at +0x9C of *this gates the whole thing; then, when the byte at block + 4 is set, the
// virtual at +0x54 of the object at this + 0xB0 is asked for (0x4E9B, 0, 1) and a negative answer aborts. The 0x348 bytes at
// this + 0x990 are cleared, the words at block + 5 (0x20 bytes) go to this + 0x998 and the 0x200 bytes at block + 0x25 to
// this + 0x9B8; the halfword at block + 0x22C becomes this + 0xBCE and 1 this + 0xBD0. Then this + 0x12C is locked, 0x08B402E4
// runs on (this, this + 0xBB8, -1, 1, 0), unlocked again, and the bytes at this + 0xB6, +0xB7, +0xBA become 1 with this + 0x93C = 0.
GT_FUNCTION(0x08B40514u, func_08B40514, Word, (Game &game, u32 self, u32 block)) {
    Frame frame(game, 0x10u);
    if (call_pointer(game, word(game, word(game, self) + 0x9Cu), {self}).v0 == 0u) {
        return 0u;
    }
    put(game, self + 0x944u, word(game, block));
    const bool reload = u8_at(game, block + 4u) != 0u;
    if (reload) {
        const u32 owner = word(game, self + 0xB0u);
        if (static_cast<s32>(call_pointer(game, word(game, word(game, owner) + 0x54u), {owner, 0x4E9Bu, 0u, 1u}).v0) < 0) {
            return 0u;
        }
        gt_libc_memset(game, self + 0x990u, 0u, 0x348u);
        func_08B7C830(game, self + 0x998u, block + 5u, 0x20u);
        u32 source_address = block + 0x25u;
        for (u32 destination_address = self + 0x9B8u; source_address != block + 0x225u;
             source_address += 0x10u, destination_address += 0x10u) {
            // the source is at an odd offset of the block: the original copies it with lwl / lwr
            put(game, destination_address, unaligned_word(game, source_address));
            put(game, destination_address + 4u, unaligned_word(game, source_address + 4u));
            put(game, destination_address + 8u, unaligned_word(game, source_address + 8u));
            put(game, destination_address + 0xCu, unaligned_word(game, source_address + 0xCu));
        }
        const u32 halfword = u16_at(game, block + 0x22Cu);
        put16(game, self + 0xBD0u, 1u);
        put16(game, self + 0xBCEu, halfword);
    }
    const u32 lock = self + 0x12Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    func_08B402E4(game, self, self + 0xBB8u, 0xFFFFFFFFu, 1u, 0u);
    gt_libc_page_heap_heap_unlock(game, lock);
    put8(game, self + 0xBAu, 1u);
    put8(game, self + 0xB6u, 1u);
    put(game, self + 0x93Cu, 0u);
    put8(game, self + 0xB7u, 1u);
    return 1u;
}

// True when the s16 entry `index` (< 0x20) matches what virtual +0x90 reports.
GT_FUNCTION(0x08B4080Cu, func_08B4080C, Word, (Game &game, u32 self, u32 a1)) {
    const s32 index = static_cast<s16>(a1);
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (index < 0x20) {
        const u32 table = word(game, self);
        const s32 stored = static_cast<s16>(u16_at(game, self + static_cast<u32>(index) * 2u + 0x948u));
        const u32 reported = call_pointer(game, word(game, table + 0x90u), {self, 1u}).v0;
        result = static_cast<u32>(stored) == reported ? 1u : 0u;
    }
    return result;
}

GT_FUNCTION(0x08B40DD0u, func_08B40DD0, Void, (Game &)) {
}

// Looks up a record for an object and, if it matches the kind and is active, compares its stored
// reference against a clock and stores the midpoint of a pair of 64-bit timestamps.
GT_FUNCTION(0x08B413F0u, func_08B413F0, Void, (Game &game, u32 object, u32 first, u32, u32 block, u32 kind, u32, u32 argument_a, u32 argument_b)) {
    Frame frame(game, 0x20u);
    if (kind != 0x20u) return;
    const u32 record = func_08B3F098(game, object + 0x8DCu, first, argument_a, argument_b);
    if (record == 0u) return;
    if (u8_at(game, record + 4u) == 0u) return;
    const u32 handle = word(game, object + 0xB0u);
    const GuestResult current = call_virtual(game, handle, 0x1Cu, {handle});
    const u64 reference = pair(current.v0, current.v1);
    const auto pair_at = [&](u32 offset) {
        return pair(word(game, block + offset), word(game, block + offset + 4u));
    };
    const s64 difference = static_cast<s64>(pair_at(8u) - reference);
    const u64 magnitude = static_cast<u64>(difference < 0 ? -difference : difference);
    const u32 sign = difference < 0 ? 0xFFFFFFFFu : 0u;
    const u32 borrow = (static_cast<u32>(difference) ^ sign) < static_cast<u32>(magnitude) ? 1u : 0u;
    func_08B3EA3C(game, word(game, object + 0x930u), borrow, static_cast<u32>(magnitude), static_cast<u32>(magnitude >> 32));
    const u64 limit = func_08B3EA88(game, word(game, object + 0x930u), 0x14);
    if (static_cast<s64>(limit) < static_cast<s64>(magnitude)) return;
    const s64 sum = static_cast<s64>(pair_at(0x18u) + (pair_at(0x10u) - reference));
    const u64 half = static_cast<u64>(sum / 2);
    put(game, object + 0x920u, static_cast<u32>(half));
    put(game, object + 0x924u, static_cast<u32>(half >> 32));
}

GT_FUNCTION(0x08B41560u, func_08B41560, Word, (Game &game, u32 a0, u32 key)) {
    // Finds the used slot with this key and returns the value behind its object.
    const u32 table = a0 + 0x454;
    const u32 count = word(game, table + 0x480);
    u32 result = 0;
    for (u32 index = 0; index != count; ++index) {
        if (u8_at(game, table + index + 0x400) == 0) continue;
        if (word(game, table + (index << 2) + 0x200) != key) continue;
        if (static_cast<s32>(index) >= 0) {
            const u32 object = word(game, (index << 2) + table);
            if (object != 0) {
                const u32 inner = word(game, object);
                if (inner != 0) result = word(game, inner + 0x4);
            }
        }
        break;
    }
    return result;
}

// Calls func_08B41954 with its two arguments swapped.
GT_FUNCTION(0x08B41AD0u, func_08B41AD0, Word, (Game &game, u32 first, u32 second, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    const Frame frame(game, 0x10u);
    return func_08B41954(game, second, first, a2, a3, a4, a5, a6, a7);
}

// 0x08B41FAC (a0 = object with a table at +0x8DC, a1 = a key): 0x08B3F3C8(+0x8DC) answers the first node; each node's word
// at +0 is a record whose field at +0x12 is tested with 0x08B3F9E0(record, key) and 0x08B3F980(record), and the walk
// continues through the node's word at +8. The first hit tail-calls 0x08B41F70(a0, the record's halfword at +0); an
// exhausted walk answers 0.
GT_FUNCTION(0x08B41FACu, func_08B41FAC, Void, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x20u);
    u32 current = func_08B3F3C8(game, self + 0x8DCu);
    if (current == 0u) {
        return;
    }
    u32 record = 0u;
    for (;;) {
        record = word(game, current);
        const u32 field = record + 0x12u;
        if (func_08B3F9E0(game, field, key) != 0u) break;
        if (func_08B3F980(game, field, key) != 0u) break;
        current = word(game, current + 8u);
        if (current == 0u) {
            return;
        }
    }
    frame.close();
    func_08B41F70(game, self, u16_at(game, record));
}

// func_08B4211C (232 bytes): teardown of the object at a0: two sub-objects, the 0xB0 owner (two virtual
// calls, then a release), a pending slot at 0x930, then a tail call to func_08B3457C with a0 = self + 0x12C.
GT_FUNCTION(0x08B4211Cu, func_08B4211C, Word, (Game &game, u32 self)) {
    const u32 part = self + 0x12Cu;
    {
        // The frame lives until the asm's `addiu $sp, $sp, 0x10` in the delay slot of the final `j`.
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, part);
        func_08B3EAE4(game, self + 0x154u);
        if (call_pointer(game, word(game, word(game, self) + 0xA4u), {self}).v0 != 0u) {
            call_pointer(game, word(game, word(game, self) + 0x40u), {self});
        }
        const u32 owner = word(game, self + 0xB0u);
        if (owner != 0u) {
            call_pointer(game, word(game, word(game, owner) + 0xCu), {owner});
            const u32 owner2 = word(game, self + 0xB0u);
            call_pointer(game, word(game, word(game, owner2)), {owner2});
            const u32 owner3 = word(game, self + 0xB0u);
            func_08B2CE7C(game, self + 0xCCu, owner3);
            put(game, self + 0xB0u, 0u);
        }
        func_08B41AF4(game, self, 0xFFFFFFFFu);
        func_08B3EBFC(game, self + 0x8DCu);
        const u32 pending = word(game, self + 0x930u);
        if (pending != 0u) {
            func_08B2CE7C(game, self + 0xCCu, pending);
            put(game, self + 0x930u, 0u);
        }
        func_08B404C8(game, self);
        func_08B3FF98(game, self);
    }
    // Tail jump: a0 = part, sp already restored, ra left as the caller's.
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, part));
}

// Starts the job of `object` from the 0x18-byte `setup` block, under the lock at +0x12C: builds the two records at +0x930 / +0xB0
// and asks the second one through its virtuals. Returns 1 and sets byte +0xAD when it starts; 0 on refusal or if already started.
GT_FUNCTION(0x08B4235Cu, func_08B4235C, Word, (Game &game, u32 object, u32 setup)) {
    Frame frame(game, 0x40u);
    if (u8_at(game, object + 0xADu) != 0u) return 0u;
    const u32 lock = object + 0x12Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    func_08B084A8(game, object);
    func_08B3FF98(game, object);
    const u32 limit = u16_at(game, setup + 2u);
    put16(game, object + 0x934u, limit != 0u ? limit : 0x20u);
    const u32 heap = object + 0xCCu;
    const u32 previous = word(game, object + 0xB0u);
    if (previous != 0u) {
        call_virtual(game, previous, 0u, {previous});
        func_08B2CE7C(game, heap, word(game, object + 0xB0u));
        put(game, object + 0xB0u, 0u);
    }
    func_08B404C8(game, object);
    put(game, object + 0xC8u, object + 0xCE0u);
    func_08B2C8A0(game, heap, object + 0xCE0u, 0x20000u);
    const u32 first = func_08B2CB18(game, heap, 0x648u, 0x10u);
    if (first != 0u) func_08B3E900(game, first);
    put(game, object + 0x930u, first);
    const u32 second = func_08B2CB18(game, heap, 0x4950u, 0x10u);
    if (second != 0u) func_08B47588(game, second);
    put(game, object + 0xB0u, second);
    bool ready = call_virtual(game, second, 8u, {second, heap}).v0 != 0u;
    if (ready) {
        u32 record = word(game, object + 0xB0u);
        call_virtual(game, record, 0x28u, {record, u8_at(game, setup + 0x10u)});
        record = word(game, object + 0xB0u);
        call_virtual(game, record, 0x30u, {record, u8_at(game, setup + 0x11u)});
        put(game, object + 0x98Cu, word(game, setup + 8u));
        put(game, object + 0x988u, word(game, setup + 0x14u));
        func_08B40080(game, object);
        record = word(game, object + 0xB0u);
        ready = call_virtual(game, record, 0x5Cu, {record, 0x4E9Du}).v0 != 0u && u16_at(game, object + 0xB4u) == 0u;
    }
    u32 result = 0u;
    if (ready) {
        const u32 timeout = u16_at(game, setup);
        put16(game, object + 0xB4u, timeout != 0u ? timeout : 0x4E20u);
        func_08B3FA98(game, frame.at(0u));
        const u32 record = word(game, object + 0xB0u);
        if (call_virtual(game, record, 0x40u, {record, u16_at(game, object + 0xB4u), frame.at(0u)}).v0 != 0u) {
            gt_libc_memset(game, object + 0x990u, 0u, 0x348u);
            func_08B3F7CC(game, object + 0xBB8u, frame.at(0u));
            put8(game, object + 0xADu, 1u);
            result = 1u;
        }
    }
    if (result == 0u) call_virtual(game, object, 0x14u, {object});
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// 0x08B426A8 (a0 = an object, a1 = a key, a2 = a word, a3 = a byte): looks the key up in the table at a0 + 0x8DC through 0x08B3EE18 and, only
// when it is found, passes the entry with the object, a2 and the byte to 0x08B42618 and returns its answer; otherwise v0 = 0.
GT_FUNCTION(0x08B426A8u, func_08B426A8, Void, (Game &game, u32 object, u32 key, u32 argument_value, u32 a3)) {
    const u32 flags = a3 & 0xFFu;
    Frame frame(game, 0x10u);
    const u32 found = func_08B3EE18(game, object + 0x8DCu, key);
    u32 answer = 0u;
    if (found != 0u) answer = func_08B42618(game, object, found, argument_value, flags);
}

// 0x08B43B3C (holder = the holder, key_low/key_high = the key, key_argument = the caller's a1): asks the object at +0xB0
// through its vtable's +0x3C for the value the whole function answers with, then looks for the first slot of the +0x454 table
// whose presence byte at +0x400 is set, keeps the first node of that bucket list whose range (+0x20 / +0x24, length
// +0x10) holds the key and whose +0x16 tag matches the holder's virtual +0x90, and hands it to 0x08B42A90 (or walks the
// +0x8DC table's entries whose +5 flag is set through 0x08B42618).
GT_FUNCTION(0x08B43B3Cu, func_08B43B3C, Void, (Game &game, u32 holder, u32 key_argument, u32 key_low, u32 key_high)) {
    Frame frame(game, 0x560u);
    const u32 object = word(game, holder + 0xB0u);
    const GuestResult first = call_virtual(game, object, 0x3Cu, {object, key_argument, key_low, key_high});
    const u32 answered = first.v0;
    const u32 tag = first.v1;
    const u32 list = holder + 0x454u;
    const u32 count = word(game, list + 0x480u);
    if (count == 0u) return;
    u32 result = answered;
    u32 index = 0u;
    u32 cursor = list;
    u32 head_address;
    if (u8_at(game, list + 0x400u) != 0u) {
        head_address = list;
    } else {
        for (;;) {
            ++index;
            result = u8_at(game, cursor + 0x401u);
            if (index == count) return;
            cursor += 1u;
            if (result != 0u) break;
        }
        head_address = list + index * 4u;
    }
    u32 node = word(game, head_address);
    result = head_address;
    while (node != 0u) {
        const u32 entry = word(game, node);
        if (entry != 0u) {
            result = func_08B3E6E8(game, entry);
            if (result != 0u) {
                result = word(game, entry + 0x10u);
                if (result != 0u) {
                    const u32 low = key_low - word(game, entry + 0x20u);
                    const u32 borrow = key_low < low ? 1u : 0u;
                    const u32 high = key_high - word(game, entry + 0x24u) - borrow;
                    const u32 sign = static_cast<u32>(static_cast<s32>(high) >> 31);
                    const u32 magnitude_low_a = low ^ sign;
                    const u32 magnitude_high_a = high ^ sign;
                    const u32 magnitude_low = magnitude_low_a - sign;
                    const u32 carry = magnitude_low_a < magnitude_low ? 1u : 0u;
                    const u32 magnitude_high = (magnitude_high_a - sign) - carry;
                    const bool negative = static_cast<s32>(magnitude_high) < 0;
                    const bool within = magnitude_low < word(game, entry + 0x10u);
                    if (negative || (magnitude_high == 0u && within)) {
                        result = 1u;
                    } else {
                        result = 0u;
                        const u32 wanted = static_cast<u32>(s16_at(game, entry + 0x16u));
                        const GuestResult own = call_virtual(game, holder, 0x90u, {holder});
                        result = own.v0;
                        if (wanted == result) {
                            put(game, entry + 0x20u, key_low);
                            put(game, entry + 0x24u, key_high);
                            result = func_08B3E6BC(game, entry);
                            if (result != 0u) {
                                func_08B3E65C(game, entry);
                                put(game, entry + 0x18u, key_low);
                                put(game, entry + 0x1Cu, key_high);
                                func_08B47AB8(game, frame.at(0u));
                                put(game, frame.at(0x14u), 0x4E29u);
                                put(game, frame.at(8u), answered);
                                put(game, frame.at(0xCu), tag);
                                func_08B47AD4(game, frame.at(0u), word(game, entry + 0xCu) + 0x18u);
                                const u32 built = func_08B47B40(game, frame.at(0u), 0u);
                                put(game, built, 0u);
                                put(game, built + 8u, 0u);
                                put(game, built + 0xCu, 0u);
                                put(game, built + 0x10u, 0u);
                                put(game, built + 0x14u, 0u);
                                put(game, built + 4u, 0u);
                                put8(game, built, 0u);
                                put16(game, built + 8u, u16_at(game, entry));
                                put16(game, built + 0xAu, u16_at(game, entry + 0x16u));
                                put(game, built + 0xCu, word(game, entry + 0xCu));
                                put(game, built + 0x14u, word(game, entry + 0x1Cu));
                                put(game, built + 0x10u, word(game, entry + 0x18u));
                                gt_libc_memcpy(game, built + 0x18u, word(game, entry + 0x58u), word(game, entry + 0xCu));
                                const u32 marker = u16_at(game, frame.at(0u));
                                if (u8_at(game, entry + 0x14u) != 0u || u8_at(game, entry + 0x15u) != 0u) {
                                    func_08B42A90(game, holder, 0x4E29u, built, marker, 0u, 1u, 0u, 0u);
                                } else {
                                    result = func_08B3F3C8(game, holder + 0x8DCu);
                                    if (result != 0u) {
                                        u32 link = result;
                                        for (;;) {
                                            const u32 item = word(game, link);
                                            const u32 item_tag = u16_at(game, item);
                                            const GuestResult tag_call = call_virtual(game, holder, 0x90u, {holder});
                                            result = tag_call.v0;
                                            if (item_tag != result) {
                                                result = u8_at(game, item + 5u);
                                                if (result != 0u)
                                                    result = func_08B42618(game, holder, item, frame.at(0u), 1u);
                                            }
                                            link = word(game, link + 8u);
                                            if (link == 0u) break;
                                        }
                                    }
                                }
                                func_08B47ACC(game);
                            }
                        }
                    }
                }
            }
        }
        node = word(game, node + 8u);
    }
}

} // namespace gt::game
