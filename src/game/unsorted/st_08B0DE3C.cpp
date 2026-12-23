// Structured rewrites of functions from 08B0DE3C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0DE3C {

using namespace gt::game::structured;

// (self): calls the virtual method at slot +8 of `self`'s vtable, then tail-calls its slot +0x10 with a0 = self.
void func_08B0DE3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, self, 8u, {self});
        target = word(rt, word(rt, self) + 0x10u);
    }
    tail_call(ctx, target, {self});
}

// (self): calls 0x08B34888 on the member at self + 4, clears the byte at self + 0xE8 and tail-calls 0x08B34B24 on the member.
void func_08B0E31C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 member = self + 4u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        call(rt, ctx, 0x08B34888u, {member});
        put8(rt, self + 0xE8u, 0u);
    }
    tail_call(ctx, 0x08B34B24u, {member});
}

// (self): installs the vtables at self + 0 and self + 0xF8, releases the part at +0xF8 through 0x08B1FD74 and tail-calls 0x08B0DDDC.
void func_08B0E8DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put(rt, self, 0x08CD7C68u);
        put(rt, self + 0xF8u, 0x08CD7C98u);
        call(rt, ctx, 0x08B1FD74u, {self + 0xF8u});
    }
    tail_call(ctx, 0x08B0DDDCu, {self});
}

// (self): installs the vtables at self + 0 and self + 0xF8, releases the part at +0xF8 through 0x08B1FD74 and tail-calls 0x08B0DDDC.
void func_08B0E920(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put(rt, self, 0x08CD7C68u);
        put(rt, self + 0xF8u, 0x08CD7C98u);
        call(rt, ctx, 0x08B1FD74u, {self + 0xF8u});
    }
    tail_call(ctx, 0x08B0DDDCu, {self});
}

// (record, source, pair): prepares the frame through 0x08B0CE58 / 0x08B0DC34, asks 0x08B0EA48 for an object built from `source`
// and the frame; when there is one, copies `pair` into the frame, sets the object's fields (+0x7C = 1, +0x94 = 9), runs 0x08B0DE3C
// on it, copies 12 words from object + 0xA8 and 3 words from object + 0xD8 into `record`, and passes it to 0x08B0EA58. 0x08B0DCA8
// closes the frame; returns `record`.
void func_08B0EE34(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    GuestFrame frame(ctx, 0x140u);
    const Saved saved(rt, ctx, frame, {{16u, 0x130u}, {17u, 0x134u}, {18u, 0x138u}, {31u, 0x13Cu}});
    call(rt, ctx, 0x08B0CE58u);
    call(rt, ctx, 0x08B0DC34u, {frame.at(0u)});
    const u32 object = call(rt, ctx, 0x08B0EA48u, {frame.at(0u), source});
    if (object != 0u) {
        put(rt, frame.at(0x120u), word(rt, pair));
        put(rt, frame.at(0x124u), word(rt, pair + 4u));
        put8(rt, frame.at(0x128u), 0u);
        put(rt, object + 0x7Cu, 1u);
        put(rt, object + 0x94u, 9u);
        call(rt, ctx, 0x08B0DE3Cu, {object});
        for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(rt, record + offset, word(rt, object + 0xA8u + offset));
        const u32 tail_middle = word(rt, object + 0xDCu);
        const u32 tail_end = word(rt, object + 0xE0u);
        put(rt, record + 0x30u, word(rt, object + 0xD8u));
        put(rt, record + 0x34u, tail_middle);
        put(rt, record + 0x38u, tail_end);
        call(rt, ctx, 0x08B0EA58u, {object, tail_middle, object + 0xD8u, record + 0x30u});
    }
    call(rt, ctx, 0x08B0DCA8u, {frame.at(0u)});
    give(ctx, record);
}

// (record, source, pair): as 0x08B0EE34 with the value 5 stored at object + 0x94.
void func_08B0F608(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    GuestFrame frame(ctx, 0x140u);
    const Saved saved(rt, ctx, frame, {{16u, 0x130u}, {17u, 0x134u}, {18u, 0x138u}, {31u, 0x13Cu}});
    call(rt, ctx, 0x08B0CE58u);
    call(rt, ctx, 0x08B0DC34u, {frame.at(0u)});
    const u32 object = call(rt, ctx, 0x08B0EA48u, {frame.at(0u), source});
    if (object != 0u) {
        put(rt, frame.at(0x120u), word(rt, pair));
        put(rt, frame.at(0x124u), word(rt, pair + 4u));
        put8(rt, frame.at(0x128u), 0u);
        put(rt, object + 0x7Cu, 1u);
        put(rt, object + 0x94u, 5u);
        call(rt, ctx, 0x08B0DE3Cu, {object});
        for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(rt, record + offset, word(rt, object + 0xA8u + offset));
        const u32 tail_middle = word(rt, object + 0xDCu);
        const u32 tail_end = word(rt, object + 0xE0u);
        put(rt, record + 0x30u, word(rt, object + 0xD8u));
        put(rt, record + 0x34u, tail_middle);
        put(rt, record + 0x38u, tail_end);
        call(rt, ctx, 0x08B0EA58u, {object, tail_middle, object + 0xD8u, record + 0x30u});
    }
    call(rt, ctx, 0x08B0DCA8u, {frame.at(0u)});
    give(ctx, record);
}

// (record, -, value = 2 words, ranges = 2 pairs, t0 = mode byte): 0x08B0EA48 builds the record; when it is set, the object at
// record + 0x54 gets its vtable slot +8 called, and the returned item takes the mode byte at +0x14, the value at +0x28/+0x2C and a
// zero at +0x30. Clears record + 0x7C, copies the first range (when non-zero) to record + 0x6C/+0x70 and the second to +0x74/+0x78.
// Returns the record.
void func_08B0F840(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 4) & 0xFFu;
    const u32 value = argument(ctx, 2);
    const u32 ranges = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 record = call(rt, ctx, 0x08B0EA48u, {argument(ctx, 0), argument(ctx, 1)});
    if (record != 0u) {
        const u32 owner = word(rt, record + 0x54u);
        const u32 item = call_virtual(rt, ctx, owner, 8u, {owner});
        put8(rt, item + 0x30u, 0u);
        put8(rt, item + 0x14u, mode);
        put(rt, item + 0x28u, word(rt, value));
        put(rt, item + 0x2Cu, word(rt, value + 4u));
        put(rt, record + 0x7Cu, 0u);
        if (word(rt, ranges) != 0u) {
            put(rt, record + 0x6Cu, word(rt, ranges));
            put(rt, record + 0x70u, word(rt, ranges + 4u));
        }
        if (word(rt, ranges + 8u) != 0u) {
            put(rt, record + 0x74u, word(rt, ranges + 8u));
            put(rt, record + 0x78u, word(rt, ranges + 0xCu));
        }
    }
    give(ctx, record);
}

// (record, a1, a2, a3 = mode byte): calls 0x08B0F840 with a zero 2-word value, `a3 & 0xFF` as t0 and no ranges (a3 = the frame
// pointer, which holds two zero words there).
void func_08B0F8F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{31u, 0x10u}});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08B0F840u, {argument(ctx, 0), argument(ctx, 1), frame.at(0u), frame.at(0u), mode});
}

} // namespace st_08B0DE3C
} // namespace gt::game

GT_DECOMP(0x08B0DE3Cu, gt::game::st_08B0DE3C::func_08B0DE3C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0E31Cu, gt::game::st_08B0DE3C::func_08B0E31C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0E8DCu, gt::game::st_08B0DE3C::func_08B0E8DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B0E920u, gt::game::st_08B0DE3C::func_08B0E920, gt::ReturnKind::Word);
GT_DECOMP(0x08B0EE34u, gt::game::st_08B0DE3C::func_08B0EE34, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F608u, gt::game::st_08B0DE3C::func_08B0F608, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F840u, gt::game::st_08B0DE3C::func_08B0F840, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F8F0u, gt::game::st_08B0DE3C::func_08B0F8F0, gt::ReturnKind::Word);
