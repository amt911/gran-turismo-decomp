// Big function 0x08B8B0BC (written by hand from the asm).
//
// libstdc++'s __insertion_sort over 24-byte elements {word +0, word +4, a vector of halfwords at +8 (begin, end,
// capacity)}; a0 = first, a1 = last. Elements order by their halfword vector (0x08B8A72C(begin, end, begin, end) is a
// lexicographical compare). For each element after the first, a copy of it (its vector copied into a fresh block through
// 0x08A5BC20 / 0x08B8A654) either goes to the front, the range [first, current) sliding one element up (0x08B8AD88
// assigns the vectors), or is inserted into the sorted part with 0x08B8AFE8 through a second copy of the value; the
// copies' blocks are released (0x08B8A644 walks them, 0x08A5BC54 frees them).
// v0 on exit: an empty range returns the v0 it was entered with; otherwise it is what the last pass left — the free's
// result, or (capacity - begin) >> 1 of the value copy when it holds no block.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B8B0BC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kElement = 0x18u;
constexpr u32 kAllocate = 0x08A5BC20u;   // (bytes, 4): a block
constexpr u32 kFree = 0x08A5BC54u;       // (block, bytes, 4)
constexpr u32 kCopyRange = 0x08B8A654u;  // (first, last, destination, ...): the end of the copy
constexpr u32 kDestroyRange = 0x08B8A644u;
constexpr u32 kLess = 0x08B8A72Cu;       // (begin1, end1, begin2, end2)
constexpr u32 kAssign = 0x08B8AD88u;     // (destination vector, source vector)
constexpr u32 kLinearInsert = 0x08B8AFE8u;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace
} // namespace big_08B8B0BC
} // namespace gt::game

