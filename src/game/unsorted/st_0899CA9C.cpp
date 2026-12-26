// Structured rewrites of functions from 0899CA9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0899CA9C {

using namespace gt::game::structured;

namespace {

// Releases a reference-counted string whose characters start at `text` (the header is 0xC bytes before them; the empty
// string is left alone). `sink` is the stack byte that the deallocation takes.
static void release_string_567(Runtime &rt, AllegrexContext &ctx, u32 text, u32 sink) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, sink});
}

} // namespace

} // namespace st_0899CA9C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0899CA9C;

// Destructor of `self`: resets its vtable, destroys the holders at +0x28 and +0x24, releases the object at +0x20 and
// ends in 0x089BA380.
GT_FUNCTION(0x0899CA9Cu, func_0899CA9C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBCAB0u);
        gt_core_holder_destroy(game, self + 0x28u);
        gt_core_holder_destroy(game, self + 0x24u);
        const u32 held = word(game, self + 0x20u);
        if (held != 0u) gt_core_object_release_weak(game, held);
    }
    return func_089BA380(game, self);
}

// Tells whether `code` (a1) belongs to a small set of character codes; which set depends on the answer of 0x0899D3CC.
GT_FUNCTION(0x0899D48Cu, func_0899D48C, Word, (Game &game, u32 a0, u32 code)) {
    Frame frame(game, 0x10u);
    const u32 mode = func_0899D3CC(game, a0);
    bool listed;
    if (mode != 0u) {
        if (code == 0xFEE7u) listed = true;
        else if (signed_of(code) > 0xFEE7) listed = code == 0xFF53u || code == 0xFF98u;
        else listed = code == 0xFEE5u;
    } else {
        if (code == 0xFF54u) listed = true;
        else if (signed_of(code) > 0xFF54) listed = code == 0xFF99u;
        else listed = code - 0xFEE6u < 2u;
    }
    return listed ? 1u : 0u;
}

// Initialises the object `self` on top of its base (0x089A2528): vtables, flags, default floats, four members at +0x160
// and the call of 0x0896A9C4 with the values 256 and 24.
GT_FUNCTION(0x0899D908u, func_0899D908, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_089A2528(game, self);

    const u32 flags = with_bit_field(word(game, self + 0x13Cu) | 3u, 0u, 2u, 5u);
    put(game, self, 0x08CCB5F8u);
    put(game, self + 0x38u, 0x08CCB850u);
    put(game, self + 0x13Cu, flags);
    put_float(game, self + 0x130u, 100.0f);
    put_float(game, self + 0x134u, 1.0f);
    put_float(game, self + 0x120u, 0.0f);
    put_float(game, self + 0x124u, 0.0f);
    put_float(game, self + 0x128u, 100.0f);
    put_float(game, self + 0x12Cu, 0.0f);
    put_float(game, self + 0x138u, 0.0f);
    put_float(game, self + 0x140u, 0.0f);
    put_float(game, self + 0x148u, 0.0f);
    put_float(game, self + 0x144u, 0.0f);
    put_float(game, self + 0x150u, 0.0f);
    put_float(game, self + 0x14Cu, 0.0f);
    put(game, self + 0x154u, 0u);
    put(game, self + 0x158u, 0u);
    put(game, self + 0x15Cu, 0u);

    func_08A76AA0(game, self + 0x160u);
    func_08A76AA0(game, self + 0x164u);
    func_08A76AA0(game, self + 0x168u);
    func_08A76AA0(game, self + 0x16Cu);

    put_float(game, frame.at(4u), 256.0f);
    put_float(game, frame.at(0u), 24.0f);
    func_0896A9C4(game, self, 0u, 0u, frame.at(4u), frame.at(0u));

    const u32 state = word(game, self + 0xE0u) | 0x20000u;
    const u32 options = word(game, self + 0x110u) & ~1u;
    put(game, self + 0x110u, options);
    put(game, self + 0xE0u, state);
}

// Returns the float at +0x24 of a 40-byte entry of the table at self+0xA8. The entry is the one numbered self+0xA4,
// counted from the end (the count comes from the virtual at +0x1C8) when the byte at self+0x8C is set.
GT_FUNCTION(0x089A0B28u, func_089A0B28, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 index;
    if (u8_at(game, self + 0x8Cu) != 0u) {
        const u32 count = call_virtual(game, self, 0x1C8u, {self}).v0;
        index = count - word(game, self + 0xA4u) - 1u;
    } else {
        index = word(game, self + 0xA4u);
    }
    const u32 table = word(game, self + 0xA8u);
    return float_at(game, table + index * 40u + 0x24u);
}

// Returns the float at +0x20 of a 40-byte entry of the table at self+0xA8. The entry is the one numbered self+0xA4,
// counted from the end (the count comes from the virtual at +0x1C8) when the byte at self+0x8C is set.
GT_FUNCTION(0x089A0DB4u, func_089A0DB4, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 index;
    if (u8_at(game, self + 0x8Cu) != 0u) {
        const u32 count = call_virtual(game, self, 0x1C8u, {self}).v0;
        index = count - word(game, self + 0xA4u) - 1u;
    } else {
        index = word(game, self + 0xA4u);
    }
    const u32 table = word(game, self + 0xA8u);
    return float_at(game, table + index * 40u + 0x20u);
}

// For an `index` below the count of `self` (virtual +0x1C8), passes that 40-byte entry of the list at self+0xA8 to
// 0x08BF5450. Otherwise builds a new entry on the stack and appends it to the list (0x08BF5120 when it is full).
GT_FUNCTION(0x089A2074u, func_089A2074, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x40u);
    const u32 list = self + 0xA8u;
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(call_virtual(game, self, 0x1C8u, {self}).v0)) {
        const u32 entry = word(game, list) + index * 40u;
        return func_08BF5450(game, list, entry + 0x28u, entry);
    }
    func_089D76A8(game, frame.at(0u));
    const u32 cursor = word(game, list + 4u);
    const u32 end = word(game, list + 8u);
    put(game, frame.at(0u), 0x08CCE6E0u);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x24u), 0u);
    if (cursor == end) {
        func_08BF5120(game, list, cursor, frame.at(0u));
    } else {
        u32 last = cursor;
        if (cursor != 0u) {
            for (u32 offset = 0u; offset < 0x28u; offset += 4u) put(game, cursor + offset, word(game, frame.at(offset)));
            last = word(game, list + 4u);
        }
        put(game, list + 4u, last + 0x28u);
    }
    put(game, frame.at(0u), 0x08CCE6E0u);
    return func_089D6684(game, frame.at(0u));
}

// Empties the list at self+0x13C, hands a two-word object {0x08CCE7C0, self} to the virtual at +0x134 and, when
// 0x089A3130 answers zero, calls 0x089A3868(self, 1, 0, 0).
GT_FUNCTION(0x089A4070u, func_089A4070, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 list = self + 0x13Cu;
    func_08BF5ADC(game, list);
    put(game, list + 4u, list);
    put(game, frame.at(0u), 0x08CCE7C0u);
    put(game, self + 0x13Cu, list);
    put(game, frame.at(4u), self);
    call_virtual(game, self, 0x134u, {self, frame.at(0u)});
    if (func_089A3130(game, self) == 0u) func_089A3868(game, self, 1u, 0.0f, 0.0f);
}

// Looks `key` (a2) up in the container at self+0x16C. Returns 0 when it is not there; else 1, after storing the found
// node's value in the holder `out` (a1) unless that holder is the node's own.
GT_FUNCTION(0x089A4284u, func_089A4284, Word, (Game &game, u32 self, u32 out, u32 key)) {
    Frame frame(game, 0x10u);
    const u32 node = func_08BF63A8(game, self + 0x16Cu, key);
    const bool found = self + 0x170u != node;
    if (found && out != node + 0x14u) gt_core_holder_reset(game, out, word(game, node + 0x14u));
    return found ? 1u : 0u;
}

// When the flags at self+0x138 allow it (bytes a2 zero, a3 and t0 non-zero, 0x089A4250 zero), makes a holder for `self`,
// offers `target` (a1) to its virtual +0x18 and, if accepted, runs 0x089A54A0. Early exits return 1.
GT_FUNCTION(0x089A5614u, func_089A5614, Word, (Game &game, u32 self, u32 target, u32 a2, u32 a3, u32 a4)) {
    u32 result = 0u;
    const u32 skip = a2 & 0xFFu;
    const u32 first_option = a3 & 0xFFu;
    const u32 second_option = a4 & 0xFFu;
    Frame frame(game, 0x20u);
    if ((word(game, self + 0x138u) & 5u) != 1u) return 1u;
    if (skip != 0u || first_option == 0u || second_option == 0u) return 1u;
    if ((result = func_089A4250(game, self, target)) != 0u) return result;

    const u32 holder = frame.at(0u);
    func_089E4C2C(game, holder, self);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    if (call_virtual(game, object, 0x18u, {object, target}).v0 != 0u) func_089A54A0(game, self, target, holder);
    return gt_core_holder_destroy(game, holder);
}

// Destructor of `self`: resets both vtables, frees the containers and members from +0x16C down to +0x13C, releases the
// three strings at +0x130, +0x12C and +0x128 and ends with the base destructor 0x089A29E4.
GT_FUNCTION(0x089A5AB0u, func_089A5AB0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CBAD20u);
    put(game, self + 0x38u, 0x08CBAF78u);
    func_08BF7980(game, self + 0x16Cu, word(game, self + 0x174u));
    func_08BF738C(game, self + 0x154u, word(game, self + 0x15Cu));
    gt_core_holder_destroy(game, self + 0x150u);
    const u32 held = word(game, self + 0x144u);
    if (held != 0u) gt_core_object_release_weak(game, held);
    func_08BF5ADC(game, self + 0x13Cu);
      // upper half of the empty string's address
    release_string_567(game.rt, game.ctx, word(game, self + 0x130u), frame.at(2u));
    release_string_567(game.rt, game.ctx, word(game, self + 0x12Cu), frame.at(1u));
    release_string_567(game.rt, game.ctx, word(game, self + 0x128u), frame.at(0u));
    return func_089A29E4(game, self);
}

// Constructor of `self` on top of 0x089A2528: vtables, name string, flags, two empty strings, the member at +0x150 and
// the two empty containers at +0x154 and +0x16C. Returns the flags word at +0x60 with bit 3 set.
GT_FUNCTION(0x089A5DD0u, func_089A5DD0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_089A2528(game, self);
    put(game, self, 0x08CBAD20u);
    put(game, self + 0x38u, 0x08CBAF78u);
    put(game, self + 0x120u, 0u);
    put(game, self + 0x124u, 0u);
    func_08B85EB8(game, self + 0x128u, 0x08CA4F10u, frame.at(0u));

    u32 mode = with_bit_field(word(game, self + 0x138u), 0u, 0u, 4u) | 0x10u;
    mode = with_bit_field(mode, 0u, 5u, 2u);
    put(game, self + 0x138u, mode);
    put(game, self + 0x130u, 0x08D74FDCu);
    put(game, self + 0x12Cu, 0x08D74FDCu);
    put(game, self + 0x134u, 0u);
    const u32 flag = u8_at(game, 0x08CF38F0u);
    const u32 ring = self + 0x13Cu;
    put(game, self + 0x13Cu, ring);
    mode = with_bit_field(with_bit_field(mode, flag, 7u, 1u) | 0x100u, 0u, 9u, 1u);
    put(game, self + 0x138u, mode);
    put(game, ring + 4u, ring);
    put(game, self + 0x144u, 0u);
    put(game, self + 0x148u, 0u);
    put(game, self + 0x14Cu, 0u);
    func_089F09DC(game, self + 0x150u, 0x08CF6ED8u);

    const u32 tree = self + 0x154u;
    const u32 other_tree = self + 0x16Cu;
    const u32 tree_header = self + 0x158u;
    const u32 other_header = self + 0x170u;
    put(game, tree + 0x14u, 0u);
    put(game, tree + 0x10u, tree_header);
    put(game, tree + 4u, 0u);
    put(game, tree + 8u, 0u);
    put(game, tree + 0xCu, tree_header);
    put(game, other_tree + 0x10u, other_header);
    put(game, other_tree + 4u, 0u);
    put(game, other_tree + 0x14u, 0u);
    put(game, other_tree + 8u, 0u);
    put(game, other_tree + 0xCu, other_header);
    put(game, self + 0x110u, word(game, self + 0x110u) | 1u);
    func_0896A824(game, self, 0u);

    const u32 result = word(game, self + 0x60u) | 8u;
    put(game, self + 0x60u, result);
    return result;
}

} // namespace gt::game
