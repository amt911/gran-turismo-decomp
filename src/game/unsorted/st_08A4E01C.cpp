// Structured rewrites of functions from 08A4E01C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4E01C {

using namespace gt::game::structured;

namespace {

// The s16 sprite extents scale by 0x3F22E8BA (0.6363636) before the object's +0x20 / +0x24 factors.
constexpr float kTexelScale_804 = 0.6363636f;

// The twelve callee-saved floats ($f20-$f31) that 0x08A4E6F4 saves at entry and puts back on its one return.
struct SavedFloats_804 {
    AllegrexContext &ctx;
    float saved[12];
    explicit SavedFloats_804(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 12u; ++i) saved[i] = c.fpr[20u + i];
    }
    ~SavedFloats_804() {
        for (unsigned i = 0; i < 12u; ++i) ctx.fpr[20u + i] = saved[i];
    }
    SavedFloats_804(const SavedFloats_804 &) = delete;
    SavedFloats_804 &operator=(const SavedFloats_804 &) = delete;
};

// 0x08A50AB8(self, colour): the graphics library's colour setter.
static void set_colour_804(Runtime &rt, AllegrexContext &ctx, u32 self, u32 colour) {
    (void)call(rt, ctx, 0x08A50AB8u, {self, colour});
}
// 0x08A50CF4(self, x0, y0, x1, y1, u0, v0, u1, v1): a textured quad, the floats in $f12-$f19.
static void textured_quad_804(Runtime &rt, AllegrexContext &ctx, u32 self, float x0, float y0, float x1, float y1,
                              const float uv[4]) {
    (void)call(rt, ctx, 0x08A50CF4u, {self}, {x0, y0, x1, y1, uv[0], uv[1], uv[2], uv[3]});
}
// 0x08A50EA8(self, x0, y0, x1, y1): the same quad without a texture.
static void flat_quad_804(Runtime &rt, AllegrexContext &ctx, u32 self, float x0, float y0, float x1, float y1) {
    (void)call(rt, ctx, 0x08A50EA8u, {self}, {x0, y0, x1, y1});
}
// The four border quads around the box in the colour at +0x44, then the sprite itself in the colour at +0x3C.
// `textured` picks the callee; `uv` is only read when it is set.
static void draw_outlined_sprite_804(Runtime &rt, AllegrexContext &ctx, u32 self, bool textured, float x0, float y0,
                                     float x1, float y1, float half_x, float half_y, const float uv[4]) {
    const float left0 = x0 - half_x;
    const float right0 = x1 - half_x;
    const float right1 = x1 + half_x;
    const float left1 = x0 + half_x;
    const float top0 = y0 - half_y;
    const float bottom0 = y1 - half_y;
    const float bottom1 = y1 + half_y;
    const float top1 = y0 + half_y;
    set_colour_804(rt, ctx, self, word(rt, self + 0x44u));
    if (textured) {
        textured_quad_804(rt, ctx, self, left0, top0, right0, bottom0, uv);
        textured_quad_804(rt, ctx, self, left1, top0, right1, bottom0, uv);
        textured_quad_804(rt, ctx, self, left1, top1, right1, bottom1, uv);
        textured_quad_804(rt, ctx, self, left0, top1, right0, bottom1, uv);
    } else {
        flat_quad_804(rt, ctx, self, left0, top0, right0, bottom0);
        flat_quad_804(rt, ctx, self, left1, top0, right1, bottom0);
        flat_quad_804(rt, ctx, self, left1, top1, right1, bottom1);
        flat_quad_804(rt, ctx, self, left0, top1, right0, bottom1);
    }
    set_colour_804(rt, ctx, self, word(rt, self + 0x3Cu));
    if (textured) {
        textured_quad_804(rt, ctx, self, x0, y0, x1, y1, uv);
    } else {
        flat_quad_804(rt, ctx, self, x0, y0, x1, y1);
    }
}

} // namespace

} // namespace st_08A4E01C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A4E01C;

// Resets the sprite list of self with flag 1: clears the pending scroll at +0xA0 and tail-calls 0x08A4E6F4(self, 1, flag).
GT_FUNCTION(0x08A4EE08u, func_08A4EE08, Void, (Game &game, Ptr<Object_08A4CDD8> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    self->fA0 = 0.0f;
    update_and_draw_sprites(game, self, 1u, flag);
}

} // namespace gt::game
