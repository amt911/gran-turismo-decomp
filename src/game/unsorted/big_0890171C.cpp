// 0x0890171C: segment against the triangles of one grid cell of a collision mesh (see the comment on the function). Written against the asm (tools.disasm).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace big_0890171C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

float byte_as_float(u32 byte) { return static_cast<float>(static_cast<s32>(byte)); }

// Below zero gives zero; anything not below one (NaN included) gives one.
float clamp_unit(float value) {
    if (value < 0.0f) return 0.0f;
    if (!(value < 1.0f)) return 1.0f;
    return value;
}

} // namespace
} // namespace big_0890171C
} // namespace gt::game

