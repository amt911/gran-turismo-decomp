// Structured rewrites of functions from 08B7CABC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7CABC {

using namespace gt::game::structured;

namespace {

struct DoubleWords_zr923 {
    u32 low;
    u32 high;
};
// A software double operation: both operands and the result as (low, high) word pairs.
static DoubleWords_zr923 double_call_zr923(Runtime &rt, AllegrexContext &ctx, u32 function, u32 left_low, u32 left_high,
                                           u32 right_low, u32 right_high) {
    const auto result = call_full(rt, ctx, function, {left_low, left_high, right_low, right_high});
    return {result.v0, result.v1};
}

} // namespace

} // namespace st_08B7CABC
} // namespace gt::game

