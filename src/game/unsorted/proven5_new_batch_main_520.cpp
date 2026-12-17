// New batch main 520: 30 small functions (44, 48 and 52 bytes) written by hand from `tools.disasm`
// (relocations applied, every branch read as the target it prints), structured C with named locals.
// Delay slots are read as "before the branch / call": the `addu` that sets s0 runs in the `jal`'s delay slot,
// a register the original leaves alone keeps the value the caller had. v0 (and $f0 where a caller reads it)
// ends as the asm leaves it on every path; s0 and sp come back as they went in. Each frame is the original's
// `addiu sp, sp, -N`. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_520_p5 {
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
// A call whose v0 / v1 both go on (the 64-bit answer of a `jal`): the callee's values stay in the context and
// come back too, as a `jal` leaves them. `a1` is the one the callee left.
GuestResult call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }

// s0 is callee-saved and compared: the bodies that use it set it like the original and put the caller's value back.
struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~Saved() { ctx.gpr[16] = s0; }
};

// --- an object initialised with a zero argument, then v0 = the object -----------------------------------------

// 0x08BF7AB0 / 0x08BF7BAC / 0x08C12194 (a0 = object): func_TARGET(a0, 0) runs, then v0 = a0.
void init_with_zero_then_self(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    (void)call(rt, ctx, target, {self, 0u});
    ctx.gpr[2] = self;
}
void func_08BF7AB0(Runtime &rt, AllegrexContext &ctx) { init_with_zero_then_self(rt, ctx, 0x08A76ABCu); }

// --- a value taken from a pointer, then a tail call ----------------------------------------------------------

// 0x08909B30 (a0 = object, a1 = pointer): func_08AF26F0(a1[0], a1) answers a value (a0 is a1's first word, in
// the call's delay slot); func_08909AF0(object, value) is a tail call.
void func_08909B30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    u32 answer;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        answer = call(rt, ctx, 0x08AF26F0u, {word(rt, source), source});
    }
    tail_call(ctx, 0x08909AF0u, {self, answer});
}
// 0x0891A660 (a0 = object): slot 0x44 of the vtable (the object's first word, left in v0) is called with the
// object, then the word at +0x1F8 is tail-called in func_089262EC; v0 is the virtual call's result.
// 0x08AA643C (a0 = object): func_08AA61D8(a0, &two_bytes, 2) fills a two-byte frame buffer; v0 = the 16-bit value
// read back big-endian.
// 0x08ABCE64: func_08ABCD8C(), func_08ABBBB8(), func_08ABC584(singleton 0x08CFFAA8), then func_08ABC69C as a tail
// call with the singleton (the last call's registers are what it gets; a0 is modelled as the value it was called
// with).
void func_08ABCE64(Runtime &rt, AllegrexContext &ctx) {
    u32 instance;
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call(rt, ctx, 0x08ABCD8Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
        (void)call(rt, ctx, 0x08ABBBB8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
        instance = word(rt, 0x08CFFAA8u);
        (void)call(rt, ctx, 0x08ABC584u, {instance});
    }
    tail_call(ctx, 0x08ABC69Cu, {instance});
}

// --- a value from a call carried into a tail call, arguments swapped -----------------------------------------

// 0x08C318A0 (a1 = object, a2 = value): func_08B8C5D4(a2, a1) answers a float in f0, which goes as $f12 with a1
// to func_08C31878 (tail call).
// 0x08C31B2C (a1, a2): func_08C31474(a2, a1) answers a value, which goes on as a1 to func_08C31B00(a1, value).
void func_08C31B2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = ctx.gpr[5];
    u32 answer;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = second;
        answer = call(rt, ctx, 0x08C31474u, {ctx.gpr[6], second});
    }
    tail_call(ctx, 0x08C31B00u, {second, answer});
}
// 0x08C31C34: the same through func_08C314BC and func_08C31C08.
// 0x08C31D3C: the same through func_08B8C590 and func_08C31D10.
void func_08C31D3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = ctx.gpr[5];
    u32 answer;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = second;
        answer = call(rt, ctx, 0x08B8C590u, {ctx.gpr[6], second});
    }
    tail_call(ctx, 0x08C31D10u, {second, answer});
}
// 0x08C3181C (a1, a2): func_08C31414(a2, a1) answers a 64-bit value, which goes on as (a2, a3) to
// func_08C317F4(a1, a1 as the callee left it, v0, v1).
void func_08C3181C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = ctx.gpr[5];
    GuestResult answer;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = second;
        answer = call_pair(rt, ctx, 0x08C31414u, {ctx.gpr[6], second});
    }
    tail_call(ctx, 0x08C317F4u, {second, answer.a1, answer.v0, answer.v1});
}
// 0x08C319A4: the same through func_08C31504 and func_08C3197C.
void func_08C319A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = ctx.gpr[5];
    GuestResult answer;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = second;
        answer = call_pair(rt, ctx, 0x08C31504u, {ctx.gpr[6], second});
    }
    tail_call(ctx, 0x08C3197Cu, {second, answer.a1, answer.v0, answer.v1});
}

// --- table entry copies ---------------------------------------------------------------------------------------

// 0x0881FB28 (a0 = index, a1 = source of four words): the four words go to entry `index` of the 16-byte table at
// 0x08CE2ACC, the word from +0xC first; v0 = that word.
// 0x0885F3C8 / 0x08863D58 / 0x088646E4 / 0x08864A40 / 0x088659D0 (a0 = object): the object's first word is passed
// to `first_call` (in the `jal`'s delay slot), then it is reloaded and slot 0x5AC of it goes with that word + the
// entry's offset to `tail` (tail call).
void first_word_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 tail, u32 offset) {
    const u32 self = ctx.gpr[4];
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        (void)call(rt, ctx, first_call, {word(rt, self)});
    }
    const u32 child = word(rt, self);
    tail_call(ctx, tail, {word(rt, child + 0x5ACu), child + offset});
}
void func_088646E4(Runtime &rt, AllegrexContext &ctx) {
    first_word_then_tail(rt, ctx, 0x08863D8Cu, 0x088D8F8Cu, 0x44A0u);
}
void func_088659D0(Runtime &rt, AllegrexContext &ctx) {
    first_word_then_tail(rt, ctx, 0x08864B60u, 0x088D8CA8u, 0x44DCu);
}
// 0x089167B4 (a0 = object): func_089164E8(object, object + 0x60, object[0x18]) runs, then object[0x18] is read
// again into f0 and stored at object + 0xA0. The result is the float in f0.

// --- list walks and small builders ----------------------------------------------------------------------------

// 0x08961374 (a0 = list header, a1 = wanted): walks the circular list from the header's first word (a node equal to
// the header ends it) comparing a1 with each node's word +8; a match is tail-called in func_08BDFFD0 with the node
// as a1. v0 = the last compared value (the incoming one when the list is empty).
void func_08961374(Runtime &rt, AllegrexContext &ctx) {
    const u32 header = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    u32 node = word(rt, header);
    u32 value = ctx.gpr[2];
    while (node != header) {
        value = word(rt, node + 0x8u);
        if (wanted == value) {
            tail_call(ctx, 0x08BDFFD0u, {header, node});
            return;
        }
        node = word(rt, node);
    }
    ctx.gpr[2] = value;
}
// 0x08A8DB94 (a0 = destination, a1 = base, a2 = a value, a3 = another): func_08A8D308(a0, base, base + 0x20, a2, a3)
// runs, then v0 = a0.
void func_08A8DB94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 base = ctx.gpr[5];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    (void)call(rt, ctx, 0x08A8D308u, {self, base, base + 0x20u, ctx.gpr[6], ctx.gpr[7]});
    ctx.gpr[2] = self;
}
// 0x08AC0160 (a0 = object): vtable 0x08CD6450 goes to +0 (the address in v0, then the store in the `jal`'s delay
// slot), func_08AC00D8(object) runs, then func_08B28BE0(object + 4) is a tail call; v0 at the tail call is that
// call's result.
// 0x08AC69C0 (a0 = wanted): the six 0x1C-byte entries at 0x08CFFD90 are searched in order for a first word equal to
// a0; on a match func_08B28C44(entry[8]) is tail-called, otherwise func_08B1B99C(a0).
// 0x08AEEE1C (a0-a3): the arguments are shifted (a2 -> a3, a1 -> a2, a1 = 0, t0 = a3, t1 = t2 = 0) and func_08AEED10
// runs with a 0x10 frame; v0 = its result.

// --- a signed answer that either fails on to a handler or is zero ---------------------------------------------

// 0x08B14EC0 / 0x08B14F64 (a1 = argument): func_TARGET(a1) (a0 = a1, in the `jal`'s delay slot) answers a signed
// value; negative means func_08B1830C(value) is a tail call, otherwise v0 = 0.
void sign_and_tail(Runtime &rt, AllegrexContext &ctx, u32 target) {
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
void func_08B14EC0(Runtime &rt, AllegrexContext &ctx) { sign_and_tail(rt, ctx, 0x08C7A868u); }

// --- a call through a function pointer argument ---------------------------------------------------------------

// 0x08C55560 / 0x08C55594 / 0x08C6FE74 (a0 = object, a1 = function): the function at a1 is called with a0 = object +
// the word at (the object's first word - 0xC); then v0 = object. `jalr` leaves v0 alone, so it is the object's first
// word at the call.
void call_through_second(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        const u32 table = word(rt, self);
        ctx.gpr[2] = table;
        (void)call(rt, ctx, ctx.gpr[5], {self + word(rt, table - 0xCu)});
    }
    ctx.gpr[2] = self;
}
void func_08C55560(Runtime &rt, AllegrexContext &ctx) { call_through_second(rt, ctx); }

} // namespace
} // namespace new_batch_main_520_p5
} // namespace gt::game

#define NEW520(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_520_p5::name, gt::ReturnKind::kind)
NEW520(0x08BF7AB0u, func_08BF7AB0, Word);
NEW520(0x08909B30u, func_08909B30, Word);
NEW520(0x08ABCE64u, func_08ABCE64, Word);
NEW520(0x08C31B2Cu, func_08C31B2C, Word);
NEW520(0x08C31D3Cu, func_08C31D3C, Word);
NEW520(0x088646E4u, func_088646E4, Word);
NEW520(0x088659D0u, func_088659D0, Word);
NEW520(0x08961374u, func_08961374, Word);
NEW520(0x08A8DB94u, func_08A8DB94, Word);
NEW520(0x08B14EC0u, func_08B14EC0, Word);
NEW520(0x08C3181Cu, func_08C3181C, Word);
NEW520(0x08C319A4u, func_08C319A4, Word);
NEW520(0x08C55560u, func_08C55560, Word);
