// Functions from 089CC000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089CC040u, func_089CC040, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_089CBFE4(game, self, a1);
}

// Initialises the object at self: 0x08A5B828(self) first, then vtable 0x08CCF240 and the member 0x08D74FDC at +0x14, +0xC and +0x10.
GT_FUNCTION(0x089CC678u, func_089CC678, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_08A5B828(game, self);
    }
    const u32 member = 0x08D74FDCu;
    put(game, self + 0x14u, member);
    put(game, self, 0x08CCF240u);
    put(game, self + 0xCu, member);
    put(game, self + 0x10u, member);
}

GT_FUNCTION(0x089CC6C0u, func_089CC6C0, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x18u, 0x4u);
    func_089CC678(game, object);
    put(game, frame.at(0u), object);
    gt_core_holder_copy_2(game, out, frame.at(0u));
}

// 0x089CC710 (size 0x18): func_089CC678, then func_08A5BAB8(this, &block).
GT_FUNCTION(0x089CC710u, func_089CC710, Word, (Game &game, u32 container)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x18u, 4u);
    func_089CC678(game, object);
    put(game, frame.at(0u), object);
    return gt_core_holder_copy_2(game, container, frame.at(0u));
}

GT_FUNCTION(0x089CC7A8u, func_089CC7A8, Void, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kLock = 0x08CF4F40u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, kLock);
        func_08B864EC(game, self + 0x14u, argument_value);
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
}

GT_FUNCTION(0x089CC898u, func_089CC898, Word, (Game &game)) {
    return word(game, 0x08CF4F8Cu);
}

GT_FUNCTION(0x089CC8A4u, func_089CC8A4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4F8Cu, answer);
    return result;
}

GT_FUNCTION(0x089CC8C8u, func_089CC8C8, Word, (Game &game)) {
    put(game, 0x08CF4F8Cu, 0u);
    return ((0x08CF4F8Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089CC8D4u, func_089CC8D4, Word, (Game &game)) {
    return func_089CC898(game);
}

GT_FUNCTION(0x089CC8DCu, func_089CC8DC, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A76ABC(game, self, a1 + 0x17Cu);
}

GT_FUNCTION(0x089CC908u, func_089CC908, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A76ABC(game, self, a1 + 0x180u);
}

GT_FUNCTION(0x089CC934u, func_089CC934, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A76ABC(game, self, a1 + 0x184u);
}

GT_FUNCTION(0x089CC960u, func_089CC960, Word, (Game &game, u32 a0, u32 code)) {
    bool inside = false;
    if (word(game, a0 + 0x120u) != 0u) {
        if (code == 0xFF54u) inside = true;
        else if (static_cast<s32>(0xFF54u) < static_cast<s32>(code)) inside = code == 0xFF99u;
        else inside = code - 0xFEE6u < 2u;
    } else {
        if (code == 0xFEE7u) inside = true;
        else if (static_cast<s32>(0xFEE7u) < static_cast<s32>(code)) inside = code == 0xFF53u || code == 0xFF98u;
        else inside = code == 0xFEE5u;
    }
    return inside ? 1u : 0u;
}

// func_089CCA00(this, _, other) -> 1; func_0897006C(...) first, and +0x1C0 = 1 when the virtual +0x118 of other
// returns this.
GT_FUNCTION(0x089CCA00u, func_089CCA00, Word, (Game &game, u32 self, u32 a1, u32 other)) {
    Frame frame(game, 0x10u);
    (void)func_0897006C(game, self, a1, other);
    if (call_pointer(game, word(game, word(game, other) + 280u), {other}).v0 == self) put(game, self + 448u, 1u);
    return 1u;
}

GT_FUNCTION(0x089CCA54u, func_089CCA54, Word, (Game &game, u32 self)) {
    return word(game, self + 408u);
}

GT_FUNCTION(0x089CCA5Cu, func_089CCA5C, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089CCA98u, func_089CCA98, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 0x1C4u, static_cast<u8>(1u));
    return 1u;
}

// Resets the object's indices and looks up its named members.
GT_FUNCTION(0x089CD060u, func_089CD060, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 extra = self + 0x184u;
    func_08A02218(game, self, a1);
    const u32 first = frame.at(0xCu);
    put(game, self + 0x1BCu, 0xFFFFFFFFu);
    put(game, self + 0x19Cu, 0xFFFFFFFFu);
    put(game, self + 0x1A8u, 0xFFFFFFFFu);
    put(game, self + 0x1B4u, 0xFFFFFFFFu);
    put(game, self + 0x198u, 0u);
    put(game, self + 0x1B0u, 0u);
    put(game, self + 0x1B8u, 0u);
    func_08A69B3C(game, first, 0x08CA6918u);
    func_08A7BFD0(game, self, self + 0x17Cu, first);
    func_08A69D68(game, first);
    const u32 second = frame.at(8u);
    func_08A69B3C(game, second, 0x08CA6928u);
    func_08A7BFD0(game, self, self + 0x180u, second);
    func_08A69D68(game, second);
    const u32 third = frame.at(4u);
    func_08A69B3C(game, third, 0x08CA6938u);
    func_08A7BFD0(game, self, extra, third);
    func_08A69D68(game, third);
    const u32 present = word(game, self + 0x184u);
    if (present != 0u) {
        return;
    }
    const u32 fourth = frame.at(0u);
    func_08A69B3C(game, fourth, 0x08CA6948u);
    func_08A7BFD0(game, self, extra, fourth);
    func_08A69D68(game, fourth);
}

GT_FUNCTION(0x089CD180u, func_089CD180, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x120u);
    return float_at(game, a0 + (answer != 0u ? 0x15Cu : 0x158u));
}

GT_FUNCTION(0x089CD19Cu, func_089CD19C, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x120u);
    return float_at(game, a0 + (answer != 0u ? 0x158u : 0x15Cu));
}

// func_089CD180 with other constants:
GT_FUNCTION(0x089CD1B8u, func_089CD1B8, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x120u);
    return float_at(game, a0 + (answer != 0u ? 0x13Cu : 0x138u));
}

GT_FUNCTION(0x089CD1D4u, func_089CD1D4, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x120u);
    return float_at(game, a0 + (answer != 0u ? 0x138u : 0x13Cu));
}

GT_FUNCTION(0x089CD1F0u, func_089CD1F0, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x120u);
    return float_at(game, a0 + (answer != 0u ? 0x148u : 0x144u));
}

GT_FUNCTION(0x089CD20Cu, func_089CD20C, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x120u);
    return float_at(game, a0 + (answer != 0u ? 0x144u : 0x148u));
}

GT_FUNCTION(0x089CD228u, func_089CD228, Word, (Game &game, u32 a0, u32 code)) {
    bool inside = false;
    if (word(game, a0 + 0x120u) != 0u) {
        if (code == 0xFF52u) inside = true;
        else if (static_cast<s32>(0xFF52u) < static_cast<s32>(code)) inside = code == 0xFF97u;
        else inside = code - 0xFEE4u < 2u;
    } else {
        if (code == 0xFEE6u) inside = true;
        else if (static_cast<s32>(0xFEE6u) < static_cast<s32>(code)) inside = code == 0xFF51u || code == 0xFF96u;
        else inside = code == 0xFEE4u;
    }
    return inside ? 1u : 0u;
}

GT_FUNCTION(0x089CD49Cu, func_089CD49C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    func_08969178(game, self, a1 + 0x154u);
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
}

GT_FUNCTION(0x089CD560u, func_089CD560, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899537C(game, a0, a1);
}

GT_FUNCTION(0x089CD568u, func_089CD568, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899537C(game, a0, a1);
}

GT_FUNCTION(0x089CD570u, func_089CD570, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899538C(game, a0, a1);
}

GT_FUNCTION(0x089CD578u, func_089CD578, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899538C(game, a0, a1);
}

GT_FUNCTION(0x089CD580u, func_089CD580, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089CC8D4(game);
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

GT_FUNCTION(0x089CD62Cu, func_089CD62C, Void, (Game &game, u32 out, u32 source)) {
    func_0899537C(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089CD580(game, out, source);
}

// 0x089CD738 (a0 = an object, f12 = a first value, f13 = a second; nothing): spills both values to the frame (+0 the
// first, +4 the second) and calls 0x0896A9C4 with the object at +0x188 (asserted with 0x08CA6984), the two slots in
// the order word(+0x120) picks, and two zero words.
GT_FUNCTION(0x089CD738u, func_089CD738, Void, (Game &game, u32 self, float first, float second)) {
    Frame frame(game, 0x30u);
    const bool swap = word(game, self + 0x120u) != 0u;
    const u32 object = word(game, self + 0x188u);
    if (object == 0u) gt_core_null_object_check(game);
    put_float(game, frame.at(0u), first);
    put_float(game, frame.at(4u), second);
    func_0896A9C4(game, object, swap ? frame.at(4u) : frame.at(0u), swap ? frame.at(0u) : frame.at(4u), 0u, 0u);
}

// 0x089CDDF8 (a0 = this, a1 = a handle, a2 = pointer to a string): under the lock 0x08CF5134 (0x08B344E0 .. 0x08B3457C) the string at
// this + 0x188 is stored through two frame strings made by 0x08969188(string, 0x08CF6ED8); the object in the first (null reports 0x08A5BB7C)
// is given the handle (0x089BA4D8) and 0x089BA6CC(object, 0). With a non-empty string a2 its object (0x08969178) gets 0x089BA6CC(object, this + 0xE8),
// bit 14 of its word +0xE0 cleared and 0x089BAA60(object, handle). The string at +0x188 then takes a2 (0x08A5BAD8) and
// 0x089AB114(handle, word +0x188) runs under the lock. v0 = the last release's result.
GT_FUNCTION(0x089CDDF8u, func_089CDDF8, Void, (Game &game, u32 self, u32 handle, u32 text)) {
    constexpr u32 kLock = 0x08CF5134u;
    constexpr u32 kEmptyText = 0x08CF6ED8u;
    Frame frame(game, 0x40u);
    const u32 member = self + 0x188u;
    const u32 first = frame.at(4u);
    const u32 second = frame.at(0u);
    func_08969188(game, first, kEmptyText);
    gt_libc_page_heap_heap_lock(game, kLock);
    if (first != member) gt_core_holder_reset(game, first, word(game, member));
    func_08969188(game, second, kEmptyText);
    if (member != second) gt_core_holder_reset(game, member, word(game, second));
    // a1 = word [second] is set in the delay slot of the beq on both paths and still holds when 0x08A5B9EC runs
    gt_core_holder_destroy(game, second);
    gt_libc_page_heap_heap_unlock(game, kLock);
    u32 object = word(game, first);
    if (object != 0u) {
        if (handle != 0u) {
            func_089BA4D8(game, object, handle);
            object = word(game, first);
        }
        if (object == 0u) gt_core_null_object_check(game);
        func_089BA6CC(game, object, 0u);
    }
    if (word(game, text) != 0u) {
        const u32 holder = frame.at(8u);
        func_08969178(game, holder, text);
        object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        func_089BA6CC(game, object, self + 0xE8u);
        object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        put(game, object + 0xE0u, word(game, object + 0xE0u) & ~(1u << 14));
        if (handle != 0u) {
            object = word(game, holder);
            if (object == 0u) gt_core_null_object_check(game);
            func_089BAA60(game, object, handle);
        }
        gt_core_holder_destroy(game, holder);
    }
    gt_libc_page_heap_heap_lock(game, kLock);
    if (member != text) gt_core_holder_reset(game, member, word(game, text));
    func_089AB114(game, handle, word(game, member));
    gt_libc_page_heap_heap_unlock(game, kLock);
    gt_core_holder_destroy(game, first);
}

// 0x089CE09C (a0 = object, a1 = value): 0x08B344E0(0x08CF5134) first, then 0x089CE03C(object, value), whose result is kept,
// and last 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CE09Cu, func_089CE09C, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 result = func_089CE03C(game, object, value);
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    return result;
}

// 0x089CE508 (a0 = object, a1 = value, a2 = flag): when 0x089CE03C(object, value) is non-zero, node = 0x089CE1F4(object, value)
// and bit 20 of node's word at +0x20 becomes the lowest bit of the flag.
GT_FUNCTION(0x089CE508u, func_089CE508, Void, (Game &game, u32 object, u32 value, u32 a2)) {
    const u32 bit = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    if (func_089CE03C(game, object, value) != 0u) {
        const u32 node = func_089CE1F4(game, object, value);
        const u32 flags = ((word(game, node + 0x20u) & ~(1u << 20u)) | ((bit & 1u) << 20u));
        put(game, node + 0x20u, flags);
    }
}

// 0x089CE694 (a0 = object, a1 = value, a2 = flag): as 0x089CE508, with bit 19 of node's word at +0x20 set from the flag.
GT_FUNCTION(0x089CE694u, func_089CE694, Void, (Game &game, u32 object, u32 value, u32 a2)) {
    const u32 bit = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    if (func_089CE03C(game, object, value) != 0u) {
        const u32 node = func_089CE1F4(game, object, value);
        const u32 flags = ((word(game, node + 0x20u) & ~(1u << 19u)) | ((bit & 1u) << 19u));
        put(game, node + 0x20u, flags);
    }
}

// func_089CE914(this, x): under the lock 0x08CF5134 (func_08B344E0 / func_08B3457C): func_089CE820(this, x).
GT_FUNCTION(0x089CE914u, func_089CE914, Void, (Game &game, u32 self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
        (void)func_089CE820(game, self, x);
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
}

GT_FUNCTION(0x089CE964u, func_089CE964, Void, (Game &game, u32 self, u32 key, u32 value)) {
    Frame frame(game, 0x10u);
    if (func_089CE03C(game, self, key) != 0u) put16(game, func_089CE1F4(game, self, key) + 0x20u, value);
}

// 0x089CEAE8 (a0 = object, a1 = value, a2 = flag): as 0x089CE508, with bit 18 of node's word at +0x20 set from the flag.
GT_FUNCTION(0x089CEAE8u, func_089CEAE8, Void, (Game &game, u32 object, u32 value, u32 a2)) {
    const u32 bit = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    if (func_089CE03C(game, object, value) != 0u) {
        const u32 node = func_089CE1F4(game, object, value);
        const u32 flags = ((word(game, node + 0x20u) & ~(1u << 18u)) | ((bit & 1u) << 18u));
        put(game, node + 0x20u, flags);
    }
}

// 0x089CEC74 (a0 = object, a1 = value, a2 = flag): as 0x089CE508, with bit 17 of node's word at +0x20 set from the flag.
GT_FUNCTION(0x089CEC74u, func_089CEC74, Void, (Game &game, u32 object, u32 value, u32 a2)) {
    const u32 bit = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    if (func_089CE03C(game, object, value) != 0u) {
        const u32 node = func_089CE1F4(game, object, value);
        const u32 flags = ((word(game, node + 0x20u) & ~(1u << 17u)) | ((bit & 1u) << 17u));
        put(game, node + 0x20u, flags);
    }
}

// 0x089CEE00 (a0 = object, a1 = value, a2 = flag): as 0x089CE508, with bit 16 of node's word at +0x20 set from the flag.
GT_FUNCTION(0x089CEE00u, func_089CEE00, Void, (Game &game, u32 object, u32 value, u32 a2)) {
    const u32 bit = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    if (func_089CE03C(game, object, value) != 0u) {
        const u32 node = func_089CE1F4(game, object, value);
        const u32 flags = ((word(game, node + 0x20u) & ~(1u << 16u)) | ((bit & 1u) << 16u));
        put(game, node + 0x20u, flags);
    }
}

// 0x089CEF8C (a0 = object, f12 / f13 = two floats): node = 0x089CE1F4(object, a1), v1 = node, and v0 = the word at object + 0x120.
// A non-zero word stores f12 at node + 0x14 and f13 at node + 0x10; zero stores f13 at +0x14 and f12 at +0x10.
GT_FUNCTION(0x089CEF8Cu, func_089CEF8C, Void, (Game &game, u32 object, u32 value, float first, float second)) {
    Frame frame(game, 0x20u);
    const u32 node = func_089CE1F4(game, object, value);
    const u32 flag = word(game, object + 0x120u);
    if (flag != 0u) {
        put_float(game, node + 0x14u, first);
        put_float(game, node + 0x10u, second);
    } else {
        put_float(game, node + 0x14u, second);
        put_float(game, node + 0x10u, first);
    }
}

// 0x089CF084 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134) first, then 0x089CF030(object, value), whose result is kept,
// and last 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CF084u, func_089CF084, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 result = func_089CF030(game, object, value);
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    return result;
}

// 0x089CF134 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CF0E0(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CF134u, func_089CF134, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 result = func_089CF0E0(game, object, value);
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    return result;
}

// 0x089CF190 (a0 = object, a1 = a value): a frame record is built (0x08969188(sp, 0x08CF6ED8)), 0x089CDDF8 fills it from
// (a0, a1) and 0x08A5B9EC releases it. When the pending index at +0x1A0 is non-negative and differs from the one at
// +0x198, 0x089CF134 gates an optional 0x089CE6F0(a0, pending), then 0x089CCA54's answer goes to 0x089CE6F0 with the low
// bit of +0x14C and +0x1C0 is raised. The pending index becomes -1 and v0 = -1 on every path.
GT_FUNCTION(0x089CF190u, func_089CF190, Void, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x20u);
    func_08969188(game, frame.at(0u), 0x08CF6ED8u);
    func_089CDDF8(game, self, argument_value, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    const s32 pending = static_cast<s32>(word(game, self + 0x1A0u));
    if (pending >= 0 && word(game, self + 0x198u) != static_cast<u32>(pending)) {
        if (func_089CF134(game, self, static_cast<u32>(pending)) != 0u) {
            func_089CE6F0(game, self, word(game, self + 0x1A0u), 0u);
        }
        const u32 value = func_089CCA54(game, self);
        func_089CE6F0(game, self, value, word(game, self + 0x14Cu) & 1u);
        put(game, self + 0x1C0u, 1u);
    }
    put(game, self + 0x1A0u, 0xFFFFFFFFu);
}

// func_089CF244(this, x): func_089702C8(this, x); with the index +0x1A0 non-negative: func_089CF190(this, x) and func_089CE914(this, index);
// then func_089CE914(this, the word +0x198) -> 1.
GT_FUNCTION(0x089CF244u, func_089CF244, Word, (Game &game, u32 self, u32 x, u32 a2)) {
    Frame frame(game, 0x10u);
    (void)func_089702C8(game, self, x, a2);
    const u32 index = word(game, self + 416u);
    if (static_cast<s32>(index) >= 0) {
        (void)func_089CF190(game, self, x);
        (void)func_089CE914(game, self, index);
    }
    (void)func_089CE914(game, self, word(game, self + 408u));
    return 1u;
}

GT_FUNCTION(0x089CF7C8u, func_089CF7C8, Word, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_089CE03C(game, self, argument_value) != 0u) {
        const u32 found = func_089CEFE8(game, self, argument_value);
        result = static_cast<u32>(s16_at(game, found + 0x20u));
    }
    return result;
}

// 0x089CF818 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CF7C8(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CF818u, func_089CF818, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 result = func_089CF7C8(game, object, value);
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    return result;
}

// 0x089CF8C8 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CF874(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CF8C8u, func_089CF8C8, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 result = func_089CF874(game, object, value);
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    return result;
}

// 0x089CF978 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CF924(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CF978u, func_089CF978, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 result = func_089CF924(game, object, value);
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    return result;
}

// 0x089CFC00 (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CFBAC(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CFC00u, func_089CFC00, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 result = func_089CFBAC(game, object, value);
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    return result;
}

// Calls 089CEFE8 on self; returns the float at +0x18 of its result, or +0x1C when the word at +0x120 of self is zero.
GT_FUNCTION(0x089CFC5Cu, func_089CFC5C, Float, (Game &game, u32 self, u32 a1)) {
    float returned = 0.0f;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 result = func_089CEFE8(game, self, a1);
        answer = result;
    }
    const u32 obj = answer;
    const u32 flag = word(game, self + 0x120u);
    returned = float_at(game, obj + (flag != 0u ? 0x18u : 0x1Cu));
    return returned;
}

// Calls 089CEFE8 on self; returns the float at +0x1C of its result, or +0x18 when the word at +0x120 of self is zero.
GT_FUNCTION(0x089CFC94u, func_089CFC94, Float, (Game &game, u32 self, u32 a1)) {
    float returned = 0.0f;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 result = func_089CEFE8(game, self, a1);
        answer = result;
    }
    const u32 obj = answer;
    const u32 flag = word(game, self + 0x120u);
    returned = float_at(game, obj + (flag != 0u ? 0x1Cu : 0x18u));
    return returned;
}

// 0x089CFCCC (a0 = object, a1 = value): 0x08B344E0(0x08CF5134), then 0x089CE170(object, value) kept, then 0x08B3457C(0x08CF5134); the kept result is returned.
GT_FUNCTION(0x089CFCCCu, func_089CFCCC, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 result = func_089CE170(game, object, value);
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    return result;
}

// func_08A1B388 with other constants:
GT_FUNCTION(0x089CFE60u, func_089CFE60, Word, (Game &game, u32 a0)) {
    return func_089CFCCC(game, a0, word(game, a0 + 0x198u));
}

// 0x089CFE68 (a0 = object, a1 = flag, a2 = count): resizes the current one of the object's two element vectors (selected by the word at
// +0x178, vector records of begin/end/capacity at +0x160 + 12 * selector) to `count` elements by building the other one (copying the
// first elements, creating fresh 0x24-byte ones), switches the selector, then destroys the surplus of the old vector and, with the flag,
// registers a new entry in a map. v0 = the last call's result, or the vector's begin when the size already matched.
GT_FUNCTION(0x089CFE68u, func_089CFE68, Void, (Game &game, u32 self, u32 flag, u32 count)) {
    Frame frame(game, 0x80u);
    const u32 selector = word(game, self + 0x178u);
    const u32 current = self + (selector << 4) - (selector << 2) + 0x160u;
    put(game, frame.at(0x44u), flag);
    const u32 old_size = static_cast<u32>(static_cast<s32>(word(game, current + 4u) - word(game, current)) >> 2);
    put(game, frame.at(0x40u), old_size);
    if (old_size == count) {
        return;
    }
    gt_libc_page_heap_heap_lock(game, 0x08CF510Cu);
    const u32 other_selector = 1u - word(game, self + 0x178u);
    const u32 other = self + (other_selector << 4) - (other_selector << 2) + 0x160u;
    const u32 fresh = func_08A5BC20(game, 0x24u, 4u);
    func_08A1A720(game, fresh);
    put(game, frame.at(8u), fresh);
    gt_core_holder_copy_2(game, frame.at(0xCu), frame.at(8u));
    const u32 other_end = word(game, other + 4u);
    const u32 other_begin = word(game, other);
    const u32 other_size = static_cast<u32>(static_cast<s32>(other_end - other_begin) >> 2);
    if (count < other_size) {
        const u32 bytes = count << 2;
        put(game, frame.at(0x48u), bytes);
        func_08C028F0(game, other, other_begin + bytes, other_end);
    } else {
        func_08C02A4C(game, other, other_end, count - other_size, frame.at(0xCu));
        put(game, frame.at(0x48u), count << 2);
    }
    gt_core_holder_destroy(game, frame.at(0xCu));
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            if (static_cast<s32>(index) < static_cast<s32>(word(game, frame.at(0x40u)))) {
                const u32 destination = offset + word(game, other);
                const u32 source = offset + word(game, current);
                if (destination != source) gt_core_holder_reset(game, destination, word(game, source));
            } else {
                const u32 begin = word(game, other);
                const u32 element = func_08A5BC20(game, 0x24u, 4u);
                func_08A1A720(game, element);
                put(game, frame.at(4u), element);
                const u32 destination = offset + begin;
                gt_core_holder_copy_2(game, frame.at(0x14u), frame.at(4u));
                if (destination != frame.at(0x14u)) gt_core_holder_reset(game, destination, word(game, frame.at(0x14u)));
                gt_core_holder_destroy(game, frame.at(0x14u));
            }
            ++index;
            offset += 4u;
        } while (count != index);
    }
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 toggled = 1u - word(game, self + 0x178u);
    const u32 mark = word(game, self + 0x198u);
    put(game, self + 0x178u, toggled);
    func_089CE914(game, self, mark);
    put(game, self + 0x1A4u, 0xFFFFFFFFu);
    if (word(game, frame.at(0x44u)) != 0u) {
        put(game, frame.at(0x20u), 0x08CCFD88u);
        put(game, frame.at(0x38u), 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x2Cu), 0u);
        put(game, frame.at(0x30u), frame.at(0x28u));
        put(game, frame.at(0x34u), frame.at(0x28u));
        const u32 key = func_089B9E60(game);
        put(game, frame.at(0u), key);
        const u32 node = func_08BF9104(game, frame.at(0x24u), frame.at(0u));
        u32 entry = node;
        if (node == frame.at(0x28u) || word(game, frame.at(0u)) < word(game, node + 0x10u)) {
            put(game, frame.at(0x18u), word(game, frame.at(0u)));
            put(game, frame.at(0x1Cu), 0u);
            entry = func_08BF99BC(game, frame.at(0x24u), node, frame.at(0x18u));
        }
        const u32 block = static_cast<u32>(func_08B62344(game, 0xCu));
        put(game, block, 0x08CCF278u);
        put(game, block + 4u, 0x08C02440u);
        put(game, block + 8u, 0u);
        put(game, entry + 0x14u, block);
        put(game, frame.at(0x20u), 0x08CCF268u);
        put(game, frame.at(0x3Cu), self);
        func_089A9314(game, word(game, frame.at(0x44u)), frame.at(0x20u));
        put(game, frame.at(0x20u), 0x08CCF268u);
        func_089FD82C(game, frame.at(0x20u));
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    func_08B1C47C(game);
    const u32 old_selector = 1u - word(game, self + 0x178u);
    const u32 surplus = self + (old_selector << 4) - (old_selector << 2) + 0x160u;
    u32 offset = word(game, frame.at(0x48u));
    u32 index = count;
    while (index < static_cast<u32>(static_cast<s32>(word(game, surplus + 4u) - word(game, surplus)) >> 2)) {
        u32 element = word(game, offset + word(game, surplus));
        if (element == 0u) gt_core_null_object_check(game);
        func_08969178(game, frame.at(0x20u), element + 0xCu);
        element = word(game, offset + word(game, surplus));
        if (element == 0u) gt_core_null_object_check(game);
        element += 0xCu;
        func_08969188(game, frame.at(0x10u), 0x08CF6ED8u);
        if (element != frame.at(0x10u)) gt_core_holder_reset(game, element, word(game, frame.at(0x10u)));
        gt_core_holder_destroy(game, frame.at(0x10u));
        u32 entry = word(game, frame.at(0x20u));
        if (entry != 0u) {
            const u32 pending = word(game, frame.at(0x44u));
            if (pending != 0u) {
                func_089BA4D8(game, entry, pending);
                entry = word(game, frame.at(0x20u));
            }
            if (entry == 0u) gt_core_null_object_check(game);
            func_089BA6CC(game, entry, 0u);
        }
        gt_core_holder_destroy(game, frame.at(0x20u));
        ++index;
        offset += 4u;
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF510Cu);
}

} // namespace gt::game
