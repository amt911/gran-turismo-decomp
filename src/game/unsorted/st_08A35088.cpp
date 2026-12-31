// Structured rewrites of functions from 08A35088 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases the member at +0x1C of `self` (0x08A35088), asserts it is non-null, then tail-calls 0x08A3A66C(member, second).
GT_FUNCTION(0x08A350C4u, restart_music, Void, (Game &game, Ptr<mSound> self, u32 second)) {
    u32 member;
    {
        GT_FRAME(0x10u);
        stop_music_immediately(game, self);
        member = self->music;
        if (member == 0u) gt_core_null_object_check(game);
    }
    restart_with_stored_params(game, member, second);
}

// `self` (a0) has a member at +0x18 (asserted non-null): runs 0x08A3A73C(member, a1, 0) and then tail-calls
// 0x08A3A5BC(member, a2, a3, t0 & 0xFF) with the incoming f12 unchanged.
GT_FUNCTION(0x08A3523Cu, start_music_stream_with_params, Void, (Game &game, Ptr<Object_08A3523C> self, u32 first, u32 second, u32 third, Ptr<Object_08A3523C_4> a4, float scale)) {
    const u32 fourth = a4 & 0xFFu;
    u32 member;
    {
        GT_FRAME(0x30u);
        const Ptr<mMusic> target = self->music;
        if (target == 0u) gt_core_null_object_check(game);
        replace_source(game, target, first, 0u);
        member = self->music;
        if (member == 0u) gt_core_null_object_check(game);
    }
    start_playback_with_params(game, member, second, third, fourth, scale);
}

// Destructor of `self`: sets vtable 0x08CCE588, runs the base destructor 0x08A35114, releases the three holders at
// +0x1C, +0x18 and +0x14, then tail-calls 0x08A780B0(self).
GT_FUNCTION(0x08A357FCu, mSound_destroy_2, Word, (Game &game, Ptr<mSound> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mSound;
        stop_and_unload_music(game, self);
        gt_core_holder_destroy(game, self + 0x1Cu);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->f14));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Destructor of `self`, identical to 08A357FC: vtable 0x08CCE588, base destructor 0x08A35114, the holders at +0x1C,
// +0x18 and +0x14 released, then tail-call 0x08A780B0(self).
GT_FUNCTION(0x08A35848u, mSound_destroy, Word, (Game &game, Ptr<mSound> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mSound;
        stop_and_unload_music(game, self);
        gt_core_holder_destroy(game, self + 0x1Cu);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->f14));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// (holder, owner, left, right): looks up the entry for word(left)/word(right) in owner + 0x14 with 0x08B488BC and
// hands it (or word(right) when there is none) to 0x08B85EB8(holder, value, scratch); returns `holder`.
GT_FUNCTION(0x08A3713Cu, look_up_text, Void, (Game &game, u32 holder, Ptr<Object_08A3713C_1> owner, Ptr<Object_08A3713C_2> left, Ptr<Object_08A3713C_3> right)) {
    GT_FRAME(0x20u);
    const u32 entry = find_value_for_key(game, address_of(owner->lookup_table), left->left_key, right->f0);
    if (entry != 0u) {
        String_from_text(game, holder, entry, frame.at(0x1u));
    } else {
        String_from_text(game, holder, right->f0, frame.at(0u));
    }
}

// Constructor of `self`: 0x08A76ACC initialises the object, vtable 0x08CCB088 is set, 1.0f goes at +0x18 and -1.0f at
// +0x40, the remaining fields are cleared and the 32 words from +0x50 are zeroed. v0 ends at the last word written.
GT_FUNCTION(0x08A38A70u, mProgress_construct, Void, (Game &game, Ptr<mProgress> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mProgress;
    self->f18 = 1.0f;
    self->f14 = 0u;
    self->f1C = 0u;
    self->f20 = 0u;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    self->f38 = 0u;
    self->f3C = 0u;
    self->f48 = 0u;
    self->f4C = 0u;
    self->f40 = -1.0f;
    self->f30 = 0u;
    self->fD0 = 0u;
    self->fD4 = 0u;
    u32 field = self;
    for (u32 index = 0u; index < 0x20u; ++index) {
        put(game, field + 0x50u, 0u);
        field += 4u;
    }
}

// (out, key): 0x08A39AF0 fills the holder at `out` from `key`; the object's +0x124 mutex is locked (heap_lock), the
// three words at +0x18, +0x1C and +0x20 are cleared, the mutex is unlocked (heap_unlock) and the holder is destroyed.
GT_FUNCTION(0x08A39B70u, MPipe_clear, Word, (Game &game, u32, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mPipe_holder_from(game, &local_0, key);
    const Ptr<Object_08A39B70_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    gt_libc_page_heap_heap_lock(game, object + 0x124u);
    object->f1C = 0u;
    object->f18 = 0u;
    object->f20 = 0u;
    gt_libc_page_heap_heap_unlock(game, object + 0x124u);
    return gt_core_holder_destroy(game, &local_0);
}

// When `self` has a member at +0x14 and none at +0x18 yet: starts 0x08ABC990(member, - , word(+0x1C), float(+0x20),
// byte(+0x24)) and stores its result at +0x18, then clears the byte at +0x2C. Returns the member's word when it exists
// and the member at +0x18 already does, or the word at +0x18 left by the call; with no member at +0x14 v0 is left alone.
GT_FUNCTION(0x08A3A348u, start_named_playback, Void, (Game &game, Ptr<Object_08A3A348> self, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    const u32 member = self->owner;
    if (member == 0u) return;
    const u32 existing = self->existing_handle;
    if (existing != 0u) {
        return;
    }
    const u32 handle = forward_values_flag_and_scale(game, member, name, self->f1C, self->f24, self->scale);
    self->existing_handle = handle;
    self->f2C = 0u;
}

} // namespace gt::game
