// Structured rewrites of functions from 088F7364 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F7364 {

using namespace gt::game::structured;

namespace {

// The s16 sprite extents scale by 0x3F22E8BA (0.6363636) before the object's +0x20 / +0x24 factors.
static constexpr float kTexelScale_r2194 = 0.6363636f;

// The twelve callee-saved floats ($f20-$f31) that 0x08A4E6F4 saves at entry and puts back on its one return.
struct SavedFloats_r2194 {
    AllegrexContext &ctx;
    float saved[12];
    explicit SavedFloats_r2194(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 12u; ++i) saved[i] = c.fpr[20u + i];
    }
    ~SavedFloats_r2194() {
        for (unsigned i = 0; i < 12u; ++i) ctx.fpr[20u + i] = saved[i];
    }
    SavedFloats_r2194(const SavedFloats_r2194 &) = delete;
    SavedFloats_r2194 &operator=(const SavedFloats_r2194 &) = delete;
};

// 0x08A50AB8(self, colour): the graphics library's colour setter.
static void set_colour_r2194(Runtime &rt, AllegrexContext &ctx, u32 self, u32 colour) {
    (void)call(rt, ctx, 0x08A50AB8u, {self, colour});
}
// 0x08A50CF4(self, x0, y0, x1, y1, u0, v0, u1, v1): a textured quad, the floats in $f12-$f19. The coordinates are read
// from the caller's stack (`uv` points at v1, u1, v0, u0) at every call.
static void textured_quad_r2194(Runtime &rt, AllegrexContext &ctx, u32 self, float x0, float y0, float x1, float y1, u32 uv) {
    (void)call(rt, ctx, 0x08A50CF4u, {self},
               {x0, y0, x1, y1, float_at(rt, uv + 0xCu), float_at(rt, uv + 8u), float_at(rt, uv + 4u), float_at(rt, uv)});
}
// 0x08A50EA8(self, x0, y0, x1, y1): the same quad without a texture.
static void flat_quad_r2194(Runtime &rt, AllegrexContext &ctx, u32 self, float x0, float y0, float x1, float y1) {
    (void)call(rt, ctx, 0x08A50EA8u, {self}, {x0, y0, x1, y1});
}
// The four border quads around the box in the colour at +0x44, then the sprite itself in the colour at +0x3C. A nonzero
// `uv` picks the textured callee. `slots` is the top of four stack words that keep the left, right and bottom edges.
static void draw_outlined_sprite_r2194(Runtime &rt, AllegrexContext &ctx, u32 self, u32 uv, u32 slots, float x0, float y0,
                                       float x1, float y1, float half_x, float half_y) {
    const auto quad = [&](float left, float top, float right, float bottom) {
        if (uv != 0u) {
            textured_quad_r2194(rt, ctx, self, left, top, right, bottom, uv);
        } else {
            flat_quad_r2194(rt, ctx, self, left, top, right, bottom);
        }
    };
    put_float(rt, slots, x0 - half_x);
    put_float(rt, slots - 4u, x1 - half_x);
    put_float(rt, slots - 8u, x1 + half_x);
    const float top0 = y0 - half_y;
    const float bottom0 = y1 - half_y;
    const float left1 = x0 + half_x;
    set_colour_r2194(rt, ctx, self, word(rt, self + 0x44u));
    put_float(rt, slots - 0xCu, y1 + half_y);
    const float top1 = y0 + half_y;
    quad(float_at(rt, slots), top0, float_at(rt, slots - 4u), bottom0);
    quad(left1, top0, float_at(rt, slots - 8u), bottom0);
    quad(left1, top1, float_at(rt, slots - 8u), float_at(rt, slots - 0xCu));
    quad(float_at(rt, slots), top1, float_at(rt, slots - 4u), float_at(rt, slots - 0xCu));
    set_colour_r2194(rt, ctx, self, word(rt, self + 0x3Cu));
    quad(x0, y0, x1, y1);
}

} // namespace

// Copies the 16 bytes src -> dst, writes dst+0x10..+0x18 from pair and dst+0x1C..+0x2C from ext, clears word dst+0x30
// and bytes dst+0xFC/+0xFD, sets bit 8 / clears bit 9 of word dst+0x100, and returns that word.
void func_088F7364(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 ext = argument(ctx, 3);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put_float(rt, dst + offset, float_at(rt, src + offset));
    const float ext0 = float_at(rt, ext);  // all five are read before any is stored (the ranges may overlap)
    const float ext1 = float_at(rt, ext + 4u);
    const float ext2 = float_at(rt, ext + 8u);
    const float ext3 = float_at(rt, ext + 0xCu);
    const float ext4 = float_at(rt, ext + 0x10u);
    put_float(rt, dst + 0x2Cu, ext4);
    put_float(rt, dst + 0x24u, ext2);
    put_float(rt, dst + 0x20u, ext1);
    put_float(rt, dst + 0x28u, ext3);
    put_float(rt, dst + 0x1Cu, ext0);
    put_float(rt, dst + 0x10u, float_at(rt, pair));
    put_float(rt, dst + 0x14u, float_at(rt, pair + 4u));
    put_float(rt, dst + 0x18u, float_at(rt, pair + 8u));
    const u32 old_flags = word(rt, dst + 0x100u);
    put(rt, dst + 0x30u, 0u);
    const u32 flags = with_bit_field(old_flags | 0x100u, 0u, 9u, 1u);
    put(rt, dst + 0x100u, flags);
    put8(rt, dst + 0xFCu, 0u);
    put8(rt, dst + 0xFDu, 0u);
    give(ctx, flags);
}

// a0 = vector of 28-byte elements, a1 = record {count, list}: resizes the vector to `count` elements (erasing the tail or
// appending copies of a temporary built from the record), then hands element i the i-th word of the list.
void func_0892A454(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 prototype = frame.at(4u);
    const u32 wanted = word(rt, record);  // read before the call (its delay slot)
    call(rt, ctx, 0x0892A424u, {prototype, record});
    const u32 end = word(rt, vector + 4u);
    const u32 begin = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * 0xB6DB6DB7u;  // / 28, exact
    if (wanted < size) {
        call(rt, ctx, 0x08BDEE7Cu, {vector, begin + wanted * 28u, end, end});
    } else {
        call(rt, ctx, 0x08BDF434u, {vector, end, wanted - size, prototype});
    }
    call(rt, ctx, 0x08BDD7C8u, {word(rt, frame.at(0x14u)), word(rt, frame.at(0x18u)), frame.at(1u)});
    const u32 second_buffer = word(rt, frame.at(0x14u));
    if (second_buffer != 0u) call(rt, ctx, 0x08B35254u, {second_buffer});
    call(rt, ctx, 0x08BDD7B8u, {word(rt, frame.at(8u)), word(rt, frame.at(0xCu)), frame.at(0u)});
    const u32 first_buffer = word(rt, frame.at(8u));
    if (first_buffer != 0u) call(rt, ctx, 0x08B35254u, {first_buffer});
    const u32 count = word(rt, record);
    if (count == 0u) {
        give(ctx, count);
        return;
    }
    u32 index = 0u;
    u32 offset = 0u;
    do {
        const u32 value = word(rt, word(rt, record + 4u) + index * 4u);
        call(rt, ctx, 0x0892A37Cu, {word(rt, vector) + offset, value});
        ++index;
        offset += 28u;
    } while (index < word(rt, record));
    give(ctx, 0u);  // the failed `index < count` test
}

// The sprite-list update of the layout object at self: a1 / a2 are masked flag bytes, +0x58's 0x300 field picks the
// scroll handling, and the entries at +0x98 (count at +0x9C) are drawn with a scroll offset carried in +0x28 / +0x2C.
void func_08A4E6F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 scroll_flag = argument(ctx, 1) & 0xFFu;
    const u32 draw_flag = argument(ctx, 2) & 0xFFu;
    const SavedFloats_r2194 saved_floats(ctx);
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
        const float right = float_at(rt, self + 0x08u);
        put_float(rt, frame.at(0x28u), float_at(rt, self + 0x4Cu));
        const float base_y = float_at(rt, self + 0x48u);
        put_float(rt, frame.at(0x24u), float_at(rt, self + 0x04u));
        put_float(rt, frame.at(0x20u), float_at(rt, self + 0x0Cu));
        const u32 sprite_table = word(rt, self + 0x78u);
        s32 count = s32_at(rt, self + 0x9Cu);
        give(ctx, static_cast<u32>(count));
        if (count > 0) {
            put_float(rt, frame.at(0x4Cu), origin_x + right);
            // The view limits live on the stack and are read back after the calls.
            const auto in_view = [&](float x0, float y0, float x1, float y1) {
                return base_y + x0 < float_at(rt, frame.at(0x4Cu)) && origin_x < base_y + x1 &&
                       float_at(rt, frame.at(0x28u)) + y0 < float_at(rt, frame.at(0x24u)) + float_at(rt, frame.at(0x20u)) &&
                       float_at(rt, frame.at(0x24u)) < float_at(rt, frame.at(0x28u)) + y1;
            };
            s32 index = 0;
            do {
                const u32 offset = static_cast<u32>(index) * 16u;
                const u32 entry = word(rt, self + 0x98u) + offset;
                put(rt, frame.at(0x8u), word(rt, entry + 8u));
                const u32 kind = u16_at(rt, entry + 0xCu);
                put16(rt, frame.at(0xCu), kind);
                if (kind == 2u && word(rt, self + 0xA4u) != 0u) {
                    const u32 info = call(rt, ctx, 0x08A4DC8Cu, {word(rt, self + 0xA4u), u16_at(rt, frame.at(0x8u))});
                    const u32 placed = word(rt, self + 0x98u) + offset;  // read again after the call
                    const float centre_x = shift_x + float_at(rt, placed);
                    const float centre_y = shift_y + float_at(rt, placed + 4u);
                    const float half_x = static_cast<float>(s16_at(rt, info + 6u)) * kTexelScale_r2194;
                    const float half_y = static_cast<float>(s16_at(rt, info + 8u)) * kTexelScale_r2194;
                    const float far_x = centre_x + half_x * float_at(rt, self + 0x20u);
                    const float far_y = centre_y + half_y * float_at(rt, self + 0x24u);
                    if (in_view(centre_x, centre_y, far_x, far_y)) {
                        const float width = call_float(rt, ctx, 0x08A4DD0Cu, {word(rt, self + 0xA4u)});
                        const float height = call_float(rt, ctx, 0x08A4DD24u, {word(rt, self + 0xA4u)});
                        const float u_start = static_cast<float>(s16_at(rt, info + 2u)) / width;
                        const float v_start = static_cast<float>(s16_at(rt, info + 4u)) / height;
                        const float u_end = u_start + static_cast<float>(s16_at(rt, info + 6u)) / width;
                        const float v_end = v_start + static_cast<float>(s16_at(rt, info + 8u)) / height;
                        put_float(rt, frame.at(0x1Cu), u_start);
                        put_float(rt, frame.at(0x18u), v_start);
                        put_float(rt, frame.at(0x14u), u_end);
                        put_float(rt, frame.at(0x10u), v_end);
                        (void)call(rt, ctx, 0x08A4DD3Cu, {word(rt, self + 0xA4u)});
                        put(rt, self + 0x84u, 0u);
                        put(rt, self + 0x8Cu, 0u);
                        const float shadow = float_at(rt, self + 0x5Cu);
                        const float shadow_x = shadow * float_at(rt, self + 0x20u);
                        const float shadow_y = shadow * float_at(rt, self + 0x24u);
                        if (0.0f < shadow_x || 0.0f < shadow_y) {
                            set_colour_r2194(rt, ctx, self, word(rt, self + 0x40u));
                            textured_quad_r2194(rt, ctx, self, centre_x + shadow_x, centre_y + shadow_y,
                                                far_x + shadow_x, far_y + shadow_y, frame.at(0x10u));
                        }
                        const float outline = float_at(rt, self + 0x60u);
                        const float outline_x = outline * float_at(rt, self + 0x20u);
                        const float outline_y = outline * float_at(rt, self + 0x24u);
                        if (0.0f < outline_x || 0.0f < outline_y) {
                            draw_outlined_sprite_r2194(rt, ctx, self, frame.at(0x10u), frame.at(0x48u), centre_x, centre_y,
                                                       far_x, far_y, outline_x, outline_y);
                        } else {
                            set_colour_r2194(rt, ctx, self, word(rt, self + 0x3Cu));
                            textured_quad_r2194(rt, ctx, self, centre_x, centre_y, far_x, far_y, frame.at(0x10u));
                        }
                    }
                } else {
                    (void)call(rt, ctx, 0x08A50634u, {sprite_table, frame.at(0x8u), frame.at(0u), frame.at(0x4u)});
                    const u32 placed = word(rt, self + 0x98u) + offset;
                    const float centre_x = shift_x + float_at(rt, placed);
                    const float centre_y = shift_y + float_at(rt, placed + 4u);
                    const float ratio = 14.0f / static_cast<float>(s32_at(rt, frame.at(0x4u)));
                    const float extent_x =
                        psp_mul(psp_mul(ratio, static_cast<float>(s32_at(rt, frame.at(0u)))),
                                float_at(rt, self + 0x20u));
                    const float far_x = centre_x + extent_x;
                    const float far_y = centre_y + psp_mul(float_at(rt, self + 0x24u), 14.0f);
                    if (in_view(centre_x, centre_y, far_x, far_y)) {
                        (void)call(rt, ctx, 0x08A50AC0u, {self, sprite_table, frame.at(0x8u)});
                        const float shadow = float_at(rt, self + 0x5Cu);
                        const float shadow_x = shadow * float_at(rt, self + 0x20u);
                        const float shadow_y = shadow * float_at(rt, self + 0x24u);
                        if (0.0f < shadow_x || 0.0f < shadow_y) {
                            set_colour_r2194(rt, ctx, self, word(rt, self + 0x40u));
                            flat_quad_r2194(rt, ctx, self, centre_x + shadow_x, centre_y + shadow_y,
                                            far_x + shadow_x, far_y + shadow_y);
                        }
                        const float outline = float_at(rt, self + 0x60u);
                        const float outline_x = outline * float_at(rt, self + 0x20u);
                        const float outline_y = outline * float_at(rt, self + 0x24u);
                        if (0.0f < outline_x || 0.0f < outline_y) {
                            draw_outlined_sprite_r2194(rt, ctx, self, 0u, frame.at(0x38u), centre_x, centre_y, far_x, far_y,
                                                       outline_x, outline_y);
                        } else {
                            set_colour_r2194(rt, ctx, self, word(rt, self + 0x3Cu));
                            flat_quad_r2194(rt, ctx, self, centre_x, centre_y, far_x, far_y);
                        }
                    }
                }
                ++index;
            } while (index < s32_at(rt, self + 0x9Cu));
            give(ctx, 0u);  // the failed `index < count` test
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
    const u32 method = word(rt, word(rt, self) + 0x108u);  // read before the first call
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3E70u, frame.at(1u)});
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

} // namespace st_088F7364
} // namespace gt::game

GT_DECOMP(0x088F7364u, gt::game::st_088F7364::func_088F7364, gt::ReturnKind::Word);
GT_DECOMP(0x0892A454u, gt::game::st_088F7364::func_0892A454, gt::ReturnKind::Word);
GT_DECOMP(0x08A4E6F4u, gt::game::st_088F7364::func_08A4E6F4, gt::ReturnKind::Void);
GT_DECOMP(0x08AB4EE8u, gt::game::st_088F7364::func_08AB4EE8, gt::ReturnKind::Word);
