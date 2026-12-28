#include "fiber.hpp"

#include "guest_call.hpp"

#include <sys/mman.h>
#include <ucontext.h>

#include <cstdio>
#include <cstdlib>

#include <memory>
#include <vector>

namespace gt::fiber {
namespace {

constexpr std::size_t kStackBytes = 2u * 1024u * 1024u;  // recompiled code runs nested on it too
constexpr std::size_t kPage = 4096u, kPlacedBytes = 1024u * 1024u;  // with the guard page
// Each fiber's return address. Below guest RAM, so the runtime keeps it out of its direct tables
// (like its own 0x0 / 0x4 thread and callback returns).
constexpr std::uint32_t kReturnBase = 0x00000100u;

struct Fiber {
    ucontext_t context{};
    ucontext_t *parent{};                 // where to switch when done or suspended
    char *stack{};  // a PROT_NONE guard page is below it (an overflow faults at once)
    std::size_t bytes{};
    std::uint32_t id{};
    psprecomp::Runtime *rt{};
    psprecomp::AllegrexContext *live{};   // the runtime's context
    psprecomp::AllegrexContext top{};     // the decompiled function's own context
    psprecomp::AllegrexContext *local{};  // call_guest's context while suspended
    DecompiledFn fn{};
    std::uint32_t entry{};
    std::int32_t thread{};  // the PSP thread it runs for
    std::uint32_t sp{}, ra{};  // where it was called from
    bool done{};
    bool suspended{};
    bool running{};    // it, or what it called, is on its stack now
    bool abandoned{};  // its thread ended meanwhile: free as soon as it stops running
};

std::vector<std::unique_ptr<Fiber>> g_fibers;  // index = id
std::vector<Fiber *> g_free;
Fiber *g_current = nullptr;
std::span<std::uint8_t> g_area;  // what is left of stacks_from
bool g_placed = false;
std::uint64_t g_suspensions = 0u;

std::uint32_t return_of(const Fiber &f) { return kReturnBase + f.id * 8u; }

void fiber_main() {
    Fiber &f = *g_current;
    f.top = *f.live;
    f.top.pc = f.entry;
    try {
        f.fn(*f.rt, f.top);
    } catch (const GuestStopped &) {
        // The runtime stopped under the decompiled code (gt::call_guest): end the fiber; the dispatcher sees the stop.
    }
    f.top.gpr[0] = 0u;
    if (f.top.pc == f.entry) f.top.pc = f.top.gpr[31];
    *f.live = f.top;
    f.done = true;
    swapcontext(&f.context, f.parent);
}

void release(Fiber &f) {
    f.suspended = f.abandoned = false;
    f.done = true;
    g_free.push_back(&f);
}

void switch_into(Fiber &f) {
    ucontext_t here;
    f.parent = &here;
    Fiber *previous = g_current;
    g_current = &f;
    f.running = true;
    swapcontext(&here, &f.context);
    f.running = false;
    g_current = previous;
    if (f.done || f.abandoned) release(f);
}

// Registered at every fiber's return address: the fiber's PSP thread came back from the guest call
// it was blocked in.
void resume_at_return(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t id = (ctx.pc - kReturnBase) / 8u;
    if (id >= g_fibers.size() || !g_fibers[id]->suspended) {
        rt.stop("fiber return address reached with no suspended fiber");
        return;
    }
    Fiber &f = *g_fibers[id];
    *f.local = ctx;
    f.suspended = false;
    switch_into(f);
}

Fiber &acquire(psprecomp::Runtime &rt) {
    if (!g_free.empty()) {
        Fiber *f = g_free.back();
        g_free.pop_back();
        return *f;
    }
    auto fiber = std::make_unique<Fiber>();
    fiber->id = static_cast<std::uint32_t>(g_fibers.size());
    void *block = MAP_FAILED;
    if (!g_placed) {
        fiber->bytes = kStackBytes;
        block = mmap(nullptr, kStackBytes + kPage, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    } else if (g_area.size() >= kPlacedBytes) {
        fiber->bytes = kPlacedBytes - kPage;
        block = g_area.data();
        g_area = g_area.subspan(kPlacedBytes);
    }
    if (block == MAP_FAILED || mprotect(block, kPage, PROT_NONE) != 0) {
        std::fprintf(stderr, "[fiber] no room for the stack of fiber %zu\n", g_fibers.size());
        std::abort();
    }
    fiber->stack = static_cast<char *>(block) + kPage;  // zero pages, committed on use
    rt.register_function(return_of(*fiber), &resume_at_return, "fiber_return");
    g_fibers.push_back(std::move(fiber));
    return *g_fibers.back();
}

} // namespace

void run(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, DecompiledFn fn, std::uint32_t entry) {
    if (g_current != nullptr) {  // already on a fiber: its stack can hold this call too
        ctx.pc = entry;
        fn(rt, ctx);
        ctx.gpr[0] = 0u;
        if (ctx.pc == entry) ctx.pc = ctx.gpr[31];
        return;
    }
    const std::int32_t thread = psprecomp::runtime_thread_uid();
    // The same call at the same depth of the same thread: whoever made it is not waiting for the first one any more. The game leaves the end of a
    // compressed file with a longjmp.
    for (const auto &f : g_fibers)
        if (f->suspended && f->thread == thread && f->sp == ctx.gpr[29] && f->ra == ctx.gpr[31]) release(*f);
    Fiber &f = acquire(rt);
    f.rt = &rt;
    f.thread = thread;
    f.sp = ctx.gpr[29];
    f.ra = ctx.gpr[31];
    f.live = &ctx;
    f.fn = fn;
    f.entry = entry;
    f.done = f.suspended = f.abandoned = false;
    getcontext(&f.context);
    f.context.uc_stack.ss_sp = f.stack;
    f.context.uc_stack.ss_size = f.bytes;
    f.context.uc_link = nullptr;
    makecontext(&f.context, &fiber_main, 0);
    switch_into(f);
}

void stacks_from(std::span<std::uint8_t> area) noexcept {
    g_area = area;
    g_placed = true;
}

bool on_fiber() noexcept { return g_current != nullptr; }
std::size_t created() noexcept { return g_fibers.size(); }
std::size_t in_use() noexcept { return g_fibers.size() - g_free.size(); }

void thread_ended(std::int32_t uid) {
    for (const auto &f : g_fibers) {
        if (f->done || f->thread != uid) continue;
        if (f->running) f->abandoned = true;
        else release(*f);
    }
}

std::size_t max_stack_used() noexcept {  // mmap'd stacks start zeroed: the lowest non-zero byte is the high-water mark
    std::size_t most = 0u;
    for (const auto &f : g_fibers) {
        std::size_t i = 0u;
        while (i < f->bytes && f->stack[i] == 0) i += 64u;
        if (f->bytes - i > most) most = f->bytes - i;
    }
    return most;
}
std::uint64_t suspensions() noexcept { return g_suspensions; }

std::uint32_t return_address() noexcept { return g_current != nullptr ? return_of(*g_current) : 0u; }

void suspend(psprecomp::AllegrexContext &local) {
    Fiber &f = *g_current;
    *f.live = local;  // the dispatcher continues with the thread that runs next
    f.local = &local;
    f.suspended = true;
    ++g_suspensions;
    swapcontext(&f.context, f.parent);
    // Resumed by resume_at_return: `local` is the fiber's thread, back at return_address().
}

} // namespace gt::fiber
