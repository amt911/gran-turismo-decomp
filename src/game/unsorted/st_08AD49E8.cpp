// Structured rewrites of functions from 08AD49E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"
#include "gt/vfpu.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD49E8 {

using namespace gt::game::structured;

namespace {

namespace v = gt::vfpu;

// Lanes of a vector register's column: S<m><c><r> is its column plus r * 0x20.
constexpr u32 lane_h01(u32 column, u32 index) { return column + index * 0x20u; }

} // namespace

} // namespace st_08AD49E8
} // namespace gt::game

