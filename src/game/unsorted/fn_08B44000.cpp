// Functions from 08B44000 on, in address order.
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_08B41AD0 with other constants:
GT_FUNCTION(0x08B447B0u, func_08B447B0, Word, (Game &game, u32 first, u32 second)) {
    const Frame frame(game, 0x10u);
    return func_08B44698(game, second, first);
}

// Destructor: vtable at 0, releases the member at 0, the one at +0x12C and the one at +0xCC, then tail-calls the base.
GT_FUNCTION(0x08B44818u, func_08B44818, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDA9A0u);
        func_08B404C8(game, self);
        func_08B28DC4(game, self + 0x12Cu);
        func_08B2C3BC(game, self + 0xCCu);
    }
    return func_08B08420(game, self);
}

// 0x08B45054 (constructor): 0x08B08840(a0), vtable 0x08CDA9A0 at a0+0, +0xC0 = -1, the 0xAD..0xC8 bytes/words cleared,
// 0x08B2C350(a0+0xCC), 0x08B28DCC(a0+0x12C), 0x08B3EB80(a0+0x154), a0+0x454 / a0+0x654 zeroed (0x200 bytes each),
// a0+0x854 (0x80 bytes), block+0x480 = 0x80, block+0x484 = 0, 0x08B3F75C(a0+0x8DC, a0+0xCC), the 0x910..0x98C words cleared,
// 0x08B3FA98(a0+0xBB8), the globals 0x08D69500 / 0x08D694FC zeroed and the tail 0x08B3FF98(a0).
GT_FUNCTION(0x08B45054u, func_08B45054, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = self + 0x454u;  // s1: the 0x480 / 0x484 words below are offsets of it
    func_08B08840(game, self);
    put(game, self, 0x08CDA9A0u);
    put(game, self + 0xC0u, 0xFFFFFFFFu);
    put8(game, self + 0xADu, 0u);
    put(game, self + 0xB0u, 0u);
    put16(game, self + 0xB4u, 0u);
    put8(game, self + 0xB6u, 0u);
    put8(game, self + 0xB7u, 0u);
    put8(game, self + 0xB8u, 0u);
    put8(game, self + 0xB9u, 0u);
    put8(game, self + 0xBAu, 0u);
    put(game, self + 0xBCu, 0u);
    put(game, self + 0xC4u, 0u);
    put(game, self + 0xC8u, 0u);  // the delay slot of the jal
    func_08B2C350(game, self + 0xCCu);
    func_08B28DCC(game, self + 0x12Cu);
    func_08B3EB80(game, self + 0x154u);
    gt_libc_memset(game, self + 0x454u, 0u, 0x200u);
    gt_libc_memset(game, self + 0x654u, 0u, 0x200u);
    gt_libc_memset(game, self + 0x854u, 0u, 0x80u);
    put(game, block + 0x480u, 0x80u);
    put(game, block + 0x484u, 0u);  // the delay slot of the jal
    func_08B3F75C(game, self + 0x8DCu, self + 0xCCu);
    put(game, self + 0x910u, 0u);
    put(game, self + 0x914u, 0u);
    put(game, self + 0x93Cu, 0xFFFFFFFFu);
    put(game, self + 0x918u, 0u);
    put(game, self + 0x91Cu, 0u);
    put(game, self + 0x920u, 0u);
    put(game, self + 0x924u, 0u);
    put(game, self + 0x928u, 0u);
    put(game, self + 0x92Cu, 0u);
    put(game, self + 0x930u, 0u);
    put16(game, self + 0x934u, 0u);
    put8(game, self + 0x936u, 0u);
    put16(game, self + 0x938u, 0u);
    put(game, self + 0x940u, 0u);
    put(game, self + 0x944u, 0u);
    put(game, self + 0x988u, 0u);
    put(game, self + 0x98Cu, 0u);  // the delay slot of the jal
    func_08B3FA98(game, self + 0xBB8u);
    put(game, 0x08D69500u, 0u);
    put(game, 0x08D694FCu, 0u);
    frame.close();
    return func_08B3FF98(game, self);
}

// Thunk: calls 0x08B456D0 with the two arguments exchanged.
GT_FUNCTION(0x08B45EB8u, func_08B45EB8, Word, (Game &game, u32 first, u32 second)) {
    return func_08B456D0(game, second, first);
}

// Maps the result of the call on a1: busy -> 0, 0 -> 1, errors stay negative.
GT_FUNCTION(0x08B46374u, func_08B46374, Word, (Game &game, u32, u32 handle)) {
    Frame frame(game, 0x10u);
    const u32 status = call_address(game, 0x08C7AE68u, {handle, 0u, 1u}).v0;
    u32 result = 0u;
    if (status != 0x80410709u) {
        if (status == 0u) {
            result = 1u;
        } else {
            result = static_cast<s32>(status) < -1 ? status : 0xFFFFFFFFu;
        }
    }
    return result;
}

GT_FUNCTION(0x08B463CCu, func_08B463CC, Void, (Game &)) {
}

GT_FUNCTION(0x08B464D0u, func_08B464D0, Word, (Game &game, u32 a0)) {
    return gt_libc_page_heap_heap_lock(game, a0 + 0x48u);
}

GT_FUNCTION(0x08B464D8u, func_08B464D8, Word, (Game &game, u32 a0)) {
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, a0 + 0x48u));
}

// Forwards the handle of a1 to one of two routines by the flag at +0x32.
GT_FUNCTION(0x08B467DCu, func_08B467DC, Word, (Game &game, u32, u32 object)) {
    const u32 flag = u8_at(game, object + 0x32u);
    if (flag != 0u) {
        return call_address(game, 0x08C7AE20u, {word(game, object), 0u}).v0;
    } else {
        return call_address(game, 0x08C7AE00u, {word(game, object), 0u}).v0;
    }
}

// Handles event 0x80410B03: calls virtuals +0x14, +0x4C and tail-calls +0x18.
GT_FUNCTION(0x08B46800u, func_08B46800, Word, (Game &game, u32 self, u32 a1, u32 event)) {
    u32 method;
    {
        Frame frame(game, 0x10u);
        if (event != 0x80410B03u) return 0x80410B03u;
        call_pointer(game, word(game, word(game, self) + 0x14u), {self, a1});
        const u32 table = word(game, self);
        call_pointer(game, word(game, table + 0x4Cu), {self, table});
        const u32 again = word(game, self);
        method = word(game, again + 0x18u);
    }
    return call_address(game, method, {self}).v0;
}

GT_FUNCTION(0x08B46868u, func_08B46868, Word, (Game &game, u32 first, u32 second, u32 a2)) {
    return func_08B46800(game, a2, first, second);
}

// 0x08B46D9C
GT_FUNCTION(0x08B46D9Cu, func_08B46D9C, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x40u);
    const u32 flag = a2 & 0xFFu;
    const u32 object_base = self + 0x70u;
    const u32 record = frame.at(0x0u);
    if (u8_at(game, self + 0x8Cu) == 0u) return 0xFFFFFFFFu;
    func_08B3FF90(game, record, a1);
    const u32 first = func_08B3F8A0(game, record);
    const u32 second = func_08B3FA54(game, record);
    const u32 handle = call_address(game, 0x08C7AE28u, {object_base, 0u, first, second & 0xFFFFu, 0x2000u, 0x0007A120u, 0x1Eu, 0u}).v0;
    if (static_cast<s32>(handle) < 0) {
        return 0xFFFFFFFFu;
    }
    const u32 status = call_address(game, 0x08C7AE68u, {handle, 0u, flag}).v0;
    if (status != 0x80410709u && static_cast<s32>(status) < 0) {
        call_address(game, 0x08C7AE00u, {handle, 0u});
        return 0xFFFFFFFFu;
    }
    const u32 object = call_pointer(game, word(game, word(game, self) + 0xA0u), {self, 0x2400u}).v0;
    put(game, object, handle);
    func_08B3F8C0(game, object + 4u, object_base);
    func_08B3F7CC(game, object + 0x1Au, record);
    put8(game, object + 0x30u, 1u);
    func_08B46904(game, self, object);
    return word(game, object);
}

// 0x08B47134: when the byte at self + 0x8C is set, reads the pieces it needs: the word at word(self + 0x38) (the first of them
// is the word that object holds) through 0x08B3F8A8 and 0x08B3FA54 (a2), 0x08B47BC0 (a1, 0) and 0x08B47BB4 (a1), then calls
// 0x08C7AE48 with (that word, the first result, the second result's low half, the third result, the fourth, 1000000, a3 & 0xFF).
// Returns 1 when that call's result is non-negative and 0 otherwise (also when the byte is clear); v0 and v1 are the same value.
GT_FUNCTION(0x08B47134u, func_08B47134, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    const u32 flags = a3 & 0xFFu;
    Frame frame(game, 0x20u);
    u32 result = 0u;
    if (u8_at(game, self + 0x8Cu) != 0u) {
        const u32 first_word = word(game, word(game, self + 0x38u));
        const u32 first = func_08B3F8A8(game, a2);
        const u32 second = func_08B3FA54(game, a2);
        const u32 third = func_08B47BC0(game, a1, 0u);
        const u32 fourth = func_08B47BB4(game, a1);
        const u32 status = call_address(game, 0x08C7AE48u, {first_word, first, second & 0xFFFFu, third, fourth, 1000000u, flags}).v0;
        result = static_cast<s32>(status) >= 0 ? 1u : 0u;
    }
    return result;
}

// 0x08B471FC (a0 = object, a1 = holder pointer, a2 = a flag byte): func_08B3FA98(sp + 8, a1) then
// func_08B3F8A0(sp + 8) names the record func_08C7AE50(holder's object, name, sp, a0 + 0x8D, sp + 4, 0, 1)
// reads (sp + 4 = 0x2400). A non-negative answer with a clear flag calls the object's virtual +0xB0 with
// (object, sp + 8, a0 + 0x8D, sp + 4); otherwise v0 stays the call's answer.
GT_FUNCTION(0x08B471FCu, func_08B471FC, Void, (Game &game, u32 self, u32 holder, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x40u);
    func_08B3FA98(game, frame.at(8u));
    const u32 object = word(game, holder);
    put(game, frame.at(4u), 0x2400u);
    const u32 name = func_08B3F8A0(game, frame.at(8u));
    const u32 answer = call_address(game, 0x08C7AE50u, {object, name, frame.at(0u), self + 0x8Du, frame.at(4u), 0u, 1u}).v0;
    if (static_cast<s32>(answer) >= 0 && flag == 0u) {
        call_pointer(game, word(game, word(game, self) + 0xB0u), {self, frame.at(8u), self + 0x8Du, word(game, frame.at(4u))});
        return;
    }
}

// Sends one queue record {table[0], 0xB0E, state} per flagged node of the list at self + 0x2C (func_08C7AE18; both arrays are on the stack),
// then handles each answered record by its state bits: virtuals 0x94 / 0xA4 of self, or func_08B46AA0 / 08B471FC / 08B4665C.
GT_FUNCTION(0x08B472ACu, func_08B472AC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const SavedAndReloaded saved(game, frame,
                                 {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                  {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    VariableFrame arrays(game, 0u);
    VisibleRegisters visible(game);
    const u32 list = self + 0x2Cu;
    visible.set(0u, list);
    visible.set(1u, self);
    visible.set(7u, frame.at(0u));
    visible.set(8u, frame.at(0u));
    const u32 count = func_08B1FDB0(game, list);
    if (count == 0u) return;
    const u32 records = arrays.alloca_bytes(count * 0xCu, 0x1Eu, 4u);
    const u32 pointers = arrays.alloca_bytes(count * 4u, 0x1Eu, 4u);

    u32 filled = 0u;
    for (u32 node = word(game, list + 4u); node != 0u; node = word(game, node + 8u)) {
        const u32 table = word(game, node);
        if (u8_at(game, table + 0x30u) == 0u) continue;
        const u32 record = records + 0xCu * filled;
        put(game, pointers + 4u * filled, table);
        ++filled;
        put(game, record + 4u, 0xB0Eu);
        put(game, record, word(game, table));
        put(game, record + 8u, 0u);
        if (filled == count) break;
    }

    visible.set(0u, pointers);
    visible.set(2u, records);
    visible.set(5u, filled);
    const u32 answer = call_address(game, 0x08C7AE18u, {records, filled, 0u, 1u}).v0;
    if (answer == 0u) return;
    if (answer != 0x80410717u && signed_of(answer) < 0) return;

    for (u32 index = 0u; index != filled; ++index) {
        const u32 record = records + 0xCu * index;
        visible.set(2u, index);
        visible.set(3u, record);
        visible.set(4u, pointers + 4u * index);
        const u32 state = word(game, record + 8u);
        if (state == 0u) continue;
        if ((state & 0xB0Eu) == 0u) continue;
        const u32 object = word(game, pointers + 4u * index);
        visible.set(0u, object);
        if ((state & 0xB00u) != 0u) {
            visible.set(2u, index + 1u);
            call_virtual(game, self, 0x94u, {self, object});
            call_virtual(game, self, 0xA4u, {self, word(game, object)});
            continue;
        }
        const u32 name = object + 0x1Au;
        visible.set(6u, name);
        if (u8_at(game, object + 0x31u) != 0u) {
            func_08B46AA0(game, self, object);
            continue;
        }
        u32 mark = 0u;
        if (func_08B3F910(game, name) != 0u) mark = func_08B463D4(game, self, name) != 0u ? 1u : 0u;
        visible.set(6u, mark);
        if (u8_at(game, object + 0x32u) != 0u) func_08B471FC(game, self, object, mark);
        else func_08B4665C(game, self, object, mark);
        if (mark == 0u) continue;
        visible.set(2u, index + 1u);
        call_virtual(game, self, 0x94u, {self, object, mark});
        call_virtual(game, self, 0xA4u, {self, word(game, object)});
    }
}

// Runs the object's two virtuals around a setup call and counts it.
GT_FUNCTION(0x08B47530u, func_08B47530, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 table = word(game, self);
    const u32 begin = word(game, table + 0x14u);
    low_word_before(game, table); call_address(game, begin, {self});
    func_08B472AC(game, self);
    const u32 again = word(game, self);
    call_pointer(game, word(game, again + 0x18u), {self});
    const u32 count = word(game, 0x08D69508u) + 1u;
    put(game, 0x08D69508u, count);
    return count;
}

// 0x08B47648: constructor of a 0x4800-byte block: vtable, three sub-objects, eight 0x16-byte records, clears a flag run and
// ends in a tail call with the block at +0x8D.
GT_FUNCTION(0x08B47648u, func_08B47648, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        func_08B485C8(game, self);
        put(game, self, 0x08CDAAB8u);
        func_08B28DCC(game, self + 0x48u);
        func_08B3FA98(game, self + 0x76u);
        put8(game, self + 0x8Cu, 0u);
        const u64 both = func_08B2E05C(game);
        put(game, self + 0x4890u, static_cast<u32>(both));
        put(game, self + 0x4894u, static_cast<u32>(both >> 32));
        put(game, self + 0x4898u, 0xFFFFFFFFu);
        u32 record = self + 0x489Cu;
        for (u32 i = 0u; i != 8u; ++i) {
            func_08B3FA98(game, record);
            record += 0x16u;
        }
        func_08B1FDA4(game, self + 0x2Cu);
        put8(game, self + 0x70u, 0u);
        for (u32 k = 1u; k <= 5u; ++k) put8(game, self + 0x70u + k, 0u);
    }
    return gt_libc_memset(game, self + 0x8Du, 0u, 0x4800u);
}

GT_FUNCTION(0x08B47AACu, func_08B47AAC, Word, (Game &game, u32 a0)) {
    return gt_libc_memset(game, a0, 0u, 1328u);
}

GT_FUNCTION(0x08B47AB8u, func_08B47AB8, Void, (Game &game, u32 a0)) {
    gt_libc_memset(game, a0, 0u, 0x530u);
}

GT_FUNCTION(0x08B47AC4u, func_08B47AC4, Void, (Game &)) {
}

GT_FUNCTION(0x08B47ACCu, func_08B47ACC, Void, (Game &)) {
}

GT_FUNCTION(0x08B47B28u, func_08B47B28, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    if (a1 != 0u) { answer = u16_at(game, a0);  put(game, a1, answer); }
    return a0 + 0x18u;
}

GT_FUNCTION(0x08B47B40u, func_08B47B40, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B47B28(game, a0, a1);
}

GT_FUNCTION(0x08B47B48u, func_08B47B48, Word, (Game &, u32 a0, u32 a1)) {
    return a0 + 0x18u + a1;
}

GT_FUNCTION(0x08B47B54u, func_08B47B54, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B47B48(game, a0, a1);
}

// Calls on with the smaller of the halfword count and a2.
GT_FUNCTION(0x08B47B5Cu, func_08B47B5C, Word, (Game &game, u32 self, u32 source, u32 wanted)) {
    u32 count = u16_at(game, self);
    const u32 smaller = wanted < count ? 1u : 0u;
    if (smaller != 0u) count = wanted;
    return gt_libc_memcpy(game, source, self + 0x18u, count);
}

GT_FUNCTION(0x08B47BB4u, func_08B47BB4, Word, (Game &game, u32 a0)) {
    return u16_at(game, a0) + 0x1Cu;
}

GT_FUNCTION(0x08B47BC0u, func_08B47BC0, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x10u);
    if (out != 0u) put(game, out, func_08B47BB4(game, self));
    return self;
}

GT_FUNCTION(0x08B47C00u, func_08B47C00, Word, (Game &game, u32 self, u32 a1, u32 length)) {
    Frame frame(game, 0x10u);
    u32 ok = 0u;
    if (length >= 0x1Cu) {
        gt_libc_memcpy(game, self, a1, length);
        put16(game, self, length - 0x1Cu);
        ok = 1u;
    }
    return ok;
}

GT_FUNCTION(0x08B47CBCu, func_08B47CBC, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 8u, first);
    put(game, self + 4u, second);
}

GT_FUNCTION(0x08B47CC8u, func_08B47CC8, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 28u, first);
    put(game, self + 24u, second);
}

GT_FUNCTION(0x08B47CD4u, func_08B47CD4, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 36u, first);
    put(game, self + 32u, second);
}

GT_FUNCTION(0x08B47DCCu, func_08B47DCC, DoubleWord, (Game &game, u32 a0)) {
    return pair(word(game, a0 + 0x40u), word(game, a0 + 0x44u));
}

// Finds in the list at +0x30 the item whose first word is a1; 0 without one.
GT_FUNCTION(0x08B47DD8u, func_08B47DD8, Word, (Game &game, u32 a0, u32 key)) {
    u32 node = word(game, a0 + 0x30u);
    u32 found = 0u;
    while (node != 0u) {
        const u32 item = word(game, node + 0x0u);
        const u32 first = word(game, item + 0x0u);
        if (first == key) {
            found = item;
            break;
        }
        node = word(game, node + 0x8u);
    }
    return found;
}

GT_FUNCTION(0x08B47E20u, func_08B47E20, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x7Cu);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

// Asks a1 (virtual +0x9C) for a handler and tail-calls it on self.
GT_FUNCTION(0x08B47E34u, func_08B47E34, Word, (Game &game, u32 self, u32 object)) {
    u32 handler = 0u;
    u32 argument_value = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 table = word(game, object);
        const u32 owner = word(game, self + 0x10u);
        const u32 method = word(game, table + 0x9Cu);
        const u32 key = word(game, owner + 0x14u);
        const u32 found = call_pointer(game, method, {object, key, owner}).v0;
        if (found == 0u) return found;
        handler = word(game, found + 4u);
        if (handler == 0u) return found;
        argument_value = word(game, found + 8u);
    }
    return call_address(game, handler, {self, argument_value}).v0;
}

// func_08A5D8D4 with other constants:
GT_FUNCTION(0x08B47E90u, func_08B47E90, Void, (Game &game, u32 a0, u32, u32 a2, u32 a3)) {
    put(game, a0 + 0x40u, a2);
    put(game, a0 + 0x44u, a3);
}

// ---- 0x08B47FD8 (a0 = object, a1/a2/a3 = record words): allocate two 0x10-byte blocks, fill the
// first with the record, hand both to 0x08C524C4, then tail-call 0x08B1FBEC with the second. ----
GT_FUNCTION(0x08B47FD8u, func_08B47FD8, Word, (Game &game, u32 self, u32 word1, u32 word2, u32 word3)) {
    Frame frame(game, 0x20u);
    const u32 first = func_08B2CB18(game, word(game, self + 0x28u), 0xCu, 0x10u);
    if (first != 0u) {
        put(game, first, word1);
        put(game, first + 4u, word2);
        put(game, first + 8u, word3);
    }
    const u32 second = func_08B2CB18(game, word(game, self + 0x28u), 0xCu, 0x10u);
    if (second != 0u) func_08C524C4(game, second, first);
    frame.close();
    return func_08B1FBEC(game, self + 0xCu, second);
}

} // namespace gt::game
