// New batch main 920 (functions a drafter skipped twice or that had no gate detail). Structured C written from tools.disasm.
// Delay slots run before the branch / call ("before the call" below), v0 is the asm's on every exit path, every argument
// register the callee reads is set where the asm sets it, signedness follows the instruction, and each frame is the
// prologue's `addiu sp, sp, -N`.
//
// Not written, not registered: func_08AD093C (the body jumps back to its own `jal func_08C7A8B8` with no epilogue, so the
// original never returns and no case can compare it), and func_08B5A960 / func_08B5A994 (`jal func_08B62498` with no
// epilogue: falling through means running the next function's body, which a tail call does not model).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_920 {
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
// The callee's v0 / v1 / f0 stay in the context as it left them: one that never writes v0 hands the caller's own value on,
// and one that answers in f0 is read from here.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// s0 is callee-saved and compared: the bodies that use it set it like the original and the caller's value comes back.
struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~Saved() { ctx.gpr[16] = s0; }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;
};

// --- a call with a zero second argument, then the object itself as the result -----------------------------------

// 0x08BF7AB0 / 0x08BF7BAC / 0x08C12194 (a0 = object): func_TARGET(object, 0) runs, then v0 = object.
void call_with_zero_then_self(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    Saved saved(ctx);
    ctx.gpr[16] = self;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[5] = 0u;
    (void)call(rt, ctx, target, {self, 0u});
    ctx.gpr[2] = self;
}

// 0x08909B30 (a0 = object, a1 = pointer): `lw a0, 0(a1)` goes to func_08AF26F0 before the call, its answer becomes a1 and
// func_08909AF0(object, answer) is the tail call; v0 is the tail call's.

// 0x0891A660 (a0 = object): slot 0x44 of the vtable at +0 is called with the object (v0 holds the vtable at the `jalr`, and
// the object has to survive in s0), then func_089262EC(object[0x1F8]) is a tail call.

// 0x08AA643C (a0 = object): func_08AA61D8(object, &two_bytes, 2) fills a two-byte stack buffer; v1 = the byte at +0 and
// v0 = byte[1] << 8 | byte[0] (two `lbu`s, so both are unsigned).

// 0x08ABCE64: func_08ABCD8C(), func_08ABBBB8(), then func_08ABC584 with the singleton word at 0x08CFFAA8 (the `lui`/`lw` pair
// relocated to that address), and func_08ABC69C as a tail call. It reads no argument of its own.

// --- a first call whose answer becomes the tail call's second argument ---------------------------------------------------

// 0x08C318A0 (a1 = object, a2 = argument): func_08B8C5D4(a2) answers a float in f0, which goes as $f12 with the object in
// a0 to func_08C31878 (tail call).
// 0x08C31B2C: the same through func_08C31474 and func_08C31B00 (the answer goes on as a1).
// 0x08C31C34: the same through func_08C314BC and func_08C31C08.
// 0x08C31D3C: the same through func_08B8C590 and func_08C31D10.

// --- object tables -----------------------------------------------------------------------------------------------------

// 0x0881FB28 (a0 = index, a1 = source of four words): the four words go to entry `a0` of the 16-byte table the word at
// 0x08CE2ACC points at; the last one (+0xC) is written first and left in v0, the first (+0) in v1.

// 0x0885F3C8 / 0x08863D58 / 0x088646E4 / 0x08864A40 / 0x088659D0 (a0 = object): `lw a0, 0(a0)` (the delay slot) goes to
// `first_call`, then the first word is reloaded and slot 0x5AC of it goes with that word + offset to `tail` (tail call).
void first_word_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 tail, u32 offset) {
    const u32 self = ctx.gpr[4];
    {
        Saved saved(ctx);
        ctx.gpr[16] = self;
        GuestFrame frame(ctx, 0x10u);
        (void)call(rt, ctx, first_call, {word(rt, self)});
    }
    const u32 child = word(rt, self);
    tail_call(ctx, tail, {word(rt, child + 0x5ACu), child + offset});
}
void func_08864A40(Runtime &rt, AllegrexContext &ctx) {
    first_word_then_tail(rt, ctx, 0x0886473Cu, 0x088D8F8Cu, 0x44A0u);
}

// 0x089167B4 (a0 = object): func_089164E8(object, object + 0x60) runs with $f12 = object[0x18] (the load is in the call's
// delay slot), then object[0x18] is read again into f0 and stored at object + 0xA0. The result is that float.

// 0x08961374 (a0 = list header, a1 = wanted): walks the list from the header's first word (a node equal to the header ends
// it) comparing a1 with each node's word +8; a match is tail-called in func_08BDFFD0 with the node as a1. v0 = the value
// compared last — the incoming one when the list is empty — and v1 = the node that ended the walk.

// 0x08A8DB94 (a0 = destination, a1 = base, a2 = a value, a3 = another): func_08A8D308(a0, base, base + 0x20, a2, a3) runs
// (a3 moves to t0 first), then v0 = a0.

// 0x08AC0160 (a0 = object): vtable 0x08CD6450 is stored at +0 (the store is in the call's delay slot; v0 holds it), then
// func_08AC00D8(object) runs and func_08B28BE0(object + 4) is the tail call.

// 0x08AC69C0 (a0 = wanted): the six 0x1C-byte entries at 0x08CFFD90 are searched for a first word equal to a0; a match
// tail-calls func_08B28C44 with the entry's word +8, the end of the table tail-calls func_08B1B99C with a0.

// 0x08ACEFD4 (a0 = object): func_08B5A344(0), func_08AF4EA8(object + 0xFC), then func_08B599E0(1) as a tail call.

// 0x08AEEE1C (a0-a3): the arguments shift right (a1 becomes a2, a2 becomes a3, a3 becomes t0, a1 / t1 / t2 = 0) and
// func_08AEED10 gets all seven; v0 = its answer (v0 = a2 when the callee never writes it, as the asm sets it first).

// 0x08B14EC0 / 0x08B14F64 (a1 = argument): func_TARGET(a1) answers a signed value; negative means func_08B1830C(value) is a
// tail call (a0 = the value, the branch's delay slot), otherwise v0 = 0.
void sign_or_zero(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 argument = ctx.gpr[5];
    u32 answer;
    {
        GuestFrame frame(ctx, 0x10u);
        answer = call(rt, ctx, target, {argument});
    }
    if (static_cast<s32>(answer) < 0) {
        tail_call(ctx, 0x08B1830Cu, {answer});
        return;
    }
    ctx.gpr[2] = 0u;
}

// 0x08B2ECAC (a0, a1, a2): the three arguments go to sp+4..+0xC, func_08B2EBE4(0x08B2E930, &sp) runs (the a2 store is in the
// call's delay slot) and the word it leaves at sp+0 is the answer.

} // namespace
} // namespace new_batch_main_920
} // namespace gt::game

#define NEW920(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_920::name, gt::ReturnKind::kind)
NEW920(0x08864A40u, func_08864A40, Word);
