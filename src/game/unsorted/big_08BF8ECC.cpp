// Big function 0x08BF8ECC (a0 = first 8-byte element, a1 = one past the last): the insertion-sort loop over {object, extra}
// pairs. Each element after the first is keyed by its object's word at +0x134 (ties by the pair's extra word); one that sorts
// before the first element is rotated to the front by moving [begin, element) up one slot, any other is placed by 0x08BF8E6C
// (the unguarded linear insert, handed a copy of the pair on the frame). Returns nothing.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BF8ECC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kInsertUnguarded = 0x08BF8E6Cu;  // (slot, pair, slot): shifts larger pairs up and stores the pair
constexpr u32 kKeyOffset = 0x134u;             // the sort key inside the pair's object

} // namespace
} // namespace big_08BF8ECC
} // namespace gt::game

