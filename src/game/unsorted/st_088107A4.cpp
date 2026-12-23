// Structured rewrites of functions from 088107A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088107A4 {

using namespace gt::game::structured;

namespace {

// The number of glyph rows of an atlas (the float at +8, truncated).
static u32 glyph_rows_r41(Runtime &rt, u32 atlas) {
    return static_cast<u32>(gt::trunc_word(float_at(rt, atlas + 8u)));
}

// Sends the four floats of a texture record to a quad of the object; the integer arguments are the registers set for the call.
static void set_quad_r41(Runtime &rt, AllegrexContext &ctx, std::initializer_list<u32> arguments, u32 record) {
    call(rt, ctx, 0x089DB078u, arguments,
         {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
}

} // namespace

// Calls 0x08B1B420(word(a0)) and writes its packed result as three words: the signed low halfword at a1, the byte at
// bits 16-23 at a2 and the byte at bits 24-31 at a3. Returns the halfword.
void func_0881799C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 out_half = argument(ctx, 1);
    const u32 out_byte1 = argument(ctx, 2);
    const u32 out_byte2 = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 packed = call(rt, ctx, 0x08B1B420u, {word(rt, source)});
    put(rt, frame.at(0u), packed);
    const u32 half = static_cast<u32>(s16_at(rt, frame.at(0u)));
    const u32 byte1 = u8_at(rt, frame.at(2u));
    const u32 byte2 = u8_at(rt, frame.at(3u));
    put(rt, out_half, half);
    put(rt, out_byte1, byte1);
    put(rt, out_byte2, byte2);
    give(ctx, half);
}

} // namespace st_088107A4
} // namespace gt::game

GT_DECOMP(0x0881799Cu, gt::game::st_088107A4::func_0881799C, gt::ReturnKind::Word);
