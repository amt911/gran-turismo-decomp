// Structured rewrites of functions from 08969D2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08969D2C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08969D2C;

// Sets up to four values of self from optional float pointers (x, y, width, height), converted according to the mode
// 0x08965BD4(self) reports: 1 as fractions of the parent's size, 2 relative to the parent's position, 3 as they are.
GT_FUNCTION(0x08969D2Cu, set_rectangle_from_screen_coords, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<float> x, Ptr<float> y, Ptr<float> width, Ptr<float> height)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    const u32 mode = func_08965BD4(game, self);
    if (mode == 2u) {
        bits(local_8) = 0u;
        bits(local_C) = 0u;
        const u32 parent = func_08965CE0(game, self);
        if (parent != 0u) get_screen_box(game, parent, &local_8, &local_C, 0u, 0u);
        if (x != 0u) set_x(game, pointer_cast<Object_08965BE8>(self), *x - local_8);
        if (y != 0u) set_y(game, self, *y - local_C);
        if (width != 0u) set_width(game, self, *width);
        if (height != 0u) set_height(game, self, *height);
        return;
    }
    if (mode == 3u) {
        if (x != 0u) set_x(game, pointer_cast<Object_08965BE8>(self), *x);
        if (y != 0u) set_y(game, self, *y);
        if (width != 0u) set_width(game, self, *width);
        if (height != 0u) set_height(game, self, *height);
        return;
    }
    if (mode != 1u) return;
    const u32 parent = func_08965CE0(game, self);
    if (parent == 0u) return;
    get_screen_box(game, parent, &local_0, &local_4, &local_C, &local_8);
    if (x != 0u) {
        const float size = local_C;
        float fraction = 0.0f;
        if (0.0f < size) fraction = (*x - local_0) / size;
        set_x(game, pointer_cast<Object_08965BE8>(self), fraction);
    }
    if (y != 0u) {
        const float size = local_8;
        float fraction = 0.0f;
        if (0.0f < size) fraction = (*y - local_4) / size;
        set_y(game, self, fraction);
    }
    if (width != 0u) {
        const float size = local_C;
        float fraction = 1.0f;
        if (0.0f < size) fraction = *width / size;
        set_width(game, self, fraction);
    }
    if (height != 0u) {
        const float size = local_8;
        float fraction = 1.0f;
        if (0.0f < size) fraction = *height / size;
        set_height(game, self, fraction);
    }
}

// Writes node's rectangle (+0x70..+0x7C) to the optional outputs x, y, width, height by its mode (0x08965BD4): 2 as stored,
// 3 position less the parent's, 1 scaled by the parent's size (found recursively).
GT_FUNCTION(0x0896A35Cu, get_rectangle_by_mode, Word, (Game &game, Ptr<Object_08965BE0> node, Ptr<float> x, Ptr<float> y, Ptr<float> width, Ptr<float> height)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 mode = func_08965BD4(game, pointer_cast<Object_08808D54>(node));
    if (mode == 2u) {
        result = 3u;
        if (x != 0u) *x = node->f70;
        if (y != 0u) *y = node->f74;
        if (width != 0u) *width = node->f78;
        if (height != 0u) *height = node->f7C;
    } else if (mode == 3u) {
        bits(local_0) = 0u;
        bits(local_4) = 0u;
        const u32 parent = func_08965BE0(game, node); result = parent;
        if (parent != 0u) result = get_screen_box(game, parent, &local_0, &local_4, 0u, 0u);
        if (x != 0u) *x = node->f70 - local_0;
        if (y != 0u) *y = node->f74 - local_4;
        if (width != 0u) *width = node->f78;
        if (height != 0u) *height = node->f7C;
    } else if (mode == 1u) {
        const u32 parent = func_08965BE0(game, node); result = parent;
        if (parent == 0u) return result;
        result = get_rectangle_by_mode(game, parent, 0u, 0u, &local_4, &local_0);
        if (x != 0u) *x = psp_mul(node->f70, local_4);
        if (y != 0u) *y = psp_mul(node->f74, local_0);
        if (width != 0u) *width = psp_mul(node->f78, local_4);
        if (height != 0u) *height = psp_mul(node->f7C, local_0);
    } else {
        return 1u;
    }
    return result;
}

// When 0x08966174(object) answers non-zero, takes object's width and height and hands them to 0x08966E24.
GT_FUNCTION(0x0896A4E0u, reapply_current_size, Word, (Game &game, Ptr<Object_08808D54> object)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    if ((result = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(object))) == 0u) return result;
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, &local_0, &local_4);
    return set_size_2(game, object, &local_0, &local_4);
}

// Writes object's width and height to the optional outputs: from the pair at object+0x80 when 0x08966174 answers non-zero,
// otherwise through 0x0896A35C.
GT_FUNCTION(0x0896A860u, get_size, Void, (Game &game, Ptr<Object_08965BE0> object, Ptr<float> width, Ptr<float> height)) {
    {
        GT_FRAME(0x10u);
        if (Class_08C8B5E0_passes_either_check(game, object) != 0u) {
            if (width != 0u) {
                const Ptr<Object_08966CF0_block> size = object->f80;
                *width = size->f0;
            }
            if (height != 0u) {
                const Ptr<Object_08966CF0_block> size = object->f80;
                *height = size->f4;
            }
            return;
        }
    }
    get_rectangle_by_mode(game, object, 0u, 0u, width, height);
}

// Sets up to four values of object from optional float pointers (x, y, width, height), converted according to its mode
// (0x08965BD4): 1 divided by the parent's size, 2 as they are, 3 position plus the parent's.
GT_FUNCTION(0x0896A9C4u, set_bounds_2, Void, (Game &game, Ptr<Object_08808D54> object, Ptr<float> x, Ptr<float> y, Ptr<float> width, Ptr<float> height)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 mode = func_08965BD4(game, object);
    if (mode == 2u) {
        if (x != 0u) set_x(game, pointer_cast<Object_08965BE8>(object), *x);
        if (y != 0u) set_y(game, object, *y);
        if (width != 0u) set_width(game, object, *width);
        if (height != 0u) set_height(game, object, *height);
    } else if (mode == 3u) {
        bits(local_0) = 0u;
        bits(local_4) = 0u;
        const u32 parent = func_08965CE0(game, object);
        if (parent != 0u) get_screen_box(game, parent, &local_0, &local_4, 0u, 0u);
        if (x != 0u) set_x(game, pointer_cast<Object_08965BE8>(object), *x + local_0);
        if (y != 0u) set_y(game, object, *y + local_4);
        if (width != 0u) set_width(game, object, *width);
        if (height != 0u) set_height(game, object, *height);
    } else if (mode == 1u) {
        const u32 parent = func_08965CE0(game, object);
        if (parent == 0u) return;
        get_rectangle_by_mode(game, parent, 0u, 0u, &local_4, &local_0);
        if (x != 0u) {
            const float size = local_4;
            float fraction = 0.0f;
            if (0.0f < size) fraction = *x / size;
            set_x(game, pointer_cast<Object_08965BE8>(object), fraction);
        }
        if (y != 0u) {
            const float size = local_0;
            float fraction = 0.0f;
            if (0.0f < size) fraction = *y / size;
            set_y(game, object, fraction);
        }
        if (width != 0u) {
            const float size = local_4;
            float fraction = 1.0f;
            if (0.0f < size) fraction = *width / size;
            set_width(game, object, fraction);
        }
        if (height != 0u) {
            const float size = local_0;
            float fraction = 1.0f;
            if (0.0f < size) fraction = *height / size;
            set_height(game, object, fraction);
        }
    }
}

// Stores at out the pair self+0xBC, self+0xC0 divided by self's width and height (0 where the size is not above 0); returns out.
GT_FUNCTION(0x0896B164u, Class_08C8B5E0_get_relative_translation, Word, (Game &game, Ptr<Object_0896B164> out, Ptr<Object_0896B164_1> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &local_0, &local_4);
    const float width = local_0;
    const float height = local_4;
    float x = 0.0f;
    float y = 0.0f;
    if (0.0f < width) x = self->fBC / width;
    if (0.0f < height) y = self->fC0 / height;
    out->f0 = x;
    out->f4 = y;
    return out;
}

// When self has a block at +0xD0, stores there the two pairs of source divided by self's width and height.
GT_FUNCTION(0x0896B324u, set_first_relative_pairs, Void, (Game &game, Ptr<Object_0896B324> self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    if (self->fD0 == 0u) {
        return;
    }
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &local_0, &local_4);
    (void)(divide_by_size_562(game, self, source, address_of(local_0), 0u));
}

// As 0x0896B324, with the results at +0x10..+0x1C of the block at self+0xD0.
GT_FUNCTION(0x0896B4D4u, set_second_relative_pairs, Void, (Game &game, Ptr<Object_0896B4D4> self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    if (self->fD0 == 0u) {
        return;
    }
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &local_0, &local_4);
    (void)(divide_by_size_562(game, self, source, address_of(local_0), 0x10u));
}

// Passes self's y through 0x08965D34 (with f12, f13) and sets the adjusted y back; returns what 0x08965D34 answered.
GT_FUNCTION(0x0896B5C0u, Class_08C8B5E0_step_y_toward_target, Word, (Game &game, u32 self, float first, float second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    get_rectangle_by_mode(game, self, 0u, &local_4, 0u, 0u);
    bits(local_0) = bits(local_4);
    const u32 answer = step_toward_target(game, &local_0, first, second);
    bits(local_4) = bits(local_0);
    set_bounds_2(game, self, 0u, &local_4, 0u, 0u);
    return answer;
}

// Passes self's x through 0x08965D34 (with f12, f13) and sets the adjusted x back; returns what 0x08965D34 answered.
GT_FUNCTION(0x0896B660u, Class_08C8B5E0_step_x_toward_target, Word, (Game &game, u32 self, float first, float second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    get_rectangle_by_mode(game, self, &local_4, 0u, 0u, 0u);
    bits(local_0) = bits(local_4);
    const u32 answer = step_toward_target(game, &local_0, first, second);
    bits(local_4) = bits(local_0);
    set_bounds_2(game, self, &local_4, 0u, 0u, 0u);
    return answer;
}

// Returns self+0xC0 divided by self's height, or 0 when the height is not above 0.
GT_FUNCTION(0x0896B700u, Class_08C8B5E0_get_relative_translation_y, Float, (Game &game, Ptr<Object_0896B700> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, 0u, &local_0);
    const float height = local_0;
    float ratio = 0.0f;
    if (0.0f < height) ratio = self->fC0 / height;
    return ratio;
}

} // namespace gt::game
