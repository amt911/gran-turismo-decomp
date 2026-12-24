// New batch main-3459 (draft for the formal proof, tools.equiv). Structured C from tools.disasm; no route reaches these, so the
// proof is the gate. Every path of the asm is kept, including the early returns; calls pass the argument registers the asm sets.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3459_p52 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

}  // namespace

// 0x08B82FFC: when the word at 0x08D72E4C is 1, calls 0x08C7ABB8 on the four words of the table at 0x08D740D8.., then clears three
// words; v0 = 0x80440002, or 0 after the clear.

// 0x08AE91CC (a0 = object): walks the chain from object+0x1C while the link's word +8 is not negative; each node is ORed with the
// object's flags (+0xC, mask 0x160) and its halfword +0x5C takes the object's +0x10 halfword +0x70.

// 0x08B181E0 (a0 = self): clears self+0x1874, calls 0x08B24D6C, the vtable slot +0x18, then 0x08B7B2E4 on self+0x1878. Result 2
// returns self; result 0 calls 0x08B25968 first; then the vtable slot +0x1C with a1 = 1 gives v0.

// 0x089A1298 (a0 = object): stores vtable 0x08CCB3F0 and +0x38 0x08CCB5DC; then the shared range reset (shift 3, constructor 0x08BE5C0C).

// 0x08AAEAAC (a0 = object): vtable 0x08CD5618; the range at +0x3C is constructed by 0x08C2ADCC, released and reset (shift 2) on 0x08A5BC54,
// then 0x08C2AE10 on (object+0x24, word +0x2C) and 0x08AAE904 on the object.

// 0x089DA2EC: count_then_call with the final call 0x089D7640.

// 0x089DA3E4: count_then_call with the final call 0x089D75D8.

// 0x08A75C80 (a0 = object, a1 = range pointer): resets the object, allocates the range size (rounded down to 4) through 0x08A5BC20,
// and fills it through 0x08C250A0 with a3 = the frame's scratch word; v0 = that result.

// 0x08AE753C (a0 = object, a1 = key, a2 = shift): walks the chain from object+0x1C; a node whose word +8 >> shift equals the key
// goes to 0x08AE740C on (node, next, shift) and its result is v0. Otherwise v0 is the sign flag of the last link.

// 0x089F86F8: the same shape as 0x089A1298 with vtable 0x08CC7C38, +0x38 0x08CC7E24, constructor 0x08BE5B74 and shift 6.

// 0x089D57EC (a0 = self): fetches a pointer into the frame slot through 0x089D57AC; a null pointer makes 0x08A5BB7C report 0x08CA6DB0;
// then 0x08A85B1C on (slot, the byte +0x3C != 0), 0x08A5BAD8 on (self, word) when the slot differs from self, and 0x08A5B9EC twice.

// 0x0885BF5C (a0 = self): calls 0x088627F4 and 0x08B2E2B8 (0x000493E0), stores -1 at the vtable +0x10 field, then counts: while the index
// is below the limit from 0x0885EC1C, a non-zero 0x0885E4DC answer stores the index in the same field and returns 1. v0 = 1 on every path.

// 0x0890BCA8 (a0 = self, a1 = argument): copies the 0x30 bytes at frame+0x40 down to frame+0 (the last word from frame+0x70 to frame+0x30),
// after 0x08AF4DF4 filled frame+0x40; then 0x0890B92C on (self, frame, 0, 0).

// 0x089A3FEC (a0 = self): fetches a pointer into the scratch word through 0x089A354C; a null pointer reports 0x08CA4D28; then 0x08A85B1C on
// (slot, bit 9 of word +0x138), 0x08A5BAD8 when self differs from the slot, and 0x08A5B9EC on both slots.
void func_089A3FEC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0u);
    const u32 out = frame.at(4u);
    put(rt, frame.at(0x18u), ctx.gpr[18]);  // sw s2 (the caller's)
    put(rt, frame.at(0x14u), ctx.gpr[17]);  // sw s1 (the caller's)
    put(rt, frame.at(0x10u), ctx.gpr[16]);   // sw s0
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);   // sw ra
    call(rt, ctx, 0x089A354Cu, {out});
    const u32 found = word(rt, out);
    if (found == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA4D28u});
    const u32 bit = (word(rt, found + 0x138u) >> 9) & 1u;
    call(rt, ctx, 0x08A85B1Cu, {slot, bit});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
    call(rt, ctx, 0x08A5B9ECu, {out});
    // The epilogue reloads ra and s0-s2 from the frame (a callee can have changed those words).
    ctx.gpr[31] = word(rt, frame.at(0x1Cu));
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}

}  // namespace new_batch_main_3459_p52
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3459_p52::name, gt::ReturnKind::kind)
NEWM(0x089A3FECu, func_089A3FEC, Word);
