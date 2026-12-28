// The memory that the program leaves free. The game takes pieces from both ends while it runs, and the stacks of its threads come from the high one.
#pragma once

#include "gt/memory.hpp"

#include <map>
#include <optional>
#include <vector>

namespace gt::host {

struct Piece {
    u32 address{};
    u32 bytes{};
    bool operator==(const Piece &) const = default;
};

struct UserMemory {
    u32 low{};   // from here to `high` nothing was given
    u32 high{};
    std::vector<Piece> holes;       // given back, outside that; in order and never two together
    std::map<s32, Piece> blocks;    // sceKernelAllocMemoryBlock
    std::map<s32, Piece> partitions;  // sceKernelAllocPartitionMemory: they are never used again
    s32 next_number{};
    bool operator==(const UserMemory &) const = default;
};

UserMemory &user_memory();
void start_user_memory(u32 low, u32 high);

// A piece from the low end, full of zeros, for something that stays. Nothing when there is no room.
std::optional<u32> take_from_the_low_end(u32 bytes);

}  // namespace gt::host
