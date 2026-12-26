// Structured rewrites of functions from 08C16480 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C16480 {

using namespace gt::game::structured;

namespace {

// Assigns one 0x2C-byte heap element (two words, two 16-byte groups, one last word) and returns that last word.
static u32 copy_element_666(Runtime &rt, u32 destination, u32 source) {
    const u32 first_word = word(rt, source);
    const u32 second_word = word(rt, source + 4u);
    put(rt, destination, first_word);
    put(rt, destination + 4u, second_word);
    for (const u32 group : {8u, 0x18u}) {
        if (destination == source) break;
        const u32 x = word(rt, source + group), y = word(rt, source + group + 4u);
        const u32 z = word(rt, source + group + 8u), w = word(rt, source + group + 0xCu);
        put(rt, destination + group, x);
        put(rt, destination + group + 4u, y);
        put(rt, destination + group + 8u, z);
        put(rt, destination + group + 0xCu, w);
    }
    const u32 last_word = word(rt, source + 0x28u);
    put(rt, destination + 0x28u, last_word);
    return last_word;
}

} // namespace

} // namespace st_08C16480
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C16480;

// Heap push of 0x2C-byte elements: moves parents down from `hole` (no higher than `top`) while the comparator object says so,
// then stores *value there. Arguments: first, hole, top, value, comparator.
GT_FUNCTION(0x08C16480u, func_08C16480, Void, (Game &game, u32 first, s32 hole, s32 top, u32 value, u32 comparator)) {
    Frame frame(game, 0x20u);
    s32 parent = (hole - 1) / 2;
    while (top < hole) {
        const u32 parent_element = first + static_cast<u32>(parent) * 44u;
        if (func_08A15D54(game, comparator, parent_element, value) == 0u) break;
        copy_element_666(game, first + static_cast<u32>(hole) * 44u, parent_element);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    (void)(copy_element_666(game, first + static_cast<u32>(hole) * 44u, value));
}

// Heap repair: walks the hole down to a leaf through the children the comparator picks, then pushes a stack copy of *value
// back up with a copy of the comparator. Arguments: first, hole, length, value, comparator.
GT_FUNCTION(0x08C174D4u, func_08C174D4, Void, (Game &game, u32 first, u32 top, s32 length, u32 value, u32 comparator)) {
    Frame frame(game, 0xB0u);
    u32 hole = top;
    u32 child = top * 2u + 2u;
    while (signed_of(child) < length) {
        const u32 left = child - 1u;
        const u32 chosen =
            func_08A15D54(game, comparator, first + child * 44u, first + left * 44u) != 0u ? left : child;
        copy_element_666(game, first + hole * 44u, first + chosen * 44u);
        hole = chosen;
        child = chosen * 2u + 2u;
    }
    if (child == static_cast<u32>(length)) {
        copy_element_666(game, first + hole * 44u, first + (child - 1u) * 44u);
        hole = child - 1u;
    }

    const u32 value_copy = frame.at(4u);
    for (u32 offset = 0u; offset <= 0x28u; offset += 4u) put(game, value_copy + offset, word(game, value + offset));
    const u32 comparator_copy = frame.at(0x30u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, comparator_copy + offset, word(game, comparator + offset));
    const u32 flag_10 = u8_at(game, comparator + 0x10u);
    const u32 flag_11 = u8_at(game, comparator + 0x11u);
    put8(game, comparator_copy + 0x10u, flag_10);
    put8(game, comparator_copy + 0x11u, flag_11);
    for (u32 offset = 0x14u; offset <= 0x38u; offset += 4u) put(game, comparator_copy + offset, word(game, comparator + offset));

    // The comparator's vector of 16-byte entries (at +0x3C) is copied into new storage.
    const u32 vector_copy = comparator_copy + 0x3Cu;
    const u32 bytes = (word(game, comparator + 0x40u) - word(game, comparator + 0x3Cu)) & ~15u;
    put(game, vector_copy, 0u);
    put(game, vector_copy + 4u, 0u);
    put(game, vector_copy + 8u, 0u);
    const u32 storage = func_08A5BC20(game, bytes, 4u);
    const u32 source_end = word(game, comparator + 0x40u);
    const u32 source_begin = word(game, comparator + 0x3Cu);
    put(game, vector_copy + 8u, storage + bytes);
    put(game, vector_copy, storage);
    put(game, vector_copy + 4u, storage);
    const u32 end = func_08C15F9C(game, source_begin, source_end, storage);
    const u32 field_48 = word(game, comparator + 0x48u);
    put(game, vector_copy + 4u, end);
    put(game, comparator_copy + 0x48u, field_48);

    func_08C16480(game, first, hole, top, value_copy, comparator_copy);
    func_08BF5B28(game, word(game, vector_copy), word(game, vector_copy + 4u));
    const u32 block = word(game, vector_copy);
    if (block != 0u) func_08A5BC54(game, block);
}

// When count > 0, calls the member function pointer at *holder on the object 0x08A23C8C answers for a1, passing the float
// that 0x08A87824 derives from the object looked up with a3. Arguments: -, a1, count, key, holder.
GT_FUNCTION(0x08C194B8u, func_08C194B8, Void, (Game &game, u32, u32 source, s32 count, u32 key, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 outer = frame.at(4u);
    const u32 function = word(game, holder);
    const u32 adjustment = word(game, holder + 4u);
    if (count <= 0) return;
    func_08A23C8C(game, outer, source);
    const u32 base = word(game, outer);
    const u32 self = base + static_cast<u32>(signed_of(adjustment) >> 1);
    u32 target = function;
    if ((adjustment & 1u) != 0u) {
        const u32 entry = word(game, self) + function;
        target = word(game, entry);
    }
    func_08A87CD8(game, frame.at(0u), key);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    const float amount = func_08A87824(game, object);
    call_address(game, target, {self}, {amount});
    gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, outer);
}

// Forwards to virtual +0xC of the object at +0x14, with the low byte of a1; nothing without an object.
GT_FUNCTION(0x08C1A114u, func_08C1A114, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x14u);
    const u32 flag = a1 & 0xFFu;
    if (object == 0u) return;
    const u32 table = word(game, object);
    call_address(game, word(game, table + 0xCu), {object, flag});
}

// Forwards to virtual +8 of the object at +0x14 for its float; 0.0 without an object.
GT_FUNCTION(0x08C1A13Cu, func_08C1A13C, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x14u);
    if (object == 0u) return 0.0f;
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 8u), {object}).f0;
}

// Forwards to virtual +8 of the object at +0x14; 0 without an object.
GT_FUNCTION(0x08C1A18Cu, func_08C1A18C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x14u);
    if (object == 0u) return 0u;
    const u32 method = word(game, word(game, object) + 8u);
    return call_pointer(game, method, {object}).v0;
}

// Constructor: base 0x08B1E2D4, vtable 0x08CD1D40, +0x14 cleared, then 0x08B1E1C0 on the object.
GT_FUNCTION(0x08C1A1E4u, func_08C1A1E4, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08B1E2D4(game, self, a1);
        put(game, self, 0x08CD1D40u);
        put(game, self + 0x14u, 0u);
    }
    func_08B1E1C0(game, self);
}

// Constructor: base 0x08B1E2D4, vtable 0x08CD1DA0, +0x14 cleared, then 0x08B1E1C0 on the object.
GT_FUNCTION(0x08C1A254u, func_08C1A254, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08B1E2D4(game, self, a1);
        put(game, self, 0x08CD1DA0u);
        put(game, self + 0x14u, 0u);
    }
    func_08B1E1C0(game, self);
}

// Constructor: base 0x08B1E2D4, vtable 0x08CD1DB8, +0x14 cleared, then 0x08B1E1C0 on the object.
GT_FUNCTION(0x08C1A28Cu, func_08C1A28C, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08B1E2D4(game, self, a1);
        put(game, self, 0x08CD1DB8u);
        put(game, self + 0x14u, 0u);
    }
    func_08B1E1C0(game, self);
}

// Constructor: base 0x08B1E334 (object, a1, low byte of a2), vtable 0x08CD1D40, +0x14 cleared, then 0x08B1E1C0.
GT_FUNCTION(0x08C1A47Cu, func_08C1A47C, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        func_08B1E334(game, self, a1, a2 & 0xFFu);
        put(game, self, 0x08CD1D40u);
        put(game, self + 0x14u, 0u);
    }
    func_08B1E1C0(game, self);
}

// Constructor: base 0x08B1E334 (object, a1, low byte of a2), vtable 0x08CD0E18, +0x14 cleared, then 0x08B1E1C0.
GT_FUNCTION(0x08C1A4FCu, func_08C1A4FC, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        func_08B1E334(game, self, a1, a2 & 0xFFu);
        put(game, self, 0x08CD0E18u);
        put(game, self + 0x14u, 0u);
    }
    func_08B1E1C0(game, self);
}

} // namespace gt::game
