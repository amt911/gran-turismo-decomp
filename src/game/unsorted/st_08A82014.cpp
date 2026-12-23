// Structured rewrites of functions from 08A82014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A82014 {

using namespace gt::game::structured;

// Tail-calls 0x08A823E4 with the pointer stored at 0x08CFF4AC; leaves 0x08D00000 in v0 as the asm does.
void func_08A82588(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A823E4u, {word(rt, 0x08CFF4ACu)});
}

// Tail-calls 0x08A82DEC with (1, 0xFFFF).
void func_08A82E3C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A82DECu, {1u, 0xFFFFu});
}

// Adds the virtual slot 0x40 of the object in `holder` (+0, checked) to the 64-bit field at self+0x18, builds a value object
// from the sum through 0x08A83160 and assigns it to `target` (a1) with holder_reset, then destroys the temporary.
void func_08A833DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 object = word(rt, argument(ctx, 3));
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    GuestFrame frame(ctx, 0x30u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
    const u32 added_low = call_virtual(rt, ctx, object, 0x40u, {object});
    const u32 added_high = given_high(ctx);
    const u32 sum_low = low + added_low;
    const u32 sum_high = high + added_high + (sum_low < low ? 1u : 0u);
    call(rt, ctx, 0x08A83160u, {frame.at(0u), 0u, sum_low, sum_high});
    if (target != frame.at(0u)) call(rt, ctx, guest::holder_reset, {target, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Tail-calls 0x08A841F4 with the pointer stored at 0x08CFF4C8; leaves 0x08D00000 in v0 as the asm does.
void func_08A84394(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A841F4u, {word(rt, 0x08CFF4C8u)});
}

// Formats the 64-bit value at source+0x18 through a string stream on the stack, assigns the text to `result` (a0), releases
// the stream buffer and returns `result`.
void func_08A843A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 stream = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {stream});
    call(rt, ctx, 0x08AAB940u, {stream, 0u, word(rt, source + 0x18u), word(rt, source + 0x1Cu)});
    const u32 text = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {result, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    give(ctx, result);
}

// Tail-calls 0x08A84510 with (1, 0xFFFF).
void func_08A84560(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A84510u, {1u, 0xFFFFu});
}

// Tail-calls 0x08A84B28 with the pointer stored at 0x08CFF4E4; leaves 0x08D00000 in v0 as the asm does.
void func_08A84C80(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A84B28u, {word(rt, 0x08CFF4E4u)});
}

// Tail-calls 0x08A84D94 with (1, 0xFFFF).
void func_08A84DE4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A84D94u, {1u, 0xFFFFu});
}

// Tail-calls 0x08A84DF0 with the pointer stored at 0x08CFF500; leaves 0x08D00000 in v0 as the asm does.
void func_08A84ED4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A84DF0u, {word(rt, 0x08CFF500u)});
}

// Sets the vtable at self+0 to 0x08CBEA58, calls virtual slot +4 of the object at self+0x14 when it is set, then tail-calls
// 0x08A780B0(self).
void func_08A85278(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0x14u);
    put(rt, self, 0x08CBEA58u);
    if (object != 0u) call_virtual(rt, ctx, object, 4u, {object});
    tail_call(ctx, 0x08A780B0u, {self});
}

} // namespace st_08A82014
} // namespace gt::game

GT_DECOMP(0x08A82588u, gt::game::st_08A82014::func_08A82588, gt::ReturnKind::Word);
GT_DECOMP(0x08A82E3Cu, gt::game::st_08A82014::func_08A82E3C, gt::ReturnKind::Word);
GT_DECOMP(0x08A833DCu, gt::game::st_08A82014::func_08A833DC, gt::ReturnKind::Word);
GT_DECOMP(0x08A84394u, gt::game::st_08A82014::func_08A84394, gt::ReturnKind::Word);
GT_DECOMP(0x08A843A0u, gt::game::st_08A82014::func_08A843A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A84560u, gt::game::st_08A82014::func_08A84560, gt::ReturnKind::Word);
GT_DECOMP(0x08A84C80u, gt::game::st_08A82014::func_08A84C80, gt::ReturnKind::Word);
GT_DECOMP(0x08A84DE4u, gt::game::st_08A82014::func_08A84DE4, gt::ReturnKind::Word);
GT_DECOMP(0x08A84ED4u, gt::game::st_08A82014::func_08A84ED4, gt::ReturnKind::Word);
GT_DECOMP(0x08A85278u, gt::game::st_08A82014::func_08A85278, gt::ReturnKind::Word);
