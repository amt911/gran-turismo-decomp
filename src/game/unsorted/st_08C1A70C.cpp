// Structured rewrites of functions from 08C1A70C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Allocates a 0x14-byte object (0x08B62344) and initialises it (0x08C19CEC) from the word at a0+0xC and the byte at
// a0+0x18; returns the new object.
GT_FUNCTION(0x08C1A70Cu, func_08C1A70C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, self + 0xCu);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08C19CEC(game, object, owner, u8_at(game, self + 0x18u));
    return object;
}

// Writes into the 0x100-byte ring buffer of the record (a0, buffer at +0x10, write offset at +4, fill count at +0xC) at
// most a2 bytes from a1, limited by the free space and wrapping at 0x100; returns the number of bytes written.
GT_FUNCTION(0x08C1B60Cu, func_08C1B60C, Void, (Game &game, u32 record, u32 source, u32 requested)) {
    const u32 space = 0x100u - word(game, record + 0xCu);
    const u32 limit = requested < space ? requested : space;
    if (limit != 0u) {
        const u32 offset = word(game, record + 4u);
        u32 remaining = limit + offset;
        u32 write = record + 0x10u + offset;
        if (remaining >= 0x100u) {
            const u32 to_end = 0x100u - offset;
            for (u32 i = 0u; i != to_end; ++i) {
                put8(game, write, u8_at(game, source));
                source += 1u;
                write += 1u;
            }
            remaining -= 0x100u;
            write = record + 0x10u;
            if (remaining != 0u) {
                for (u32 i = 0u; i != remaining; ++i) {
                    put8(game, write, u8_at(game, source));
                    source += 1u;
                    write += 1u;
                }
            }
        } else {
            for (u32 i = 0u; i != limit; ++i) {
                put8(game, write, u8_at(game, source));
                source += 1u;
                write += 1u;
            }
        }
        put(game, record + 4u, remaining);
        put(game, record + 0xCu, word(game, record + 0xCu) + limit);
    }
}

// Tail-calls the virtual method at vtable offset 0xC of the object at *a0.
GT_FUNCTION(0x08C1F5E8u, func_08C1F5E8, Word, (Game &game, u32 object)) {
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0xCu);
    low_word_before(game, table);
    return call_address(game, method, {object}).v0;
}

// Looks up the holder for a1 (0x08A61594); if the object at *holder is not null, tail-calls its virtual method at vtable
// offset 0xC0 with (object, holder); otherwise returns the holder in v0.
GT_FUNCTION(0x08C2016Cu, func_08C2016C, Word, (Game &game, u32, u32 value)) {
    u32 holder;
    {
        Frame frame(game, 0x10u);
        holder = func_08A61594(game, value);
    }
    const u32 object = word(game, holder);
    if (object == 0u) {
        return holder;
    }
    const u32 method = word(game, word(game, object) + 0xC0u);
    low_word_before(game, word(game, object));
    return call_address(game, method, {object, holder}).v0;
}

// With value = a1: calls 0x08A6158C twice (the first answer is kept); the object at the second answer's word 0 is
// reported when null (0x08A5BB7C), runs its virtual method at offset 0xC4 with the first answer, then tail-calls
// 0x08A61584(value, first answer).
GT_FUNCTION(0x08C201ACu, func_08C201AC, Word, (Game &game, u32, u32 value)) {
    u32 first, holder;
    {
        Frame frame(game, 0x10u);
        first = func_08A6158C(game, value);
        holder = func_08A6158C(game, value);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xC4u, {object, first});
    }
    return func_08A61584(game, value, first);
}

// Takes the object at *a1 (reported when null through 0x08A5BB7C(0x08CB06B8)), calls its virtual method at offset 0x48
// and stores the low half of the answer at a0+0x14; returns the answer.
GT_FUNCTION(0x08C24790u, func_08C24790, Word, (Game &game, u32 self, u32 a1)) {
    const u32 object = word(game, a1);
    Frame frame(game, 0x10u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x48u, {object}).v0;
    put16(game, self + 0x14u, value);
    return value;
}

// Builds a string local at the frame from t0 (0x08A76ABC), calls the member pointer at self+0x14 (offset at self+0x18,
// low bit = virtual) on the object *a2, then the member pointer at self+0x1C (offset at self+0x20) on the first result
// with the string, and destroys the string (0x08A5B9EC).
GT_FUNCTION(0x08C2626Cu, func_08C2626C, Word, (Game &game, u32 self, u32, u32 object_holder, u32, u32 text)) {
    Frame frame(game, 0x20u);
    func_08A76ABC(game, frame.at(0u), text);
    const u32 object = word(game, object_holder);
    const u32 pointer = word(game, self + 0x14u);
    const u32 adjust = word(game, self + 0x18u);
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 function = (adjust & 1u) != 0u ? word(game, word(game, target) + pointer) : pointer;
    const u32 result = call_address(game, function, {target, adjust, pointer, function}).v0;
    const u32 adjust2 = word(game, self + 0x20u);
    const u32 target2 = result + static_cast<u32>(signed_of(adjust2) >> 1);
    const u32 pointer2 = word(game, self + 0x1Cu);
    const u32 function2 = (adjust2 & 1u) != 0u ? word(game, word(game, target2) + pointer2) : pointer2;
    call_pointer(game, function2, {target2, frame.at(0u)});
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Resets the object a0: sets its vtable to 0x08CD4108, resets the part at +0xC (0x08C00860), destroys the part at +8
// (0x08A5B9EC), sets the vtable to 0x08CD1F30 and tail-calls 0x08A5B9EC on the part at +4.
GT_FUNCTION(0x08C2815Cu, func_08C2815C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD4108u);
        func_08C00860(game, self + 0xCu, word(game, self + 0x14u));
        gt_core_holder_destroy(game, self + 8u);
        put(game, self, 0x08CD1F30u);
    }
    return gt_core_holder_destroy(game, self + 4u);
}

} // namespace gt::game
