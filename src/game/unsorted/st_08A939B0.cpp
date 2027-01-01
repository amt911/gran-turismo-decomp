// Structured rewrites of functions from 08A939B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Dispatches the virtual at +0x11C of self's vtable with (self, other), then sets the member
// at self+0x1C to other's pointer with 0x08A5BAD8 when it differs, marks +0x14 = 0 and +0x18 = 1.
GT_FUNCTION(0x08A93CC8u, attach_source, Word, (Game &game, Ptr<hByteStream> self, Ptr<Object_08A93CC8_1> other)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    call_slot(game, self, 0x11Cu, {self, other});
    const Ptr<u32> member = address_of(self->holder);
    if (member != other) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(member), other->f0);
    self->f14 = 0u;
    self->mode = 1u;
    return 1u;
}

// Runs the base constructor 0x08A76ACC(self, value), stores the low byte of value at
// self+0x14, sets the vtable at self to 0x08CD21A8; returns the vtable address.
GT_FUNCTION(0x08A95A6Cu, hByte_construct_2, Word, (Game &game, Ptr<hByte> self, u32 value)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->f14 = value;
    self->method_table = pointer_cast<Object_08A95A6C_0>(methods_of_hByte);
    return methods_of_hByte;
}

// Reads the signed byte at self+0x14, increments it in place, builds an integer holder on the
// stack with 0x08A85B1C(holder, count), copies it into `out` with 0x08A5BAD8 unless `out` is
// the holder, and destroys the holder with 0x08A5B9EC.
GT_FUNCTION(0x08A96B50u, increment_signed_byte_postfix, Word, (Game &game, Ptr<Object_08A96B50> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 count = static_cast<u32>(self->f14);
    self->f14 = count + 1u;
    adhoc_new_integer_object(game, address_of(local_0), count);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Calls the callback stored at self+0x14 with the four arguments if it is set; tail call.
GT_FUNCTION(0x08A9718Cu, Class_08CD45C8_invoke_callback_with_four_args, Void, (Game &game, Ptr<Object_08A9718C> self, u32 first, u32 second, u32 third, u32 fourth)) {
    const u32 callback = self->callback;
    if (callback != 0u) call_address(game, callback, {first, second, third, fourth});
}

// Calls the callback stored at self+0x14 with the three arguments if it is set; tail call.
GT_FUNCTION(0x08A97260u, Class_08CD4658_invoke_callback_with_three_args, Void, (Game &game, Ptr<Object_089382B0_1> self, u32 first, u32 second, u32 third)) {
    const u32 callback = self->callback;
    if (callback != 0u) call_address(game, callback, {first, second, third});
}

// Runs the base constructor 0x08A76ACC(self, value), stores the low byte of value at
// self+0x14, sets the vtable at self to 0x08CBCC00; returns the vtable address.
GT_FUNCTION(0x08A9737Cu, hBool_construct, Word, (Game &game, Ptr<hBool> self, u32 value)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->f14 = value;
    self->method_table = pointer_cast<Object_08A9737C_0>(methods_of_hBool);
    return methods_of_hBool;
}

// Calls 0x08A5D5A0(self, a1), then sets the vtable at self to 0x08CD4730; returns the vtable address.
GT_FUNCTION(0x08A98250u, Class_08CD4730_construct_2, Word, (Game &game, Ptr<u32> self, u32 a1)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(self), a1);
    *self = methods_08CD4730;
    return methods_08CD4730;
}

// Container (a0) and an object (object) holding a range at +0x14: an empty range builds an empty
// value with 0x08A76AA0(container); otherwise builds the last element with 0x08A76ABC(temp, end-4),
// steps the range end back, drops it with 0x08A5B9EC, assigns it with 0x08A76ABC(container, temp)
// and drops the temporary. Returns the container.
GT_FUNCTION(0x08A983F0u, pop_back_3, Void, (Game &game, u32 self, Ptr<Object_08A983F0_1> object)) {
    const Ptr<Object_08A983F0_range> range = address_of(object->f14);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    if (range->f0 == range->f4) {
        Holder_make_empty(game, self);
    } else {
        Holder_copy_3(game, address_of(local_0), range->f4 - 4u);
        const Ptr<u32> last = range->f4 - 4u;
        range->f4 = last;
        gt_core_holder_destroy(game, last);
        Holder_copy_3(game, self, &local_0);
        gt_core_holder_destroy(game, &local_0);
    }
}

// Builds a slot with 0x08A76AAC(&slot, value) on the stack, calls 0x08AA7464(self, last, &slot), drops the slot with 0x08A5B9EC and returns self.
GT_FUNCTION(0x08A984F8u, hArray_pack, Word, (Game &game, u32 self, u32 value, Ptr<Object_08A984F8_2> last)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    GT_LOCAL(Object_08AA7464_2, slot, 4u);
    local_0 = value;
    Holder_copy_2(game, address_of(slot), address_of(local_0));
    pack_values_by_format(game, self, last, &slot);
    gt_core_holder_destroy(game, &slot.holder);
    return self;
}

// Installs the vtable 0x08CB7108, prepares the vector at self+0x14 with 0x08B856B0(base, size, sp),
// releases its buffer with 0x08A5BC54(base, byte size, 4) when the base is nonzero, then 0x08A780B0(self).
GT_FUNCTION(0x08A9893Cu, hArray_destroy, Word, (Game &game, Ptr<hArray> self)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const Ptr<Object_089E8408_current> range = address_of(self->elements);
    self->method_table = pointer_cast<Object_08A9997C_inner>(methods_of_hArray);
    destroy_holder_range(game, range->f0[0u], range->f0[1u], frame.at(0u));
    const Ptr<u32> base = self->elements.f0[0u];
    if (base != 0u) free_memory(game, base);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Installs the vtable 0x08CB7108, prepares the vector at self+0x14 with 0x08B856B0(base, size, sp),
// releases its buffer with 0x08A5BC54(base, byte size, 4) when the base is nonzero, then 0x08A780B0(self).
GT_FUNCTION(0x08A989B4u, hArray_destroy_2, Word, (Game &game, Ptr<hArray> self)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const Ptr<Object_089E8408_current> range = address_of(self->elements);
    self->method_table = pointer_cast<Object_08A9997C_inner>(methods_of_hArray);
    destroy_holder_range(game, range->f0[0u], range->f0[1u], frame.at(0u));
    const Ptr<u32> base = self->elements.f0[0u];
    if (base != 0u) free_memory(game, base);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

} // namespace gt::game
