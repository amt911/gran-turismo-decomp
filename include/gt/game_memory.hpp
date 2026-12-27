// Where the game's memory is. One game runs per process; the host says where at start, with gt::use_memory (gt/memory.hpp).
#pragma once

#include "psprecomp/guest_memory.hpp"

namespace gt::detail {

inline psprecomp::GuestMemory *memory = nullptr;

}  // namespace gt::detail
