// Structured rewrites of functions from 088107A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088107A4_r2050 {

using namespace gt::game::structured;

namespace {

// The number of glyph rows of an atlas (the float at +8, truncated).
static u32 glyph_rows_r2050(Runtime &rt, u32 atlas) {
    return static_cast<u32>(gt::trunc_word(float_at(rt, atlas + 8u)));
}

// Sends the four floats of a texture record to a quad of the object; the integer arguments are the registers set for the call.
static void set_quad_r2050(Runtime &rt, AllegrexContext &ctx, std::initializer_list<u32> arguments, u32 record) {
    call(rt, ctx, 0x089DB078u, arguments,
         {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
}

// Tail jump with float arguments (f12 on).
static void tail_call_float_r2050(AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                                  std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float value : floats) {
        if (reg <= 19u) ctx.fpr[reg++] = value;
    }
    tail_call(ctx, address, arguments);
}

} // namespace

} // namespace st_088107A4_r2050
} // namespace gt::game

