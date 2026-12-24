// Structured rewrites of functions from 08BDE5B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDE5B0 {

using namespace gt::game::structured;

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
    GuestFrame frame(ctx, 0x20u);
    if (count == 0u) return;
    give(ctx, 0x08CD0000u);
    u32 index = 0u;
    do {
        ++index;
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
            give(ctx, field_04);
            put(rt, dest, vtable);
            call(rt, ctx, 0x089FA280u, {dest + 0x20u, source + 0x20u});
            call(rt, ctx, 0x089FA280u, {dest + 0x30u, source + 0x30u});
        }
        dest += 0x40u;
    } while (count != index);
}

// Calls 0x08969B98 with the second argument (a1) as its first argument and self (a0), self+4 and two zeros after it, then returns self.
void func_08BE9218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    call(rt, ctx, 0x08969B98u, {value, self, self + 4u, 0u, 0u});
    give(ctx, self);
}

// Calls 0x0896A35C with the second argument (a1) as its first argument and self (a0), self+4 and two zeros after it, then returns self.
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
    const float input = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 out = frame.at(0u);
    const u32 value = frame.at(0x10u);
    put_float(rt, value, input);
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, 0u, out});
    const float scaled = float_at(rt, out) * -0.5f;
    const float result = scaled + float_at(rt, value);
    put_float(rt, value, result);
    call(rt, ctx, 0x0896A9C4u, {self, 0u, value, 0u, 0u});
}

} // namespace st_08BDE5B0
} // namespace gt::game

GT_DECOMP(0x08BE81A0u, gt::game::st_08BDE5B0::func_08BE81A0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE84CCu, gt::game::st_08BDE5B0::func_08BE84CC, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9218u, gt::game::st_08BDE5B0::func_08BE9218, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9428u, gt::game::st_08BDE5B0::func_08BE9428, gt::ReturnKind::Word);
GT_DECOMP(0x08BE95ACu, gt::game::st_08BDE5B0::func_08BE95AC, gt::ReturnKind::Word);
