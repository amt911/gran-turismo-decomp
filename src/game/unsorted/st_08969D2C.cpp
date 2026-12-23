// Structured rewrites of functions from 08969D2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08969D2C {

using namespace gt::game::structured;

namespace {

// Stores the pairs source[+0, +4] and source[+8, +0xC], divided per axis by sizes[0], sizes[1], at +offset and +offset+8 of the
// block at self+0xD0 (0 and 1 on an axis whose size is not above 0). Returns the block pointer as loaded for the second axis.
static u32 divide_by_size_562(Runtime &rt, u32 self, u32 source, u32 sizes, u32 offset) {
    u32 block = 0u;
    for (u32 axis = 0u; axis < 2u; ++axis) {
        const u32 step = axis * 4u;
        const float size = float_at(rt, sizes + step);
        block = word(rt, self + 0xD0u);
        if (0.0f < size) {
            const float first = float_at(rt, source + step);
            const float second = float_at(rt, source + 8u + step);
            put_float(rt, block + offset + step, first / size);
            const float divisor = float_at(rt, sizes + step);
            put_float(rt, word(rt, self + 0xD0u) + offset + 8u + step, second / divisor);
        } else {
            put_float(rt, block + offset + step, 0.0f);
            put_float(rt, word(rt, self + 0xD0u) + offset + 8u + step, 1.0f);
        }
    }
    return block;
}

} // namespace

// Sets up to four values of self from optional float pointers (x, y, width, height), converted according to the mode
// 0x08965BD4(self) reports: 1 as fractions of the parent's size, 2 relative to the parent's position, 3 as they are.
void func_08969D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 y = argument(ctx, 2);
    const u32 width = argument(ctx, 3);
    const u32 height = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 mode = call(rt, ctx, 0x08965BD4u, {self});
    if (mode == 2u) {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
        const u32 parent = call(rt, ctx, 0x08965CE0u, {self});
        if (parent != 0u) call(rt, ctx, 0x08969B98u, {parent, frame.at(8u), frame.at(0xCu), 0u, 0u});
        if (x != 0u) call(rt, ctx, 0x08965BE8u, {self}, {float_at(rt, x) - float_at(rt, frame.at(8u))});
        if (y != 0u) call(rt, ctx, 0x08965C14u, {self}, {float_at(rt, y) - float_at(rt, frame.at(0xCu))});
        if (width != 0u) call(rt, ctx, 0x08965C40u, {self}, {float_at(rt, width)});
        if (height != 0u) call(rt, ctx, 0x08965C90u, {self}, {float_at(rt, height)});
        return;
    }
    give(ctx, 1u);
    if (mode == 3u) {
        if (x != 0u) call(rt, ctx, 0x08965BE8u, {self}, {float_at(rt, x)});
        if (y != 0u) call(rt, ctx, 0x08965C14u, {self}, {float_at(rt, y)});
        if (width != 0u) call(rt, ctx, 0x08965C40u, {self}, {float_at(rt, width)});
        if (height != 0u) call(rt, ctx, 0x08965C90u, {self}, {float_at(rt, height)});
        return;
    }
    if (mode != 1u) return;
    const u32 parent = call(rt, ctx, 0x08965CE0u, {self});
    if (parent == 0u) return;
    call(rt, ctx, 0x08969B98u, {parent, frame.at(0u), frame.at(4u), frame.at(0xCu), frame.at(8u)});
    if (x != 0u) {
        const float size = float_at(rt, frame.at(0xCu));
        float fraction = 0.0f;
        if (0.0f < size) fraction = (float_at(rt, x) - float_at(rt, frame.at(0u))) / size;
        call(rt, ctx, 0x08965BE8u, {self}, {fraction});
    }
    if (y != 0u) {
        const float size = float_at(rt, frame.at(8u));
        float fraction = 0.0f;
        if (0.0f < size) fraction = (float_at(rt, y) - float_at(rt, frame.at(4u))) / size;
        call(rt, ctx, 0x08965C14u, {self}, {fraction});
    }
    if (width != 0u) {
        const float size = float_at(rt, frame.at(0xCu));
        float fraction = 1.0f;
        if (0.0f < size) fraction = float_at(rt, width) / size;
        call(rt, ctx, 0x08965C40u, {self}, {fraction});
    }
    if (height != 0u) {
        const float size = float_at(rt, frame.at(8u));
        float fraction = 1.0f;
        if (0.0f < size) fraction = float_at(rt, height) / size;
        call(rt, ctx, 0x08965C90u, {self}, {fraction});
    }
}

// Writes node's rectangle (+0x70..+0x7C) to the optional outputs x, y, width, height by its mode (0x08965BD4): 2 as stored,
// 3 position less the parent's, 1 scaled by the parent's size (found recursively).
void func_0896A35C(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 y = argument(ctx, 2);
    const u32 width = argument(ctx, 3);
    const u32 height = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 mode = call(rt, ctx, 0x08965BD4u, {node});
    if (mode == 2u) {
        give(ctx, 3u);
        if (x != 0u) put_float(rt, x, float_at(rt, node + 0x70u));
        if (y != 0u) put_float(rt, y, float_at(rt, node + 0x74u));
        if (width != 0u) put_float(rt, width, float_at(rt, node + 0x78u));
        if (height != 0u) put_float(rt, height, float_at(rt, node + 0x7Cu));
    } else if (mode == 3u) {
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        const u32 parent = call(rt, ctx, 0x08965BE0u, {node});
        if (parent != 0u) call(rt, ctx, 0x08969B98u, {parent, frame.at(0u), frame.at(4u), 0u, 0u});
        if (x != 0u) put_float(rt, x, float_at(rt, node + 0x70u) - float_at(rt, frame.at(0u)));
        if (y != 0u) put_float(rt, y, float_at(rt, node + 0x74u) - float_at(rt, frame.at(4u)));
        if (width != 0u) put_float(rt, width, float_at(rt, node + 0x78u));
        if (height != 0u) put_float(rt, height, float_at(rt, node + 0x7Cu));
    } else if (mode == 1u) {
        const u32 parent = call(rt, ctx, 0x08965BE0u, {node});
        if (parent == 0u) return;
        call(rt, ctx, 0x0896A35Cu, {parent, 0u, 0u, frame.at(4u), frame.at(0u)});
        if (x != 0u) put_float(rt, x, psp_mul(float_at(rt, node + 0x70u), float_at(rt, frame.at(4u))));
        if (y != 0u) put_float(rt, y, psp_mul(float_at(rt, node + 0x74u), float_at(rt, frame.at(0u))));
        if (width != 0u) put_float(rt, width, psp_mul(float_at(rt, node + 0x78u), float_at(rt, frame.at(4u))));
        if (height != 0u) put_float(rt, height, psp_mul(float_at(rt, node + 0x7Cu), float_at(rt, frame.at(0u))));
    } else {
        give(ctx, 1u);
    }
}

// When 0x08966174(object) answers non-zero, takes object's width and height and hands them to 0x08966E24.
void func_0896A4E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x08966174u, {object}) == 0u) return;
    call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, frame.at(0u), frame.at(4u)});
    call(rt, ctx, 0x08966E24u, {object, frame.at(0u), frame.at(4u)});
}

// Writes object's width and height to the optional outputs: from the pair at object+0x80 when 0x08966174 answers non-zero,
// otherwise through 0x0896A35C.
void func_0896A860(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 width = argument(ctx, 1);
    const u32 height = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x08966174u, {object, width, height}) != 0u) {
            if (width != 0u) {
                const u32 size = word(rt, object + 0x80u);
                give(ctx, size);
                put_float(rt, width, float_at(rt, size));
            }
            if (height != 0u) {
                const u32 size = word(rt, object + 0x80u);
                give(ctx, size);
                put_float(rt, height, float_at(rt, size + 4u));
            }
            return;
        }
    }
    tail_call(ctx, 0x0896A35Cu, {object, 0u, 0u, width, height});
}

// Sets up to four values of object from optional float pointers (x, y, width, height), converted according to its mode
// (0x08965BD4): 1 divided by the parent's size, 2 as they are, 3 position plus the parent's.
void func_0896A9C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 y = argument(ctx, 2);
    const u32 width = argument(ctx, 3);
    const u32 height = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 mode = call(rt, ctx, 0x08965BD4u, {object});
    if (mode == 2u) {
        give(ctx, 3u);
        if (x != 0u) call(rt, ctx, 0x08965BE8u, {object}, {float_at(rt, x)});
        if (y != 0u) call(rt, ctx, 0x08965C14u, {object}, {float_at(rt, y)});
        if (width != 0u) call(rt, ctx, 0x08965C40u, {object}, {float_at(rt, width)});
        if (height != 0u) call(rt, ctx, 0x08965C90u, {object}, {float_at(rt, height)});
    } else if (mode == 3u) {
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        const u32 parent = call(rt, ctx, 0x08965CE0u, {object});
        if (parent != 0u) call(rt, ctx, 0x08969B98u, {parent, frame.at(0u), frame.at(4u), 0u, 0u});
        if (x != 0u) call(rt, ctx, 0x08965BE8u, {object}, {float_at(rt, x) + float_at(rt, frame.at(0u))});
        if (y != 0u) call(rt, ctx, 0x08965C14u, {object}, {float_at(rt, y) + float_at(rt, frame.at(4u))});
        if (width != 0u) call(rt, ctx, 0x08965C40u, {object}, {float_at(rt, width)});
        if (height != 0u) call(rt, ctx, 0x08965C90u, {object}, {float_at(rt, height)});
    } else if (mode == 1u) {
        const u32 parent = call(rt, ctx, 0x08965CE0u, {object});
        if (parent == 0u) return;
        call(rt, ctx, 0x0896A35Cu, {parent, 0u, 0u, frame.at(4u), frame.at(0u)});
        if (x != 0u) {
            const float size = float_at(rt, frame.at(4u));
            float fraction = 0.0f;
            if (0.0f < size) fraction = float_at(rt, x) / size;
            call(rt, ctx, 0x08965BE8u, {object}, {fraction});
        }
        if (y != 0u) {
            const float size = float_at(rt, frame.at(0u));
            float fraction = 0.0f;
            if (0.0f < size) fraction = float_at(rt, y) / size;
            call(rt, ctx, 0x08965C14u, {object}, {fraction});
        }
        if (width != 0u) {
            const float size = float_at(rt, frame.at(4u));
            float fraction = 1.0f;
            if (0.0f < size) fraction = float_at(rt, width) / size;
            call(rt, ctx, 0x08965C40u, {object}, {fraction});
        }
        if (height != 0u) {
            const float size = float_at(rt, frame.at(0u));
            float fraction = 1.0f;
            if (0.0f < size) fraction = float_at(rt, height) / size;
            call(rt, ctx, 0x08965C90u, {object}, {fraction});
        }
    } else {
        give(ctx, 1u);
    }
}

// Scales object's rectangle by (f12, f13) and writes it back, then scales and rounds the four integers 0x08966B20 reports
// and hands them to 0x089668D8.
void func_0896ABF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float scale_x = float_argument(ctx, 0);
    const float scale_y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x0896A178u, {object, 0u});
    call(rt, ctx, 0x0896A35Cu, {object, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
    const float x = psp_mul(float_at(rt, frame.at(0u)), scale_x);
    const float y = psp_mul(float_at(rt, frame.at(4u)), scale_y);
    const float width = psp_mul(scale_x, float_at(rt, frame.at(8u)));
    const float height = psp_mul(scale_y, float_at(rt, frame.at(0xCu)));
    put_float(rt, frame.at(0x2Cu), x);
    put_float(rt, frame.at(0x28u), y);
    put_float(rt, frame.at(0x24u), width);
    put_float(rt, frame.at(0x20u), height);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(8u), width);
    put_float(rt, frame.at(0xCu), height);
    call(rt, ctx, 0x0896A9C4u, {object, frame.at(0x2Cu), frame.at(0x28u), frame.at(0x24u), frame.at(0x20u)});
    call(rt, ctx, 0x0896A4E0u, {object});
    call(rt, ctx, 0x08966B20u, {object, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu)});
    const float first = static_cast<float>(s32_at(rt, frame.at(0x10u)));
    const float second = static_cast<float>(s32_at(rt, frame.at(0x14u)));
    const float third = static_cast<float>(s32_at(rt, frame.at(0x18u)));
    const float fourth = static_cast<float>(s32_at(rt, frame.at(0x1Cu)));
    const u32 first_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_x, first) + 0.5f));
    const u32 second_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_x, second) + 0.5f));
    const u32 third_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_y, third) + 0.5f));
    const u32 fourth_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_y, fourth) + 0.5f));
    put(rt, frame.at(0x14u), second_scaled);
    put(rt, frame.at(0x1Cu), fourth_scaled);
    put(rt, frame.at(0x10u), first_scaled);
    put(rt, frame.at(0x18u), third_scaled);
    call(rt, ctx, 0x089668D8u, {object, first_scaled, second_scaled, third_scaled, fourth_scaled});
}

// Stores at out the pair self+0xBC, self+0xC0 divided by self's width and height (0 where the size is not above 0); returns out.
void func_0896B164(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 self = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, frame.at(0u), frame.at(4u)});
    const float width = float_at(rt, frame.at(0u));
    const float height = float_at(rt, frame.at(4u));
    float x = 0.0f;
    float y = 0.0f;
    if (0.0f < width) x = float_at(rt, self + 0xBCu) / width;
    if (0.0f < height) y = float_at(rt, self + 0xC0u) / height;
    put_float(rt, out, x);
    put_float(rt, out + 4u, y);
    give(ctx, out);
}

// When self has a block at +0xD0, stores there the two pairs of source divided by self's width and height.
void func_0896B324(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, self + 0xD0u) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, frame.at(0u), frame.at(4u)});
    give(ctx, divide_by_size_562(rt, self, source, frame.at(0u), 0u));
}

// As 0x0896B324, with the results at +0x10..+0x1C of the block at self+0xD0.
void func_0896B4D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, self + 0xD0u) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, frame.at(0u), frame.at(4u)});
    give(ctx, divide_by_size_562(rt, self, source, frame.at(0u), 0x10u));
}

// Passes self's y through 0x08965D34 (with f12, f13) and sets the adjusted y back; returns what 0x08965D34 answered.
void func_0896B5C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x0896A35Cu, {self, 0u, frame.at(4u), 0u, 0u});
    put(rt, frame.at(0u), word(rt, frame.at(4u)));
    const u32 answer = call(rt, ctx, 0x08965D34u, {frame.at(0u)}, {first, second});
    put(rt, frame.at(4u), word(rt, frame.at(0u)));
    call(rt, ctx, 0x0896A9C4u, {self, 0u, frame.at(4u), 0u, 0u});
    give(ctx, answer);
}

// Passes self's x through 0x08965D34 (with f12, f13) and sets the adjusted x back; returns what 0x08965D34 answered.
void func_0896B660(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x0896A35Cu, {self, frame.at(4u), 0u, 0u, 0u});
    put(rt, frame.at(0u), word(rt, frame.at(4u)));
    const u32 answer = call(rt, ctx, 0x08965D34u, {frame.at(0u)}, {first, second});
    put(rt, frame.at(4u), word(rt, frame.at(0u)));
    call(rt, ctx, 0x0896A9C4u, {self, frame.at(4u), 0u, 0u, 0u});
    give(ctx, answer);
}

// Returns self+0xC0 divided by self's height, or 0 when the height is not above 0.
void func_0896B700(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, 0u, frame.at(0u)});
    const float height = float_at(rt, frame.at(0u));
    float ratio = 0.0f;
    if (0.0f < height) ratio = float_at(rt, self + 0xC0u) / height;
    give_float(ctx, ratio);
}

} // namespace st_08969D2C
} // namespace gt::game

GT_DECOMP(0x08969D2Cu, gt::game::st_08969D2C::func_08969D2C, gt::ReturnKind::Word);
GT_DECOMP(0x0896A35Cu, gt::game::st_08969D2C::func_0896A35C, gt::ReturnKind::Void);
GT_DECOMP(0x0896A4E0u, gt::game::st_08969D2C::func_0896A4E0, gt::ReturnKind::Word);
GT_DECOMP(0x0896A860u, gt::game::st_08969D2C::func_0896A860, gt::ReturnKind::Word);
GT_DECOMP(0x0896A9C4u, gt::game::st_08969D2C::func_0896A9C4, gt::ReturnKind::Void);
GT_DECOMP(0x0896ABF4u, gt::game::st_08969D2C::func_0896ABF4, gt::ReturnKind::Word);
GT_DECOMP(0x0896B164u, gt::game::st_08969D2C::func_0896B164, gt::ReturnKind::Word);
GT_DECOMP(0x0896B324u, gt::game::st_08969D2C::func_0896B324, gt::ReturnKind::Word);
GT_DECOMP(0x0896B4D4u, gt::game::st_08969D2C::func_0896B4D4, gt::ReturnKind::Word);
GT_DECOMP(0x0896B5C0u, gt::game::st_08969D2C::func_0896B5C0, gt::ReturnKind::Word);
GT_DECOMP(0x0896B660u, gt::game::st_08969D2C::func_0896B660, gt::ReturnKind::Word);
GT_DECOMP(0x0896B700u, gt::game::st_08969D2C::func_0896B700, gt::ReturnKind::Float);
