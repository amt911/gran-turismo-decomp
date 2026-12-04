// Main-session batch 172: thirty small emitted functions that no src/ file registers, written by hand from
// `tools/disasm` as structured C. They are the shapes the compiler emits per class, which the earlier attempts could not
// verify because the synthetic cases had no usable inputs:
//   - constructors that store their class's vtable and chain their members' initialisers (0x08A21A4C, 0x08A61240,
//     0x0880BEF8, 0x08A66C60), destructors that store the vtable, destroy one member and finish the base in a tail
//     call (0x089C6B20/0x089C6B58, 0x08BF97A4, 0x08BF97DC, 0x08C3D818, 0x089B4D50),
//   - the four throw helpers (0x08B5A960, 0x08B5A994, 0x08B5A9C8, 0x08B5A9FC): allocate the exception object, store its
//     vtable and hand it to 0x08B62498 (__cxa_throw-shaped, never returns),
//   - four `as class` holder casts (0x08999AD4, 0x08A1C370, 0x08A23C8C, 0x08AB57A4),
//   - single entry points: a thread body that loops forever (0x08AD093C), a stack-block thunk (0x08B2ECAC), a global
//     release (0x08B10348), a vtable-slot float getter (0x0889A01C), a virtual float dispatch (0x08927B84).
// `v0` is what the asm leaves at every exit: a result, the last call's result, the loaded constant, or (for a tail
// call) the value it had at the jump. Delay slots are read as "before the branch or call". A `jal` whose return address
// is the next function's entry starts a callee that never returns (0x08B62498), so the throw helpers just end there.
// No names: none has evidence. Input shapes for the synthetic generator (one line per address that dereferences an
// argument or a global, config/synth_shapes.txt format) were written for this batch by the drafting session.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_172 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using Runtime = psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call: the arguments go in a0-a3/t0-t3 and stay there (so the next call, which the asm gives no argument
// registers, passes them on), and v0, v1 and f0 afterwards are the callee's, as after the original's `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

constexpr u32 kEmptyHolder = 0x08CF6ED8u;  // a holder that holds nothing (the as-class casts reset to it)
constexpr u32 kThrow = 0x08B62498u;        // (exception, type_info, destructor): noreturn, its return address is the next function
constexpr u32 kNewException = 0x08B61E98u; // (size) -> a new exception object

// The `as class` casts: reset the output holder to the shared empty holder with `copy`, then that class's checked
// assignment `cast(out, source)` finishes in a tail call. v0 at the jump is the copy's result.
void as_class(Runtime &rt, AllegrexContext &ctx, u32 copy, u32 cast) {
    GuestFrame frame(ctx, 0x10u);
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    call_set(rt, ctx, copy, {out, kEmptyHolder});
    tail_call(ctx, cast, {out, source});
}

// Destructor of a class whose own work is one member: reset the vtable, destroy the member at `offset`, then the base
// destructor in a tail call. v0 at the jump is the member destructor's result.
void destroy_member(Runtime &rt, AllegrexContext &ctx, u32 table, u32 offset, u32 member_destroyer, u32 base) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, table);
        call_set(rt, ctx, member_destroyer, {self + offset});
    }
    tail_call(ctx, base, {self});
}

// The same with one more step before the tail: destroy the member, release the object itself (its second virtual),
// then the deallocation finishes.
void destroy_member_then_release(Runtime &rt, AllegrexContext &ctx, u32 table, u32 offset, u32 member_destroyer,
                                 u32 release, u32 deallocate) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, table);
        call_set(rt, ctx, member_destroyer, {self + offset});
        call_set(rt, ctx, release, {self});
    }
    tail_call(ctx, deallocate, {self});
}

// A throw helper: allocate the exception object, store its vtable and throw it. The throw never returns, so nothing
// follows it (v0 is the throw's, which is never read).
void throw_exception(Runtime &rt, AllegrexContext &ctx, u32 table, u32 type_info, u32 destructor) {
    GuestFrame frame(ctx, 0x10u);
    const u32 exception = call_set(rt, ctx, kNewException, {4u});
    put(rt, exception, table);
    call_set(rt, ctx, kThrow, {exception, type_info, destructor});
}

// ---- 0x08AD093C ----
// A thread body: two initialisers run, the second's result goes to 0x08B344E0 (its a0 sits in that call's delay
// slot), and the last call repeats forever (the `j` jumps back to this function's own `jal`). It never returns, so
// nothing follows the loop. Each round's a0 is what the previous call left in the original, which a decompiled caller
// cannot see: the argument registers keep what this body last passed, as a callee that preserves them would.

// ---- 0x08A21A4C ----
// Constructor: vtable 0x08CD0808 at +0 (in the first call's delay slot), 0x08A2159C(this), then 0x08A780B0(this).

// ---- 0x08ACEFD4 ----
// 0x08B5A344(0) and 0x08AF4EA8(this + 0xFC) run, then 0x08B599E0(1) finishes (the argument is loaded before the frame
// is popped).

// ---- 0x08B2ECAC ----
// A 0x20-byte block at sp (a0, a1 and a2 at +4, +8 and +0xC) goes to 0x08B2E930 through the exception-frame thunk
// 0x08B2EBE4; the word the callee leaves at the block's start is returned.

// ---- the throw helpers ----
// Each allocates 4 bytes, stores its class's vtable and throws (0x08B62498: (exception, type_info, destructor)).

// ---- 0x08BEFE30 ----
// 0x0896418C(this, 0), then the word at the absolute address 0x10 (the original's `lw $v1, 0x10($zero)`) is stored at
// this + 0x10; v0 = this.

// ---- 0x0889A01C ----
// (a0 = a float out slot, a1 = an owner.) holder = *(a1 + 0xB04), object = *holder; the virtual at object's vtable
// +0x6C, called with a0 = holder and a1 = object, answers a float that is stored at *a0. Registered Float, as batch
// 149 had it (the value is f0; v0 is the callee's).

// ---- the member-only destructors ----
void func_089C6B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_member(rt, ctx, 0x08CCD190u, 0x188u, 0x08AFB0F8u, 0x089AE074u);
}

// ---- 0x08ABCE2C ----
// An initializer: 0x08ABC650(), 0x08ABC318(0x08CB438C, 1), its result stored at 0x08CFFAA8 (in the next call's delay
// slot), 0x08ABBC10(), then 0x08ABCDE0() finishes. The two calls that set no a0 run with what the previous callee left
// there, which a decompiled caller cannot see: it passes the a0 it received instead.

// ---- 0x08B10348 ----
// Release the global pointer at 0x08D4749C (both accesses are `lui $s0, 0x7` relative in the original), clear it, and
// return the word at 0x08D47498.
void func_08B10348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B1B99Cu, {word(rt, 0x08D4749Cu)});
    put(rt, 0x08D4749Cu, 0u);
    ctx.gpr[2] = word(rt, 0x08D47498u);
}

// ---- 0x08B61B90 ----
// *a0 = 0; 0x08B35FD8(a1, 0x08CB5B14) (a string comparison) answers; when it is non-zero the message at 0x08CB5B1C goes
// to the throw-shaped helper 0x08B5AFDC, whose own path loops in 0x08B61BC8 (so the found path cannot be compared).

// ---- 0x0880BEF8 ----
// Releases the holders at this + 0x208, + 0x30 and + 0x28, then 0x08B28DC4(this) finishes.
void func_0880BEF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call_set(rt, ctx, 0x08A5B9ECu, {self + 0x208u});
    call_set(rt, ctx, 0x088697E8u, {self + 0x30u});
    call_set(rt, ctx, 0x0880BEE8u, {self + 0x28u});
    tail_call(ctx, 0x08B28DC4u, {self});
}

// ---- 0x08ACC944 ----
// 0x08ACC6B4(this) (it tail-jumps to 0x08ACC640 with a0 = *this) answers; zero continues in 0x08ACC93C(this), anything
// else is returned as it is.
void func_08ACC944(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 answer = call_set(rt, ctx, 0x08ACC6B4u, {self});
    if (answer == 0u) tail_call(ctx, 0x08ACC93Cu, {self});
}

// ---- 0x08B0EBF0 ----
// Five initializers with the caller's a0, then 0x08B0E9DC(a0) finishes.

// ---- the `as class` casts ----
// (a0 = the output holder, a1 = the source holder.)
void func_08A1C370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    as_class(rt, ctx, 0x08A76AB4u, 0x08A1C264u);
}
void func_08AB57A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    as_class(rt, ctx, 0x08A7026Cu, 0x08AB56F8u);
}

// ---- 0x08A61240 ----
// vtable 0x08CD2468 at +0; 0x08C1F510(this + 0x18), 0x08A5B9EC(this + 0x14), then 0x08A780B0(this).
void func_08A61240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CD2468u);
    call_set(rt, ctx, 0x08C1F510u, {self + 0x18u});
    call_set(rt, ctx, 0x08A5B9ECu, {self + 0x14u});
    tail_call(ctx, 0x08A780B0u, {self});
}

// ---- 0x08BF97DC ----
// vtable 0x08CCED68 at +0; the member at +0x1C is destroyed, then 0x089FD82C(this) and 0x08B64654(this).

// ---- 0x08C3D818 ----
// vtable 0x08CD6A18 at +0; the member at +0xA8 is destroyed (0x08B28BE0 tail-jumps to 0x08B346B4), 0x08AC0194(this)
// runs, then 0x08B64654(this).

// ---- 0x08927B84 ----
// (f12 and f13 = two floats; a0-a3 go to the lookup unchanged.) 0x08927120(a0-a3, f12, f13) answers an object; its
// vtable slot 0x38=(object, f12, f13) finishes as a tail call, with the same two floats (kept in f20/f21 over the
// lookup). v0 at the jump is the lookup's result; the jump's v1 is the object's vtable word.

// ---- 0x089378D4 ----
// 0x0893641C(a0, a1, a2) answers (a name/key-table lookup: it reads *(a2) and compares a0/a1 with two globals),
// 0x08936944(this, that) stores the class index it finds at this + 8, then 0x089377C4(this, a2) finishes.
// tools.arg_reads: 0x0893641C's a3 is written (a3 = 0) on the only path that reaches its first a3 read, so not passing
// it is harmless.

// ---- 0x089B4D50 ----
// Two vtable words (0x08CCB198 at +0 and, in the call's delay slot, 0x08CCB3D4 at +0x38); the holder at +0x22C is
// released, then 0x089E2430(this).
void func_089B4D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CCB198u);
    put(rt, self + 0x38u, 0x08CCB3D4u);
    call_set(rt, ctx, 0x08A5B9ECu, {self + 0x22Cu});
    tail_call(ctx, 0x089E2430u, {self});
}

// ---- 0x08A66C60 ----
// 0x08A5BC14(0x14) (an allocator: 0x08B2B4D8(0x10, 0x14)) answers an object, 0x08A66C34(object, a0) builds it, and the
// object itself is returned.

} // namespace
} // namespace new_batch_main_172
} // namespace gt::game

#define NEW172(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_172::name, gt::ReturnKind::kind)
NEW172(0x089C6B20u, func_089C6B20, Word);
NEW172(0x08B10348u, func_08B10348, Word);
NEW172(0x0880BEF8u, func_0880BEF8, Word);
NEW172(0x08ACC944u, func_08ACC944, Word);
NEW172(0x08A1C370u, func_08A1C370, Word);
NEW172(0x08A61240u, func_08A61240, Word);
NEW172(0x08AB57A4u, func_08AB57A4, Word);
NEW172(0x089B4D50u, func_089B4D50, Word);
