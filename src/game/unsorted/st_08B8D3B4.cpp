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
GT_FUNCTION(0x08B8D3B4u, func_08B8D3B4, Void, (Game &game, Ptr<u32>, Ptr<Object_08838DA8> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        Class_08CC67A8_destroy(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088D435C(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8DB00u, func_08B8DB00, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_088D435C(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x08893CC0(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8DBFCu, func_08B8DBFC, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_08893CC0(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x08894028(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8DCF8u, func_08B8DCF8, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_08894028(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088D5CF0(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8DDF4u, func_08B8DDF4, Void, (Game &game, Ptr<Object_08B8DDF4>, Ptr<Object_08861CB0_1> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_088D5CF0(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088978B4(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8DEF0u, func_08B8DEF0, Void, (Game &game, Ptr<u32>, Ptr<Object_08866510_4> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_088978B4(game, object);
    }
    operator_delete(game, object);
}

// Stores vtable 0x08CBEDF8 at [self], calls the virtual at slot +4 of the child at self+0x38 when non-null, then
// stores 0x08CB7440 at [self] and tail-calls 0x08A7D4E4(self).
GT_FUNCTION(0x08B8E080u, stObject_destroy, Word, (Game &game, Ptr<stObject> self)) {
    {
        GT_FRAME(0x10u);
        const u32 child = self->f38;
        self->f0 = methods_08CBEDF8;
        if (child != 0u) call_virtual(game, child, 4u, {child});
        self->f0 = methods_08CB7440;
    }
    return func_08A7D4E4(game, pointer_cast<hModule>(self));
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088A7548(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8E160u, func_08B8E160, Void, (Game &game, Ptr<Object_08B859C4_1>, Ptr<Object_0881AFA0_1> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_088A7548(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088A5160(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8E25Cu, func_08B8E25C, Void, (Game &game, Ptr<u32>, Ptr<Object_088A3654> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        Class_08CC29A8_destroy(game, object);
    }
    operator_delete(game, object);
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x0890AFC0(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
GT_FUNCTION(0x08B8E67Cu, func_08B8E67C, Void, (Game &game, Ptr<u32>, Ptr<Object_0890AFC0> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_0890AFC0(game, object);
    }
    operator_delete(game, object);
}

} // namespace gt::game
