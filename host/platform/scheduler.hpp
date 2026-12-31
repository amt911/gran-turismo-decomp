// Who runs. The threads of the game take turns: the ready one with the lowest priority number runs until it waits, or until one that goes before it is ready.
// A thread that waits is a C++ function that has not returned (turns.hpp): `wait` comes back with the answer that whoever woke it left.
#pragma once

#include "gt/memory.hpp"
#include "platform/threads.hpp"

#include <cstdint>
#include <initializer_list>
#include <string>

namespace psprecomp {
class Runtime;
}

namespace gt::threads {

extern std::uint64_t virtual_time_us;  // the console's clock: it goes on with the calls that the game makes, and jumps when all wait
constexpr std::uint64_t kVblankPeriodUs = 16683u;

// Runs the game from `entry` until it stops. The first thread, number 0, begins with the registers of the runtime.
void run_threads(psprecomp::Runtime &runtime, u32 entry);
// How many calls make the clock go on, and stops the program when it has run for so many seconds of real time (0: never).
void set_tick(std::uint64_t calls);
void stop_after(double seconds);
void check_time_limit(std::uint64_t one_in);  // looks at the time once in so many calls, a power of two

// A thread can run. The first form leaves the answer that it had.
void ready(s32 thread);
void ready(s32 thread, u32 answer);
bool outranked();  // one that is ready goes before the one that runs

// These give the turn, and come back when it is again of the thread that called them. In a case of the harness nobody can have it: they break the case.
u32 wait(ThreadState as, const std::string &reason);
u32 pause(u32 microseconds, u32 answer = 0u);
void give_turn_if_outranked(const char *reason);
void give_turn_while_reading();                  // the drive works meanwhile: this thread goes on when the next one has had its turn
void pause_and_hear(u32 microseconds);           // and what the console has for the game is heard: a list that is drawn, the vblank
[[noreturn]] void end_thread(bool forget_it);    // the one that runs
s32 start_thread(s32 thread, u32 argument_bytes, u32 argument);

// The console calls the game: on the thread that runs, with registers of its own.
u32 call_game(Handler as, u32 function, std::initializer_list<u32> arguments);
bool in_vblank_handler();
bool in_handler();

void call_after_drawing(u32 function, u32 number, u32 argument);  // the thread that runs hears it the next time that it pauses

void promote_expired_delays();

}  // namespace gt::threads
