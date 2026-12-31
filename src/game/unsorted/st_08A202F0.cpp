// Structured rewrites of functions from 08A202F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08AC.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A202F0 {

using namespace gt::game::structured;

namespace {

// Stores the shared pointer built in `holder` into `target` (unless they are the same one), then destroys `holder`.
static void move_holder_359(Runtime &rt, AllegrexContext &ctx, u32 target, u32 holder) {
    if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Drops one reference of the counted string whose characters start at `data`; the shared empty string is left alone.
static void release_text_359(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// The characters of the string in `cell`; 0x08B88FF8 runs on the cell first when its reference count is not negative.
static u32 text_data_359(Runtime &rt, AllegrexContext &ctx, u32 cell) {
    const u32 data = word(rt, cell);
    const s32 references = s32_at(rt, data - 4u);
    give(ctx, static_cast<u32>(references));
    if (references < 0) return data;
    call(rt, ctx, 0x08B88FF8u, {cell});
    return word(rt, cell);
}

// The common start of the two screen setups: calls the object's virtual +0x108 with the formatted text, then puts the
// (weakly retained) handle of 0x08A76A94 at +0x38 in place of the old one.
static void setup_text_and_handle_359(Runtime &rt, AllegrexContext &ctx, u32 object, u32 format, GuestFrame &frame) {
    const u32 text = frame.at(4u);
    const u32 show = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, format, frame.at(1u)});
    call(rt, ctx, show, {object, text});
    release_text_359(rt, ctx, word(rt, text), frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);
}

} // namespace

} // namespace st_08A202F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A202F0;

// With a count (a1) above 0, hands the float of virtual +0x54 of the object at *a2 to 0x08AC3384; then continues in
// 0x08A202F0 with the same a0-a2 and a3 = 5.
GT_FUNCTION(0x08A20360u, MSystemBGM_fadeout, Word, (Game &game, u32 target, s32 count, Ptr<Object_08A202F0_1> handle)) {
    {
        GT_FRAME(0x20u);
        if (count > 0) {
            const Ptr<Object_08AC3384> found = func_08AC32A4(game);
            const Ptr<Object_08A20360_object> object = handle->f0;
            if (object == 0u) gt_core_null_object_check(game);
            const u32 method = object->f0->f54;
            low_word_before(game, method);
            const float value = call_pointer(game, method, {object}).f0;
            func_08AC3384(game, found, value);
        }
    }
    return get_flag_as_bool_object(game, target, static_cast<u32>(count), handle, 5u);
}

// With a count (a1) above 0, passes the text made by virtual +0xC of the object at *a2 to 0x08AC4050, and stores a new
// boolean object with its answer (0 when nothing was found) into the holder at a0.
GT_FUNCTION(0x08A205FCu, MSystemBGM_openDirectory, Void, (Game &game, u32 target, u32 count, Ptr<Object_08A205FC_2> handle)) {
    GT_FRAME(0x20u);
    if (signed_of(count) <= 0) return;
    const Ptr<Object_08AC4050> found = func_08AC32A4(game);
    u32 answer = 0u;
    if (found != 0u) {
        const u32 object = handle->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCu, {frame.at(8u), object});
        answer = set_member_directory_by_id(game, found, word(game, frame.at(8u)));
        release_text_359(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(0u));
    }
    adhoc_new_bool_object(game, frame.at(4u), answer);
    move_holder_359(game.rt, game.ctx, target, frame.at(4u));
}

// Builds a string with 0x08C193EC and lets 0x08AC3554 judge it: stores into the holder at a0 the object 0x08A950D0 makes
// from the string (last argument 0x10) when accepted, else the one 0x08A94CC4 makes from 0x08CF6ED8.
GT_FUNCTION(0x08A206E8u, MSystemBGM_getContext, Void, (Game &game, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08AC3554> found = func_08AC32A4(game);
    const u32 source = func_08AC329C(game);
    GT_LOCAL(Object_08C193EC, cell, 0xCu);
    assign_filled_string(game, &cell, source, 0u, frame.at(1u));
    Ptr<Object_08AC3490_1> data = text_data_359(game.rt, game.ctx, address_of(cell));
    if (copy_held_block_if_fits(game, found, data, word(game, data - 0xCu)) != 0u) {
        data = text_data_359(game.rt, game.ctx, address_of(cell));
        make_holder_from_source(game, address_of(local_8), pointer_cast<u8>(data), word(game, data - 0xCu), 0x10u);
        move_holder_359(game.rt, game.ctx, target, address_of(local_8));
    } else {
        func_08A94CC4(game, &local_4, &g_empty_holder);
        move_holder_359(game.rt, game.ctx, target, address_of(local_4));
    }
    release_text_359(game.rt, game.ctx, cell.text, frame.at(0u));
}

// With something pending at +0x18, passes it to virtual +0x34 of the object at +0x14; when the float argument is not
// above 0 it is also passed to virtual +0x38 and the field is cleared.
GT_FUNCTION(0x08A209A4u, stop_playback, Void, (Game &game, Ptr<Object_08A209A4> self, float time)) {
    GT_FRAME(0x20u);
    const u32 pending = self->pending;
    if (pending == 0u) return;
    const Ptr<Object_08A209A4_owner> owner = self->owner;
    Ptr<Object_08A209A4_vtable> vtable = owner->method_table;
    low_word_before(game, vtable);
    call_address(game, vtable->timed_method, {owner, pending}, {time});
    if (time <= 0.0f) {
        vtable = owner->method_table;
        low_word_before(game, vtable);
        call_address(game, vtable->method, {owner, pending});
        self->pending = 0u;
    }
}

// With a count (a2) above 0, takes a float from virtual +0x54 of the object at *a3 (else 0); then runs 0x08A209A4 with it
// on the object 0x08A20CC8 gets for a1.
GT_FUNCTION(0x08A20D94u, MStreamPlayer_stop, Word, (Game &game, u32, u32 key, s32 count, Ptr<Object_08A20D94_3> arguments)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    float time = 0.0f;
    if (count > 0) {
        const Ptr<Object_08A20D94_object> object = arguments->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->method_table->f54;
        low_word_before(game, method);
        time = call_pointer(game, method, {object}).f0;
    }
    mStreamPlayer_holder_from(game, &local_0, key);
    const Ptr<Object_08A209A4> held = local_0;
    if (held == 0u) gt_core_null_object_check(game);
    stop_playback(game, held, time);
    return gt_core_holder_destroy(game, &local_0);
}

// Sets up the object at a0: its text (format 0x08CAA7F4), the handle at +0x38 and six callback registrations.
GT_FUNCTION(0x08A21054u, mStreamPlayer_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    setup_text_and_handle_359(game.rt, game.ctx, object, text_08CAA7F4, frame);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A20E80u);
    register_native_method(game, object, text_08CAA848, 0x08A213C0u);
    register_native_method(game, object, text_08CAA850, 0x08A20D48u);
    register_native_method(game, object, text_08CAA858, 0x08A211BCu);
    register_native_method(game, object, text_08CAA860, 0x08A20D94u);
    return register_attribute(game, object, text_08CAA868, 0x08A20EC0u, 0x08A20EC0u);
}

// Destructor-like: restores the vtable 0x08CD0808 of the object at a0, runs 0x08A2159C and 0x08A780B0 on it and continues
// in 0x08A5BC54(object, 0x20, 4).
GT_FUNCTION(0x08A21AB4u, mSoundEffect_destroy_and_free, Void, (Game &game, Ptr<mSoundEffect> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mSoundEffect;
        release_held_sound_objects(game, self);
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Sets up the object at a0: its text (format 0x08CAA91C), the handle at +0x38 and five callback registrations.
GT_FUNCTION(0x08A21AF8u, mSoundEffect_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    setup_text_and_handle_359(game.rt, game.ctx, object, text_08CAA91C, frame);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A218E8u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A21D5Cu);
    register_native_method(game, object, text_08CAA944, 0x08A21C48u);
    register_attribute(game, object, text_08CAA94C, 0x08A21928u, 0x08A21928u);
    return register_native_method(game, object, text_08CAA95C, 0x08A21A04u);
}

// With a count (a2) above 0, gets an object through 0x08A21818 and hands it (0x08A215F0) the text made by virtual +0xC of
// the object at *a3.
GT_FUNCTION(0x08A21D5Cu, replace_sound_from_argument, Void, (Game &game, u32, u32 object_reference, u32 count, Ptr<Object_08A21D5C_3> handle)) {
    GT_FRAME(0x20u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, holder, 4u);
    mSoundEffect_holder_from(game, &holder, object_reference);
    const Ptr<Object_08A21D5C_source> source = handle->source;
    if (source == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A21D5C_vtable> vtable = source->method_table;
    low_word_before(game, vtable);
    call_address(game, vtable->method, {frame.at(8u), source});
    const Ptr<mSoundEffect> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    replace_held_sound_2(game, object, word(game, frame.at(8u)));
    release_text_359(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(0u));
    gt_core_holder_destroy(game, &holder);
}

} // namespace gt::game

