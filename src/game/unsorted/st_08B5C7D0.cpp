// Structured rewrites of functions from 08B5C7D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards a0 and t1 to 0x08C7464C and returns a0.
GT_FUNCTION(0x08B608A0u, func_08B608A0, Word, (Game &game, u32 value, u32, u32, u32, u32, u32 a5)) {
    GT_FRAME(0x10u);
    func_08C7464C(game, value, a5);
    return value;
}

// Stores the vtable 0x08CDB800 at [self], calls virtual slot +4 of the object at self+8 when set, calls 0x08B5C280(self)
// and tail-calls 0x08B64654(self).
GT_FUNCTION(0x08B60AF8u, func_08B60AF8, Void, (Game &game, Ptr<Object_08B60A94> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C5905C> inner = self->f8;
        self->f0 = methods_08CDB800;
        if (inner != 0u) call_virtual(game, inner, 4u, {inner});
        func_08B5C280(game, address_of(self->f0));
    }
    func_08B64654(game, self);
}

// Same as 08B60AF8 with the vtable 0x08CDB838.
GT_FUNCTION(0x08B60C2Cu, func_08B60C2C, Void, (Game &game, Ptr<Object_08B60910> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C58EBC> inner = self->f8;
        self->f0 = methods_08CDB838;
        if (inner != 0u) call_virtual(game, inner, 4u, {inner});
        func_08B5C280(game, address_of(self->f0));
    }
    func_08B64654(game, self);
}

// Same as 08B60AF8 with the vtable 0x08CDB798.
GT_FUNCTION(0x08B60FA4u, func_08B60FA4, Void, (Game &game, Ptr<Object_08B60F40> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C595BC> inner = self->f8;
        self->f0 = methods_08CDB798;
        if (inner != 0u) call_virtual(game, inner, 4u, {inner});
        func_08B5C280(game, address_of(self->f0));
    }
    func_08B64654(game, self);
}

// (a0, a1, a2 = count, a3, t0): when count is non-zero, 0x08B61484(0x08B61664(a0), a1, count) is the answer if it differs
// from count; otherwise 0x08B61484(0x08B61664(a0), a3, t0) is added to the total.
GT_FUNCTION(0x08B617E4u, func_08B617E4, Word, (Game &game, Ptr<Object_08B61528> a0, Ptr<Object_0880D054_2> a1, u32 a2, Ptr<u8> a3, u32 a4)) {
    const Ptr<Object_08B61528> target = a0;
    const Ptr<Object_0880D054_2> first_pointer = a1;
    const u32 count = a2;
    const Ptr<u8> second_pointer = a3;
    const u32 second_count = a4;
    GT_FRAME(0x20u);
    u32 total = 0u;
    if (count != 0u) {
        const u32 stream = func_08B61664(game, pointer_cast<Object_08B61664>(target));
        total = func_08B61484(game, stream, first_pointer, count);
        if (total != count) {
            return total;
        }
    }
    const u32 stream = func_08B61664(game, pointer_cast<Object_08B61664>(target));
    total += func_08B61484(game, stream, second_pointer, second_count);
    return total;
}

} // namespace gt::game
