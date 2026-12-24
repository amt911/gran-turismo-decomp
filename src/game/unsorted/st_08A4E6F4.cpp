// Structured rewrites of functions from 08A4E6F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4E6F4 {

using namespace gt::game::structured;

namespace {

// The s16 sprite extents scale by 0x3F22E8BA (0.6363636) before the object's +0x20 / +0x24 factors.
static constexpr float kTexelScale_r2163 = 0.6363636f;

// The twelve callee-saved floats ($f20-$f31) that 0x08A4E6F4 saves at entry and puts back on its one return.
struct SavedFloats_r2163 {
    AllegrexContext &ctx;
    float saved[12];
    explicit SavedFloats_r2163(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 12u; ++i) saved[i] = c.fpr[20u + i];
    }
    ~SavedFloats_r2163() {
        for (unsigned i = 0; i < 12u; ++i) ctx.fpr[20u + i] = saved[i];
    }
    SavedFloats_r2163(const SavedFloats_r2163 &) = delete;
    SavedFloats_r2163 &operator=(const SavedFloats_r2163 &) = delete;
};

// 0x08A50AB8(self, colour): the graphics library's colour setter.
static void set_colour_r2163(Runtime &rt, AllegrexContext &ctx, u32 self, u32 colour) {
    (void)call(rt, ctx, 0x08A50AB8u, {self, colour});
}
// 0x08A50CF4(self, x0, y0, x1, y1, u0, v0, u1, v1): a textured quad, the floats in $f12-$f19.
static void textured_quad_r2163(Runtime &rt, AllegrexContext &ctx, u32 self, float x0, float y0, float x1, float y1,
                                const float uv[4]) {
    (void)call(rt, ctx, 0x08A50CF4u, {self}, {x0, y0, x1, y1, uv[0], uv[1], uv[2], uv[3]});
}
// 0x08A50EA8(self, x0, y0, x1, y1): the same quad without a texture.
static void flat_quad_r2163(Runtime &rt, AllegrexContext &ctx, u32 self, float x0, float y0, float x1, float y1) {
    (void)call(rt, ctx, 0x08A50EA8u, {self}, {x0, y0, x1, y1});
}
// The four border quads around the box in the colour at +0x44, then the sprite itself in the colour at +0x3C.
// `textured` picks the callee; `uv` is only read when it is set.
static void draw_outlined_sprite_r2163(Runtime &rt, AllegrexContext &ctx, u32 self, bool textured, float x0, float y0,
                                       float x1, float y1, float half_x, float half_y, const float uv[4]) {
    const float left0 = x0 - half_x;
    const float right0 = x1 - half_x;
    const float right1 = x1 + half_x;
    const float left1 = x0 + half_x;
    const float top0 = y0 - half_y;
    const float bottom0 = y1 - half_y;
    const float bottom1 = y1 + half_y;
    const float top1 = y0 + half_y;
    set_colour_r2163(rt, ctx, self, word(rt, self + 0x44u));
    if (textured) {
        textured_quad_r2163(rt, ctx, self, left0, top0, right0, bottom0, uv);
        textured_quad_r2163(rt, ctx, self, left1, top0, right1, bottom0, uv);
        textured_quad_r2163(rt, ctx, self, left1, top1, right1, bottom1, uv);
        textured_quad_r2163(rt, ctx, self, left0, top1, right0, bottom1, uv);
    } else {
        flat_quad_r2163(rt, ctx, self, left0, top0, right0, bottom0);
        flat_quad_r2163(rt, ctx, self, left1, top0, right1, bottom0);
        flat_quad_r2163(rt, ctx, self, left1, top1, right1, bottom1);
        flat_quad_r2163(rt, ctx, self, left0, top1, right0, bottom1);
    }
    set_colour_r2163(rt, ctx, self, word(rt, self + 0x3Cu));
    if (textured) {
        textured_quad_r2163(rt, ctx, self, x0, y0, x1, y1, uv);
    } else {
        flat_quad_r2163(rt, ctx, self, x0, y0, x1, y1);
    }
}

} // namespace

// The sprite-list update of the layout object at self: a1 / a2 are masked flag bytes, +0x58's 0x300 field picks the
// scroll handling, and the entries at +0x98 (count at +0x9C) are drawn with a scroll offset carried in +0x28 / +0x2C.
void func_08A4E6F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 scroll_flag = argument(ctx, 1) & 0xFFu;
    const u32 draw_flag = argument(ctx, 2) & 0xFFu;
    const SavedFloats_r2163 saved_floats(ctx);
    GuestFrame frame(ctx, 0xA0u);
    give(ctx, 0x200u);

    float shift_x = 0.0f;
    float shift_y = 0.0f;
    if ((word(rt, self + 0x58u) & 0x300u) == 0x200u) {
        if (scroll_flag == 0u) {
            put_float(rt, self + 0xA0u, float_at(rt, self + 0x28u));
        } else {
            const float pending = float_at(rt, self + 0xA0u);
            if (0.0f < pending) {
                shift_x = -pending;
                shift_y = psp_mul(float_at(rt, self + 0x68u) + 14.0f, float_at(rt, self + 0x24u));
                put_float(rt, self + 0xA0u, 0.0f);
            } else {
                const float line = float_at(rt, self + 0x68u) + 14.0f;
                const float scale_y = float_at(rt, self + 0x24u);
                put_float(rt, self + 0x28u, 0.0f);
                (void)call_float(rt, ctx, 0x08A4CF24u, {self}, {psp_mul(line, scale_y)});
            }
        }
    } else {
        put_float(rt, self + 0xA0u, 0.0f);
    }

    if (draw_flag != 0u) {
        const float origin_x = float_at(rt, self + 0x00u);
        const float edge_right = origin_x + float_at(rt, self + 0x08u);
        const float bound_x = float_at(rt, self + 0x04u);
        const float bound_y = float_at(rt, self + 0x0Cu);
        const float base_x = float_at(rt, self + 0x4Cu);
        const float base_y = float_at(rt, self + 0x48u);
        put_float(rt, frame.at(0x28u), base_x);
        put_float(rt, frame.at(0x24u), bound_x);
        put_float(rt, frame.at(0x20u), bound_y);
        put_float(rt, frame.at(0x4Cu), edge_right);
        const u32 sprite_table = word(rt, self + 0x78u);
        s32 count = s32_at(rt, self + 0x9Cu);
        if (count > 0) {
            for (s32 index = 0; index < count; ++index) {
                const u32 entry = word(rt, self + 0x98u) + static_cast<u32>(index) * 16u;
                put(rt, frame.at(0x8u), word(rt, entry + 8u));
                const u32 kind = u16_at(rt, entry + 0xCu);
                put16(rt, frame.at(0xCu), kind);
                const u32 texture = word(rt, self + 0xA4u);
                if (kind == 2u && texture != 0u) {
                    const u32 info = call(rt, ctx, 0x08A4DC8Cu, {texture, u16_at(rt, frame.at(0x8u))});
                    const float centre_x = shift_x + float_at(rt, entry);
                    const float centre_y = shift_y + float_at(rt, entry + 4u);
                    const float half_x = static_cast<float>(s16_at(rt, info + 6u)) * kTexelScale_r2163;
                    const float half_y = static_cast<float>(s16_at(rt, info + 8u)) * kTexelScale_r2163;
                    const float far_x = centre_x + half_x * float_at(rt, self + 0x20u);
                    const float far_y = centre_y + half_y * float_at(rt, self + 0x24u);
                    const bool in_view = base_y + centre_x < edge_right && origin_x < base_y + far_x &&
                                         base_x + centre_y < bound_x + bound_y && bound_x < base_x + far_y;
                    if (in_view) {
                        const float width = call_float(rt, ctx, 0x08A4DD0Cu, {texture});
                        const float height = call_float(rt, ctx, 0x08A4DD24u, {texture});
                        const float u_start = static_cast<float>(s16_at(rt, info + 2u)) / width;
                        const float v_start = static_cast<float>(s16_at(rt, info + 4u)) / height;
                        const float u_end = u_start + static_cast<float>(s16_at(rt, info + 6u)) / width;
                        const float v_end = v_start + static_cast<float>(s16_at(rt, info + 8u)) / height;
                        put_float(rt, frame.at(0x1Cu), u_start);
                        put_float(rt, frame.at(0x18u), v_start);
                        put_float(rt, frame.at(0x14u), u_end);
                        put_float(rt, frame.at(0x10u), v_end);
                        const float uv[4] = {u_start, v_start, u_end, v_end};
                        (void)call(rt, ctx, 0x08A4DD3Cu, {texture});
                        put(rt, self + 0x84u, 0u);
                        put(rt, self + 0x8Cu, 0u);
                        const float shadow = float_at(rt, self + 0x5Cu);
                        const float shadow_x = shadow * float_at(rt, self + 0x20u);
                        const float shadow_y = shadow * float_at(rt, self + 0x24u);
                        if (0.0f < shadow_x || 0.0f < shadow_y) {
                            set_colour_r2163(rt, ctx, self, word(rt, self + 0x40u));
                            textured_quad_r2163(rt, ctx, self, centre_x + shadow_x, centre_y + shadow_y,
                                                far_x + shadow_x, far_y + shadow_y, uv);
                        }
                        const float outline = float_at(rt, self + 0x60u);
                        const float outline_x = outline * float_at(rt, self + 0x20u);
                        const float outline_y = outline * float_at(rt, self + 0x24u);
                        if (0.0f < outline_x || 0.0f < outline_y) {
                            draw_outlined_sprite_r2163(rt, ctx, self, true, centre_x, centre_y, far_x, far_y,
                                                       outline_x, outline_y, uv);
                        } else {
                            set_colour_r2163(rt, ctx, self, word(rt, self + 0x3Cu));
                            textured_quad_r2163(rt, ctx, self, centre_x, centre_y, far_x, far_y, uv);
                        }
                    }
                } else {
                    (void)call(rt, ctx, 0x08A50634u, {sprite_table, frame.at(0x8u), frame.at(0u), frame.at(0x4u)});
                    const float centre_x = shift_x + float_at(rt, entry);
                    const float centre_y = shift_y + float_at(rt, entry + 4u);
                    const float ratio = 14.0f / static_cast<float>(s32_at(rt, frame.at(0x4u)));
                    const float extent_x =
                        psp_mul(psp_mul(ratio, static_cast<float>(s32_at(rt, frame.at(0u)))),
                                float_at(rt, self + 0x20u));
                    const float far_x = centre_x + extent_x;
                    const float far_y = centre_y + psp_mul(float_at(rt, self + 0x24u), 14.0f);
                    const bool in_view = base_y + centre_x < edge_right && origin_x < base_y + far_x &&
                                         base_x + centre_y < bound_x + bound_y && bound_x < base_x + far_y;
                    if (in_view) {
                        (void)call(rt, ctx, 0x08A50AC0u, {self, sprite_table, frame.at(0x8u)});
                        const float shadow = float_at(rt, self + 0x5Cu);
                        const float shadow_x = shadow * float_at(rt, self + 0x20u);
                        const float shadow_y = shadow * float_at(rt, self + 0x24u);
                        if (0.0f < shadow_x || 0.0f < shadow_y) {
                            set_colour_r2163(rt, ctx, self, word(rt, self + 0x40u));
                            flat_quad_r2163(rt, ctx, self, centre_x + shadow_x, centre_y + shadow_y,
                                            far_x + shadow_x, far_y + shadow_y);
                        }
                        const float outline = float_at(rt, self + 0x60u);
                        const float outline_x = outline * float_at(rt, self + 0x20u);
                        const float outline_y = outline * float_at(rt, self + 0x24u);
                        if (0.0f < outline_x || 0.0f < outline_y) {
                            draw_outlined_sprite_r2163(rt, ctx, self, false, centre_x, centre_y, far_x, far_y,
                                                       outline_x, outline_y, nullptr);
                        } else {
                            set_colour_r2163(rt, ctx, self, word(rt, self + 0x3Cu));
                            flat_quad_r2163(rt, ctx, self, centre_x, centre_y, far_x, far_y);
                        }
                    }
                }
            }
        }
    }

    const float next_x = shift_x + float_at(rt, self + 0x28u);
    const float next_y = shift_y + float_at(rt, self + 0x2Cu);
    put(rt, self + 0x9Cu, 0u);
    put_float(rt, self + 0x28u, next_x);
    put_float(rt, self + 0x2Cu, next_y);
}

// Initialiser for the object at self: formats 0x08CB3E70 into a text, passes it to the object's virtual +0x108, releases the
// text, stores a fresh handle at +0x38 (retaining it, releasing the old one), then registers two callbacks (0x08B87108).
// Returns what the last 0x08B87108 call returns.
void func_08AB4EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3E70u, frame.at(1u)});
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call_pointer(rt, ctx, method, {self, text});
    const u32 data = word(rt, frame.at(4u));
    if (data - 0xCu != 0x08D74FD0u && signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E78u, 0x08AB4E18u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E80u, 0x08AB4CECu});
}

// Formats a number (a0, a1 = its two words; a3 = decimals) into the buffer (t0, size t1), then rewrites it with a '.' before the
// decimals and, when a group size (a2) is given, a ',' between groups; the text is built backwards on the stack and copied back.
void func_08ABE3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    const s32 group = signed_of(argument(ctx, 2));
    const s32 decimals = signed_of(argument(ctx, 3));
    const u32 buffer = argument(ctx, 4);
    const u32 size = argument(ctx, 5);
    GuestFrame frame(ctx, 0xA0u);
    call(rt, ctx, 0x08B3767Cu, {buffer, size, 0x08CB467Cu, static_cast<u32>(decimals), low, high});
    const s32 length = signed_of(call(rt, ctx, 0x08B35F60u, {buffer}));
    put8(rt, frame.at(0x7Fu), 0u);
    s32 position = 0x7E;
    if (length > 0) {
        u32 source = buffer + static_cast<u32>(length) - 1u;
        s32 index = 1 - decimals;
        s32 copied = 0;
        do {
            put8(rt, frame.at(static_cast<u32>(position)), u8_at(rt, source));
            ++copied;
            s32 next = position - 1;
            if (copied < length && s8_at(rt, source - 1u) != '-') {
                if (decimals != 0 && decimals == copied) {
                    put8(rt, frame.at(static_cast<u32>(next)), '.');
                    next = position - 2;
                } else if (group != 0 && remainder(index, group) == 0) {
                    put8(rt, frame.at(static_cast<u32>(next)), ',');
                    next = position - 2;
                }
            }
            position = next;
            --source;
            ++index;
        } while (length != copied);
    }
    // Not more digits than decimals: pad with zeros and put "0." in front.
    if (decimals >= length) {
        for (s32 zeros = decimals - length; zeros > 0; --zeros) {
            put8(rt, frame.at(static_cast<u32>(position)), '0');
            --position;
        }
        put8(rt, frame.at(static_cast<u32>(position - 1)), '0');
        put8(rt, frame.at(static_cast<u32>(position)), '.');
        position -= 2;
    }
    call(rt, ctx, 0x08B7C830u, {buffer, frame.at(static_cast<u32>(position + 1)), size});
}

} // namespace st_08A4E6F4
} // namespace gt::game

GT_DECOMP(0x08A4E6F4u, gt::game::st_08A4E6F4::func_08A4E6F4, gt::ReturnKind::Void);
GT_DECOMP(0x08AB4EE8u, gt::game::st_08A4E6F4::func_08AB4EE8, gt::ReturnKind::Word);
GT_DECOMP(0x08ABE3A4u, gt::game::st_08A4E6F4::func_08ABE3A4, gt::ReturnKind::Word);
