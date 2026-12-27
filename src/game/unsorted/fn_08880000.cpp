// Functions from 08880000 on, in address order.
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// a0 = the object (whose word at +0x74 is a resource), a1 / a2 = two arguments for the builders. Two probes refuse the
// call (their non-zero answer is returned). Otherwise a local holder is set up (0x08AC26D4), the word at self+0x38 is
// fetched and the tag of a2 selects a builder: MVAR walks it through 0x088852B4, SLOD / TWLM through the string
// helpers, ANIM sets bits 5..7 of a stack word and (when the fetched object is live) builds with it, and anything
// else builds nothing. Every temporary is destroyed (0x08AC26DC).
GT_FUNCTION(0x088800F4u, func_088800F4, Void, (Game &game, u32 self, u32 argument1, u32 argument2)) {
    Frame frame(game, 0x80u);
    if (func_08870A38(game, word(game, self + 0x74u) + 0x3Cu, argument1, argument2) != 0u) return;
    if (func_08884788(game, word(game, self + 0x74u) + 0x28u, argument1, argument2) != 0u) return;
    const u32 holder = frame.at(0x14u);
    func_08AC26D4(game, holder, 0u);
    const u32 fetched = func_0886A9A0(game, self, 5u);
    const u32 live = func_08BA4A78(game, fetched);
    const u32 tag = func_08AC2690(game, argument2);
    if (tag == 0x4D564152u) {
        func_08AC2730(game, frame.at(4u), argument2, 0u);
        func_08AC2964(game, frame.at(4u), frame.at(0x18u), 0u);
        func_08AC26DC(game);
        func_088852B4(game, word(game, self + 0x74u) + 4u, word(game, frame.at(0x18u)));
    } else if (tag > 0x4D564152u) {
        if (tag == 0x534C4F44u) {
            func_08AC2730(game, frame.at(0xCu), argument2, 0u);
            func_08AC2910(game, frame.at(0xCu), frame.at(0u), 0u);
            func_08AC26DC(game);
            func_08AC2730(game, frame.at(8u), argument2, 1u);
            func_08AC2964(game, frame.at(8u), frame.at(0x18u), 0u);
            func_08AC26DC(game);
            const u32 has_value = u8_at(game, frame.at(0u));
            const u32 stored = word(game, frame.at(0x18u));
            const u32 argument = has_value != 0u ? stored : 0xFFFFFFFFu;
            func_088852DC(game, word(game, self + 0x74u) + 4u, argument);
        } else if (tag == 0x54574C4Du) {
            func_08AC2730(game, frame.at(0x10u), argument2, 0u);
            func_08AC2910(game, frame.at(0x10u), frame.at(0u), 1u);
            func_08AC26DC(game);
            func_08885288(game, word(game, self + 0x74u) + 4u, u8_at(game, frame.at(0u)));
        }
    } else if (tag == 0x414E494Du) {
        if (live != 0u) {
            const u32 object = frame.at(0x1Cu);
            put(game, object, (word(game, object) & ~0xE0u) | 0x20u);
            func_0886F854(game);
            func_0886F894(game);
        }
    }
    func_08AC26DC(game);
}

// 08880330: object setup: vtable stores, a 0x78-byte sub-object at +0x70 and +0x74, one-time init of 0x08D75E10, then
// four 0886AAA4 registrations and a tail call into 0886AAA4 for the last one. The sub-object is read back from +0x74 before each.
GT_FUNCTION(0x08880330u, func_08880330, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    u32 sub;
    {
        Frame frame(game, 0x20u);
        func_0886AD04(game, self, a1, a2);
        put(game, self, 0x08CC11C8u);
        put(game, self + 0x70u, 0x08CC1204u);
        const u32 block = static_cast<u32>(func_08B62344(game, 0x78u));
        func_08886A60(game, block + 0x4u);
        func_0886FA58(game, block + 0x14u);
        func_08884AC8(game, block + 0x28u);
        func_088710DC(game, block + 0x3Cu);
        func_0886FC04(game, block + 0x50u);
        func_0886FDB0(game, block + 0x64u);
        func_0886F8BC(game);
        put(game, self + 0x74u, block);
        const u32 flag = 0x08D75E08u;
        const u32 slot = 0x08D75E10u;
        if (s8_at(game, flag) == 0) {
            if (static_cast<u32>(func_08B6441C(game, flag)) != 0u) {
                put(game, slot, 0x08CC1270u);
                func_08B64494(game, flag);
            }
        }
        const u32 first = word(game, self + 0x74u);
        put(game, self + 0x78u, slot);
        func_0886AAA4(game, self, first + 0x4u);
        func_0886AAA4(game, self, word(game, self + 0x74u) + 0x14u);
        func_0886AAA4(game, self, word(game, self + 0x74u) + 0x28u);
        sub = word(game, self + 0x74u) + 0x3Cu;
    }
    func_0886AAA4(game, self, sub);
}

// func_08918AEC with other constants:
GT_FUNCTION(0x08880738u, func_08880738, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 48u);
    if (member == 0u) return 0u;
    return func_088FBBFC(game);
}

GT_FUNCTION(0x08880758u, func_08880758, Word, (Game &game, u32 self)) {
    return func_08880738(game, word(game, self + 0x0000000Cu));
}

GT_FUNCTION(0x0888119Cu, func_0888119C, Word, (Game &game, u32 a0, float f0)) {
    return func_08880D70(game, word(game, a0 + 0xCu), word(game, a0 + 8u), f0);
}

// func_088811F8 with other constants:
GT_FUNCTION(0x088811A8u, func_088811A8, Word, (Game &game, u32 self)) {
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x38u, word(game, self + 0x38u) & ~3u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x20u, 0x08CC13C0u);
    for (const u32 offset : {0x0u, 0x4u, 0x8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u}) put(game, self + offset, 0u);
    return 0x08CC13C0u;
}

GT_FUNCTION(0x088811F8u, func_088811F8, Void, (Game &game, u32 self)) {
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x38u, word(game, self + 0x38u) & ~3u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x20u, 0x08CC13C0u);
    for (const u32 offset : {0x0u, 0x4u, 0x8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u}) put(game, self + offset, 0u);
}

// Constructor: vtable 0x08CC12A0u at +0; a member of 0x40u bytes from 0x08B62344, built by 0x088811F8u, at +0xCu.
// Its function-local static at 0x08D75E20u (guard byte 0x08D75E18u; first use: 0x08B6441C takes the guard, then vtable 0x08CC1378u and 0x08B64494 releases it)
// is stored at +0xCu+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08881248u, func_08881248, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_0887E1E0(game, self);
    }
    put(game, self, 0x08CC12A0u);
    const u32 member = static_cast<u32>(func_08B62344(game, 0x40u));
    func_088811F8(game, member);
    put(game, self + 0xCu, member);
    const u32 handle = self + 0xCu;
    const u32 guard = 0x08D75E18u;
    const u32 object = 0x08D75E20u;
    const u32 flag = static_cast<u32>(s8_at(game, guard));
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(func_08B6441C(game, guard));
        if (acquired != 0u) {
            put(game, object, 0x08CC1378u);
            func_08B64494(game, guard);
        }
    }
    put(game, handle + 4u, object);
}

// Drives `target` with the context object `context`. When flag bit 1 of the driven object is set, it is cleared (unless one of two
// checks says to stop). Then a scale is measured, a callback block is built on the stack for the device, and its counted objects are released.
GT_FUNCTION(0x088813A8u, func_088813A8, Void, (Game &game, u32 context, u32 target)) {
    Frame frame(game, 0xC0u);
    const u32 object = word(game, context + 0x0Cu);
    const u32 inner = word(game, context + 0x08u);
    if ((word(game, object + 0x38u) & 2u) != 0u) {
        if (func_0886B120(game, inner) != 0u) return;
        if (func_0886BAEC(game, inner) != 0u) return;
        put(game, object + 0x38u, word(game, object + 0x38u) & ~2u);
    }

    float scale = call_virtual(game, target, 0x1Cu, {target}).f0;
    scale = psp_mul(scale, func_0886B0F8(game, word(game, context + 0x08u)));
    const u32 device = word(game, word(game, context + 0x0Cu) + 0x30u);
    if (device == 0u) return;
    if (func_088FC080(game, device) == 0u) return;

    // The callback block: func_08B8ED84 builds it at sp + 4 and the fields below overwrite what it left.
    for (u32 offset = 0x14u; offset <= 0x2Cu; offset += 4u) put(game, frame.at(offset), 0u);
    for (u32 offset = 0x58u; offset <= 0x80u; offset += 4u) put(game, frame.at(offset), 0u);
    func_08B8ED84(game, frame.at(0x04u));
    const u32 owner = word(game, context + 0x0Cu);
    put(game, frame.at(0x30u), frame.at(0x14u));
    put(game, frame.at(0x34u), frame.at(0x58u));
    put(game, frame.at(0x38u), frame.at(0x04u));
    put_float(game, frame.at(0x4Cu), scale);
    for (u32 offset = 0x3Cu; offset <= 0x48u; offset += 4u) put(game, frame.at(offset), 0u);
    put(game, frame.at(0x50u), 0u);
    put8(game, frame.at(0x54u), 0u);
    put8(game, frame.at(0x55u), 0u);
    const u32 receiver = word(game, owner + 0x30u);
    call_virtual(game, receiver, 8u, {receiver, frame.at(0x30u), owner + 0x20u});

    release_block(game, word(game, frame.at(0x10u)));
    release_block(game, word(game, frame.at(0x08u)));
    func_08B8FE44(game, word(game, frame.at(0x78u)), word(game, frame.at(0x7Cu)), frame.at(0x01u));
    const u32 second_list = word(game, frame.at(0x78u));
    if (second_list != 0u) gt_libc_free(game, second_list);
    release_block(game, word(game, frame.at(0x74u)));
    release_block(game, word(game, frame.at(0x6Cu)));
    release_block(game, word(game, frame.at(0x64u)));
    release_block(game, word(game, frame.at(0x5Cu)));
    release_block(game, word(game, frame.at(0x2Cu)));
    release_block(game, word(game, frame.at(0x24u)));
    func_08B8FE44(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)), frame.at(0x00u));
    const u32 first_list = word(game, frame.at(0x14u));
    if (first_list != 0u) gt_libc_free(game, first_list);
}

// 0x0888195C (a0 = needle): walks the 8-byte table at 0x08C898D0 (key at +8k, value at +4+8k), calling 0x08B7B8C4(needle)
// with each key; the matching entry's value comes back, or -1 when the table has none.
GT_FUNCTION(0x0888195Cu, func_0888195C, Word, (Game &game, u32 needle)) {
    Frame frame(game, 0x10u);
    u32 key = word(game, 0x08C898D0u);
    u32 pair_value = 0x08C898D8u;
    while (key != 0u) {
        if (static_cast<u32>(func_08B7B8C4(game, needle, key)) == 0u) {
            return word(game, pair_value - 4u);
        }
        key = word(game, pair_value);
        pair_value += 8u;
    }
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08881A4Cu, func_08881A4C, Void, (Game &)) {
}

GT_FUNCTION(0x08881A54u, func_08881A54, Word, (Game &)) {
    return 0u;
}

// func_XXXXXXXX (float_setter1): see float_setter1 (offset).
GT_FUNCTION(0x08881A5Cu, func_08881A5C, Void, (Game &game, u32 a0, float f0)) {
    const u32 pointer = word(game, a0 + 0xCu);
    put(game, pointer + 0x000016E8u, std::bit_cast<u32>(f0));
}

// func_08881A68(self, index, obj): c = self[0xC] (a table of words): the object c[index + 0x10] (word index * 4 + 0x40) gets its virtual slot 0x2C and the entry is cleared, v0 = c + 4 * index. Without obj that ends it (v0 = index < 2). Otherwise (index below 2) the entry becomes obj's slot 0x18 (obj); an empty entry ends it. Index 0: the entry e gets e's slot 8 (e, func_0887BD94(6)), then the slot 0xC of the entry (e, 0x08CA052C, 0x8000FF00) and its slot 0x18 (e, 0x08BA5190);
// index 1 reads the entry self[0xC][0x44] instead: its slot 8 (e, func_0887BD94(0xF)) and its slot 0x18 (e, 0x08BA5198). Then the entry's slot 0x14 (entry, self) and the tail call of its slot 0x28 (entry).
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08881A68u, func_08881A68, Word, (Game &game, u32 self, u32 index, u32 obj)) {
    u32 result = 0u;
    const Frame original_frame(game, 0x20u);
    const u32 offset = index << 2u;
    u32 table = word(game, self + 0xCu);
    u32 entry = word(game, table + offset + 0x40u);
    if (entry != 0u) {
        call_slot(game, entry, 0x2Cu, {entry});
        table = word(game, self + 0xCu);
        put(game, table + offset + 0x40u, 0u);
    }
    if (obj == 0u) {
        low_word_before(game, index < 2u ? 1u : 0u); return index < 2u ? 1u : 0u;  // the sltiu in the delay slot of the beqz
    }
    if (index < 2u) {
        const u32 target_table = word(game, self + 0xCu);  // read before the call (the jalr delay slot adds the offset)
        const u32 made = call_pointer(game, word(game, word(game, obj) + 0x18u), {obj}).v0;
        put(game, target_table + offset + 0x40u, made);
    }
    table = word(game, self + 0xCu);
    result = table + offset;
    if (word(game, table + offset + 0x40u) == 0u) return result;
    if (index == 0u) {
        const u32 e = word(game, table + 0x40u);
        const u32 handler = word(game, word(game, e) + 8u);
        const u32 made = func_0887BD94(game, 6u);
        call_address(game, handler, {e, made});
        const u32 second = word(game, word(game, self + 0xCu) + 0x40u);
        call_pointer(game, word(game, word(game, second) + 0xCu), {second, 0x08CA052Cu, 0x8000FF00u});
        const u32 third = word(game, word(game, self + 0xCu) + 0x40u);
        call_pointer(game, word(game, word(game, third) + 0x18u), {third, 0x08BA5190u});
    } else if (index == 1u) {
        const u32 e = word(game, table + 0x44u);
        const u32 handler = word(game, word(game, e) + 8u);
        const u32 made = func_0887BD94(game, 0xFu);
        call_address(game, handler, {e, made});
        const u32 second = word(game, word(game, self + 0xCu) + 0x44u);
        call_pointer(game, word(game, word(game, second) + 0x18u), {second, 0x08BA5198u});
    }
    const u32 current = word(game, word(game, self + 0xCu) + offset + 0x40u);
    call_address(game, word(game, word(game, current) + 0x14u), {current, self});
    const u32 slots = word(game, self + 0xCu) + offset;
    const u32 last = word(game, slots + 0x40u);
    low_word_before(game, slots);
    return call_address(game, word(game, word(game, last) + 0x28u), {last}).v0;
}

// 0x08881CA4: v0 = 0; inner = [a0+0xC]; when [inner+0x16F0] < 0 return 0. Else obj = 0x0886B08C([a0+8]) and tail-call
// the slot at +0x34 of obj's vtable with (obj, [inner+0x16F0]).
GT_FUNCTION(0x08881CA4u, func_08881CA4, Word, (Game &game, u32 self)) {
    u32 obj;
    u32 target;
    u32 argument_value;
    {
        Frame frame(game, 0x10u);
        const u32 inner = word(game, self + 0xCu);
        if (static_cast<s32>(word(game, inner + 0x16F0u)) < 0) return 0u;
        obj = func_0886B08C(game, word(game, self + 0x8u));
        target = word(game, word(game, obj) + 0x34u);
        argument_value = word(game, word(game, self + 0xCu) + 0x16F0u);
    }
    return call_pointer(game, target, {obj, argument_value}).v0;
}

GT_FUNCTION(0x08881D04u, func_08881D04, Void, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self + 12u);
    put_float(game, inner + 5860u, value);
}

// Sets bit 0 of the flags word.
GT_FUNCTION(0x08881D10u, func_08881D10, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 owner = word(game, a0 + 0xCu);
    const u32 flags = (word(game, owner + 0x16ECu) & ~1u) | (a1 & 1u);
    put(game, owner + 0x16ECu, flags);
    return flags;
}

GT_FUNCTION(0x08881D28u, func_08881D28, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0xCu);
    const u32 next_a1 = a1 & (0xFFu);
    answer = ((word(game, kept_v1 + 0x16ECu) & ~(1u << 1u)) | (((next_a1) & 1u) << 1u));
    put(game, kept_v1 + 0x16ECu, answer);
}

GT_FUNCTION(0x08881D40u, func_08881D40, Void, (Game &game, u32 self, u32 index, u32 a2)) {
    const u32 value = a2 & 0xFFu;
    if (index < 4u) {
        put8(game, word(game, self + 0xCu) + index * 184u + 0xDC4u, value);
        const u32 state = word(game, self + 0xCu);
        const u32 flags = word(game, state + 0x16E0u) | 0x20u;
        put(game, state + 0x16E0u, flags);
    }
}

// Sets or clears flag bit 7 of the owned object; when set, also resets two factors to 1.
GT_FUNCTION(0x08881DC4u, func_08881DC4, Void, (Game &game, u32 self, u32 a1)) {
    const u32 enable = a1 & 0xFFu;
    u32 target = word(game, self + 0xCu);
    put(game, target + 0x16E0u, word(game, target + 0x16E0u) & ~0x80u);
    if (enable != 0u) {
        const u32 again = word(game, self + 0xCu);
        put(game, again + 0x16E0u, word(game, again + 0x16E0u) | 0x80u);
        put_float(game, word(game, self + 0xCu) + 0xC6Cu, 1.0f);
        target = word(game, self + 0xCu);
        put_float(game, target + 0xC70u, 1.0f);
    }
}

// func_08881F18(this, other): when func_088819D0(this[3], this[2]) answers non-zero, the byte this[1][8] is set, e = func_0886A9A0(this[1], 3) is non-null (the record at e + 0xC) with bit 3 of its word [1] set
// and other's virtual slot 0x24 answers a non-zero q: the tail call func_08881E10(this[3], q, bit 2 of record[1]). Every other path answers 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): every early exit (func_088819D0 answering 0, the byte this[1][8] clear, no record from func_0886A9A0, bit 3 clear, slot 0x24 answering 0), each an epilogue with v0 = 0. The compared cases all take the tail call.
GT_FUNCTION(0x08881F18u, func_08881F18, Void, (Game &game, u32 self, u32 other)) {
    u32 answer = 0u;
    u32 query, record_word;
    {
        Frame frame(game, 0x10u);
        if (func_088819D0(game, word(game, self + 0xCu), word(game, self + 8u)) == 0u) return;
        const u32 target = word(game, self + 4u);
        const u32 flag = u8_at(game, target + 0x20u);
        if (flag == 0u) return;
        const u32 found = func_0886A9A0(game, target, 3u);
        if (found == 0u) return;
        const u32 record = found + 0xCu;
        low_word_before(game, (word(game, record + 4u) >> 3) & 1u); answer = (word(game, record + 4u) >> 3) & 1u;
        if (answer == 0u) return;
        query = call_pointer(game, word(game, word(game, other) + 0x24u), {other}).v0;
        if (query == 0u) return;
        record_word = word(game, record + 4u);
    }
    func_08881E10(game, word(game, self + 0xCu), query, (record_word >> 2) & 1u);
}

// (state, context, holder): fills the holder's free 38-byte record at state+0x1710 with an id per name of the table at 0x08C8994C,
// then applies each non-negative id of the first record: entry 0 goes to 0x08B4E9D4(context), 1 and 2 set state+0x16E4, 2..5 set angles.
GT_FUNCTION(0x08882030u, func_08882030, Void, (Game &game, u32 state, u32 context, u32 holder)) {
    Frame frame(game, 0x40u);
    // The name walk below can run past the seven names into these slots (s0-s6, ra), so it reads the caller's registers.
    const Saved saved(game, frame,
                      {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {21u, 0x34u}, {22u, 0x38u}, {31u, 0x3Cu}});
    if (holder == 0u) return;
    const u32 object = func_0886F8D4(game);
    if (object == 0u) return;

    u32 names[7];
    for (u32 i = 0u; i < 7u; ++i) names[i] = word(game, 0x08C8994Cu + i * 4u);
    for (u32 i = 0u; i < 7u; ++i) put(game, frame.at(i * 4u), names[i]);

    const u32 kind = func_0886F8DC(game);
    const u32 ids = state + 0x1710u + kind * 38u + 0xCu;
    if (u8_at(game, ids) == 0u) {
        const u32 record = state + 0x1710u + func_0886F8DC(game) * 38u;
        if (u8_at(game, record + 0xCu) == 0u) {
            put8(game, record + 0xCu, 1u);
            u32 lookup = 0u;  // the object's slot that turns a name into an id
            if (signed_of(call_virtual(game, object, 0x40u, {object}).v0) > 0) {
                lookup = 0x54u;
            } else if (signed_of(call_virtual(game, object, 0x44u, {object}).v0) > 0) {
                lookup = 0x60u;
            }
            if (lookup != 0u) {
                u32 out = record + 0xCu;
                for (u32 offset = 0u; offset != 0x48u; offset += 4u) {
                    const u32 name = word(game, frame.at(offset));
                    if (name == 0u || s8_at(game, name) == 0) break;
                    put16(game, out + 2u, call_virtual(game, object, lookup, {object, name}).v0);
                    out += 2u;
                }
            }
        }
    }

    for (u32 index = 0u; index < 7u; ++index) {
        const u32 entry = ids + 2u + index * 2u;
        const s32 id = s16_at(game, entry);
        if (id < 0) continue;
        const u32 first = call_virtual(game, object, 0x94u, {object, static_cast<u32>(id)}).v0;
        const u32 values = call_virtual(game, object, 0xC4u, {object, 0u, static_cast<u32>(s16_at(game, entry))}).v0;
        if (index >= 6u) continue;
        if (index == 0u) {
            func_08B4E9D4(game, context, first);
        } else if (index == 1u) {
            put(game, state + 0x16E4u, word(game, context + 0x30u));
        } else {
            if (index == 2u) put(game, state + 0x16E4u, word(game, values + 4u));
            const float radians_per_degree = float_of(0x3C8EFA35u);
            const u32 angles = state + index * 0x24u;
            put(game, state + 0x16E0u, word(game, state + 0x16E0u) | 8u);
            put_float(game, angles + 0x1018u, float_at(game, values) * radians_per_degree);
            const float second_angle = float_at(game, values + 4u);
            put(game, angles + 0x101Cu, 0u);
            put_float(game, angles + 0x1020u, second_angle * radians_per_degree);
        }
    }
}

// 0x088824F8 (a0 = object with a handler at +0xC, a1 = a block of four floats or 0): bit 0x10 of the handler's word 0x16E0 is set
// and the four floats go to the handler's 0xDA8 / 0xE60 / 0xF18 / 0xFD0; a null block clears the bit instead.
GT_FUNCTION(0x088824F8u, func_088824F8, Word, (Game &game, u32 self, u32 source)) {
    u32 result = 0u;
    float kept_f0 = 0.0f;
    const u32 handler = word(game, self + 0xCu);
    if (source == 0u) {
        const u32 flags = word(game, handler + 0x16E0u);
          // `ins v0, zero, 4, 1`
        put(game, handler + 0x16E0u, flags & ~0x10u);
        return flags & ~0x10u;
    }
    put(game, handler + 0x16E0u, word(game, handler + 0x16E0u) | 0x10u);
    put_float(game, word(game, self + 0xCu) + 0xDA8u, float_at(game, source));
    put_float(game, word(game, self + 0xCu) + 0xE60u, float_at(game, source + 4u));
    put_float(game, word(game, self + 0xCu) + 0xF18u, float_at(game, source + 8u));
    kept_f0 = float_at(game, source + 0xCu);
    result = word(game, self + 0xCu);
    ;  // v1 = the handler, as the third store's `lw v1, 0xC(a2)` leaves it
    put_float(game, word(game, self + 0xCu) + 0xFD0u, kept_f0);
    return result;
}

// 0x08882B20: looks a name (a2) up through a1's container (+0xC -> +0x4C), scans the found entry's list (+0x9C, count
// +0x98) for the first match (08B35FD8), then builds a 0x60-byte object with the matched entry's 3-float records
// copied into a vector, and wraps it in a 0x10-byte holder stored at a0+4. Any failure leaves a0's pair zeroed.
GT_FUNCTION(0x08882B20u, func_08882B20, Void, (Game &game, u32 out, u32 owner, u32 name)) {
    Frame frame(game, 0x70u);
    const auto zero = [&]() -> u32 {
        put(game, out, 0u);
        put(game, out + 0x4u, 0u);
        return out;
    };
    if (name == 0u || s8_at(game, name) == 0) {
        (void)(zero());
        return;
    }
    const u32 container = word(game, owner + 0xCu);
    if (word(game, container + 0x4Cu) == 0u) {
        (void)(zero());
        return;
    }
    const u32 lookup = func_0889DD64(game, word(game, container + 0x4Cu));
    if (lookup == 0u) {
        (void)(zero());
        return;
    }
    const u32 limit = word(game, lookup + 0x98u);
    if (static_cast<s32>(limit) <= 0) {
        (void)(zero());
        return;
    }
    u32 list = word(game, lookup + 0x9Cu);
    u32 index = 0u;
    u32 entry = 0u;
    for (;;) {
        entry = word(game, list);
        index += 1u;
        const u32 matched = gt_libc_strcmp(game, word(game, entry + 0x4u), name);
        list += 4u;
        if (matched == 0u) break;
        if (index == limit) {
            (void)(zero());
            return;
        }
    }
    const u32 source = word(game, owner + 0xCu);
    const u32 tmp = frame.at(0x10u);
    func_08B4B114(game, source + 0x130u, tmp, float_at(game, source + 0x140u), float_at(game, source + 0x144u), float_at(game, source + 0x148u));
    const u32 object = static_cast<u32>(func_08B62344(game, 0x60u));
    put(game, object, 0x08CC1488u);
    const u32 vector = object + 0x50u;
    func_08B4E734(game, object + 0x10u, tmp);
    put(game, object + 0x50u, 0u);
    put(game, vector + 0x4u, 0u);
    put(game, vector + 0x8u, 0u);
    const u32 count = word(game, entry + 0x8u);
    const u32 wanted = (count << 1) + count;
    const u32 end = word(game, vector + 0x4u);
    const u32 begin = word(game, object + 0x50u);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (wanted < size) {
        func_08BA51C0(game, vector, begin + (wanted << 2), end);
    } else {
        func_08BA5470(game, vector, end, wanted - size, frame.at(0x0u));
    }
    const u32 records = word(game, entry + 0x8u);
    put(game, out, object);
    if (static_cast<s32>(records) > 0) {
        u32 from = entry;
        u32 offset = 0u;
        u32 i = 0u;
        for (;;) {
            u32 data = word(game, vector);
            const float first_float = float_at(game, from + 0xCu);
            i += 1u;
            put_float(game, data + offset, first_float);
            data = word(game, vector);
            put_float(game, offset + data + 0x4u, float_at(game, from + 0x10u));
            data = word(game, vector);
            const float third = float_at(game, from + 0x14u);
            from += 0xCu;
            put_float(game, offset + data + 0x8u, third);
            if (!(static_cast<s32>(i) < static_cast<s32>(word(game, entry + 0x8u)))) break;
            offset += 0xCu;
        }
        put(game, out, object);
    }
    const u32 holder = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, holder + 0x4u, 1u);
    put(game, holder, 0x08CC14A8u);
    put(game, holder + 0x8u, 1u);
    put(game, holder + 0xCu, object);
    put(game, out + 0x4u, holder);
    func_08B8E380(game, out + 0x4u, object, object);
}

// 0x08882D4C: this->vtable = 0x08CC1460; 0x08882854(word(this + 0xC), word(this + 8)); member = word(this + 0x10); if member != 0:
// word(word(member))(member, word(this + 0xC)), then word(this + 0xC) = 0 and word(this + 0x10) = 0. Then this->vtable = 0x08CBF428.
GT_FUNCTION(0x08882D4Cu, func_08882D4C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC1460u);
    func_08882854(game, word(game, self + 0xCu), word(game, self + 8u));
    const u32 member = word(game, self + 0x10u);
    if (member != 0u) {
        call_pointer(game, word(game, word(game, member)), {member, word(game, self + 0xCu)});
        put(game, self + 0xCu, 0u);
        put(game, self + 0x10u, 0u);
    }
    put(game, self, 0x08CBF428u);
    // The asm reloads v0 with the new vtable (lui/addiu) before the epilogue on both paths.
    return 0x08CBF428u;
}

// ---------------------------------------------------------------------------------------------------
// 0x08883010 (a0 = object, a1 = out, a2 = a state selector or 0): 0x088818A0(a2) yields the selector (negative
// returns 0). The object's member comes from the pointer at self+0xC: its word +0x4C through 0x0889DD64, then that
// answer's word +0x50. A ten-arm jump table (selectors 3..12) fills the string at frame+0 with a piece of the object
// or of that member (0x08BA5174), or with one of four pieces of the object's +0x130 block (0x0888233C). Then
// 0x08B4B114(object+0x130, out, object's 0x140/0x144/0x148 floats) produces the frame's x/y/z, selector 13 adds a
// transform through 0x08B4E734 / 0x08882E34, and 0x08B4E9D4(out, frame+0x10) applies the 4x4 matrix at frame+0x10
// (identity, its last column the x/y/z and 1.0). v0 = 1.
GT_FUNCTION(0x08883010u, func_08883010, Word, (Game &game, u32 self, u32 out, u32 a2)) {
    Frame frame(game, 0x70u);
    u32 state = 0u;
    if (a2 != 0u) {
        state = func_088818A0(game, a2);
        if (signed_of(state) < 0) {
            return 0u;
        }
    }
    const u32 object = word(game, self + 0xCu);
    u32 member = 0u;
    const u32 lookup = word(game, object + 0x4Cu);
    if (lookup != 0u) {
        const u32 found = func_0889DD64(game, lookup);
        if (found != 0u) member = word(game, found + 0x50u);
    }
    // The three words of D_08C89980 (zero in this image) land at frame + 0 / + 4 / + 8.
    put(game, frame.at(0u), word(game, 0x08C89980u));
    put(game, frame.at(4u), word(game, 0x08C89980u + 4u));
    put(game, frame.at(8u), word(game, 0x08C89980u + 8u));
    switch (state) {
    case 3u: (void)func_08BA5174(game, frame.at(0u), object + 0x59Cu); break;
    case 4u: (void)func_08BA5174(game, frame.at(0u), object + 0x5E4u); break;
    case 5u: (void)func_08BA5174(game, frame.at(0u), object + 0x5C0u); break;
    case 6u: (void)func_08BA5174(game, frame.at(0u), object + 0x608u); break;
    case 7u: (void)func_0888233C(game, frame.at(0u), object + 0x130u, 0u, 1u); break;
    case 8u: (void)func_0888233C(game, frame.at(0u), object + 0x130u, 2u, 1u); break;
    case 9u: (void)func_0888233C(game, frame.at(0u), object + 0x130u, 1u, 0u); break;
    case 10u: (void)func_0888233C(game, frame.at(0u), object + 0x130u, 3u, 0u); break;
    case 11u:
        if (member != 0u) (void)func_08BA5174(game, frame.at(0u), member + 0x34u);
        break;
    case 12u:
        if (member != 0u) (void)func_08BA5174(game, frame.at(0u), member + 0xC4u);
        break;
    default: break;
    }
    const u32 position3 = object + 0x140u;
    func_08B4B114(game, object + 0x130u, out, float_at(game, position3), float_at(game, position3 + 4u), float_at(game, position3 + 8u));
    const float x = float_at(game, frame.at(0u));
    if (state == 13u) {
        func_08B4E734(game, frame.at(0x10u), out);
        func_08882E34(game, out, frame.at(0x10u), object + 0x164u);
    }
    const float y = float_at(game, frame.at(4u));
    const float z = float_at(game, frame.at(8u));
    put_float(game, frame.at(0x10u), 1.0f);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put_float(game, frame.at(0x24u), 1.0f);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x30u), 0u);
    put(game, frame.at(0x34u), 0u);
    put_float(game, frame.at(0x38u), 1.0f);
    put(game, frame.at(0x3Cu), 0u);
    put_float(game, frame.at(0x40u), x);
    put_float(game, frame.at(0x44u), y);
    put_float(game, frame.at(0x48u), z);
    put_float(game, frame.at(0x4Cu), 1.0f);
    func_08B4E9D4(game, out, frame.at(0x10u));
    return 1u;
}

// func_08883B7C(self, other): re-aims the camera record c = self[0xC] (nothing, v0 = 0, when func_088819D0(c, self[8]) answers 0 or the byte self[4][0x20] is 0). func_08883AE0(c, func_0886A9A0(self[4], 5)); o = func_0886B080(self[8]) and the virtual slot 0x28 of o (o, c[0x16F0]) answering a non-zero n gives func_0889F3A8(c + 0x130, n, 1); func_08882558(c). A matrix m at sp + 0x60 is built from func_0886A9A0(self[4], 4): func_08B4E9E0(m, func_088703AC(r)) when r is not 0, func_08B4E648(m) when it is; func_08B4E9D4(m, c). With (x, y, z) = c[0x140 .. 0x148] func_08B4B114(c + 0x130, sp + 0xA0; f12 = x, f13 = y, f14 = z), func_08882E34(sp + 0xE0, sp + 0xA0, c + 0x164), func_08B4E9D4(sp + 0xE0, m), func_088822CC(sp + 0x30, sp + 0xE0) and the four floats at sp + 0x30 are copied to c + 0x164. sp[0x68] is clamped to -1.0f .. 1.0f; func_08B4F5E0(sp, m); the three floats c[0x140 ..] and sp[0x90 .. 0x9C] (sp[0x10 ..]) go through func_08B4BAF8(sp, sp + 0x20), func_08B4A890(sp + 0x20, sp + 0x20, sp + 0x10) and func_08B4B864(c + 0x130, sp), sp[0x20 .. 0x28] are written back to c[0x140 .. 0x148]. When c[0x4C] = e is not null: f20 = slot 0x1C of other (other) * func_0886B0F8(self[8]) goes to the record at sp + 0x30 (zero but sp[0x4C] = f20) and the virtual slot 0xC of e (e, sp + 0x30, c + 0x54) runs.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (ctx.gpr[2] == 0u) return;`; `if (n != 0u) (void)call_set(rt, ctx, 0x0889F3A8u, {word(rt, self + 0xCu) + 0x130u, n, 1u});`; `if (r != 0u) {`; `else {`; `if (f0 < -1.0f) {`; `if (1.0f < f0) put_float(rt, frame.at(0x68u), 1.0f);`; `if (e == 0u) return;`.
GT_FUNCTION(0x08883B7Cu, func_08883B7C, Word, (Game &game, u32 self, u32 other)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x150u);
    if ((result = func_088819D0(game, word(game, self + 0xCu), word(game, self + 8u))) == 0u) return result;
    answer = u8_at(game, word(game, self + 4u) + 0x20u); result = answer;
    if (answer == 0u) return result;
    const u32 t = func_0886A9A0(game, word(game, self + 4u), 5u);
    func_08883AE0(game, word(game, self + 0xCu), t);
    const u32 o = func_0886B080(game, word(game, self + 8u));
    const u32 slot = word(game, word(game, o) + 0x28u);
    const u32 n = call_pointer(game, slot, {o, word(game, word(game, self + 0xCu) + 0x16F0u)}).v0;
    if (n != 0u) (void)func_0889F3A8(game, word(game, self + 0xCu) + 0x130u, n, 1u);
    func_08882558(game, word(game, self + 0xCu));
    const u32 matrix = frame.at(0x60u);
    const u32 r = func_0886A9A0(game, word(game, self + 4u), 4u);
    if (r != 0u) {
        const u32 converted = func_088703AC(game, r);
        func_08B4E9E0(game, matrix, converted);
    } else {
        func_08B4E648(game, matrix);
    }
    func_08B4E9D4(game, matrix, word(game, self + 0xCu));
    u32 c = word(game, self + 0xCu);
    func_08B4B114(game, c + 0x130u, frame.at(0xA0u), float_at(game, c + 0x140u), float_at(game, c + 0x144u), float_at(game, c + 0x148u));
    func_08882E34(game, frame.at(0xE0u), frame.at(0xA0u), word(game, self + 0xCu) + 0x164u);
    func_08B4E9D4(game, frame.at(0xE0u), matrix);
    func_088822CC(game, frame.at(0x30u), frame.at(0xE0u));
    c = word(game, self + 0xCu);
    for (u32 i = 0u; i != 4u; ++i) put(game, c + 0x164u + 4u * i, word(game, frame.at(0x30u + 4u * i)));
    float f0 = float_at(game, frame.at(0x68u));
    if (f0 < -1.0f) {
        f0 = -1.0f;
        put_float(game, frame.at(0x68u), -1.0f);
    }
    if (1.0f < f0) put_float(game, frame.at(0x68u), 1.0f);
    func_08B4F5E0(game, frame.at(0u), matrix);
    c = word(game, self + 0xCu);
    put(game, frame.at(0x20u), word(game, c + 0x140u));
    put(game, frame.at(0x24u), word(game, c + 0x144u));
    put(game, frame.at(0x10u), word(game, frame.at(0x90u)));
    put(game, frame.at(0x14u), word(game, frame.at(0x94u)));
    put(game, frame.at(0x28u), word(game, c + 0x148u));
    put(game, frame.at(0x18u), word(game, frame.at(0x98u)));
    put(game, frame.at(0x1Cu), word(game, frame.at(0x9Cu)));
    put(game, frame.at(0x2Cu), 0u);
    func_08B4BAF8(game, frame.at(0u), frame.at(0x20u));
    func_08B4A890(game, frame.at(0x20u), frame.at(0x20u), frame.at(0x10u));
    func_08B4B864(game, word(game, self + 0xCu) + 0x130u, frame.at(0u));
    put(game, word(game, self + 0xCu) + 0x140u, word(game, frame.at(0x20u)));
    put(game, word(game, self + 0xCu) + 0x144u, word(game, frame.at(0x24u)));
    put(game, word(game, self + 0xCu) + 0x148u, word(game, frame.at(0x28u)));
    answer_2 = word(game, self + 0xCu); result = answer_2;
    const u32 e = word(game, answer_2 + 0x4Cu);
    if (e == 0u) return result;
    const GuestResult scale = call_pointer(game, word(game, word(game, other) + 0x1Cu), {other});
    float f20 = scale.f0;
    f20 = hot::psp_mul(f20, func_0886B0F8(game, word(game, self + 8u)));
    c = word(game, self + 0xCu);
    put(game, frame.at(0x30u), 0u);
    put_float(game, frame.at(0x4Cu), f20);
    put(game, frame.at(0x34u), 0u);
    put(game, frame.at(0x38u), 0u);
    put(game, frame.at(0x3Cu), 0u);
    put(game, frame.at(0x40u), 0u);
    put(game, frame.at(0x44u), 0u);
    put(game, frame.at(0x48u), 0u);
    put(game, frame.at(0x50u), 0u);
    put8(game, frame.at(0x54u), 0u);
    put8(game, frame.at(0x55u), 0u);
    const u32 target = word(game, c + 0x4Cu);
    return call_pointer(game, word(game, word(game, target) + 0xCu), {target, frame.at(0x30u), c + 0x54u}).v0;
}

} // namespace gt::game
