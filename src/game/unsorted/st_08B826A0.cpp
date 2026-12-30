// Structured rewrites of functions from 08B826A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Deleting destructor of `object`: installs the vtable 0x08CB6FE0, releases the 26 pointers object+0xA0..+0x3C and the one at
// +0x38 with 0x08A5B930 when non-zero, calls 0x08A7D4E4(object), then tail-calls 0x08A5BC54(object, 0xA4, 4).
GT_FUNCTION(0x08B85D54u, hClass_destroy_and_free, Void, (Game &game, Ptr<Object_089675A0> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_of_hClass;
        if (object + 0x3Cu != 0u && object + 0x3Cu != object + 0xA4u) {
            for (u32 i = 0u, cursor = object + 0xA0u; i < 0x1Au; ++i, cursor -= 4u) {
                const u32 pointer = word(game, cursor);
                if (pointer != 0u) gt_core_object_release_weak(game, pointer);
            }
        }
        const Ptr<Object_08808D54> last = word(game, object + 0x38u);
        if (last != 0u) gt_core_object_release_weak(game, last);
        hModule_destroy_2(game, pointer_cast<hModule>(object));
    }
    free_memory(game, object);
}

// Resizes the string embedded at self+0x14 to `size` with fill byte 0 (tail call to 0x08B86674).
GT_FUNCTION(0x08B866FCu, hString_resize, Word, (Game &game, Ptr<hString> self, u32 size)) {
    return resize_byte_string_fill(game, address_of(self->string_data), size, 0u);
}

// Calls virtual slot 0x160 of the object at holder+0x14 (checking it with 0x08A5BB7C(0x08C97DC4)).
GT_FUNCTION(0x08B86CECu, stRecord_has_elements, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    const Ptr<Object_08A56358_result> object = self->object_ref;
    GT_FRAME(0x10u);
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, 0x160u, {object}).v0;
}

// Calls virtual slot 0x164 of the object at holder+0x14 (checking it with 0x08A5BB7C(0x08C97DC4)).
GT_FUNCTION(0x08B86D30u, stRecord_has_keys, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    const Ptr<Object_08A56358_result> object = self->object_ref;
    GT_FRAME(0x10u);
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, 0x164u, {object}).v0;
}

} // namespace gt::game
