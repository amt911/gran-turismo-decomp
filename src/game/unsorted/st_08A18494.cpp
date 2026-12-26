// Structured rewrites of functions from 08A18494 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A18494 {

using namespace gt::game::structured;

namespace {

// a + b where the NaN of `a` wins over the NaN of `b`, whatever order the host compiler adds them in.
static float add_in_order_r3076(float a, float b) { return std::isnan(a) ? a : a + b; }

} // namespace

} // namespace st_08A18494
} // namespace gt::game

