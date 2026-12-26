// Structured rewrites of functions from 089C5FE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x089C6610(first, second, &out, &out + 4); on a zero answer reports the error 0x08CF6ED8 through 0x08A44960(this, ...),
// otherwise hands the answer and the two output words to 0x08A44D9C(this, answer, word, byte). Returns `this`.
GT_FUNCTION(0x089C66F4u, func_089C66F4, Void, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    const u32 answer = func_089C6610(game, first, second, frame.at(0u), frame.at(4u));
    if (answer == 0u) {
        func_08A44960(game, self, 0x08CF6ED8u);
    } else {
        func_08A44D9C(game, self, answer, word(game, frame.at(4u)), u8_at(game, frame.at(0u)));
    }
}

// Serializes the object word at *argument into a string, feeds it to the formatter at object+0x40 and to the virtual +0x108
// of the slot sp+0x10, then reports through 0x089C79F0(object, 0x21, word, tail) and frees the temporary strings.
GT_FUNCTION(0x089C7CD4u, func_089C7CD4, Void, (Game &game, u32 object, u32 argument_ptr)) {
    Frame frame(game, 0x40u);
    const u32 head = frame.at(0xCu);
    const u32 word_slot = frame.at(0x10u);
    const u32 line = frame.at(0x14u);
    u32 value = word(game, argument_ptr);
    if (value == 0u) gt_core_null_object_check(game);
    func_08A923F4(game, head, value);
    func_089BB3A8(game, word_slot, head);
    gt_core_holder_destroy(game, head);
    if (word(game, word_slot) != 0u) {
        value = word(game, argument_ptr);
        if (value == 0u) gt_core_null_object_check(game);
        const u32 printed = func_08A7BDB0(game, value);
        func_08B85EB8(game, line, printed, frame.at(0x3u));
        const u32 owner = word(game, word_slot);
        if (owner == 0u) gt_core_null_object_check(game);
        call_virtual(game, owner, 0x108u, {owner, line});
        const u32 entry = word(game, object + 0x40u);
        if (entry == 0u) gt_core_null_object_check(game);
        value = word(game, argument_ptr);
        if (value == 0u) gt_core_null_object_check(game);
        const u32 serialized = func_08A7BCC0(game, value);
        const u32 output = frame.at(0x8u);
        func_089BAC2C(game, output, word_slot);
        func_08C00A44(game, entry, serialized, output);
        gt_core_holder_destroy(game, output);
        const u32 keep = word(game, word_slot);
        const u32 tail = frame.at(0x4u);
        func_08B85EB8(game, tail, 0x08C8CC2Cu, frame.at(0x2u));
        func_089C79F0(game, object, 0x21u, keep, tail);
        const u32 tail_data = word(game, tail);
        const u32 tail_header = tail_data - 0xCu;
        if (tail_header != 0x08D74FD0u) {
            const u32 left = func_08B60804(game, tail_data - 0x4u, 0xFFFFFFFFu);
            if (signed_of(left) <= 0) func_08B8542C(game, tail_header);
        }
        const u32 line_data = word(game, line);
        const u32 line_header = line_data - 0xCu;
        if (line_header != 0x08D74FD0u) {
            const u32 left = func_08B60804(game, line_data - 0x4u, 0xFFFFFFFFu);
            if (signed_of(left) <= 0) func_08B8542C(game, line_header);
        }
    }
    gt_core_holder_destroy(game, word_slot);
}

// Builds a 0x80-byte path string into a stack buffer from the two words at a2 and a3 (with the heap mutex held), links it
// into the global list at 0x08D69524 through 0x08C00EB8(self+0x48, &string), hands the node at +0x14 to the holder a1
// when the node differs from self+0x4C, and returns 1 in that case, 0 otherwise.
GT_FUNCTION(0x089C970Cu, func_089C970C, Word, (Game &game, u32 self, u32 holder, u32 first, u32 second)) {
    Frame frame(game, 0xB0u);
    const u32 buffer = frame.at(8u);
    gt_libc_page_heap_heap_lock(game, 0x08CF4E98u);
    const u32 index = func_08B49634(game, word(game, 0x08D69524u));
    gt_libc_snprintf(game, buffer, 0x80u, 0x08CA6664u, word(game, first), index, word(game, second));
    func_08B85EB8(game, frame.at(4u), buffer, frame.at(1u));
    const u32 node = func_08C00EB8(game, self + 0x48u, frame.at(4u));
    const u32 text = word(game, frame.at(4u));
    const u32 owned = text - 0xCu;
    if (owned != 0x08D74FD0u) {
        const s32 verdict = signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (verdict <= 0) func_08B8542C(game, owned);
    }
    u32 flag = 0u;
    if (node != self + 0x4Cu) {
        flag = 1u;
        if (node + 0x14u != holder) gt_core_holder_reset(game, holder, word(game, node + 0x14u));
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF4E98u);
    return flag;
}

// Constructor: runs the base 0x08A0D658(self), stores the vtable 0x08CC9FD8 and the table 0x08CCA230 at +0x38, sets the
// count at +0x120 to 2 and clears four sub-objects at +0x12C..+0x160. Leaves v0 = 2.
GT_FUNCTION(0x089CBA20u, func_089CBA20, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A0D658(game, self);
    put(game, self, 0x08CC9FD8u);
    put(game, self + 0x38u, 0x08CCA230u);
    put(game, self + 0x120u, 2u);
    put(game, self + 0x124u, 0u);
    put(game, self + 0x128u, 0u);
    put(game, self + 0x12Cu, 0u);
    put(game, self + 0x134u, 0u);
    put(game, self + 0x130u, 0u);
    put(game, self + 0x140u, 0u);
    put(game, self + 0x13Cu, 0u);
    put(game, self + 0x138u, 0u);
    put(game, self + 0x144u, 0u);
    put(game, self + 0x14Cu, 0u);
    put(game, self + 0x148u, 0u);
    put(game, self + 0x158u, 0u);
    put(game, self + 0x154u, 0u);
    put(game, self + 0x150u, 0u);
    put(game, self + 0x160u, 0u);
    put(game, self + 0x15Cu, 0u);
    return 2u;
}

// Calls 0x089CC040(&out, self) and 0x08B1ABB0(out), then drops the counted string at `out` (unless it is the empty block
// 0x08D74FD0: count 0x08B60804(out-4, -1), free with 0x08B8542C(header, sp) when it reaches zero). Returns the 0x08B1ABB0 result.
GT_FUNCTION(0x089CC068u, func_089CC068, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_089CC040(game, frame.at(0x4u), self);
    const u32 result = func_08B1ABB0(game, word(game, frame.at(0x4u)));
    const u32 pointer = word(game, frame.at(0x4u));
    const u32 block = pointer - 0xCu;
    if (block != 0x08D74FD0u) {
        const s32 left = signed_of(func_08B60804(game, pointer - 0x4u, 0xFFFFFFFFu));
        if (left <= 0) func_08B8542C(game, block);
    }
    return result;
}

// Destructor part: stores the vtable 0x08CCF240, releases the counted strings at +0x14, +0x10 and +0x0C (each unless its
// header is the empty block 0x08D74FD0, with the count call and free as in 0x089CC068), then calls 0x08A5BB5C(self).
GT_FUNCTION(0x089CC4C0u, func_089CC4C0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCF240u);
    const auto drop_string = [&](u32 address, u32 pad) {
        const u32 data = word(game, address);
        const u32 header = data - 0xCu;
        if (header == 0x08D74FD0u) return;
        const u32 count = func_08B60804(game, data - 0x4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) func_08B8542C(game, header);
    };
    drop_string(self + 0x14u, frame.at(0x2u));
    drop_string(self + 0x10u, frame.at(0x1u));
    drop_string(self + 0xCu, frame.at(0u));
    return func_08A5BB5C(game, self);
}

// Constructor: runs the base 0x08A5B828(self), stores the vtable 0x08CCF240 at +0 and the empty string 0x08D74FDC at
// +0x14, +0x0C and +0x10. Leaves v0 = 0x08CCF240 and v1 = 0x08D74FDC.
GT_FUNCTION(0x089CC760u, func_089CC760, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A5B828(game, self);
    const u32 empty = 0x08D74FD0u + 0xCu;
    put(game, self + 0x14u, empty);
    put(game, self, 0x08CCF240u);
    put(game, self + 0x0Cu, empty);
    put(game, self + 0x10u, empty);
    return 0x08CCF240u;
}

// Picks an output float at sp+0 for a4 (t0) when self[0x120] is zero, else for a3; asserts self[0x188] is non-null
// (0x08CA6984) and calls 0x0896A35C(object, 0, 0, a3, a4). v0 is the call's result and f0 the float written to sp+0.
GT_FUNCTION(0x089CD6ACu, func_089CD6AC, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 flag = word(game, self + 0x120u);
    const u32 object = word(game, self + 0x188u);
    if (object == 0u) gt_core_null_object_check(game);
    if (flag == 0u) {
        func_0896A35C(game, object, 0u, 0u, 0u, frame.at(0u));
    } else {
        func_0896A35C(game, object, 0u, 0u, frame.at(0u), 0u);
    }
    return float_at(game, frame.at(0u));
}

} // namespace gt::game
