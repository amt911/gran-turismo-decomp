// Big function 0x08AB8C44 (a0 = the running levels, one float per column; a1 = the columns, an array of a2 pointers to
// float tracks; a2 = the column count; a3 = the samples per column; t0 = the stride between a track's samples in floats;
// t1 = out: the largest absolute sample; t2 = out: the root of the mean level). Per column the mean square of its samples
// is taken (a quarter weight) and blended into the column's running level (three quarters of the old one); the levels
// sum up, the track's extremes are kept, and the result is the largest absolute extreme (written to *t1) and the square
// root (0x08B49D7C, 0 for negatives) of the summed levels per sample (written to *t2).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AB8C44 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kSquareRoot = 0x08B49D7Cu;  // float sqrt(float), 0 for a negative argument

} // namespace
} // namespace big_08AB8C44
} // namespace gt::game

