// Unit tests for gt::call_guest (host/guest_call.cpp) on a bare Runtime with hand-registered guest
// functions. Plain executable, run by CTest.
#include "decomp_registry.hpp"
#include "guest_call.hpp"

#include <cstdio>

namespace {

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr std::uint32_t kAdd = 0x08900000u;
constexpr std::uint32_t kDoubleThenAdd = 0x08900100u;
constexpr std::uint32_t kReads = 0x08900200u, kFails = 0x08900500u, kFailed = 0x08900600u;
constexpr std::uint32_t kScale = 0x08900300u;
constexpr std::uint32_t kLoadMatrix = 0x08900400u;

void add(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {  // v0 = a0 + a1; return
    ctx.gpr[2] = ctx.gpr[4] + ctx.gpr[5];
    ctx.gpr[8] = 0xDEADu;  // clobbers a temporary
    ctx.pc = ctx.gpr[31];
}

void double_then_add(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {  // tail call: add(2*a0, a1)
    ctx.gpr[4] *= 2u;
    ctx.pc = kAdd;
}

void scale(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {  // f0 = f12 * f13 + a0
    ctx.fpr[0] = ctx.fpr[12] * ctx.fpr[13] + static_cast<float>(ctx.gpr[4]);
    ctx.pc = ctx.gpr[31];
}

void load_matrix(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {  // leaves VFPU state, as GT's graphics library does
    ctx.vfpu[5] = 2.5f;
    ctx.vfpu_ctrl[3] = 0x7u;
    ctx.gpr[9] = 0xBEEFu;  // a temporary
    ctx.pc = ctx.gpr[31];
}

// A generated unit (16 KiB of guest code): it accepts any pc inside it, like the recompiled units do for a
// return address in the middle of a function (where a thread switch resumes).
constexpr std::uint32_t kUnit = 0x08910000u;
constexpr std::uint32_t kMidFunction = kUnit + 0x0Cu;  // not a function start: only the unit knows it
void unit(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    if (ctx.pc == kMidFunction) ctx.gpr[2] = 7u;
    ctx.pc = ctx.gpr[31];
}

int g_boundaries = 0;
void count_boundary(psprecomp::Runtime &, psprecomp::AllegrexContext &) { ++g_boundaries; }

// The game's setjmp and longjmp: `reads` keeps the place where it goes on after a failure, and what it calls jumps there over the calls between them.
std::uint32_t back = 0u, went_on = 0u;
void reads(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    back = ctx.gpr[31];
    (void)gt::call_guest(rt, ctx, kDoubleThenAdd, {1u, 2u});  // a call that ends, before
    (void)gt::call_guest(rt, ctx, kFails, {});
    ++went_on;
}
void fails(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.pc = kFailed; }
void failed(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {  // in the middle of `reads`, for the game
    ctx.gpr[2] = 99u;
    ctx.pc = back;
}

} // namespace

int main() {
    psprecomp::Runtime rt;
    rt.register_function(kAdd, &add, "test_add");
    rt.register_function(kDoubleThenAdd, &double_then_add, "test_double_then_add");
    rt.register_function(kReads, &reads, "test_reads");
    rt.register_function(kFails, &fails, "test_fails");
    rt.register_function(kFailed, &failed, "test_failed");
    rt.register_function(kScale, &scale, "test_scale");
    rt.register_function(kLoadMatrix, &load_matrix, "test_load_matrix");
    psprecomp::AllegrexContext caller{};
    caller.gpr[29] = 0x09F00000u;
    caller.gpr[8] = 0x1234u;
    caller.gpr[31] = 0x08A00000u;

    check(gt::call_guest(rt, caller, kAdd, {40u, 2u}) == 42u, "arguments in a0/a1, result from v0");
    check(caller.gpr[8] == 0x1234u && caller.gpr[31] == 0x08A00000u, "the caller's context is untouched");
    (void)gt::call_guest(rt, caller, kLoadMatrix, {});
    check(caller.vfpu[5] == 2.5f && caller.vfpu_ctrl[3] == 0x7u,
          "the callee's VFPU state reaches the caller (no calling convention saves it; GT passes matrices through it)");
    check(caller.gpr[9] == 0u, "the callee's general registers do not");
    check(gt::call_guest(rt, caller, kDoubleThenAdd, {20u, 2u}) == 42u, "runs through tail calls to the return");
    check(gt::call_guest(rt, caller, kScale, {1u}, {2.5f, 4.0f}).f0 == 11.0f, "float arguments in $f12.., result in $f0");
    check(!rt.stopped(), "normal calls don't stop the runtime");

    // Every guest step is a dispatch: the scheduler's starvation boundary (virtual time, preemption, the wall-clock
    // limit) runs as in the dispatcher, or a guest loop polling another PSP thread would never see it progress.
    psprecomp::set_runtime_starvation_hook(&count_boundary, 1u);
    (void)gt::call_guest(rt, caller, kDoubleThenAdd, {20u, 2u});
    psprecomp::set_runtime_starvation_hook(nullptr, 0u);
    check(g_boundaries == 2, "one scheduler boundary per guest dispatch");

    check(gt::call_guest(rt, caller, kReads, {}) == 99u && went_on == 0u && !rt.stopped(), "a longjmp of the game ends the calls that it goes over");
    check(gt::call_place.depth == 0u && gt::call_place.registers == nullptr, "and none of them is left");
    check(gt::call_guest(rt, caller, kAdd, {40u, 2u}) == 42u, "the next call is as any other");
    rt.stop("test");

    psprecomp::Runtime units;
    units.register_generated_unit(0u, kUnit, 0x4000u, &unit);
    check(gt::call_guest(units, caller, kMidFunction, {}) == 7u && !units.stopped(),
          "a pc inside a generated unit runs through the unit, as the dispatcher does");
    units.register_function(kMidFunction, &add, "override");  // a host override (a decomp trampoline) in the unit
    check(gt::call_guest(units, caller, kMidFunction, {40u, 2u}) == 42u,
          "a function registered over a generated unit wins over the unit");

    bool threw = false;
    try {
        (void)gt::call_guest(rt, caller, kAdd, {1u, 2u});  // rt stopped above
    } catch (const gt::GuestStopped &) {
        threw = true;
    }
    check(threw, "a call on a stopped runtime throws GuestStopped instead of answering 0 (a decompiled loop would spin)");

    psprecomp::Runtime empty;
    check(gt::call_guest(empty, caller, 0x08900300u, {}) == 0u && empty.stopped(), "a missing function stops");
    // GuestVarFrame (spec 2026-12-21-synth-small-gate-features-design.md B1)
    {
        psprecomp::AllegrexContext ctx;
        ctx.gpr[29] = 0x09F00000u;
        {
            gt::GuestVarFrame frame(ctx, 0x30u);
            check(ctx.gpr[29] == 0x09EFFFD0u && frame.base() == 0x09EFFFD0u, "GuestVarFrame lowers sp by the (16-aligned) fixed size");
            check(frame.at(0x18u) == 0x09EFFFE8u, "at() is relative to base()");
            const std::uint32_t first = frame.alloca_bytes(0x11u, 0x1Eu, 4u);  // (0x11 + 0x1E) & ~0xF = 0x20
            check(first == 0x09EFFFB0u && ctx.gpr[29] == first, "alloca lowers sp by (n + ADD) rounded down to 16");
            check(frame.base() == 0x09EFFFD0u && frame.at(0x18u) == 0x09EFFFE8u, "base() and at() stay put after alloca");
            const std::uint32_t second = frame.alloca_bytes(0u, 0x1Eu, 4u);  // 0x10
            check(second == 0x09EFFFA0u, "a second alloca stacks below the first");
        }
        check(ctx.gpr[29] == 0x09F00000u, "the destructor restores the entry sp after two allocas");
        const std::uint32_t expected[4] = {0x10u, 0x10u, 0x20u, 0x30u};  // n = 0, 1, 0x11, 0x20 with ADD = 0x1E, BITS = 4
        const std::uint32_t sizes[4] = {0u, 1u, 0x11u, 0x20u};
        for (unsigned i = 0; i < 4u; ++i) {
            ctx.gpr[29] = 0x09F00000u;
            gt::GuestVarFrame frame(ctx, 0u);
            check(frame.alloca_bytes(sizes[i], 0x1Eu, 4u) == 0x09F00000u - expected[i], "the alloca rounding of the asm (ADD 0x1E, 4 bits)");
        }
        ctx.gpr[29] = 0x09F00000u;
        try {
            gt::GuestVarFrame frame(ctx, 0x40u);
            frame.alloca_bytes(0x100u, 0x1Eu, 4u);
            throw gt::GuestStopped{};
        } catch (const gt::GuestStopped &) {
        }
        check(ctx.gpr[29] == 0x09F00000u, "the destructor restores sp when an exception unwinds the body");
    }
    // throw_call (spec 2026-12-21-synth-exceptions-design.md, narrowed stage 1): the throw leaves the frame in place
    {
        psprecomp::AllegrexContext ctx;
        ctx.gpr[29] = 0x09F00000u;
        ctx.gpr[31] = 0x08801111u;
        {
            gt::GuestFrame frame(ctx, 0x10u);
            gt::throw_call(frame, ctx, 0x08B62498u, 0x08B5A994u, {7u, 8u, 9u});
        }
        check(ctx.gpr[29] == 0x09EFFFF0u, "throw_call releases the frame: sp stays lowered for the unwinder");
        check(ctx.gpr[31] == 0x08B5A994u, "ra is the address after the original's jal");
        check(ctx.pc == 0x08B62498u && ctx.gpr[4] == 7u && ctx.gpr[5] == 8u && ctx.gpr[6] == 9u, "it ends as a tail call");
    }
    if (failures == 0) std::puts("guest_call: all tests passed");
    return failures == 0 ? 0 : 1;
}
