// Unit tests for the host's answers about threads and what they wait for that never give the turn (host/platform/threads.cpp), and about the pools of blocks
// of one size (host/platform/user_memory.cpp). Plain executable, run by CTest.
#include "platform/threads.hpp"
#include "platform/answers.hpp"
#include "platform/by_number.hpp"
#include "platform/turns.hpp"
#include "platform/user_memory.hpp"
#include "platform_stand_in.hpp"
#include "test_runtime.hpp"

#include <cstdio>
#include <cstring>

namespace {

namespace host = gt::host;
using namespace gt::threads;
using gt::s32;
using gt::u32;

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr s32 error(u32 number) { return static_cast<s32>(number); }

constexpr u32 kText = 0x08900000u, kOut = 0x08900400u, kLock = 0x08900800u, kLow = 0x08A00000u, kHigh = 0x08B00000u;
constexpr s32 kNoThread = error(0x80020198u), kNotAsleep = error(0x800201A4u), kNoRoom = error(0x80020190u);

u32 text(const char *what) {
    host::memory().copy_in(kText, {reinterpret_cast<const std::uint8_t *>(what), std::strlen(what) + 1u});
    return kText;
}

void start() {
    host::start_user_memory(kLow, kHigh);
    start_threads();
    thread_table.threads.emplace(0, ThreadRecord{.name = "module_start", .priority = 32u, .state = ThreadState::Running});
}

s32 a_thread(s32 bytes = 0x1000) { return host::create_thread(text("engine"), 0x08804000u, 0x18u, bytes, 0x80004000u, 0u); }

void threads() {
    auto &memory = host::memory();
    start();
    check(host::get_thread_id() == 0 && host::get_thread_current_priority() == 32, "the first thread is the program's");
    memory.store32(kHigh - 0x500u, 7u);
    const s32 thread = a_thread(0x801);
    check(thread == 1, "threads count from one");
    const ThreadRecord &made = thread_table.threads.at(thread);
    check(made.name == "engine" && made.entry == 0x08804000u && made.priority == 0x18u && made.attributes == 0x80004000u && made.state == ThreadState::Created, "as it was asked for");
    check(made.stack_top == kHigh && made.stack_bottom == kHigh - 0x900u && made.stack_size == 0x900u && host::user_memory().high == kHigh - 0x900u, "its stack comes from the high end, in pieces of 256");
    check(memory.load32(kHigh - 0x500u) == 0u && memory.load32(made.stack_bottom) == 1u, "empty, with its number at the bottom");
    check(made.kernel_context == kHigh - 0x100u && memory.load32(kHigh - 0x40u) == 1u && memory.load32(kHigh - 0x38u) == made.stack_bottom && memory.load32(kHigh - 8u) == 0xFFFFFFFFu &&
              memory.load32(kHigh - 4u) == 0xFFFFFFFFu, "and the console's own part at the top");
    check(host::create_thread(kText, 0u, 0u, 0x1FF, 0u, 0u) == error(0x80020194u) && host::create_thread(kText, 0u, 0u, 0x200, 0u, 0u) == 2, "a stack has 512 bytes at least");
    check(host::create_thread(kText, 0u, 0u, 0x200000, 0u, 0u) == kNoRoom && host::create_thread(kText, 0u, 0u, -1, 0u, 0u) == kNoRoom && thread_table.threads.size() == 3u, "and has to fit");
    check(host::create_thread(0u, 0u, 0u, 0x200, 0u, 0u) == 3 && thread_table.threads.at(3).name == "unnamed", "nobody has to name it");

    check(host::get_thread_stack_free_size(thread) == 0x8B0 && host::get_thread_stack_free_size(99) == kNoThread, "what nobody wrote on of its stack");
    memory.store32(made.stack_bottom + 0x100u, 1u);
    check(host::get_thread_stack_free_size(thread) == 0xF0, "up to the first thing written");
    thread_table.current_uid = thread;
    check(host::get_thread_stack_free_size(0) == 0xF0 && host::get_thread_id() == 1 && host::get_thread_current_priority() == 0x18, "number 0 is who asks");
    check(host::change_current_thread_attr(0u, 0x4000'0001u) == 0 && made.attributes == 0xC000'4001u, "attributes are added");
    check(host::change_current_thread_attr(1u, 0u) == error(0x800200D2u) && made.attributes == 0xC000'4001u, "and none taken away");
    thread_table.current_uid = 77;
    check(host::change_current_thread_attr(0u, 1u) == 0 && host::get_thread_current_priority() == -1, "for a thread that nobody knows");
}

void a_threads_state() {
    auto &memory = host::memory();
    start();
    host::console().cpu().set_gpr(28, 0x12345678u);
    const s32 thread = a_thread();
    ThreadRecord &made = thread_table.threads.at(thread);
    made.wakeup_count = 3u, made.exit_status = 9u;
    const auto asked = [&](u32 bytes) {
        for (u32 at = 0u; at < 0x70u; at += 4u) memory.store32(kOut + at, 0xAAAAAAAAu);
        memory.store32(kOut, bytes);
        return host::refer_thread_status(static_cast<u32>(thread), kOut);
    };
    const auto word = [&](u32 at) { return memory.load32(kOut + at); };
    check(asked(0x68u) == 0 && memory.read_c_string(kOut + 4u) == "engine" && word(0x24u) == 0x80004000u && word(0x2Cu) == 0x08804000u, "its name, its attributes and where it starts");
    check(word(0x30u) == made.stack_bottom && word(0x34u) == 0x1000u && word(0x38u) == 0x12345678u, "its stack, and the global pointer that all share");
    check(word(0x3Cu) == 0x18u && word(0x40u) == 0x18u && word(0x4Cu) == 3u && word(0x50u) == 9u && word(0x44u) == 0u && word(0x64u) == 0u, "its priority, its wake-ups and how it ended");
    check(word(0u) == 0x68u && word(0x68u) == 0xAAAAAAAAu, "and nothing after it");
    check(asked(0x54u) == 0 && word(0x50u) == 9u && word(0x54u) == 0xAAAAAAAAu, "as much as the game has room for");
    check(asked(0x100u) == 0 && word(0x68u) == 0xAAAAAAAAu, "never more than there is");
    check(asked(0x50u) == error(0x800200D2u) && word(4u) == 0xAAAAAAAAu, "but all that it says");
    check(host::refer_thread_status(99u, kOut) == kNoThread && host::refer_thread_status(static_cast<u32>(thread), 0u) == error(0x800200D3u), "of a thread that there is, in a place that there is");
    made.name = std::string(40u, 'x');
    check(asked(0x68u) == 0 && memory.read_c_string(kOut + 4u) == std::string(31u, 'x'), "a long name is cut");
    const std::pair<ThreadState, u32> states[] = {{ThreadState::Running, 1u}, {ThreadState::Ready, 2u}, {ThreadState::Sleeping, 4u}, {ThreadState::Delayed, 4u},
                                                  {ThreadState::IoDeferred, 4u}, {ThreadState::Created, 16u}, {ThreadState::Completed, 16u}};
    for (const auto &[state, number] : states) {
        made.state = state;
        check(asked(0x68u) == 0 && word(0x28u) == number, "running, ready, waiting or stopped");
    }
    thread_table.current_uid = thread;
    made.name = "engine";
    memory.store32(kOut, 0x68u);
    check(host::refer_thread_status(0u, kOut) == 0 && memory.read_c_string(kOut + 4u) == "engine", "number 0 is who asks");
}

void a_threads_end() {
    start();
    const s32 first = a_thread(), second = a_thread(), third = a_thread();
    for (const s32 thread : {second, third}) gt::turns::start(thread, [] {});
    check(thread_table.lowest_stack == kHigh - 0x3000u, "how far down the stacks have come");
    const s32 semaphore = host::create_semaphore(text("sema"), 0u, 1, 2, 0u), flag = host::create_event_flag(text("flag"), 0x200u, 5u, 0u);
    thread_table.current_uid = second;
    const s32 callback = host::create_callback(text("hears"), 0x08804100u, 7u), other = [&] { thread_table.current_uid = first; return host::create_callback(kText, 0u, 0u); }();
    semaphore_table.semaphores.at(semaphore).waiters = {{.uid = second}, {.uid = first}};
    event_flag_table.flags.at(flag).waiters = {{.uid = second}};
    thread_table.thread_end_waiters[first] = {second};
    thread_table.thread_end_waiters[third] = {second, first};
    check(host::delete_thread(0) == kNotAsleep && host::delete_thread(first) == kNotAsleep && host::delete_thread(99) == kNoThread, "neither who asks nor one that there is not");
    for (const ThreadState state : {ThreadState::Ready, ThreadState::Running, ThreadState::Sleeping, ThreadState::Delayed}) {
        thread_table.threads.at(second).state = state;
        check(host::delete_thread(second) == kNotAsleep, "nor one that works");
    }
    thread_table.threads.at(second).state = ThreadState::Completed;
    const u32 bottom = thread_table.threads.at(second).stack_bottom;
    check(host::delete_thread(second) == 0 && host::delete_thread(second) == kNoThread && !gt::turns::has(second) && gt::turns::has(third), "one that has ended");
    check(semaphore_table.semaphores.at(semaphore).waiters.size() == 1u && event_flag_table.flags.at(flag).waiters.empty(), "it waits for nothing any more");
    check(!thread_table.thread_end_waiters.contains(first) && thread_table.thread_end_waiters.at(third).size() == 1u, "nor for another to end");
    check(!callback_table.callbacks.contains(callback) && callback_table.callbacks.contains(other), "and its callbacks go with it");
    check(thread_table.free_stacks.size() == 1u && a_thread(0x800) == 4 && thread_table.threads.at(4).stack_bottom == bottom + 0x800u, "its stack is used again, from the high part");
    check(a_thread(0x800) == 5 && thread_table.threads.at(5).stack_bottom == bottom && thread_table.free_stacks.empty(), "until none is left");
    gt::turns::start(5, [] {});
    isolated = true;
    check(host::delete_thread(5) == 0 && gt::turns::has(5), "in a case of the harness its stack stays: the threads are put back afterwards");
    isolated = false;
    check(host::delete_thread(4) == 0 && thread_table.free_stacks.size() == 1u && host::delete_thread(third) == 0 && thread_table.free_stacks.empty(), "pieces that touch are one");
    check(host::user_memory().high == kHigh - 0x1000u && host::delete_thread(3) == kNoThread, "and at the end of the free memory they go back to it");
    const s32 small = a_thread(0x400), wall = a_thread(0x200), large = a_thread(0x800), last = a_thread(0x200);
    const u32 best = thread_table.threads.at(small).stack_bottom;
    host::delete_thread(large), host::delete_thread(small);
    check(wall < last && a_thread(0x400) > last && thread_table.threads.at(last + 1).stack_bottom == best, "the smallest piece where it fits");
}

void callbacks() {
    start();
    const s32 first = host::create_callback(text("GeCallback"), 0x08804100u, 7u);
    check(first == 0x200 && host::create_callback(0u, 1u, 0u) == 0x201 && callback_table.callbacks.at(0x201).name == "callback", "with numbers of their own");
    const CallbackRecord &made = callback_table.callbacks.at(first);
    check(made.function == 0x08804100u && made.common == 7u && made.owner_uid == 0 && made.notify_count == 0u, "as it was asked for, and nothing to hear yet");
    disc_ready();
    check(made.notify_count == 0u, "the disc is not its business");
    const s32 disc = host::create_callback(text("UMDCallback"), 0x08804200u, 0u);
    check(callback_table.callbacks.at(disc).notify_count == 1u && callback_table.callbacks.at(disc).notify_argument == 6u, "the one for the disc hears at once that it is ready");
    const s32 late = host::create_callback(kText, 0x08804200u, 0u);
    check(callback_table.callbacks.at(late).notify_count == 0u, "and only the first");
    check(host::delete_callback(disc) == 0 && host::delete_callback(disc) == error(0x800201A1u), "deleted once");
    start();
    const s32 early = host::create_callback(text("UMDCallback"), 0u, 0u);
    check(callback_table.callbacks.at(early).notify_count == 0u, "with no disc it waits");
    disc_ready();
    check(callback_table.callbacks.at(early).notify_count == 1u, "and hears of it later");
}

void semaphores_and_flags() {
    start();
    const s32 full = error(0x800201B0u);
    check(host::create_semaphore(text("sema"), 0u, 1, 2, 0u) == 0x300 && semaphore_table.semaphores.at(0x300).name == "sema" && semaphore_table.semaphores.at(0x300).count == 1 &&
              semaphore_table.semaphores.at(0x300).maximum == 2, "a semaphore as it was asked for");
    check(host::create_semaphore(kText, 0u, -1, 2, 0u) == full && host::create_semaphore(kText, 0u, 3, 2, 0u) == full && host::create_semaphore(kText, 0u, 0, -1, 0u) == full, "a count that can be");
    check(host::create_semaphore(0u, 0u, 0, 0, 0u) == 0x301, "one that is always closed too: the sound of the game has one");
    check(host::create_event_flag(text("flag"), 0x200u, 6u, 0u) == 0x600 && event_flag_table.flags.at(0x600).current_pattern == 6u && event_flag_table.flags.at(0x600).attributes == 0x200u &&
              event_flag_table.flags.at(0x600).initial_pattern == 6u, "a flag as it was asked for");
    check(host::create_event_flag(text("UmdStreamEventFlag"), 0u, 6u, 0u) == 0x601 && event_flag_table.flags.at(0x601).current_pattern == 7u && event_flag_table.flags.at(0x601).initial_pattern == 6u,
          "the one that reads the disc starts awake");
}

void locks() {
    start();
    const s32 first = host::create_mutex(text("mutex"), 0x200u, 0, 0u), taken = host::create_mutex(0u, 0u, 2, 0u);
    check(first == 0x284 && taken == 0x285 && mutexes.at(first).name == "mutex" && mutexes.at(first).attributes == 0x200u && mutexes.at(first).owner == -1 && mutexes.at(first).count == 0, "free");
    check(mutexes.at(taken).owner == 0 && mutexes.at(taken).count == 2, "or taken by who makes it");
    check(host::delete_mutex(first) == 0 && host::delete_mutex(first) == error(0x800201C3u), "deleted once");

    auto &memory = host::memory();
    const auto word = [&](u32 at) { return memory.load32(kLock + at); };
    for (u32 at = 0u; at < 36u; at += 4u) memory.store32(kLock + at, 0xAAAAAAAAu);
    const s32 number = next_light_mutex;
    check(host::create_lw_mutex(kLock, kText, 0x200u, 0, 0u) == 0 && word(0u) == 0u && word(4u) == 0u && word(8u) == 0x200u && word(12u) == 0u && word(16u) == static_cast<u32>(number) && word(28u) == 0u &&
              word(32u) == 0xAAAAAAAAu, "a light one lives in the game's memory");
    check(next_light_mutex == number + 1 && host::create_lw_mutex(0u, kText, 0u, 0, 0u) == error(0x800200D3u) && next_light_mutex == number + 1, "which has to be there");
    thread_table.current_uid = 4;
    check(host::try_lock_lw_mutex(kLock, 1) == 0 && word(0u) == 1u && word(4u) == 4u, "taken");
    check(host::try_lock_lw_mutex(kLock, 2) == 0 && word(0u) == 3u, "and again by the same thread, when it allows that");
    thread_table.current_uid = 5;
    check(host::try_lock_lw_mutex(kLock, 1) == error(0x800201C4u) && word(0u) == 3u && word(4u) == 4u, "but not by another");
    check(host::create_lw_mutex(kLock, kText, 0u, 1, 0u) == 0 && word(4u) == 5u && host::try_lock_lw_mutex(kLock, 1) == error(0x800201C4u), "nor twice, when it does not");
    light_mutex_waiters[kLock].push_back({.uid = 4});
    isolated = true;
    (void)host::delete_lw_mutex(kLock);
    check(refused == 1 && word(16u) != 0u && light_mutex_waiters.contains(kLock), "a case of the harness cannot forget who waits");
    light_mutex_waiters.clear();
    check(host::delete_lw_mutex(kLock) == 0 && refused == 1 && word(16u) == 0u, "but deletes one that nobody waits for");
    isolated = false;
    light_mutex_waiters[kLock].push_back({.uid = 4});
    check(host::delete_lw_mutex(kLock) == 0 && light_mutex_waiters.empty() && host::delete_lw_mutex(4u) == 0, "nothing is left of it");
}

void interrupts() {
    start();
    check(host::register_sub_intr_handler(30u, 2u, 0x08804000u, 9u) == 0 && sub_interrupts.at(sub_interrupt_key(30u, 2u)).handler == 0x08804000u &&
              sub_interrupts.at(sub_interrupt_key(30u, 2u)).argument == 9u && !sub_interrupts.at(sub_interrupt_key(30u, 2u)).enabled, "a function for the vblank, still off");
    check(host::register_sub_intr_handler(30u, 2u, 0x08804000u, 9u) == error(0x80020067u) && host::register_sub_intr_handler(67u, 2u, 0x08804000u, 9u) == error(0x80020064u) &&
              host::register_sub_intr_handler(66u, 2u, 0x08804000u, 9u) == 0 && host::register_sub_intr_handler(30u, 3u, 0u, 9u) == error(0x80020064u), "one for each place, and places that there are");
    check(host::enable_sub_intr(30u, 2u) == 0 && sub_interrupts.at(sub_interrupt_key(30u, 2u)).enabled && host::enable_sub_intr(30u, 3u) == error(0x80020068u), "on");
    check(host::release_sub_intr_handler(30u, 2u) == 0 && host::release_sub_intr_handler(30u, 2u) == error(0x80020068u), "and gone");
    check(host::cpu_suspend_intr() == 1, "they are always on");
    host::cpu_resume_intr(1u);
}

void pools() {
    start();
    auto &memory = host::memory();
    const s32 wrong = error(0x800201B0u), unknown = error(0x800201A8u);
    const s32 pool = host::create_fixed_pool(kText, 2, 0u, 0x90u, 2u, 0u);
    check(pool == 0x500 && host::user_memory().low == kLow + 0x200u, "from the low end, in pieces of 256");
    check(host::create_fixed_pool(kText, 2, 0u, 0u, 2u, 0u) == wrong && host::create_fixed_pool(kText, 2, 0u, 2u, 0u, 0u) == wrong && host::create_fixed_pool(kText, 2, 0u, 0x10000u, 0x10000u, 0u) == wrong,
          "blocks that have a size, and a sum that can be");
    check(host::create_fixed_pool(kText, 2, 0u, 0x100000u, 1u, 0u) == kNoRoom, "and that fit");
    check(host::try_allocate_from_fixed_pool(pool, kOut) == 0 && memory.load32(kOut) == kLow && host::try_allocate_from_fixed_pool(pool, kOut) == 0 && memory.load32(kOut) == kLow + 0x90u, "one after the other");
    check(host::try_allocate_from_fixed_pool(pool, kOut) == kNoRoom && memory.load32(kOut) == kLow + 0x90u, "until there are no more");
    check(host::try_allocate_from_fixed_pool(1, kOut) == unknown && host::try_allocate_from_fixed_pool(pool, 0u) == unknown, "of a pool that there is");
    const s32 next = host::create_fixed_pool(kText, 2, 0u, 0x100u, 1u, 0u);
    check(next == 0x501 && host::delete_fixed_pool(pool) == 0 && host::delete_fixed_pool(pool) == unknown && host::user_memory().low == kLow + 0x300u, "deleted once; its place is lost when another is after it");
    check(host::delete_fixed_pool(next) == 0 && host::user_memory().low == kLow + 0x200u, "and free again when it was the last");
}

void by_number(psprecomp::Runtime &runtime) {
    start();
    psprecomp::AllegrexContext registers{};
    const auto call = [&](const char *library, u32 number, std::initializer_list<u32> arguments) {
        unsigned place = 4u;
        for (const u32 argument : arguments) registers.set_gpr(place++, argument);
        registers.set_gpr(2, 0x55u), registers.set_gpr(31, 0x08804124u), registers.pc = 0x08C7A9D0u;
        runtime.invoke_import(library, number, registers);
        check(registers.pc == 0x08804124u, "an answer goes back to who called, also when other threads had the turn in the middle");
        return registers.gpr[2];
    };
    check(call("ThreadManForUser", 0x446D8DE6u, {text("engine"), 0x08804000u, 0x20u, 0x300u, 0x11u, 0u}) == 1u && thread_table.threads.at(1).stack_size == 0x300u &&
              thread_table.threads.at(1).attributes == 0x11u, "sceKernelCreateThread takes six");
    check(call("Kernel_Library", 0x5F10D406u, {1u}) == 0x55u, "sceKernelCpuResumeIntr answers nothing");
    check(call("ThreadManForUser", 0x293B45B8u, {}) == 0u, "sceKernelGetThreadId");
}

}  // namespace

int main() {
    gt::TestRuntime runtime;
    host::start_console(runtime);
    host::register_by_number(runtime);
    threads();
    a_threads_state();
    a_threads_end();
    callbacks();
    semaphores_and_flags();
    locks();
    interrupts();
    pools();
    by_number(runtime);
    if (failures == 0) std::puts("platform_threads: ok");
    return failures == 0 ? 0 : 1;
}
