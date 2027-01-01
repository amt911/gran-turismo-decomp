// What the answers of the host know about the console: its memory, its time and the numbers that it hands out.
#pragma once

#include "gt/memory_access.hpp"
#include "gt/memory.hpp"
#include "psprecomp/runtime.hpp"

#include <cstdint>
#include <string>

namespace gt::host {

// Before anything else of this folder, and again for a new start.
void start_console(psprecomp::Runtime &runtime);

psprecomp::Runtime &console();
gt::Memory &memory();
std::string text_at(u32 address);

// Of the console since its start: it only moves when the game waits or works (gt_kernel.cpp).
std::uint64_t microseconds();

// For what the console names with a number and nobody asks about again: modules, alarms.
s32 new_number();

template <class Record>
void store(u32 address, const Record &record) {
    memory().copy_in(address, {reinterpret_cast<const std::uint8_t *>(&record), sizeof record});
}

template <class Record>
Record load(u32 address) {
    Record record;
    memory().copy_out(address, {reinterpret_cast<std::uint8_t *>(&record), sizeof record});
    return record;
}

inline void store64(u32 address, std::uint64_t value) { store(address, value); }
inline std::uint64_t load64(u32 address) { return memory().load32(address) | static_cast<std::uint64_t>(memory().load32(address + 4u)) << 32; }

}  // namespace gt::host
