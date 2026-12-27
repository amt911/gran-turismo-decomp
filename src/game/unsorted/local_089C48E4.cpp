// Functions that share the helpers of this file.
#include "gt/types/0880.hpp"
#include "gt/types/0898.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08B5.hpp"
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

GT_FUNCTION(0x089C48E4u, func_089C48E4, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 argument_value)) {
    // Asks the object for its rectangle and sets it, rounding the position to whole pixels.
    Frame frame(game, 0x30u);
    const u32 rect = frame.at(0u);
    put(game, rect, 0u);
    put(game, rect + 4u, 0u);
    put(game, rect + 8u, 0u);
    put(game, rect + 0xCu, 0u);
    call_pointer(game, self->f0->f148, {self, rect, argument_value});
    const u32 x = static_cast<u32>(trunc_w_s(float_at(game, rect) + 0.5f));
    const u32 y = static_cast<u32>(trunc_w_s(float_at(game, rect + 4u) + 0.5f));
    const u32 width = static_cast<u32>(trunc_w_s(float_at(game, rect + 8u)));
    const u32 height = static_cast<u32>(trunc_w_s(float_at(game, rect + 0xCu)));
    func_08B58874(game, 0x77u);
    func_08B58978(game, x, y, width, height);
    func_08B59838(game);
}

} // namespace gt::game
