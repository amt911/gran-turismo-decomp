// Structured rewrites of functions from 08A74CF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up the object 0x08A62AB8 returns (asserted non-null), builds the smart-pointer output at `out` from
// 0x08A64008(&temp, object, self + 0x14, a, b, c), then releases the temporaries. Arguments: self, out, a, b, c.
GT_FUNCTION(0x08A74CF4u, Class_08CD3A58_run_function_on_new_thread, Void, (Game &game, Ptr<Object_08A74974> self, u32 out, u32 a, u32 b, u32 c)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu},
                                        {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {31u, 0x2Cu}});
    hThread_new_object(game, &local_4);
    const Ptr<Object_08A61584> object = local_4;
    if (object == 0u) gt_core_null_object_check(game);
    run_function_to_completion(game, address_of(local_0), object, address_of(self->script_function), a, b, c);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &local_4);
}

// Queries the object's virtual +0x78 method: nonzero returns the global at 0x08CDF7CC, otherwise the virtual +0x90
// decides between the globals at 0x08CDF804 (zero) and 0x08CDF7C8 (nonzero). Argument: object.
GT_FUNCTION(0x08A76D00u, hObject_select_global_by_container_kind, Word, (Game &game, u32 object)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 first = call_virtual(game, object, 0x78u, {object}).v0;
    if (first != 0u) {
        return g_named_entry_kind_0d;
    }
    const u32 second = call_virtual(game, object, 0x90u, {object}).v0;
    return word(game, second == 0u ? (&g_named_entry_kind_15).address : (&g_named_entry_kind_0c).address);
}

// Looks up the object 0x08A774B0(self, &slot, key) finds and, when non-null, calls its virtual +0xCC(a, c, d); then
// releases the slot. Arguments: self, a, key, c, d.
GT_FUNCTION(0x08A77C54u, call_attribute_method, Void, (Game &game, u32 self, u32 a, u32 key, u32 c, u32 d)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu},
                                        {20u, 0x20u}, {31u, 0x24u}});
    Holder_make_empty(game, address_of(local_0));
    get_attribute_value(game, self, address_of(local_0), key);
    const u32 object = local_0;
    if (object != 0u) call_virtual(game, object, 0xCCu, {object, a, c, d});
    gt_core_holder_destroy(game, &local_0);
}

// Installs the vtable 0x08CD3C58, notifies 0x08C25BFC and frees the object at +0x10 if set, then tail-calls
// 0x08A5BB5C(self). Argument: self.
GT_FUNCTION(0x08A7810Cu, hObject_destroy, Word, (Game &game, Ptr<Object_0881C378> self)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const Ptr<Object_089BA6E8_2> object = self->f10;
        self->method_table = methods_of_hObject;
        if (object != 0u) {
            destroy_symbol_keyed_subtree(game, object, object->member_list.f4);
            free_memory(game, object);
        }
    }
    return func_08A5BB5C(game, address_of(self->method_table));
}

// Creates an integer object from the word at +4 of the owner held at *owner_slot (asserted non-null), stores it into
// `out` unless out is the temp slot, and destroys the temp. Arguments: out, owner_slot.
GT_FUNCTION(0x08A78B20u, hObject_rc_count, Word, (Game &game, u32 out, Ptr<Object_08A78B20_1> object)) {
    const Ptr<Object_08A78B20_owner> owner = object->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    if (owner == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, address_of(local_0), owner->f4);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// As 0x08A78B20, with the word at +8 of the owner held at *owner_slot passed to 0x08A85B1C. Arguments: out, owner_slot.
GT_FUNCTION(0x08A78B84u, hObject_weak_count, Word, (Game &game, u32 out, Ptr<Object_08A78B84_1> object)) {
    const Ptr<Object_08A78B84_owner> owner = object->owner;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    if (owner == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, address_of(local_0), owner->weak_count);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Wraps the object at *object_slot (asserted non-null) through 0x08A77444(&temp, object) into `destination` unless
// destination is the temp slot, then destroys the temp. Arguments: destination, object_slot.
GT_FUNCTION(0x08A78D20u, Object_getDeepCopy, Word, (Game &game, u32 destination, Ptr<Object_08A78D20_1> object_slot)) {
    const u32 object = object_slot->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    if (object == 0u) gt_core_null_object_check(game);
    clone_object(game, pointer_cast<Object_08A77444>(&local_0), object);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Calls 0x08A5CFB8(self, arg1), installs the vtable 0x08CD2758, copies arg2 into self+0x18 via 0x08A76ABC, then
// tail-calls 0x08A5D424(self + 0x1C, arg3). Arguments: self, arg1, arg2, arg3.
GT_FUNCTION(0x08A7B08Cu, hModuleVariable_construct, Void, (Game &game, Ptr<hModuleVariable> self, u32 arg1, Ptr<u32> arg2, u32 arg3)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        hVariable_construct(game, pointer_cast<hVariable>(self), arg1);
        self->method_table = methods_of_hModuleVariable;
        Holder_copy_3(game, self + 0x18u, arg2);
    }
    func_08A5D424(game, self + 0x1Cu, arg3);
}

} // namespace gt::game
