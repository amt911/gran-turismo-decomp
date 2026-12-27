// Functions from 08884000 on, in address order.
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_088841D0(this, a, b, c): v0 = 0 when this[2] is null; else tail call func_08883E74(this[3], this[2], a, b & 255, c & 255, this), v0 = a.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[2] null (v0 = 0, no tail call; the argument masks in the delay slots are dead then).
GT_FUNCTION(0x088841D0u, func_088841D0, Word, (Game &game, u32 self, u32 a, u32 a2, u32 a3)) {
    const u32 target = word(game, self + 8u);
    const u32 b = a2 & 255u;
    if (target == 0u) {
        return 0u;
    }
    return func_08883E74(game, word(game, self + 12u), target, a, b);
}

// 0x08884208 (a0 = this): clears +0x4C / +0x50, 0x088A0BD8(this + 0x54, this + 0x130, 0, f12 = 0), 0x0889FBA0 on
// +0x130 and +0xC08, 1.0f at +0x16E8, +0x16EC's low two bits cleared with bit 2 set, -1 at +0x16F0, zeros at +0x16E0 /
// +0x16E4 / +0x16F4 / +0x16F8. Sixteen 0x26-byte rows from +0x171C (a zero byte, eighteen 0xFFFF halfwords), zeros at
// +0x40..+0x48 and four records of 0xB8 bytes from +0xDC4 (byte 1) with +0x16FC / +0x170C cleared each time. v0 ends as
// the walked pointer this + 0x2E0.
GT_FUNCTION(0x08884208u, func_08884208, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 list = self + 0x130u;
    put(game, self + 0x4Cu, 0u);
    put(game, self + 0x50u, 0u);
    func_088A0BD8(game, self + 0x54u, list, 0u, 0.0f);
    func_0889FBA0(game, list);
    func_0889FBA0(game, self + 0xC08u);
    put_float(game, self + 0x16E8u, 1.0f);
    put(game, self + 0x16ECu, (word(game, self + 0x16ECu) & ~3u) | 4u);
    put(game, self + 0x16F0u, 0xFFFFFFFFu);
    put(game, self + 0x16E0u, 0u);
    put(game, self + 0x16E4u, 0u);
    put(game, self + 0x16F4u, 0u);
    put(game, self + 0x16F8u, 0u);
    for (u32 row = 0u; row < 0x10u; ++row) {
        const u32 base = self + 0x171Cu + row * 0x26u;
        put8(game, base, 0u);
        for (u32 index = 0u; index < 0x12u; ++index) put16(game, base + 2u + index * 2u, 0xFFFFu);
    }
    for (u32 index = 0u; index < 3u; ++index) put(game, self + 0x40u + index * 4u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        put8(game, self + 0xDC4u + index * 0xB8u, 1u);
        put(game, self + 0x16FCu + index * 4u, 0u);
        put(game, self + 0x170Cu + index * 4u, 0u);
    }
    return self + 0x2E0u;
}

GT_FUNCTION(0x08884720u, func_08884720, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0x10u);
    put(game, a0 + 0xCu, 0x89u);
    answer_2 = (answer & ~6u) | 9u; result = answer_2;
    put(game, a0 + 0x10u, answer_2);
    put16(game, a0 + 0x12u, 0u);
    return result;
}

GT_FUNCTION(0x08884740u, func_08884740, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF428u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08884750u, func_08884750, Void, (Game &)) {
}

// 0x08884A94: 0x0887E1E0(a0), the vtable 0x08CC16C0 at +0, then a tail call of 0x08884720(a0).
GT_FUNCTION(0x08884A94u, func_08884A94, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_0887E1E0(game, self);
    put(game, self, 0x08CC16C0u);
    frame.close();
    return func_08884720(game, self + 0u);
}

// func_XXXXXXXX (call_vtable_tail): see call_vtable_tail (callee, vtable, target).
GT_FUNCTION(0x08884AC8u, func_08884AC8, Void, (Game &game, u32 self)) {
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x0887E1E0u, {self});
        put(game, self, 0x08CC16C0u);
    }
    func_08884720(game, self);
}

GT_FUNCTION(0x08884AFCu, func_08884AFC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF428u);
    return 0x08CBF428u;
}

// store_vtable rows
GT_FUNCTION(0x08884B0Cu, func_08884B0C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF428u);
    return 0x08CBF428u;
}

// Copies the word at +0x16C of the source to the destination.
GT_FUNCTION(0x08884B80u, func_08884B80, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 value = word(game, a1 + 0x16Cu);
    put(game, a0, value);
    return value;
}

// Copies the float at +0x168 of the source to the destination.
GT_FUNCTION(0x08884B8Cu, func_08884B8C, Float, (Game &game, u32 a0, u32 a1)) {
    const float value = float_at(game, a1 + 0x168u);
    put_float(game, a0, value);
    return value;
}

GT_FUNCTION(0x08884B98u, func_08884B98, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, self + 0x48u);
    if (object != 0u) {
        call_pointer(game, word(game, word(game, object) + 8u), {object});
        put(game, self + 0x48u, 0u);
    }
}

// Bit test in a table at a0 + 0x198: for a1 (signed) in [0, 0x400), returns bit (a1 & 31) of the word at
// a0 + 0x198 + 4*(a1 >> 5); otherwise 0. v1 = (a1 < 0x400) signed on every path.
GT_FUNCTION(0x08884D6Cu, func_08884D6C, Word, (Game &game, u32 a0, s32 index)) {
    const bool small = index < 0x400;
    if (index < 0 || !small) return 0u;
    const u32 slot = (static_cast<u32>(static_cast<s32>((static_cast<u32>(index))) >> 5u) << 2) + a0 + 0x198u;
    return static_cast<u32>(static_cast<s32>(word(game, slot)) >> (static_cast<u32>(index) & 31u)) & 1u;
}

GT_FUNCTION(0x08884DA0u, func_08884DA0, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 base = a0 + 0x198u;
    if ((a1 & 0xFFu) != 0u) {
        for (u32 index = 0u; index < 0x1Fu; ++index) put(game, base + index * 4u, 0xFFFFFFFFu);
        put(game, base + 0x7Cu, 0xFFFFFFFFu);
    } else {
        for (u32 index = 0u; index < 0x20u; ++index) put(game, base + index * 4u, 0u);
    }
}

GT_FUNCTION(0x08884EE8u, func_08884EE8, Word, (Game &game, u32 a0)) {
    return func_08B2B5E0(game, a0);
}

GT_FUNCTION(0x08884EF0u, func_08884EF0, Void, (Game &game, u32 a0)) {
    gt_libc_free(game, a0);
}

GT_FUNCTION(0x08884FF4u, func_08884FF4, Void, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 key = func_0886A9C0(game, a1, 5u);
    if (key != 0u) {
        const u32 object = func_0886F8D4(game);
        if (object != 0u)
            while (call_pointer(game, word(game, word(game, object) + 0x8Cu), {object}).v0 == 0u) {
            }
    }
}

GT_FUNCTION(0x08885258u, func_08885258, Void, (Game &)) {
}

GT_FUNCTION(0x08885260u, func_08885260, Void, (Game &game, u32 self)) {
    func_08884D38(game, word(game, self + 0x0000000Cu));
}

GT_FUNCTION(0x08885268u, func_08885268, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 12u);
    return word(game, kept_v1 + 72u);
}

// Field 0x4Cu of the object at +0xC.
GT_FUNCTION(0x08885274u, func_08885274, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return word(game, object + 0x4Cu);
}

GT_FUNCTION(0x08885280u, func_08885280, Void, (Game &)) {
}

GT_FUNCTION(0x08885288u, func_08885288, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0xCu);
    const u32 next_a1 = a1 & (0xFFu);
    answer = ((word(game, kept_v1 + 0x78u) & ~(1u << 14u)) | (((next_a1) & 1u) << 14u));
    put(game, kept_v1 + 0x78u, answer);
}

GT_FUNCTION(0x088852A0u, func_088852A0, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    func_08884FA0(game, word(game, self + 0x0000000Cu), a1, a2);
}

GT_FUNCTION(0x088852A8u, func_088852A8, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 12u);
    put(game, inner + 116u, value);
    return word(game, self + 12u);
}

GT_FUNCTION(0x088852B4u, func_088852B4, Void, (Game &game, u32 self, u32 a1)) {
    func_08884EB4(game, word(game, self + 0x0000000Cu), a1);
}

GT_FUNCTION(0x088852BCu, func_088852BC, Void, (Game &game, u32 self, u32 a1)) {
    func_08884E54(game, word(game, self + 0x0000000Cu), a1);
}

GT_FUNCTION(0x088852C4u, func_088852C4, Void, (Game &game, u32 first, u32 second)) {
    (void)first;
    (void)second;
    func_08884DA0(game, word(game, first + 0xCu), second & 0xFFu);
}

GT_FUNCTION(0x088852D0u, func_088852D0, Void, (Game &game, u32 first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    func_08884DF4(game, word(game, first + 0xCu), second, third & 0xFFu);
}

// The block at word(a0 + 0xC) + 0x50. a1 < 0 clears its +0x10 and bit 0 of its flags at +0x14; otherwise a1 is
// stored at +0x10 and bit 0 is set. v1 = the block; v0 = the new flags word.
GT_FUNCTION(0x088852DCu, func_088852DC, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 block = word(game, a0 + 0xCu) + 0x50u;
    u32 flags = word(game, block + 0x14u);
    if (static_cast<s32>(a1) < 0) {
        put(game, block + 0x10u, 0u);
        flags &= ~1u;
    } else {
        put(game, block + 0x10u, a1);
        flags |= 1u;
    }
    put(game, block + 0x14u, flags);
}

GT_FUNCTION(0x08885310u, func_08885310, Void, (Game &game, u32 a0)) {
    func_08884FF4(game, word(game, a0 + 0xCu), word(game, a0 + 4u));
}

// Field 0x40u of the object at +0xC.
GT_FUNCTION(0x0888549Cu, func_0888549C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return word(game, object + 0x40u);
}

GT_FUNCTION(0x08885558u, func_08885558, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 found = 0u;
    {
        Frame frame(game, 0x10u);
        found = (result = func_0886A9A0(game, word(game, self + 4u), 5u));
    }
    if (found != 0u) return func_0886F8EC(game);
    return result;
}

// 0x088855A0 (self = a0): when self +0x40 is set, clears the half at +0x9A and bit 0 of the word at +0x28 of the object at
// +0x44; with the count at +0x7A positive it accumulates an AABB from 0x088854DC's output (upper bounds at +0..+8, lower ones
// at +0xC..+0x14) and fills the eight 3-float blocks from self +0x9C, counting them at +0x9A. v0 = 8 (or the +0x44 word when
// the count is not positive). The count is read again after each call to 0x088854DC.
GT_FUNCTION(0x088855A0u, func_088855A0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    const u32 guard = word(game, self + 0x40u);
    put16(game, self + 0x9Au, 0u);
    if (guard == 0u) {
        return;
    }
    const u32 config = word(game, self + 0x44u);
    put(game, config + 0x28u, word(game, config + 0x28u) & ~1u);
    const s32 count = s16_at(game, self + 0x7Au);
    if (count <= 0) {
        return;
    }
    const float minus_max = std::bit_cast<float>(0xFF7FFFFFu);
    const float plus_max = std::bit_cast<float>(0x7F7FFFFFu);
    put(game, config + 0x28u, word(game, config + 0x28u) | 1u);
    put_float(game, frame.at(8u), minus_max);
    put_float(game, frame.at(0x14u), plus_max);
    put_float(game, frame.at(0u), minus_max);
    put_float(game, frame.at(4u), minus_max);
    put_float(game, frame.at(0xCu), plus_max);
    put_float(game, frame.at(0x10u), plus_max);
    for (u32 index = 0u; static_cast<s32>(index) < s16_at(game, self + 0x7Au); ++index) {
        const u32 accepted = func_088854DC(game, self, frame.at(0x18u), index);
        if (accepted == 0u) continue;
        for (u32 i = 0u; i < 3u; ++i) {
            const float source = float_at(game, frame.at(0x18u) + i * 4u);
            const float above = source + 1.2f;
            const float below = source - 1.2f;
            const float upper = float_at(game, frame.at(0u) + i * 4u);
            const float lower = float_at(game, frame.at(0xCu) + i * 4u);
            put_float(game, frame.at(0u) + i * 4u, above <= upper ? upper : above);
            put_float(game, frame.at(0xCu) + i * 4u, lower <= below ? lower : below);
        }
    }
    const float upper_x = float_at(game, frame.at(0u));
    const float upper_y = float_at(game, frame.at(4u));
    const float upper_z = float_at(game, frame.at(8u));
    const float lower_x = float_at(game, frame.at(0xCu));
    const float lower_y = float_at(game, frame.at(0x10u));
    const float lower_z = float_at(game, frame.at(0x14u));
    for (u32 outer = 0u; outer < 2u; ++outer) {
        for (u32 inner = 0u; inner < 2u; ++inner) {
            for (u32 pick = 0u; pick < 2u; ++pick) {
                const u32 block = self + 0x9Cu + outer * 0x30u + inner * 0x18u + pick * 0xCu;
                put_float(game, block, outer != 0u ? lower_x : upper_x);
                put_float(game, block + 4u, inner != 0u ? lower_y : upper_y);
                put_float(game, block + 8u, pick != 0u ? lower_z : upper_z);
                put16(game, self + 0x9Au, u16_at(game, self + 0x9Au) + 1u);
            }
        }
    }
}

GT_FUNCTION(0x0888598Cu, func_0888598C, Void, (Game &game, u32 self)) {
    func_088858B0(game, word(game, self + 0x0000000Cu));
}

// With a listener: when `first_value` is set, reports `self` (through a stack slot) to it; when `report` is set, then reports to it every
// item of `self` whose flag 4 at +0x2E is clear. The count and the item order come from the object at self+0x48, or else from self+0x40.
GT_FUNCTION(0x08885F78u, func_08885F78, Void, (Game &game, u32 self, u32 listener, u32 first_value, u32 report)) {
    Frame frame(game, 0x40u);
    if (listener == 0u) return;
    const bool has_object = word(game, self + 0x48u) != 0u;
    const u32 temp_slot = has_object ? frame.at(4u) : frame.at(0xCu);
    const u32 item_slot = has_object ? frame.at(0u) : frame.at(8u);
    const u32 counter_slot = frame.at(0x10u);
    u32 second_argument = listener;  // still in a1 when the count method is called
    if (first_value != 0u) {
        put(game, temp_slot, self);
        const u32 value = func_08BA6614(game, temp_slot);
        second_argument = call_address(game, 0x08AF1DC8u, {listener, value, first_value}).a1;
    }
    if (report == 0u) return;
    u32 count = 0u;
    const u32 object = word(game, self + 0x48u);
    if (object != 0u) {
        count = call_virtual(game, object, 0x48u, {object, second_argument}).v0;
    } else {
        const u32 container = word(game, self + 0x40u);
        if (container != 0u) count = u16_at(game, container + 0x10u);
    }
    if (static_cast<s32>(count) <= 0) return;
    put(game, counter_slot, 0u);
    u32 counter = 0u;
    for (;;) {
        u32 index = counter;
        const u32 mapper = word(game, self + 0x48u);
        if (mapper != 0u) index = call_virtual(game, mapper, 0x4Cu, {mapper, index, index}).v0;
        const u32 entry = word(game, word(game, self + 0x40u) + 0x30u) + index * 0x30u;
        if (entry != 0u && (u16_at(game, entry + 0x2Eu) & 4u) == 0u) {
            put(game, item_slot, self);
            const u32 answer = func_08BA6BA4(game, item_slot, counter_slot);
            func_08AF1DC8(game, listener, answer, report);
        }
        counter = word(game, counter_slot) + 1u;
        put(game, counter_slot, counter);
        if (static_cast<s32>(counter) >= static_cast<s32>(count)) return;
    }
}

// 0x0888619C (a0 = object, a1 = handler table, a2 = key, a3 = entity): refresh the object from the entity's records when both
// object words +0x40 / +0x44 are set. Pending bit 12 of +0x78 is cleared after the 0x0886B120 / 0x0886BAEC checks; the record
// with tag 3 must have bit 3 of its +4 word; the tag 4 record updates 0x08B4E9E0; the tag 5 record picks the slot (object +0x2B0 +
// 6 * index) whose two halfwords are filled from the controller's string table (0x08CDD048..0x08CDD050) the first time, and
// whose positions (object +0x174 .. +0x180) are read back; then the object's flags are cleared, its transform rebuilt and the
// three handlers of the tag 3 record (+0, +4 bits) called.
GT_FUNCTION(0x0888619Cu, func_0888619C, Void, (Game &game, u32 self, u32 handlers, u32 key, u32 entity)) {
    Frame frame(game, 0x50u);
    if (word(game, self + 0x40u) == 0u) return;
    if (word(game, self + 0x44u) == 0u) return;
    if (((word(game, self + 0x78u) >> 12) & 1u) != 0u) {
        if (func_0886B120(game, key) != 0u) return;
        if (func_0886BAEC(game, key) != 0u) return;
        put(game, self + 0x78u, word(game, self + 0x78u) & ~(1u << 12));
    }
    const u32 record3 = func_0886A9A0(game, entity, 3u);
    if (record3 == 0u) return;
    const u32 state = record3 + 0xCu;
    if (((word(game, state + 4u) >> 3) & 1u) == 0u) return;
    const u32 record4 = func_0886A9A0(game, entity, 4u);
    func_08B4E648(game, self);
    if (record4 != 0u) {
        const u32 value = func_088703AC(game, record4);
        func_08B4E9E0(game, self, value);
    }
    const u32 record5 = func_0886A9A0(game, entity, 5u);
    if (record5 != 0u) {
        if (word(game, self + 0x48u) != 0u) func_08884FF4(game, self, entity);
        else func_0886F8CC(game);  // a1 = entity: the beqz's delay slot sets it on both paths
        const u32 resolver = func_0886F8D4(game);
        if (resolver != 0u) {
            const u32 index = func_0886F8DC(game);
            const u32 slot = self + 0x2B0u + index * 6u;
            const u32 chooser = func_0886F8D4(game);
            const u32 halves = slot + 8u;
            if (u8_at(game, slot + 8u) == 0u && chooser != 0u) {
                put8(game, slot + 8u, 1u);
                const u32 count = call_virtual(game, chooser, 0x40u, {chooser}).v0;
                const u32 method = static_cast<s32>(count) > 0 ? 0x54u : 0x60u;
                bool run = static_cast<s32>(count) > 0;
                if (!run) run = static_cast<s32>(call_virtual(game, chooser, 0x44u, {chooser}).v0) > 0;
                if (run) {
                    u32 cursor = 0x08CDD048u;
                    u32 target = halves;
                    for (;;) {
                        const u32 text = word(game, cursor);
                        cursor += 4u;
                        if (text == 0u) break;
                        if (s8_at(game, text) == 0) break;
                        const u32 result = call_virtual(game, chooser, method, {chooser, text}).v0;
                        put16(game, target + 2u, static_cast<u16>(result));
                        target += 2u;
                        if (cursor == 0x08CDD050u) break;
                    }
                }
            }
            const s32 first = s16_at(game, halves + 2u);
            if (first >= 0) {
                const u32 point = call_virtual(game, resolver, 0xC4u, {resolver, 0u, static_cast<u32>(first)}).v0;
                put(game, self + 0x174u, word(game, point));
                put(game, self + 0x178u, word(game, point + 4u));
            }
            const s32 second = s16_at(game, halves + 4u);
            if (second >= 0) {
                const u32 point = call_virtual(game, resolver, 0xC4u, {resolver, 0u, static_cast<u32>(second)}).v0;
                put(game, self + 0x17Cu, word(game, point));
                put(game, self + 0x180u, word(game, point + 4u));
            }
        }
    }
    func_088855A0(game, self);
    func_08885790(game, self, frame.at(0u));
    put(game, self + 0x78u, word(game, self + 0x78u) & ~(1u << 15));
    const u32 block = self + 0x50u;
    put(game, block + 0x14u, word(game, block + 0x14u) & ~2u);
    if (s16_at(game, self + 0x7Au) > 0) {
        func_088854DC(game, self, frame.at(0xCu), 0u);
        const float x = float_at(game, frame.at(0xCu));
        const float y = float_at(game, frame.at(0x10u));
        const float z = float_at(game, frame.at(0x14u));
        put(game, block + 0x14u, word(game, block + 0x14u) | 2u);
        put_float(game, block + 0xCu, z);
        put_float(game, block + 4u, x);
        put_float(game, block + 8u, y);
    }
    func_08884FE4(game, self);
    const u32 flags = word(game, state);
    const u32 mask = word(game, state + 4u);
    const u32 high = flags & 0xFFFFEFFAu;
    const u32 low = flags & 0x1005u;
    if ((mask & 1u) != 0u) func_08885F78(game, self, word(game, handlers + 4u), high, low);
    if (((word(game, state + 4u) >> 1) & 1u) != 0u) {
        func_08885F78(game, self, word(game, handlers + 8u), word(game, state), 0u);
    }
    if (((word(game, state + 4u) >> 2) & 1u) != 0u) func_08885F78(game, self, word(game, handlers + 0x10u), high, low);
}

GT_FUNCTION(0x08886A60u, func_08886A60, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_0887E1E0(game, self);
    put(game, self, 0x08CC16E8u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x320u));
    func_08886814(game, block);
    put(game, self + 0xCu, block);
}

// func_08886AB0 (a0 = object): func_0887E1E0(object) sets the base vtable, 0x08CC16E8 replaces it, func_08B62344(0x320)
// allocates an 0x320-byte sub-object initialised by func_08886814, and it is kept at +0xC; v0 is that call's.
GT_FUNCTION(0x08886AB0u, func_08886AB0, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_0887E1E0(game, self);
    put(game, self, 0x08CC16E8u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x320u));
    result = func_08886814(game, block);
    put(game, self + 0xCu, block);
    return result;
}

// 0x08886B00 (a0 = object, a1 = source, a2 = text): with bit 0 of *(*(object+0x68)+0x26) clear, assigns the text to the
// string at object+0x184 and splits it at the first ':' and the first '%' into three byte buffers in the frame (before
// the ':', between '%' and the ':', and the rest). A text equal to 0x08CA06C0 formats the last buffer through
// 08B37640 into the frame string at +0x100 and, when 0886AF64(source) is set, a variant into +0x180; a text equal to
// 0x08CA0700 copies the buffer through 08B7BB6C; anything else keeps the source text itself. The record
// *(object+0x68) gets bit 0x10000 set, 0886B0A4 / 0886B0C8 fill its +8 / +4, the chosen name (and the variant) fill
// +0xC (+0x10) with the mode byte at +0x24, then 08BA7404, object+0x188 = the middle buffer, 0886BC14 and 08885994.
// v0 = 1, or 0 when the flag was set.
GT_FUNCTION(0x08886B00u, func_08886B00, Word, (Game &game, u32 self, u32 source, u32 text)) {
    Frame frame(game, 0x230u);
    const u32 holder = self + 0x68u;

    if ((u16_at(game, word(game, self + 0x68u) + 0x26u) & 1u) != 0u) {
        return 0u;
    }
    const u32 length = gt_libc_strlen(game, text);
    func_08B945C4(game, self + 0x184u, text, length);
    put8(game, frame.at(0x40u), 0u);
    put8(game, frame.at(0x20u), 0u);
    put8(game, frame.at(0u), 0u);

    u32 start = 0u;               // fp
    u32 rest = 0u;                // s1: zero on the empty-text path
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, text)))) != 0u) {
        u32 colon = 0xFFFFFFFFu;    // s1
        u32 percent = 0xFFFFFFFFu;  // s3
        u32 index = 0u;             // s0
        u32 tail = 0u;              // s6: zeroed by every turn of the loop, the last included
        u32 c = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, text))));
        for (;;) {
            if (c == 0x3Au) {
                colon = index;
            } else if (c == 0x25u) {
                percent = index;
            }
            index += 1u;
            c = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, text + index))));
            if (c == 0u) break;
        }
        if (colon != 0xFFFFFFFFu) {
            gt_libc_memcpy(game, frame.at(0u), text, colon);
            start = colon + 1u;
            put8(game, frame.at(0u) + colon, 0u);
            tail = start;
        }
        rest = index - tail;
        if (percent != 0xFFFFFFFFu) {
            const u32 middle = index - percent - 1u;
            gt_libc_memcpy(game, frame.at(0x20u), text + percent + 1u, middle);
            put8(game, frame.at(0x20u) + middle, 0u);
            rest = percent - tail;
        }
    }
    gt_libc_memcpy(game, frame.at(0x40u), text + start, rest);
    put8(game, frame.at(0x40u) + rest, 0u);

    u32 chosen = text;  // s2
    u32 variant = 0u;   // s3
    if (gt_libc_strcmp(game, frame.at(0u), 0x08CA06C0u) == 0u) {
        // "/character/%s" — the callee's saved a3 / t0-t3 are the original's leftovers from the strcmp above and the
        // format takes a single argument, so nothing reads them.
        gt_libc_sprintf(game, frame.at(0x100u), 0x08CA06C8u, frame.at(0x40u));
        const u32 picked = func_0886AF64(game, source);
        chosen = frame.at(0x100u);
        if (picked != 0u) {
            gt_libc_sprintf(game, frame.at(0x180u), 0x08CA06D8u, frame.at(0x40u));
            variant = frame.at(0x180u);
        }
    } else if (gt_libc_strcmp(game, frame.at(0u), 0x08CA0700u) == 0u) {
        func_08B7BB6C(game, frame.at(0x100u), frame.at(0x40u));
        chosen = frame.at(0x100u);
    }

    const u32 record = word(game, holder);
    put(game, record + 0x24u, word(game, record + 0x24u) | 0x00010000u);
    // The record is read before each call (the delay slot of its jal).
    const u32 first_record = word(game, holder);
    const u32 first = func_0886B0A4(game, source);
    put(game, first_record + 8u, first);
    const u32 second_record = word(game, holder);
    const u32 second = func_0886B0C8(game, source);
    put(game, second_record + 4u, second);
    const u32 target = word(game, holder);
    if (variant != 0u) {
        put8(game, target + 0x24u, 2u);
        const u32 variant_length = gt_libc_strlen(game, variant);
        func_08B945C4(game, target + 0xCu, variant, variant_length);
        const u32 chosen_length = gt_libc_strlen(game, chosen);
        func_08B945C4(game, target + 0x10u, chosen, chosen_length);
    } else {
        put8(game, target + 0x24u, 1u);
        const u32 chosen_length = gt_libc_strlen(game, chosen);
        func_08B945C4(game, target + 0xCu, chosen, chosen_length);
    }
    func_08BA7404(game, holder);
    const u32 middle_length = gt_libc_strlen(game, frame.at(0x20u));
    func_08B945C4(game, self + 0x188u, frame.at(0x20u), middle_length);
    func_0886BC14(game, source);
    func_08885994(game, self, source);
    return 1u;
}

// func_08873E94 with other constants:
GT_FUNCTION(0x08886E7Cu, func_08886E7C, Word, (Game &game, u32 a0)) {
    return func_08886E04(game, word(game, a0 + 0xCu), word(game, a0 + 8u));
}

// func_08ACF14C with other constants:
GT_FUNCTION(0x08886E98u, func_08886E98, Float, (Game &)) {
    return std::bit_cast<float>(0x3FE38E39u);
}

GT_FUNCTION(0x08886EACu, func_08886EAC, Void, (Game &)) {
}

GT_FUNCTION(0x08886EB4u, func_08886EB4, Float, (Game &)) {
    return std::bit_cast<float>(0x3DCCCCCDu);
}

GT_FUNCTION(0x08886EC8u, func_08886EC8, Float, (Game &)) {
    return std::bit_cast<float>(0x459C4000u);
}

GT_FUNCTION(0x08886F54u, func_08886F54, Word, (Game &)) {
    return 0u;
}

// Copies the three floats that virtual +0x14 of the member at +4 answers to a1.
GT_FUNCTION(0x08886F74u, func_08886F74, Void, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 member = word(game, self + 0x4u);
    const u32 method = word(game, word(game, member) + 0x14u);
    call_pointer(game, method, {frame.at(0x0u), member, member});
    const u32 y = word(game, frame.at(0x4u));
    const u32 z = word(game, frame.at(0x8u));
    const u32 x = word(game, frame.at(0x0u));
    put(game, out + 0x4u, y);
    put(game, out + 0x0u, x);
    put(game, out + 0x8u, z);
}

GT_FUNCTION(0x08886FC4u, func_08886FC4, Word, (Game &game, u32 self)) {
    return word(game, self + 8u);
}

GT_FUNCTION(0x08886FE0u, func_08886FE0, Word, (Game &)) {
    return 0u;
}

// func_0890AF20 with other constants:
GT_FUNCTION(0x08886FE8u, func_08886FE8, Void, (Game &game, u32, u32 a1)) {
    constexpr u32 kOne = 0x3F800000u;
    put(game, a1 + 0x8u, kOne);
    put(game, a1, kOne);
    put(game, a1 + 0x4u, kOne);
}

// Writes the vector (1, 1, 1) and returns 0.
GT_FUNCTION(0x08887000u, func_08887000, Word, (Game &game, u32, u32 out)) {
    put_float(game, out + 0x8u, 1.0f);
    put_float(game, out, 1.0f);
    put_float(game, out + 0x4u, 1.0f);
    return 0u;
}

// func_08959344 with other constants:
GT_FUNCTION(0x0888701Cu, func_0888701C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08887024u, func_08887024, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0888702Cu, func_0888702C, Void, (Game &)) {
}

GT_FUNCTION(0x08887034u, func_08887034, Void, (Game &)) {
}

GT_FUNCTION(0x0888703Cu, func_0888703C, Void, (Game &)) {
}

GT_FUNCTION(0x08887044u, func_08887044, Void, (Game &)) {
}

GT_FUNCTION(0x0888704Cu, func_0888704C, Word, (Game &)) {
    return 0u;
}

// func_08887074 with other constants:
GT_FUNCTION(0x08887054u, func_08887054, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0, 0x08CC1860u);
    put(game, a0 + 4u, a1);
    put(game, a0 + 8u, 1u);
    put8(game, a0 + 0xCu, 0u);
    return 1u;
}

GT_FUNCTION(0x08887074u, func_08887074, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0, 0x08CC1860u);
    put(game, a0 + 4u, a1);
    put(game, a0 + 8u, 1u);
    put8(game, a0 + 0xCu, 0u);
}

GT_FUNCTION(0x08887094u, func_08887094, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 8u) + a1 * 8u;
}

GT_FUNCTION(0x088870A4u, func_088870A4, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 8u);
    return static_cast<u32>(static_cast<s32>(word(game, a0 + 8u + 4u) - kept_v1) >> 3);
}

GT_FUNCTION(0x088870B8u, func_088870B8, Word, (Game &game, u32 a0)) {
    return func_088870A4(game, a0);
}

// Tail-calls virtual +0x28 of item `index` of the current group's list, when there is one.
GT_FUNCTION(0x088870C0u, func_088870C0, Word, (Game &game, u32 self, u32 index)) {
    const u32 group = word(game, self + 0x54u);
    if (static_cast<s32>(group) < 0) return 0u;
    const u32 record = self + (group << 4) - (group << 2) + 0x20u;
    const u32 begin = word(game, record + 0x8u);
    const u32 end = word(game, record + 0xCu);
    if (!(static_cast<s32>(index) < (static_cast<s32>(end - begin) >> 3))) return 0u;
    const u32 object = word(game, (index << 3) + begin);
    if (object == 0u) return 0u;
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x28u);
    low_word_before(game, method);
    return call_pointer(game, method, {object, begin, group, index}).v0;
}

// Copies a reference-counted pair to *a0 and takes a reference.
GT_FUNCTION(0x0888712Cu, func_0888712C, Word, (Game &game, u32 out, u32 self, u32 index)) {
    const u32 bank = word(game, self + 0x54u);
    const u32 pair_value = word(game, self + bank * 12u + 0x28u) + index * 8u;
    put(game, out, word(game, pair_value));
    const u32 counter = word(game, pair_value + 4u);
    put(game, out + 4u, counter);
    if (counter != 0u) put(game, counter + 4u, word(game, counter + 4u) + 1u);
    return out;
}

// Walks the items 0 .. count-1 of `collection` (count from virtual 0x24, items as {object, counted block} from virtual 0x28). An item whose
// `source` entry accepts it has its object's virtual 0x10 run, is handed to the global manager (0x08CFFAAC, virtual 0x1C) and released.
// `argument` is passed on to the collection and the object; `source` or `key` null does nothing.
GT_FUNCTION(0x088871DCu, func_088871DC, Void, (Game &game, u32 collection, u32 argument, u32 source, u32 key)) {
    if (source == 0u || key == 0u) return;
    Frame frame(game, 0x60u);
    const u32 count = call_virtual(game, collection, 0x24u, {collection, argument, source, key}).v0;
    if (signed_of(count) <= 0) return;
    for (u32 index = 0u; index != count; ++index) {
        call_virtual(game, collection, 0x28u, {frame.at(0x10u), collection, index, key});
        bool accepted = false;
        if (word(game, frame.at(0x10u)) != 0u) {
            const u32 entry = call_virtual(game, source, 0x18u, {source, index, index, key}).v0;
            accepted = call_virtual(game, entry, 0xCu, {entry, index, index, key}).v0 != 0u &&
                       call_virtual(game, entry, 0x10u, {entry, index, index, key}).v0 != 0u;
        }
        if (accepted) {
            const u32 selected = call_virtual(game, source, 0x20u, {source, index, index, key}).v0;
            const u32 selected_other = call_virtual(game, source, 0x24u, {source, index, index, key}).v0;
            put(game, frame.at(0x28u), selected_other);
            if (selected != 0u) {
                put(game, frame.at(0x20u), 0u);
                const u32 kind = call_virtual(game, key, 0x64u, {key}).v0;
                put(game, frame.at(0x24u), index == kind ? 1u : 0u);
                const u32 holder = word(game, collection + 0x24u);
                if (holder != 0u) {
                    call_virtual(game, holder, 0xCu, {frame.at(8u), holder, index});
                    put(game, frame.at(0x20u), word(game, frame.at(8u)));
                    release_block(game, word(game, frame.at(0xCu)));
                }
                const u32 object = word(game, frame.at(0x10u));
                const u32 other = word(game, frame.at(0x28u));
                call_virtual(game, object, 0x10u,
                             {object, argument, selected, other, key, word(game, frame.at(0x20u)), word(game, frame.at(0x24u))});
                const u32 manager = word(game, 0x08CFFAACu);
                put(game, frame.at(0u), word(game, frame.at(0x10u)));
                put(game, frame.at(4u), word(game, frame.at(0x14u)));
                retain_block(game, word(game, frame.at(4u)));
                call_virtual(game, manager, 0x1Cu, {manager, frame.at(0u)});
                release_block(game, word(game, frame.at(4u)));
            }
        }
        release_block(game, word(game, frame.at(0x14u)));
    }
}

GT_FUNCTION(0x088877D4u, func_088877D4, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08887678(game, a0, a1, a2);
}

GT_FUNCTION(0x08887F0Cu, func_08887F0C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_088877DC(game, a0, a1, a2);
}

// Refills the vector of {word, shared holder} elements at +8 of the slot the container picks: it is resized to the
// source's count, then every element is assigned from the source's element. The third argument only goes on to func_08887F0C.
GT_FUNCTION(0x08887F14u, func_08887F14, Void, (Game &game, u32 self, u32 request, u32 extra)) {
    Frame frame(game, 0x40u);
    func_08887F0C(game, self, request, extra);
    const u32 key = word(game, request + 0x10u);
    if (key == 0u) return;

    const u32 container = self + 0x4Cu;
    func_08B1BEEC(game, container, key);
    const u32 slot_index = word(game, container + 4u);
    const u32 slot = self + slot_index * 12u + 0x20u;
    func_08B1C324(game, container, slot_index);
    const u32 count = func_088870A4(game, self);
    const u32 elements = slot + 8u;
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    const u32 end = word(game, elements + 4u);
    const u32 begin = word(game, slot + 8u);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    if (count < size) {
        func_08BA7D2C(game, elements, begin + count * 8u, word(game, slot + 0xCu));
    } else {
        func_08BA86F4(game, elements, word(game, slot + 0xCu), count - size, frame.at(0u));
    }
    release_block(game, word(game, frame.at(4u)));

    if (static_cast<s32>(count) <= 0) return;
    u32 index = 0u;
    do {
        const u32 source = func_08887094(game, self, index);
        const u32 holder = word(game, source + 4u);
        const u32 payload = word(game, source);
        retain_block(game, holder);
        const u32 element = word(game, elements) + index * 8u;
        const u32 current = word(game, element + 4u);
        put(game, element, payload);
        if (holder != current) {
            retain_block(game, holder);
            release_block(game, word(game, element + 4u));
            put(game, element + 4u, holder);
        }
        release_block(game, holder);
        ++index;
    } while (count != index);
}

} // namespace gt::game
