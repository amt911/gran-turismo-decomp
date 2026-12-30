// The threads of the game and what they wait for: what the console knows of each one. The answers that only look at it or change it are in threads.cpp.
// Who runs, and when, is decided in scheduler.cpp; the answers that can give the turn to another thread are in waits.cpp.
#pragma once

#include "gt/memory.hpp"

#include <cstdint>
#include <deque>
#include <string>
#include <unordered_map>
#include <vector>

namespace gt::threads {

enum class ThreadState { Created, Ready, Running, Sleeping, Delayed, Completed, IoDeferred };

// What the console has called on a thread.
enum class Handler { None, News, Film, Drawing, Vblank };

struct ThreadRecord {
    std::string name;
    u32 entry{};
    u32 priority{};  // the lowest number goes first
    u32 stack_size{};
    u32 attributes{};
    u32 stack_top{};
    u32 stack_bottom{};
    u32 kernel_context{};  // the console's own part of the stack: register k0 points to it
    ThreadState state{ThreadState::Created};
    u32 exit_status{};
    bool externally_suspended{};
    u32 answer{};           // what its wait gives it when it goes on
    std::string waits_for;  // the reason of its last wait
    bool asleep{};          // it waits for sceKernelWakeupThread, and for nothing else
    Handler handler{Handler::None};
    u32 wakeup_count{};
    std::uint64_t delay_until_us{};
    std::uint64_t delay_sequence{};
};

struct ReadyThread {
    s32 uid{};
    std::uint64_t sequence{};  // of those with the same priority, the lowest goes first
};

struct FreeThreadStack {
    u32 bottom{};
    u32 top{};
};

struct ThreadTable {
    s32 next_uid{1};
    s32 current_uid{0};
    u32 lowest_stack{0xFFFFFFFFu};  // the lowest address that a stack ever had
    std::uint64_t next_ready_sequence{1u};
    std::uint64_t next_delay_sequence{1u};
    std::unordered_map<s32, ThreadRecord> threads;
    std::vector<ReadyThread> ready;
    std::unordered_map<s32, std::vector<s32>> thread_end_waiters;
    std::vector<FreeThreadStack> free_stacks;
};

// A function of the game that a thread calls when it asks whether there is news for it.
struct CallbackRecord {
    std::string name;
    u32 function{};
    u32 common{};
    s32 owner_uid{};
    u32 notify_count{};
    u32 notify_argument{};
};

struct CallbackTable {
    s32 next_uid{0x200};
    std::unordered_map<s32, CallbackRecord> callbacks;
};

struct SemaphoreWaiter {
    s32 uid{};
    s32 requested{};
};

struct SemaphoreRecord {
    std::string name;
    s32 count{};
    s32 maximum{};
    std::vector<SemaphoreWaiter> waiters;
};

struct SemaphoreTable {
    s32 next_uid{0x300};
    std::unordered_map<s32, SemaphoreRecord> semaphores;
};

struct EventFlagWaiter {
    s32 uid{};
    u32 requested{};
    u32 mode{};
    u32 output_address{};
};

struct EventFlagRecord {
    std::string name;
    u32 attributes{};
    u32 initial_pattern{};
    u32 current_pattern{};
    std::vector<EventFlagWaiter> waiters;
};

struct EventFlagTable {
    s32 next_uid{0x600};
    std::unordered_map<s32, EventFlagRecord> flags;
};

struct MutexWaiter {
    s32 uid{};
    s32 count{};
};

struct MutexRecord {
    std::string name;
    u32 attributes{};
    s32 owner{-1};
    s32 count{};
    std::deque<MutexWaiter> waiters;
};

constexpr u32 kMutexRecursive = 0x200u;  // the owner may take it again

// A light mutex is 32 bytes of the game's memory: +0 how many times it is taken, +4 by which thread, +8 its attributes, +12 how many wait, +16 its number.
// On the console it is only code of the program. Who waits for it is kept here, by its address.
using LightMutexWaiters = std::unordered_map<u32, std::deque<MutexWaiter>>;

// A function of the game for an interrupt of the console. The game has them for the vblank.
struct SubInterruptRecord {
    u32 handler{};
    u32 argument{};
    bool enabled{};
};

constexpr std::uint64_t sub_interrupt_key(u32 interrupt, u32 slot) { return static_cast<std::uint64_t>(interrupt) << 32u | slot; }

extern ThreadTable thread_table;
extern CallbackTable callback_table;
extern SemaphoreTable semaphore_table;
extern EventFlagTable event_flag_table;
extern std::unordered_map<s32, MutexRecord> mutexes;
extern LightMutexWaiters light_mutex_waiters;
extern s32 next_light_mutex;  // the number of the next one
extern std::unordered_map<std::uint64_t, SubInterruptRecord> sub_interrupts;

void start_threads();  // none yet, and nothing to wait for

u32 thread_priority(s32 uid);  // the last one of all when there is no such thread

// Empties the stack of a thread and writes in it what the console writes.
void lay_stack(const ThreadRecord &thread, s32 uid);

// A thread that will not run again: it waits for nothing, and its stack and its callbacks are free.
void forget_thread(s32 uid);

void wake_who_waits_for_the_end_of(s32 uid, u32 answer);
void set_event_flag_bits(EventFlagRecord &flag, u32 bits);  // who waited for them is ready

// The game has asked for the disc: the callback that it made for that hears that it is ready, now or when it is made.
void disc_ready();

}  // namespace gt::threads
