// Structured rewrites of functions from 08BE654C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE654C {

using namespace gt::game::structured;

// Copies `count` (a1) records of 0x30 bytes from the source (a2) to the cursor (a0), one after the other; a null cursor skips its
// copy. Each copy takes every word and float of the source except the first word, which becomes the vtable 0x08CCDE00.
// Returns 0x08CD0000, or the source word at +4 once a copy was made.
void func_08BE654C(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 vtable = 0x08CCDE00u;
    u32 record = argument(ctx, 0);
    give(ctx, 0x08CD0000u);
    if (count == 0u) return;
    for (u32 index = 0u; index < count; ++index) {
        if (record != 0u) {
            const u32 field_04 = word(rt, source + 4u);
            const u32 field_08 = word(rt, source + 8u);
            const float field_0c = float_at(rt, source + 0xCu);
            const float field_10 = float_at(rt, source + 0x10u);
            const float field_14 = float_at(rt, source + 0x14u);
            const float field_18 = float_at(rt, source + 0x18u);
            const float field_1c = float_at(rt, source + 0x1Cu);
            give(ctx, field_04);
            put(rt, record + 4u, field_04);
            put(rt, record + 8u, field_08);
            put_float(rt, record + 0xCu, field_0c);
            put_float(rt, record + 0x10u, field_10);
            put_float(rt, record + 0x14u, field_14);
            put_float(rt, record + 0x18u, field_18);
            put_float(rt, record + 0x1Cu, field_1c);
            put(rt, record, vtable);
            put_float(rt, record + 0x20u, float_at(rt, source + 0x20u));
            put_float(rt, record + 0x24u, float_at(rt, source + 0x24u));
            put_float(rt, record + 0x28u, float_at(rt, source + 0x28u));
            put_float(rt, record + 0x2Cu, float_at(rt, source + 0x2Cu));
        }
        record += 0x30u;
    }
}

// Copies the 0x28-byte records from the source (a0) up to end (a1) onto the array at dest (a2). A copied record gets the tag
// 0x08CCE6E0 at +0, the words at +4 and +8 and the floats up to +0x24. dest advances even when it is null (the copy is then
// skipped). Returns the advanced dest.
void func_08BE6B5C(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 dest = argument(ctx, 2);
    const u32 vtable = 0x08CCE6E0u;
    if (source != end) {
        do {
            if (dest != 0u) {
                const u32 field_04 = word(rt, source + 4u);
                const u32 field_08 = word(rt, source + 8u);
                const float field_0c = float_at(rt, source + 0xCu);
                const float field_10 = float_at(rt, source + 0x10u);
                const float field_14 = float_at(rt, source + 0x14u);
                const float field_18 = float_at(rt, source + 0x18u);
                const float field_1c = float_at(rt, source + 0x1Cu);
                put(rt, dest + 4u, field_04);
                put(rt, dest + 8u, field_08);
                put_float(rt, dest + 0xCu, field_0c);
                put_float(rt, dest + 0x10u, field_10);
                put_float(rt, dest + 0x14u, field_14);
                put_float(rt, dest + 0x18u, field_18);
                put_float(rt, dest + 0x1Cu, field_1c);
                const float field_20 = float_at(rt, source + 0x20u);
                const float field_24 = float_at(rt, source + 0x24u);
                put(rt, dest, vtable);
                put_float(rt, dest + 0x20u, field_20);
                put_float(rt, dest + 0x24u, field_24);
            }
            source += 0x28u;
            dest += 0x28u;
        } while (source != end);
    }
    give(ctx, dest);
}

// Calls 0x089D76A8 on a scratch object in the frame, then takes the record at index of the vector at self+0xA8 (40-byte records).
// Below the record count (count / 5) it goes to 0x08BE5DC0, otherwise index minus the count goes to 0x08BE6DB8. The scratch object
// gets the vtable 0x08CCE6E0 and 0x089D6684 destroys it; that call's result is returned.
void func_08BE7134(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 container = self + 0xA8u;
    const u32 vtable = 0x08CCE6E0u;
    GuestFrame frame(ctx, 0x40u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x089D76A8u, {temporary, index});
    const u32 begin = word(rt, self + 0xA8u);
    const u32 end = word(rt, container + 4u);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 3);
    const u32 limit = count / 5u;
    const u32 element = begin + index * 40u;
    put(rt, temporary, vtable);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x24u), 0u);
    if (index < limit) {
        call(rt, ctx, 0x08BE5DC0u, {container, element, end, temporary});
    } else {
        call(rt, ctx, 0x08BE6DB8u, {container, end, index - limit, temporary});
    }
    give(ctx, vtable);
    put(rt, temporary, vtable);
    call(rt, ctx, 0x089D6684u, {temporary});
}

// Sets the vtable 0x08CCBA90 at self (a0) and destroys the members at self+0x3C and self+0x38. Then 0x08B856B0 reads the range at
// self+0x2C..+0x34 into a frame buffer, the storage from its begin (size: the range rounded down to words) goes to 0x08A5BC54
// when begin is not null, and 0x08974124(self) ends the function.
void func_08BE75C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CCBA90u);
    call(rt, ctx, guest::holder_destroy, {self + 0x3Cu});
    call(rt, ctx, guest::holder_destroy, {self + 0x38u});
    const u32 range = self + 0x2Cu;
    call(rt, ctx, 0x08B856B0u, {word(rt, range), word(rt, range + 4u), frame.at(0u)});
    const u32 begin = word(rt, range);
    const u32 end = word(rt, range + 8u);
    const u32 bytes = static_cast<u32>(signed_of(end - begin) >> 2) << 2;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    call(rt, ctx, 0x08974124u, {self});
}

// Builds the default element on the frame (vtable 0x08CCFF88, eight 1.0 floats, -1 at +0x30 and +0x50) and inserts it at index into
// the vector at self+0xA8 (0x60-byte records): 0x08BE6244 below the record count (count / 3), else 0x08BE7DCC past the end.
// Then 0x089D6684 destroys the temporary, and its result is returned.
void func_08BE81A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 container = self + 0xA8u;
    const u32 vtable = 0x08CCFF88u;
    GuestFrame frame(ctx, 0x70u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x089D76A8u, {temporary, index});
    const u32 begin = word(rt, container);
    const u32 end = word(rt, container + 4u);
    const u32 limit = static_cast<u32>(signed_of(end - begin) >> 5) / 3u;
    put(rt, temporary, vtable);
    for (u32 offset = 0x20u; offset <= 0x2Cu; offset += 4u) put_float(rt, frame.at(offset), 1.0f);
    for (u32 offset = 0x40u; offset <= 0x4Cu; offset += 4u) put_float(rt, frame.at(offset), 1.0f);
    put(rt, frame.at(0x30u), 0xFFFFFFFFu);
    put(rt, frame.at(0x50u), 0xFFFFFFFFu);
    if (index < limit) {
        call(rt, ctx, 0x08BE6244u, {container, begin + index * 0x60u, end, temporary});
    } else {
        call(rt, ctx, 0x08BE7DCCu, {container, end, index - limit, temporary});
    }
    give(ctx, vtable);
    put(rt, temporary, vtable);
    call(rt, ctx, 0x089D6684u, {temporary});
}

// Copies `count` (a1) records of 0x40 bytes from the source (a2) to the destination (a0), one per step: the words at +4 and +8,
// five floats at +0xC..+0x1C and the vtable 0x08CCFC90 at +0, then 0x089FA280 on the halves at +0x20 and +0x30. A null destination
// skips its copy and still advances by 0x40. Returns the v0 of the last call (0x08CD0000 when no copy was made).
void func_08BE84CC(Runtime &rt, AllegrexContext &ctx) {
    u32 dest = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 vtable = 0x08CCFC90u;
    if (count == 0u) return;
    give(ctx, 0x08CD0000u);
    for (u32 index = 0u; index < count; ++index) {
        if (dest != 0u) {
            const u32 field_04 = word(rt, source + 4u);
            const u32 field_08 = word(rt, source + 8u);
            const float field_0c = float_at(rt, source + 0xCu);
            const float field_10 = float_at(rt, source + 0x10u);
            const float field_14 = float_at(rt, source + 0x14u);
            const float field_18 = float_at(rt, source + 0x18u);
            const float field_1c = float_at(rt, source + 0x1Cu);
            give(ctx, field_04);
            put(rt, dest + 4u, field_04);
            put(rt, dest + 8u, field_08);
            put_float(rt, dest + 0xCu, field_0c);
            put_float(rt, dest + 0x10u, field_10);
            put_float(rt, dest + 0x14u, field_14);
            put_float(rt, dest + 0x18u, field_18);
            put_float(rt, dest + 0x1Cu, field_1c);
            put(rt, dest, vtable);
            call(rt, ctx, 0x089FA280u, {dest + 0x20u, source + 0x20u});
            call(rt, ctx, 0x089FA280u, {dest + 0x30u, source + 0x30u});
        }
        dest += 0x40u;
    }
}

// Element `index` of the vector at self+0xA8 (64-byte records; begin word +0xA8, end word +0xAC). It runs 0x089D76A8 on a scratch
// object, stores the vtable 0x08CCFC90 in it and destroys the two halves at +0x20 and +0x30 with 0x089FA09C. The record is then
// inserted (0x08BE5CB8 below the count (end - begin) / 64, else 0x08BE8700), the halves are destroyed with 0x089F9B74 and
// 0x089D6684 destroys the scratch object; its result is returned.
void func_08BE8A4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 vector = self + 0xA8u;
    const u32 vtable = 0x08CCFC90u;
    GuestFrame frame(ctx, 0x60u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x089D76A8u, {temporary, index});
    put(rt, temporary, vtable);
    call(rt, ctx, 0x089FA09Cu, {frame.at(0x20u)});
    call(rt, ctx, 0x089FA09Cu, {frame.at(0x30u)});
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 6);
    if (index < count) {
        call(rt, ctx, 0x08BE5CB8u, {vector, begin + index * 64u, end, temporary});
    } else {
        call(rt, ctx, 0x08BE8700u, {vector, end, index - count, temporary});
    }
    give(ctx, vtable);
    put(rt, temporary, vtable);
    call(rt, ctx, 0x089F9B74u, {frame.at(0x30u)});
    call(rt, ctx, 0x089F9B74u, {frame.at(0x20u)});
    call(rt, ctx, 0x089D6684u, {temporary});
}

// Calls 0x08969B98 on self (a0) with the second argument, self, self+4 and two zeros, then returns self.
void func_08BE9218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    call(rt, ctx, 0x08969B98u, {value, self, self + 4u, 0u, 0u});
    give(ctx, self);
}

// Calls 0x0896A35C with the second argument, zeros, self as its fourth and self+4 as its fifth argument, then returns self.
void func_08BE93EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    call(rt, ctx, 0x0896A35Cu, {value, 0u, 0u, self, self + 4u});
    give(ctx, self);
}

// Calls 0x0896A35C on self (a0) with the second argument, self+4 and two zeros, then returns self.
void func_08BE9428(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    call(rt, ctx, 0x0896A35Cu, {value, self, self + 4u, 0u, 0u});
    give(ctx, self);
}

// Takes the float argument (f12) and the value 0x0896A35C writes to the frame, as value = out * -0.5 + f12, then calls
// 0x0896A9C4 on self (a0) with the frame slot holding value. Arguments: self in a0, a float in f12.
void func_08BE95AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 out = frame.at(0u);
    const u32 value = frame.at(0x10u);
    put_float(rt, value, float_argument(ctx, 0));
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, 0u, out});
    const float scaled = float_at(rt, out) * -0.5f;
    put_float(rt, value, scaled + float_at(rt, value));
    call(rt, ctx, 0x0896A9C4u, {self, 0u, value, 0u, 0u});
}

// Pointer-to-member call on this (a0) with ref (a1) and a2. The object is *ref moved by this[0x18] >> 1; the function is this[0x14],
// or the vtable entry at that offset when bit 0 of this[0x18] is set. Its result, moved by this[0x28] >> 1, is the object of the
// second function, this[0x24] (or its vtable entry when bit 0 of this[0x28] is set), which runs on that object and a frame
// filled by 0x08BE9098 from a2. Returns the second function's v0.
void func_08BEBECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 ref = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 flags = word(rt, self + 0x18u);
    const u32 object = word(rt, ref);
    const u32 field = word(rt, self + 0x14u);
    const u32 adjusted = object + static_cast<u32>(signed_of(flags) >> 1);
    u32 function = field;
    if ((flags & 1u) != 0u) function = word(rt, word(rt, adjusted) + field);
    const u32 result = call_pointer(rt, ctx, function, {adjusted, object, field, flags});
    const u32 second_flags = word(rt, self + 0x28u);
    const u32 target = result + static_cast<u32>(signed_of(second_flags) >> 1);
    const u32 second_field = word(rt, self + 0x24u);
    u32 second = second_field;
    if ((second_flags & 1u) != 0u) second = word(rt, word(rt, target) + second_field);
    call(rt, ctx, 0x08BE9098u, {frame.at(0u), extra});
    call(rt, ctx, second, {target, frame.at(0u)});
}

} // namespace st_08BE654C
} // namespace gt::game

GT_DECOMP(0x08BE654Cu, gt::game::st_08BE654C::func_08BE654C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE6B5Cu, gt::game::st_08BE654C::func_08BE6B5C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE7134u, gt::game::st_08BE654C::func_08BE7134, gt::ReturnKind::Word);
GT_DECOMP(0x08BE75C4u, gt::game::st_08BE654C::func_08BE75C4, gt::ReturnKind::Word);
GT_DECOMP(0x08BE81A0u, gt::game::st_08BE654C::func_08BE81A0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE84CCu, gt::game::st_08BE654C::func_08BE84CC, gt::ReturnKind::Word);
GT_DECOMP(0x08BE8A4Cu, gt::game::st_08BE654C::func_08BE8A4C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9218u, gt::game::st_08BE654C::func_08BE9218, gt::ReturnKind::Word);
GT_DECOMP(0x08BE93ECu, gt::game::st_08BE654C::func_08BE93EC, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9428u, gt::game::st_08BE654C::func_08BE9428, gt::ReturnKind::Word);
GT_DECOMP(0x08BE95ACu, gt::game::st_08BE654C::func_08BE95AC, gt::ReturnKind::Word);
GT_DECOMP(0x08BEBECCu, gt::game::st_08BE654C::func_08BEBECC, gt::ReturnKind::Word);
