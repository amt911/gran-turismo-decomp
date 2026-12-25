// Structured rewrites of functions from 088FB274 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088FB274 {

using namespace gt::game::structured;

namespace {

// Reverses the four bytes of a word: the records these two lookups read are stored big-endian (`wsbw`).
static u32 byte_swapped_743(u32 value) {
    return __builtin_bswap32(value);
}

} // namespace

// Gets the object from virtual slot +0x34 of `self` with a and b, then forwards (a, b) to 0x0890640C on its member at
// +0x34 unless the object is null or its owner's +0x2C is set. v0 is the owner's +0x2C test result on the early exits.
void func_088FBDC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call_virtual(rt, ctx, self, 0x34u, {self, a, b});
    }
    give(ctx, object);
    if (object == 0u) return;
    const u32 owner = word(rt, object + 4u);
    const u32 flag = word(rt, owner + 0x2Cu);
    give(ctx, flag);
    if (flag != 0u) return;
    tail_call(ctx, 0x0890640Cu, {object + 0x34u, a, b});
}

// Tail call to 0x088FBE8C with (1, 0xFFFF).
void func_088FBF4C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088FBE8Cu, {1u, 0xFFFFu});
}

// Reads a big-endian word from the table at global 0x08CE9EF8 indexed by the member at object+0x14.
void func_088FD9AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = word(rt, 0x08CE9EF8u);
    const u32 base = byte_swapped_743(word(rt, argument(ctx, 0) + 0x14u)) + (index << 2);
    give(ctx, byte_swapped_743(word(rt, base)));
}

// Calls 0x088FDB9C(self, n - 1) when 0x088FDA84(self, n - 1) is non-zero (n = 0x088FDA60()), else returns 0.0f.
void func_088FDC18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 last = call(rt, ctx, 0x088FDA60u, {self}) - 1u;
        if (call(rt, ctx, 0x088FDA84u, {self, last}) != 0u) {
            tail_call(ctx, 0x088FDB9Cu, {self, last});
            return;
        }
    }
    give_float(ctx, 0.0f);
}

// Same lookup as 0x088FD9AC: a big-endian word from the table at 0x08CE9EF8 indexed by object+0x14.
void func_088FDDD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = word(rt, 0x08CE9EF8u);
    const u32 base = byte_swapped_743(word(rt, argument(ctx, 0) + 0x14u)) + (index << 2);
    give(ctx, byte_swapped_743(word(rt, base)));
}

// Tail call to 0x089004E4 with (1, 0xFFFF).
void func_089005A4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089004E4u, {1u, 0xFFFFu});
}

// Builds a message (name at frame+0xC, body at frame+0x18) from self+0xC, sends it through the handler at target (or
// the static default 0x08D75878, initialised under the guard 0x08D75290), applies the reply, then calls 0x089000CC(self)
// and destroys the message.
void func_089005B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 payload = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 name = frame.at(0xCu);
    const u32 message = frame.at(0x18u);
    call(rt, ctx, 0x08BBD250u, {name, self + 0xCu});
    call(rt, ctx, 0x08B196B8u, {message, name, payload, 0u});
    call(rt, ctx, 0x08B18A98u, {name});
    const u32 handler = word(rt, target);
    u32 receiver;
    if (handler != 0u) {
        receiver = call_virtual(rt, ctx, handler, 8u, {handler});
    } else {
        if (u8_at(rt, 0x08D75290u) == 0u) {
            if (call(rt, ctx, 0x08B6441Cu, {0x08D75290u}) != 0u) {
                put(rt, 0x08D75878u + 4u, 0u);
                put(rt, 0x08D75878u + 8u, 0u);
                put(rt, 0x08D75878u, 0u);
                call(rt, ctx, 0x08B64494u, {0x08D75290u});
            }
        }
        receiver = 0x08D75878u;
    }
    const u32 reply = call(rt, ctx, 0x08B18F18u, {receiver});
    if (reply != 0u) {
        const u32 result = frame.at(0u);
        call(rt, ctx, 0x08B19244u, {result, reply, target});
        call(rt, ctx, 0x08B18BF0u, {message, result});
        call(rt, ctx, 0x08B18A98u, {result});
    }
    call(rt, ctx, 0x089000CCu, {self});
    call(rt, ctx, 0x08B18A98u, {message});
}

} // namespace st_088FB274
} // namespace gt::game

GT_DECOMP(0x088FBDC0u, gt::game::st_088FB274::func_088FBDC0, gt::ReturnKind::Word);
GT_DECOMP(0x088FBF4Cu, gt::game::st_088FB274::func_088FBF4C, gt::ReturnKind::Word);
GT_DECOMP(0x088FD9ACu, gt::game::st_088FB274::func_088FD9AC, gt::ReturnKind::Word);
GT_DECOMP(0x088FDC18u, gt::game::st_088FB274::func_088FDC18, gt::ReturnKind::Float);
GT_DECOMP(0x088FDDD4u, gt::game::st_088FB274::func_088FDDD4, gt::ReturnKind::Word);
GT_DECOMP(0x089005A4u, gt::game::st_088FB274::func_089005A4, gt::ReturnKind::Word);
GT_DECOMP(0x089005B0u, gt::game::st_088FB274::func_089005B0, gt::ReturnKind::Word);
