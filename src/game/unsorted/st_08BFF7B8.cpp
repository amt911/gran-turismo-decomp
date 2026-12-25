// Structured rewrites of functions from 08BFF7B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BFF7B8 {

using namespace gt::game::structured;

// Calls the member bound at self+0x14/+0x18 (through the object's vtable when the offset's low bit is set) on holder[0],
// then the member at self+0x1C/+0x20 on the answer; stores the second answer in frame+4, builds a string at frame+8 from
// it, assigns it to output (a1) when different, destroys the string and releases the block at frame+4.
void func_08BFF7B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 function = word(rt, self + 0x14u);
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 callee = (adjust & 1u) != 0u ? word(rt, word(rt, target) + function) : function;
    const u32 answer = call_pointer(rt, ctx, callee, {target, function, object});
    const u32 second_adjust = word(rt, self + 0x20u);
    const u32 second_function = word(rt, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    const u32 second_callee = (second_adjust & 1u) != 0u ? word(rt, word(rt, second_target) + second_function) : second_function;
    give(ctx, (second_adjust & 1u) != 0u ? second_target : 0u);
    const u32 result = call(rt, ctx, second_callee, {second_target, second_adjust, answer});
    call(rt, ctx, 0x08B88F44u, {frame.at(4u), result});
    call(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    const u32 block = word(rt, frame.at(4u));
    give(ctx, 0x08D74FD0u);
    if (block - 0xCu != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(0u)});
    }
}

// Calls the member bound at self+0x14/+0x18 on holder[0], then the member at self+0x1C/+0x20 on the answer, which builds
// its result in frame+4; builds a string at frame+8 from it, assigns it to output (a1) when different, destroys the
// string and releases the block at frame+4.
void func_08C08F7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 function = word(rt, self + 0x14u);
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 callee = (adjust & 1u) != 0u ? word(rt, word(rt, target) + function) : function;
    const u32 answer = call_pointer(rt, ctx, callee, {target, function, object});
    const u32 second_adjust = word(rt, self + 0x20u);
    const u32 second_function = word(rt, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    const u32 second_callee = (second_adjust & 1u) != 0u ? word(rt, word(rt, second_target) + second_function) : second_function;
    give(ctx, (second_adjust & 1u) != 0u ? second_target : 0u);
    call(rt, ctx, second_callee, {frame.at(4u), second_target, answer});
    call(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    const u32 block = word(rt, frame.at(4u));
    give(ctx, 0x08D74FD0u);
    if (block - 0xCu != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(0u)});
    }
}

// Calls the member bound at binding+0x14/+0x18 on object (through its vtable when the offset's low bit is set, the
// pointer itself otherwise), then the member bound at binding+0x1C/+0x20 on the answer.
void func_08C0BCDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 offset = word(rt, binding + 0x18u);
    const u32 pointer = word(rt, binding + 0x14u);
    const u32 self = object + static_cast<u32>(signed_of(offset) >> 1);
    u32 target = pointer;
    u32 entry = 0u;
    if ((offset & 1u) != 0u) {
        entry = word(rt, self) + pointer;
        target = word(rt, entry);
    }
    give(ctx, entry);
    const u32 first = call(rt, ctx, target, {self, object, pointer, target});

    const u32 second_offset = word(rt, binding + 0x20u);
    const u32 second_pointer = word(rt, binding + 0x1Cu);
    const u32 second_self = first + static_cast<u32>(signed_of(second_offset) >> 1);
    u32 second_target = second_pointer;
    if ((second_offset & 1u) != 0u) second_target = word(rt, word(rt, second_self) + second_pointer);
    call_pointer(rt, ctx, second_target, {second_self, first});
}

// Builds a 0x24-byte node (0x08A5BC20) with vtable 0x08CCFC48, the word pair at *a2 at +0x14/+0x18 and the pair at *t0
// at +0x1C/+0x20, around a temporary at frame+8 (0x08A69B3C / 0x08A69D68), and stores it through *a0.
void func_08C0C0E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 first = word(rt, argument(ctx, 2));
    const u32 second = word(rt, argument(ctx, 2) + 4u);
    const u32 third = word(rt, argument(ctx, 4));
    const u32 fourth = word(rt, argument(ctx, 4) + 4u);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08A69B3Cu, {frame.at(8u)});
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A98220u, {node, frame.at(8u)});
    put(rt, node, 0x08CCFC48u);
    put(rt, node + 0x18u, second);
    put(rt, node + 0x14u, first);
    put(rt, node + 0x20u, fourth);
    put(rt, node + 0x1Cu, third);
    give(ctx, second);
    call(rt, ctx, 0x08A69D68u, {frame.at(8u), first, 0x08B80000u});
    put(rt, frame.at(0u), node);
    call(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {destination, frame.at(4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

// Constructor: calls 0x08C1A47C(self, a1, 1), stores the float argument (f12) at self+0x18 and puts the vtable 0x08CD1DD0 at self+0.
void func_08C1A4B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08C1A47Cu, {self, argument(ctx, 1), 1u});
    put_float(rt, self + 0x18u, value);
    put(rt, self, 0x08CD1DD0u);
    give(ctx, 0x08CD1DD0u);
}

// Constructor: calls 0x08C1A4FC(self, a1, 1), stores the low byte of a2 at self+0x18 and puts the vtable 0x08CD1DE8 at self+0.
void func_08C1A538(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C1A4FCu, {self, argument(ctx, 1), 1u});
    put8(rt, self + 0x18u, flag);
    put(rt, self, 0x08CD1DE8u);
    give(ctx, 0x08CD1DE8u);
}

} // namespace st_08BFF7B8
} // namespace gt::game

GT_DECOMP(0x08BFF7B8u, gt::game::st_08BFF7B8::func_08BFF7B8, gt::ReturnKind::Word);
GT_DECOMP(0x08C08F7Cu, gt::game::st_08BFF7B8::func_08C08F7C, gt::ReturnKind::Word);
GT_DECOMP(0x08C0BCDCu, gt::game::st_08BFF7B8::func_08C0BCDC, gt::ReturnKind::Word);
GT_DECOMP(0x08C0C0E4u, gt::game::st_08BFF7B8::func_08C0C0E4, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A4B8u, gt::game::st_08BFF7B8::func_08C1A4B8, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A538u, gt::game::st_08BFF7B8::func_08C1A538, gt::ReturnKind::Word);
