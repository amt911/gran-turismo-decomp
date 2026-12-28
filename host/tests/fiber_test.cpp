// Unit test for gt::fiber + gt::call_guest: a decompiled function whose guest callee blocks is
// suspended, another "thread" runs, and the function finishes once its thread comes back. The
// scheduler is simulated by hand-registered guest functions. Plain executable, run by CTest.
#include "fiber.hpp"
#include "guest_call.hpp"

#include <csignal>
#include <cstdio>
#include <cstring>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace {

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr std::uint32_t kBlocking = 0x08900400u;   // blocks: switches to thread B
constexpr std::uint32_t kAfterWake = 0x08900500u;  // rest of the blocking call, back on thread A
constexpr std::uint32_t kThreadB = 0x08900600u;    // thread B: runs, then switches back to A
constexpr std::uint32_t kExit = 0x08900800u;       // ends the thread that calls it
constexpr std::uint32_t kEntry = 0x08900700u;      // the decompiled function's address
constexpr std::uint32_t kCallerReturn = 0x08A00000u;

psprecomp::AllegrexContext g_thread_a{};
int g_b_ran = 0;

void blocking(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    g_thread_a = ctx;
    g_thread_a.pc = kAfterWake;
    psprecomp::set_runtime_thread_identity(2, "B");
    ctx = psprecomp::AllegrexContext{};
    ctx.pc = kThreadB;
}

void after_wake(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 7u;
    ctx.pc = ctx.gpr[31];
}

void thread_b(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    ++g_b_ran;
    psprecomp::set_runtime_thread_identity(1, "A");
    ctx = g_thread_a;
}

// The decompiled function: v0 = blocking() + 1.
// Uses about `kib` KiB of stack, 1 KiB per frame, every byte written (no optimiser can drop it).
__attribute__((noinline)) unsigned dig(unsigned kib) {
    volatile unsigned char frame[1024];
    for (unsigned i = 0; i < sizeof frame; ++i) frame[i] = static_cast<unsigned char>(i | 1u);
    return kib == 0u ? frame[7] : dig(kib - 1u) + frame[kib % 1024u];
}

void decompiled(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = gt::call_guest(rt, ctx, kBlocking, {}) + 1u;
}

} // namespace

// Fibers whose stacks the caller places: in the plain form a local variable needs an address of the game.
int placed_stacks() {
    constexpr std::size_t kArea = 3u * 1024u * 1024u;
    auto *area = static_cast<std::uint8_t *>(mmap(nullptr, kArea, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0));
    gt::fiber::stacks_from({area, kArea});
    psprecomp::Runtime rt;
    rt.register_function(kBlocking, &blocking, "test_blocking");
    static std::vector<const void *> variables;
    std::uint32_t depth = 0x09F00000u;
    const auto start_at = [&](std::uint32_t sp, std::uint32_t ra) {
        psprecomp::AllegrexContext ctx{};
        ctx.gpr[29] = sp;
        ctx.gpr[31] = ra;
        psprecomp::set_runtime_thread_identity(1, "A");
        gt::fiber::run(rt, ctx, [](psprecomp::Runtime &runtime, psprecomp::AllegrexContext &c) {
            volatile int variable = 1;
            variables.push_back(const_cast<const int *>(&variable));
            gt::call_guest(runtime, c, kBlocking, {});  // never comes back: the fiber stays in use
        }, kEntry);
    };
    const auto start = [&] { start_at(depth -= 0x40u, kCallerReturn); };  // each one called by the one before
    start();
    start();
    const auto *first = static_cast<const std::uint8_t *>(variables[0]), *second = static_cast<const std::uint8_t *>(variables[1]);
    check(first >= area && first < area + kArea && second >= area && second < area + kArea, "the stacks are in the area");
    check(first - second >= 1024 * 1024 || second - first >= 1024 * 1024, "one after the other");
    // Both are waiting in thread 1. When it ends nobody comes back to them, and their stacks are for the next ones.
    gt::fiber::thread_ended(2);
    check(gt::fiber::in_use() == 2u, "the end of another thread changes nothing");
    gt::fiber::thread_ended(1);
    check(gt::fiber::in_use() == 0u, "the fibers of a thread that ended are free");
    start();
    start();
    check(gt::fiber::created() == 2u && gt::fiber::in_use() == 2u, "and used again");
    // A call that is made again from the same place at the same depth: the one before was left with a longjmp.
    start_at(depth, kCallerReturn);
    check(gt::fiber::created() == 2u && gt::fiber::in_use() == 2u, "a call that was jumped out of is over when it is made again");
    gt::fiber::thread_ended(1);
    start_at(depth, kCallerReturn);
    start_at(depth, kCallerReturn + 8u);
    check(gt::fiber::in_use() == 2u, "not one from another place at the same depth");
    // A thread that ends itself: the fiber is still running then, and free once the next thread runs.
    gt::fiber::thread_ended(1);
    psprecomp::AllegrexContext ctx{};
    ctx.gpr[31] = kCallerReturn;
    psprecomp::set_runtime_thread_identity(1, "A");
    rt.register_function(kExit, [](psprecomp::Runtime &runtime, psprecomp::AllegrexContext &c) {
        gt::fiber::thread_ended(1);
        check(gt::fiber::in_use() == 1u, "a fiber that is running is not free yet");
        blocking(runtime, c);
    }, "test_exit");
    gt::fiber::run(rt, ctx, [](psprecomp::Runtime &runtime, psprecomp::AllegrexContext &c) { gt::call_guest(runtime, c, kExit, {}); }, kEntry);
    check(gt::fiber::in_use() == 0u && gt::fiber::created() == 2u, "a thread that ends itself leaves its fiber too");
    start();
    start();
    std::fflush(nullptr);
    const pid_t child = fork();
    if (child == 0) {
        std::freopen("/dev/null", "w", stderr);
        for (int i = 0; i < 4; ++i) start();
        _exit(0);
    }
    int status = 0;
    waitpid(child, &status, 0);
    check(WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT, "with no room for another one the program stops");
    return failures;
}

int main(int argc, char **) {
    if (argc > 1) return placed_stacks() == 0 ? 0 : 1;
    psprecomp::Runtime rt;
    rt.register_function(kBlocking, &blocking, "test_blocking");
    rt.register_function(kAfterWake, &after_wake, "test_after_wake");
    rt.register_function(kThreadB, &thread_b, "test_thread_b");
    psprecomp::set_runtime_thread_identity(1, "A");

    psprecomp::AllegrexContext ctx{};
    ctx.gpr[29] = 0x09F00000u;
    ctx.gpr[31] = kCallerReturn;
    gt::fiber::run(rt, ctx, &decompiled, kEntry);
    check(ctx.pc == kThreadB, "after the block the dispatcher continues with thread B");
    check(!gt::fiber::on_fiber(), "the suspended fiber is no longer current");

    for (int step = 0; step < 16 && ctx.pc != kCallerReturn && !rt.stopped(); ++step) {
        const auto function = rt.function_at(ctx.pc);
        if (function == nullptr) break;
        function(rt, ctx);
    }
    check(g_b_ran == 1, "thread B ran while thread A was blocked");
    check(ctx.pc == kCallerReturn, "thread A finally returns to the decompiled function's caller");
    check(ctx.gpr[2] == 8u, "the decompiled function resumed after the block and finished");
    check(ctx.gpr[29] == 0x09F00000u, "thread A's sp is back");
    check(!rt.stopped(), "no stop");

    // A second call reuses the finished fiber and runs straight through.
    psprecomp::AllegrexContext again{};
    again.gpr[31] = kCallerReturn;
    gt::fiber::run(rt, again, [](psprecomp::Runtime &, psprecomp::AllegrexContext &c) { c.gpr[2] = 5u; }, kEntry);
    check(again.gpr[2] == 5u && again.pc == kCallerReturn, "a non-blocking call returns directly");

    // A decompiled call on a stopped runtime unwinds by GuestStopped; the fiber absorbs it and the dispatcher
    // (which checks the stop) gets control back.
    psprecomp::AllegrexContext stopped{};
    stopped.gpr[31] = kCallerReturn;
    bool escaped = false;
    try {
        gt::fiber::run(rt, stopped, [](psprecomp::Runtime &, psprecomp::AllegrexContext &) { throw gt::GuestStopped{}; },
                       kEntry);
    } catch (...) {
        escaped = true;
    }
    check(!escaped && !gt::fiber::on_fiber(), "GuestStopped thrown on a fiber ends the fiber and returns to the dispatcher");

    // The high-water mark sees a deep call (a 512 KiB local array on the fiber stack).
    psprecomp::AllegrexContext deep{};
    deep.gpr[31] = kCallerReturn;
    gt::fiber::run(rt, deep, [](psprecomp::Runtime &, psprecomp::AllegrexContext &c) { c.gpr[2] = dig(256u); }, kEntry);
    const std::size_t used256 = gt::fiber::max_stack_used();
    gt::fiber::run(rt, deep, [](psprecomp::Runtime &, psprecomp::AllegrexContext &c) { c.gpr[2] = dig(512u); }, kEntry);
    check(gt::fiber::max_stack_used() >= 512u * 1024u, "max_stack_used reports a 512 KiB deep call");

    // An overflow faults on the guard page at once (a child process runs it), never writes past the stack. The child
    // goes ~2 KiB past the stack's end, so it lands on the 4 KiB guard page (without one it would run on unnoticed);
    // the depth comes from the measured size of one dig() frame.
    const std::size_t per_frame = (gt::fiber::max_stack_used() - used256) / 256u;
    const std::size_t base = used256 - 256u * per_frame;  // fiber_main and the lambda
    static unsigned overflow_depth = 0u;
    overflow_depth = static_cast<unsigned>((2u * 1024u * 1024u + 2048u - base) / per_frame);
    const pid_t child = fork();
    if (child == 0) {
        psprecomp::AllegrexContext over{};
        over.gpr[31] = kCallerReturn;
        gt::fiber::run(rt, over, [](psprecomp::Runtime &, psprecomp::AllegrexContext &c) { c.gpr[2] = dig(overflow_depth); }, kEntry);
        _exit(0);
    }
    int status = 0;
    waitpid(child, &status, 0);
    check(WIFSIGNALED(status) && WTERMSIG(status) == SIGSEGV, "a fiber stack overflow is a SIGSEGV on the guard page");

    if (failures == 0) std::puts("fiber: all tests passed");
    return failures == 0 ? 0 : 1;
}
