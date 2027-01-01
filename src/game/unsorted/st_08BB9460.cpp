// Structured rewrites of functions from 08BB9460 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases one reference held at object+0x10; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BB9460u, Class_08CC3D58_release_reference, Void, (Game &game, u32, Ptr<Object_08BB9460_1> object)) {
    const u32 count = object->f10 - 1u;
    object->f10 = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Clears the byte at self+0x14 and the word at self+8.
GT_FUNCTION(0x08BBA564u, func_08BBA564, Void, (Game &game, Ptr<Object_08BBA564> self)) {
    self->f14 = 0u;
    self->f8 = 0u;
}

// Destructor for the object at a0: sets vtable 0x08CC3F38, releases the owner at +0xC via its first vtable slot, clears the
// pair at +8, and sets vtable 0x08CBF518.
GT_FUNCTION(0x08BBB0DCu, Class_08CC3F38_destroy, Word, (Game &game, Ptr<Object_088F957C> object)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    object->method_table = methods_08CC3F38;
    const Ptr<Object_08BBA65C> owner = object->owner;
    if (owner != 0u) {
        const Ptr<u32> vtable = owner->method_table;
        call_pointer(game, *vtable, {owner, object->state});
        object->state = 0u;
        object->owner = 0u;
    }
    object->method_table = methods_08CBF518;
    return methods_08CBF518;
}

// Computes out = v / sqrt(0x08BBBEC4(v)) by calling 0x08BBBECC(out, v, &scale) with scale = 1/sqrt.
GT_FUNCTION(0x08BBBEF8u, normalize_vector, Void, (Game &game, Ptr<Vector3> out, Ptr<Vector3> v)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const float root = func_08BBBEC4(game, pointer_cast<Object_08BAE2B0>(v), pointer_cast<Object_08BAE2B0>(v));
    const float scale = 1.0f / std::sqrt(root);
    local_0 = scale;
    scale_vector(game, out, v, &local_0);
}

// Looks up table[index] in the table at 0x08CE1248.
GT_FUNCTION(0x08BBC044u, func_08BBC044, Word, (Game &game, u32 index)) {
    return table_08CE1248[index];
}

// Releases one reference held at object+8; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC0F4u, Class_08CC5160_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC0F4_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Releases one reference held at object+8; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC140u, Class_08CC5118_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC140_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC18Cu, Class_08CC50D0_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC18C_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC1D0u, Class_08CC5088_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC1D0_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC214u, Class_08CC5040_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC214_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC258u, Class_08CC4FF8_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC258_1> object)) {
    const u32 count = object->f4 - 1u;
    object->f4 = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC29Cu, Class_08CC4FB0_release_reference, Void, (Game &game, Ptr<Object_08B9BD70>, Ptr<Object_08BBC29C_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

} // namespace gt::game
