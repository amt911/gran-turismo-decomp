// Big function 0x08B70F70 (a0 = lhs, a1 = rhs, a2 = out): the soft-float double add of the library's 0x18-byte records.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace big_08B70F70 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_of(u32 value) { return static_cast<s32>(value); }

} // namespace
} // namespace big_08B70F70
} // namespace gt::game

