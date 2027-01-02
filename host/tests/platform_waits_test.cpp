// Unit tests for the threads of the game that take turns (host/platform/scheduler.cpp) and for what they wait for (host/platform/waits.cpp). Each test is a
// small game: threads that note what happens, in its order. Plain executable, run by CTest.
#include "platform/scheduler.hpp"
#include "direct_call.hpp"
#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "platform/thread_errors.hpp"
#include "platform/turns.hpp"
#include "platform/user_memory.hpp"
#include "platform_stand_in.hpp"
#include "test_runtime.hpp"

#include <cstdio>
#include <functional>
#include <map>
#include <string>

namespace {

namespace host = gt::host;
using namespace gt::threads;
using gt::s32;
using gt::u32;

int failures = 0;

void check(bool condition, const std::string &what) {
    if (condition) return;
    std::fprintf(stderr, "FAIL: %s\n", what.c_str());
    ++failures;
}

constexpr u32 kLow = 0x08A00000u, kHigh = 0x08C00000u, kCode = 0x08800000u, kOut = 0x08900400u, kLock = 0x08900800u;

// ---- The functions of the small game, each at an address of its own.
std::map<u32, std::function<void(psprecomp::AllegrexContext &)>> functions;
std::string happened;

void a_function(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    const u32 at = ctx.pc;
    const auto work = functions.at(at);  // a copy: the thread may be forgotten in the middle
    work(ctx);
    if (ctx.pc == at) ctx.pc = ctx.gpr[31];  // else it jumped to another one
}
u32 function(psprecomp::Runtime &rt, std::function<void(psprecomp::AllegrexContext &)> work) {
    const u32 at = kCode + 16u * static_cast<u32>(functions.size());
    functions[at] = std::move(work);
    rt.register_function(at, &a_function, "test");
    return at;
}
s32 made(psprecomp::Runtime &rt, u32 priority, std::function<void()> work) {
    return host::create_thread(0u, function(rt, [work = std::move(work)](psprecomp::AllegrexContext &) { work(); }), priority, 0x1000, 0u, 0u);
}
s32 started(psprecomp::Runtime &rt, u32 priority, std::function<void()> work) {
    const s32 thread = made(rt, priority, std::move(work));
    check(host::start_thread(thread, 0, 0u) == 0, "a thread starts");
    return thread;
}

// Runs a game until all its threads end, and gives what happened.
std::string game(const std::function<void(psprecomp::Runtime &)> &first, const char *ends = "All PSP threads completed") {
    gt::TestRuntime runtime;
    host::start_console(runtime);
    host::start_user_memory(kLow, kHigh);
    start_threads();
    virtual_time_us = 0u;
    thread_table.threads.emplace(0, ThreadRecord{.name = "first", .priority = 32u, .state = ThreadState::Running});
    functions.clear(), happened.clear();
    runtime.cpu().set_gpr(28, 0x1234u), runtime.cpu().set_gpr(29, 0x09F00000u);
    run_threads(runtime, function(runtime, [&](psprecomp::AllegrexContext &) { first(runtime); }));
    check(runtime.stopped() && runtime.stop_reason().find(ends) != std::string::npos, "it ends as it has to: " + runtime.stop_reason());
    return happened;
}
void is(const std::string &is, const std::string &wanted, const char *what) { check(is == wanted, std::string(what) + ": " + is + ", not " + wanted); }
void note(const char *what) { happened += what; }
void note(s32 answer) { happened += answer == 0 ? "=" : "!"; }

// ---- Who runs

void turns() {
    is(game([](auto &rt) {
           started(rt, 40u, [] { note("c"); });
           note("a");
           started(rt, 20u, [] { note("b"); });  // goes before: it runs at once
           note("a");
       }), "abac", "the lowest number first, and at once");
    is(game([](auto &rt) {
           for (const char *name : {"b", "c", "d"}) started(rt, 32u, [name] { note(name), host::delay_thread(10u), note(name); });
           note("a");
       }), "abcdbcd", "the same number: in the order in which they were ready");
    is(game([](auto &rt) {
           started(rt, 40u, [] { note("b"), host::delay_thread(100u), note("b"); });
           started(rt, 40u, [] { note("c"), host::delay_thread(50u), note("c"); });
           host::delay_thread(1000u);
           note("a"), check(virtual_time_us == 1000u, "the clock jumps when all wait");
       }), "bccba", "who waited less goes first");
    is(game([](auto &rt) {  // what a thread is given, and what it starts with
           host::memory().store32(kOut, 77u);
           const u32 at = function(rt, [](psprecomp::AllegrexContext &ctx) {
               const auto &mine = thread_table.threads.at(host::get_thread_id());
               check(ctx.gpr[4] == 4u && host::memory().load32(ctx.gpr[5]) == 77u && ctx.gpr[5] >= mine.stack_bottom && ctx.gpr[5] < mine.kernel_context, "a copy of what it is given, on its stack");
               check(ctx.gpr[28] == 0x1234u && ctx.gpr[29] < ctx.gpr[5] && ctx.gpr[29] % 16u == 0u && ctx.gpr[26] == mine.kernel_context, "its registers");
               note("b");
           });
           host::start_thread(host::create_thread(0u, at, 20u, 0x1000, 0u, 0u), 4, kOut);
       }), "b", "its arguments");
    is(game([](auto &rt) {
           const s32 thread = made(rt, 40u, [] {});
           note(host::start_thread(99, 0, 0u)), note(host::start_thread(thread, 0, 0u)), note(host::start_thread(thread, 0, 0u));
       }), "!=!", "one that there is, once");
    game([](auto &rt) { started(rt, 20u, [] { host::sleep_thread(); }), host::sleep_thread(); }, "deadlock while waiting for sleep");
}

void their_place() {
    is(game([](auto &rt) {
           const s32 gate = host::create_semaphore(0u, 0u, 0, 1, 0u);
           started(rt, 32u, [gate] { note("b"), host::wait_semaphore(gate, 1, 0u), note("b"); });
           host::delay_thread(1u), note("a"), host::signal_semaphore(gate, 1), note("a");
       }), "baab", "one of the same number does not take the turn");
    is(game([](auto &rt) {
           const u32 inside = function(rt, [](psprecomp::AllegrexContext &ctx) {
               const auto before = gt::call_place;
               host::delay_thread(5u);
               check(gt::call_place.registers == before.registers && gt::call_place.registers == &ctx && gt::call_place.depth == before.depth && before.depth == 1u, "each thread has its own calls");
               note("a");
           });
           const u32 other = function(rt, [](psprecomp::AllegrexContext &) { note("b"), host::delay_thread(9u), note("b"); });
           started(rt, 20u, [&rt, other] { host::delay_thread(1u), (void)gt::call_guest(rt, *gt::call_place.registers, other, {}); });
           (void)gt::call_guest(rt, *gt::call_place.registers, inside, {});
       }), "bab", "in the middle of a call");
}

void ends() {
    is(game([](auto &rt) {
           const s32 thread = started(rt, 40u, [] { note("b"), host::exit_thread(5), note("never"); });
           note(host::wait_thread_end(thread, 0u)), note("a");
           check(thread_table.threads.at(thread).exit_status == 5u && !gt::turns::has(thread), "how it ended, and nothing is left of its stack");
           note(host::wait_thread_end(thread, 0u)), note(host::wait_thread_end(99, 0u)), note(host::delete_thread(thread));
       }), "b=a=!=", "who waits for the end of another");
    is(game([](auto &rt) {
           const s32 thread = started(rt, 40u, [] { note("b"), host::exit_delete_thread(0), note("never"); });
           note(host::wait_thread_end(thread, 0u));
           check(!thread_table.threads.contains(thread) && !gt::turns::has(thread), "nothing is left of it");
           for (int n = 0; n < 40; ++n) started(rt, 20u, [] { host::exit_delete_thread(0); });
           check(gt::turns::stacks() < 10u, "a stack is used again");
       }), "b=", "one that ends for good");
    is(game([](auto &rt) {
           const s32 thread = started(rt, 20u, [] { note("b"), host::sleep_thread(), note("never"); });
           started(rt, 20u, [thread] { check(host::wait_thread_end(thread, 0u) == kTerminated, "and who waited for it is told"), note("c"); });
           note(host::terminate_delete_thread(thread)), note(host::terminate_delete_thread(thread)), note(host::terminate_delete_thread(0));
           host::delay_thread(1u);
       }), "b=!!c", "one that another ends");
}

void other_threads() {
    is(game([](auto &rt) {
           const s32 thread = started(rt, 20u, [] { note("b"), host::sleep_thread(), note("b"), host::sleep_thread(), note("b"); });
           note("a"), note(host::wakeup_thread(thread)), note("a");
           note(host::wakeup_thread(thread)), note(host::wakeup_thread(thread)), note(host::wakeup_thread(99));
       }), "bab=ab=!!", "asleep until another wakes it");
    is(game([](auto &rt) {
           const s32 thread = started(rt, 40u, [] { note("b"), host::sleep_thread(), note("b"); });
           note(host::wakeup_thread(thread)), note("a");
       }), "=abb", "woken before it sleeps, it does not sleep");
    is(game([](auto &rt) {
           const s32 gate = host::create_semaphore(0u, 0u, 0, 1, 0u);
           const s32 thread = started(rt, 20u, [gate] { note(host::wait_semaphore(gate, 1, 0u)), note("b"); });
           note(host::wakeup_thread(thread)), note("a"), host::signal_semaphore(gate, 1);
       }), "=a=b", "who waits for something else is not asleep");
    is(game([](auto &rt) {
           const s32 thread = started(rt, 40u, [] { note("b"), host::delay_thread(10u), note("b"); });
           note(host::suspend_thread(thread)), note(host::suspend_thread(thread)), host::delay_thread(5u), note("a"), note(host::resume_thread(thread)), note(host::resume_thread(thread));
           host::delay_thread(5u), note("a"), host::suspend_thread(thread), host::delay_thread(50u), note("a"), host::resume_thread(thread);
       }), "=!a=!baab", "stopped by another until it lets it go");
    is(game([](auto &rt) {
           const s32 thread = started(rt, 40u, [] { note("b"); });
           note("a"), note(host::change_thread_priority(thread, 9)), note(host::change_thread_priority(0, 200)), note(host::change_thread_priority(99, 20));
       }), "ab=!!", "a change of priority");
}

// ---- What they wait for

void semaphores() {
    is(game([](auto &rt) {
           const s32 gate = host::create_semaphore(0u, 0u, 1, 3, 0u);
           note(host::wait_semaphore(gate, 1, 0u)), note(host::wait_semaphore(gate, 4, 0u)), note(host::wait_semaphore(99, 1, 0u));
           started(rt, 20u, [gate] { note("b"), note(host::wait_semaphore(gate, 2, 0u)), note("b"); });
           started(rt, 20u, [gate] { note("c"), note(host::wait_semaphore(gate, 1, 0u)), note("c"); });
           note("a"), note(host::signal_semaphore(gate, 1)), note("a"), note(host::signal_semaphore(gate, 2)), note(host::signal_semaphore(gate, 4));
       }), "=!!bca=c=a=b=!", "each when there is what it asked for");
    is(game([](auto &rt) {
           const s32 gate = host::create_semaphore(0u, 0u, 0, 3, 0u);
           started(rt, 20u, [gate] { check(host::wait_semaphore(gate, 2, 0u) == kDeleted, "told that it is gone"), note("b"); });
           note("a"), note(host::delete_semaphore(gate)), note(host::delete_semaphore(gate));
       }), "ab=!", "deleted meanwhile");
}

void flags() {
    is(game([](auto &rt) {
           const s32 flag = host::create_event_flag(0u, 0x200u, 1u, 0u);
           check(host::wait_event_flag(flag, 3u, 1u, kOut, 0u) == 0 && host::memory().load32(kOut) == 1u, "any of them");
           note(host::wait_event_flag(flag, 0u, 0u, 0u, 0u)), note(host::wait_event_flag(flag, 1u, 2u, 0u, 0u)), note(host::wait_event_flag(99, 1u, 0u, 0u, 0u));
           started(rt, 20u, [flag] { note("b"), note(host::wait_event_flag(flag, 6u, 0x20u, kOut, 0u)), note("b"), check(host::memory().load32(kOut) == 7u, "what there was"); });
           started(rt, 20u, [flag] { note("c"), note(host::wait_event_flag(flag, 8u, 0x10u, 0u, 0u)), note("c"); });
           note("a"), host::set_event_flag(flag, 2u), note("a"), host::set_event_flag(flag, 4u);
           check(event_flag_table.flags.at(flag).current_pattern == 1u, "and it takes what it waited for");
           note("a"), host::set_event_flag(flag, 8u), check(event_flag_table.flags.at(flag).current_pattern == 0u, "or everything");
       }), "!!!bcaa=ba=c", "each when its bits are there");
    is(game([](auto &rt) {
           const s32 flag = host::create_event_flag(0u, 0u, 0u, 0u);
           started(rt, 20u, [flag] { check(host::wait_event_flag(flag, 2u, 0u, 0u, 0u) == kDeleted, "told that it is gone"), note("b"); });
           note(host::delete_event_flag(flag)), note(host::delete_event_flag(flag)), note(host::set_event_flag(flag, 1u));
       }), "b=!!", "deleted meanwhile");
}

void locks() {
    is(game([](auto &rt) {
           const s32 lock = host::create_mutex(0u, 0x200u, 0, 0u);
           note(host::lock_mutex(lock, 1, 0u)), note(host::lock_mutex(lock, 1, 0u)), note(host::lock_mutex(99, 1, 0u));
           started(rt, 20u, [lock] { note("b"), note(host::unlock_mutex(lock, 1)), note(host::lock_mutex(lock, 1, 0u)), note("b"), host::unlock_mutex(lock, 1); });
           note("a"), host::unlock_mutex(lock, 1), note("a"), host::unlock_mutex(lock, 1), note("a");
           check(mutexes.at(lock).owner == -1 && mutexes.at(lock).count == 0, "free again");
       }), "==!b!aa=ba", "one thread at a time");
    is(game([](auto &rt) {
           host::create_lw_mutex(kLock, 0u, 0x200u, 0, 0u);
           note(host::lock_lw_mutex(kLock, 1, 0u));
           started(rt, 20u, [] { note("b"), note(host::lock_lw_mutex_cb(kLock, 2, 0u)), note("b"), check(host::memory().load32(kLock) == 2u, "so many times"), host::unlock_lw_mutex(kLock, 2); });
           note("a"), check(host::memory().load32(kLock + 12u) == 1u, "one waits"), note(host::unlock_lw_mutex(kLock, 1)), note("a"), note(host::unlock_lw_mutex(kLock, 1));
           check(host::memory().load32(kLock) == 0u && host::memory().load32(kLock + 4u) == 0u && host::memory().load32(kLock + 12u) == 0u, "free again");
       }), "=ba=b=a!", "the light one too");
}

// ---- What the console calls in the game

void calls() {
    is(game([](auto &rt) {
           const u32 hears = function(rt, [](psprecomp::AllegrexContext &ctx) {
               note("h"), check(ctx.gpr[4] == 1u && ctx.gpr[5] == 9u && ctx.gpr[6] == 7u, "how many times, what and for whom");
               check(host::check_callback() == 0, "not while it hears");
           });
           const s32 news = host::create_callback(0u, hears, 7u);
           check(host::check_callback() == 0, "nothing new");
           callback_table.callbacks.at(news).notify_count = 1u, callback_table.callbacks.at(news).notify_argument = 9u;
           note("a"), check(host::check_callback() == 1 && host::check_callback() == 0, "once"), note("a");
           check(virtual_time_us == 100u, "each question takes 25 microseconds");
       }), "aha", "news");
    is(game([](auto &rt) {  // the functions of the vblank run once in each one, on the wait that ends at it
           for (const u32 slot : {0u, 2u}) {
               host::register_sub_intr_handler(30u, slot, function(rt, [slot](psprecomp::AllegrexContext &ctx) {
                   note(slot == 0u ? "x" : "y"), check(ctx.gpr[4] == slot && ctx.gpr[5] == slot + 5u && in_vblank_handler(), "its number and its argument");
               }), slot + 5u);
               host::enable_sub_intr(30u, slot);
           }
           note("a"), host::delay_thread(100u), note("a"), host::delay_thread(16683u), note("a");
           host::delay_thread(5u), note("a"), host::delay_thread(5u * 16683u), note("a");
           check(!in_vblank_handler() && !in_handler(), "and are over");
       }), "aaxyaaa", "the vblank");
    is(game([](auto &rt) {
           host::register_sub_intr_handler(30u, 0u, function(rt, [](psprecomp::AllegrexContext &) { note("x"); }), 0u);
           host::enable_sub_intr(30u, 0u);
           started(rt, 20u, [] { host::delay_thread(16690u), note("b"); });
           host::delay_thread(16695u), note("a");
       }), "xba", "once, also when two threads wait for the same one");
    is(game([](auto &rt) {
           const u32 drawn = function(rt, [](psprecomp::AllegrexContext &ctx) { note("d"), check(ctx.gpr[4] == 3u && ctx.gpr[5] == 4u, "the list and its argument"); });
           call_after_drawing(drawn, 3u, 4u), call_after_drawing(drawn, 3u, 4u);
           note("a"), host::delay_thread(1u), note("a"), host::delay_thread(1u), note("a"), host::delay_thread(1u);
       }), "adada", "a list that is drawn: one in each pause");
    is(game([](auto &rt) {  // the caller's registers are as they were
           const u32 writes = function(rt, [](psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = 6u, ctx.gpr[16] = 1u, ctx.vfpu[3] = 1.0f; });
           psprecomp::AllegrexContext &mine = *gt::call_place.registers;
           mine.gpr[16] = 5u, mine.vfpu[3] = 2.0f;
           check(call_game(Handler::Film, writes, {1u}) == 6u && mine.gpr[16] == 5u && mine.vfpu[3] == 2.0f, "the console keeps the registers"), note("a");
       }), "a", "a call");
}

void reading() {
    is(game([](auto &rt) {
           started(rt, 40u, [] { note("b"), host::delay_thread(1u), note("b"); });
           note("a"), give_turn_while_reading(), note("a"), give_turn_while_reading(), note("a");
       }), "abaab", "while it reads the next one has a turn; with nobody ready it goes on");
}

// ---- The clock, which goes on with the calls

void time_goes_on() {
    set_tick(4u);  // a microsecond each four calls
    is(game([](auto &rt) {
           const u32 nothing = function(rt, [](psprecomp::AllegrexContext &) {});
           started(rt, 20u, [] { note("b"), host::delay_thread(3u), note("b"); });
           for (int n = 0; n < 40; ++n) {
               (void)gt::call_guest(rt, *gt::call_place.registers, nothing, {});
               if (n == 5) note("a");
           }
           note("a");
           check(virtual_time_us >= 10u && virtual_time_us <= 12u, "forty calls, ten microseconds: " + std::to_string(virtual_time_us));
       }), "baba", "who has waited enough runs between two calls of another");
    game([](auto &rt) {  // a change of turn is two calls: the one that gave it and the one that went on, and who asked for it does not count it again
        const s32 gate = host::create_semaphore(0u, 0u, 0, 1, 0u);
        started(rt, 20u, [gate, &rt] {
            for (int n = 0; n < 20; ++n) host::wait_semaphore(gate, 1, 0u), gt::count_call(rt, *gt::call_place.registers);
        });
        const std::uint64_t before = virtual_time_us;
        for (int n = 0; n < 19; ++n) host::signal_semaphore(gate, 1), gt::count_call(rt, *gt::call_place.registers);
        check(virtual_time_us - before == 19u, "nineteen times there and back, four calls each: " + std::to_string(virtual_time_us - before));
        host::signal_semaphore(gate, 1);
    });
    game([](auto &rt) {  // two of the same number that pause in turns: two calls each. What is called for a list that was drawn is two more, and its return
        const u32 drawn = function(rt, [](psprecomp::AllegrexContext &) {});
        started(rt, 32u, [] {
            for (int n = 0; n < 20; ++n) host::delay_thread(0u), gt::count_call(host::console(), *gt::call_place.registers);
        });
        const std::uint64_t before = virtual_time_us;
        for (int n = 0; n < 20; ++n) call_after_drawing(drawn, 0u, 0u), host::delay_thread(0u), gt::count_call(rt, *gt::call_place.registers);
        check(virtual_time_us - before == 30u, "twenty times six calls: " + std::to_string(virtual_time_us - before));
    });
    game([](auto &rt) {  // a function that waits and then jumps to another one: the change of turn four, the wait's own function and the other one, and once more between them
        const u32 other = function(rt, [](psprecomp::AllegrexContext &) {});
        const u32 jumps = function(rt, [other](psprecomp::AllegrexContext &ctx) {
            host::delay_thread(0u), gt::count_call(host::console(), ctx);
            ctx.pc = other;
        });
        started(rt, 32u, [] {
            for (int n = 0; n < 20; ++n) host::delay_thread(0u), gt::count_call(host::console(), *gt::call_place.registers);
        });
        const std::uint64_t before = virtual_time_us;
        for (int n = 0; n < 20; ++n) (void)gt::call_guest(rt, *gt::call_place.registers, jumps, {});
        check(virtual_time_us - before == 35u, "twenty times seven calls: " + std::to_string(virtual_time_us - before));
    });
    set_tick(0u);
    stop_after(0.02);
    game([](auto &) { for (;;) host::delay_thread(1u); }, "Wall-clock limit reached");
    stop_after(0.0);
}

// ---- A case of the harness: nobody else can run

void cases() {
    is(game([](auto &rt) {
           const s32 gate = host::create_semaphore(0u, 0u, 1, 3, 0u), flag = host::create_event_flag(0u, 0u, 1u, 0u);
           const s32 waits = started(rt, 20u, [gate] { host::wait_semaphore(gate, 3, 0u), note("b"); });
           isolated = true;
           const auto breaks = [&](auto &&does, const char *what) {
               const int before = refused;
               does();
               check(refused == before + 1, std::string("it breaks a case: ") + what);
           };
           breaks([&] { host::delay_thread(5u); }, "a pause");
           breaks([&] { host::sleep_thread(); }, "sleep");
           breaks([&] { host::wait_semaphore(gate, 2, 0u); }, "a semaphore");
           breaks([&] { host::signal_semaphore(gate, 2); }, "waking");
           breaks([&] { host::wait_event_flag(flag, 2u, 0u, 0u, 0u); }, "a flag");
           breaks([&] { host::wait_thread_end(waits, 0u); }, "an end");
           breaks([&] { host::check_callback(); }, "news");
           const int before = refused;
           check(host::wait_semaphore(gate, 1, 0u) == 0 && host::signal_semaphore(gate, 1) == 0 && host::wait_event_flag(flag, 1u, 0u, 0u, 0u) == 0 && host::set_event_flag(flag, 4u) == 0 &&
                     refused == before && semaphore_table.semaphores.at(gate).count == 1, "but not what nobody has to wait for");
           isolated = false;
           note("a"), host::signal_semaphore(gate, 2);
       }), "ab", "a case");
}

// As on the console: nothing is asked of the first instruction of the vector unit, neither in the first thread nor in another.
void the_vector_unit_starts_in_order() {
    const auto in_order = [](const psprecomp::AllegrexContext &ctx) { return ctx.vfpu_ctrl[0] == 0xE4u && ctx.vfpu_ctrl[1] == 0xE4u && ctx.vfpu_ctrl[2] == 0u; };
    is(game([&](psprecomp::Runtime &rt) {
           note(in_order(*gt::call_place.registers) ? "first " : "no ");
           const u32 at = function(rt, [&](psprecomp::AllegrexContext &ctx) { note(in_order(ctx) ? "other" : "no"); });
           host::start_thread(host::create_thread(0u, at, 20u, 0x1000, 0u, 0u), 0, 0u);
       }),
       "first other", "each thread starts with the vector unit's settings in order");
}

}  // namespace

int main() {
    turns();
    their_place();
    ends();
    other_threads();
    semaphores();
    flags();
    locks();
    calls();
    reading();
    time_goes_on();
    cases();
    the_vector_unit_starts_in_order();
    if (failures == 0) std::puts("platform_waits: ok");
    return failures == 0 ? 0 : 1;
}
