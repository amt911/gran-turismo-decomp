// Structured rewrites of functions from 08A1E4B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/video_memory.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1E4B4 {

using namespace gt::game::structured;

namespace {

// Releases a reference-counted string (`data` points at its characters, the header is 0xC bytes before them). The shared empty
// string is left alone, with its address as v0, which the destructor that may follow can hand back.
static void release_string_581(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) {
        give(ctx, &g_empty_string_sentinel);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

// Common start of the destructors: sets the vtable, runs 0x08A23A2C and releases the helper at +0x18 (given the word at +0x14)
// through its first virtual function.
static void release_helper_581(Runtime &rt, AllegrexContext &ctx, u32 self) {
    put(rt, self, methods_of_mEngineSound);
    give(ctx, methods_of_mEngineSound);
    call(rt, ctx, 0x08A23A2Cu, {self});
    const u32 helper = word(rt, self + 0x18u);
    if (helper != 0u) {
        call_virtual(rt, ctx, helper, 0u, {helper, word(rt, self + 0x14u)});
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x14u, 0u);
    }
}

} // namespace

} // namespace st_08A1E4B4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A1E4B4;

// Splits a buffer (buffer, length, out head, out head size, out tail, out tail size) into two new copies; the word at +0x20 of
// the buffer, when set, is the head's length. Returns 0 when 0x08AF6CE8 refuses, else 1.
GT_FUNCTION(0x08A1EC18u, split_buffer_into_copies, Void,
            (Game &game, Ptr<Object_08A1EC18> buffer, u32 length, Ptr<Object_08A1EC18_2> head_out, Ptr<Object_08A1EC18_3> head_size_out, Ptr<Object_08A1EC18_4> tail_out, Ptr<Object_08A1EC18_5> tail_size_out)) {
    GT_FRAME(0x20u);
    head_out->f0 = 0u;
    head_size_out->f0 = 0u;
    tail_out->f0 = 0u;
    tail_size_out->f0 = 0u;
    if (has_3sxt_tag(game, pointer_cast<Object_08AF6CE8>(buffer)) == 0u) {
        return;
    }
    const u32 split = buffer->f20;
    const u32 tail_size = split != 0u ? length - split : 0u;
    const u32 head_size = length - tail_size;
    head_size_out->f0 = head_size;
    const Ptr<Object_0880D054_2> head = allocate_with_retry(game, head_size);
    head_out->f0 = head;
    gt_libc_memcpy(game, head, address_of(buffer->f0[0u]), head_size_out->f0);
    if (tail_size != 0u) {
        tail_out->f0 = render::take_video_memory(game, tail_size);
        tail_size_out->f0 = tail_size;
        gt_libc_memcpy(game, tail_out->f0, address_of(buffer->f0[head_size]), tail_size);
    }
}

// (unused, count, object slot): when count is positive, the object's virtual +0x30 chooses which of 0x08A4CD0C (non-zero) and
// 0x08A4CD14 (zero) is tail called.
GT_FUNCTION(0x08A1ED00u, MAX_LAPTIME1000_UseLogoFont, Void, (Game &game, u32, u32 count, Ptr<Object_08A1ED00_2> slot)) {
    u32 next = 0u;
    {
        GT_FRAME(0x10u);
        if (signed_of(count) <= 0) return;
        const u32 object = slot->f0;
        if (object == 0u) gt_core_null_object_check(game);
        next = call_virtual(game, object, 0x30u, {object, count, slot}).v0 != 0u ? 0x08A4CD0Cu : 0x08A4CD14u;
    }
    call_address(game, next, {});
}

// Detaches the object (+0x14) and count (+0x18) of `self`; with a count, calls the object's virtual +0x34 (with 0.0f) and then
// tail calls its virtual +0x38, both with (object, count).
GT_FUNCTION(0x08A20858u, detach_and_stop_playback, Void, (Game &game, Ptr<mStreamPlayer> self)) {
    Ptr<Object_08A20858_object> object = 0u;
    u32 count = 0u;
    u32 next = 0u;
    {
        GT_FRAME(0x10u);
        count = self->count;
        object = self->f14;
        self->count = 0u;
        self->f14 = 0u;
        if (count == 0u) return;
        call_virtual(game, object, 0x34u, {object, count}, {0.0f});
        next = object->f0->f38;
    }
    call_address(game, next, {object, count});
}

// (self, which, flag byte, two floats): first ends what self holds at +0x18 (virtuals +0x34 / +0x38 of the object at +0x14), then
// starts anew through virtual +0x2C, keeps its handle at +0x18 and returns whether there is one.
GT_FUNCTION(0x08A208CCu, start_playback, Word, (Game &game, Ptr<Object_08A208CC> self, u32 which, u32 flags_word, float first, float second)) {
    const u32 flags = flags_word & 0xFFu;
    GT_FRAME(0x30u);
    const u32 handle = self->handle;
    const u32 player = self->player;
    if (handle != 0u) {
        call_virtual(game, player, 0x34u, {player, handle}, {0.0f});
        call_virtual(game, player, 0x38u, {player, handle});
    } else if (player == 0u) {
        return 0u;
    }
    const u32 started = call_virtual(game, player, 0x2Cu, {player, which, flags, 0u}, {first, second, self->f1C}).v0;
    self->handle = started;
    return started != 0u ? 1u : 0u;
}

// Constructor of `self`: base 0x08A76ACC, its vtable, 1.0f at +0x1C and nothing held at +0x14 / +0x18.
GT_FUNCTION(0x08A2150Cu, mSoundEffect_construct_2, Word, (Game &game, Ptr<mSoundEffect> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->f1C = 1.0f;
    self->method_table = methods_of_mSoundEffect;
    self->second_sound = 0u;
    self->first_sound = 0u;
    return methods_of_mSoundEffect;
}

// (out, source): 0x08A76AB4 prepares `out` with the class at 0x08CF6ED8, then 0x08A2176C fills it from `source`.
GT_FUNCTION(0x08A21818u, mSoundEffect_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, out, &g_empty_holder);
    }
    mSoundEffect_take_or_empty(game, out, source);
}

// Static initialiser (mode 1, priority 0xFFFF): builds the table at 0x08CF64A8 with 0x08A92114 and runs 0x08B2095C on two more.
GT_FUNCTION(0x08A21EE4u, mSoundContext_enlist_class, Void, (Game &game, u32 mode, u32 priority)) {
    {
        GT_FRAME(0x10u);
        if (mode != 1u) {
            return;
        }
        if (priority != 0xFFFFu) return;
        ClassRecord_enlist(game, &g_sound_context_class_record, text_08CAAA50, 0x18u, 0x08A21E3Cu, 0x08A2310Cu, 0x08A21E60u);
        func_08B2095C(game, &g_m_sound_context_spu_effect_type_map, data_spu_effect_type_entries, 0xAu);
    }
    func_08B2095C(game, &g_m_sound_context_output_mode_map, data_sound_output_mode_entries, 8u);
}

// Destructor of `self`: releases its helper, then tail calls the base destructor 0x08A780B0.
GT_FUNCTION(0x08A23E9Cu, release_helper_and_destroy, Word, (Game &game, Ptr<Object_0881C378> self)) {
    {
        GT_FRAME(0x10u);
        release_helper_581(game.rt, game.ctx, self);
    }
    return SlotObject_destroy(game, self);
}

// Destructor of `self` (same code as 0x08A23E9C): releases its helper, then tail calls 0x08A780B0.
GT_FUNCTION(0x08A23F00u, mEngineSound_destroy, Word, (Game &game, Ptr<mEngineSound> self)) {
    {
        GT_FRAME(0x10u);
        release_helper_581(game.rt, game.ctx, self);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Deleting destructor of `self`: releases its helper, runs 0x08A780B0 and frees the 0x1C bytes through 0x08A5BC54.
GT_FUNCTION(0x08A23F64u, mEngineSound_destroy_and_free, Void, (Game &game, Ptr<mEngineSound> self)) {
    {
        GT_FRAME(0x10u);
        release_helper_581(game.rt, game.ctx, self);
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

} // namespace gt::game
