// Structured rewrites of functions from 08C01EDC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills [dest, end) with the signed byte at *source; dest is a0, end a1, source a2. v0 ends as the last dest + 1 (or dest when empty).
GT_FUNCTION(0x08C01EDCu, fill_byte_range_2, Void, (Game &game, Ptr<u8> dest, u32 end, Ptr<s8> source)) {
    const u32 value = static_cast<u32>(*source);
    if (end == dest) return;
    Ptr<u8> cursor = dest;
    do {
        *cursor = value;
        ++cursor;
    } while (end != cursor);
}

// Copies the word at src+0x10 into the sub-object at self+0x1C0 after 0x089641C4(sub) when the two differ; self is the outer object.
GT_FUNCTION(0x08C0810Cu, mImageFace_set_tex_env_color, Void, (Game &game, Ptr<Object_08C0810C> self, Ptr<Object_08C0810C_1> src)) {
    const Ptr<Object_08C0810C_sub> sub = address_of(self->tex_env_color);
    GT_FRAME(0x10u);
    if (src != sub) {
        Vector4_assign(game, sub, src);
        sub->f10 = src->f10;
    }
}

// Tail-calls 0x08A0AE60 with self = object + 0x20 and a1 = 0.
GT_FUNCTION(0x08C10128u, mColorObject_normalize, Float, (Game &game, u32 self)) {
    return compute_color_sort_key(game, self + 0x20u);
}

// If a1 (object) is non-null, calls 0x08A1B380(object) and then tail-calls 0x08B64654(object); a0 is set to it either way.
GT_FUNCTION(0x08C190A0u, Class_08CD0D58_delete_object, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_08A1B380(game, object);
    }
    operator_delete(game, object);
}

// Tail-calls 0x08B64654(a1) when a1 is non-null; a0 is set to a1 either way.
GT_FUNCTION(0x08C1919Cu, func_08C1919C, Void, (Game &game, Ptr<Object_08C1919C>, u32 object)) {
    if (object == 0u) return;
    operator_delete(game, object);
}

// If a1 (object) is non-null, calls 0x08ACB500(object) and then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08C1926Cu, Class_08CD0DB8_shut_down_and_delete, Void, (Game &game, Ptr<Object_08C1926C>, Ptr<Object_08A1CB1C> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        shut_down_and_release_handle(game, object);
    }
    operator_delete(game, object);
}

// If a1 (object) is non-null, calls 0x08A24B9C(object) and then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08C19BA8u, Class_08CD0DE8_destroy_and_delete, Void, (Game &game, Ptr<u32>, Ptr<Object_08A237A8> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        destroy_sound_buffer_and_members(game, object);
    }
    operator_delete(game, object);
}

// Allocates a 0x14-byte object with 0x08B62344 and builds it with 0x08C19CEC(object, source->+0xC, 0); returns the object in v0.
GT_FUNCTION(0x08C19D2Cu, Class_08CD0E18_create_from_member_with_zero, Word, (Game &game, Ptr<Object_08C19C20> source)) {
    GT_FRAME(0x10u);
    const u32 member = source->member;
    const Ptr<Object_08C19CEC> object = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CD0E30_construct(game, object, member, 0u);
    return object;
}

// If a1 (object) is non-null, calls 0x08B09290(object) and then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08C1A8ACu, Class_08CD1E00_delete_object, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_08B09290(game);
    }
    operator_delete(game, object);
}

// If a1 (object) is non-null, calls 0x08B0B0FC(object) and then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08C1B6D0u, Class_08CD1E80_destroy_and_delete_object, Void, (Game &game, Ptr<Object_08C1B6D0>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_08B0B0FC(game);
    }
    operator_delete(game, object);
}

} // namespace gt::game
