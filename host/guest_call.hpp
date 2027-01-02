// Calling recompiled (or decompiled) guest functions from decompiled code (host/guest_call.cpp).
#pragma once

#include "gt/game_memory.hpp"
#include "psprecomp/runtime.hpp"

#include <cstdint>
#include <exception>
#include <initializer_list>
#include <span>

namespace gt {

// The ra call_guest gives a callee in a case of the harness: never a guest code address.
constexpr std::uint32_t kCallReturnSentinel = 0x0BADC0D8u;
// Outside a case each call that is inside another one has its own, so that the game's longjmp finds the call that it goes back to.
constexpr std::uint32_t kCallReturns = 0x0BAE0000u, kMostCalls = 0x4000u;

// Where the thread that runs is in its calls. Who gives the turn to another thread keeps it (platform/scheduler.cpp).
struct Landing;
struct CallPlace {
    psprecomp::AllegrexContext *registers{};  // of the innermost call by address
    std::uint32_t depth{};                    // how many of those are inside each other
    const Landing *landing{};                 // the innermost function that waits for a jump out of what it called (jump_out.hpp)
    bool caught{};                            // some function on the way catches what the game throws (game_exception.hpp)
};
extern CallPlace call_place;

// After each call: the console's clock goes on, and a thread that goes before this one may run.
void count_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx);
extern bool counted_from_outside;  // the call that is counted now goes on from outside of the thread's calls (call_guest)
extern bool called_from_outside;   // and so does the next call by address, when it returns
extern bool call_counted;  // the next one is counted already
extern bool turn_lost_in_count;  // the last one cost this thread the turn

// For a case of the gate whose function copies words of the stack that nobody wrote (known_difference.hpp): the calls at this depth find the room below them
// filled with a pattern. 0: none.
extern std::uint32_t depth_with_filled_stack;
inline constexpr std::uint32_t kFilledStack = 0x2000u;

// Runs the guest function at `address` as a nested call and returns its v0. Arguments go in
// a0-a3, t0-t3 (EABI); the callee's stack frame goes below the caller's sp. Everything else starts
// from `caller` and is discarded afterwards: the decompiled caller keeps its own state in C++.
//
// A callee that waits for another thread has simply not returned yet: each thread has its own C++ stack
// (host/platform/turns.hpp).
std::uint32_t call_guest(psprecomp::Runtime &rt, psprecomp::AllegrexContext &caller, std::uint32_t address,
                         std::initializer_list<std::uint32_t> arguments);

// Thrown by call_guest when the runtime is already stopped. Answering 0 would leave a decompiled loop that waits
// for a callee's progress spinning forever, with the stop reason never printed; instead the decompiled code unwinds
// to the decomp trampoline or to the loop of its thread, which ends the run.
struct GuestStopped : std::exception {
    const char *what() const noexcept override { return "call_guest on a stopped runtime"; }
};

// A decompiled function at its address, for who runs the game by addresses. One that ends as a jump to another function left that address in pc.
inline void run_decompiled(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, void (*function)(psprecomp::Runtime &, psprecomp::AllegrexContext &),
                           std::uint32_t address) {
    const std::uint32_t return_address = ctx.gpr[31];
    ctx.pc = address;
    function(rt, ctx);
    ctx.gpr[0] = 0u;
    if (ctx.pc == address) ctx.pc = return_address;
}

// Thrown when the game's longjmp went over the calls that are inside the one at `depth`, and that one returned: they are over. 0 is the thread's own function.
struct JumpedOut {
    std::uint32_t depth;
    psprecomp::AllegrexContext registers;
};

// A decompiled function that waits for a jump: the block that the original's setjmp fills, and where its longjmp goes on.
struct Landing {
    std::uint32_t place, return_address, stack;
    const Landing *outer;
};
// Thrown by the jump, ours (gt::jump_out) or the game's longjmp, which call_guest sees arrive.
struct JumpedTo {
    std::uint32_t place, code;
};

// The same for callees with float arguments ($f12, $f13, ...) and a float result ($f0).
struct GuestResult {
    std::uint32_t v0;
    float f0;
    std::uint32_t v1;  // high word of a 64-bit result
    std::uint32_t a1 = 0;  // $a1 as the callee left it (caller-saved, but a caller's next call can read it)
};
GuestResult call_guest(psprecomp::Runtime &rt, psprecomp::AllegrexContext &caller, std::uint32_t address,
                       std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> float_arguments);

// A build with GT_FRAME_PATTERN fills every new frame with one byte, so that a variable read before it is written has the same value in both forms of the
// game's memory, wherever the frame is (include/gt/locals.hpp).
inline void fill_new_frame([[maybe_unused]] std::uint32_t low, [[maybe_unused]] std::uint32_t high) {
#ifdef GT_FRAME_PATTERN
    if (detail::memory == nullptr || low >= high) return;
    if (std::uint8_t *room = detail::memory->raw_pointer(low, high - low); room != nullptr) std::memset(room, GT_FRAME_PATTERN, high - low);
#endif
}

extern bool exceptions_in_cpp;  // what the game throws is a C++ exception (host/game_exception.hpp)

// Room on the guest stack for locals a guest callee needs the address of (a smart pointer it fills,
// an output struct). Lowers ctx's sp by `bytes` (16-aligned) for as long as it lives, like the
// original's frame; the harness ignores that dead stack when comparing.
class GuestFrame {
public:
    GuestFrame(psprecomp::AllegrexContext &ctx, std::uint32_t bytes)
        : ctx_(ctx), saved_sp_(ctx.gpr[29]) {
        ctx_.gpr[29] = (saved_sp_ - bytes) & ~15u;
        fill_new_frame(ctx_.gpr[29], saved_sp_);
    }
    ~GuestFrame() {
        if (!released_) ctx_.gpr[29] = saved_sp_;
    }
    GuestFrame(const GuestFrame &) = delete;
    GuestFrame &operator=(const GuestFrame &) = delete;
    std::uint32_t at(std::uint32_t offset) const { return ctx_.gpr[29] + offset; }
    // Keeps sp lowered when the body ends: only for a throw (gt::throw_call, host/decomp_registry.hpp).
    void release() { released_ = true; }

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t saved_sp_;
    bool released_{false};
};

// A frame whose size is known only at run time (spec 2026-12-21-synth-small-gate-features-design.md B1): the original keeps
// `fp = sp` after its fixed frame, locals through fp, and later lowers sp again with `addiu rd,rs,ADD; ins rd,zero,0,BITS;
// subu sp,sp,rd` (an alloca) and gives it all back with `addu sp,fp,zero`. `base()` is that fixed fp: `at(offset)` is relative
// to it, so it stays put when `alloca` moves the live sp (GuestFrame::at is relative to the live sp). The destructor restores
// the entry sp, which is what the epilogue does. A body keeps `ctx.gpr[30] = frame.base()` as the original does.
// tools.frame_audit checks each `frame.alloca_bytes(n, ADD, BITS)` against the original's `addiu`/`ins` pair, in order: the gate cannot,
// the alloca'd block lies in the dead stack window it ignores.
class GuestVarFrame {
public:
    GuestVarFrame(psprecomp::AllegrexContext &ctx, std::uint32_t bytes)
        : ctx_(ctx), saved_sp_(ctx.gpr[29]) {
        ctx_.gpr[29] = (saved_sp_ - bytes) & ~15u;
        base_ = ctx_.gpr[29];
        fill_new_frame(base_, saved_sp_);
    }
    ~GuestVarFrame() {
        if (!left_by_throw_) ctx_.gpr[29] = saved_sp_;
    }
    GuestVarFrame(const GuestVarFrame &) = delete;
    GuestVarFrame &operator=(const GuestVarFrame &) = delete;
    std::uint32_t base() const { return base_; }
    std::uint32_t at(std::uint32_t offset) const { return base_ + offset; }
    // sp -= (n + add) & ~((1 << align_bits) - 1); returns the new sp (the alloca'd block).
    std::uint32_t alloca_bytes(std::uint32_t n, std::uint32_t add, unsigned align_bits) {
        const std::uint32_t above = ctx_.gpr[29];
        ctx_.gpr[29] -= (n + add) & ~((1u << align_bits) - 1u);
        fill_new_frame(ctx_.gpr[29], above);
        return ctx_.gpr[29];
    }
    // The body ends in a throw: sp stays lowered, as the guest unwinder expects.
    void leave_by_throw() { left_by_throw_ = true; }

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t saved_sp_;
    std::uint32_t base_{};
    bool left_by_throw_{false};
};

} // namespace gt
