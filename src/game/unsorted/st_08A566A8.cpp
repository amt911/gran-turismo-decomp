// Structured rewrites of functions from 08A566A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A566A8 {

using namespace gt::game::structured;

} // namespace st_08A566A8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A566A8;

// Calls the virtual at +0x13C of the object held at self+0x14 with (object, self, value); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Arguments: a0 = self, a1 = value.
GT_FUNCTION(0x08A566A8u, has_key, Word, (Game &game, Ptr<Object_08A54104_1> self, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A56358_result> object = self->object_ref;
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, 0x13Cu, {object, self, value}).v0;
}

// Calls the virtual at +0x12C of the object held at self+0x14 with (object, self, second); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Arguments: a0 = self, a1 = second.
GT_FUNCTION(0x08A56824u, set_record_value_2, Void, (Game &game, Ptr<Object_08A54104_1> self, u32 second)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A56358_result> object = self->object_ref;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A5623C_table> table = object->method_table;
        const u32 target = table->assign_method;
        frame.close();
        call_address(game, target, {object, self, second});
    }
}

// Calls the virtual at +0x154 of the object held at self+0x14 with (object, self); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Argument: a0 = self.
GT_FUNCTION(0x08A56974u, call_held_object_virtual_with_self, Void, (Game &game, Ptr<Object_08A56974> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A56974_object> object = self->f14;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A56974_table> table = object->method_table;
        const u32 target = table->target;
        frame.close();
        call_address(game, target, {object, self});
    }
}

// Calls the virtual at +0x150 of the object held at self+0x14 with (object, self, second); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Arguments: a0 = self, a1 = second.
GT_FUNCTION(0x08A569C4u, stRecord_forward_second_to_held_object, Word, (Game &game, Ptr<Object_08A54104_1> self, u32 second)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A56358_result> object = self->object_ref;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A5623C_table> table = object->method_table;
        const u32 target = table->f150;
        frame.close();
        low_word_before(game, table);
        return call_address(game, target, {object, self, second}).v0;
    }
}

// Asks the helper at *holder (checked with 0x08A5BB7C(0x08CAF778)) through its virtual +0x5C into a stack holder, passes
// it with 0x08A565C0(self, &slot, value) and releases it with 0x08A69D68(&slot). Arguments: a0 = self, object = holder, a2 = value.
GT_FUNCTION(0x08A56F08u, stRecord_set_member_by_value_key, Void, (Game &game, Ptr<Object_08A54104_1> self, Ptr<Object_08A56F08_1> object, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 helper = object->f0;
    if (helper == 0u) gt_core_null_object_check(game);
    call_virtual(game, helper, 0x5Cu, {address_of(local_0), helper});
    set_member(game, self, address_of(local_0), value);
    Symbol_release(game, &local_0);
}

// Installs vtable 0x08CD2100, calls the release hook at +0x14 on the pointer at +0x0C when both are set, calls 0x08A5BB5C(self)
// and tail-calls 0x08A5BC54(self, 0x18, 4). Argument: a0 = self.
GT_FUNCTION(0x08A57F78u, Class_08CD2100_destroy_and_free, Void, (Game &game, Ptr<Object_08A56018> self)) {
    {
        GT_FRAME(0x10u);
        const u32 release = self->handler;
        self->method_table = methods_08CD2100;
        if (release != 0u) {
            const Ptr<u8> pointer = self->fC;
            if (pointer != 0u) call_pointer(game, release, {pointer});
        }
        func_08A5BB5C(game, address_of(self->method_table));
        frame.close();
        free_memory(game, self);
    }
}

// Installs vtable 0x08CB7730, calls 0x08A5B9EC on self+0x18 and self+0x14 and 0x08A780B0 on self, then tail-calls
// 0x08A5BC54(self, 0x20, 4). Argument: a0 = self.
GT_FUNCTION(0x08A58054u, stRecord_destroy_and_free, Void, (Game &game, Ptr<Object_08A54104_1> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08A56CD8_table>(methods_of_stRecord);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->object_ref));
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
        frame.close();
        free_memory(game, self);
    }
}

// Calls self's virtual +0xD8; if count < limit, returns the word at self+0x1C plus count when set, else the word at +0xC
// of the object at self+0x18 (checked with 0x08A5BB7C(0x08CAF7A0)) plus count; otherwise 0. Arguments: a0 = self, a1 = count.
GT_FUNCTION(0x08A580A4u, stRecord_byte_address, Word, (Game &game, Ptr<Object_08A54104_1> self, u32 count)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        const u32 limit = call_virtual(game, self, 0xD8u, {self}).v0;
        if (count < limit) {
            const u32 slot = self->f1C;
            if (slot != 0u) {
                result = slot + count;
            } else {
                const Ptr<Object_08A54104_owner> object = self->data_buffer;
                if (object == 0u) gt_core_null_object_check(game);
                result = object->base_address + count;
            }
        }
    }
    return result;
}

// Assigns the holder *source to destination when they differ (0x08A5BAD8(destination, *source)); returns destination.
// Arguments: a0 = destination, a1 = source.
GT_FUNCTION(0x08A5BB2Cu, assign_holder_3, Word, (Game &game, u32 destination, Ptr<Object_08A5BB2C_1> source)) {
    {
        GT_FRAME(0x10u);
        if (destination != source) gt_core_holder_reset(game, destination, source->f0);
    }
    return destination;
}

// Stores the word argument into the slot returned by 0x08A5CB28(); returns the slot. Argument: a0 = value.
GT_FUNCTION(0x08A5CC60u, set_thread_object_word, Word, (Game &game, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A5CC60_result> slot = get_current_thread_object(game);
    slot->f0 = value;
    return slot;
}

} // namespace gt::game

