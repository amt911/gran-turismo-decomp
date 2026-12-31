// Functions that share the helpers of this file.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 allocate(Game &game, u32 size) {
    return static_cast<u32>(operator_new(game, size));
}

void guarded_static(Game &game, u32 guard, u32 object, u32 vtable) {
    if (s8_at(game, guard) != 0) {
        return;
    }
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) {
        return;
    }
    put(game, object, vtable);
    cxa_guard_release(game, guard);
}

} // namespace

// The singleton with a zeroed word at +0x1C and no init call, then a tail call with this.
GT_FUNCTION(0x088944DCu, Class_08CC1DD8_construct_2, Word, (Game &game, Ptr<Object_088944DC> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088944DC_obj> obj = allocate(game, 0x24u);
        obj->f1C = 0u;
        self->f0 = obj;
        guarded_static(game, data_singleton_guard, &g_condition_handle, methods_08CC1DD8);
        self->condition_handle = &g_condition_handle;
    }
    return clear_block(game, pointer_cast<Object_0889406C>(self));
}

// Like the singletons, but the init gets this object + 0x82 and the result goes to a tail call with this.
GT_FUNCTION(0x088D667Cu, construct_with_default, Word, (Game &game, Ptr<Object_08861CB0_1> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088D5AA8_result> obj = allocate(game, 0x118u);
        func_088EF524(game, address_of(obj->f82));
        self->inner = obj;
        guarded_static(game, &g_race_parameter_block_is_ready, &g_race_parameter_block, methods_08CC36F8);
        self->owner = pointer_cast<Object_08BB8500>(&g_race_parameter_block);
    }
    return set_default_2(game, self);
}

GT_FUNCTION(0x088EF110u, create_listener_and_entries_2, Word, (Game &game, Ptr<Object_088EEF20> self)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08BB86E4> obj = allocate(game, 0x3Cu);
        Class_08CD79E0_construct(game, pointer_cast<Object_088A10B4>(obj));
        obj->method_table = methods_08CC3A20;
        obj->owner = self;
        self->method_table = obj;
        const Ptr<Object_088EEF20_block> arr = static_cast<u32>(operator_new_array(game, 0x240u));
        Ptr<Object_088EEF20_block> slot = arr;
        for (u32 i = 0; i < 4u; ++i) {
            slot->f0 = 0u;
            slot->f88 = 0u;
            gt_libc_memset(game, address_of(slot->f48), 0u, 0x40u);
            ++slot;
        }
        self->block = arr;
    }
    return LightMutex_create(game, address_of(self->mutex));
}

} // namespace gt::game
