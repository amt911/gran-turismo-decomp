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
namespace new_batch_main_520_p7 {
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

// s0 is callee-saved and compared: the bodies that use it set it like the original and put the caller's value back.
struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~Saved() { ctx.gpr[16] = s0; }
};

// --- an object initialised with a zero argument, then v0 = the object -----------------------------------------

// --- a value taken from a pointer, then a tail call ----------------------------------------------------------

// 0x08909B30 (a0 = object, a1 = pointer): func_08AF26F0(a1[0], a1) answers a value (a0 is a1's first word, in
// the call's delay slot); func_08909AF0(object, value) is a tail call.
// 0x0891A660 (a0 = object): slot 0x44 of the vtable (the object's first word, left in v0) is called with the
// object, then the word at +0x1F8 is tail-called in func_089262EC; v0 is the virtual call's result.
// 0x08AA643C (a0 = object): func_08AA61D8(a0, &two_bytes, 2) fills a two-byte frame buffer; v0 = the 16-bit value
// read back big-endian.
// 0x08ABCE64: func_08ABCD8C(), func_08ABBBB8(), func_08ABC584(singleton 0x08CFFAA8), then func_08ABC69C as a tail
// call with the singleton (the last call's registers are what it gets; a0 is modelled as the value it was called
// with).

// --- a value from a call carried into a tail call, arguments swapped -----------------------------------------

// 0x08C318A0 (a1 = object, a2 = value): func_08B8C5D4(a2, a1) answers a float in f0, which goes as $f12 with a1
// to func_08C31878 (tail call).
// 0x08C31B2C (a1, a2): func_08C31474(a2, a1) answers a value, which goes on as a1 to func_08C31B00(a1, value).
// 0x08C31C34: the same through func_08C314BC and func_08C31C08.
// 0x08C31D3C: the same through func_08B8C590 and func_08C31D10.
// 0x08C3181C (a1, a2): func_08C31414(a2, a1) answers a 64-bit value, which goes on as (a2, a3) to
// func_08C317F4(a1, a1 as the callee left it, v0, v1).
// 0x08C319A4: the same through func_08C31504 and func_08C3197C.

// --- table entry copies ---------------------------------------------------------------------------------------

// 0x089167B4 (a0 = object): func_089164E8(object, object + 0x60, object[0x18]) runs, then object[0x18] is read
// again into f0 and stored at object + 0xA0. The result is the float in f0.

// --- list walks and small builders ----------------------------------------------------------------------------

// 0x08961374 (a0 = list header, a1 = wanted): walks the circular list from the header's first word (a node equal to
// the header ends it) comparing a1 with each node's word +8; a match is tail-called in func_08BDFFD0 with the node
// as a1. v0 = the last compared value (the incoming one when the list is empty).
// 0x08A8DB94 (a0 = destination, a1 = base, a2 = a value, a3 = another): func_08A8D308(a0, base, base + 0x20, a2, a3)
// runs, then v0 = a0.
// 0x08AC0160 (a0 = object): vtable 0x08CD6450 goes to +0 (the address in v0, then the store in the `jal`'s delay
// slot), func_08AC00D8(object) runs, then func_08B28BE0(object + 4) is a tail call; v0 at the tail call is that
// call's result.
void func_08AC0160(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[2] = 0x08CD6450u;
        put(rt, self, 0x08CD6450u);
        (void)call(rt, ctx, 0x08AC00D8u, {self});
    }
    tail_call(ctx, 0x08B28BE0u, {self + 0x4u});
}

// 0x08AC69C0 (a0 = wanted): the six 0x1C-byte entries at 0x08CFFD90 are searched in order for a first word equal to
// a0; on a match func_08B28C44(entry[8]) is tail-called, otherwise func_08B1B99C(a0).
void func_08AC69C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 wanted = ctx.gpr[4];
    u32 entry = 0x08CFFD90u;
    for (u32 index = 0u; index < 6u; ++index) {
        if (wanted == word(rt, entry)) {
            tail_call(ctx, 0x08B28C44u, {word(rt, entry + 0x8u)});
            return;
        }
        entry += 0x1Cu;
    }
    tail_call(ctx, 0x08B1B99Cu, {wanted});
}
// 0x08AEEE1C (a0-a3): the arguments are shifted (a2 -> a3, a1 -> a2, a1 = 0, t0 = a3, t1 = t2 = 0) and func_08AEED10
// runs with a 0x10 frame; v0 = its result.
void func_08AEEE1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    (void)call(rt, ctx, 0x08AEED10u, {ctx.gpr[4], 0u, second, third, ctx.gpr[7], 0u, 0u});
}

// --- a signed answer that either fails on to a handler or is zero ---------------------------------------------

// --- a call through a function pointer argument ---------------------------------------------------------------

} // namespace
} // namespace new_batch_main_520_p7
} // namespace gt::game

#define NEW520(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_520_p7::name, gt::ReturnKind::kind)
NEW520(0x08AC0160u, func_08AC0160, Word);
NEW520(0x08AC69C0u, func_08AC69C0, Word);
NEW520(0x08AEEE1Cu, func_08AEEE1C, Word);
