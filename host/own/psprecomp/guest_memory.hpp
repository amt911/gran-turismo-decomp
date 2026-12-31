// In place of the recompiler's header, for the program that is played (GT_OWN_RUNTIME): its files that take the game's memory by this name
// (the reader of the program, the drawing) get the one that is at the PSP's addresses. No emulated memory is behind it.
#pragma once

#include "gt/memory_access.hpp"

namespace psprecomp {
using GuestMemory = gt::PlacedMemory;
}
