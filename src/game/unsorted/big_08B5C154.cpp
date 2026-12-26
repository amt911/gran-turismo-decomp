// Big function 0x08B5C154 (a0 = a locale category mask): the libstdc++ category check. 0 stays 0, and any mask that only has
// bits inside 0x3F is kept as it is. A mask with a bit outside 0x3F goes on in 0x08B5AFDC (the __throw-style helper that builds
// the exception from the message 0x08CB5778 and never returns). The original then falls through into a jump table at 0x08C95D74
// indexed with a0 (by then the message address); that table is only reachable after the throw, so the C stops at the call.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B5C154 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kThrowBadCategory = 0x08B5AFDCu;  // (message): builds and throws the exception
constexpr u32 kBadCategoryText = 0x08CB5778u;
constexpr u32 kCategoryMask = 0x3Fu;

} // namespace
} // namespace big_08B5C154
} // namespace gt::game

