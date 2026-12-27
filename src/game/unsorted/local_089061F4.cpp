// Functions that share the helpers of this file.
#include "gt/types/0890.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x089061F4u, func_089061F4, Void, (Game &game, Ptr<Object_08905EB4> self, float value)) {
    Frame frame(game, 0x20u);
    const u32 scaled = static_cast<u32>(trunc_w_s(hot::psp_mul(value, 1000.0f)));
    put_float(game, 0x08CE9F28u, value);
    const u32 total = word(game, 0x08CE9F2Cu) + scaled;
    put(game, 0x08CE9F2Cu, total);
      // mfc1 v0 / addu v1: a member callee that returns early leaves them
    for (u32 offset = 4u; offset <= 0x14u; offset += 4u) {
        func_08905984(game, word(game, self + offset));
    }
    for (u32 offset = 4u; offset <= 0x14u; offset += 4u) {
        func_089061D8(game, word(game, self + offset));
    }
    frame.close();
    func_08905EB4(game, self, 0xFFFFFFFFu, value);
}

} // namespace gt::game
