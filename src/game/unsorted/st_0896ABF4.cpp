// Structured rewrites of functions from 0896ABF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Scales object's rectangle by (f12, f13) and writes it back, then scales and rounds the four integers 0x08966B20 reports
// and hands them to 0x089668D8.
GT_FUNCTION(0x0896ABF4u, func_0896ABF4, Word, (Game &game, Ptr<Object_08808D54> object, float scale_x, float scale_y)) {
    Frame frame(game, 0x50u);
    func_0896A178(game, object, 0u);
    func_0896A35C(game, pointer_cast<Object_08965BE0>(object), frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu));
    const float x = psp_mul(float_at(game, frame.at(0u)), scale_x);
    const float y = psp_mul(float_at(game, frame.at(4u)), scale_y);
    const float width = psp_mul(scale_x, float_at(game, frame.at(8u)));
    const float height = psp_mul(scale_y, float_at(game, frame.at(0xCu)));
    put_float(game, frame.at(0x2Cu), x);
    put_float(game, frame.at(0x28u), y);
    put_float(game, frame.at(0x24u), width);
    put_float(game, frame.at(0x20u), height);
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(4u), y);
    put_float(game, frame.at(8u), width);
    put_float(game, frame.at(0xCu), height);
    func_0896A9C4(game, object, frame.at(0x2Cu), frame.at(0x28u), frame.at(0x24u), frame.at(0x20u));
    func_0896A4E0(game, object);
    func_08966B20(game, object, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu));
    const float first = static_cast<float>(s32_at(game, frame.at(0x10u)));
    const float second = static_cast<float>(s32_at(game, frame.at(0x14u)));
    const float third = static_cast<float>(s32_at(game, frame.at(0x18u)));
    const float fourth = static_cast<float>(s32_at(game, frame.at(0x1Cu)));
    const u32 first_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_x, first) + 0.5f));
    const u32 second_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_x, second) + 0.5f));
    const u32 third_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_y, third) + 0.5f));
    const u32 fourth_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_y, fourth) + 0.5f));
    put(game, frame.at(0x14u), second_scaled);
    put(game, frame.at(0x1Cu), fourth_scaled);
    put(game, frame.at(0x10u), first_scaled);
    put(game, frame.at(0x18u), third_scaled);
    return func_089668D8(game, object, first_scaled, second_scaled, third_scaled, fourth_scaled);
}

} // namespace gt::game
