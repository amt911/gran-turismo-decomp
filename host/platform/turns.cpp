#include "platform/turns.hpp"

#include "platform/stack_switch.hpp"

#include <sys/mman.h>
#include <unistd.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <memory>
#include <unordered_map>
#include <utility>
#include <vector>

namespace gt::turns {
namespace {

constexpr std::size_t kStackBytes = 8u * 1024u * 1024u, kPlacedBytes = 1024u * 1024u;
const std::size_t kPage = static_cast<std::size_t>(sysconf(_SC_PAGESIZE));  // one at the low end cannot be touched: too deep a call faults at once. 4 or 16 KB on a phone

struct Stack {
    char *low{};
    std::size_t bytes{};
};

struct Thread {
    Place place{};  // where it goes on
    Stack stack{};
    std::function<void()> body;
};

std::unordered_map<s32, std::unique_ptr<Thread>> threads;
std::unique_ptr<Thread> ending;  // it was forgotten while it ran: its stack is free when another one has the turn
std::vector<Stack> made, unused;
std::span<std::uint8_t> area;
bool placed = false;
s32 running = -1;
Place outside{};
std::exception_ptr escaped;
std::uint64_t given = 0u;

Stack take_stack() {
    if (!unused.empty()) {
        const Stack stack = unused.back();
        unused.pop_back();
        return stack;
    }
    void *block = MAP_FAILED;
    std::size_t bytes = kStackBytes;
    if (!placed) {
        block = mmap(nullptr, kStackBytes + kPage, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    } else if (area.size() >= kPlacedBytes) {
        block = area.data();
        bytes = kPlacedBytes - kPage;
        area = area.subspan(kPlacedBytes);
    }
    if (block == MAP_FAILED || mprotect(block, kPage, PROT_NONE) != 0) {
        std::fprintf(stderr, "[turns] no room for the stack of thread number %zu\n", made.size() + 1u);
        std::abort();
    }
    made.push_back({static_cast<char *>(block) + kPage, bytes});  // pages of zeros, that take memory when they are used
    return made.back();
}

void release(std::unique_ptr<Thread> thread) {
    if (thread != nullptr) unused.push_back(thread->stack);
}

void begin() {
    release(std::move(ending));
    try {
        threads.at(running)->body();
    } catch (...) {
        escaped = std::current_exception();
    }
    leave();
}

Place &place_of_running() {
    if (running < 0) return outside;
    const auto found = threads.find(running);
    return found != threads.end() ? found->second->place : ending->place;
}

}  // namespace

void start(s32 thread, std::function<void()> body) {
    forget(thread);
    auto made_now = std::make_unique<Thread>();
    made_now->stack = take_stack();
    made_now->body = std::move(body);
    prepare(made_now->place, made_now->stack.low, made_now->stack.bytes, &begin);
    threads.emplace(thread, std::move(made_now));
}

void give(s32 thread) {
    if (thread == running && ending == nullptr) return;
    Place &here = place_of_running();
    Place &there = threads.at(thread)->place;
    running = thread;
    ++given;
    change(here, there);
    release(std::move(ending));  // on the other stack now: whoever was here before may be over
}

void forget(s32 thread) {
    const auto found = threads.find(thread);
    if (found == threads.end()) return;
    if (thread == running) ending = std::move(found->second);
    else release(std::move(found->second));
    threads.erase(found);
}

void run(s32 thread) {
    give(thread);
    if (escaped != nullptr) std::rethrow_exception(std::exchange(escaped, nullptr));
}

void leave() {
    Place &here = place_of_running();
    running = -1;
    change(here, outside);
    std::abort();  // nobody gives the turn to a thread that has left
}

s32 current() noexcept { return running; }
bool has(s32 thread) noexcept { return threads.contains(thread); }

void stacks_from(std::span<std::uint8_t> memory) noexcept {
    area = memory;
    placed = true;
}

std::size_t stacks() noexcept { return made.size(); }

std::size_t deepest_stack() noexcept {  // what was never used is zero
    std::size_t most = 0u;
    for (const Stack &stack : made) {
        std::size_t at = 0u;
        while (at < stack.bytes && stack.low[at] == 0) at += 64u;
        most = std::max(most, stack.bytes - at);
    }
    return most;
}

std::uint64_t turns_given() noexcept { return given; }

}  // namespace gt::turns
