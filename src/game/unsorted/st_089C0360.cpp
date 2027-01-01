// Structured rewrites of functions from 089C0360 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/089C.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C0360 {

using namespace gt::game::structured;

namespace {

// Drops one use of a reference-counted string given by its text pointer (header 0xC bytes before it); the shared
// empty string at 0x08D74FD0 is never counted. v0 is left as the original leaves it.
static void release_string_070(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    const s32 before = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
    if (before <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_089C0360
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089C0360;

// Accessor of a float member of the object that 0x089C2238 yields. mode (a2) > 0 sets the member from the value
// referenced by a3 (virtual +0x54); otherwise the member is boxed into a float object stored in the holder `out` (a0).
static void float_member_070(Game &game, u32 out, u32 a1, u32 mode, u32 value_ref, u32 offset) {
    GT_FRAME(0x20u);
    if (signed_of(mode) > 0) {
        GT_LOCAL(u32, target_holder, 8u);
        mMoveActor_holder_from(game, address_of(target_holder), a1);
        const u32 target = target_holder;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 source = word(game, value_ref);
        if (source == 0u) gt_core_null_object_check(game);
        const u32 getter = word(game, word(game, source) + 0x54u);
        low_word_before(game, getter);  // v0 at the call, for a getter that leaves it alone
        const float value = call_address(game, getter, {source}).f0;
        put_float(game, target + offset, value);
        gt_core_holder_destroy(game, &target_holder);
    } else {
        GT_LOCAL(u32, source_holder, 0u);
        mMoveActor_holder_from(game, address_of(source_holder), a1);
        const u32 source = source_holder;
        if (source == 0u) gt_core_null_object_check(game);
        const float value = float_at(game, source + offset);
        GT_LOCAL(u32, boxed, 4u);
        adhoc_new_float_object(game, address_of(boxed), value);
        if (out != address_of(boxed)) gt_core_holder_reset(game, out, boxed);
        gt_core_holder_destroy(game, &boxed);
        gt_core_holder_destroy(game, &source_holder);
    }
}

// Accessor of the float at +0x244 of the object that 0x089BEE4C yields. mode (a2) > 0 passes the value referenced by a3
// (virtual +0x54) to 0x089BF568; otherwise the member is boxed into a float object stored in the holder `out` (a0).
GT_FUNCTION(0x089C0360u, mMovieFace_audio_level, Word, (Game &game, u32 out, u32 receiver, u32 mode, Ptr<Object_089C0360_3> value_ref)) {
    GT_FRAME(0x20u);
    if (signed_of(mode) > 0) {
        GT_LOCAL(u32, target_holder, 8u);
        mMovieFace_holder_from(game, address_of(target_holder), receiver);
        const Ptr<Object_089BF568> target = target_holder;
        if (target == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089C0360_source> source = value_ref->f0;
        if (source == 0u) gt_core_null_object_check(game);
        const u32 getter = source->f0->f54;
        low_word_before(game, getter);  // v0 at the call, for a getter that leaves it alone
        const float value = call_pointer(game, getter, {source}).f0;
        set_audio_level(game, target, value);
        return gt_core_holder_destroy(game, &target_holder);
    } else {
        GT_LOCAL(u32, source_holder, 0u);
        mMovieFace_holder_from(game, address_of(source_holder), receiver);
        const Ptr<Object_089C0360_source_v2> source = source_holder;
        if (source == 0u) gt_core_null_object_check(game);
        const float value = source->f244;
        GT_LOCAL(u32, boxed, 4u);
        adhoc_new_float_object(game, address_of(boxed), value);
        if (out != address_of(boxed)) gt_core_holder_reset(game, out, boxed);
        gt_core_holder_destroy(game, &boxed);
        return gt_core_holder_destroy(game, &source_holder);
    }
}

// Get / set of the float at +0x90: (out holder a0, mode a2, value reference a3).
GT_FUNCTION(0x089C2AC8u, mMoveActor_destinationX, Void, (Game &game, u32 out, u32 receiver, u32 mode, Ptr<Object_089C2AC8_3> value_ref)) {
    float_member_070(game, out, receiver, mode, value_ref, 0x90u);
}

// Get / set of the float at +0x94: (out holder a0, mode a2, value reference a3).
GT_FUNCTION(0x089C2BB0u, mMoveActor_destinationY, Void, (Game &game, u32 out, u32 receiver, u32 mode, Ptr<Object_089C2AC8_3> value_ref)) {
    float_member_070(game, out, receiver, mode, value_ref, 0x94u);
}

// Allocates a 0x2C-byte object, constructs it with 0x089C3684(object, a1, a2, f12, f13) and hands a pointer to it to
// 0x08965854 together with a0.
GT_FUNCTION(0x089C3C04u, spawn_motion_event, Void, (Game &game, u32 owner, Ptr<Object_08809BB0_1> first, u32 second, float x, float y)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08965984> object = allocate_memory(game, 0x2Cu, 4u);
    mMotionEvent_construct(game, object, first, second, x, y);
    put(game, frame.at(0u), object);
    func_08965854(game, owner, frame.at(0u));
}

// Loads a data block (a1) into a new buffer and gives it to the object held by a0: if the signed bytes of its magic join
// to -0x8113B it is unpacked (size = minus the word at +4), otherwise a2 bytes are copied. Returns a0.
GT_FUNCTION(0x089C4DE0u, load_object_from_data_block, Void, (Game &game, Ptr<Object_089C4DE0> holder, Ptr<u8> data, u32 size)) {
    GT_FRAME(0x1850u);
    u32 magic = 0u;
    for (u32 i = 0u; i < 4u; ++i) magic |= static_cast<u32>(s8(data[i])) << (8u * i);
    const bool packed = magic + 0x0008113Bu == 0u;
    if (packed) size = 0u - unaligned_word(game, data + 4u);
    const Ptr<Object_0880D054_2> buffer = static_cast<u32>(gt_libc_malloc(game, size));
    if (packed) {
        GT_LOCAL(Object_08B24DA4, stream, 0u);
        Class_08CD9648_construct_3(game, &stream, buffer, data, 1u);
        Class_08CD9648_destroy(game, &stream);
    } else {
        gt_libc_memcpy(game, buffer, data, size);
    }
    Class_08CD03E0_new_object_for(game, holder, 0u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x1Cu, {object, buffer, size, 1u});
}

// Sets up `self` (a0): creates a 0x4D0-byte object stored in the holder at +0x38, then looks two entries up in a second
// object into the fields at +0x3C and +0x40.
GT_FUNCTION(0x089C6370u, create_update_context, Void, (Game &game, u32 self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, source_holder, 0u);
    GT_LOCAL(u32, raw_slot, 4u);
    GT_LOCAL(u32, new_holder, 8u);
    GT_LOCAL(u32, table_holder, 0xCu);
    const Ptr<Object_089771F4> created = allocate_memory(game, 0x4D0u, 4u);
    mUpdateContextPSP_construct(game, created, self);
    raw_slot = created;
    func_08977AE4(game, &new_holder, address_of(raw_slot));
    if (self + 0x38u != address_of(new_holder)) gt_core_holder_reset(game, self + 0x38u, new_holder);
    gt_core_holder_destroy(game, &new_holder);

    acquire_initialized_instance(game, address_of(source_holder));
    const u32 source = source_holder;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 data = get_first_member_after_lock_2(game, source);
    func_08A7C0F0(game, &table_holder, data);
    gt_core_holder_destroy(game, &source_holder);

    Ptr<Object_08808D54> table = table_holder;
    if (table == 0u) gt_core_null_object_check(game);
    set_value_by_name_2(game, table, text_08CA63AC, self + 0x3Cu);
    table = table_holder;
    if (table == 0u) gt_core_null_object_check(game);
    set_value_by_name_2(game, table, text_08CA63BC, self + 0x40u);
    gt_core_holder_destroy(game, &table_holder);
}

// Lookup of key (a1) in self (a0): the cached node at +0x2C if 0x08C00C10 moves off it, else a search of the container at
// +0x14. Returns the node's value (node + 0x14), or 0 when the search ends at the container's header.
GT_FUNCTION(0x089C7128u, find_cached_record_by_key, Word, (Game &game, Ptr<Object_089C7128> self, u32 key)) {
    GT_FRAME(0x10u);
    const u32 cached = self->cached_record;
    if (cached != 0u) {
        const u32 next = func_08C00C10(game, cached, key);
        if (next != self->cached_record + 4u) {
            return next + 0x14u;
        }
    }
    const Ptr<Object_08C00B08_result> found = find_container_tree_node(game, self + 0x14u, key);
    return found != self + 0x18u ? found + 0x14u : 0u;
}

// When count (a2) > 0: has the object referenced by a3 build a string (virtual +0xC) and passes it to virtual +0x108 of
// the object that 0x089C5850 yields.
GT_FUNCTION(0x089C7418u, MManager_loadGpbFromMC, Void, (Game &game, u32, u32 receiver, u32 count, Ptr<Object_089C7418_3> value_ref)) {
    GT_FRAME(0x30u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, target_holder, 8u);
    GT_LOCAL(u32, text_slot, 4u);
    mManager_holder_from(game, &target_holder, receiver);
    const Ptr<Object_089C7418_target> target = target_holder;
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089C7418_table> table = target->table;
    const u32 source = value_ref->source;
    const u32 setter = table->setter;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {address_of(text_slot), source});
    call_address(game, setter, {target, address_of(text_slot)});
    release_string_070(game.rt, game.ctx, text_slot, frame.at(0u));
    gt_core_holder_destroy(game, &target_holder);
}

// When count (a2) > 0: has the object referenced by a3 build a string (virtual +0xC), asks 0x089C677C of the object that
// 0x089C5850 yields about it, and stores the answer as an integer object in the holder `out` (a0).
GT_FUNCTION(0x089C7508u, MManager_existGpbBinary, Void, (Game &game, u32 out, u32 receiver, u32 count, Ptr<Object_089C7508_3> value_ref)) {
    GT_FRAME(0x30u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, target_holder, 8u);
    GT_LOCAL(Object_089A32C4_1, text_slot, 4u);
    GT_LOCAL(u32, boxed, 0xCu);
    mManager_holder_from(game, &target_holder, receiver);
    const Ptr<Object_089C677C> target = target_holder;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 source = value_ref->source;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {address_of(text_slot), source});
    const u32 number = has_key_in_entries(game, target, &text_slot);
    adhoc_new_integer_object(game, address_of(boxed), number);
    if (out != address_of(boxed)) gt_core_holder_reset(game, out, boxed);
    gt_core_holder_destroy(game, &boxed);
    release_string_070(game.rt, game.ctx, text_slot.string_rep, frame.at(0u));
    gt_core_holder_destroy(game, &target_holder);
}

} // namespace gt::game
