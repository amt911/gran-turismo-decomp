// The threads of the game take turns: one runs, and the others are C++ functions that have not returned yet. Each one has a C++ stack of its own from
// its start to its end. Who goes next is decided in threads.cpp; here the turn is given, and nothing is known of the console.
#pragma once

#include "gt/memory.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>

namespace gt::turns {

// A thread with its stack. `body` begins the first time that the turn is given to it, and it must not return without having given the turn to another one
// for good (`give`, after `forget`) or having ended everything (`leave`). A thread that was there with that number is forgotten first.
void start(s32 thread, std::function<void()> body);

// Gives the turn to a thread. It comes back when somebody gives it to the one that called: never, when that one is forgotten.
void give(s32 thread);

// The thread will not run again: its stack is free, now or, when it is the one that runs, as soon as it gives the turn. What its functions hold is not destroyed.
void forget(s32 thread);

// From outside of every thread: gives the turn to one, and comes back when a thread leaves. An exception that leaves the body of a thread comes out here.
void run(s32 thread);
[[noreturn]] void leave();

s32 current() noexcept;  // -1 outside of every thread
bool has(s32 thread) noexcept;

// Takes the stacks from this memory from now on, 1 MB for each, instead of asking the system. The plain form of the game's memory needs it: a local variable of a
// decompiled function has an address that the game can hold (host/game_window.hpp). Without room the program stops.
void stacks_from(std::span<std::uint8_t> area) noexcept;

std::size_t stacks() noexcept;          // made so far
std::size_t deepest_stack() noexcept;   // bytes, the most that any of them used (in steps of 64)
std::uint64_t turns_given() noexcept;

}  // namespace gt::turns
