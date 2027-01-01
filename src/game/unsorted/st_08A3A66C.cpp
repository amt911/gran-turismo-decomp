// Structured rewrites of functions from 08A3A66C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A3A66C {

using namespace gt::game::structured;

namespace {

// Drops one reference to the counted text whose characters start at `text` (the shared empty text is never counted) and frees
// it through `slot` when that was the last one. v0 is the empty text's address when nothing is called.
static void release_text_365(Runtime &rt, AllegrexContext &ctx, u32 text, u32 slot) {
    const u32 header = text - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, slot});
}

} // namespace

} // namespace st_08A3A66C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A3A66C;

// When the object at self+0x14 exists: updates self, then starts it with the value at +0x20, ramped over the time at +0x28
// when that is above 0. The result is kept at +0x18.
GT_FUNCTION(0x08A3A66Cu, restart_with_stored_params, Void, (Game &game, Ptr<mMusic> self, u32 unit)) {
    GT_FRAME(0x10u);
    if (self->source == 0u) {
        return;
    }
    stop_playback_2(game, self, self->fade_time);
    const float time = self->fade_time;
    const Ptr<Object_08ABC92C> target = self->source;
    const u32 field_1C = self->f1C;
    const float value = self->f20;
    const u32 field_24 = self->f24;
    u32 handle;
    if (0.0f < time) {
        handle = forward_values_flag_and_floats(game, pointer_cast<Object_08ABC9D0>(target), unit, field_1C, field_24, time, value);
    } else {
        handle = forward_values_flag_and_scale(game, pointer_cast<Object_08ABC990>(target), unit, field_1C, field_24, value);
    }
    self->playback_handle = handle;
}

// Asks the member at self+0x18 (0x08ABC8B4) for a byte and returns it; 0 when there is no member.
GT_FUNCTION(0x08A3A788u, is_playing, Word, (Game &game, Ptr<Object_08A3A788> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ABC8B4> member = self->f18;
    u32 answer = 0u;
    if (member != 0u) {
        forward_three_values_to_object(game, member, frame.at(0u), 0u, 0u);
        answer = u8_at(game, frame.at(0u));
    }
    return answer;
}

// With a positive count (a2): the object of holder a1 (through 0x08A3A9D0) gets at +0x28 the float that the virtual +0x54
// of the object in holder a3 returns.
GT_FUNCTION(0x08A3AB70u, set_music_float_value, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_08A3AB70_3> value_holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    mMusic_holder_from(game, &local_0, source);
    const Ptr<Object_08A3AB70_record> record = local_0;
    if (record == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A3AB70_object> object = value_holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->method_table->f54;
    low_word_before(game, method);
    record->f28 = call_pointer(game, method, {object}).f0;
    gt_core_holder_destroy(game, &local_0);
}

// Calls 0x08A3A480 on the object of holder a1 with a scale: 3.0, or with a positive a2 the float that the virtual +0x54 of
// the object in holder a3 returns.
GT_FUNCTION(0x08A3AD70u, MMusic_fadeout, Word, (Game &game, u32, u32 source, s32 count, Ptr<Object_08A3AD70_3> value_holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    float scale = 3.0f;
    if (count > 0) {
        const Ptr<Object_08A3AD70_object> object = value_holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->method_table->f54;
        low_word_before(game, method);
        scale = call_pointer(game, method, {object}).f0;
    }
    mMusic_holder_from(game, &local_0, source);
    const Ptr<mMusic> record = local_0;
    if (record == 0u) gt_core_null_object_check(game);
    stop_playback_with_fade(game, record, scale);
    return gt_core_holder_destroy(game, &local_0);
}

// Destructor: sets the class vtable, runs 0x08A3A6FC, destroys the holders at +0x34 and +0x30 and goes on to 0x08A780B0.
GT_FUNCTION(0x08A3AEA4u, mMusic_destroy, Word, (Game &game, Ptr<mMusic> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mMusic;
        unload_source(game, self);
        gt_core_holder_destroy(game, self + 0x34u);
        gt_core_holder_destroy(game, address_of(self->core_holder));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// With a positive count (a2): passes to 0x08A3A7C8, on the object of holder a1, the float that the virtual +0x54 of the
// object in holder a3 returns.
GT_FUNCTION(0x08A3B4B4u, MMusic_setCurrentVolume, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_08A3B4B4_3> value_holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    mMusic_holder_from(game, &local_0, source);
    const Ptr<Object_08A3A7C8> record = local_0;
    if (record == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A3B4B4_object> object = value_holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->method_table->f54;
    low_word_before(game, method);
    const float value = call_pointer(game, method, {object}).f0;
    set_volume_3(game, record, value);
    gt_core_holder_destroy(game, &local_0);
}

// Makes a new 0x40-byte object (0x08A3CB7C constructs it), wraps it in a holder and stores that in holder a0.
GT_FUNCTION(0x08A3D0A4u, create_new_monitor, Word, (Game &game, u32 destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, created, 4u);
    const Ptr<Object_08A3CB7C> object = allocate_memory(game, 0x40u, 4u);
    mMonitor_construct(game, object);
    local_0 = object;
    Holder_copy(game, &created, address_of(local_0));
    if (destination != address_of(created)) gt_core_holder_reset(game, destination, created);
    return gt_core_holder_destroy(game, &created);
}

// With a positive count (a1): takes the text that the virtual +0xC of the object in holder a2 returns, hands it to
// 0x08B49814 with the object at 0x08D69524 and releases it.
GT_FUNCTION(0x08A3D588u, MLocale_setLanguage, Void, (Game &game, u32, s32 count, Ptr<Object_08A3D588_2> holder)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 text = frame.at(4u);
    call_virtual(game, object, 0xCu, {text, object});
    set_language_by_name(game, pointer_cast<Object_08B49814>(&g_language_setting), word(game, text));
    release_text_365(game.rt, game.ctx, word(game, text), frame.at(0u));
}

// With a positive count (a2): calls 0x08B0B154 on the member +0x14 of the object of holder a1 with the results of the
// virtuals +0xDC (argument 0) and +0xD8 of the object in holder a3.
GT_FUNCTION(0x08A3D940u, MGpb_beginDecrypt, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_08A3D940_3> value_holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    mGpb_holder_from(game, &local_0, source);
    const Ptr<Object_08A3D940_record> record = local_0;
    if (record == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08B0B154> target = record->target;
    gt_core_holder_destroy(game, &local_0);
    const u32 first = value_holder->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<u8> value_DC = call_virtual(game, first, 0xDCu, {first, 0u}).v0;
    const u32 second = value_holder->f0;
    if (second == 0u) gt_core_null_object_check(game);
    const u32 value_D8 = call_virtual(game, second, 0xD8u, {second}).v0;
    copy_into_new_buffer(game, target, value_DC, value_D8);
}

// Constructor (self, a1): builds the base, makes the 0x1C-byte member at +0x14, initialises once the static object at
// 0x08D77178 (guard byte 0x08D77170), stores its address at +0x18 and goes on to 0x08A3D710 with the member and a1.
GT_FUNCTION(0x08A3E7FCu, mGpb_construct_2, Void, (Game &game, Ptr<mGpb> self, u32 source)) {
    u32 member;
    {
        GT_FRAME(0x20u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_mGpb;
        const Ptr<Object_08A3D710> block = static_cast<u32>(operator_new(game, 0x1Cu));
        reset_08(game, pointer_cast<Object_08B0B06C>(block));
        self->inner.f0 = block;
        const s32 guard = s8_at(game, &g_m_gpb_is_ready);
        if (guard == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_m_gpb_is_ready))) != 0u) {
            g_m_gpb_methods = methods_08CD1E80;
            cxa_guard_release(game, &g_m_gpb_is_ready);
        }
        member = self->inner.f0;
        self->inner.method_table = pointer_cast<Object_08C1B6D0>(&g_m_gpb_methods);
    }
    func_08A3D710(game, member, source);
}

// Stores in holder a0 a new integer object made from what 0x08B21410 answers for a1+0x14 and the virtual +0x3C of the
// object in holder a2. Returns a0.
GT_FUNCTION(0x08A3F3CCu, mGameInputButton_get_item, Word, (Game &game, Ptr<mGameInputButton> result, Ptr<Object_08A3F3CC_1> source, Ptr<Object_08A3F3CC_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 key = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 value = is_bit_set_2(game, address_of(source->f14), key);
    adhoc_new_integer_object(game, address_of(local_0), value);
    Holder_copy_3(game, result, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return result;
}

// Destructor: sets the class vtable, releases the text at +0x108, runs 0x08A780B0 and frees the 0x10C bytes of the object.
GT_FUNCTION(0x08A40080u, mGamePort_destroy_and_free, Void, (Game &game, Ptr<mGamePort> self)) {
    GT_FRAME(0x20u);
    const u32 text = self->f108;
    self->method_table = methods_of_mGamePort;
    release_text_365(game.rt, game.ctx, text, frame.at(0u));
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

} // namespace gt::game
