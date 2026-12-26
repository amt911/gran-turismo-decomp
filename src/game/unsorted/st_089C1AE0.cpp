// Structured rewrites of functions from 089C1AE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C1AE0 {

using namespace gt::game::structured;

namespace {

// Float arguments for a tail call (f12, f13) of a function of this batch.
static void set_float_argument_12(AllegrexContext &ctx, float value) { ctx.fpr[12] = value; }
static void set_float_argument_13(AllegrexContext &ctx, float value) { ctx.fpr[13] = value; }

} // namespace

} // namespace st_089C1AE0
} // namespace gt::game

