#include "platform/scheduler.hpp"

#include "direct_call.hpp"
#include "guest_call.hpp"
#include "kernel_isolation.hpp"
#include "platform/console.hpp"
#include "platform/turns.hpp"
#include "psprecomp/common.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <limits>
#include <optional>
#include <tuple>
#include <utility>

namespace gt {

std::uint64_t threads::virtual_time_us = 0u;

namespace {

using namespace threads;

constexpr u32 kVblankInterrupt = 30u, kSubInterrupts = 32u;

// ---- The clock

std::uint64_t microseconds_per_tick = 1u;
double most_seconds = 0.0;
std::chrono::steady_clock::time_point began;

// The console counts two calls when the turn passes from one thread to another: the one that gave it, and the one that went on. Whoever has the turn counts
// those that the clock still lacks, so that a thread goes on at the time at which it went on when the threads were registers.
constexpr int kFromAnAnswer = 2, kFromTheLoop = 1, kFromACall = 1;
int calls_to_count = 0;
int left_if_a_tick_gives = kFromACall;
// The turn was lost (turn_lost_in_count) at the call that the console makes in the game or at its return: the turn that the thread gives
// next counts one call and not two, as the console did when it went on with the thread from outside of all its calls.
bool lost_around_a_call = false;
bool arriving = false;

// ---- A thread that reads the disc goes on when the one that got its turn has had it.

struct Reading {
    s32 reader{};
    s32 next{};
};
std::vector<Reading> reading;
std::vector<s32> have_read;

void turn_is_over(s32 thread) {
    for (const Reading &one : reading)
        if (one.next == thread) have_read.push_back(one.reader);
    std::erase_if(reading, [thread](const Reading &one) { return one.next == thread; });
}
void go_on_after_reading() {
    for (const s32 thread : std::exchange(have_read, {}))
        if (const auto found = thread_table.threads.find(thread); found != thread_table.threads.end() && found->second.state == ThreadState::IoDeferred) ready(thread);
}

// ---- Who goes next

auto first_ready() {
    return std::ranges::min_element(thread_table.ready, {}, [](const ReadyThread &one) { return std::pair{thread_priority(one.uid), one.sequence}; });
}

// "UmdStreamEventFlag" of the thread that reads the disc: the drive sets it now and then.
void disc_moves() {
    constexpr std::uint64_t kEach = 5000u;
    static std::uint64_t last = 0u;
    if (virtual_time_us < last) last = 0u;
    if (virtual_time_us - last < kEach) return;
    for (auto &[number, flag] : event_flag_table.flags) {
        if (flag.name != "UmdStreamEventFlag") continue;
        last = virtual_time_us;
        if ((flag.current_pattern & 1u) != 0u) return;
        set_event_flag_bits(flag, 1u);
        flag.current_pattern &= ~1u;
        return;
    }
}

std::string name_of(s32 thread) {
    const auto found = thread_table.threads.find(thread);
    return found != thread_table.threads.end() ? found->second.name : "?";
}

s32 choose(const std::string &reason) {  // -1: nobody can run, now or later
    disc_moves();
    promote_expired_delays();
    std::erase_if(thread_table.ready, [](const ReadyThread &one) {
        const auto thread = thread_table.threads.find(one.uid);
        return thread == thread_table.threads.end() || thread->second.externally_suspended;
    });
    while (thread_table.ready.empty()) {  // all wait: the clock jumps to the first one whose time is over, and on when that one is suspended
        std::uint64_t first = std::numeric_limits<std::uint64_t>::max();
        for (const auto &[number, thread] : thread_table.threads)
            if (thread.state == ThreadState::Delayed) first = std::min(first, thread.delay_until_us);
        if (first == std::numeric_limits<std::uint64_t>::max()) return -1;
        virtual_time_us = std::max(virtual_time_us, first);
        promote_expired_delays();
    }
    const auto chosen = first_ready();
    const s32 next = chosen->uid;
    thread_table.ready.erase(chosen);
    // GT_SCHED_LOG: a line for each turn, as PPSSPP's "Context switch: A -> B (... reason)"; tools/turns_compare.py compares two of them.
    static const bool log = std::getenv("GT_SCHED_LOG") != nullptr;
    if (log)  // in one piece: another thread of the program writes there too
        std::cerr << "[sched] " + name_of(thread_table.current_uid) + " -> " + name_of(next) + " (" + std::to_string(thread_table.current_uid) + "->" + std::to_string(next) + ", " + reason +
                         ") prio=" + std::to_string(thread_priority(next)) + " t=" + std::to_string(virtual_time_us) + "\n";
    ThreadRecord &thread = thread_table.threads.at(next);
    thread.state = ThreadState::Running;
    thread_table.current_uid = next;
    psprecomp::set_runtime_thread_identity(next, thread.name);
    return next;
}

// ---- The turn

// What a thread does as soon as it has the turn.
void arrive() {
    arriving = false;
    while (calls_to_count > 0) {
        if (calls_to_count == 1) go_on_after_reading();
        left_if_a_tick_gives = --calls_to_count;
        arriving = true;
        (void)host::console().dispatch_boundary(*call_place.registers);  // it may give the turn, and then another one has counted the rest
        arriving = false;
        left_if_a_tick_gives = kFromACall;
    }
    go_on_after_reading();
}

enum class Gave { ToNobody, ToItself, ToAnother };

Gave give_turn(const std::string &reason, int counted, bool reads = false) {
    const s32 mine = thread_table.current_uid;
    if (!reads && thread_table.ready.empty()) {  // the one that reads goes on now, before the clock jumps
        turn_is_over(mine);
        go_on_after_reading();
    }
    const s32 next = choose(reason);
    if (next < 0) return Gave::ToNobody;
    if (next == mine) return Gave::ToItself;
    auto &runtime = host::console();
    if (!arriving) turn_is_over(mine);
    if (reads) reading.push_back({mine, next});
    // Recompiled code that sees that the thread changed gives up its calls, and call_guest goes on with it where it was. It could stay, now that its calls are on this
    // stack, but that is one more call that the clock has always counted.
    const CallPlace place = call_place;
    const u32 chained = runtime.exchange_chain_depth(0u);
    calls_to_count = counted;
    turns::give(next);
    call_place = place;
    (void)runtime.exchange_chain_depth(chained);
    arrive();
    return Gave::ToAnother;
}

// For an answer of the console: who called it does not count the call again.
Gave give_turn_from_answer(const std::string &reason, bool reads = false, int counted = kFromAnAnswer) {
    const Gave gave = give_turn(reason, counted, reads);
    if (gave == Gave::ToAnother) call_counted = true;
    return gave;
}

ThreadRecord &running() { return thread_table.threads.at(thread_table.current_uid); }

bool in_a_case() {
    if (!kernel_isolated()) return false;
    break_kernel_isolation("it would give the turn to another thread");
    return true;
}

Gave wait_for(ThreadState as, const std::string &reason, int counted = kFromAnAnswer) {
    auto &runtime = host::console();
    if (runtime.stopped()) throw GuestStopped{};
    ThreadRecord &thread = running();
    thread.state = as;
    thread.waits_for = reason;
    const Gave gave = give_turn_from_answer(reason, false, counted);
    if (gave == Gave::ToNobody) runtime.stop("PSP scheduler deadlock while waiting for " + reason);
    return gave;
}

Gave pause_for(u32 microseconds, u32 answer, const std::string &reason, int counted = kFromAnAnswer) {
    check_time_limit(0x100u);
    ThreadRecord &thread = running();
    thread.answer = answer;
    thread.delay_until_us = virtual_time_us + microseconds;
    thread.delay_sequence = thread_table.next_delay_sequence++;
    return wait_for(ThreadState::Delayed, reason, counted);
}

// The end of so many calls: the clock goes on, who has waited enough is ready, and who goes before the one that runs has the turn.
void tick(psprecomp::Runtime &runtime, psprecomp::AllegrexContext &) {
    if (kernel_isolated()) return;  // in a case of the harness time stands still (docs/FINDINGS.md)
    virtual_time_us += microseconds_per_tick;
    promote_expired_delays();
    check_time_limit(0x1000u);
    if (runtime.stopped() || !outranked()) return;
    ready(thread_table.current_uid);
    if (give_turn("timer-preempt", std::exchange(counted_from_outside, false) ? 0 : left_if_a_tick_gives) == Gave::ToAnother) turn_lost_in_count = true;
}

// ---- What the console calls in the game

struct AfterDrawing {
    u32 function{}, number{}, argument{};
};
std::unordered_map<s32, std::deque<AfterDrawing>> after_drawing;
std::optional<std::uint64_t> last_vblank_heard;

// The enabled function of the vblank with the lowest number from `first`: the console calls all of them, in order. The one of the graphics library is number 0
// (0x08B5A330): it counts the pictures that the drawing thread waits for.
std::pair<u32, const SubInterruptRecord *> vblank_function(u32 first) {
    for (u32 slot = first; slot < kSubInterrupts; ++slot)
        if (const auto found = sub_interrupts.find(sub_interrupt_key(kVblankInterrupt, slot)); found != sub_interrupts.end() && found->second.enabled && found->second.handler != 0u)
            return {slot, &found->second};
    return {kSubInterrupts, nullptr};
}

// ---- A thread, from its start to its end

[[noreturn]] void finish(bool forget_it, int counted) {
    const s32 mine = thread_table.current_uid;
    ThreadRecord &thread = running();
    thread.state = ThreadState::Completed;
    thread.handler = Handler::None;
    std::erase_if(thread_table.ready, [mine](const ReadyThread &one) { return one.uid == mine; });
    after_drawing.erase(mine);
    wake_who_waits_for_the_end_of(mine, 0u);
    const s32 next = choose("thread-complete");
    if (next < 0) {
        host::console().stop("All PSP threads completed");
        turns::leave();
    }
    turn_is_over(mine);
    if (forget_it) forget_thread(mine);
    turns::forget(mine);
    (void)host::console().exchange_chain_depth(0u);
    calls_to_count = counted;
    turns::give(next);
    std::abort();  // nobody gives the turn to a thread that ended
}

[[noreturn]] void run_thread(psprecomp::AllegrexContext registers) {
    auto &runtime = host::console();
    registers.vfpu_ctrl[0] = registers.vfpu_ctrl[1] = 0xE4u;  // the vector unit as the console gives it: each number in its place
    call_place = {&registers, 0u};
    call_counted = false;
    try {
        arrive();
        while (registers.pc != 0u && !runtime.stopped()) {  // its function returns to 0
            const u32 at = registers.pc;
            const auto function = runtime.dispatch_function_at(at);
            if (function == nullptr) {
                runtime.stop("No recompiled function registered at " + psprecomp::hex32(at));
                break;
            }
            try {
                function(runtime, registers);
            } catch (const JumpedOut &jump) {
                registers = jump.registers;  // counted already
                continue;
            } catch (const psprecomp::Error &error) {
                throw psprecomp::Error(std::string(error.what()) + " in the thread " + running().name + ", in what it called at " + psprecomp::hex32(at) + " (pc=" +
                                       psprecomp::hex32(registers.pc) + ", sp=" + psprecomp::hex32(registers.gpr[29]) + ", ra=" + psprecomp::hex32(registers.gpr[31]) + ")");
            }
            registers.gpr[0] = 0u;
            if (runtime.stopped()) break;
            call_counted = false;
            turn_is_over(thread_table.current_uid);
            go_on_after_reading();
            left_if_a_tick_gives = 0;
            (void)runtime.dispatch_boundary(registers);
            left_if_a_tick_gives = kFromACall;
        }
    } catch (const GuestStopped &) {
    }
    if (runtime.stopped()) turns::leave();
    call_counted = false;
    finish(false, kFromTheLoop);
}

}  // namespace

void threads::set_tick(std::uint64_t calls) {
    microseconds_per_tick = std::max<std::uint64_t>(1u, calls / 4u);
    psprecomp::set_runtime_starvation_hook(calls == 0u ? nullptr : &tick, calls);
}

void threads::check_time_limit(std::uint64_t one_in) {
    auto &runtime = host::console();
    if (most_seconds <= 0.0 || runtime.stopped()) return;
    static std::uint64_t times = 0u;
    if ((++times & (one_in - 1u)) != 0u) return;
    if (std::chrono::duration<double>(std::chrono::steady_clock::now() - began).count() < most_seconds) return;
    runtime.stop("Wall-clock limit reached at " + psprecomp::hex32(call_place.registers != nullptr ? call_place.registers->pc : 0u));
}

void threads::stop_after(double seconds) {
    most_seconds = seconds;
    began = std::chrono::steady_clock::now();
}

void threads::run_threads(psprecomp::Runtime &runtime, u32 entry) {
    after_drawing.clear(), reading.clear(), have_read.clear();
    last_vblank_heard.reset();
    calls_to_count = 0;
    psprecomp::AllegrexContext registers = runtime.cpu();
    registers.pc = entry;
    turns::start(thread_table.current_uid, [registers] { run_thread(registers); });
    turns::run(thread_table.current_uid);
    call_place = {};
}

void threads::ready(s32 number) {
    const auto found = thread_table.threads.find(number);
    if (found == thread_table.threads.end()) return;
    ThreadRecord &thread = found->second;
    thread.state = ThreadState::Ready;
    thread.asleep = false;
    if (thread.externally_suspended) std::erase_if(thread_table.ready, [number](const ReadyThread &one) { return one.uid == number; });
    else if (std::ranges::find(thread_table.ready, number, &ReadyThread::uid) == thread_table.ready.end()) thread_table.ready.push_back({number, thread_table.next_ready_sequence++});
}

void threads::ready(s32 number, u32 answer) {
    if (const auto found = thread_table.threads.find(number); found != thread_table.threads.end()) found->second.answer = answer;
    ready(number);
}

bool threads::outranked() {
    const auto thread = thread_table.threads.find(thread_table.current_uid);
    if (thread == thread_table.threads.end() || thread->second.state != ThreadState::Running) return false;
    const auto first = first_ready();
    return first != thread_table.ready.end() && thread_priority(first->uid) < thread->second.priority;
}

void threads::promote_expired_delays() {
    std::vector<std::tuple<std::uint64_t, std::uint64_t, s32>> over;
    for (const auto &[number, thread] : thread_table.threads)
        if (thread.state == ThreadState::Delayed && thread.delay_until_us <= virtual_time_us) over.emplace_back(thread.delay_until_us, thread.delay_sequence, number);
    std::ranges::sort(over);
    for (const auto &[until, sequence, number] : over) ready(number);
}

u32 threads::wait(ThreadState as, const std::string &reason) {
    if (in_a_case()) return 0u;
    running().answer = 0u;
    (void)wait_for(as, reason);
    return running().answer;
}

u32 threads::pause(u32 microseconds, u32 answer) {
    if (in_a_case()) return answer;
    (void)pause_for(microseconds, answer, "delay");
    return answer;
}

void threads::give_turn_if_outranked(const char *reason) {
    if (!outranked() || in_a_case()) return;
    ready(thread_table.current_uid);
    (void)give_turn_from_answer(reason);
}

void threads::give_turn_while_reading() {
    if (kernel_isolated() || thread_table.ready.empty()) return;
    ThreadRecord &thread = running();
    thread.state = ThreadState::IoDeferred;
    thread.waits_for = "the disc";
    if (give_turn_from_answer("io-handoff", true) == Gave::ToNobody) thread.state = ThreadState::Running;
}

void threads::pause_and_hear(u32 microseconds) {
    if (in_a_case()) return;
    auto &runtime = host::console();
    const s32 mine = thread_table.current_uid;
    int counted = kFromAnAnswer;
    if (const auto heard = after_drawing.find(mine); heard != after_drawing.end() && !heard->second.empty() && !in_handler()) {
        const AfterDrawing call = heard->second.front();
        heard->second.pop_front();
        if (call_game(Handler::Drawing, call.function, {call.number, call.argument}); lost_around_a_call) counted = kFromTheLoop;
    }
    // The functions of the vblank run once in each one, on the first wait that ends at it. A longer pause does not take them with it, or every vblank before its
    // end would go without them and the counter of pictures would stop (docs/FINDINGS.md, 2026-10-22).
    const std::uint64_t ends_at = (virtual_time_us + microseconds) / kVblankPeriodUs;
    auto [slot, function] = vblank_function(0u);
    if (ends_at != virtual_time_us / kVblankPeriodUs + 1u || (last_vblank_heard && ends_at <= *last_vblank_heard) || function == nullptr || in_handler()) {
        (void)pause_for(microseconds, 0u, "delay", counted);
        return;
    }
    last_vblank_heard = ends_at;
    if (pause_for(microseconds, 0u, "vblank-interrupt", counted) != Gave::ToAnother) count_call(runtime, *call_place.registers);
    call_counted = false;
    while (function != nullptr && !runtime.stopped()) {
        call_game(Handler::Vblank, function->handler, {slot, function->argument});
        std::tie(slot, function) = vblank_function(slot + 1u);
        if (function != nullptr) count_call(runtime, *call_place.registers);
    }
}

u32 threads::call_game(Handler as, u32 function, std::initializer_list<u32> arguments) {
    if (in_a_case()) return 0u;
    const s32 mine = thread_table.current_uid;
    turn_lost_in_count = false;
    if (as != Handler::Vblank) count_call(host::console(), *call_place.registers);  // the call of the console; the vblank comes after a wait, which counts it
    const bool lost_before = std::exchange(turn_lost_in_count, false);
    const std::uint64_t changes = psprecomp::runtime_thread_switch_generation();
    psprecomp::AllegrexContext registers = *call_place.registers;
    running().handler = as;
    called_from_outside = as == Handler::Vblank;
    const u32 result = call_guest_with(host::console(), registers, function, {arguments.begin(), arguments.size()}, {}).v0;
    lost_around_a_call = lost_before || turn_lost_in_count;
    if (as != Handler::Vblank && !lost_around_a_call && !psprecomp::runtime_thread_switch_generation_matches(changes)) {  // as call_guest
        lost_around_a_call = counted_from_outside = true;
        count_call(host::console(), *call_place.registers);
        counted_from_outside = false;
    }
    running().handler = Handler::None;
    turn_is_over(mine);
    go_on_after_reading();
    return result;
}

bool threads::in_handler() { return running().handler != Handler::None; }
bool threads::in_vblank_handler() {
    const auto thread = thread_table.threads.find(thread_table.current_uid);
    return thread != thread_table.threads.end() && thread->second.handler == Handler::Vblank;
}

void threads::call_after_drawing(u32 function, u32 number, u32 argument) { after_drawing[thread_table.current_uid].push_back({function, number, argument}); }

s32 threads::start_thread(s32 number, u32 argument_bytes, u32 argument) {
    auto &memory = host::memory();
    ThreadRecord &thread = thread_table.threads.at(number);
    u32 stack = thread.kernel_context, copy = 0u;
    if (argument != 0u && argument_bytes != 0u) {  // on its stack it has a copy of what it is given
        const u32 room = (argument_bytes + 15u) & ~15u;
        if (stack < thread.stack_bottom + room + 64u || !memory.contains(argument, argument_bytes)) return static_cast<s32>(0x800200D3u);  // a wrong address
        copy = stack -= room;
        std::vector<std::uint8_t> bytes(argument_bytes);
        memory.copy_out(argument, bytes);
        memory.copy_in(copy, bytes);
    }
    stack -= 64u;
    psprecomp::AllegrexContext registers{};
    registers.set_gpr(4, copy != 0u ? argument_bytes : 0u);
    registers.set_gpr(5, copy);
    registers.set_gpr(26, thread.kernel_context);
    registers.set_gpr(28, host::console().cpu().gpr[28]);  // of the program
    registers.set_gpr(29, stack);
    registers.set_gpr(30, stack);
    registers.pc = thread.entry;
    turns::start(number, [registers] { run_thread(registers); });
    ready(number, 0u);
    return 0;
}

void threads::end_thread(bool forget_it) { finish(forget_it, kFromAnAnswer); }

}  // namespace gt
