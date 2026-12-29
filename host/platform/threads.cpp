#include "platform/threads.hpp"

#include "fiber.hpp"
#include "kernel_isolation.hpp"
#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "platform/user_memory.hpp"
#include "thread_stack.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

namespace gt {

threads::ThreadTable threads::thread_table;
threads::CallbackTable threads::callback_table;
threads::SemaphoreTable threads::semaphore_table;
threads::EventFlagTable threads::event_flag_table;
std::unordered_map<s32, threads::MutexRecord> threads::mutexes;
threads::LightMutexWaiters threads::light_mutex_waiters;
s32 threads::next_light_mutex = 0x300;
std::unordered_map<std::uint64_t, threads::SubInterruptRecord> threads::sub_interrupts;

namespace {

using namespace threads;

// PPSSPP v1.20.4, Core/HLE/ErrorCodes.h
constexpr s32 kWrongInterrupt = static_cast<s32>(0x80020064u);
constexpr s32 kInterruptTaken = static_cast<s32>(0x80020067u);
constexpr s32 kNoInterrupt = static_cast<s32>(0x80020068u);
constexpr s32 kNoRoom = static_cast<s32>(0x80020190u);
constexpr s32 kSmallStack = static_cast<s32>(0x80020194u);
constexpr s32 kNoThread = static_cast<s32>(0x80020198u);
constexpr s32 kNoCallback = static_cast<s32>(0x800201A1u);
constexpr s32 kNotStopped = static_cast<s32>(0x800201A4u);
constexpr s32 kWrongCount = static_cast<s32>(0x800201B0u);
constexpr s32 kNoMutex = static_cast<s32>(0x800201C3u);
constexpr s32 kMutexTaken = static_cast<s32>(0x800201C4u);
constexpr s32 kWrongSize = static_cast<s32>(0x800200D2u);
constexpr s32 kWrongAddress = static_cast<s32>(0x800200D3u);

constexpr u32 kLightMutexBytes = 32u;
constexpr u32 kInterrupts = 67u;

s32 next_mutex = 0;
bool disc_asked_for = false, disc_heard_of = false;

std::string name_or(u32 name, const char *none) { return name != 0u ? host::text_at(name) : none; }

auto thread_or_caller(s32 thread) { return thread_table.threads.find(thread == 0 ? thread_table.current_uid : thread); }

void tell_about_the_disc() {
    if (!disc_asked_for || disc_heard_of) return;
    for (auto &[number, callback] : callback_table.callbacks) {
        if (callback.name != "UMDCallback") continue;
        callback.notify_count = 1u;
        callback.notify_argument = 6u;  // there is a disc, and it can be read
        disc_heard_of = true;
    }
}

// The smallest piece of those given back where it fits, from its high part, or from the high end of the free memory.
bool take_stack(ThreadRecord &thread) {
    auto &pieces = thread_table.free_stacks;
    const auto size = [](const FreeThreadStack &piece) { return piece.top - piece.bottom; };
    auto best = pieces.end();
    for (auto it = pieces.begin(); it != pieces.end(); ++it)
        if (size(*it) >= thread.stack_size && (best == pieces.end() || size(*it) < size(*best))) best = it;
    if (best != pieces.end()) {
        thread.stack_top = best->top;
        thread.stack_bottom = best->top -= thread.stack_size;
        if (best->top == best->bottom) pieces.erase(best);
        return true;
    }
    host::UserMemory &memory = host::user_memory();
    const u32 top = memory.high & ~0xFFu;
    if (top < thread.stack_size || top - thread.stack_size < memory.low) return false;
    thread.stack_top = top;
    memory.high = thread.stack_bottom = top - thread.stack_size;
    thread_table.lowest_stack = std::min(thread_table.lowest_stack, thread.stack_bottom);
    return true;
}

// Pieces that touch become one, and one at the end of the free memory goes back to it.
void give_stack_back(const ThreadRecord &thread) {
    if (thread.stack_bottom == 0u || thread.stack_top <= thread.stack_bottom) return;
    auto &pieces = thread_table.free_stacks;
    pieces.push_back({thread.stack_bottom, thread.stack_top});
    std::ranges::sort(pieces, {}, &FreeThreadStack::bottom);
    std::vector<FreeThreadStack> whole;
    for (const FreeThreadStack piece : pieces) {
        if (!whole.empty() && piece.bottom <= whole.back().top) whole.back().top = std::max(whole.back().top, piece.top);
        else whole.push_back(piece);
    }
    pieces = std::move(whole);
    if (const auto last = std::ranges::find(pieces, host::user_memory().high, &FreeThreadStack::bottom); last != pieces.end()) {
        host::user_memory().high = last->top;
        pieces.erase(last);
    }
}

}  // namespace

void threads::start_threads() {
    thread_table = {};
    callback_table = {};
    semaphore_table = {};
    event_flag_table = {};
    mutexes.clear(), light_mutex_waiters.clear(), sub_interrupts.clear();
    next_mutex = 0x284, next_light_mutex = 0x300;
    disc_asked_for = disc_heard_of = false;
}

u32 threads::thread_priority(s32 uid) {
    const auto found = thread_table.threads.find(uid);
    return found != thread_table.threads.end() ? found->second.priority : 0xFFFFFFFFu;
}

void threads::lay_stack(const ThreadRecord &thread, s32 uid) {
    auto &memory = host::memory();
    memory.zero(thread.stack_bottom, thread.stack_size);
    memory.store32(thread.stack_bottom, static_cast<u32>(uid));
    memory.store32(thread.kernel_context + 0xC0u, static_cast<u32>(uid));
    memory.store32(thread.kernel_context + 0xC8u, thread.stack_bottom);
    memory.store32(thread.kernel_context + 0xF8u, 0xFFFFFFFFu);
    memory.store32(thread.kernel_context + 0xFCu, 0xFFFFFFFFu);
}

void threads::forget_thread(s32 uid) {
    const auto mine = [uid](const auto &waiter) { return waiter.uid == uid; };
    for (auto &[number, semaphore] : semaphore_table.semaphores) std::erase_if(semaphore.waiters, mine);
    for (auto &[number, flag] : event_flag_table.flags) std::erase_if(flag.waiters, mine);
    for (auto &[number, waiters] : thread_table.thread_end_waiters) std::erase_if(waiters, mine);
    std::erase_if(thread_table.thread_end_waiters, [](const auto &entry) { return entry.second.empty(); });
    std::erase_if(callback_table.callbacks, [uid](const auto &entry) { return entry.second.owner_uid == uid; });
    give_stack_back(thread_table.threads.at(uid));
    // Nobody comes back to its fibers. Not in a case of the harness, which puts the threads back afterwards.
    if (!kernel_isolated()) fiber::thread_ended(uid);
    thread_table.threads.erase(uid);
}

void threads::disc_ready() {
    disc_asked_for = true;
    tell_about_the_disc();
}

// ---- Threads

s32 host::create_thread(u32 name, u32 entry, u32 priority, s32 stack_bytes, u32 attributes, u32) {
    if (stack_bytes >= 0 && stack_bytes < 0x200) return kSmallStack;
    ThreadRecord thread{.name = name_or(name, "unnamed"), .entry = entry, .priority = priority, .stack_size = (static_cast<u32>(stack_bytes) + 0xFFu) & ~0xFFu, .attributes = attributes};
    if (stack_bytes < 0 || !take_stack(thread)) {
        std::cerr << "[thread] create \"" << thread.name << "\" failed: no stack space for " << stack_bytes << " bytes (threads=" << thread_table.threads.size()
                  << " free_blocks=" << thread_table.free_stacks.size() << ")\n";
        return kNoRoom;
    }
    thread.kernel_context = thread.stack_top - 0x100u;
    const s32 number = thread_table.next_uid++;
    lay_stack(thread, number);
    thread_table.threads.emplace(number, std::move(thread));
    return number;
}

s32 host::delete_thread(s32 thread) {
    if (thread == 0 || thread == thread_table.current_uid) return kNotStopped;
    const auto found = thread_table.threads.find(thread);
    if (found == thread_table.threads.end()) return kNoThread;
    if (found->second.state != ThreadState::Created && found->second.state != ThreadState::Completed) return kNotStopped;
    forget_thread(thread);
    return 0;
}

s32 host::get_thread_id() { return thread_table.current_uid; }
s32 host::get_thread_current_priority() { return static_cast<s32>(thread_priority(thread_table.current_uid)); }

s32 host::get_thread_stack_free_size(s32 thread) {
    const auto found = thread_or_caller(thread);
    return found != thread_table.threads.end() ? static_cast<s32>(untouched_stack(memory(), found->second.stack_bottom, found->second.stack_top)) : kNoThread;
}

s32 host::change_current_thread_attr(u32 clear, u32 set) {
    if (clear != 0u) return kWrongSize;
    if (const auto found = thread_table.threads.find(thread_table.current_uid); found != thread_table.threads.end()) found->second.attributes |= set;
    return 0;
}

// SceKernelThreadInfo of pspsdk: the first word says how many bytes the game has room for.
s32 host::refer_thread_status(u32 thread, u32 status) {
    struct Info {
        u32 bytes;
        char name[32];
        u32 attributes, state, entry, stack, stack_bytes, global_pointer, first_priority, priority, waits_as, waits_for, wake_ups, exit_status, times[5];
    };
    static_assert(sizeof(Info) == 0x68u);
    const auto found = thread_or_caller(static_cast<s32>(thread));
    if (found == thread_table.threads.end()) return kNoThread;
    if (status == 0u || !memory().contains(status, sizeof(Info))) return kWrongAddress;
    const u32 room = memory().load32(status);
    if (room < offsetof(Info, times)) return kWrongSize;
    const ThreadRecord &from = found->second;
    const auto state = [&]() -> u32 {
        switch (from.state) {
        case ThreadState::Running: return 1u;
        case ThreadState::Ready: return 2u;
        case ThreadState::Sleeping:
        case ThreadState::Delayed:
        case ThreadState::IoDeferred: return 4u;
        case ThreadState::Created:
        case ThreadState::Completed: break;
        }
        return 16u;  // not started, or ended
    };
    Info info{.bytes = room, .name = {}, .attributes = from.attributes, .state = state(), .entry = from.entry, .stack = from.stack_bottom, .stack_bytes = from.stack_size,
              .global_pointer = console().cpu().gpr[28],  // of the program: all its threads have the same
              .first_priority = from.priority, .priority = from.priority, .waits_as = 0u, .waits_for = 0u, .wake_ups = from.wakeup_count, .exit_status = from.exit_status, .times = {}};
    from.name.copy(info.name, sizeof info.name - 1u);
    memory().copy_in(status, {reinterpret_cast<const std::uint8_t *>(&info), std::min<std::size_t>(room, sizeof info)});
    return 0;
}

// ---- What they wait for

s32 host::create_callback(u32 name, u32 function, u32 argument) {
    const s32 number = callback_table.next_uid++;
    callback_table.callbacks.emplace(number, CallbackRecord{.name = name_or(name, "callback"), .function = function, .common = argument, .owner_uid = thread_table.current_uid});
    tell_about_the_disc();
    return number;
}

s32 host::delete_callback(s32 callback) { return callback_table.callbacks.erase(callback) == 1u ? 0 : kNoCallback; }

// A semaphore can have a maximum of 0: "sgx-psp-freq-free-sema" of the sound library does, and without it no sound starts (docs/FINDINGS.md).
s32 host::create_semaphore(u32 name, u32, s32 count, s32 max_count, u32) {
    if (count < 0 || max_count < 0 || count > max_count) return kWrongCount;
    const s32 number = semaphore_table.next_uid++;
    semaphore_table.semaphores.emplace(number, SemaphoreRecord{.name = name_or(name, "semaphore"), .count = count, .maximum = max_count, .waiters = {}});
    return number;
}

s32 host::create_event_flag(u32 name, u32 attributes, u32 bits, u32) {
    const s32 number = event_flag_table.next_uid++;
    EventFlagRecord flag{.name = name_or(name, "event_flag"), .attributes = attributes, .initial_pattern = bits, .current_pattern = bits, .waiters = {}};
    if (flag.name == "UmdStreamEventFlag") flag.current_pattern |= 1u;  // the thread that reads the disc starts awake (gt_kernel.cpp wakes it now and then)
    event_flag_table.flags.emplace(number, std::move(flag));
    return number;
}

s32 host::create_mutex(u32 name, u32 attributes, s32 count, u32) {
    const s32 number = next_mutex++;
    mutexes.emplace(number, MutexRecord{.name = name_or(name, "mutex"), .attributes = attributes, .owner = count > 0 ? thread_table.current_uid : -1, .count = count, .waiters = {}});
    return number;
}

s32 host::delete_mutex(s32 mutex) { return mutexes.erase(mutex) == 1u ? 0 : kNoMutex; }

s32 host::create_lw_mutex(u32 mutex, u32, u32 attributes, s32 count, u32) {
    if (!memory().contains(mutex, kLightMutexBytes)) return kWrongAddress;
    memory().zero(mutex, kLightMutexBytes);
    memory().store32(mutex, static_cast<u32>(count));
    memory().store32(mutex + 4u, count > 0 ? static_cast<u32>(thread_table.current_uid) : 0u);
    memory().store32(mutex + 8u, attributes);
    memory().store32(mutex + 16u, static_cast<u32>(next_light_mutex++));
    return 0;
}

s32 host::delete_lw_mutex(u32 mutex) {
    if (const auto waiting = light_mutex_waiters.find(mutex); kernel_isolated() && waiting != light_mutex_waiters.end() && !waiting->second.empty()) {
        break_kernel_isolation();  // it would forget who waits
        return 0;
    }
    if (memory().contains(mutex, kLightMutexBytes)) memory().store32(mutex + 16u, 0u);
    light_mutex_waiters.erase(mutex);
    return 0;
}

s32 host::try_lock_lw_mutex(u32 mutex, s32 count) {
    const u32 taken = memory().load32(mutex), owner = memory().load32(mutex + 4u), caller = static_cast<u32>(thread_table.current_uid);
    if (taken == 0u) memory().store32(mutex + 4u, caller);
    else if (owner != caller || (memory().load32(mutex + 8u) & kMutexRecursive) == 0u) return kMutexTaken;
    memory().store32(mutex, taken + static_cast<u32>(count));
    return 0;
}

// ---- Interrupts: the only ones are those of the host, between two waits of the game

s32 host::register_sub_intr_handler(u32 interrupt, u32 slot, u32 handler, u32 argument) {
    if (interrupt >= kInterrupts || handler == 0u) return kWrongInterrupt;
    return sub_interrupts.try_emplace(sub_interrupt_key(interrupt, slot), SubInterruptRecord{.handler = handler, .argument = argument}).second ? 0 : kInterruptTaken;
}

s32 host::release_sub_intr_handler(u32 interrupt, u32 slot) { return sub_interrupts.erase(sub_interrupt_key(interrupt, slot)) == 1u ? 0 : kNoInterrupt; }

s32 host::enable_sub_intr(u32 interrupt, u32 slot) {
    const auto found = sub_interrupts.find(sub_interrupt_key(interrupt, slot));
    if (found == sub_interrupts.end()) return kNoInterrupt;
    found->second.enabled = true;
    return 0;
}

s32 host::cpu_suspend_intr() { return 1; }
void host::cpu_resume_intr(u32) {}

}  // namespace gt
