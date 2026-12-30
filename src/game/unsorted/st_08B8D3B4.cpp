// Structured rewrites of functions from 08B8D3B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/types/08A5.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x08931C38(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8D3B4u, Class_08CBEBA8_delete_object, Void, (Game &game, Ptr<u32>, Ptr<Object_08838DA8> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        Class_08CC67A8_destroy(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088D435C(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8DB00u, Class_08CBEC08_delete_element_array_owner, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        destroy_element_array(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x08893CC0(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8DBFCu, Class_08CBEC38_destroy_and_delete_object, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        release_object_and_payload(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x08894028(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8DCF8u, Class_08CBED68_delete_handle_owner, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        release_handle_2(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088D5CF0(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8DDF4u, Class_08CBED98_delete_owned_object_holder, Void, (Game &game, Ptr<Object_08B8DDF4>, Ptr<Object_08861CB0_1> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        release_owned_object(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088978B4(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8DEF0u, Class_08CBEDC8_delete_held_object_holder, Void, (Game &game, Ptr<u32>, Ptr<Object_08866510_4> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        release_held_object_2(game, object);
    }
    operator_delete(game, object);
}

// Stores vtable 0x08CBEDF8 at [self], calls the virtual at slot +4 of the child at self+0x38 when non-null, then
// stores 0x08CB7440 at [self] and tail-calls 0x08A7D4E4(self).
GT_FUNCTION(0x08B8E080u, stObject_destroy, Word, (Game &game, Ptr<stObject> self)) {
    {
        GT_FRAME(0x10u);
        const u32 child = self->child;
        self->method_table = methods_of_stObject;
        if (child != 0u) call_virtual(game, child, 4u, {child});
        self->method_table = methods_of_stType;
    }
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088A7548(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8E160u, Class_08CBF2D8_delete_info_and_object, Void, (Game &game, Ptr<Object_08B859C4_1>, Ptr<Object_0881AFA0_1> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        release_info_and_object(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088A5160(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8E25Cu, Class_08CBF308_delete_object, Void, (Game &game, Ptr<u32>, Ptr<Object_088A3654> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        Class_08CC29A8_destroy(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x0890AFC0(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8E67Cu, Class_08CBF338_delete_held_object_holder, Void, (Game &game, Ptr<u32>, Ptr<Object_0890AFC0> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        release_holder_via_vtable(game, object);
    }
    operator_delete(game, object);
}

} // namespace gt::game
