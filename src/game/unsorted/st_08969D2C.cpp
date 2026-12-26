// Structured rewrites of functions from 08969D2C on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08969D2Cu, func_08969D2C, Void, (Game &game, u32 self, u32 x, u32 y, u32 width, u32 height)) {
    Frame frame(game, 0x30u);
    const u32 mode = func_08965BD4(game, self);
    if (mode == 2u) {
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), 0u);
        const u32 parent = func_08965CE0(game, self);
        if (parent != 0u) func_08969B98(game, parent, frame.at(8u), frame.at(0xCu), 0u, 0u);
        if (x != 0u) func_08965BE8(game, self, float_at(game, x) - float_at(game, frame.at(8u)));
        if (y != 0u) func_08965C14(game, self, float_at(game, y) - float_at(game, frame.at(0xCu)));
        if (width != 0u) func_08965C40(game, self, float_at(game, width));
        if (height != 0u) func_08965C90(game, self, float_at(game, height));
        return;
    }
    if (mode == 3u) {
        if (x != 0u) func_08965BE8(game, self, float_at(game, x));
        if (y != 0u) func_08965C14(game, self, float_at(game, y));
        if (width != 0u) func_08965C40(game, self, float_at(game, width));
        if (height != 0u) func_08965C90(game, self, float_at(game, height));
        return;
    }
    if (mode != 1u) return;
    const u32 parent = func_08965CE0(game, self);
    if (parent == 0u) return;
    func_08969B98(game, parent, frame.at(0u), frame.at(4u), frame.at(0xCu), frame.at(8u));
    if (x != 0u) {
        const float size = float_at(game, frame.at(0xCu));
        float fraction = 0.0f;
        if (0.0f < size) fraction = (float_at(game, x) - float_at(game, frame.at(0u))) / size;
        func_08965BE8(game, self, fraction);
    }
    if (y != 0u) {
        const float size = float_at(game, frame.at(8u));
        float fraction = 0.0f;
        if (0.0f < size) fraction = (float_at(game, y) - float_at(game, frame.at(4u))) / size;
        func_08965C14(game, self, fraction);
    }
    if (width != 0u) {
        const float size = float_at(game, frame.at(0xCu));
        float fraction = 1.0f;
        if (0.0f < size) fraction = float_at(game, width) / size;
        func_08965C40(game, self, fraction);
    }
    if (height != 0u) {
        const float size = float_at(game, frame.at(8u));
        float fraction = 1.0f;
        if (0.0f < size) fraction = float_at(game, height) / size;
        func_08965C90(game, self, fraction);
    }
}

// Writes node's rectangle (+0x70..+0x7C) to the optional outputs x, y, width, height by its mode (0x08965BD4): 2 as stored,
// 3 position less the parent's, 1 scaled by the parent's size (found recursively).
GT_FUNCTION(0x0896A35Cu, func_0896A35C, Word, (Game &game, u32 node, u32 x, u32 y, u32 width, u32 height)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 mode = func_08965BD4(game, node);
    if (mode == 2u) {
        result = 3u;
        if (x != 0u) put_float(game, x, float_at(game, node + 0x70u));
        if (y != 0u) put_float(game, y, float_at(game, node + 0x74u));
        if (width != 0u) put_float(game, width, float_at(game, node + 0x78u));
        if (height != 0u) put_float(game, height, float_at(game, node + 0x7Cu));
    } else if (mode == 3u) {
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        const u32 parent = func_08965BE0(game, node); result = parent;
        if (parent != 0u) result = func_08969B98(game, parent, frame.at(0u), frame.at(4u), 0u, 0u);
        if (x != 0u) put_float(game, x, float_at(game, node + 0x70u) - float_at(game, frame.at(0u)));
        if (y != 0u) put_float(game, y, float_at(game, node + 0x74u) - float_at(game, frame.at(4u)));
        if (width != 0u) put_float(game, width, float_at(game, node + 0x78u));
        if (height != 0u) put_float(game, height, float_at(game, node + 0x7Cu));
    } else if (mode == 1u) {
        const u32 parent = func_08965BE0(game, node); result = parent;
        if (parent == 0u) return result;
        result = func_0896A35C(game, parent, 0u, 0u, frame.at(4u), frame.at(0u));
        if (x != 0u) put_float(game, x, psp_mul(float_at(game, node + 0x70u), float_at(game, frame.at(4u))));
        if (y != 0u) put_float(game, y, psp_mul(float_at(game, node + 0x74u), float_at(game, frame.at(0u))));
        if (width != 0u) put_float(game, width, psp_mul(float_at(game, node + 0x78u), float_at(game, frame.at(4u))));
        if (height != 0u) put_float(game, height, psp_mul(float_at(game, node + 0x7Cu), float_at(game, frame.at(0u))));
    } else {
        return 1u;
    }
    return result;
}

// When 0x08966174(object) answers non-zero, takes object's width and height and hands them to 0x08966E24.
GT_FUNCTION(0x0896A4E0u, func_0896A4E0, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    if ((result = func_08966174(game, object)) == 0u) return result;
    func_0896A35C(game, object, 0u, 0u, frame.at(0u), frame.at(4u));
    return func_08966E24(game, object, frame.at(0u), frame.at(4u));
}

// Writes object's width and height to the optional outputs: from the pair at object+0x80 when 0x08966174 answers non-zero,
// otherwise through 0x0896A35C.
GT_FUNCTION(0x0896A860u, func_0896A860, Void, (Game &game, u32 object, u32 width, u32 height)) {
    {
        Frame frame(game, 0x10u);
        if (func_08966174(game, object) != 0u) {
            if (width != 0u) {
                const u32 size = word(game, object + 0x80u);
                put_float(game, width, float_at(game, size));
            }
            if (height != 0u) {
                const u32 size = word(game, object + 0x80u);
                put_float(game, height, float_at(game, size + 4u));
            }
            return;
        }
    }
    func_0896A35C(game, object, 0u, 0u, width, height);
}

// Sets up to four values of object from optional float pointers (x, y, width, height), converted according to its mode
// (0x08965BD4): 1 divided by the parent's size, 2 as they are, 3 position plus the parent's.
GT_FUNCTION(0x0896A9C4u, func_0896A9C4, Void, (Game &game, u32 object, u32 x, u32 y, u32 width, u32 height)) {
    Frame frame(game, 0x30u);
    const u32 mode = func_08965BD4(game, object);
    if (mode == 2u) {
        if (x != 0u) func_08965BE8(game, object, float_at(game, x));
        if (y != 0u) func_08965C14(game, object, float_at(game, y));
        if (width != 0u) func_08965C40(game, object, float_at(game, width));
        if (height != 0u) func_08965C90(game, object, float_at(game, height));
    } else if (mode == 3u) {
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        const u32 parent = func_08965CE0(game, object);
        if (parent != 0u) func_08969B98(game, parent, frame.at(0u), frame.at(4u), 0u, 0u);
        if (x != 0u) func_08965BE8(game, object, float_at(game, x) + float_at(game, frame.at(0u)));
        if (y != 0u) func_08965C14(game, object, float_at(game, y) + float_at(game, frame.at(4u)));
        if (width != 0u) func_08965C40(game, object, float_at(game, width));
        if (height != 0u) func_08965C90(game, object, float_at(game, height));
    } else if (mode == 1u) {
        const u32 parent = func_08965CE0(game, object);
        if (parent == 0u) return;
        func_0896A35C(game, parent, 0u, 0u, frame.at(4u), frame.at(0u));
        if (x != 0u) {
            const float size = float_at(game, frame.at(4u));
            float fraction = 0.0f;
            if (0.0f < size) fraction = float_at(game, x) / size;
            func_08965BE8(game, object, fraction);
        }
        if (y != 0u) {
            const float size = float_at(game, frame.at(0u));
            float fraction = 0.0f;
            if (0.0f < size) fraction = float_at(game, y) / size;
            func_08965C14(game, object, fraction);
        }
        if (width != 0u) {
            const float size = float_at(game, frame.at(4u));
            float fraction = 1.0f;
            if (0.0f < size) fraction = float_at(game, width) / size;
            func_08965C40(game, object, fraction);
        }
        if (height != 0u) {
            const float size = float_at(game, frame.at(0u));
            float fraction = 1.0f;
            if (0.0f < size) fraction = float_at(game, height) / size;
            func_08965C90(game, object, fraction);
        }
    }
}

// Stores at out the pair self+0xBC, self+0xC0 divided by self's width and height (0 where the size is not above 0); returns out.
GT_FUNCTION(0x0896B164u, func_0896B164, Word, (Game &game, u32 out, u32 self)) {
    Frame frame(game, 0x20u);
    func_0896A35C(game, self, 0u, 0u, frame.at(0u), frame.at(4u));
    const float width = float_at(game, frame.at(0u));
    const float height = float_at(game, frame.at(4u));
    float x = 0.0f;
    float y = 0.0f;
    if (0.0f < width) x = float_at(game, self + 0xBCu) / width;
    if (0.0f < height) y = float_at(game, self + 0xC0u) / height;
    put_float(game, out, x);
    put_float(game, out + 4u, y);
    return out;
}

// When self has a block at +0xD0, stores there the two pairs of source divided by self's width and height.
GT_FUNCTION(0x0896B324u, func_0896B324, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    if (word(game, self + 0xD0u) == 0u) {
        return;
    }
    func_0896A35C(game, self, 0u, 0u, frame.at(0u), frame.at(4u));
    (void)(divide_by_size_562(game, self, source, frame.at(0u), 0u));
}

// As 0x0896B324, with the results at +0x10..+0x1C of the block at self+0xD0.
GT_FUNCTION(0x0896B4D4u, func_0896B4D4, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    if (word(game, self + 0xD0u) == 0u) {
        return;
    }
    func_0896A35C(game, self, 0u, 0u, frame.at(0u), frame.at(4u));
    (void)(divide_by_size_562(game, self, source, frame.at(0u), 0x10u));
}

// Passes self's y through 0x08965D34 (with f12, f13) and sets the adjusted y back; returns what 0x08965D34 answered.
GT_FUNCTION(0x0896B5C0u, func_0896B5C0, Word, (Game &game, u32 self, float first, float second)) {
    Frame frame(game, 0x30u);
    func_0896A35C(game, self, 0u, frame.at(4u), 0u, 0u);
    put(game, frame.at(0u), word(game, frame.at(4u)));
    const u32 answer = func_08965D34(game, frame.at(0u), first, second);
    put(game, frame.at(4u), word(game, frame.at(0u)));
    func_0896A9C4(game, self, 0u, frame.at(4u), 0u, 0u);
    return answer;
}

// Passes self's x through 0x08965D34 (with f12, f13) and sets the adjusted x back; returns what 0x08965D34 answered.
GT_FUNCTION(0x0896B660u, func_0896B660, Word, (Game &game, u32 self, float first, float second)) {
    Frame frame(game, 0x30u);
    func_0896A35C(game, self, frame.at(4u), 0u, 0u, 0u);
    put(game, frame.at(0u), word(game, frame.at(4u)));
    const u32 answer = func_08965D34(game, frame.at(0u), first, second);
    put(game, frame.at(4u), word(game, frame.at(0u)));
    func_0896A9C4(game, self, frame.at(4u), 0u, 0u, 0u);
    return answer;
}

// Returns self+0xC0 divided by self's height, or 0 when the height is not above 0.
GT_FUNCTION(0x0896B700u, func_0896B700, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_0896A35C(game, self, 0u, 0u, 0u, frame.at(0u));
    const float height = float_at(game, frame.at(0u));
    float ratio = 0.0f;
    if (0.0f < height) ratio = float_at(game, self + 0xC0u) / height;
    return ratio;
}

} // namespace gt::game
