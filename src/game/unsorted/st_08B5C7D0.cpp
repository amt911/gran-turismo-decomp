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
GT_FUNCTION(0x08B608A0u, Messages_do_get, Word, (Game &game, u32 value, u32, u32, u32, u32, u32 source)) {
    GT_FRAME(0x10u);
    share_counted_buffer_3(game, value, source);
    return value;
}

// Stores the vtable 0x08CDB800 at [self], calls virtual slot +4 of the object at self+8 when set, calls 0x08B5C280(self)
// and tail-calls 0x08B64654(self).
GT_FUNCTION(0x08B60AF8u, MoneypunctInternational_destroy_and_free, Void, (Game &game, Ptr<Object_08B60A94> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C5905C> inner = self->inner;
        self->method_table = methods_08CDB800;
        if (inner != 0u) call_virtual(game, inner, 4u, {inner});
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// Same as 08B60AF8 with the vtable 0x08CDB838.
GT_FUNCTION(0x08B60C2Cu, Moneypunct_destroy_and_free, Void, (Game &game, Ptr<Object_08B60910> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C58EBC> inner = self->money_punctuation;
        self->method_table = methods_08CDB838;
        if (inner != 0u) call_virtual(game, inner, 4u, {inner});
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// Same as 08B60AF8 with the vtable 0x08CDB798.
GT_FUNCTION(0x08B60FA4u, Numpunct_destroy_and_free, Void, (Game &game, Ptr<Object_08B60F40> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C595BC> inner = self->inner;
        self->method_table = methods_08CDB798;
        if (inner != 0u) call_virtual(game, inner, 4u, {inner});
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// When `first_count` is not zero, what 0x08B61484 answers for the first data on the stream of `self` is returned if it differs
// from `first_count`; otherwise what it answers for the second data is added to the total.
GT_FUNCTION(0x08B617E4u, write_two_buffers, Word, (Game &game, Ptr<Object_08B61528> self, Ptr<Object_0880D054_2> first_data, u32 first_count, Ptr<u8> second_data, u32 second_count)) {
    GT_FRAME(0x20u);
    u32 total = 0u;
    if (first_count != 0u) {
        const u32 stream = func_08B61664(game, pointer_cast<Object_08B61664>(self));
        total = write_all_bytes(game, stream, first_data, first_count);
        if (total != first_count) {
            return total;
        }
    }
    const u32 stream = func_08B61664(game, pointer_cast<Object_08B61664>(self));
    total += write_all_bytes(game, stream, second_data, second_count);
    return total;
}

} // namespace gt::game
