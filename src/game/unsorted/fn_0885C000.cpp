// Functions from 0885C000 on, in address order.
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x0885C0D4: j 0x08864A74; lw a0, 0x4(a0)
GT_FUNCTION(0x0885C0D4u, func_0885C0D4, Void, (Game &game, u32 a0)) {
    func_08864A74(game, word(game, a0 + 0x4u));
}

GT_FUNCTION(0x0885C0DCu, RaceOperator_representative_slot_id, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 16u);
}

// 0x0885C1D0: a tail call with (element a1, a2, a3).
GT_FUNCTION(0x0885C1D0u, func_0885C1D0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 holder = word(game, a0);
    const u32 table = word(game, holder);
    const u32 stride = a1 * 56u;
    func_0885D868(game, table + stride * 7u, a2, a3);
}

// 0x0885C1FC (a0, a1 = index, a2 = base): v0 = the byte at a2 + word(word(a0)) + a1 * 392 + 0x40. The index arithmetic is
// the original's (`sll` by 6 and 3, `subu` -> 56, `sll` by 3, `subu` -> 392), all unsigned.
GT_FUNCTION(0x0885C1FCu, RaceOperator_check_valid_driver, Word, (Game &game, u32 a0, u32 a1, u32 base)) {
    const u32 table = word(game, a0);
    const u32 times56 = (a1 << 6) - (a1 << 3);
    const u32 first = word(game, table);
    const u32 offset = (times56 << 3) - times56 + first;
    return u8_at(game, base + offset + 0x40u);
}

GT_FUNCTION(0x0885C2B4u, func_0885C2B4, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 4u);
}

GT_FUNCTION(0x0885C2C0u, func_0885C2C0, Word, (Game &game, u32 self, u32 a1)) {
    return func_0885E570(game, word(game, self + 0x00000004u), a1);
}

GT_FUNCTION(0x0885C368u, RaceOperator_set_expand_memory, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0u);
    put8(game, answer + 20u, static_cast<u8>(a1));
}

// Batch 152 rows (tools.family_rows).
GT_FUNCTION(0x0885C374u, RaceOperator_expand_memory, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0u);
    return u8_at(game, kept_v1 + 20u);
}

GT_FUNCTION(0x0885C398u, RaceOperator_get_memory_assign_many_players, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(284);
}

GT_FUNCTION(0x0885C3A4u, RaceOperator_get_memory_assign_expand_memory, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(172);
}

GT_FUNCTION(0x0885C3B0u, RaceOperator_get_memory_assign_without_replay, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(200);
}

GT_FUNCTION(0x0885C3BCu, RaceOperator_get_memory_assign_for_replay, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(228);
}

// func_0885C538(self): under the lock at self+8, func_0885E430(self->+4), then func_0885C3C8(self); self->+0->+0x30 and
// +0x34 are cleared and eight 8-byte entries at +0x38 store -1 in both words. v0 is the last entry's address.
GT_FUNCTION(0x0885C538u, func_0885C538, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, self + 8u);
    func_0885E430(game, word(game, self + 4u));
    gt_libc_page_heap_heap_unlock(game, self + 8u);
    RaceOperator_clear(game, self);
    put(game, word(game, self) + 0x30u, 0u);
    put(game, word(game, self) + 0x34u, 0u);
    u32 address = 0u;
    for (u32 i = 0u; i != 8u; ++i) {
        address = word(game, self) + i * 8u;
        put(game, address + 0x38u, 0xFFFFFFFFu);
        put(game, address + 0x3Cu, 0xFFFFFFFFu);
    }
    return address;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x0885C704: constructs the object in a0 by allocating its top block, four 0x188-byte slots and the four handlers,
// then tail-calls 0x0885C3C8(self, word(self)).
GT_FUNCTION(0x0885C704u, func_0885C704, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self + 4u, 0u);
    func_08B28DCC(game, self + 8u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x138u));
    put(game, self, block);
    gt_libc_memset(game, block, 0u, 0x138u);
    const u32 owner = word(game, self);  // read after the memset and before the allocation
    const u32 table = static_cast<u32>(func_08B6461C(game, 0x628u));
    put(game, table + 4u, 4u);
    const u32 slots = table + 8u;
    for (u32 i = 0u; i != 4u; ++i) {
        func_0885D720(game, slots + i * 0x188u);
    }
    put(game, owner, slots);
    put(game, word(game, self) + 0x78u, 0u);
    const u32 s0a = word(game, self);
    const u32 r97 = func_08B0979C(game);
    const u32 r98 = func_08B0980C(game, r97);
    put(game, s0a + 0x8Cu, r98);
    {
        const u32 holder = word(game, self);
        const u32 obj = static_cast<u32>(func_08B62344(game, 8u));
        func_088D65DC(game, obj);
        put(game, holder + 0x7Cu, obj);
    }
    {
        const u32 holder = word(game, self);
        const u32 obj = static_cast<u32>(func_08B62344(game, 8u));
        func_08894444(game, obj);
        put(game, holder + 0x80u, obj);
    }
    {
        const u32 holder = word(game, self);
        const u32 obj = static_cast<u32>(func_08B62344(game, 8u));
        func_08893F7C(game, obj);
        put(game, holder + 0x84u, obj);
    }
    {
        const u32 holder = word(game, self);
        const u32 obj = static_cast<u32>(func_08B62344(game, 0x88u));
        func_088D441C(game, obj);
        put(game, holder + 0x88u, obj);
    }
    const u32 inner = word(game, self);
    put(game, inner + 0x28u, 0xFFFFFFFFu);
    put(game, inner + 0x2Cu, 0u);
    frame.close();
    return RaceOperator_clear(game, self);
}

GT_FUNCTION(0x0885C848u, func_0885C848, Word, (Game &game, u32 holder, u32, u32 a2, u32 a3)) {
    const u32 table = word(game, holder);
    const s32 count = static_cast<s32>(word(game, table + 0x30u));
    const u32 slot = table + (static_cast<u32>(count) << 3);
    u32 stored = 0u;
    if (count < 8) {
        put(game, slot + 0x38u, a2);
        stored = 1u;
        put(game, slot + 0x3Cu, a3);
        const u32 again = word(game, holder);
        put(game, again + 0x30u, word(game, again + 0x30u) + 1u);
    }
    return stored;
}

// 0x0885C8A8 (a0 = this): under the lock at this+8 (0x08B344E0 / 0x08B3457C), for each record of 0x188 bytes in the list at *this whose
// id (+0x1C) is not -1, a frame object is built (0x088A79AC(frame, 0)), 0x08861C2C(this->+4, id, frame) runs and the frame object is
// released with 0x088A7548; then 0x0885C3C8(this).
GT_FUNCTION(0x0885C8A8u, func_0885C8A8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 lock = self + 8u;
    gt_libc_page_heap_heap_lock(game, lock);
    u32 list = word(game, self);
    if (static_cast<s32>(word(game, list + 4u)) > 0) {
        s32 index = 0;
        u32 offset = 0u;
        do {
            const u32 id = word(game, word(game, list) + offset + 0x1Cu);
            ++index;
            offset += 0x188u;
            if (id != 0xFFFFFFFFu) {
                func_088A79AC(game, frame.at(0), 0u);
                func_08861C2C(game, word(game, self + 4u), id, frame.at(0));
                func_088A7548(game, frame.at(0));
                list = word(game, self);
            }
        } while (index < static_cast<s32>(word(game, list + 4u)));
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return RaceOperator_clear(game, self);
}

GT_FUNCTION(0x0885CB60u, func_0885CB60, Word, (Game &game, u32 self, s32 index)) {
    if (index < 0) return 0xFFFFFFFFu;
    const u32 list = word(game, self);
    if (index < static_cast<s32>(word(game, list + 4u)))
        return word(game, word(game, list) + static_cast<u32>(index) * 392u + 0x1Cu);
    return 0xFFFFFFFFu;
}

// 0x0885D07C (a0 = the owner): walks the parameter records of 0x0885EA04 (0x188 bytes each, the byte at +0x16 enabling
// one, the identifier at +0x1C minus one meaning "none", the value at +0x20 minus one meaning "the identifier") and
// passes each to 0x0885EA04(owner's word at +4, identifier, value). The offset advances before the identifier is
// tested, and a "none" identifier leaves the container register as it was.
GT_FUNCTION(0x0885D07Cu, func_0885D07C, Word, (Game &game, u32 owner)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    u32 container = word(game, owner);
    const s32 count = static_cast<s32>(word(game, container + 4u));
    if (count <= 0) return static_cast<u32>(count);
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const u32 record = word(game, container) + offset;
        ++index;
        const bool enabled = u8_at(game, record + 0x16u) != 0u;
        offset += 0x188u;
        if (enabled) {
            const u32 identifier = word(game, record + 0x1Cu);
            if (identifier != 0xFFFFFFFFu) {
                const u32 parameter = word(game, record + 0x20u);
                const u32 value = parameter == 0xFFFFFFFFu ? identifier : parameter;
                func_0885EA04(game, word(game, owner + 4u), identifier, value);
                container = word(game, owner);
            }
        }
        answer = static_cast<s32>(index) < static_cast<s32>(word(game, container + 4u)) ? 1u : 0u; result = answer;
        if (answer == 0u) break;
    }
    return result;
}

// Counts the entries of the table at *a0 (count at +4, entries of 0x188 bytes) whose byte at +0x15 is zero; 0 when the count is not positive.
GT_FUNCTION(0x0885D210u, RaceOperator_checked_in_car_num, Word, (Game &game, u32 a0)) {
    const u32 table = word(game, a0);
    const s32 count = static_cast<s32>(word(game, table + 4u));
    u32 zeros = 0u;
    if (count > 0) {
        u32 entry = word(game, table);
        for (s32 i = 0; i < count; ++i) {
            if (u8_at(game, entry + 0x15u) < 1u) zeros += 1u;
            entry += 0x188u;
        }
    }
    return zeros;
}

GT_FUNCTION(0x0885D248u, RaceOperator_exist_spectator, Word, (Game &game, u32 a0)) {
    const u32 list = word(game, a0);
    const s32 count = static_cast<s32>(word(game, list + 4u));
    if (count <= 0) {
        return 0u;
    }
    const u32 base = word(game, list);
    u32 found = u8_at(game, base + 0x15u) != 0u ? 1u : 0u;
    u32 cursor = base + 0x19Du;
    for (s32 index = 1; found == 0u && index != count; ++index, cursor += 0x188u)
        if (u8_at(game, cursor) != 0u) found = 1u;
    return found;
}

// 0x0885D2C8 (a0 = self): destroys the elements at +0x158/+0x128, +0xE8/+0xB8 and +0x88/+0x58 under the conditions of the
// original, and tail-calls func_088A7548 on the +0x50 member.
GT_FUNCTION(0x0885D2C8u, func_0885D2C8, Word, (Game &game, u32 self)) {
    u32 v0 = self + 0x128u;
    {
        Frame frame(game, 0x20u);
        if (v0 != 0u && v0 != self + 0x188u) {
                                                 u32 address = self + 0x158u;
                                                 func_088978B4(game, address);
                                                 func_088978B4(game, address - 0x30u);
                                             }
        v0 = func_088A7548(game, self + 0x120u);
        const u32 s3 = self + 0xB8u;
        if (s3 != 0u) {
            v0 = self + 0x58u;
            if (s3 != self + 0x118u) {
                                         u32 address = self + 0xE8u;
                                         func_088978B4(game, address);
                                         func_088978B4(game, address - 0x30u);
                                     }
        }
        if (v0 != 0u && v0 != s3) {
                                      u32 address = self + 0x88u;
                                      func_088978B4(game, address);
                                      func_088978B4(game, address - 0x30u);
                                  }
    }
    return func_088A7548(game, self + 0x50u);
}

// 0x0885D3A0 (a0 = object): destroys the two-element arrays at +0x158/+0x128, runs 0x088A7548 on +0x120, the
// two-element arrays at +0xE8/+0xB8 (when present and not empty) and +0x88/+0x58, and goes on in 0x088A7548 with
// +0x50.
GT_FUNCTION(0x0885D3A0u, func_0885D3A0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    if (self + 0x128u != 0u && self + 0x128u != self + 0x188u) {
        func_088978B4(game, self + 0x188u - 0x30u);
        func_088978B4(game, self + 0x128u);
    }
    const u32 middle_end = self + 0xB8u;
    func_088A7548(game, self + 0x120u);
    if (middle_end != 0u && middle_end != self + 0x118u) {
        func_088978B4(game, self + 0x118u - 0x30u);
        func_088978B4(game, middle_end);
    }
    if (self + 0x58u != 0u && self + 0x58u != middle_end) {
        func_088978B4(game, middle_end - 0x30u);
        func_088978B4(game, middle_end - 0x30u - 0x30u);
    }
    frame.close();
    func_088A7548(game, self + 0x50u);
}

GT_FUNCTION(0x0885D478u, func_0885D478, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 40u, value);
}

GT_FUNCTION(0x0885D508u, func_0885D508, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 0x1Cu, a1);
    put(game, a0 + 0x4Cu, (a1 == 0xFFFFFFFFu ? 3u : 1u));
}

GT_FUNCTION(0x0885D54Cu, func_0885D54C, Word, (Game &game, u32 a0)) {
    const u32 flag = u8_at(game, a0 + 0x16u);
    return flag != 0u ? a0 + 0x120u : 0u;
}

GT_FUNCTION(0x0885D55Cu, func_0885D55C, Word, (Game &game, u32 a0)) {
    const u32 flag = u8_at(game, a0 + 0x16u);
    return flag != 0u ? a0 + 0x50u : 0u;
}

GT_FUNCTION(0x0885D56Cu, func_0885D56C, Word, (Game &game, u32 self, s32 index)) {
    u32 entry = 0u;
    if (u8_at(game, self + 0x16u) != 0u && index >= 0 && index < 2) {
        if (u8_at(game, self + static_cast<u32>(index) + 0x40u) != 0u) entry = self + static_cast<u32>(index) * 48u + 0x58u;
    }
    return entry;
}

// 0x0885D5E0: sets up the object at a0: its first four bytes are the constant at 0x08C9F588; func_088A719C runs on +0x50 and +0x120;
// the flags and -1 words at +0x15..+0x30 are set and func_08B36018 clears +0x4..+0x14; then func_0889793C runs on the two entries at
// +0x58 and +0x128 (stride 0x30), with the flag bytes at +0x40 and the words at +0x44, and on two entries from +0xB8 with words at +0x118.
GT_FUNCTION(0x0885D5E0u, func_0885D5E0, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    for (u32 i = 0; i < 4u; ++i) put8(game, object + i, u8_at(game, 0x08C9F588u + i));
    CarParameter_clear(game, object + 0x50u);
    CarParameter_clear(game, object + 0x120u);
    put8(game, object + 0x15u, 1u);
    put(game, object + 0x30u, 0xFFFFFFFFu);
    put8(game, object + 0x16u, 0u);
    put8(game, object + 0x17u, 0u);
    put(game, object + 0x1Cu, 0xFFFFFFFFu);
    put(game, object + 0x20u, 0xFFFFFFFFu);
    put(game, object + 0x24u, 0xFFFFFFFFu);
    put(game, object + 0x28u, 0u);
    put(game, object + 0x4Cu, 0u);
    put(game, object + 0x2Cu, 0xFFFFFFFFu);
    put(game, object + 0x18u, 0u);
    result = gt_libc_memset(game, object + 4u, 0u, 0x11u);
    u32 entryA = object + 0x58u;
    u32 entryB = object + 0x128u;
    u32 flag = object;
    u32 flagWord = object;
    for (u32 i = 0; i < 2u; ++i) {
        CarDriverParameter_set_default(game, entryA);
        result = CarDriverParameter_set_default(game, entryB);
        entryA += 0x30u;
        put8(game, flag + 0x40u, 0u);
        entryB += 0x30u;
        flag += 1u;
        put(game, flagWord + 0x44u, 0xFFFFFFFFu);
        flagWord += 4u;
    }
    u32 entryC = object + 0xB8u;
    u32 cell = object;
    for (u32 i = 0; i < 2u; ++i) {
        result = CarDriverParameter_set_default(game, entryC);
        entryC += 0x30u;
        put(game, cell + 0x118u, 0xFFFFFFFFu);
        cell += 4u;
    }
    return result;
}

// 0x0885D7C4 (a0 = self): clears self+0x4C, runs 0x088A79AC on +0x50 and 0x08897B8C on two 0x30-byte slots from +0x58
// and from +0xB8, 0x088A79AC on +0x120, 0x08897B8C on two slots from +0x128, then tail-calls 0x0885D5E0(self).
GT_FUNCTION(0x0885D7C4u, func_0885D7C4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self + 0x4Cu, 0u);
    func_088A79AC(game, self + 0x50u, 0u);
    for (u32 i = 0; i < 2u; ++i) func_08897B8C(game, self + 0x58u + 0x30u * i);
    for (u32 i = 0; i < 2u; ++i) func_08897B8C(game, self + 0xB8u + 0x30u * i);
    func_088A79AC(game, self + 0x120u, 0u);
    for (u32 i = 0; i < 2u; ++i) func_08897B8C(game, self + 0x128u + 0x30u * i);
    frame.close();
    return func_0885D5E0(game, self);
}

GT_FUNCTION(0x0885D9C8u, func_0885D9C8, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = (a1 << 2) + a0;
    const u32 next_a1 = a1 + (a0);
    kept_v1 = 0xFFFFFFFFu;
    put(game, answer + 0x44u, kept_v1);
    put8(game, next_a1 + 0x40u, 0u);
}

GT_FUNCTION(0x0885DAB0u, func_0885DAB0, Void, (Game &game, u32 self, u32 source)) {
    u32 length = 0u;
    {
        Frame frame(game, 0x10u);
        length = gt_libc_strlen(game, source);
        for (u32 offset = 0u; offset < 4u; ++offset) put8(game, self + offset, 0u);
    }
    func_08B7C830(game, self, source, static_cast<s32>(length) < 3 ? length : 3u);
}

GT_FUNCTION(0x0885DB04u, func_0885DB04, Void, (Game &game, u32 self)) {
    put8(game, self + 0x17u, 1u);
    put(game, self + 0x24u, 0xFFFFFFFFu);
    put8(game, self + 0x16u, 1u);
    put8(game, self + 0x15u, 0u);
    put(game, self + 0x1Cu, 0xFFFFFFFFu);
    put(game, self + 0x20u, 0xFFFFFFFFu);
    for (u32 index = 0u; index < 2u; ++index) {
        put8(game, self + 0x40u + index, 0u);
        put(game, self + 0x44u + index * 4u, 0xFFFFFFFFu);
    }
}

GT_FUNCTION(0x0885DD1Cu, func_0885DD1C, Void, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    const u32 first = self + 0x120u;
    CarParameter_deep_copy(game, first, a1);
    answer = u8_at(game, self + 0x16u);
    if (answer == 0u) {
        CarParameter_deep_copy(game, self + 0x50u, first);
        put8(game, self + 0x16u, 1u);
    }
}

// func_0885DD70(this): 192 bytes from +0x3E90 cleared (func_08B36018), then 8 records of 24 bytes there get the bytes +8 and
// +9 = -1 and the half +0xA = 1.
GT_FUNCTION(0x0885DD70u, func_0885DD70, Void, (Game &game, u32 a0)) {
    const u32 base = a0 + 16016u;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_memset(game, base, 0u, 192u);
    }
    for (u32 k = 0u; k < 8u; ++k) {
        put8(game, base + 24u * k + 8u, 0xFFu);
        put8(game, base + 24u * k + 9u, 0xFFu);
        put16(game, base + 24u * k + 10u, 1u);
    }
}

// Tail calls with a constant argument.
GT_FUNCTION(0x0885DDC8u, func_0885DDC8, Word, (Game &game)) {
    return func_0892A07C(game, 0u);
}

GT_FUNCTION(0x0885DDD0u, func_0885DDD0, Word, (Game &game)) {
    return func_0885DDC8(game);
}

GT_FUNCTION(0x0885DE94u, func_0885DE94, Word, (Game &game, u32 owner, u32, u32 argument_value)) {
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x60u));
    func_08894848(game, block, word(game, owner + 0x5F4u), argument_value);
    return block;
}

GT_FUNCTION(0x0885DEE8u, func_0885DEE8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_0885DE94(game, a0, a1, a2);
}

// func_088C53C8 with other constants:
GT_FUNCTION(0x0885DEF0u, func_0885DEF0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 88u));
    (void)func_08894680(game, object);
    return object;
}

GT_FUNCTION(0x0885DFDCu, func_0885DFDC, Void, (Game &)) {
}

// 0x0885DFF4
GT_FUNCTION(0x0885DFF4u, func_0885DFF4, Void, (Game &game, u32 self, u32 index, u32 argument_a, u32 a3)) {
    Frame frame(game, 0xD0u);
    const u32 argument_b = a3 & 0xFFu;
    const u32 entry_offset = index * 0x50u + 0x4120u;
    const u32 entry = self + entry_offset;
    if (u8_at(game, entry + 0x18u) == 0u) {
        const u32 workspace = frame.at(0x0u);
        const u32 pair_value = frame.at(0x8u);
        const u32 first = frame.at(0x40u);
        const u32 end = frame.at(0xA0u);
        func_088A79AC(game, workspace, 0u);
        for (u32 part = first; part != end; part += 0x30u) func_08897B8C(game, part);
        func_08866510(game, word(game, entry + 0x44u), word(game, entry + 0x48u), pair_value, workspace, first);
        const u32 resolved = func_088A1A3C(game, word(game, self + 0x5B0u), index, argument_a, argument_b);
        CarParameter_deep_copy(game, workspace, resolved);
        const u32 flag = static_cast<u32>(static_cast<s8>(u8_at(game, frame.at(0x12u))));
        func_088661B8(game, word(game, entry + 0x44u), word(game, entry + 0x48u), pair_value, workspace, flag, first);
        const u32 record = static_cast<u32>(s16_at(game, entry + 0x1Eu));
        func_0885DD1C(game, word(game, word(game, self + 0x3F50u)) + record * 0x188u, workspace);
        for (u32 part = end - 0x30u;; part -= 0x30u) {
            func_088978B4(game, part);
            if (part == first) break;
        }
        func_088A7548(game, workspace);
    }
}

GT_FUNCTION(0x0885E170u, func_0885E170, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x000005ACu);
    Frame frame(game, 0x10u);
    return func_088D9CCC(game, object);
}

GT_FUNCTION(0x0885E18Cu, func_0885E18C, Void, (Game &game, u32, u32 a1)) {
    func_0890AE5C(game, a1);
}

// Builds a temporary from a2, hands its text to a1's object, and destroys it.
GT_FUNCTION(0x0885E194u, func_0885E194, Void, (Game &game, u32, u32 target, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    func_08B08B1C(game, temporary);
    func_08B08D30(game, temporary, source);
    const u32 text = func_08B08AC0(game, temporary);
    func_088D5108(game, target, text);
    func_08B088AC(game, temporary);
}

// func_0885E1F0(this, a, flag): func_088CB414(func_088CBFD4(...), a, flag as a byte) (tail call).
GT_FUNCTION(0x0885E1F0u, func_0885E1F0, Void, (Game &game, u32, u32 a, u32 a2)) {
    const u32 flag = a2 & 255u;
    u32 value;
    {
        Frame frame(game, 0x10u);
        value = func_088CBFD4(game);
    }
    func_088CB414(game, value, a, flag);
}

// 0x0885E298 (a1 = the second argument, kept in s0): v0 = func_088C97B4(func_088CA548(a0, a1), s0).
GT_FUNCTION(0x0885E298u, func_0885E298, Word, (Game &game, u32, u32 saved)) {
    Frame frame(game, 0x10u);
    func_088CA548(game);
    return func_088C97B4(game);
}

// func_088852C4 with other constants:
GT_FUNCTION(0x0885E2C8u, func_0885E2C8, Void, (Game &game, u32 first, u32 second)) {
    (void)first;
    (void)second;
    func_088DB7F8(game, word(game, first + 0x5ACu), second & 0xFFu);
}

// func_08A4D2D4 with other constants:
GT_FUNCTION(0x0885E2D4u, func_0885E2D4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return func_088DB800(game, word(game, self + 0x5ACu));
}

GT_FUNCTION(0x0885E2F0u, func_0885E2F0, Word, (Game &game, u32 self)) {
    return func_088DB808(game, word(game, self + 0x000005ACu));
}

// Templates of their families (pending members; the other members are the batch 165 rows below).
GT_FUNCTION(0x0885E2F8u, func_0885E2F8, Word, (Game &)) {
    return 0x08CE2D90u;
}

GT_FUNCTION(0x0885E304u, func_0885E304, Void, (Game &)) {
}

GT_FUNCTION(0x0885E30Cu, func_0885E30C, Void, (Game &)) {
}

GT_FUNCTION(0x0885E314u, func_0885E314, Void, (Game &game, u32 self, float f0, float f1, float f2, float f3, float f4)) {
    func_088669B4(game, f0, f1, f2, f3, f4);
}

GT_FUNCTION(0x0885E3FCu, func_0885E3FC, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 144u);
}

GT_FUNCTION(0x0885E408u, func_0885E408, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 148u);
}

GT_FUNCTION(0x0885E414u, func_0885E414, Void, (Game &game, u32 self)) {
    func_0885DD70(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x0885E41Cu, func_0885E41C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    return func_0885DDD8(game, word(game, self), a1, a2, a3);
}

GT_FUNCTION(0x0885E4ACu, func_0885E4AC, Void, (Game &game, u32 a0)) {
    func_088916C0(game, word(game, a0 + 0u) + 0x3F80u);
}

GT_FUNCTION(0x0885E4B8u, func_0885E4B8, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0);
    return func_088DA160(game, word(game, answer + 0x5ACu));
}

GT_FUNCTION(0x0885E4C4u, func_0885E4C4, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0);
    return func_088DC90C(game, word(game, answer + 0x5ACu), a1);
}

GT_FUNCTION(0x0885E4D0u, func_0885E4D0, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0);
    return func_088DA4DC(game, word(game, answer + 0x5ACu), a1);
}

GT_FUNCTION(0x0885E4DCu, func_0885E4DC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 entry = word(game, a0) + a1 * 0x50u + 0x4120u;
    return (u8_at(game, entry + 0x17u) != 0u && u8_at(game, entry + 0x18u) == 0u && u8_at(game, entry + 0x1Cu) != 0u) ? 1u : 0u;
}

// Forwards to 088D74DC with the object's field 0x5AC.
GT_FUNCTION(0x0885E64Cu, func_0885E64C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 inner = word(game, a0);
    return func_088D74DC(game, word(game, inner + 0x5ACu), a1, a2, a3 & 0xFFu);
}

GT_FUNCTION(0x0885E65Cu, func_0885E65C, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0);
    return func_088DB208(game, word(game, answer + 0x5ACu), a1);
}

// func_088E4360 with other constants:
GT_FUNCTION(0x0885E668u, func_0885E668, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 answer = 0u;
    answer = word(game, a0);
    return func_088D6AA0(game, word(game, answer + 0x5ACu), a1, a2);
}

GT_FUNCTION(0x0885E674u, func_0885E674, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 16336u, value);
    return word(game, self);
}

GT_FUNCTION(0x0885E680u, func_0885E680, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 16336u);
}

GT_FUNCTION(0x0885E68Cu, func_0885E68C, Void, (Game &game, u32 a0, u32, u32 count, u32 flag)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08891644(game, word(game, a0) + 0x3F80u);
    }
    func_08891854(game, object, count, flag);
}

GT_FUNCTION(0x0885E710u, func_0885E710, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(1484);
}

GT_FUNCTION(0x0885E71Cu, func_0885E71C, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(1484);
}

GT_FUNCTION(0x0885E728u, Organizer_window_max, Word, (Game &game, u32 a0)) {
    return func_08917840(game, word(game, a0 + 0u) + 0x5CCu);
}

GT_FUNCTION(0x0885E740u, func_0885E740, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08917E5C(game, word(game, a0 + 0u) + 0x5CCu, a1, a2);
}

GT_FUNCTION(0x0885E74Cu, func_0885E74C, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(832);
}

GT_FUNCTION(0x0885E764u, func_0885E764, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_r25 = 0u;
    const u32 object = word(game, a0);
    low_word_before(game, word(game, object)); answer = word(game, object);
    kept_r25 = word(game, answer + 0x24u);
    low_word_before(game, answer);
    return call_address(game, kept_r25, {object}).v0;
}

// func_0885E778(object = a0): the same with 1: block[0x9C] = 1. v0 = 1, v1 = object[0].
GT_FUNCTION(0x0885E778u, Organizer_enable_rendering_race, Void, (Game &game, u32 a0)) {
    const u32 block = word(game, a0);
    put8(game, block + 0x9Cu, 1u);
}

// 0x0885E788 (a0 = holder): v0 = *a0; clears the byte at *(v0 + 0x9C).
GT_FUNCTION(0x0885E788u, Organizer_disable_rendering_race, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    put8(game, object + 0x9Cu, 0u);
}

GT_FUNCTION(0x0885E7DCu, func_0885E7DC, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        while ((result = func_088D9FAC(game, word(game, word(game, self) + 0x5ACu))) == 0u) func_08B2E2B8(game, 0x3E8u);
    }
    return result;
}

// 0x0885E81C (a0 = object, word(a0) = inner object): 0x088DB810(word(inner + 0x5AC)); the delay slot reads the inner object from v0.
GT_FUNCTION(0x0885E81Cu, func_0885E81C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    Frame frame(game, 0x10u);
    return func_088DB810(game, word(game, object + 0x5ACu), a1);
}

// 0x0885E83C (a0 = holder): v0 = *a0 — at the `j` v0 is the outer object, which is also what the original leaves in
// v0 for a target that never writes it — and *(v0 + 0x5AC) becomes a0 of 0x088D80D4 (the load is the delay slot).
GT_FUNCTION(0x0885E83Cu, func_0885E83C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 object = word(game, a0);
    func_088D80D4(game, word(game, object + 0x5ACu), a1, a2, a3);
}

GT_FUNCTION(0x0885E878u, func_0885E878, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        while ((result = func_088D7FB4(game, word(game, word(game, self) + 0x5ACu))) == 0u) func_08B2E2B8(game, 0x3E8u);
    }
    return result;
}

GT_FUNCTION(0x0885E8DCu, func_0885E8DC, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        while ((result = func_088D7FF8(game, word(game, word(game, self) + 0x5ACu))) == 0u) func_08B2E2B8(game, 0x3E8u);
    }
    return result;
}

// func_0885E91C(object = a0): v0 = (func_088D7FF8(object[0][0x5AC]) != 0).
// Branches the routes do not take (checked against the asm by hand): the callee answering zero (v0 = 0).
GT_FUNCTION(0x0885E91Cu, Organizer_has_loading_car_done, Word, (Game &game, u32 a0)) {
    const Frame original_frame(game, 0x10u);
    const u32 block = word(game, a0);
    const u32 answer = func_088D7FF8(game, word(game, block + 0x5ACu));
    return answer != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0885E9B8u, func_0885E9B8, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = word(game, a0);
    return func_088D9E58(game, word(game, answer + 0x5ACu));
}

// func_0885E9EC(object = a0) / func_0885E9F8(object = a0): v0 = object[0]; the tail jump func_088DAD14 / func_088DAD54(v0[0x5AC]).
GT_FUNCTION(0x0885E9ECu, Organizer_set_application_end_session_second, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 block = word(game, a0);
    func_088DAD14(game, word(game, block + 0x5ACu), a1);
}

GT_FUNCTION(0x0885E9F8u, Organizer_set_no_input_limit_second, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 block = word(game, a0);
    func_088DAD54(game, word(game, block + 0x5ACu), a1);
}

GT_FUNCTION(0x0885EA28u, func_0885EA28, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = word(game, a0);
    return func_088DEC58(game, word(game, answer + 0x5ACu), a1);
}

// 0x0885EA5C(object): the +0x5AC object's two probes decide the flag: 1 for a non-positive 64-bit value or an exact
// zero below 0x3A99, 0 for a large value (after 0x2710 ticks) or a non-zero small one (after 0x3E8 ticks); v0 = the
// flag, as the listing leaves it in v1.
GT_FUNCTION(0x0885EA5Cu, func_0885EA5C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 handle = word(game, word(game, object) + 0x5ACu);
    if (func_088DF3CC(game, handle) != 0u) {
        return 1u;
    }
    const u64 value = func_088DA394(game, handle);
    const s32 low = signed_of(static_cast<u32>(value));
    const s32 high = signed_of(static_cast<u32>(value >> 32));
    if (high > 0 || (high == 0 && static_cast<u32>(static_cast<u32>(value)) >= 0x3A99u)) {
        func_08B2E2B8(game, 0x2710u);
        return 0u;
    }
    if (high < 0 || (high == 0 && low == 0)) {
        func_088DC718(game, handle);
        return 1u;
    }
    func_08B2E2B8(game, 0x3E8u);
    return 0u;
}

GT_FUNCTION(0x0885EBC4u, func_0885EBC4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    u32 answer = 0u;
    answer = word(game, a0);
    func_088D6FB8(game, word(game, answer + 0x5ACu), a1, a2, a3);
}

GT_FUNCTION(0x0885EBD0u, func_0885EBD0, DoubleWord, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0);
    return func_088DA4B8(game, word(game, answer + 0x5ACu));
}

GT_FUNCTION(0x0885EBDCu, func_0885EBDC, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = word(game, a0);
    return func_088DA0BC(game, word(game, answer + 0x5ACu));
}

GT_FUNCTION(0x0885EBFCu, func_0885EBFC, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = word(game, a0);
    return func_088D9D50(game, word(game, answer + 0x5ACu));
}

// func_0885EC28(self, second) -> func_088DE700(o, a1) + 8, or 0 when that is 0, with o = self->+0->+0x5AC; then
// func_088DA57C(o, second).
GT_FUNCTION(0x0885EC28u, func_0885EC28, Word, (Game &game, u32 a0, u32 second)) {
    const u32 object = word(game, word(game, a0) + 0x5ACu);
    Frame frame(game, 0x10u);
    const u32 found = func_088DE700(game, object, second);
    const u32 result = found != 0u ? found + 8u : 0u;
    func_088DA57C(game, object);
    return result;
}

// 0x0885EC98 (a0 = a holder, a1 = an argument): 0x088DA0BC(object at *a0's +0x5AC), 0x088DE700(that, a1) and, when it
// answers non-zero, 0x088A40B0(answer); the function ends in a tail call 0x088DA57C(object, a1).
GT_FUNCTION(0x0885EC98u, func_0885EC98, Void, (Game &game, u32 holder, u32 argument_value)) {
    u32 object = 0u;
    {
        Frame frame(game, 0x10u);
        object = word(game, word(game, holder) + 0x5ACu);
        func_088DA0BC(game, object);
        const u32 answer = func_088DE700(game, object, argument_value);
        if (answer != 0u) func_088A40B0(game, answer);
    }
    func_088DA57C(game, object);
}

GT_FUNCTION(0x0885EDBCu, func_0885EDBC, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 1520u);
}

GT_FUNCTION(0x0885EDC8u, func_0885EDC8, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 1524u);
}

GT_FUNCTION(0x0885EDD4u, func_0885EDD4, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 1524u);
}

GT_FUNCTION(0x0885EDE0u, func_0885EDE0, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 1528u);
}

GT_FUNCTION(0x0885EDECu, func_0885EDEC, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 1452u);
}

GT_FUNCTION(0x0885EDF8u, func_0885EDF8, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 1452u);
}

GT_FUNCTION(0x0885EE04u, Organizer_get_game_condition, Word, (Game &game, u32 self)) {
    return word(game, self) + 16264u;
}

GT_FUNCTION(0x0885EE10u, func_0885EE10, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(16264);
}

// func_0885EE1C / func_0885F838 / func_088915D4(this, ...): continue in the target with (*this) + k in place of this.
GT_FUNCTION(0x0885EE1Cu, func_0885EE1C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08894098(game, word(game, a0) + 0x3F88u, a1);
}

GT_FUNCTION(0x0885EE28u, func_0885EE28, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(16272);
}

GT_FUNCTION(0x0885EE34u, func_0885EE34, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(16272);
}

// func_0887F7BC with other constants:
GT_FUNCTION(0x0885EE40u, func_0885EE40, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08893C40(game, word(game, a0 + 0u) + 0x3F90u, a1);
}

GT_FUNCTION(0x0885EE4Cu, func_0885EE4C, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(1536);
}

GT_FUNCTION(0x0885EE64u, func_0885EE64, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(16256);
}

GT_FUNCTION(0x0885EE7Cu, func_0885EE7C, Word, (Game &game, u32 self, u32 out)) {
    {
        Frame frame(game, 0x10u);
        put(game, out, func_08892138(game, word(game, self) + 0x3F80u));
    }
    return func_088915E0(game, word(game, self) + 0x3F80u);
}

GT_FUNCTION(0x0885EEC0u, func_0885EEC0, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    return func_08891838(game, word(game, a0 + 0u) + 0x3F80u, a1, a2);
}

GT_FUNCTION(0x0885EEE0u, func_0885EEE0, Void, (Game &game, u32 a0)) {
    func_088915E8(game, word(game, a0 + 0u) + 0x3F80u);
}

GT_FUNCTION(0x0885EEECu, func_0885EEEC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08865F44(game, word(game, a0 + 0u) + 0x3F58u);
}

// func_0885EF0C(this): continue in func_08865F4C with (*this) + 0x3F58.
GT_FUNCTION(0x0885EF0Cu, func_0885EF0C, Void, (Game &game, u32 a0)) {
    func_08865F4C(game, word(game, a0) + 0x3F58u);
}

GT_FUNCTION(0x0885EF24u, func_0885EF24, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08865F60(game, word(game, a0 + 0u) + 0x3F58u);
}

GT_FUNCTION(0x0885EFE0u, func_0885EFE0, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 16280u, value);
}

GT_FUNCTION(0x0885EFECu, func_0885EFEC, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 16284u, value);
}

GT_FUNCTION(0x0885EFF8u, func_0885EFF8, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 16284u);
}

GT_FUNCTION(0x0885F068u, func_0885F068, Void, (Game &game, u32 a0, u32 a1, float f0)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0);
    put8(game, answer + 0x3FB9u, a1);
    kept_v1 = word(game, a0);
    put(game, kept_v1 + 0x3FBCu, bits_of(f0));
}

GT_FUNCTION(0x0885F07Cu, func_0885F07C, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(16320));
}

// func_0885F3AC with other constants:
GT_FUNCTION(0x0885F088u, func_0885F088, Void, (Game &game, u32 a0, u32 a1)) {
    func_0885E2C8(game, word(game, a0), a1 & 255u);
}

// func_08AC3308 with other constants:
GT_FUNCTION(0x0885F094u, func_0885F094, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return func_0885E2D4(game, word(game, self + 0x0u));
}

GT_FUNCTION(0x0885F0B0u, func_0885F0B0, Word, (Game &game, u32 self)) {
    return func_0885E2F0(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x0885F0B8u, func_0885F0B8, Word, (Game &game, u32 self)) {
    return func_0885E2F8(game);
}

GT_FUNCTION(0x0885F0C0u, func_0885F0C0, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self);
    return u8_at(game, inner + 17912u);
}

// func_088A5D30 with other constants:
GT_FUNCTION(0x0885F0CCu, func_0885F0CC, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 17912u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0885F0D8u, func_0885F0D8, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(17915);
}

GT_FUNCTION(0x0885F0F4u, func_0885F0F4, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self);
    return u8_at(game, inner + 17914u);
}

GT_FUNCTION(0x0885F100u, func_0885F100, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 17914u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0885F10Cu, func_0885F10C, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 17932u);
}

GT_FUNCTION(0x0885F118u, func_0885F118, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 17932u, value);
    return word(game, self);
}

GT_FUNCTION(0x0885F124u, func_0885F124, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 17936u);
}

GT_FUNCTION(0x0885F130u, func_0885F130, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 17936u, value);
    return word(game, self);
}

GT_FUNCTION(0x0885F13Cu, func_0885F13C, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 17940u);
}

GT_FUNCTION(0x0885F148u, func_0885F148, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 17940u, value);
    return word(game, self);
}

GT_FUNCTION(0x0885F154u, func_0885F154, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self);
    return u8_at(game, inner + 17944u);
}

GT_FUNCTION(0x0885F160u, func_0885F160, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 17944u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0885F16Cu, func_0885F16C, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(17948));
}

GT_FUNCTION(0x0885F178u, func_0885F178, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 17948u, value);
    return word(game, self);
}

GT_FUNCTION(0x0885F184u, func_0885F184, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self);
    return u8_at(game, inner + 17952u);
}

GT_FUNCTION(0x0885F190u, func_0885F190, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 17952u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0885F19Cu, func_0885F19C, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(17956));
}

GT_FUNCTION(0x0885F1A8u, func_0885F1A8, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 17956u, value);
    return word(game, self);
}

GT_FUNCTION(0x0885F1B4u, func_0885F1B4, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self);
    return u8_at(game, inner + 17960u);
}

GT_FUNCTION(0x0885F1C0u, func_0885F1C0, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 17960u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0885F1CCu, func_0885F1CC, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(17964));
}

GT_FUNCTION(0x0885F1D8u, func_0885F1D8, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 17964u, value);
    return word(game, self);
}

GT_FUNCTION(0x0885F1E4u, func_0885F1E4, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(17968));
}

// 0x0885F1F0 (a0 = outer object, f12 = value): the value goes to +0x4630 of the word at +0 before the call (swc1 in the
// jal delay slot) and to +8 of the callee's answer after it; f20 only holds it across the call and is restored.
GT_FUNCTION(0x0885F1F0u, func_0885F1F0, Word, (Game &game, u32 a0, float value)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, a0);
    put_float(game, object + 0x4630u, value);
    const u32 found = func_0885F0B8(game, a0);
    put_float(game, found + 8u, value);
    return found;
}

GT_FUNCTION(0x0885F220u, func_0885F220, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(17972));
}

// 0x0885F22C (a0 = holder, f12 = a value): the word at +0 of a0 is the object; f12 is stored at its +0x4634 (in the
// `bc1t` delay slot, so always) and f20 is 0 when f12 is negative, 4.0 (0x4080) when it is above 1.0, and f12 * 4.0
// otherwise (`bc1fl` is a branch-if-false *likely*: its delay slot runs only when it branches, i.e. when
// !(1.0 < f12)). 0x0885F0B8(holder) then gets f20 + 1.0 at +0x18. v0 = that call's result; f20 is the caller's again.
GT_FUNCTION(0x0885F22Cu, func_0885F22C, Word, (Game &game, u32 holder, float value)) {
    float kept_f0 = 0.0f;
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    put_float(game, object + 0x4634u, value);
    float scaled = 0.0f;
    if (!(value < 0.0f)) {
        if (1.0f < value) {
            scaled = 4.0f;
        } else {
            scaled = hot::psp_mul(value, 4.0f);
        }
    }
    const u32 result = func_0885F0B8(game, holder);
    kept_f0 = scaled + 1.0f;
    put_float(game, result + 0x18u, kept_f0);
    return result;
}

GT_FUNCTION(0x0885F294u, func_0885F294, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(17976));
}

GT_FUNCTION(0x0885F2A0u, func_0885F2A0, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 17976u, value);
    return word(game, self);
}

GT_FUNCTION(0x0885F2ACu, func_0885F2AC, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self);
    return u8_at(game, inner + 17980u);
}

GT_FUNCTION(0x0885F2B8u, func_0885F2B8, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 17980u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0885F2C4u, func_0885F2C4, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(17984));
}

GT_FUNCTION(0x0885F2D0u, func_0885F2D0, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(17988));
}

// Stores two floats in the inner object, reloading its pointer between.
GT_FUNCTION(0x0885F2DCu, func_0885F2DC, Void, (Game &game, u32 object, float f0, float f1)) {
    const u32 first = word(game, object);
    put_float(game, first + 0x4640u, f0);
    const u32 second = word(game, object);
    put_float(game, second + 0x4644u, f1);
}

// func_08955380 with other constants:
GT_FUNCTION(0x0885F2F0u, func_0885F2F0, Word, (Game &game, u32 a0)) {
    return u8_at(game, word(game, a0 + 0x0u) + 0x4650u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0885F300u, func_0885F300, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 18000u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0885F30Cu, func_0885F30C, Word, (Game &game, u32 a0)) {
    return u8_at(game, word(game, a0 + 0x0u) + 0x4651u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0885F31Cu, func_0885F31C, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 18001u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0885F328u, func_0885F328, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self);
    return u8_at(game, inner + 18002u);
}

GT_FUNCTION(0x0885F334u, func_0885F334, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 18002u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0885F340u, func_0885F340, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self);
    return u8_at(game, inner + 18003u);
}

GT_FUNCTION(0x0885F34Cu, func_0885F34C, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 18003u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0885F358u, func_0885F358, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self);
    return u8_at(game, inner + 18004u);
}

GT_FUNCTION(0x0885F364u, func_0885F364, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 18004u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0885F370u, func_0885F370, Void, (Game &game, u32 self)) {
    func_08866FA8(game);
}

GT_FUNCTION(0x0885F378u, func_0885F378, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(16348);
}

GT_FUNCTION(0x0885F384u, func_0885F384, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(16356);
}

// 0x0885F390 (a0 = outer object): v0 = func_08866970(the word at +0).
GT_FUNCTION(0x0885F390u, func_0885F390, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08866970(game, word(game, a0));
}

// func_0885F3AC(this, v): func_08866978(the object +0x0, the byte v) (tail call).
GT_FUNCTION(0x0885F3ACu, func_0885F3AC, Void, (Game &game, u32 a0, u32 a1)) {
    func_08866978(game, word(game, a0), a1 & 255u);
}

GT_FUNCTION(0x0885F3B8u, func_0885F3B8, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    func_08866980(game, word(game, self + 0x00000000u), a1, a2, a3, a4, a5);
}

// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
GT_FUNCTION(0x0885F3C0u, func_0885F3C0, Void, (Game &game, u32 a0)) {
    func_0896275C(game, a0 + 17596u);
}

GT_FUNCTION(0x0885F3C8u, func_0885F3C8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_0885F3C0(game, word(game, self));
    }
    const u32 child = word(game, self);
    func_088D8B20(game, word(game, child + 0x5ACu), child + 0x44BCu);
}

// func_0889DE18 with other constants:
GT_FUNCTION(0x0885F3FCu, func_0885F3FC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_0896275C(game, self + 17672u);
    }
    func_0890EFC0(game, self + 17688u);
}

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw a0, 0x4(a0)
// 0x0885F428: j 0x0885F3FC; lw a0, 0x0(a0)
GT_FUNCTION(0x0885F428u, func_0885F428, Void, (Game &game, u32 a0)) {
    func_0885F3FC(game, word(game, a0 + 0x0u));
}

// 0x0885F43C (a0 = a holder): re-enters 0x0885F430 with a0 = *a0 (an 8-byte entry, see the header).
GT_FUNCTION(0x0885F43Cu, func_0885F43C, Void, (Game &game, u32 a0, u32 a1)) {
    func_0885F430(game, word(game, a0), a1);
}

// Stores.
GT_FUNCTION(0x0885F460u, func_0885F460, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0); result = answer;
    put8(game, answer + 0x5AAu, 0u);
    return result;
}

// 0x0885F46C (a0 = a holder of an object): when the byte +0x5AA of the object is set 0x08893664(object + 0x600) runs and v0 = 1. Otherwise
// the object at +0x5AC is asked 0x088D7158(that, 1) (its answer is the result) and, after 0x08893664(object + 0x600), 0x08B1C47C and
// 0x08889CF0(object + 0x4584), 0x088DA0BC(that) is polled up to 50 times with 0x08B2E2B8(10000) between; then 0x08917AB0(object + 0x5CC) and
// 0x088DA0BC is polled with 0x08B2E2B8(100000) between until it answers zero.
GT_FUNCTION(0x0885F46Cu, func_0885F46C, Word, (Game &game, u32 holder)) {
    Frame frame(game, 0x20u);
    u32 object = word(game, holder);
    if (u8_at(game, object + 0x5AAu) != 0u) {
        func_08893664(game, object + 0x600u);
        return 1u;
    }
    const u32 worker = word(game, object + 0x5ACu);
    const u32 answer = func_088D7158(game, worker, 1u);
    func_08893664(game, word(game, holder) + 0x600u);
    func_08B1C47C(game);
    func_08889CF0(game, word(game, holder) + 0x4584u);
    for (u32 left = 0x32u; left != 0u;) {
        const u32 busy = func_088DA0BC(game, worker);
        --left;
        if (busy == 0u) break;
        func_08B2E2B8(game, 0x2710u);
    }
    func_08917AB0(game, word(game, holder) + 0x5CCu);
    while (func_088DA0BC(game, worker) != 0u) func_08B2E2B8(game, 0x10000u | 0x86A0u);
    return answer;
}

// 0x0885F550 (a0 = a holder): clears two fields of the object at *a0 (running 0x0885F46C first when the byte at +0x3FDB is
// set); when the byte at +0x26 of the object at +0x5AC is zero the function ends (v0 = 0). Otherwise each of the eight 0x18-byte
// slots at +0x3E90 counts into one of three halfword counters, depending on its signed byte at +8 and the answer of 0x088DB118;
// the tail call is 0x088D4D24 with the word at +0x7C of the object at +0x3F50.
GT_FUNCTION(0x0885F550u, func_0885F550, Word, (Game &game, u32 self)) {
    u32 next_a0 = 0u;
    {
        Frame frame(game, 0x20u);
        if (u8_at(game, word(game, self) + 0x3FDBu) != 0u) func_0885F46C(game, self);
        put(game, word(game, word(game, self) + 0x5B8u) + 0x34u, 0u);
        put(game, word(game, self) + 0x3FD4u, 0u);
        const u32 scope = word(game, word(game, self) + 0x5ACu);
        const u32 enabled = u8_at(game, scope + 0x26u);
        if (enabled == 0u) {
            return 0u;
        }
        for (u32 index = 0u; index != 8u; ++index) {
            const u32 slot = word(game, self) + 0x3E90u + index * 0x18u;
            const u32 kind = static_cast<u32>(static_cast<s8>(u8_at(game, slot + 8u)));
            put8(game, slot + 9u, 0xFFu);
            if (kind == 0xFFFFFFFFu) {
                put16(game, slot + 0xAu, static_cast<u32>(static_cast<s16>(u16_at(game, slot + 0xAu))) + 1u);
            } else {
                put16(game, slot + 0x12u, u16_at(game, slot + 0x12u) + 1u);
                const u32 answer = static_cast<u32>(static_cast<s8>(func_088DB118(game, scope, kind)));
                put8(game, slot + 9u, answer);
                if (answer == 0u) put16(game, slot + 0x10u, u16_at(game, slot + 0x10u) + 1u);
            }
        }
        next_a0 = word(game, word(game, word(game, self) + 0x3F50u) + 0x7Cu);
    }
    return func_088D4D24(game, next_a0);
}

// 0x0885F77C (a0 = table, a1 = index): 1 when the entry at table + index*0x50 + 0x4120 is unused (its +0x18 byte clear),
// otherwise up to two signed child indices are followed through the +0x4138 byte of each child entry and an unused child
// again answers 1; 0 when both children are in use.
GT_FUNCTION(0x0885F77Cu, func_0885F77C, Word, (Game &game, u32 base, u32 index)) {
    const u32 entry = base + (index << 4) + (index << 6) + 0x4120u;  // index * 0x50, as the original's two shifts
    if (u8_at(game, entry + 0x18u) == 0u) {
        return 1u;
    }
    u32 cursor = entry;
    u32 child = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (entry + 4u)))));
    for (u32 i = 0u; i < 2u; ++i) {
        ++cursor;
        const u32 node = base + (child << 4) + (child << 6);
        if (static_cast<s32>(child) != -1 && u8_at(game, node + 0x4138u) == 0u) {
            return 1u;
        }
        child = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (cursor + 4u)))));
    }
    return 0u;
}

// 0x0885F7F0: v0 = func_0885F77C(the word at +0), the same load in the jal delay slot.
GT_FUNCTION(0x0885F7F0u, func_0885F7F0, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0885F77C(game, word(game, a0), a1);
}

GT_FUNCTION(0x0885F80Cu, func_0885F80C, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = word(game, a0);
    return func_088D75E0(game, word(game, answer + 0x5ACu), a1);
}

GT_FUNCTION(0x0885F82Cu, func_0885F82C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08917E70(game, word(game, a0 + 0u) + 0x5CCu, a1, a2);
}

GT_FUNCTION(0x0885F838u, func_0885F838, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_08917E80(game, word(game, a0) + 0x5CCu, a1, a2, a3);
}

// 0x0885FC4C (a0 = a holder): runs three calls on the object it holds -- 0x08866918 on the object, then 0x088D6E58 and
// 0x088D5EAC on the word at the object's +0x5AC (the second with +4) -- and ends in a tail call 0x088F27F8(object + 0x45A4,
// result of the third call).
GT_FUNCTION(0x0885FC4Cu, Organizer_enter_course, Void, (Game &game, u32 holder)) {
    u32 member = 0u;
    u32 argument_value = 0u;
    {
        Frame frame(game, 0x10u);
        func_08866918(game);
        const u32 object = word(game, holder);
        func_088D6E58(game, word(game, object + 0x5ACu));
        const u32 again = word(game, holder);
        member = again + 0x45A4u;
        argument_value = func_088D5EAC(game, word(game, again + 0x5ACu) + 4u);
    }
    func_088F27F8(game, member, argument_value);
}

// 0x0885FCA4 (a0 = a holder): the object at the holder's word + 0x5AC is set up by func_088D6AD0, then at most 0x1C2
// rounds wait for it: func_088D6B38 answers 1 (return 1), func_08B1A844 answers non-zero (return 0), the poll
// func_088D4C9C on its block at +4 non-zero with its byte at +0x5BC zero returns 0, and func_08B2E2B8(0x186A0)
// ends each round. A loop that runs out answers 0.
GT_FUNCTION(0x0885FCA4u, func_0885FCA4, Word, (Game &game, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, word(game, holder) + 0x5ACu);
    func_088D6AD0(game, object);
    u32 rounds = 0u;
    for (;;) {
        ++rounds;  // the delay slot of the call below
        if (func_088D6B38(game, object) != 0u) {
            return 1u;
        }
        if (func_08B1A844(game) != 0u) {
            return 0u;
        }
        const u32 owner = word(game, word(game, holder) + 0x5ACu);
        if (RaceParameter_online_on(game, owner + 4u) != 0u) {
            const u32 field = word(game, word(game, holder) + 0x5ACu);
            if (u8_at(game, field + 0x5BCu) == 0u) {
                return 0u;
            }
        }
        func_08B2E2B8(game, 0x186A0u);
        if (rounds == 0x1C2u) {
            return 0u;
        }
    }
}

// 0x0885FD54 (a0 = self, a2 = third, a3 = fourth): sets the flag byte at +0x3FDB of the object at word(a0), takes the handle
// at that object's +0x5AC, waits the two conditions out (0x0885EBDC, then 0x088D6E9C and 0x0885E9B8, sleeping 0x3E80 with
// 0x08B2E2B8), then hands the handle+4 with a2/a3 and t0 = 0 to 0x088D5ED0 and finishes it with 0x088DE9CC/0x088D9FB4/0x088D8154.
// v0 = 1.
GT_FUNCTION(0x0885FD54u, func_0885FD54, Word, (Game &game, u32 self, u32, u32 third, u32 fourth)) {
    Frame frame(game, 0x20u);
    const u32 owner = word(game, self);
    const u32 handle = word(game, owner + 0x5ACu);
    put8(game, owner + 0x3FDBu, 1u);
    func_088D7158(game, handle, 0u);
    while (func_0885EBDC(game, self) != 0u) func_08B2E2B8(game, 0x3E80u);
    func_088D6E9C(game, handle);
    while (func_0885E9B8(game, self) != 0u) func_08B2E2B8(game, 0x3E80u);
    func_08B1C47C(game);
    func_088D5ED0(game, handle + 4u, 0u, third, fourth, 0u);
    if (func_088DE9CC(game, handle) != 0u) func_088D9FB4(game, handle, handle + 4u);
    func_088D8154(game, handle);
    return 1u;
}

// 0x0885FE4C (a0 = object, a1 = a byte): with the byte clear, drains the queue at word(word(a0) + 0x5AC):
// 0x088D6E58(queue), then per round 0x088D9E58(queue); a non-zero answer goes to 0x088D78EC(queue, queue+4, 0),
// and while 0x0885EBDC(a0) stays 0 the round is deferred with 0x08B2E2B8(0x3E80) (answer 1). A zero answer
// retries the round after 0x08B1A844(queue) / 0x08B2E2B8(queue). A set byte answers 0. Always 0x088DB974(queue),
// a zero byte at word(a0) + 0x3FDB, and v0 = the answer.
GT_FUNCTION(0x0885FE4Cu, func_0885FE4C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x10u);
    const u32 control = word(game, word(game, self) + 0x5ACu);
    const u32 queue = control + 4u;
    u32 result = 0u;
    if (flag == 0u) {
        func_088D6E58(game, control);
        for (;;) {
            if (func_088D9E58(game, control) != 0u) {
                if (func_088D78EC(game, control, queue, 0u) != 0u) {
                    for (;;) {
                        if (func_0885EBDC(game, self) != 0u) {
                            result = 1u;
                            break;
                        }
                        func_08B2E2B8(game, 0x3E80u);
                    }
                }
                break;
            }
            if (func_08B1A844(game) != 0u) break;
            func_08B2E2B8(game, 0x2710u); // 10 ms, set in the branch's delay slot
        }
    }
    func_088DB974(game, control);
    put8(game, word(game, self) + 0x3FDBu, 0);
    return result;
}

} // namespace gt::game
