// Structured rewrites of functions from 08A695F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards the constants 1 and 0xFFFF to 0x08A695A0.
GT_FUNCTION(0x08A695F0u, func_08A695F0, Word, (Game &game)) {
    return func_08A695A0(game, 1u, 0xFFFFu);
}

// Loads the field at +0x14 of the object, then the word at +4 of that field, and forwards it to 0x08B77BF4.
GT_FUNCTION(0x08A695FCu, func_08A695FC, DoubleWord, (Game &game, u32 a0)) {
    const u32 field = word(game, a0 + 0x14u);
    const u32 inner = word(game, field + 4u);
    return func_08B77BF4(game, inner);
}

// Creates a value through 0x08AACAF8(table 0x08CFF060), stores it at self, and when non-null hands it to 0x08A69638.
GT_FUNCTION(0x08A69654u, func_08A69654, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 value = func_08AACAF8(game, 0x08CFF060u, a1);
    put(game, self, value);
    if (value != 0u) { frame.close(); func_08A69638(game, value); }
}

// Stores the node into the slot and takes a reference on it (0x08A69638) when it is not null.
GT_FUNCTION(0x08A69798u, func_08A69798, Void, (Game &game, u32 a0, u32 node)) {
    put(game, a0, node);
    if (node != 0u) func_08A69638(game, node);
}

// Stores the node into the slot and takes a reference on it (0x08A69638) when it is not null.
GT_FUNCTION(0x08A697B4u, func_08A697B4, Void, (Game &game, u32 a0, u32 node)) {
    put(game, a0, node);
    if (node != 0u) func_08A69638(game, node);
}

// Builds a value from holder->+0 (via its virtual +0x5C into frame +4), wraps a 0x18-byte block constructed with it (vtable
// 0x08CB6B88, 0x08A6972C at +0x14) in a temporary holder (0x08A76AB4 / 0x08A76ABC), destroys the temporary and the frame
// value, and returns result.
GT_FUNCTION(0x08A69D84u, func_08A69D84, Word, (Game &game, u32 result, u32, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 value = frame.at(4u);
    const u32 temporary = frame.at(8u);
    u32 object = word(game, holder);
    if (object == 0u) {
        gt_core_null_object_check(game);
        object = word(game, holder);
    }
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x5Cu);
    call_pointer(game, method, {value, object});
    const u32 block = func_08A5BC20(game, 0x18u, 4u);
    func_08A76ACC(game, block);
    put(game, block, 0x08CB6B88u);
    func_08A6972C(game, block + 0x14u, value);
    put(game, frame.at(0u), block);
    func_08A76AB4(game, temporary, frame.at(0u));
    func_08A76ABC(game, result, temporary);
    gt_core_holder_destroy(game, temporary);
    func_08A69D68(game, value);
    return result;
}

// Returns *slot when null; otherwise tail-calls 0x08A69D3C with it (v0 holds the loaded pointer).
GT_FUNCTION(0x08A6A220u, func_08A6A220, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    if (object != 0u) func_08A69D3C(game, object);
}

// Loads the object at 0x08CFF320 into a0 and tail-calls 0x08A6A94C; v0 holds 0x08D00000.
GT_FUNCTION(0x08A6AB5Cu, func_08A6AB5C, Word, (Game &game)) {
    const u32 object = word(game, 0x08CFF320u);
    return func_08A6A94C(game, object);
}

// Forwards the constants 1 and 0xFFFF to 0x08A6ACFC.
GT_FUNCTION(0x08A6AD4Cu, func_08A6AD4C, Word, (Game &game)) {
    return func_08A6ACFC(game, 1u, 0xFFFFu);
}

// Loads the object at 0x08CFF33C into a0 and tail-calls 0x08A6B044; v0 holds 0x08D00000.
GT_FUNCTION(0x08A6B154u, func_08A6B154, Word, (Game &game)) {
    const u32 object = word(game, 0x08CFF33Cu);
    return func_08A6B044(game, object);
}

// Calls 0x08A9FB90(object->+0x14, frame_zero) with a zeroed stack word and returns its result.
GT_FUNCTION(0x08A6C004u, func_08A6C004, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, a0 + 0x14u);
    put(game, frame.at(0u), 0u);
    return func_08A9FB90(game, object, frame.at(0u));
}

// Calls 0x08A9FCD8(object->+0x14, frame_zero) with a zeroed stack word and returns its result.
GT_FUNCTION(0x08A6C110u, func_08A6C110, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, a0 + 0x14u);
    put(game, frame.at(0u), 0u);
    return func_08A9FCD8(game, object, frame.at(0u));
}

} // namespace gt::game
