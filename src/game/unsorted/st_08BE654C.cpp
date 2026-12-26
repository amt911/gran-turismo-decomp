// Structured rewrites of functions from 08BE654C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies `count` (a1) records of 0x30 bytes from the source (a2) to the cursor (a0), one after the other; a null cursor skips its
// copy. Each copy takes every word and float of the source except the first word, which becomes the vtable 0x08CCDE00.
// Returns 0x08CD0000, or the source word at +4 once a copy was made.
GT_FUNCTION(0x08BE654Cu, func_08BE654C, Void, (Game &game, u32 record, u32 count, u32 source)) {
    const u32 vtable = 0x08CCDE00u;
    if (count == 0u) return;
    for (u32 index = 0u; index < count; ++index) {
        if (record != 0u) {
            const u32 field_04 = word(game, source + 4u);
            const u32 field_08 = word(game, source + 8u);
            const float field_0c = float_at(game, source + 0xCu);
            const float field_10 = float_at(game, source + 0x10u);
            const float field_14 = float_at(game, source + 0x14u);
            const float field_18 = float_at(game, source + 0x18u);
            const float field_1c = float_at(game, source + 0x1Cu);
            put(game, record + 4u, field_04);
            put(game, record + 8u, field_08);
            put_float(game, record + 0xCu, field_0c);
            put_float(game, record + 0x10u, field_10);
            put_float(game, record + 0x14u, field_14);
            put_float(game, record + 0x18u, field_18);
            put_float(game, record + 0x1Cu, field_1c);
            put(game, record, vtable);
            put_float(game, record + 0x20u, float_at(game, source + 0x20u));
            put_float(game, record + 0x24u, float_at(game, source + 0x24u));
            put_float(game, record + 0x28u, float_at(game, source + 0x28u));
            put_float(game, record + 0x2Cu, float_at(game, source + 0x2Cu));
        }
        record += 0x30u;
    }
}

// Copies the 0x28-byte records from the source (a0) up to end (a1) onto the array at dest (a2). A copied record gets the tag
// 0x08CCE6E0 at +0, the words at +4 and +8 and the floats up to +0x24. dest advances even when it is null (the copy is then
// skipped). Returns the advanced dest.
GT_FUNCTION(0x08BE6B5Cu, func_08BE6B5C, Void, (Game &game, u32 source, u32 end, u32 dest)) {
    const u32 vtable = 0x08CCE6E0u;
    if (source != end) {
        do {
            if (dest != 0u) {
                const u32 field_04 = word(game, source + 4u);
                const u32 field_08 = word(game, source + 8u);
                const float field_0c = float_at(game, source + 0xCu);
                const float field_10 = float_at(game, source + 0x10u);
                const float field_14 = float_at(game, source + 0x14u);
                const float field_18 = float_at(game, source + 0x18u);
                const float field_1c = float_at(game, source + 0x1Cu);
                put(game, dest + 4u, field_04);
                put(game, dest + 8u, field_08);
                put_float(game, dest + 0xCu, field_0c);
                put_float(game, dest + 0x10u, field_10);
                put_float(game, dest + 0x14u, field_14);
                put_float(game, dest + 0x18u, field_18);
                put_float(game, dest + 0x1Cu, field_1c);
                const float field_20 = float_at(game, source + 0x20u);
                const float field_24 = float_at(game, source + 0x24u);
                put(game, dest, vtable);
                put_float(game, dest + 0x20u, field_20);
                put_float(game, dest + 0x24u, field_24);
            }
            source += 0x28u;
            dest += 0x28u;
        } while (source != end);
    }
}

// Sets the vtable 0x08CCBA90 at self (a0) and destroys the members at self+0x3C and self+0x38. Then 0x08B856B0 reads the range at
// self+0x2C..+0x34 into a frame buffer, the storage from its begin (size: the range rounded down to words) goes to 0x08A5BC54
// when begin is not null, and 0x08974124(self) ends the function.
GT_FUNCTION(0x08BE75C4u, func_08BE75C4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCBA90u);
    gt_core_holder_destroy(game, self + 0x3Cu);
    gt_core_holder_destroy(game, self + 0x38u);
    const u32 range = self + 0x2Cu;
    func_08B856B0(game, word(game, range), word(game, range + 4u), frame.at(0u));
    const u32 begin = word(game, range);
    if (begin != 0u) func_08A5BC54(game, begin);
    return func_08974124(game, self);
}

// Element `index` of the vector at self+0xA8 (64-byte records; begin word +0xA8, end word +0xAC). It runs 0x089D76A8 on a scratch
// object, stores the vtable 0x08CCFC90 in it and destroys the two halves at +0x20 and +0x30 with 0x089FA09C. The record is then
// inserted (0x08BE5CB8 below the count (end - begin) / 64, else 0x08BE8700), the halves are destroyed with 0x089F9B74 and
// 0x089D6684 destroys the scratch object; its result is returned.
GT_FUNCTION(0x08BE8A4Cu, func_08BE8A4C, Word, (Game &game, u32 self, u32 index)) {
    const u32 vector = self + 0xA8u;
    const u32 vtable = 0x08CCFC90u;
    Frame frame(game, 0x60u);
    const u32 temporary = frame.at(0u);
    func_089D76A8(game, temporary);
    put(game, temporary, vtable);
    func_089FA09C(game, frame.at(0x20u));
    func_089FA09C(game, frame.at(0x30u));
    const u32 begin = word(game, vector);
    const u32 end = word(game, vector + 4u);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 6);
    if (index < count) {
        func_08BE5CB8(game, vector, begin + index * 64u, end);
    } else {
        func_08BE8700(game, vector, end, index - count, temporary);
    }
    put(game, temporary, vtable);
    func_089F9B74(game, frame.at(0x30u));
    func_089F9B74(game, frame.at(0x20u));
    return func_089D6684(game, temporary);
}

// Pointer-to-member call on this (a0) with ref (a1) and a2. The object is *ref moved by this[0x18] >> 1; the function is this[0x14],
// or the vtable entry at that offset when bit 0 of this[0x18] is set. Its result, moved by this[0x28] >> 1, is the object of the
// second function, this[0x24] (or its vtable entry when bit 0 of this[0x28] is set), which runs on that object and a frame
// filled by 0x08BE9098 from a2. Returns the second function's v0.
GT_FUNCTION(0x08BEBECCu, func_08BEBECC, Word, (Game &game, u32 self, u32 ref, u32 extra)) {
    Frame frame(game, 0x20u);
    const u32 flags = word(game, self + 0x18u);
    const u32 object = word(game, ref);
    const u32 field = word(game, self + 0x14u);
    const u32 adjusted = object + static_cast<u32>(signed_of(flags) >> 1);
    u32 function = field;
    if ((flags & 1u) != 0u) function = word(game, word(game, adjusted) + field);
    const u32 result = call_pointer(game, function, {adjusted, object, field, flags}).v0;
    const u32 second_flags = word(game, self + 0x28u);
    const u32 target = result + static_cast<u32>(signed_of(second_flags) >> 1);
    const u32 second_field = word(game, self + 0x24u);
    u32 second = second_field;
    if ((second_flags & 1u) != 0u) second = word(game, word(game, target) + second_field);
    func_08BE9098(game, frame.at(0u), extra);
    return call_address(game, second, {target, frame.at(0u)}).v0;
}

} // namespace gt::game
