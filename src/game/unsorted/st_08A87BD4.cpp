// Structured rewrites of functions from 08A87BD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A87BD4 {

using namespace gt::game::structured;

namespace {

// Calls the virtual method `object->vtable[slot](object)` that returns its float result in f0.
static float call_virtual_float_377(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    call_virtual(rt, ctx, object, slot, {object});
    return ctx.fpr[0];
}

} // namespace

// Stores the float returned by the object's virtual slot 0x54 into self + 0x14; a1 points to the holder whose object is
// used, and a null object is reported to 0x08A5BB7C first.
void func_08A87BD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, argument(ctx, 1));
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB195Cu});
    put_float(rt, self + 0x14u, call_virtual_float_377(rt, ctx, object, 0x54u));
}

// a2 = mode, a3 = out. In mode 1: 0x08A87CD8 fills the text at frame+4, the object at word(out) is checked and its
// virtual +0x54 called; 0x08A87814(text, f12 = f0) runs; then the text holder is released. Always: 0x08A76AA0 fills
// frame+0, the holder is copied into self when self is not that slot, and the slot is released.
void func_08A87DC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 out = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode == 1u) {
        call(rt, ctx, 0x08A87CD8u, {frame.at(4u)});
        const u32 text = word(rt, frame.at(4u));
        if (text == 0u) call(rt, ctx, guest::null_object_check, {0x08CB19C4u});
        const u32 object = word(rt, out);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB195Cu});
        const float value = call_virtual_float_377(rt, ctx, object, 0x54u);
        call(rt, ctx, 0x08A87814u, {text}, {value});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    }
    call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    if (self != frame.at(0u)) {
        call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(0u))});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Makes a float holder from the float at self + 0x14 into a stack slot (0x08A87EEC), copies it to a1 (0x08A5BAD8)
// when a1 is not the slot, and releases the slot.
void func_08A887F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::new_float_object, {frame.at(0u)}, {float_at(rt, argument(ctx, 0) + 0x14u)});
    if (out != frame.at(0u)) {
        call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Calls the object's virtual slot 0x120 with a1, then 0x08B0C5C0(self + 0x20, 0, a1, 0); when bit 0 of word(self+0x18)
// is set, clears the words at self + 0x13C and self + 0x140.
void func_08A88F54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call_virtual(rt, ctx, self, 0x120u, {self, arg});
    call(rt, ctx, 0x08B0C5C0u, {self + 0x20u, 0u, arg, 0u});
    if ((word(rt, self + 0x18u) & 1u) != 0u) {
        put(rt, self + 0x13Cu, 0u);
        put(rt, self + 0x140u, 0u);
    }
}

// self = a0, out = a1. The child at self + 0x18 (null is reported to 0x08A5BB7C) runs its virtual +0x70(frame, child,
// self + 0x1C) filling a stack holder; the holder is copied into out when out is not that slot (0x08A5BAD8), then
// destroyed (0x08A5B9EC).
void func_08A8A464(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 child = word(rt, self + 0x18u);
    if (child == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1B8Cu});
    call_virtual(rt, ctx, child, 0x70u, {frame.at(0u), child, self + 0x1Cu});
    if (out != frame.at(0u)) {
        call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Takes the two words at self + 0x18 / +0x1C: 0x08B71C58(first, second, 0, 0xBCB00000); if that answer is positive,
// 0x08B71B30(first, second, 0, 0x3CB00000) runs and the result is 0 only when its answer is negative, else 1.
void func_08A8A9DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, self + 0x18u);
    const u32 second = word(rt, self + 0x1Cu);
    const s32 first_answer = static_cast<s32>(call(rt, ctx, 0x08B71C58u, {first, second, 0u, 0xBCB00000u}));
    u32 answer = 1u;
    if (first_answer > 0) {
        const s32 second_answer = static_cast<s32>(call(rt, ctx, 0x08B71B30u, {first, second, 0u, 0x3CB00000u}));
        answer = second_answer < 0 ? 0u : 1u;
    }
    give(ctx, answer);
}

// Allocates a 0x20-byte block (0x08A5BC20(0x20, 4)), fills it with 0x08A8A888(block, a2, a3), and passes self and a
// frame slot holding the block to 0x08A76AB4.
void func_08A8B098(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x20u, 4u});
    call(rt, ctx, 0x08A8A888u, {block, 4u, arg2, arg3});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}

// The pair at self + 0x18 / +0x1C becomes 0x08B71328(lo, hi, 0, 1.0) and is stored back; 0x08A8B098 fills a stack
// holder from that pair; when a1 is not the slot the holder is copied into a1 (0x08A5BAD8); the slot is released.
void func_08A8BB2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u64 pair = call_wide(rt, ctx, 0x08B71328u, {word(rt, self + 0x18u), word(rt, self + 0x1Cu), 0u, 0x3FF00000u});
    const u32 lo = static_cast<u32>(pair), hi = static_cast<u32>(pair >> 32);
    put(rt, self + 0x18u, lo);
    put(rt, self + 0x1Cu, hi);
    call(rt, ctx, 0x08A8B098u, {frame.at(0u), 4u, lo, hi});
    if (other != frame.at(0u)) {
        call(rt, ctx, guest::holder_reset, {other, word(rt, frame.at(0u))});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Same as 0x08A8BB2C with 0x08B712B0 in place of 0x08B71328.
void func_08A8BB9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u64 pair = call_wide(rt, ctx, 0x08B712B0u, {word(rt, self + 0x18u), word(rt, self + 0x1Cu), 0u, 0x3FF00000u});
    const u32 lo = static_cast<u32>(pair), hi = static_cast<u32>(pair >> 32);
    put(rt, self + 0x18u, lo);
    put(rt, self + 0x1Cu, hi);
    call(rt, ctx, 0x08A8B098u, {frame.at(0u), 4u, lo, hi});
    if (other != frame.at(0u)) {
        call(rt, ctx, guest::holder_reset, {other, word(rt, frame.at(0u))});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// a0 = self, a1 = out. node = word(out) (null reported to 0x08A5BB7C(0x08CB1C98)); 0x08B855E0(node + 0x10, self + 0x74)
// runs and node + 0x14 gets the word at self + 0x78; v0 is the call's answer.
void func_08A8C104(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 node = word(rt, out);
    if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1C98u});
    const u32 value = word(rt, self + 0x78u);
    call(rt, ctx, 0x08B855E0u, {node + 0x10u, self + 0x74u});
    put(rt, node + 0x14u, value);
}

} // namespace st_08A87BD4
} // namespace gt::game

GT_DECOMP(0x08A87BD4u, gt::game::st_08A87BD4::func_08A87BD4, gt::ReturnKind::Word);
GT_DECOMP(0x08A87DC4u, gt::game::st_08A87BD4::func_08A87DC4, gt::ReturnKind::Word);
GT_DECOMP(0x08A887F4u, gt::game::st_08A87BD4::func_08A887F4, gt::ReturnKind::Word);
GT_DECOMP(0x08A88F54u, gt::game::st_08A87BD4::func_08A88F54, gt::ReturnKind::Word);
GT_DECOMP(0x08A8A464u, gt::game::st_08A87BD4::func_08A8A464, gt::ReturnKind::Word);
GT_DECOMP(0x08A8A9DCu, gt::game::st_08A87BD4::func_08A8A9DC, gt::ReturnKind::Word);
GT_DECOMP(0x08A8B098u, gt::game::st_08A87BD4::func_08A8B098, gt::ReturnKind::Word);
GT_DECOMP(0x08A8BB2Cu, gt::game::st_08A87BD4::func_08A8BB2C, gt::ReturnKind::Word);
GT_DECOMP(0x08A8BB9Cu, gt::game::st_08A87BD4::func_08A8BB9C, gt::ReturnKind::Word);
GT_DECOMP(0x08A8C104u, gt::game::st_08A87BD4::func_08A8C104, gt::ReturnKind::Word);
