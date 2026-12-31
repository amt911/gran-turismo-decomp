// Structured rewrites of functions from 08BE6200 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE6200 {

using namespace gt::game::structured;

} // namespace st_08BE6200
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BE6200;

// Copies the object at `source` into the field at `object + 0x140`: runs 0x089641C4 on the destination
// first and copies the word at +0x10 when the source differs from the destination.
GT_FUNCTION(0x08BE6200u, mTextBoxFace_set_vector_and_word, Void, (Game &game, Ptr<mTextBoxFace> self, Ptr<Object_08BE6200_1> source)) {
    const Ptr<Object_08BE5CA4_member> slot = address_of(self->member);
    GT_FRAME(0x10u);
    if (source != slot) {
        Vector4_assign(game, slot, source);
        const u32 value = source->f10;
        slot->f10 = value;
    }
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
GT_FUNCTION(0x08BE73DCu, mKeyEvent_destroy, Word, (Game &game, Ptr<mKeyEvent> object)) {
    {
        GT_FRAME(0x10u);
        const u32 member = object->f24;
        object->method_table = methods_of_mKeyEvent;
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(object));
}

// Deleting destructor: vtable 0x08CCBA90, destroys the members at +0x3C and +0x38, the vector at +0x2C (elements via
// 0x08B856B0, storage freed when non-null), runs 0x08974124 and frees the object (0x48 bytes, 4).
GT_FUNCTION(0x08BE764Cu, mScriptWatcher_destroy_and_free, Void, (Game &game, Ptr<mScriptWatcher> object)) {
    GT_FRAME(0x20u);
    object->method_table = methods_of_mScriptWatcher;
    gt_core_holder_destroy(game, object + 0x3Cu);
    gt_core_holder_destroy(game, address_of(object->holder));
    destroy_holder_range(game, object->watched_state.f0[0u], object->watched_state.f0[1u], frame.at(0u));
    const Ptr<Object_08BF0C9C_1> storage = object->watched_state.f0[0u];
    if (storage != 0u) free_memory(game, storage);
    func_08974124(game, pointer_cast<mWatcher>(object));
    free_memory(game, object);
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
GT_FUNCTION(0x08BE8B34u, mKeyPressEvent_destroy, Word, (Game &game, Ptr<mKeyPressEvent> object)) {
    {
        GT_FRAME(0x10u);
        const u32 member = object->f24;
        object->method_table = methods_of_mKeyEvent;
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(object));
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
GT_FUNCTION(0x08BE8BCCu, mKeyReleaseEvent_destroy, Word, (Game &game, Ptr<mKeyReleaseEvent> object)) {
    {
        GT_FRAME(0x10u);
        const u32 member = object->f24;
        object->method_table = methods_of_mKeyEvent;
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(object));
}

// Stores the float argument f12 in a stack slot and calls 0x08966E24(self, 0, &slot).
GT_FUNCTION(0x08BE8E4Cu, mWidget_set_minimum_height, Word, (Game &game, Ptr<Object_08808D54> self, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    local_0 = value;
    return set_size_2(game, self, 0u, &local_0);
}

// Calls 0x0896A860(object, 0, &slot) and returns the float it left in the slot.
GT_FUNCTION(0x08BE93A4u, mWidget_get_minimum_height, Float, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    get_size(game, object, 0u, &local_0);
    return local_0;
}

// Calls 0x0896A860(object, &slot, 0) and returns the float it left in the slot.
GT_FUNCTION(0x08BE93C8u, mWidget_get_minimum_width, Float, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    get_size(game, object, &local_0, 0u);
    return local_0;
}

// Fills the float array [first, end) with the float at *source; v0 = the final `first`.
GT_FUNCTION(0x08BEF068u, fill_float_range, Void, (Game &game, Ptr<float> first, u32 end, Ptr<float> source)) {
    const float value = *source;
    if (end == first) return;
    do {
        *first = value;
        ++first;
    } while (end != first);
}

// Copies the float array [first, end) to `dest` when dest is non-null; v0 = dest + 4 * count, v1 = the source end read.
GT_FUNCTION(0x08BEF0BCu, copy_float_range, Void, (Game &game, Ptr<Object_08BEF0BC> source, u32 end, Ptr<float> dest)) {
    if (source == end) return;
    do {
        const Ptr<Object_08BEF0BC> next_source = source + 4u;
        if (dest != 0u) {
            const float value = source->f0;
            *dest = value;
        }
        source = next_source;
        ++dest;
    } while (source != end);
}

} // namespace gt::game

