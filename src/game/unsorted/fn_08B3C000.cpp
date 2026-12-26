// Functions from 08B3C000 on, in address order.
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B3DF50u, func_08B3DF50, Void, (Game &game, u32 a0)) {
    put(game, 0x08D694F8u, a0);
}

GT_FUNCTION(0x08B3DF5Cu, func_08B3DF5C, Void, (Game &game, u32 a0)) {
    put(game, 0x08D694F4u, a0);
}

GT_FUNCTION(0x08B3DF68u, func_08B3DF68, Void, (Game &game, u32 a0)) {
    put(game, 0x08D694F0u, a0);
}

GT_FUNCTION(0x08B3DF74u, func_08B3DF74, Void, (Game &game, u32 a0)) {
    put(game, 0x08D694ECu, a0);
}

GT_FUNCTION(0x08B3DF80u, func_08B3DF80, Void, (Game &)) {
}

// 0x08B3DF88 (72 B): calls 0x08B3E0AC(a0, a2, a3), stores a1 at +0x2C and the vtable; v0 = 0x08CDA960.
GT_FUNCTION(0x08B3DF88u, func_08B3DF88, Word, (Game &game, u32 self, u32 value, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08B3E0AC(game, self, a2, a3);
    put(game, self + 0x2Cu, value);
    put(game, self, 0x08CDA960u);
    return 0x08CDA960u;
}

GT_FUNCTION(0x08B3E018u, func_08B3E018, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA960u);
    return func_08B3E154(game, self);
}

GT_FUNCTION(0x08B3E028u, func_08B3E028, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA960u);
    return func_08B3E154(game, self);
}

GT_FUNCTION(0x08B3E038u, func_08B3E038, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA960u);
    {
        Frame frame(game, 0x10u);
        func_08B3E154(game, self);
    }
    func_08B64654(game, self);
}

// Calls 0x08B36290 on the object at a0 (a1 and a2 unchanged), then sets its vtable to 0x08CDA980 and stores a1 at +0x20,
// a2 at +0x24 and 0 at +0x28. v0 = 0x08CDA980.
GT_FUNCTION(0x08B3E0ACu, func_08B3E0AC, Void, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    {
        gt_libc_sink_init(game, self);
    }
    put(game, self, 0x08CDA980u);
    put(game, self + 0x20u, first);
    put(game, self + 0x24u, second);
    put(game, self + 0x28u, 0u);
}

// 0x08B3E100 (a0 = object, a1/a2 = the two stored members): 0x08B36290, vtable at +0, members at +0x20/+0x24,
// +0x28 = 0. v0 = the vtable constant.
GT_FUNCTION(0x08B3E100u, func_08B3E100, Word, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    gt_libc_sink_init(game, self);
    put(game, self + 0x00u, 0x08CDA980u);
    put(game, self + 0x20u, first);
    put(game, self + 0x24u, second);
    put(game, self + 0x28u, 0u);
    return 0x08CDA980u;
}

GT_FUNCTION(0x08B3E154u, func_08B3E154, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA980u);
    return gt_libc_sink_destroy(game, self);
}

GT_FUNCTION(0x08B3E164u, func_08B3E164, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA980u);
    return gt_libc_sink_destroy(game, self);
}

GT_FUNCTION(0x08B3E174u, func_08B3E174, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA980u);
    {
        Frame frame(game, 0x10u);
        gt_libc_sink_destroy(game, self);
    }
    func_08B64654(game, self);
}

// func_08ACA3D4 with other constants:
GT_FUNCTION(0x08B3E274u, func_08B3E274, Word, (Game &game, u32 a0)) {
    put(game, a0 + 40u, 0u);
    return 0u;
}

GT_FUNCTION(0x08B3E304u, func_08B3E304, Word, (Game &game, u32 a0)) {
    return func_08B3E280(game, a0);
}

// A thunk to 0x08B3E280.
GT_FUNCTION(0x08B3E30Cu, func_08B3E30C, Void, (Game &game, u32 a0)) {
    func_08B3E280(game, a0);
}

// Tail-calls func_08B2CE7C with (word +0x5C, word +0x58) when +0x58 is set (called first), then with (+0x5C, +4).
// Without +4, the result is 0.
GT_FUNCTION(0x08B3E5A4u, func_08B3E5A4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 p58 = word(game, self + 0x58u);
        if (p58 != 0u) func_08B2CE7C(game, word(game, self + 0x5Cu), p58);
    }
    const u32 p4 = word(game, self + 4u);
    if (p4 == 0u) {
        return;
    }
    func_08B2CE7C(game, word(game, self + 0x5Cu), p4);
}

GT_FUNCTION(0x08B3E64Cu, func_08B3E64C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    put(game, a0 + 0x54u, a3);
    put(game, a0 + 0x2Cu, a1);
    put(game, a0 + 0x30u, a2);
}

GT_FUNCTION(0x08B3E70Cu, func_08B3E70C, Void, (Game &)) {
}

GT_FUNCTION(0x08B3E714u, func_08B3E714, Void, (Game &game, u32 a0)) {
    put(game, a0 + 0x14u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    put8(game, a0 + 8u, 0u);
    put8(game, a0 + 9u, 0u);
    put(game, a0 + 0xCu, 0u);
    put(game, a0 + 0x10u, 0u);
}

GT_FUNCTION(0x08B3E734u, func_08B3E734, Void, (Game &game, u32 a0)) {
    func_08B3E714(game, a0);
}

GT_FUNCTION(0x08B3E73Cu, func_08B3E73C, Void, (Game &game, u32 a0)) {
    func_08B3E714(game, a0);
}

GT_FUNCTION(0x08B3E744u, func_08B3E744, Void, (Game &game, u32 dst, u32 src)) {
    const u32 field14 = word(game, src + 0x14u);
    const u32 field0 = word(game, src);
    const u32 field4 = word(game, src + 4u);
    const u32 fieldC = word(game, src + 0xCu);
    const u32 field10 = word(game, src + 0x10u);
    put(game, dst + 0x14u, field14);
    put(game, dst, field0);
    put(game, dst + 4u, field4);
    put(game, dst + 0xCu, fieldC);
    put(game, dst + 0x10u, field10);
    put8(game, dst + 8u, 0u);
    put8(game, dst + 9u, 0u);
}

GT_FUNCTION(0x08B3E778u, func_08B3E778, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    put(game, a0 + 0x14u, a3);
    put(game, a0 + 0xCu, a1);
    put(game, a0 + 0x10u, a2);
}

// Copies a 0x12-byte record a1 -> a0 (halfwords at 0 and 2 and 0x10, bytes at 4 and 5, words at 8 and 0xC), calls 0x08B3F7CC
// on the records past their first 0x12 bytes (a2 and a3 are the two bytes), then copies a1's words at 0x28..0x4C to a0.
// Returns v0 / v1 = a1's words at 0x48 / 0x4C.
GT_FUNCTION(0x08B3E7FCu, func_08B3E7FC, Void, (Game &game, u32 dst, u32 src)) {
    Frame frame(game, 0x10u);
    const u32 head0 = u16_at(game, src);
    const u32 head2 = u16_at(game, src + 2u);
    const u32 byte4 = u8_at(game, src + 4u);
    const u32 byte5 = u8_at(game, src + 5u);
    const u32 word8 = word(game, src + 8u);
    const u32 wordC = word(game, src + 0xCu);
    const u32 half10 = u16_at(game, src + 0x10u);
    put16(game, dst, head0);
    put16(game, dst + 2u, head2);
    put8(game, dst + 4u, byte4);
    put8(game, dst + 5u, byte5);
    put(game, dst + 8u, word8);
    put(game, dst + 0xCu, wordC);
    put16(game, dst + 0x10u, half10);
    func_08B3F7CC(game, dst + 0x12u, src + 0x12u);
    const u32 word48 = word(game, src + 0x48u);
    const u32 word4C = word(game, src + 0x4Cu);
    const u32 word30 = word(game, src + 0x30u);
    const u32 word34 = word(game, src + 0x34u);
    const u32 word38 = word(game, src + 0x38u);
    const u32 word3C = word(game, src + 0x3Cu);
    const u32 word40 = word(game, src + 0x40u);
    const u32 word44 = word(game, src + 0x44u);
    const u32 word28 = word(game, src + 0x28u);
    put(game, dst + 0x48u, word48);
    put(game, dst + 0x4Cu, word4C);
    put(game, dst + 0x28u, word28);
    put(game, dst + 0x30u, word30);
    put(game, dst + 0x34u, word34);
    put(game, dst + 0x38u, word38);
    put(game, dst + 0x3Cu, word3C);
    put(game, dst + 0x40u, word40);
    put(game, dst + 0x44u, word44);
}

GT_FUNCTION(0x08B3E8F8u, func_08B3E8F8, Word, (Game &game, u32 a0)) {
    return func_08B3E8B4(game, a0);
}

GT_FUNCTION(0x08B3E900u, func_08B3E900, Void, (Game &game, u32 a0)) {
    func_08B3E8B4(game, a0);
}

// A small ring of 8-byte entries: the count at +0x640 wraps to 0 once it reaches 100, the entry (a2, a3) goes at
// +0x644 index*8 and the count at +0x644 grows while it is below 100; then tail call 0x08B3E908 with (this, index, a2, a3).
GT_FUNCTION(0x08B3EA3Cu, func_08B3EA3C, Void, (Game &game, u32 self, u32, u32 a2, u32 a3)) {
    u32 index = word(game, self + 0x640u);
    if (static_cast<s32>(index) >= 0x64) {
        put(game, self + 0x640u, 0u);
        index = 0u;
    }
    const u32 count = word(game, self + 0x644u);
    const u32 entry = self + index * 8u;
    const u32 next_index = index + 1u;
    const bool room = static_cast<s32>(count) < 0x64;
    put(game, entry, a2);
    put(game, entry + 0x4u, a3);
    put(game, self + 0x640u, next_index);
    if (room) put(game, self + 0x644u, count + 1u);
    func_08B3E908(game, self);
}

// Calls func_08B3E73C on 32 consecutive 0x18-byte records from this, then tail-calls func_08B3EAE4 with this.
GT_FUNCTION(0x08B3EB30u, func_08B3EB30, Void, (Game &game, u32 base)) {
    {
        Frame frame(game, 0x10u);
        u32 record = base;
        for (u32 i = 0x20u; i != 0u; --i) {
            func_08B3E73C(game, record);
            record += 0x18u;
        }
    }
    func_08B3EAE4(game, base);
}

// func_08B3EB80(this): func_08B3E73C(p) for 32 slots of 0x18 bytes from this, then a tail call of func_08B3EAE4(this).
GT_FUNCTION(0x08B3EB80u, func_08B3EB80, Void, (Game &game, u32 self)) {
    u32 p = self + 0u;
    {
        Frame frame(game, 0x10u);
        for (u32 i = 0; i < 32u; ++i) {
            func_08B3E73C(game, p);
            p += 0x18u;
        }
    }
    func_08B3EAE4(game, self);
}

GT_FUNCTION(0x08B3EBF4u, func_08B3EBF4, Word, (Game &game, u32 self)) {
    return word(game, self + 40u);
}

// Runs the routine on one of 32 24-byte entries; says whether the index was valid.
GT_FUNCTION(0x08B3ED48u, func_08B3ED48, Word, (Game &game, u32 a0, u32 index)) {
    const u32 entry = a0 + index * 0x18u;
    Frame frame(game, 0x10u);
    if (index < 0x20u) {
        func_08B3E714(game, entry);
        return 1u;
    }
    return 0u;
}

// Looks up the first free slot of the 32-entry table at a0 (0x18-byte entries, the word at +0 zero when free). The key
// word at a1 must be nonzero and below 0x4FD; otherwise, or when slot 31 is the free one, returns -1. Else calls 08B3E744
// on the entry at a0 + 0x18 * slot (a full table uses slot 32) and returns the slot.
GT_FUNCTION(0x08B3ED84u, func_08B3ED84, Word, (Game &game, u32 table, u32 a1)) {
    const u32 key = word(game, a1);
    if (key == 0u || key >= 0x4FDu) {
        return 0xFFFFFFFFu;
    }
    u32 slot = 0u;
    while (slot < 0x20u && word(game, table + 0x18u * slot) != 0u) ++slot;
    if (slot == 0x1Fu) {
        return 0xFFFFFFFFu;
    }
    Frame frame(game, 0x10u);
    func_08B3E744(game, table + 0x18u * slot, a1);
    return slot;
}

GT_FUNCTION(0x08B3EE18u, func_08B3EE18, Word, (Game &game, u32 self, u32 wanted)) {
    const u32 count = word(game, self + 0x24u);
    if (count == 0u) return 0u;
    u32 flag_at = self;
    u32 entry_at = self;
    u32 index = 0u;
    for (;;) {
        const u32 flag = u8_at(game, flag_at + 0x20u);
        flag_at += 1u;
        if (flag != 0u && word(game, entry_at + 0x10u) == wanted) {
            if (static_cast<s32>(index) >= 0) {
                const u32 pointer = word(game, self + (index << 2));
                return pointer != 0u ? word(game, pointer) : 0u;
            }
            return 0u;
        }
        index += 1u;
        entry_at += 4u;
        if (index == count) {
            return 0u;
        }
    }
}

GT_FUNCTION(0x08B3EE8Cu, func_08B3EE8C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B3EE18(game, a0, a1);
}

// Finds a node of a table: the first nonzero byte at +0x20 .. +0x20 + count - 1 (index i) selects the list head word(self + 4 * i).
// Walks that list (entries hold the object at +0, the next entry at +8) for an object whose words at +0x38 and +0x3C are a2 and a3.
// Returns the object (v0 = v1), or 0 when there is no such byte, no head or no match.
GT_FUNCTION(0x08B3F098u, func_08B3F098, Word, (Game &game, u32 self, u32, u32 wanted_first, u32 wanted_second)) {
    const u32 count = word(game, self + 0x24u);
    u32 result = 0u;
    if (count != 0u) {
        u32 index = 0u;
        bool found = u8_at(game, self + 0x20u) != 0u;
        if (!found) {
            u32 probe = 0u;
            for (;;) {
                probe += 1u;
                if (count == probe) break;
                if (u8_at(game, self + 0x20u + probe) != 0u) { found = true; index = probe; break; }
            }
        }
        if (found && static_cast<s32>(index) >= 0) {
            u32 entry = word(game, self + index * 4u);
            if (entry != 0u) {
                u32 object = word(game, entry);
                for (;;) {
                    if (word(game, object + 0x38u) == wanted_first && word(game, object + 0x3Cu) == wanted_second) {
                        result = object;
                        break;
                    }
                    entry = word(game, entry + 8u);
                    if (entry == 0u) break;
                    object = word(game, entry);
                }
            }
        }
    }
    return result;
}

// Looks the element `key` belongs to up in the table at self: the count at +0x24 bounds the scan of the presence bytes at
// +0x20, the first set one selects the bucket at self + 4*index, whose chain nodes keep the element at +0 and the next node
// at +8; the element matches when its +8 word is `key`. v0 = the element, or 0 when the table or the chain has none.
GT_FUNCTION(0x08B3F210u, func_08B3F210, Word, (Game &game, u32 self, u32 key)) {
    const u32 count = word(game, self + 0x24u);
    if (count == 0u) {
        return 0u;
    }
    u32 index = 0u;
    if (u8_at(game, self + 0x20u) == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                return 0u;
            }
            if (u8_at(game, self + 0x20u + index) != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            return 0u;
        }
    }
    u32 node = word(game, self + (index << 2));
    while (node != 0u) {
        const u32 element = word(game, node);
        if (word(game, element + 8u) == key) {
            return element;
        }
        node = word(game, node + 8u);
    }
    return 0u;
}

// Same bucket scan as the lookup beside it (count at +0x24, presence bytes at +0x20, bucket at self + 4*index, chain nodes
// with the element at +0 and the next node at +8), but the first element whose +4 byte is set is returned, whatever a1
// holds. v0 = that element, or 0.
GT_FUNCTION(0x08B3F2B8u, func_08B3F2B8, Word, (Game &game, u32 self)) {
    const u32 count = word(game, self + 0x24u);
    if (count == 0u) {
        return 0u;
    }
    u32 index = 0u;
    if (u8_at(game, self + 0x20u) == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                return 0u;
            }
            if (u8_at(game, self + 0x20u + index) != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            return 0u;
        }
    }
    u32 node = word(game, self + (index << 2));
    while (node != 0u) {
        const u32 element = word(game, node);
        if (u8_at(game, element + 4u) != 0u) {
            return element;
        }
        node = word(game, node + 8u);
    }
    return 0u;
}

// 0x08B3F360 (a0 = an object): v0 = the first word whose flag byte is set, the flags running from a0 + 0x20 for the count at a0 + 0x24; 0 when
// there is none or the count is zero.
GT_FUNCTION(0x08B3F360u, func_08B3F360, Word, (Game &game, u32 object)) {
    const u32 count = word(game, object + 0x24u);
    for (u32 index = 0u; index < count; ++index) {
        if (u8_at(game, object + 0x20u + index) != 0u) {
            return word(game, object + (index << 2));
        }
    }
    return 0u;
}

GT_FUNCTION(0x08B3F3C8u, func_08B3F3C8, Word, (Game &game, u32 a0)) {
    return func_08B3F360(game, a0);
}

// Gives the greatest 16-bit id (plus one) held by the elements of the first occupied bucket of the table at self: state at
// +0x28 must not be 4, the count at +0x24 bounds the scan of the presence bytes at +0x20, the bucket at self + 4*index
// starts a chain of nodes (element at +0, next at +8) and each element's +0 halfword is its id (unsigned, as `lhu`).
// v0 = the id plus one, or -1 when the state, the table or the bucket gives nothing.
GT_FUNCTION(0x08B3F3D0u, func_08B3F3D0, Word, (Game &game, u32 self)) {
    if (word(game, self + 0x28u) == 4u) {
        return 0xFFFFFFFFu;
    }
    const u32 count = word(game, self + 0x24u);
    if (count == 0u) {
        return 0xFFFFFFFFu;
    }
    u32 index = 0u;
    if (u8_at(game, self + 0x20u) == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                return 0xFFFFFFFFu;
            }
            if (u8_at(game, self + 0x20u + index) != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            return 0xFFFFFFFFu;
        }
    }
    u32 node = word(game, self + (index << 2));
    s32 greatest = -1;
    while (node != 0u) {
        const u32 element = word(game, node);
        node = word(game, node + 8u);
        const s32 id = static_cast<s32>(u16_at(game, element));
        if (id > greatest) greatest = id;
    }
    return greatest >= 0 ? static_cast<u32>(greatest + 1) : 0xFFFFFFFFu;
}

// 0x08B3F4A4: 0x08B3FA98(this + 0x12); then tail call 0x08B3E788(this).
GT_FUNCTION(0x08B3F4A4u, func_08B3F4A4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B3FA98(game, self + 0x12u);
    frame.close();
    return func_08B3E788(game, self);
}

GT_FUNCTION(0x08B3F7A8u, func_08B3F7A8, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 0x1u, static_cast<u8>(2u));
    return 2u;
}

GT_FUNCTION(0x08B3F7B4u, func_08B3F7B4, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 6u, (a1 >> 16));
    put16(game, a0 + 4u, a1);
}

GT_FUNCTION(0x08B3F7C4u, func_08B3F7C4, Void, (Game &)) {
}

GT_FUNCTION(0x08B3F838u, func_08B3F838, Void, (Game &game, u32 a0)) {
    put8(game, a0 + 0x10u, 0u);
    for (u32 offset = 0u; offset < 0x10u; offset += 2u) put16(game, a0 + offset, 0u);
    for (u32 offset = 0x11u; offset < 0x16u; ++offset) put8(game, a0 + offset, 0u);
}

GT_FUNCTION(0x08B3F878u, func_08B3F878, Void, (Game &)) {
}

GT_FUNCTION(0x08B3F880u, func_08B3F880, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B3F888u, func_08B3F888, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B3F890u, func_08B3F890, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B3F898u, func_08B3F898, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B3F8A0u, func_08B3F8A0, Word, (Game &, u32 self)) {
    return self + 16u;
}

GT_FUNCTION(0x08B3F8A8u, func_08B3F8A8, Word, (Game &, u32 self)) {
    return self + 16u;
}

// 0x08B3F8C0: copies six bytes from source to self+0x10 (the first four as one little-endian word);
// v0 = the sixth byte, v1 = the fifth.
GT_FUNCTION(0x08B3F8C0u, func_08B3F8C0, Void, (Game &game, u32 a0, u32 source)) {
    const u32 dest = a0 + 0x10u;
    const u32 first = static_cast<u32>(u8_at(game, source)) | (u8_at(game, source + 1u) << 8) | (u8_at(game, source + 2u) << 16) |
                      (u8_at(game, source + 3u) << 24);
    for (unsigned i = 0u; i < 4u; ++i) put8(game, dest + i, first >> (8u * i));
    const u32 fifth = u8_at(game, source + 4u);
    const u32 sixth = u8_at(game, source + 5u);
    put8(game, dest + 4u, fifth);
    put8(game, dest + 5u, sixth);
}

// func_08B3F8C0 with other constants:
GT_FUNCTION(0x08B3F8E8u, func_08B3F8E8, Word, (Game &game, u32 a0, u32 source)) {
    const u32 dest = a0 + 0x10u;
    const u32 first = static_cast<u32>(u8_at(game, source)) | (u8_at(game, source + 1u) << 8) | (u8_at(game, source + 2u) << 16) |
                      (u8_at(game, source + 3u) << 24);
    for (unsigned i = 0u; i < 4u; ++i) put8(game, dest + i, first >> (8u * i));
    const u32 fifth = u8_at(game, source + 4u);
    const u32 sixth = u8_at(game, source + 5u);
    put8(game, dest + 4u, fifth);
    put8(game, dest + 5u, sixth);
    return sixth;
}

GT_FUNCTION(0x08B3F964u, func_08B3F964, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 next_a1 = a1 + (0x10u);
    {
                     Frame frame(game, 0x10u);
                     {
                         const u32 result = func_08B3F940(game, a0, next_a1);
                         return result;
                     }
                 }
}

// func_08AB5530 with other constants:
GT_FUNCTION(0x08B3FA4Cu, func_08B3FA4C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B3FA3C(game, a0, a1 & 0xFFFFu);
}

GT_FUNCTION(0x08B3FA64u, func_08B3FA64, Word, (Game &game, u32 a0)) {
    return func_08B3FA54(game, a0);
}

// func_XXXXXXXX (call_then_tail_const): see call_then_tail_const (callee, constant, target).
GT_FUNCTION(0x08B3FA98u, func_08B3FA98, Void, (Game &game, u32 self)) {
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08B3F838u, {self});
    }
    func_08B3F7A8(game, self);
}

// 0x08B3FB28 (a0 = table, a1, a2 = key halfword): the key is a2 with its two bytes swapped (wsbh); lookup 0x08B3FAC4(a0, a1, a2);
// v0 = 1 when found and the halfword at +2 of a0 equals the swapped key, else 0.
GT_FUNCTION(0x08B3FB28u, func_08B3FB28, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    const u32 key = ((a2 & 0xFFu) << 8) | ((a2 >> 8) & 0xFFu);
    Frame frame(game, 0x10u);
    const u32 found = func_08B3FAC4(game, a0, a1, a2, a3, a4, a5, a6, a7);
    u32 result = 0u;
    if (found != 0u && static_cast<u32>(u16_at(game, a0 + 2u)) == key) result = 1u;
    return result;
}

// 0x08B3FB80 and 0x08B3FBF0: call(a0, a1), then copy 16 bytes from a1 to a0 (unaligned words). Same code, two addresses.
GT_FUNCTION(0x08B3FB80u, func_08B3FB80, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 dst = a0;
        const u32 src = a1;
        func_08B3F838(game, dst);
        const u32 w0 = word(game, src);
        const u32 w1 = word(game, src + 4u);
        const u32 w2 = word(game, src + 8u);
        const u32 w3 = word(game, src + 12u);
        put(game, dst, w0);
        put(game, dst + 4u, w1);
        put(game, dst + 8u, w2);
        put(game, dst + 12u, w3);
        return w0;
    }
}

GT_FUNCTION(0x08B3FBF0u, func_08B3FBF0, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 dst = a0;
        const u32 src = a1;
        func_08B3F838(game, dst);
        const u32 w0 = word(game, src);
        const u32 w1 = word(game, src + 4u);
        const u32 w2 = word(game, src + 8u);
        const u32 w3 = word(game, src + 12u);
        put(game, dst, w0);
        put(game, dst + 4u, w1);
        put(game, dst + 8u, w2);
        put(game, dst + 12u, w3);
        return w0;
    }
}

// 0x08B3FC60, 0x08B3FCD0, 0x08B3FD40, 0x08B3FDB0: call(a0, a1), then copy 16 bytes from a1 to a0 as eight halfwords.
GT_FUNCTION(0x08B3FC60u, func_08B3FC60, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 dst = a0;
        const u32 src = a1;
        func_08B3F838(game, dst);
        u16 halves[8];
        for (u32 i = 0; i < 8u; ++i) halves[i] = static_cast<u16>(u16_at(game, src + 2u * i));
        for (u32 i = 0; i < 8u; ++i) put16(game, dst + 2u * i, halves[i]);
        return halves[7];
    }
}

GT_FUNCTION(0x08B3FCD0u, func_08B3FCD0, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 dst = a0;
        const u32 src = a1;
        func_08B3F838(game, dst);
        u16 halves[8];
        for (u32 i = 0; i < 8u; ++i) halves[i] = static_cast<u16>(u16_at(game, src + 2u * i));
        for (u32 i = 0; i < 8u; ++i) put16(game, dst + 2u * i, halves[i]);
        return halves[7];
    }
}

GT_FUNCTION(0x08B3FD40u, func_08B3FD40, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 dst = a0;
        const u32 src = a1;
        func_08B3F838(game, dst);
        u16 halves[8];
        for (u32 i = 0; i < 8u; ++i) halves[i] = static_cast<u16>(u16_at(game, src + 2u * i));
        for (u32 i = 0; i < 8u; ++i) put16(game, dst + 2u * i, halves[i]);
        return halves[7];
    }
}

GT_FUNCTION(0x08B3FDB0u, func_08B3FDB0, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 dst = a0;
        const u32 src = a1;
        func_08B3F838(game, dst);
        u16 halves[8];
        for (u32 i = 0; i < 8u; ++i) halves[i] = static_cast<u16>(u16_at(game, src + 2u * i));
        for (u32 i = 0; i < 8u; ++i) put16(game, dst + 2u * i, halves[i]);
        return halves[7];
    }
}

// 0x08B3FEA8: 0x08B3F838(this); then tail call 0x08B3F7A8(this, 2).
GT_FUNCTION(0x08B3FEA8u, func_08B3FEA8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B3F838(game, self);
    frame.close();
    return func_08B3F7A8(game, self);
}

// 0x08B3FED4: same as 0x08B3FEA8.
GT_FUNCTION(0x08B3FED4u, func_08B3FED4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B3F838(game, self);
    frame.close();
    return func_08B3F7A8(game, self);
}

// 0x08B3FF00 (68 B): forwards to 0x08B3F838, then 0x08B3FA3C(a0, a2 & 0xFFFF), then tail-calls 0x08B3F7A8(a0, 2).
GT_FUNCTION(0x08B3FF00u, func_08B3FF00, Word, (Game &game, u32 self, u32, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 count = a2 & 0xFFFFu;
    func_08B3F838(game, self);
    func_08B3FA3C(game, self, count);
    frame.close();
    return func_08B3F7A8(game, self);
}

GT_FUNCTION(0x08B3FF88u, func_08B3FF88, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B3F7CC(game, a0, a1);
}

GT_FUNCTION(0x08B3FF90u, func_08B3FF90, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B3F7CC(game, a0, a1);
}

} // namespace gt::game
