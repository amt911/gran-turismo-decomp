// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Asks the object held at `source` for a value through the slot of its table; a missing object is reported first.
u32 member_value(Game &game, u32 source, u32 slot) {
    const u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, slot, {object}).v0;
}

} // namespace

// Stores the halfword answered by slot 0x48 of the object at `source` into self+0x14 and returns the whole answer.
GT_FUNCTION(0x08AB0178u, func_08AB0178, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 value = member_value(game, source, 0x48u);
    put16(game, self + 0x14u, value);
    return value;
}

// Seeks file `file` to its end, stores the size at `size_out` and rewinds. Returns 0, 0x80001000 for bad arguments or
// 0x80001063 when a seek fails.
GT_FUNCTION(0x08ACAE20u, func_08ACAE20, Word, (Game &game, u32, u32 file, u32 size_out)) {
    Frame frame(game, 0x10u);
    if (static_cast<s32>(file) < 0 || size_out == 0u) return 0x80001000u;
    const GuestResult size = call_address(game, 0x08C7A880u, {file, file, 0u, 0u, 2u});
    if (static_cast<s32>(size.v1) < 0) return 0x80001063u;
    put(game, size_out, size.v0);
    const GuestResult position = call_address(game, 0x08C7A880u, {file, 0u, 0u, 0u, 0u});
    return static_cast<s32>(position.v1) < 0 ? 0x80001063u : 0u;
}

// Builds a string record on the stack (text, length, callback 0x08B7B5D0, the five variable arguments) and passes it with the
// stream `to` and the format `form` to 0x08B7F220.
GT_FUNCTION(0x08B7B660u, func_08B7B660, Word, (Game &game, u32 to, u32 text, u32 form, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7)) {
    Frame frame(game, 0x90u);
    put(game, frame.at(0x7Cu), value3);
    put(game, frame.at(0x80u), value4);
    put(game, frame.at(0x84u), value5);
    put(game, frame.at(0x88u), value6);
    put(game, frame.at(0x8Cu), value7);
    put(game, frame.at(4u), text);
    put(game, frame.at(0x14u), text);
    put16(game, frame.at(0x10u), 4u);
    const u32 length = gt_libc_strlen(game, text);
    put(game, frame.at(0x18u), length);
    put(game, frame.at(0x24u), 0x08B7B5D0u);
    put(game, frame.at(8u), length);
    put(game, frame.at(0x34u), 0u);
    put(game, frame.at(0x48u), 0u);
    put(game, frame.at(0u), frame.at(0x7Cu));
    return func_08B7F220(game, to, frame.at(4u), form, frame.at(0x7Cu));
}

// Stores the word answered by slot 0x4C of the object at `source` into self+0x14 and returns it.
GT_FUNCTION(0x08B89EFCu, func_08B89EFC, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 value = member_value(game, source, 0x4Cu);
    put(game, self + 0x14u, value);
    return value;
}

// Copies the 0x30-byte records in [first, last) into the array at `destination`: the vtable word 0x08CCDE00 at +0, two words at
// +4 and +8 and floats at +0xC..+0x2C. A null destination slot is skipped.
GT_FUNCTION(0x08BE65E0u, func_08BE65E0, Void, (Game &game, u32 first, u32 last, u32 destination)) {
    for (u32 source = first; source != last; source += 0x30u, destination += 0x30u) {
        if (destination == 0u) continue;
        const float x = float_at(game, source + 0xCu);
        const float y = float_at(game, source + 0x10u);
        const u32 word4 = word(game, source + 4u);
        const u32 word8 = word(game, source + 8u);
        const float z = float_at(game, source + 0x14u);
        const float w = float_at(game, source + 0x18u);
        const float extra = float_at(game, source + 0x1Cu);
        put(game, destination + 4u, word4);
        put(game, destination + 8u, word8);
        put_float(game, destination + 0xCu, x);
        put_float(game, destination + 0x10u, y);
        put_float(game, destination + 0x14u, z);
        put_float(game, destination + 0x18u, w);
        put_float(game, destination + 0x1Cu, extra);
        put(game, destination, 0x08CCDE00u);
        for (u32 offset = 0x20u; offset <= 0x2Cu; offset += 4u) put_float(game, destination + offset, float_at(game, source + offset));
    }
}

} // namespace gt::game
