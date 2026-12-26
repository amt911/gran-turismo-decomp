// Big function 0x08B4AEC4 (a0 = out, a1 = first vector, a2 = second vector, f12 = t): out = first * (1 - t) + second * t
// over three floats. Each vector is copied to the frame (raw words, as lwc1/swc1 do), scaled in place by 0x08B4A5E8
// (a0 = the vector, f12 = the factor) and the two are added by 0x08B4AA34 (out, lhs, rhs) into a third frame vector,
// which is copied to a0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B4AEC4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

void copy_vector(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
}

} // namespace

} // namespace big_08B4AEC4
} // namespace gt::game

