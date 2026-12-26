// Structured rewrites of functions from 08A5102C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the header of the object `self`: clears the fields and flag bytes, sets the
// 0x400 limit at +0x1C, then calls the member at +0x30; v0 = that call's result.
GT_FUNCTION(0x08A5102Cu, func_08A5102C, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 flags = self + 0x14u;
    put(game, self + 0x00u, 0u);
    put(game, self + 0x04u, 0u);
    put8(game, self + 0x08u, 0u);
    put8(game, self + 0x09u, 0u);
    put8(game, self + 0x0Au, 0u);
    put8(game, self + 0x0Bu, 0u);
    put(game, self + 0x0Cu, 0u);
    put(game, self + 0x10u, 0u);
    put8(game, flags + 0x00u, 0u);
    put16(game, flags + 0x06u, 0u);
    put8(game, flags + 0x01u, 0u);
    put8(game, flags + 0x02u, 0u);
    put8(game, flags + 0x03u, 0u);
    put16(game, flags + 0x04u, 0u);
    put16(game, self + 0x1Cu, 0x400u);
    put16(game, self + 0x1Eu, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
      // the delay slot of the call stores it
    result = func_08B28D34(game, self + 0x30u);
    put8(game, self + 0x5Du, 0u);
    put8(game, self + 0x5Cu, 0u);
    return result;
}

// Tail call of the virtual slot 0x12C of the object whose table is at *(a0).
GT_FUNCTION(0x08A527D8u, func_08A527D8, Word, (Game &game, u32 self)) {
    const u32 table = word(game, self);
      // v0 holds the table when the callee starts
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x12Cu), {self}).v0;
}

// Builds a counted value from x with the optional count (0x44-byte block when count >= 0),
// checks the pointer is not null, calls its virtual 0x124, creates a 0x18-byte object with
// func_08A56018(object, name, 0, p, q), fills `result` with func_08A57B54 and releases the pointers.
GT_FUNCTION(0x08A52AB8u, func_08A52AB8, Void, (Game &game, u32 result, u32 x, u32 name, u32 count, u32 p, u32 q)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), x);
    func_08A52AA8(game, frame.at(0x14u), frame.at(0x10u));
    if (signed_of(count) >= 0) {
        const u32 block = func_08A5BC20(game, 0x44u, 4u);
        func_08A5B70C(game, block, frame.at(0x14u), count);
        put(game, frame.at(4u), block);
        func_08A52AB0(game, frame.at(0xCu), frame.at(4u));
        if (frame.at(0x14u) != frame.at(0xCu))
            gt_core_holder_reset(game, frame.at(0x14u), word(game, frame.at(0xCu)));
        gt_core_holder_destroy(game, frame.at(0xCu));
    }
    const u32 pointer = word(game, frame.at(0x14u));
    if (pointer == 0u) gt_core_null_object_check(game);
    call_virtual(game, pointer, 0x124u, {pointer});
    const u32 object = func_08A5BC20(game, 0x18u, 4u);
    func_08A56018(game, object, name, 0u, p, q);
    put(game, frame.at(0u), object);
    gt_core_holder_copy_2(game, frame.at(8u), frame.at(0u));
    func_08A57B54(game, result, frame.at(0x14u), frame.at(8u), 0u);
    gt_core_holder_destroy(game, frame.at(8u));
    gt_core_holder_destroy(game, frame.at(0x14u));
}

// When *holder is null: walks the nodes from *(self+0x44) to the sentinel self+0x3C and for
// each builds an object with func_08A57B54 from the node's height and the object's height and
// merges it into *holder with func_08A56824. Otherwise asks *holder's slot 0x90, opens an
// iterator (slot 0xA8), drains it (slots +8 / +0xC) and hands each element's slots 0x84, 0x5C
// and 0x84(1) to func_08A565C0, then releases the iterator.
GT_FUNCTION(0x08A54104u, func_08A54104, Word, (Game &game, u32 self, u32 object, u32 holder)) {
    u32 result = 0u;
    Frame frame(game, 0x50u);
    if (word(game, holder) == 0u) {
        u32 node = word(game, self + 0x44u);
        const u32 end = self + 0x3Cu;
        if (node == end) {
            return 0u;
        }
        for (;;) {
            const u32 entry = word(game, node + 0x14u);
            if (entry == 0u) gt_core_null_object_check(game);
            const u32 height = word(game, entry + 0x10u);
            const u32 direct = word(game, object + 0x1Cu);
            u32 total;
            if (direct != 0u) {
                total = direct + height;
            } else {
                const u32 owner = word(game, object + 0x18u);
                if (owner == 0u) gt_core_null_object_check(game);
                total = word(game, owner + 0xCu) + height;
            }
            const u32 member = word(game, node + 0x14u);
            if (member == 0u) gt_core_null_object_check(game);
            func_08A57B54(game, frame.at(0xCu), member + 0xCu, object + 0x18u, total);
            const u32 built = word(game, frame.at(0xCu));
            if (built == 0u) gt_core_null_object_check(game);
            func_08A56824(game, built, holder);
            gt_core_holder_destroy(game, frame.at(0xCu));
            const u32 next = func_08B5F16C(game, node); result = next;
            if (next == end) break;
            node = next;
        }
        return result;
    }
    const u32 first = word(game, holder);
    if (call_virtual(game, first, 0x90u, {first}).v0 == 0u) {
        return 0u;
    }
    const u32 start = word(game, holder);
    if (start == 0u) gt_core_null_object_check(game);
    call_virtual(game, start, 0xA8u, {frame.at(0x10u), start});
    for (;;) {
        const u32 current = word(game, frame.at(0x10u));
        if (current == 0u) gt_core_null_object_check(game);
        const u32 element = word(game, current + 0x14u);
        if (call_virtual(game, element, 8u, {element}).v0 == 0u) {
            return gt_core_holder_destroy(game, frame.at(0x10u));
        }
        call_virtual(game, element, 0xCu, {element});
        const u32 item = word(game, frame.at(0x10u));
        if (item == 0u) gt_core_null_object_check(game);
        const u32 member = word(game, item + 0x14u);
        func_08A76ABC(game, frame.at(0x14u), member + 4u);
        const u32 first_item = word(game, frame.at(0x14u));
        if (first_item == 0u) gt_core_null_object_check(game);
        call_virtual(game, first_item, 0x84u, {frame.at(4u), first_item, 0u});
        const u32 second_item = word(game, frame.at(4u));
        if (second_item == 0u) gt_core_null_object_check(game);
        call_virtual(game, second_item, 0x5Cu, {frame.at(8u), second_item});
        const u32 third_item = word(game, frame.at(0x14u));
        if (third_item == 0u) gt_core_null_object_check(game);
        call_virtual(game, third_item, 0x84u, {frame.at(0u), third_item, 1u});
        func_08A565C0(game, object, frame.at(8u), frame.at(0u));
        gt_core_holder_destroy(game, frame.at(0u));
        func_08A69D68(game, frame.at(8u));
        gt_core_holder_destroy(game, frame.at(4u));
        gt_core_holder_destroy(game, frame.at(0x14u));
    }
}

// Destructor: sets the vtable 0x08CB75B8, frees the member at +0x38 (func_08C1D728(member,
// *(member+8))), sets the vtable 0x08CB7440 and tail-calls func_08A7D4E4(self).
GT_FUNCTION(0x08A55058u, func_08A55058, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CB75B8u);
    func_08C1D728(game, self + 0x38u, word(game, self + 0x40u));
    put(game, self, 0x08CB7440u);
    frame.close();
    return func_08A7D4E4(game, self);
}

// func_08A52AB0(a0, 0x08CF6ED8), then tail-calls func_08A5524C with the same two arguments.
GT_FUNCTION(0x08A55338u, func_08A55338, Word, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    func_08A52AB0(game, self, 0x08CF6ED8u);
    frame.close();
    return func_08A5524C(game, self, argument_value);
}

// func_08A52AB0(a0, 0x08CF6ED8), then tail-calls func_08A55984 with the same two arguments.
GT_FUNCTION(0x08A55A70u, func_08A55A70, Word, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    func_08A52AB0(game, self, 0x08CF6ED8u);
    frame.close();
    return func_08A55984(game, self, argument_value);
}

// Stores the halfword returned by the virtual slot 0x38 of the object *(a2) (when not null)
// at *(a1+0x1C), or at *(*(a1+0x18)+0xC) when that word is null.
GT_FUNCTION(0x08A55B48u, func_08A55B48, Void, (Game &game, u32, u32 owner, u32 handle)) {
    Frame frame(game, 0x10u);
    u32 dest = word(game, owner + 0x1Cu);
    if (dest == 0u) {
        const u32 block = word(game, owner + 0x18u);
        if (block == 0u) gt_core_null_object_check(game);
        dest = word(game, block + 0xCu);
    }
    const u32 object = word(game, handle);
    if (object != 0u) {
        const u32 value = call_virtual(game, object, 0x38u, {object}).v0;
        put16(game, dest, value);
    }
}

// Buffer constructor: base func_08A5B828, vtable 0x08CD2100, +0xC data, +0x10 size, +0x14 name;
// without data it allocates `size` bytes with allocate(16, size) or func_08B35840, clears them
// with func_08B36018 and a missing name becomes 0x08B35254.
GT_FUNCTION(0x08A56018u, func_08A56018, Void, (Game &game, u32 self, u32 data, u32 size, u32 name, u32 allocate)) {
    Frame frame(game, 0x20u);
    func_08A5B828(game, self);
    put(game, self, 0x08CD2100u);
    put(game, self + 0x14u, name);
    put(game, self + 0x0Cu, data);
    put(game, self + 0x10u, size);
    if (data != 0u || size == 0u) return;
    const u32 allocated = allocate != 0u ? call_pointer(game, allocate, {16u, size}).v0
                                         : static_cast<u32>(gt_libc_memalign(game, 16u, size));
    put(game, self + 0x0Cu, allocated);
    gt_libc_memset(game, word(game, self + 0x0Cu), 0u, size);
    if (word(game, self + 0x14u) == 0u) put(game, self + 0x14u, 0x08B35254u);
}

// Same buffer constructor as func_08A56018, returning Word: v0 = 0x08CD2100 on the paths that
// do not allocate, else the result of func_08B36018, or 0x08B35254 when the name was null.
GT_FUNCTION(0x08A560DCu, func_08A560DC, Word, (Game &game, u32 self, u32 data, u32 size, u32 name, u32 allocate)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    func_08A5B828(game, self);
    put(game, self, 0x08CD2100u);
    put(game, self + 0x14u, name);
    put(game, self + 0x0Cu, data);
    put(game, self + 0x10u, size);
    if (data != 0u || size == 0u) return 0x08CD2100u;
    const u32 allocated = allocate != 0u ? call_pointer(game, allocate, {16u, size}).v0
                                         : static_cast<u32>(gt_libc_memalign(game, 16u, size));
    put(game, self + 0x0Cu, allocated);
    result = gt_libc_memset(game, allocated, 0u, size);
    if (word(game, self + 0x14u) == 0u) {
        put(game, self + 0x14u, 0x08B35254u);
        return 0x08B35254u;
    }
    return result;
}

// Tail-calls the virtual slot 0x12C of the object at *(a0+0x14) with (object, a0, a1); v0 holds
// the vtable when the callee starts.
GT_FUNCTION(0x08A5623Cu, func_08A5623C, Word, (Game &game, u32 self, u32 second)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, self + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    frame.close();
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x12Cu), {object, self, second}).v0;
}

} // namespace gt::game
