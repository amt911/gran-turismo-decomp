// The answers of the console that can give the turn to another thread. Each one is a function that returns when its caller has the turn again (scheduler.hpp).
// The time that a wait can last at most is not kept: the game gives none.
#include "kernel_isolation.hpp"
#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "platform/scheduler.hpp"
#include "platform/thread_errors.hpp"
#include "platform/threads.hpp"

#include <algorithm>
#include <utility>

namespace gt {
namespace {

using namespace threads;

bool matches(const EventFlagRecord &flag, u32 bits, u32 mode) { return (mode & 1u) != 0u ? (flag.current_pattern & bits) != 0u : (flag.current_pattern & bits) == bits; }
void take(EventFlagRecord &flag, u32 bits, u32 mode) {
    if ((mode & 0x20u) != 0u) flag.current_pattern &= ~bits;
    if ((mode & 0x10u) != 0u) flag.current_pattern = 0u;
}
void tell(u32 where, u32 bits) {
    if (where != 0u && host::memory().contains(where, 4u)) host::memory().store32(where, bits);
}

// A case of the harness may ask for this only when it wakes nobody and nobody else gets the turn: then its answer can be repeated.
bool refused(bool wakes_somebody, const char *what) {
    if (!kernel_isolated() || (!wakes_somebody && !outranked())) return false;
    break_kernel_isolation(what);
    return true;
}

auto other_thread(s32 thread) { return thread == 0 || thread == thread_table.current_uid ? thread_table.threads.end() : thread_table.threads.find(thread); }
s32 not_another(s32 thread) { return thread == 0 || thread == thread_table.current_uid ? kWrongThread : kNoThread; }
bool has_ended(const ThreadRecord &thread) { return thread.state == ThreadState::Created || thread.state == ThreadState::Completed; }

}  // namespace

void threads::wake_who_waits_for_the_end_of(s32 thread, u32 answer) {
    const auto found = thread_table.thread_end_waiters.find(thread);
    if (found == thread_table.thread_end_waiters.end()) return;
    for (const s32 waiter : found->second) ready(waiter, answer);
    thread_table.thread_end_waiters.erase(found);
}

void threads::set_event_flag_bits(EventFlagRecord &flag, u32 bits) {
    flag.current_pattern |= bits;
    std::erase_if(flag.waiters, [&flag](const EventFlagWaiter &waiter) {
        if (!matches(flag, waiter.requested, waiter.mode)) return false;
        tell(waiter.output_address, flag.current_pattern);
        take(flag, waiter.requested, waiter.mode);
        ready(waiter.uid, 0u);
        return true;
    });
}

// ---- Threads

s32 host::start_thread(s32 thread, s32 argument_bytes, u32 argument) {
    const auto found = thread_table.threads.find(thread);
    if (found == thread_table.threads.end()) return kNoThread;
    if (found->second.state != ThreadState::Created) return kNotStopped;
    const bool goes_before = found->second.priority < thread_priority(thread_table.current_uid);
    if (kernel_isolated() && goes_before) {
        break_kernel_isolation("start would preempt");
        return 0;
    }
    if (const s32 error = threads::start_thread(thread, static_cast<u32>(argument_bytes), argument); error != 0) return error;
    if (goes_before) give_turn_if_outranked("thread-control");
    return 0;
}

s32 host::exit_thread(s32 status) {
    thread_table.threads.at(thread_table.current_uid).exit_status = static_cast<u32>(status);
    end_thread(false);
}
s32 host::exit_delete_thread(s32) { end_thread(true); }

s32 host::terminate_delete_thread(s32 thread) {
    const auto found = other_thread(thread);
    if (found == thread_table.threads.end()) return not_another(thread);
    std::erase_if(thread_table.ready, [thread](const ReadyThread &one) { return one.uid == thread; });
    wake_who_waits_for_the_end_of(thread, has_ended(found->second) ? 0u : static_cast<u32>(kTerminated));
    forget_thread(thread);
    return 0;
}

s32 host::wait_thread_end(s32 thread, u32) {
    const auto found = thread_table.threads.find(thread);
    if (thread <= 0 || found == thread_table.threads.end()) return kNoThread;
    if (found->second.state == ThreadState::Completed) return 0;
    if (!kernel_isolated()) thread_table.thread_end_waiters[thread].push_back(thread_table.current_uid);
    return static_cast<s32>(wait(ThreadState::Sleeping, "kernel-wait"));
}

s32 host::suspend_thread(s32 thread) {
    const auto found = other_thread(thread);
    if (found == thread_table.threads.end()) return not_another(thread);
    if (has_ended(found->second)) return kStopped;
    if (std::exchange(found->second.externally_suspended, true)) return kAlreadySuspended;
    std::erase_if(thread_table.ready, [thread](const ReadyThread &one) { return one.uid == thread; });  // its state stays: when it is resumed it can run
    return 0;
}

s32 host::resume_thread(s32 thread) {
    const auto found = other_thread(thread);
    if (found == thread_table.threads.end()) return not_another(thread);
    if (!std::exchange(found->second.externally_suspended, false)) return kNotSuspended;
    if (found->second.state == ThreadState::Ready) ready(thread);
    give_turn_if_outranked("thread-resume");
    return 0;
}

s32 host::change_thread_priority(s32 thread, s32 priority) {
    const u32 wanted = priority != 0 ? static_cast<u32>(priority) : thread_priority(thread_table.current_uid);
    const auto found = thread_table.threads.find(thread != 0 ? thread : thread_table.current_uid);
    if (found == thread_table.threads.end()) return kNoThread;
    if (has_ended(found->second)) return kStopped;
    if (wanted < 0x08u || wanted > 0x77u) return kWrongPriority;
    const u32 before = std::exchange(found->second.priority, wanted);
    if (refused(false, "a change of priority would preempt")) {
        found->second.priority = before;
        return 0;
    }
    give_turn_if_outranked("thread-control");
    return 0;
}

s32 host::sleep_thread() {
    ThreadRecord &thread = thread_table.threads.at(thread_table.current_uid);
    if (thread.wakeup_count != 0u) {  // somebody woke it before
        --thread.wakeup_count;
        return 0;
    }
    if (kernel_isolated()) {
        break_kernel_isolation("sleep would block");
        return 0;
    }
    thread.asleep = true;
    return static_cast<s32>(wait(ThreadState::Sleeping, "sleep"));
}
s32 host::sleep_thread_cb() { return sleep_thread(); }

s32 host::wakeup_thread(s32 thread) {
    const auto found = thread_table.threads.find(thread);
    if (found == thread_table.threads.end()) return kNoThread;
    if (has_ended(found->second)) return kStopped;
    if (refused(found->second.asleep && found->second.priority < thread_priority(thread_table.current_uid), "wakeup would preempt")) return 0;
    if (found->second.asleep) ready(thread, 0u);
    else ++found->second.wakeup_count;
    if (!kernel_isolated()) give_turn_if_outranked("thread-wakeup");
    return 0;
}

s32 host::delay_thread(u32 microseconds) {
    pause_and_hear(microseconds);
    return 0;
}

// Whether there is news for the thread: a callback of its own that was told of something. The game's function runs here.
s32 host::check_callback() {
    if (kernel_isolated()) {
        break_kernel_isolation("news would run a function of the game");
        return 0;
    }
    constexpr u32 kTakes = 25u;
    virtual_time_us += kTakes;
    promote_expired_delays();
    for (auto &[number, callback] : callback_table.callbacks) {
        if (callback.owner_uid != thread_table.current_uid || callback.notify_count == 0u || callback.function == 0u || in_handler()) continue;
        const u32 times = std::exchange(callback.notify_count, 0u);
        call_game(Handler::News, callback.function, {times, callback.notify_argument, callback.common});
        return 1;
    }
    give_turn_if_outranked("check-callback");
    return 0;
}

// ---- Semaphores

s32 host::wait_semaphore(s32 semaphore, s32 count, u32) {
    const auto found = semaphore_table.semaphores.find(semaphore);
    if (found == semaphore_table.semaphores.end() || count <= 0 || count > found->second.maximum) return kNoSemaphore;
    if (found->second.count >= count) {
        found->second.count -= count;
        return 0;
    }
    if (kernel_isolated()) {
        break_kernel_isolation("semaphore wait would block");
        return 0;
    }
    found->second.waiters.push_back({.uid = thread_table.current_uid, .requested = count});
    return static_cast<s32>(wait(ThreadState::Sleeping, "semaphore " + std::to_string(semaphore)));
}

s32 host::signal_semaphore(s32 semaphore, s32 count) {
    const auto found = semaphore_table.semaphores.find(semaphore);
    if (found == semaphore_table.semaphores.end() || count <= 0 || static_cast<std::int64_t>(found->second.count) + count > found->second.maximum) return kNoSemaphore;
    SemaphoreRecord &one = found->second;
    if (refused(std::ranges::any_of(one.waiters, [&](const SemaphoreWaiter &waiter) { return static_cast<std::int64_t>(one.count) + count >= waiter.requested; }),
                "semaphore signal would wake or preempt"))
        return 0;
    one.count += count;
    std::erase_if(one.waiters, [&one](const SemaphoreWaiter &waiter) {
        if (one.count < waiter.requested) return false;
        one.count -= waiter.requested;
        ready(waiter.uid, 0u);
        return true;
    });
    give_turn_if_outranked("semaphore-signal");
    return 0;
}

s32 host::delete_semaphore(s32 semaphore) {
    const auto found = semaphore_table.semaphores.find(semaphore);
    if (found == semaphore_table.semaphores.end()) return kNoSemaphore;
    for (const SemaphoreWaiter &waiter : found->second.waiters) ready(waiter.uid, static_cast<u32>(kDeleted));
    semaphore_table.semaphores.erase(found);
    give_turn_if_outranked("semaphore-delete");
    return 0;
}

// ---- Event flags: bits that threads wait for

s32 host::wait_event_flag(s32 flag, u32 bits, u32 mode, u32 found_bits, u32) {
    const auto found = event_flag_table.flags.find(flag);
    if (found == event_flag_table.flags.end()) return kNoEventFlag;
    if (bits == 0u || (mode & ~0x31u) != 0u) return kWrongMode;
    if (matches(found->second, bits, mode)) {
        tell(found_bits, found->second.current_pattern);
        take(found->second, bits, mode);
        return 0;
    }
    if (kernel_isolated()) {
        break_kernel_isolation("event flag wait would block");
        return 0;
    }
    found->second.waiters.push_back({.uid = thread_table.current_uid, .requested = bits, .mode = mode, .output_address = found_bits});
    return static_cast<s32>(wait(ThreadState::Sleeping, "event flag " + std::to_string(flag)));
}

s32 host::set_event_flag(s32 flag, u32 bits) {
    const auto found = event_flag_table.flags.find(flag);
    if (found == event_flag_table.flags.end()) return kNoEventFlag;
    EventFlagRecord after{.name = {}, .attributes = 0u, .initial_pattern = 0u, .current_pattern = found->second.current_pattern | bits, .waiters = {}};
    if (refused(std::ranges::any_of(found->second.waiters, [&](const EventFlagWaiter &waiter) { return matches(after, waiter.requested, waiter.mode); }),
                "event flag set would wake or preempt"))
        return 0;
    set_event_flag_bits(found->second, bits);
    give_turn_if_outranked("event-flag-set");
    return 0;
}

s32 host::delete_event_flag(s32 flag) {
    const auto found = event_flag_table.flags.find(flag);
    if (found == event_flag_table.flags.end()) return kNoEventFlag;
    for (const EventFlagWaiter &waiter : found->second.waiters) ready(waiter.uid, static_cast<u32>(kDeleted));
    event_flag_table.flags.erase(found);
    give_turn_if_outranked("event-flag-delete");
    return 0;
}

// ---- Mutexes

s32 host::lock_mutex(s32 mutex, s32 count, u32) {
    const auto found = mutexes.find(mutex);
    if (found == mutexes.end() || count <= 0) return kNoMutex;
    MutexRecord &one = found->second;
    const s32 mine = thread_table.current_uid;
    if (one.count == 0 || (one.owner == mine && (one.attributes & kMutexRecursive) != 0u)) {
        one.owner = mine;
        one.count += count;
        return 0;
    }
    if (kernel_isolated()) {
        break_kernel_isolation();
        return 0;
    }
    one.waiters.push_back({.uid = mine, .count = count});
    return static_cast<s32>(wait(ThreadState::Sleeping, "mutex " + one.name));
}

s32 host::unlock_mutex(s32 mutex, s32 count) {
    const auto found = mutexes.find(mutex);
    if (found == mutexes.end() || count <= 0) return kNoMutex;
    MutexRecord &one = found->second;
    if (one.owner != thread_table.current_uid || one.count < count) return kNotTaken;
    if (kernel_isolated() && one.count == count && !one.waiters.empty()) {
        break_kernel_isolation();
        return 0;
    }
    one.count -= count;
    if (one.count == 0) {
        one.owner = -1;
        if (!one.waiters.empty()) {  // it is of the first one that waits
            const MutexWaiter next = one.waiters.front();
            one.waiters.pop_front();
            one.owner = next.uid;
            one.count = next.count;
            ready(next.uid, 0u);
        }
    }
    if (!kernel_isolated()) give_turn_if_outranked("mutex-unlock");
    return 0;
}

s32 host::lock_lw_mutex(u32 mutex, s32 count, u32) {
    if (try_lock_lw_mutex(mutex, count) == 0) return 0;
    if (kernel_isolated()) {
        break_kernel_isolation("LwMutex contention");
        return 0;
    }
    light_mutex_waiters[mutex].push_back({.uid = thread_table.current_uid, .count = count});
    memory().store32(mutex + 12u, memory().load32(mutex + 12u) + 1u);
    return static_cast<s32>(wait(ThreadState::Sleeping, "lwmutex"));
}
s32 host::lock_lw_mutex_cb(u32 mutex, s32 count, u32 timeout) { return lock_lw_mutex(mutex, count, timeout); }

s32 host::unlock_lw_mutex(u32 mutex, s32 count) {
    const s32 left = static_cast<s32>(memory().load32(mutex)) - count;
    if (left < 0) return kNotTaken;
    const auto waiting = light_mutex_waiters.find(mutex);
    const bool wakes = left == 0 && waiting != light_mutex_waiters.end() && !waiting->second.empty();
    if (kernel_isolated() && wakes) {
        break_kernel_isolation();
        return 0;
    }
    memory().store32(mutex, static_cast<u32>(left));
    if (left == 0) memory().store32(mutex + 4u, 0u);
    if (wakes) {
        const MutexWaiter next = waiting->second.front();
        waiting->second.pop_front();
        memory().store32(mutex, static_cast<u32>(next.count));
        memory().store32(mutex + 4u, static_cast<u32>(next.uid));
        memory().store32(mutex + 12u, memory().load32(mutex + 12u) - 1u);
        ready(next.uid, 0u);
    }
    if (!kernel_isolated()) give_turn_if_outranked("lwmutex-unlock");
    return 0;
}

}  // namespace gt
