// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Builds a string (0x08B85EB8), passes it to the object's method at table +0x108 and releases it; puts the result of
// 0x08A76A94 in the object's field 0x38 (weak references kept), then calls 0x08B878E8 twice with two code addresses.
GT_FUNCTION(0x08808D54u, hMapArray_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, slot, text_08C980C0, frame.at(1u));
    call_address(game, method, {object, slot});
    const u32 text = word(game, slot);
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 uses = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(uses) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> result = hObject_the_class(game);
    if (result != 0u) gt_core_object_retain_weak(game, result);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, result);
    register_attribute(game, object, text_08C980CC, 0x08808BC8u, 0x08808BC8u);
    return register_attribute(game, object, text_08C980D0, 0x08808C48u, 0x08808C48u);
}

// Copies the 4-float vector at source to self, then applies the transform chosen by mode to self with the vector at `vector`:
// mode 0 calls 0x08B4C030 (z), 0x08B4BF18 (y) and ends in 0x08B4BE00 (x); modes 1..5 end in one function taking (x, y, z).
// Other modes only copy.
GT_FUNCTION(0x08AF56D8u, rotate_vector_by_order, Void, (Game &game, Ptr<Vector4> self, Ptr<Vector4> source, Ptr<Vector3> vector, u32 mode)) {
    GT_FRAME(0x10u);
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    const float w = source->w;
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
    if (mode >= 6u) return;
    if (mode == 0u) {
        rotate_about_z_3(game, self, vector->z);
        rotate_about_y_3(game, self, vector->y);
        const float last = vector->x;
        frame.close();
        return rotate_about_x_3(game, self, last);
    }
    const float along_x = vector->x;
    const float along_y = vector->y;
    const float along_z = vector->z;
    frame.close();
    switch (mode) {
    case 1u: return set_from_composed_angles_ttff(game, self, along_x, along_y, along_z);
    case 2u: return set_from_euler_add_w(game, self, along_x, along_y, along_z);
    case 3u: return set_from_euler_add_y(game, self, along_x, along_y, along_z);
    case 4u: return set_from_composed_three_angles(game, self, along_x, along_y, along_z);
    default: return rotate_vector_by_composed_angles(game, self, along_x, along_y, along_z);
    }
}

} // namespace gt::game
