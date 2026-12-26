// Functions from 088DC000 on, in address order.
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Stores the 8-byte record a1, with its first byte set to 1, in slot a0 and clears that byte again.
GT_FUNCTION(0x088DC128u, func_088DC128, Word, (Game &game, u32 a0, u32 record, u32 owner)) {
    const u32 offset = a0 * 8u;
    u32 bytes[8];
    for (u32 i = 0u; i < 8u; ++i) bytes[i] = u8_at(game, record + i);
    bytes[0] = 1u;
    Frame frame(game, 0x10u);
    const u32 slot = word(game, owner + 0x598u) + offset;
    for (u32 i = 0u; i < 8u; ++i) put8(game, slot + i, static_cast<u8>(bytes[i]));
    const u32 table = word(game, owner + 0x598u);
    put8(game, table + offset, 0u);
    return table;
}

// 0x088DC1B8 (a0 = this, a1 = a byte value): stores the value at this + 0x30 (unchanged when it is the same) and its low
// byte at this->0x130 + 1; when this->0x640 holds something, 0x088E649C(that, the byte at this + 0x30) finishes. v0 = the
// pointer at this + 0x130 on both paths.
GT_FUNCTION(0x088DC1B8u, func_088DC1B8, Void, (Game &game, u32 self, u32 value)) {
    const u32 current = word(game, self + 0x30u);
    if (current != value) put(game, self + 0x30u, value);
    const u32 status = word(game, self + 0x130u);
    put8(game, status + 1u, value);
    const u32 pending = word(game, self + 0x640u);
    if (pending != 0u) func_088E649C(game, pending, u8_at(game, self + 0x30u));
}

// 0x088DC48C (a0 = a scene/race object): refreshes the object and its two entities, then notifies the
// members at +0x148 (slot 0x68 with the entity, a0[0x18] and the second entity), +0x14C (slot 0x14) and
// +0x5CC (slot 0xC), the effect at +0x154 (func_088F4A84), runs func_088DC1B8(self), func_088D1E14 /
// func_088D1E80 on a0[0x618], and lets +0x5C8 (slot 0x34) and +0x594 (func_088E7688) see the entities.
// With a0[0x640] set, func_088E5C88 opens it and every func_088D9F80(self) record i (func_088E4C08(writer, i))
// is filled: index at +0, 0xFFFF at +2, zero at +4, the block value 0x481907FF (or 0) at +8, +0x10..+0x4C
// and 0x00 at +0x50..+0x6E (16 halfwords), and a0[0x80] / a0[0x84] at +0x78 / +0x7C; without it, the
// halfword at +4 of a0[0x130] is copied to its +0xA. Then the object's flags are cleared (+0x1E = 1,
// +0xB0 = 0, +0x38..+0x44 of a0[0x130] = 0, +0xF of it = 0) and func_088D78D8(self, 1) runs, followed by
// a0[0x5BE] = 0. v0 is that last call's result.
GT_FUNCTION(0x088DC48Cu, func_088DC48C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 entity = func_088FE518(game, word(game, self + 0x14u));
    const u32 second = func_088D5EAC(game, self + 4u);
    if (word(game, self + 0x5D4u) != 0u) {
        if (word(game, self + 0x5D0u) != 0u) {
            func_088F9F00(game, word(game, self + 0x5D4u));
            func_08B043D8(game, word(game, self + 0x5D0u));
            put(game, self + 0x5DCu, entity);  // both stores sit before the first 0x08B03A1C call (one in its delay slot)
            put(game, self + 0x5E4u, entity);
            func_08B03A1C(game, word(game, self + 0x5D0u), self + 0x5D8u);
            func_08B03A1C(game, word(game, self + 0x5D0u), self + 0x5E0u);
            func_08B03A2C(game, word(game, self + 0x5D0u), 1u);
        }
    }
    {
        const u32 member = word(game, self + 0x148u);
        call_pointer(game, word(game, word(game, member) + 0x68u), {member, entity, second});
    }
    if (word(game, self + 0x14Cu) != 0u) {
        const u32 member = word(game, self + 0x14Cu);
        call_pointer(game, word(game, word(game, member) + 0x14u), {member, entity, word(game, self + 0x18u), second});
    }
    if (word(game, self + 0x5CCu) != 0u) {
        const u32 member = word(game, self + 0x5CCu);
        call_pointer(game, word(game, word(game, member) + 0xCu), {member, entity, word(game, self + 0x18u), second});
    }
    if (word(game, self + 0x154u) != 0u) {
        func_088F4A84(game, word(game, self + 0x154u), second);
    }
    // a1 = 3 on both paths of the +0x154 test (the delay slot sets it), and stays until the 0x5C8 block.
    func_088DC1B8(game, self, 3u);
    func_088D1E14(game, word(game, self + 0x618u));
    func_088D1E80(game, word(game, self + 0x618u));
    if (word(game, self + 0x5C8u) != 0u) {
        const u32 holder = word(game, self + 0x5C8u);
        const u32 target = word(game, word(game, holder) + 0x34u);
        const u32 first_answer = func_088FE6A0(game, word(game, self + 0x14u));
        const u32 argument_value = func_088FE3A4(game, word(game, self + 0x14u));
        // jalr s1 with a0 = s3 (holder), a1 = s0 (the 0x088FE6A0 answer) and a2 = the 0x088FE3A4 answer.
        call_pointer(game, target, {holder, first_answer, argument_value});
    }
    if (word(game, self + 0x594u) != 0u) {
        const u32 holder = word(game, self + 0x594u);
        const u32 argument_value = func_088FE6A0(game, word(game, self + 0x14u));
        func_088E7688(game);
    }
    if (word(game, self + 0x640u) != 0u) {
        func_088E5C88(game, word(game, self + 0x640u), u8_at(game, self + 0x5BEu));
        for (u32 i = 0u; signed_of(i) < signed_of(func_088D9F80(game, self)); ++i) {
            const u32 record = func_088E4C08(game, word(game, self + 0x640u), i);
            const u32 value = u8_at(game, self + 0x27u) != 0u ? 0u : 0x48190000u | 0x7FFu;  // a2
            put(game, record + 8u, 0u);
            put16(game, record, i);
            put16(game, record + 2u, 0xFFFFFFFFu);
            put8(game, record + 4u, 0u);
            put16(game, record + 0xCu, 0u);
            put16(game, record + 0xEu, 0u);
            put(game, record + 8u, value);
            put(game, record + 0x78u, word(game, self + 0x80u));
            put(game, record + 0x7Cu, word(game, self + 0x84u));
            for (u32 k = 0u; k < 16u; ++k) {
                // the byte at +0x27 is read again for every word
                put(game, record + 0x10u + 4u * k, u8_at(game, self + 0x27u) != 0u ? 0u : 0x48190000u | 0x7FFu);
                put16(game, record + 0x50u + 2u * k, 0u);
            }
        }
    } else {
        const u32 target = word(game, self + 0x130u);
        put16(game, target + 0xAu, u16_at(game, target + 4u));
    }
    const u32 target = word(game, self + 0x130u);
    put8(game, target + 0xFu, 0u);
    put(game, target + 0x38u, 0u);
    put(game, target + 0x3Cu, 0u);
    put(game, target + 0x40u, 0u);
    put(game, target + 0x44u, 0u);
    put8(game, self + 0x1Eu, 1u);
    put(game, self + 0xB0u, 0u);
    func_088D78D8(game, self, 1u);
    put8(game, self + 0x5BEu, 0u);
}

// func_088DC7C0(this, n): for n < 2: the bits 1, 0, ... of the byte +0xE of the object +0x130 cleared while the bit
// index stays at or above n.
GT_FUNCTION(0x088DC7C0u, func_088DC7C0, Void, (Game &game, u32 a0, u32 a1)) {
    const auto limit = static_cast<s32>(a1);
    if (limit >= 2) return;
    s32 bit = 1;
    do {
        const u32 object = word(game, a0 + 304u);
        const u32 value = u8_at(game, object + 14u);
        put8(game, object + 14u, value & ~(1u << (static_cast<u32>(bit) & 31u)));
        --bit;
    } while (!(bit < limit));
}

GT_FUNCTION(0x088DC850u, func_088DC850, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    return func_088DC804(game, a0, a1, a2, a3, a4, a5);
}

// func_088DC858(this, i) -> slot i's word at +0x1C, or 0 out of range.
GT_FUNCTION(0x088DC858u, func_088DC858, Word, (Game &game, u32 self, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    u32 value = 0u;
    if (i >= 0) {
        Frame frame(game, 0x10u);
        if (i < static_cast<s32>(func_088D9F80(game, self)))
            value = word(game, (word(game, self + 0xC0u) + (static_cast<u32>(i)) * 0x2F8u) + 0x1Cu);
    }
    return value;
}

GT_FUNCTION(0x088DC8C0u, func_088DC8C0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 record = word(game, self + 0xC0u) + a1 * 0x2F8u;
    u32 result = 1u;
    if (word(game, record + 0x1Cu) != 0u && (word(game, record + 0x2E4u) == 0u || u8_at(game, self + 0x5BCu) == 0u)) result = 0u;
    return result;
}

// func_088DC90C(this, i) -> slot i's type (+4), or 3 when i is out of range.
GT_FUNCTION(0x088DC90Cu, func_088DC90C, Word, (Game &game, u32 self, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    u32 type = 3u;
    if (i >= 0) {
        Frame frame(game, 0x10u);
        if (i < static_cast<s32>(func_088D9F80(game, self)))
            type = word(game, (word(game, self + 0xC0u) + (static_cast<u32>(i)) * 0x2F8u) + 0x4u);
    }
    return type;
}

// func_088DCD28 / func_088DCD90(this, i) -> slot[i]'s word at +0xC, 0 when i is out of range (two copies).
GT_FUNCTION(0x088DCD28u, func_088DCD28, Word, (Game &game, u32 self, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    u32 value = 0u;
    if (i >= 0) {
        Frame frame(game, 0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (i < count) value = word(game, (word(game, self + 0xC0u) + (static_cast<u32>(i)) * 0x2F8u) + 0xCu);
    }
    return value;
}

GT_FUNCTION(0x088DCD90u, func_088DCD90, Word, (Game &game, u32 self, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    u32 value = 0u;
    if (i >= 0) {
        Frame frame(game, 0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (i < count) value = word(game, (word(game, self + 0xC0u) + (static_cast<u32>(i)) * 0x2F8u) + 0xCu);
    }
    return value;
}

// func_088DCDF8(this, x) -> how many live slots (760 bytes at +0xC0, state 1) hold an object whose virtual
// +0x4C returns x.
GT_FUNCTION(0x088DCDF8u, func_088DCDF8, Word, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x20u);
    u32 count = 0u, offset = 0u;
    for (s32 i = 0; i < static_cast<s32>(func_088D9F80(game, self)); ++i, offset += 760u) {
        const u32 slot = word(game, self + 0xC0u) + offset;
        if (word(game, slot + 0x4u) != 1u) continue;
        const u32 object = word(game, slot + 0xCu);
        if (object == 0u) continue;
        if (call_pointer(game, word(game, word(game, object) + 0x4Cu), {object}).v0 == x) ++count;
    }
    return count;
}

// func_088DCEAC(this, i) -> virtual +0x4C of slot i's object (760-byte slots at +0xC0), 0 without one.
GT_FUNCTION(0x088DCEACu, func_088DCEAC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, word(game, a0 + 192u) + a1 * 760u + 12u);
    low_word_before(game, 0u);
    if (object != 0u) return call_address(game, word(game, word(game, object) + 0x4Cu), {object}).v0;
    return 0u;
}

// func_088DD0E4(this, i) -> whether slot i's word at +0x1FC is below -1 (when there is any slot;
// i isn't range-checked).
GT_FUNCTION(0x088DD0E4u, func_088DD0E4, Word, (Game &game, u32 self, u32 i)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_088D9F80(game, self) != 0u)
        result = static_cast<s32>(word(game, (word(game, self + 0xC0u) + i * 0x2F8u) + 0x1FCu)) < -1 ? 1u : 0u;
    return result;
}

// func_088DD714(self, index, value): nothing when self->+0x5B0 is set, func_088DC90C(self, index, value) is not 1, or the
// byte self->+0x22 is set. Otherwise, when func_088E85E8 accepts the index-th 0x2F8-byte record of self->+0xC0,
// self->+0x148's virtual slot 0x38 runs with index; then a tail jump to func_088DD144(self, index, value, 1, 1).
GT_FUNCTION(0x088DD714u, func_088DD714, Void, (Game &game, u32 self, u32 index, u32 value)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, self + 0x5B0u);
    if (answer != 0u) return;
    Frame frame(game, 0x10u);
    if (func_088DC90C(game, self, index) != 1u) return;
    answer_2 = u8_at(game, self + 0x22u);
    if (answer_2 != 0u) return;
    if (func_088E85E8(game, word(game, self + 0xC0u) + index * 0x2F8u) != 0u) {
        const u32 object = word(game, self + 0x148u);
        call_virtual(game, object, 0x38u, {object, index});
    }
    frame.close();
    func_088DD144(game, self, index, value, 1u, 1u);
}

// Scans the 0x2F8-byte entries of the table *(self + 0xC0), reading each entry's slot +0x2E4, for the one whose byte +2 equals
// the byte at *(self + 0x130), counting down a1 matches before taking one: v0 is that entry's index, or -1 when the handle at
// self + 0x640 is absent or nothing matched.
GT_FUNCTION(0x088DD984u, func_088DD984, Word, (Game &game, u32 self, u32 remaining)) {
    u32 index = 0xFFFFFFFFu;
    {
        Frame frame(game, 0x10u);
        if (word(game, self + 0x640u) != 0u) {
            const u32 count = func_088D9F80(game, self);
            u32 offset = 0u;
            index = 0u;
            bool found = false;
            while (static_cast<s32>(index) < static_cast<s32>(count)) {
                const u32 entry = word(game, word(game, self + 0xC0u) + offset + 0x2E4u);
                offset += 0x2F8u;
                if (entry != 0u && u8_at(game, entry + 2u) == u8_at(game, word(game, self + 0x130u))) {
                    const bool last = remaining == 0u;
                    remaining -= 1u;
                    if (last) {
                        found = true;
                        break;
                    }
                }
                index += 1u;
            }
            if (!found) index = 0xFFFFFFFFu;
        }
        return index;
    }
}

// func_088DE24C(self, wait, value) -> 1 with the lock self + 0xC8 held, or 0. While self->+0x640 is set the caller must
// pass func_088E412C(wait) (0 otherwise), and func_088E4160() runs when it cleared meanwhile. The lock is taken
// (func_08B344E0) when wait, else tried (func_08B3453C; on failure func_088E4160 runs again when needed and the result
// is 0). Taken with +0x640 set again after a clear: released, and retried when wait (0 otherwise). On success the byte
// +0x5B4 records whether +0x640 was set, and +0x640 = value when value is nonzero.
GT_FUNCTION(0x088DE24Cu, func_088DE24C, Word, (Game &game, u32 self, u32 a1, u32 value)) {
    u32 result = 0u;
    const u32 wait = a1 & 0xFFu;
    const u32 lock = self + 0xC8u;
    Frame frame(game, 0x20u);
    for (;;) {
        bool busy = false;
        if (word(game, self + 0x640u) != 0u) {
            if (func_088E412C(game, wait) == 0u) {
                return 0u;
            }
            if (word(game, self + 0x640u) != 0u) busy = true;
            else func_088E4160(game);
        }
        if (wait != 0u) {
            gt_libc_page_heap_heap_lock(game, lock);
        } else if ((result = func_08B3453C(game, lock)) == 0u) {
            if (busy) {
                func_088E4160(game);
                return 0u;
            }
            return result;
        }
        if (!busy && word(game, self + 0x640u) != 0u) {
            gt_libc_page_heap_heap_unlock(game, lock);
            if (wait != 0u) continue;
            return 0u;
        }
        put8(game, self + 0x5B4u, busy ? 1u : 0u);
        if (value != 0u) put(game, self + 0x640u, value);
        return 1u;
    }
}

// 0x088DE348 (a0 = object): 0x088E4AA8(*+0x640) gates a 0x088E59A0; 0x088DA168(object) > 0 returns it. Otherwise the
// vtable slot 0x70 of the object at +0x148 is asked for a value, 0x088E49D0(*+0x640, value), 0x088DE24C(object, 1, 0) and
// 0x088E57CC(*+0x640) run, and the epilogue's sp pop feeds a tail call to 0x088D9BBC(object, 1, 0).
GT_FUNCTION(0x088DE348u, func_088DE348, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        if (func_088E4AA8(game, word(game, self + 0x640u)) != 0u)
            func_088E59A0(game, word(game, self + 0x640u));
        const s32 status = static_cast<s32>(func_088DA168(game, self));
        if (status > 0) {
            return;
        }
        const u32 owner = word(game, self + 0x148u);
        const u32 vtable = word(game, owner);
        const u32 slot = word(game, vtable + 0x70u);
        const u32 object = word(game, self + 0x640u);  // read in the jalr's delay slot, before the virtual call
        const u32 value = call_pointer(game, slot, {owner}).v0;
        func_088E49D0(game, object, value);
        const u32 released = word(game, self + 0x640u);
        func_088DE24C(game, self, 1u, 0u);
        func_088E57CC(game, released);
    }
    func_088D9BBC(game, self, 1u, 0u);
}

GT_FUNCTION(0x088DE6F8u, func_088DE6F8, Word, (Game &game, u32 a0)) {
    return func_088DE5F4(game, a0);
}

// func_088DE700(self, second): func_088DE24C(self, 1, 0), then a tail jump to func_088DCD28(self, second).
GT_FUNCTION(0x088DE700u, func_088DE700, Word, (Game &game, u32 self, u32 second)) {
    Frame frame(game, 0x10u);
    func_088DE24C(game, self, 1u, 0u);
    frame.close();
    return func_088DCD28(game, self, second);
}

// func_088DE9CC(this) -> race_parameter::online_on(this + 4) and the byte at +0x5BC and the word at +0x640.
GT_FUNCTION(0x088DE9CCu, func_088DE9CC, Word, (Game &game, u32 self)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 found;
    {
        Frame frame(game, 0x10u);
        found = RaceParameter_online_on(game, self + 0x4u);
    }
    u32 result = 0u;
    if (found != 0u) {
        answer = u8_at(game, self + 0x5BCu);
        if (answer != 0u) {
            answer_2 = word(game, self + 0x640u);
            if (answer_2 != 0u) result = 1u;
        }
    }
    return result;
}

// 0x088DECFC (a0 = self, a1 = a, a2 = count (signed), a3 = mode, f12 = scale): 0x088DA588(self, a1, a2, a3) makes an
// object; if one comes back its +0x10 takes the count and its handler (self+0x134), when non-zero, runs its virtual
// +0x90 with (handler, a1, a2, count, mode) and the scale * 100 truncated as the third word. With a positive count the
// table at word(self+0xC0) + 760 * a1 gets 0x088E8A0C(entry, 0 below mode 3, 1 below 5, 2 at 5).
GT_FUNCTION(0x088DECFCu, func_088DECFC, Word, (Game &game, u32 self, u32 first, u32 count_bits, u32 mode, float scale)) {
    Frame frame(game, 0x30u);
    const u32 object = func_088DA588(game, self, first);
    if (object != 0u) {
        const u32 scaled = truncated_word(hot::psp_mul(scale, 1000.0f));
        put(game, object + 0x10u, count_bits);
        const u32 handler = word(game, self + 0x134u);
        if (handler != 0u) {
            call_pointer(game, word(game, word(game, handler) + 0x90u), {handler, first, count_bits, scaled, mode});
        }
    }
    if (static_cast<s32>(count_bits) > 0) {
        u32 selection = 0u;
        if (static_cast<s32>(mode) >= 3) selection = static_cast<s32>(mode) < 5 ? 1u : (mode == 5u ? 2u : 0u);
        const u32 entry = word(game, self + 0xC0u) + static_cast<u32>(first) * 760u;
        func_088E8A0C(game, entry, selection);
    }
    return 1u;
}

GT_FUNCTION(0x088DF13Cu, func_088DF13C, Word, (Game &game, u32 a0, u32 a1)) {
    return (word(game, (a0) + 0xC0u) + (a1) * 0x2F8u) + 0x30u;
}

// func_088DF160(owner, i) -> the word at +0x78 of slot i's body.
GT_FUNCTION(0x088DF160u, func_088DF160, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return word(game, func_088DF13C(game, a0, a1) + 0x78u);
}

// 0x088DF180: index = 0; loop: count = 0x088D9F80(this); if !(index < count) return 0x481907FF; if 0x088DB2C8(this) == 0 then
// index++ and repeat; else e = 0x088DF13C(this, index); return word(e + 0x7C).
GT_FUNCTION(0x088DF180u, func_088DF180, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 index = 0u;
    for (;;) {
        const u32 count = func_088D9F80(game, self);
        if (!(static_cast<s32>(index) < static_cast<s32>(count))) {
            return 0x481907FFu;
        }
        if (func_088DB2C8(game, self, index) == 0u) {
            index += 1u;
            continue;
        }
        const u32 entry = func_088DF13C(game, self, index);
        return word(game, entry + 0x7Cu);
    }
}

// func_088DF324(this, a, flag) -> the word at +0x230 of +0x618 when race_parameter::race_type(this + 4) is 1 and flag
// isn't 1, else the word at +0x7C of func_088DF13C(this, a).
GT_FUNCTION(0x088DF324u, func_088DF324, Word, (Game &game, u32 self, u32 a, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    const u32 state = RaceParameter_race_type(game, self + 0x4u);
    if (state == 1u && flag != 1u) return word(game, word(game, self + 0x618u) + 0x230u);
    else return word(game, func_088DF13C(game, self, a) + 0x7Cu);
}

// 0x08B30284 (a0 = object, a1 = a 0x48-byte configuration block): under the object's +0x8FC lock, brings the object's stream
// up to date and loads one 0x44-described resource. The two byte counters at +0x4 / +0xC gate an early return; the type at
// config+0 selects one of three per-type tables (1 -> 0x08B315F4, 2 -> 0x08B30DA0, 0 -> 0x08B30F78), 08C7AEA8 opens it with
// the config's words, the 0x64 field sizes a 1000-byte-per-unit buffer past a 64-bit base from 08B2E05C, and 08C7AE98 writes
// config's +0x28 / +0x30 / +0x38 / +0x3C block. Returns 1 when 08B2F550 accepted config+0x8, else 0. The a0 that the two Sony
// import thunks (+0x08B2E05C, +0x08B2E0B0) see is whatever 08C7AEA8 leaves behind, as in the original.
// 0x08B30284 (a0 = object, a1 = a 0x48-byte configuration block): under the object's +0x8FC lock, brings the object's stream
// up to date and loads one 0x44-described resource. The two byte counters at +0x4 / +0xC gate an early return; the type at
// config+0 selects one of three per-type tables (1 -> 0x08B315F4, 2 -> 0x08B30DA0, 0 -> 0x08B30F78), 08C7AEA8 opens it with
// the config's words, the 0x64 field sizes a 1000-byte-per-unit buffer past a 64-bit base from 08B2E05C, and 08C7AE98 writes
// config's +0x28 / +0x30 / +0x38 / +0x3C block. Returns 1 when 08B2F550 accepted config+0x8, else 0. The a0 that the two Sony
// import thunks (+0x08B2E05C, +0x08B2E0B0) see is whatever 08C7AEA8 leaves behind, as in the original.
// 0x088DF790 (a0 = object): resets the object's state — clears the byte and word flags, calls 088D5DF8(self+4) and stores its
// result at +0x59C, fills the 4-entry table at +0x77C (+0x20 each) and +0x780 (+0 each) with -1, calls 088DC1B8(self, 3), then
// per entry of 088D9F80(self): 088E8184 and 088E8CC0 on *(self+0xC0)+0x2F8*i, clears +0x2D0/+0x2D4 and stamps the index. Finally
// 088F89AC(*(self+0x14C)) when set, 088D9BBC(self, 0, 0), and a memset of *(self+0x644) with 0x340 zeros as a tail call.
GT_FUNCTION(0x088DF790u, func_088DF790, Void, (Game &game, u32 self)) {
    const u32 sub = self + 4u;
    Frame frame(game, 0x30u);

    put8(game, self + 0x5BDu, 0u);
    put(game, self + 0xC4u, 0u);
    put8(game, self + 0x5BEu, 0u);
    put8(game, self + 0x5BFu, 0u);
    put(game, self + 0x5C4u, 0u);  // the call's delay slot: stored before 088D5DF8 runs
    const u32 created = RaceParameter_over_entry_max(game, sub);
    put(game, self + 0x59Cu, created);
    put(game, self + 0xA8u, 0u);
    put(game, self + 0xACu, 0u);
    put(game, self + 0xA4u, 0u);
    put(game, self + 0xA0u, 0x1Eu);
    put8(game, self + 0x27u, 1u);
    put(game, self + 0x5A0u, 0u);
    put8(game, self + 0x5C0u, 0u);
    put(game, self + 0x5A4u, 0u);
    put(game, self + 0x5A8u, 0u);
    put(game, self + 0x5ACu, 0u);
    put8(game, self + 0x1Cu, 0u);
    put8(game, self + 0x1Du, 0u);
    put8(game, self + 0x22u, 0u);
    put8(game, self + 0x23u, 0u);
    put(game, self + 0x98u, 0u);
    put8(game, self + 0x5C1u, 0u);
    put8(game, self + 0x5BAu, 0u);
    put(game, self + 0x144u, 0u);
    put8(game, self + 0x1Fu, 0u);
    put8(game, self + 0x5B9u, 0u);
    put8(game, self + 0x5B6u, 0u);
    put8(game, self + 0x5BBu, 0u);
    put(game, self + 0x5B0u, 0u);
    put8(game, self + 0x24u, 1u);
    put8(game, self + 0x25u, 1u);
    put8(game, self + 0x28u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        put(game, word(game, self + 0x77Cu) + index * 0x38u + 0x20u, 0xFFFFFFFFu);
        put(game, word(game, self + 0x780u) + index * 8u, 0xFFFFFFFFu);
    }
    func_088DC1B8(game, self, 3u);

    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    put8(game, self + 0x44u, 0u);
    put8(game, self + 0x45u, 0u);
    put8(game, self + 0x50u, 0u);
    func_088D1F30(game, word(game, self + 0x618u));

    u32 table = word(game, self + 0x130u);
    put(game, table + 0x2Cu, 0u);
    put(game, table + 0x28u, 0u);
    table = word(game, self + 0x130u);
    put(game, table + 0x3Cu, 0u);
    put(game, table + 0x38u, 0u);
    table = word(game, self + 0x130u);
    put(game, table + 0x44u, 0u);
    put(game, table + 0x40u, 0u);
    put16(game, word(game, self + 0x130u) + 0x8u, 1u);
    put16(game, word(game, self + 0x130u) + 0xAu, 5u);
    table = word(game, self + 0x130u);
    put(game, table + 0x48u, 0u);
    put(game, table + 0x4Cu, 0u);
    put(game, word(game, self + 0x130u) + 0x14u, 0u);
    put8(game, word(game, self + 0x130u) + 0xFu, 0u);
    put8(game, word(game, self + 0x130u) + 0x18u, 0u);
    put8(game, word(game, self + 0x130u) + 0x19u, 0u);

    const u32 holder = word(game, self + 0x130u);  // loaded in the call's delay slot: before 088D5E80 runs
    const u64 made = func_088D5E80(game, sub);
    put(game, holder + 0x20u, static_cast<u32>(made));
    put(game, holder + 0x24u, static_cast<u32>(made >> 32));
    put8(game, self + 0x624u, 0u);
    func_088DE24C(game, self, 1u, 0u);

    u32 index = 0u;
    u32 slot = self + 8u;  // s3: the first count test's bnez delay slot already advanced it by 8
    u32 offset = 0u;
    for (;;) {
        const s32 count = signed_of(func_088D9F80(game, self));
        if (!(signed_of(index) < count)) break;
        const u32 entry = word(game, self + 0xC0u) + offset;
        func_088E8184(game, entry);
        put(game, entry + 0x2D0u, 0u);
        put(game, entry + 0x2D4u, 0u);
        put8(game, entry + 0x2B4u, 1u);
        func_088E8CC0(game, entry);
        put(game, slot + 0x50u, 0u);
        put(game, slot + 0x54u, 0u);
        put8(game, word(game, self + 0x130u) + index + 0x50u, 0xFFFFFFFFu);
        put8(game, word(game, self + 0x130u) + index + 0x54u, index);
        put8(game, word(game, self + 0x130u) + index + 0x58u, 0u);
        put(game, word(game, self + 0x12Cu) + index * 4u, 0xFFFFFFFFu);
        offset += 0x2F8u;
        index += 1u;
        slot += 8u;
    }

    if (word(game, self + 0x14Cu) != 0u) func_088F89AC(game, word(game, self + 0x14Cu));
    func_088D9BBC(game, self, 0u, 0u);
    const u32 buffer = word(game, self + 0x644u);
    put(game, self + 0x638u, 0u);
    frame.close();
    gt_libc_memset(game, buffer, 0u, 0x340u);
}

} // namespace gt::game
