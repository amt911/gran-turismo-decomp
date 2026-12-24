// Big function 0x08BF9F3C (a0..a1 = the first sorted range, a2..a3 = the second sorted range, t0 = the output):
// std::merge for 8-byte elements {object *, int}, the tail of the merge loop that begins at 0x08BF9ED4 (the entry's
// first instruction branches back there; 0x08BF9ECC is a `j 0x08BF9F3C`). The whole path is written as one function.
//   * while neither range is empty: the element with the smaller key (word +0x134 of the object its first word points
//     to, signed) is copied to the output; on equal keys the element with the smaller second word (signed) goes first,
//     and the first range wins a tie;
//   * the rest of the first range is copied, then the rest of the second range;
//   * returns the output end (t0).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"

#include <cstdint>

namespace gt::game {
namespace big_08BF9F3C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kKeyOffset = 0x134u;

void copy_range(Runtime &rt, u32 &from, s32 count, u32 &to) {
    for (s32 i = 0; i < count; ++i) {
        put(rt, to, word(rt, from));
        put(rt, to + 4u, word(rt, from + 4u));
        from += 8u;
        to += 8u;
    }
}

} // namespace
} // namespace big_08BF9F3C
} // namespace gt::game

