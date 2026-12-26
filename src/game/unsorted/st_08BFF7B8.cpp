// Structured rewrites of functions from 08BFF7B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls the member bound at self+0x14/+0x18 (through the object's vtable when the offset's low bit is set) on holder[0],
// then the member at self+0x1C/+0x20 on the answer; stores the second answer in frame+4, builds a string at frame+8 from
// it, assigns it to output (a1) when different, destroys the string and releases the block at frame+4.
GT_FUNCTION(0x08BFF7B8u, func_08BFF7B8, Void, (Game &game, u32 self, u32 output, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    const u32 adjust = word(game, self + 0x18u);
    const u32 function = word(game, self + 0x14u);
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 callee = (adjust & 1u) != 0u ? word(game, word(game, target) + function) : function;
    const u32 answer = call_pointer(game, callee, {target, function, object}).v0;
    const u32 second_adjust = word(game, self + 0x20u);
    const u32 second_function = word(game, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    const u32 second_callee = (second_adjust & 1u) != 0u ? word(game, word(game, second_target) + second_function) : second_function;
    low_word_before(game, (second_adjust & 1u) != 0u ? second_target : 0u);
    const u32 result = call_address(game, second_callee, {second_target, second_adjust, answer}).v0;
    func_08B88F44(game, frame.at(4u), result);
    func_08BE9EEC(game, frame.at(8u), frame.at(4u));
    if (output != frame.at(8u)) gt_core_holder_reset(game, output, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    const u32 block = word(game, frame.at(4u));
    if (block - 0xCu != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, block - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) func_08B8542C(game, block - 0xCu);
    }
}

// Calls the member bound at self+0x14/+0x18 on holder[0], then the member at self+0x1C/+0x20 on the answer, which builds
// its result in frame+4; builds a string at frame+8 from it, assigns it to output (a1) when different, destroys the
// string and releases the block at frame+4.
GT_FUNCTION(0x08C08F7Cu, func_08C08F7C, Void, (Game &game, u32 self, u32 output, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    const u32 adjust = word(game, self + 0x18u);
    const u32 function = word(game, self + 0x14u);
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 callee = (adjust & 1u) != 0u ? word(game, word(game, target) + function) : function;
    const u32 answer = call_pointer(game, callee, {target, function, object}).v0;
    const u32 second_adjust = word(game, self + 0x20u);
    const u32 second_function = word(game, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    const u32 second_callee = (second_adjust & 1u) != 0u ? word(game, word(game, second_target) + second_function) : second_function;
    low_word_before(game, (second_adjust & 1u) != 0u ? second_target : 0u);
    call_address(game, second_callee, {frame.at(4u), second_target, answer});
    func_08BE9EEC(game, frame.at(8u), frame.at(4u));
    if (output != frame.at(8u)) gt_core_holder_reset(game, output, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    const u32 block = word(game, frame.at(4u));
    if (block - 0xCu != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, block - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) func_08B8542C(game, block - 0xCu);
    }
}

// Calls the member bound at binding+0x14/+0x18 on object (through its vtable when the offset's low bit is set, the
// pointer itself otherwise), then the member bound at binding+0x1C/+0x20 on the answer.
GT_FUNCTION(0x08C0BCDCu, func_08C0BCDC, Word, (Game &game, u32 binding, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, binding + 0x18u);
    const u32 pointer = word(game, binding + 0x14u);
    const u32 self = object + static_cast<u32>(signed_of(offset) >> 1);
    u32 target = pointer;
    u32 entry = 0u;
    if ((offset & 1u) != 0u) {
        entry = word(game, self) + pointer;
        target = word(game, entry);
    }
    low_word_before(game, entry);
    const u32 first = call_address(game, target, {self, object, pointer, target}).v0;

    const u32 second_offset = word(game, binding + 0x20u);
    const u32 second_pointer = word(game, binding + 0x1Cu);
    const u32 second_self = first + static_cast<u32>(signed_of(second_offset) >> 1);
    u32 second_target = second_pointer;
    if ((second_offset & 1u) != 0u) second_target = word(game, word(game, second_self) + second_pointer);
    return call_pointer(game, second_target, {second_self, first}).v0;
}

// Builds a 0x24-byte node (0x08A5BC20) with vtable 0x08CCFC48, the word pair at *a2 at +0x14/+0x18 and the pair at *t0
// at +0x1C/+0x20, around a temporary at frame+8 (0x08A69B3C / 0x08A69D68), and stores it through *a0.
GT_FUNCTION(0x08C0C0E4u, func_08C0C0E4, Word, (Game &game, u32 destination, u32 a1, u32 a2, u32, u32 a4)) {
    const u32 first = word(game, a2);
    const u32 second = word(game, a2 + 4u);
    const u32 third = word(game, a4);
    const u32 fourth = word(game, a4 + 4u);
    Frame frame(game, 0x40u);
    func_08A69B3C(game, frame.at(8u), a1);
    const u32 node = func_08A5BC20(game, 0x24u, 4u);
    func_08A98220(game, node, frame.at(8u));
    put(game, node, 0x08CCFC48u);
    put(game, node + 0x18u, second);
    put(game, node + 0x14u, first);
    put(game, node + 0x20u, fourth);
    put(game, node + 0x1Cu, third);
    func_08A69D68(game, frame.at(8u));
    put(game, frame.at(0u), node);
    func_08A5D414(game, frame.at(4u), frame.at(0u));
    func_08A7C5C8(game, destination, frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

// Constructor: calls 0x08C1A47C(self, a1, 1), stores the float argument (f12) at self+0x18 and puts the vtable 0x08CD1DD0 at self+0.
GT_FUNCTION(0x08C1A4B8u, func_08C1A4B8, Void, (Game &game, u32 self, u32 a1, float value)) {
    Frame frame(game, 0x20u);
    func_08C1A47C(game, self, a1, 1u);
    put_float(game, self + 0x18u, value);
    put(game, self, 0x08CD1DD0u);
}

// Constructor: calls 0x08C1A4FC(self, a1, 1), stores the low byte of a2 at self+0x18 and puts the vtable 0x08CD1DE8 at self+0.
GT_FUNCTION(0x08C1A538u, func_08C1A538, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    func_08C1A4FC(game, self, a1, 1u);
    put8(game, self + 0x18u, flag);
    put(game, self, 0x08CD1DE8u);
}

} // namespace gt::game
