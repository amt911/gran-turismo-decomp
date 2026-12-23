// Structured rewrites of functions from 08B0FAEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0FAEC {

using namespace gt::game::structured;

// Builds a block {0, 0, w0, w1} from the record at a3 and calls 0x08B0F840(a0, a1, a2, &block, t0 & 0xFF).
void func_08B0FBC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value0 = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 value2 = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    const u32 mode = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), word(rt, record));
    put(rt, frame.at(0xCu), word(rt, record + 4u));
    call(rt, ctx, 0x08B0F840u, {value0, value1, value2, frame.at(0u), mode});
}

// Copies the record at a3 to the top of a block {w0, w1, 0, 0} and calls 0x08B0F840(a0, a1, a2, &block, t0 & 0xFF).
void func_08B0FE24(Runtime &rt, AllegrexContext &ctx) {
    const u32 value0 = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 value2 = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    const u32 mode = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), word(rt, record));
    put(rt, frame.at(4u), word(rt, record + 4u));
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08B0F840u, {value0, value1, value2, frame.at(0u), mode});
}

// Builds a zeroed 16-byte block on the stack and calls 0x08B0F840(a0, a1, a2, &block, a3 & 0xFF).
void func_08B10048(Runtime &rt, AllegrexContext &ctx) {
    const u32 value0 = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 value2 = argument(ctx, 2);
    const u32 mode = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, frame.at(offset), 0u);
    call(rt, ctx, 0x08B0F840u, {value0, value1, value2, frame.at(0u), mode});
}

// Builds a 16-byte block {a2, a3} on the stack and calls 0x08B10048(a0, a1, &block, t0 & 0xFF).
void func_08B1007C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value0 = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 mode = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), second);
    call(rt, ctx, 0x08B10048u, {value0, value1, frame.at(0u), mode});
}

// Runs 0x08B2E924(self), then tail-calls the virtual method at slot 0x3C of self with self.
void func_08B102D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call(rt, ctx, 0x08B2E924u, {self});
    }
    const u32 table = word(rt, self);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x3Cu), {self});
}

} // namespace st_08B0FAEC
} // namespace gt::game

GT_DECOMP(0x08B0FBC8u, gt::game::st_08B0FAEC::func_08B0FBC8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0FE24u, gt::game::st_08B0FAEC::func_08B0FE24, gt::ReturnKind::Word);
GT_DECOMP(0x08B10048u, gt::game::st_08B0FAEC::func_08B10048, gt::ReturnKind::Word);
GT_DECOMP(0x08B1007Cu, gt::game::st_08B0FAEC::func_08B1007C, gt::ReturnKind::Word);
GT_DECOMP(0x08B102D0u, gt::game::st_08B0FAEC::func_08B102D0, gt::ReturnKind::Word);
