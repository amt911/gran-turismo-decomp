// Structured rewrites of functions from 08A24A2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A24A2C {

using namespace gt::game::structured;

// Forwards to 0x08A24584(a1, word at a0+0x38) when the flag byte at a0+0x41 is set; otherwise returns with v0 = 0.
void func_08A24A2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = argument(ctx, 0) + 0x34u;
    const u32 target = argument(ctx, 1);
    const u32 flag = u8_at(rt, member + 0xDu);
    if (flag != 0u) tail_call(ctx, 0x08A24584u, {target, word(rt, member + 4u)});
    give(ctx, flag);
}

// Forwards to 0x08A24584(a1, word at a0+0x14) when the flag byte at a0+0x1D is set; otherwise returns with v0 = 0.
void func_08A24AE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = argument(ctx, 0) + 0x10u;
    const u32 target = argument(ctx, 1);
    const u32 flag = u8_at(rt, member + 0xDu);
    if (flag != 0u) tail_call(ctx, 0x08A24584u, {target, word(rt, member + 4u)});
    give(ctx, flag);
}

// Builds the string of an integer (0x08B2DE38 into a 0x100-byte buffer) at frame+4 via 0x08B85EB8, copies it to
// frame+8 with 0x08A6D2D4, resets the destination `self` to it unless it already is frame+8, destroys the temp,
// then releases the string data (v1 = it) unless it is the static empty string 0x08D74FD0.
void func_08A29BEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x120u);
    Saved(rt, ctx, frame, {{16u, 0x110u}, {17u, 0x114u}, {18u, 0x118u}, {31u, 0x11Cu}});
    const u32 text = frame.at(4u);
    const u32 copied = frame.at(8u);
    const u32 integer = call(rt, ctx, 0x08B2DE38u, {frame.at(0xCu), 0x100u});
    call(rt, ctx, 0x08B85EB8u, {text, integer, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {copied, text});
    if (self != copied) call(rt, ctx, guest::holder_reset, {self, word(rt, copied)});
    call(rt, ctx, guest::holder_destroy, {copied});
    const u32 data = word(rt, text);
    const u32 block = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (block == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
}

// When the object's flag 0x200 at +0x58 is set, clears +0x28 and passes f12 = (+0x68 + 14) * +0x24 to 0x08A4CF24;
// otherwise returns with v0 = 0.
void func_08A4D764(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    if ((word(rt, object + 0x58u) & 0x200u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const float spacing = float_at(rt, object + 0x68u) + 14.0f;
    put(rt, object + 0x28u, 0u);
    const float scale = psp_mul(spacing, float_at(rt, object + 0x24u));
    call(rt, ctx, 0x08A4CF24u, {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)}, {scale});
}

} // namespace st_08A24A2C
} // namespace gt::game

GT_DECOMP(0x08A24A2Cu, gt::game::st_08A24A2C::func_08A24A2C, gt::ReturnKind::Word);
GT_DECOMP(0x08A24AE4u, gt::game::st_08A24A2C::func_08A24AE4, gt::ReturnKind::Word);
GT_DECOMP(0x08A29BECu, gt::game::st_08A24A2C::func_08A29BEC, gt::ReturnKind::Word);
GT_DECOMP(0x08A4D764u, gt::game::st_08A24A2C::func_08A4D764, gt::ReturnKind::Word);
