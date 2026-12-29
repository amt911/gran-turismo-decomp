// Functions that share the helpers of this file.
#include "gt/globals/08D6C.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Sine and cosine of `degrees` on the vector unit, after reducing the angle modulo one turn: leaves sine in S000, cosine in S001.
void rotate_degrees(Game &game, float degrees) {
    vfpu::move_to(game.ctx, bits_of(degrees), 0x00u);
    vfpu::move_to(game.ctx, 0x3C360B61u, 0x20u);  // 1 / 90
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x40u, 0x00u, 0x20u, 1u);
    vfpu::load_half(game.ctx, 0x00u, 0x3400u);  // 0.25
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x20u, 0x40u, 0x00u, 1u);
    vfpu::float_to_int(game.ctx, 17u, 0x20u, 0x20u, 0u, 1u);
    vfpu::int_to_float(game.ctx, 0x20u, 0x20u, 0u, 1u);
    vfpu::load_half(game.ctx, 0x00u, 0x4400u);  // 4
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x20u, 0x20u, 0x00u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x40u, 0x40u, 0x20u, 1u);
    vfpu::rotation(game.ctx, 0x00u, 0x40u, 2u, 1u);
}

} // namespace

// Address of a record: table block (word at `table`) + 1000 * index + (signed byte at the block) * 0x14C + 0x38.
GT_FUNCTION(0x088936F8u, func_088936F8, Word, (Game &game, Ptr<Object_088936F8> table, u32 index)) {
    const Ptr<s8> block = table->f0;
    const u32 tag = static_cast<u32>(*block);
    return index * 1000u + tag * 0x14Cu + block + 0x38u;
}

// Runs func_08B09760 and returns 1 when the low byte of `flag` is set, else returns func_08B0976C.
GT_FUNCTION(0x088E412Cu, func_088E412C, Word, (Game &game, u32 flag)) {
    GT_FRAME(0x10u);
    if ((flag & 0xFFu) != 0u) {
        func_08B09760(game);
        return 1u;
    }
    return func_08B0976C(game);
}

// Chooses the hold and step values by whether the word at self+0x1EC is set, and goes on to func_089823F8.
GT_FUNCTION(0x08982BA4u, func_08982BA4, Word, (Game &game, Ptr<Object_0897E2E0> self, Ptr<Object_08809BB0_1> context)) {
    const bool set = word(game, self + 0x1ECu) != 0u;
    const float hold = set ? 0.0f : float_of(0x3E4CCCCDu);
    const float step = set ? float_of(0x461C4000u) : float_of(0x43000000u);
    return func_089823F8(game, self, context, hold, 1.0f, step);
}

// Packs a four-float colour (each saturated to 0..1, times 255) into four bytes of one word.
GT_FUNCTION(0x08A4CDF4u, func_08A4CDF4, Word, (Game &game, float red, float green, float blue, float alpha)) {
    GT_FRAME(0x10u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    local_0 = red;
    local_4 = green;
    local_8 = blue;
    local_C = alpha;
    vfpu::load_scalar(game.rt, game.ctx, 0x00u, address_of(local_0));
    vfpu::load_scalar(game.rt, game.ctx, 0x20u, address_of(local_4));
    vfpu::load_scalar(game.rt, game.ctx, 0x40u, address_of(local_8));
    vfpu::load_scalar(game.rt, game.ctx, 0x60u, address_of(local_C));
    vfpu::unary(game.ctx, 4u, 0u, 0u, 4u);
    vfpu::load_half(game.ctx, 1u, 0x5BF8u);  // 255
    vfpu::scale(game.ctx, 0u, 0u, 1u, 4u);
    vfpu::float_to_int(game.ctx, 17u, 0u, 0u, 23u, 4u);
    vfpu::pack_ints(game.ctx, 0u, 0u, 0u, 4u);
    vfpu::store_scalar(game.rt, game.ctx, 0u, address_of(local_0));
    return bits(local_0);
}

// Runs func_08B54A64(self, 2), adds 1 to the word at self+8 and clears two globals.
GT_FUNCTION(0x08B54CE4u, func_08B54CE4, Word, (Game &game, Ptr<Object_08B54810> self)) {
    GT_FRAME(0x10u);
    func_08B54A64(game, self, 2u);
    self->f8 += 1u;
    g_08D6CDEC = 0u;
    g_08D6CDE8 = 0u;
    return 0x08D70000u;
}

// Sine of an angle in degrees, as the vector unit gives it.
GT_FUNCTION(0x08B58134u, func_08B58134, Float, (Game &game, float degrees)) {
    rotate_degrees(game, degrees);
    GT_FRAME(0x10u);
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, frame.at(0u));
    return float_at(game, frame.at(0u));
}

// Cosine of an angle in degrees, as the vector unit gives it.
GT_FUNCTION(0x08B58178u, func_08B58178, Float, (Game &game, float degrees)) {
    rotate_degrees(game, degrees);
    GT_FRAME(0x10u);
    vfpu::store_scalar(game.rt, game.ctx, 0x20u, frame.at(0u));
    return float_at(game, frame.at(0u));
}

// Runs func_088CE544(self), then returns the float at self+0x10C as the high word (and in f0), after the callee's v0.
GT_FUNCTION(0x08BAA4ACu, func_08BAA4AC, DoubleWord, (Game &game, Ptr<Object_088CE240> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_C, 0xCu);
    const u32 low = static_cast<u32>(func_088CE544(game, self));
    const float value = float_at(game, self + 0x10Cu);
    local_C = value;
    return pair(low, bits(local_C));
}

} // namespace gt::game
