// gt::turns: the threads of the game, each one on its C++ stack, one at a time. With `placed` the stacks are in memory that the test gives.
#include "platform/turns.hpp"

#include <algorithm>
#include <csignal>
#include <cstdio>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

namespace {

namespace turns = gt::turns;

int failures = 0;

void check(bool condition, const char *what) {
    if (condition) return;
    std::fprintf(stderr, "FAIL: %s\n", what);
    ++failures;
}

std::string said;

// About `kib` KiB of stack, every byte written.
__attribute__((noinline)) unsigned dig(unsigned kib) {
    volatile unsigned char frame[1024];
    for (unsigned i = 0; i < sizeof frame; ++i) frame[i] = static_cast<unsigned char>(i | 1u);
    return kib == 0u ? frame[7] : dig(kib - 1u) + frame[kib % 1024u];
}

void two_threads_keep_their_variables() {
    said.clear();
    turns::start(1, [] {
        std::string mine = "a";
        for (int i = 0; i < 3; ++i) {
            said += mine;
            mine += "a";
            turns::give(2);
        }
        turns::leave();
    });
    turns::start(2, [] {
        for (int mine = 1;; ++mine) {
            said += std::to_string(mine);
            turns::give(1);
        }
    });
    check(turns::current() == -1, "nobody runs before the start");
    turns::run(1);
    check(said == "a1aa2aaa3", "each thread goes on where it was, with its variables");
    check(turns::current() == -1 && turns::turns_given() == 7u, "and outside again after the one that leaves");
    turns::forget(1);
    turns::forget(2);
    check(!turns::has(1) && !turns::has(2), "both are over");
}

// Eight numbers alive across each turn: the compiler keeps them in the registers that a function may not change, where the processor has any (ARM: d8 to d15).
__attribute__((noinline)) double eight_numbers(double first, gt::s32 other) {
    double a = first, b = first + 1.0, c = first + 2.0, d = first + 3.0, e = first + 4.0, f = first + 5.0, g = first + 6.0, h = first + 7.0;
    for (int i = 0; i < 100; ++i) {
        turns::give(other);
        a += 1.0, b += a, c += 1.0, d += c, e += 1.0, f += e, g += 1.0, h += g;
    }
    return a + b + c + d + e + f + g + h;
}

void floating_numbers_are_kept() {
    static double one, two;
    one = two = 0.0;
    turns::start(1, [] {
        one = eight_numbers(1.0, 2);
        turns::give(2);
        turns::leave();
    });
    turns::start(2, [] {
        two = eight_numbers(1000.0, 1);
        turns::give(1);
        turns::leave();
    });
    turns::run(1);
    // a, c, e and g grow by 100 in all; b, d, f and h by the sum of what those are after each step: 100 times the first plus 5050
    const auto expected = [](double first) { return 4.0 * first + 12.0 + 400.0 + 4.0 * first + 16.0 + 100.0 * (4.0 * first + 12.0) + 4.0 * 5050.0; };
    check(one == expected(1.0) && two == expected(1000.0), "the floating-point numbers of each thread are its own");
    turns::forget(1);
    turns::forget(2);
}

void stacks_are_used_again() {
    const std::size_t before = std::max<std::size_t>(turns::stacks(), 2u);
    for (int i = 0; i < 20; ++i) {
        turns::start(1, [] { turns::give(2); });
        turns::start(2, [] { turns::forget(1); turns::leave(); });  // one that waits, deleted by another
        turns::run(1);
    }
    turns::forget(2);
    check(turns::stacks() == before, "the stack of a thread that was deleted while it waited is used again");
    for (int i = 0; i < 20; ++i) {
        turns::start(2, [] { turns::leave(); });
        turns::start(1, [] {
            int mine = 5;
            turns::forget(1);
            turns::start(3, [] {});  // it must not take the stack where this one still runs
            said = std::to_string(mine);
            turns::forget(3);
            turns::give(2);
        });
        said.clear();
        turns::run(1);
        check(said == "5" && !turns::has(1), "a thread that ends itself has its stack until it gives the turn");
    }
    turns::forget(2);
    check(turns::stacks() <= before + 1u, "and then it is free too");
}

void started_again_with_the_same_number() {
    said.clear();
    turns::start(1, [] { said += "old "; turns::give(2); said += "never "; });
    turns::start(2, [] { turns::start(1, [] { said += "new"; turns::leave(); }); turns::give(1); });
    turns::run(1);
    check(said == "old new", "a number that is used again is another thread");
    turns::forget(1);
    turns::forget(2);
}

void what_is_thrown_comes_out() {
    turns::start(1, [] {
        try {
            turns::give(2);
        } catch (...) {
            check(false, "what a thread throws is not of the others");
        }
    });
    turns::start(2, [] { throw std::runtime_error("no function"); });
    std::string what;
    try {
        turns::run(1);
    } catch (const std::runtime_error &error) {
        what = error.what();
    }
    check(what == "no function" && turns::current() == -1, "an error of a thread comes out where the game was started");
    turns::start(3, [] { turns::leave(); });
    turns::run(3);  // and the next start does not throw it again
    for (const gt::s32 thread : {1, 2, 3}) turns::forget(thread);
}

void depth(unsigned most_kib) {
    turns::start(1, [] { check(dig(512u) != 0u, "half a megabyte"); turns::leave(); });
    turns::run(1);
    turns::forget(1);
    check(turns::deepest_stack() >= 512u * 1024u && turns::deepest_stack() < 900u * 1024u, "the deepest stack is measured");
    std::fflush(nullptr);
    const pid_t child = fork();
    if (child == 0) {
        std::signal(SIGSEGV, SIG_DFL);
        turns::start(1, [most_kib] { (void)dig(most_kib); turns::leave(); });
        turns::run(1);
        _exit(0);
    }
    int status = 0;
    waitpid(child, &status, 0);
    check(WIFSIGNALED(status) && (WTERMSIG(status) == SIGSEGV || WTERMSIG(status) == SIGBUS), "too deep a call faults, and writes over nobody");
}

}  // namespace

int main(int count, char **words) {
    const bool placed = count > 1 && std::strcmp(words[1], "placed") == 0;
    constexpr std::size_t kArea = 8u * 1024u * 1024u;
    if (placed) {
        void *area = mmap(nullptr, kArea, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
        turns::stacks_from({static_cast<std::uint8_t *>(area), kArea});
        turns::start(1, [area] {
            int mine = 0;
            const auto at = reinterpret_cast<std::uintptr_t>(&mine), low = reinterpret_cast<std::uintptr_t>(area);
            check(at > low && at < low + kArea, "a local variable is in the memory that was given");
            turns::leave();
        });
        turns::run(1);
        turns::forget(1);
    }
    const std::uint64_t given = turns::turns_given();
    if (given == 0u) two_threads_keep_their_variables();
    stacks_are_used_again();
    floating_numbers_are_kept();
    started_again_with_the_same_number();
    what_is_thrown_comes_out();
    depth(placed ? 1100u : 8400u);
    if (failures == 0) std::printf("ok\n");
    return failures == 0 ? 0 : 1;
}
