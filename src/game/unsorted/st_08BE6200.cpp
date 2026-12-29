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
GT_FUNCTION(0x08BE6200u, func_08BE6200, Void, (Game &game, Ptr<Object_0898D854> self, Ptr<Object_08BE6200_1> source)) {
    const Ptr<Object_08BE5CA4_member> slot = address_of(self->f140);
    GT_FRAME(0x10u);
    if (source != slot) {
        func_089641C4(game, slot, source);
        const u32 value = source->f10;
        slot->f10 = value;
    }
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
GT_FUNCTION(0x08BE73DCu, func_08BE73DC, Word, (Game &game, Ptr<Object_089D5B74> object)) {
    {
        GT_FRAME(0x10u);
        const u32 member = object->f24;
        object->f0 = methods_08CC9628;
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return func_08965A3C(game, pointer_cast<Object_08965984>(object));
}

// Deleting destructor: vtable 0x08CCBA90, destroys the members at +0x3C and +0x38, the vector at +0x2C (elements via
// 0x08B856B0, storage freed when non-null), runs 0x08974124 and frees the object (0x48 bytes, 4).
GT_FUNCTION(0x08BE764Cu, func_08BE764C, Void, (Game &game, Ptr<Object_0899BB20> object)) {
    GT_FRAME(0x20u);
    object->f0 = methods_08CCBA90;
    gt_core_holder_destroy(game, object + 0x3Cu);
    gt_core_holder_destroy(game, address_of(object->f38));
    func_08B856B0(game, object->f2C.f0[0u], object->f2C.f0[1u], frame.at(0u));
    const Ptr<Object_08BF0C9C_1> storage = object->f2C.f0[0u];
    if (storage != 0u) func_08A5BC54(game, storage);
    func_08974124(game, pointer_cast<Object_08973B94>(object));
    func_08A5BC54(game, object);
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
GT_FUNCTION(0x08BE8B34u, func_08BE8B34, Word, (Game &game, Ptr<Object_089D549C> object)) {
    {
        GT_FRAME(0x10u);
        const u32 member = object->f24;
        object->f0 = methods_08CC9628;
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return func_08965A3C(game, pointer_cast<Object_08965984>(object));
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
GT_FUNCTION(0x08BE8BCCu, func_08BE8BCC, Word, (Game &game, Ptr<Object_089D503C> object)) {
    {
        GT_FRAME(0x10u);
        const u32 member = object->f24;
        object->f0 = methods_08CC9628;
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return func_08965A3C(game, pointer_cast<Object_08965984>(object));
}

// Stores the float argument f12 in a stack slot and calls 0x08966E24(self, 0, &slot).
GT_FUNCTION(0x08BE8E4Cu, func_08BE8E4C, Word, (Game &game, Ptr<Object_08808D54> self, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    local_0 = value;
    return func_08966E24(game, self, 0u, &local_0);
}

// Calls 0x0896A860(object, 0, &slot) and returns the float it left in the slot.
GT_FUNCTION(0x08BE93A4u, func_08BE93A4, Float, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    func_0896A860(game, object, 0u, &local_0);
    return local_0;
}

// Calls 0x0896A860(object, &slot, 0) and returns the float it left in the slot.
GT_FUNCTION(0x08BE93C8u, func_08BE93C8, Float, (Game &game, Ptr<Object_08965BE0> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    func_0896A860(game, object, &local_0, 0u);
    return local_0;
}

// Fills the float array [first, end) with the float at *source; v0 = the final `first`.
GT_FUNCTION(0x08BEF068u, func_08BEF068, Void, (Game &game, Ptr<float> first, u32 end, Ptr<float> source)) {
    const float value = *source;
    if (end == first) return;
    do {
        *first = value;
        ++first;
    } while (end != first);
}

// Copies the float array [first, end) to `dest` when dest is non-null; v0 = dest + 4 * count, v1 = the source end read.
GT_FUNCTION(0x08BEF0BCu, func_08BEF0BC, Void, (Game &game, Ptr<Object_08BEF0BC> source, u32 end, Ptr<float> dest)) {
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

