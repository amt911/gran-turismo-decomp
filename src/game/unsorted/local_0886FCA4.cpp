// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 release_holder(Game &game, u32 holder, u32 value) {
    return call_pointer(game, word(game, word(game, holder)), {holder, value}).v0;
}

// clamp_step (also in batch 63): `limits` holds the bounds (+8 lower, +12 upper) and the words +0 / +4 added to the value; *p becomes 0 for a zero
// *p, else *p + (word +0 or +4 chosen by comparing *p, unsigned, with the bounds); the result is v0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): *p != 0 with the upper bound +12 equal to 0 (the word +4 nonzero: the lower
// bound +8 is loaded in the delay slot of the bne and the compares go on as with +12 set; the word +4 zero: *p = word +0 + *p, v0 the same, the lw / addu sitting in the
// j's delay slot) and a lower bound at or above the upper one (sltu of *p with the lower bound, then word +4 when it holds, else word +0), as for clamp_element_flag_relocation of batch 63.
void clamp_step_void(Game &game, u32 limits, u32 p) {
    const u32 x = word(game, p);
    u32 result = 0u;
    if (x != 0u) {
        const u32 upper = word(game, limits + 12u);
        u32 lower = 0u;
        bool bounded = true;
        if (upper != 0u) {
            lower = word(game, limits + 8u);
        } else if (word(game, limits + 4u) != 0u) {
            lower = word(game, limits + 8u);
        } else {
            bounded = false;
            result = word(game, limits) + x;
        }
        if (bounded) {
            u32 base;
            if (lower < upper) base = x < upper ? word(game, limits) : word(game, limits + 4u);
            else base = x < lower ? word(game, limits + 4u) : word(game, limits);
            result = base + x;
        }
    }
    put(game, p, result);
}

} // namespace

// Class_08CBF868_destroy / Class_08CBF9A0_destroy (value at this + 0xC, holder at this + 0x10) and Class_08CBFDA8_destroy / Class_08CBFE88_destroy (value at this + 4, holder at this + 8): see release_and_reset.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null holder (no call, the words stay; the final table store and v0 are the same); a set holder is taken.
GT_FUNCTION(0x0886FCA4u, Class_08CBF868_destroy, Word, (Game &game, Ptr<Object_0886F85C> self)) {
    self->method_table = methods_08CBF868;
    const u32 holder = self->holder;
    if (holder != 0u) {
        {
            GT_FRAME(0x10u);
            (void)release_holder(game, holder, self->fC);
        }
        self->fC = 0u;
        self->holder = 0u;
    }
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x0887172Cu, Class_08CBF9A0_destroy, Word, (Game &game, Ptr<Object_08871338> self)) {
    self->method_table = methods_08CBF9A0;
    const Ptr<u32> holder = self->shared_object;
    if (holder != 0u) {
        {
            GT_FRAME(0x10u);
            (void)release_holder(game, holder, self->bound_holder);
        }
        self->bound_holder = 0u;
        self->shared_object = 0u;
    }
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x0887AD7Cu, Class_08CBFDA8_destroy, Word, (Game &game, Ptr<Object_08869D28_1> self)) {
    self->method_table = methods_08CBFDA8;
    const Ptr<u32> holder = self->child;
    if (holder != 0u) {
        {
            GT_FRAME(0x10u);
            (void)release_holder(game, holder, self->entry_store);
        }
        self->entry_store = 0u;
        self->child = 0u;
    }
    self->method_table = methods_08CBFDE8;
    return methods_08CBFDE8;
}

GT_FUNCTION(0x0887C644u, Class_08CBFE88_destroy, Word, (Game &game, Ptr<Object_0887C4B4> self)) {
    self->method_table = methods_08CBFE88;
    const Ptr<u32> holder = self->instance;
    if (holder != 0u) {
        {
            GT_FRAME(0x10u);
            (void)release_holder(game, holder, self->f4);
        }
        self->f4 = 0u;
        self->instance = 0u;
    }
    self->method_table = methods_08CBFEB0;
    return methods_08CBFEB0;
}

// release_holder_via_vtable(this): when the holder this[1] is set, vtable[0](holder, this[0]) and both words cleared. v0 = the call's result (untouched without a holder).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null holder (the beqz skips the call and both clears; v0 untouched).
GT_FUNCTION(0x0890AFC0u, release_holder_via_vtable, Void, (Game &game, Ptr<Object_0890AFC0> self)) {
    const Ptr<u32> holder = self->holder;
    if (holder == 0u) return;
    {
        GT_FRAME(0x10u);
        (void)(release_holder(game, holder, self->f0));
    }
    self->f0 = 0u;
    self->holder = 0u;
}

// destroy_object_and_release_holder(this): func_08B1A3F4(this + 0x368); then, for a set holder this[0x364 / 4], vtable[0](holder, this[0x360 / 4]) and both words cleared; tail call of Class_08CD7B80_destroy(this + 0x248).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a set holder (the routes see only a null one: the virtual call vtable[0](holder, this[0x360 / 4]) and the two clears are checked against the asm only).
GT_FUNCTION(0x08AD0700u, destroy_object_and_release_holder, Void, (Game &game, Ptr<Object_08AD0700> self)) {
    {
        GT_FRAME(0x10u);
        func_08B1A3F4(game, self + 0x368u);
        const u32 holder = self->archive_data.archive_data.file_request.f4;
        if (holder != 0u) {
            (void)(release_holder(game, holder, self->archive_data.archive_data.file_request.method_table));
            self->archive_data.archive_data.file_request.f4 = 0u;
            self->archive_data.archive_data.file_request.method_table = 0u;
        }
    }
    Class_08CD7B80_destroy(game, address_of(self->archive_data));
}

// Class_08CC56D8_release_holder_and_delete(a0, this): nothing when this is null; else (for a set holder this[1]) vtable[0](holder, this[0]) and both words cleared, then operator delete(this) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null this (returns, v0 untouched), a null holder (the call and both clears are skipped, then operator delete(this)); the routes always pass a set holder.
GT_FUNCTION(0x08BDAF18u, Class_08CC56D8_release_holder_and_delete, Void, (Game &game, u32, Ptr<Object_08BDAF18_1> self)) {
    if (self == 0u) return;
    const u32 holder = self->holder;
    if (holder != 0u) {
        {
            GT_FRAME(0x10u);
            (void)(release_holder(game, holder, self->f0));
        }
        self->holder = 0u;
        self->f0 = 0u;
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C4100Cu, func_08C4100C, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C41074u, func_08C41074, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C411D4u, func_08C411D4, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C41444u, func_08C41444, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C4199Cu, clamp_step_for_mesh_relocation, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

} // namespace gt::game
