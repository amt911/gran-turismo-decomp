// Structured rewrites of functions from 089C0360 on, in address order (each was a register-style body before; same address, same behaviour).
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
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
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
    Frame frame(game, 0x20u);
    if (signed_of(mode) > 0) {
        const u32 target_holder = frame.at(8u);
        func_089C2238(game, target_holder, a1);
        const u32 target = word(game, target_holder);
        if (target == 0u) gt_core_null_object_check(game);
        const u32 source = word(game, value_ref);
        if (source == 0u) gt_core_null_object_check(game);
        const u32 getter = word(game, word(game, source) + 0x54u);
        low_word_before(game, getter);  // v0 at the call, for a getter that leaves it alone
        const float value = call_address(game, getter, {source}).f0;
        put_float(game, target + offset, value);
        gt_core_holder_destroy(game, target_holder);
    } else {
        const u32 source_holder = frame.at(0u);
        func_089C2238(game, source_holder, a1);
        const u32 source = word(game, source_holder);
        if (source == 0u) gt_core_null_object_check(game);
        const float value = float_at(game, source + offset);
        const u32 boxed = frame.at(4u);
        adhoc_new_float_object(game, boxed, value);
        if (out != boxed) gt_core_holder_reset(game, out, word(game, boxed));
        gt_core_holder_destroy(game, boxed);
        gt_core_holder_destroy(game, source_holder);
    }
}

// Accessor of the float at +0x244 of the object that 0x089BEE4C yields. mode (a2) > 0 passes the value referenced by a3
// (virtual +0x54) to 0x089BF568; otherwise the member is boxed into a float object stored in the holder `out` (a0).
GT_FUNCTION(0x089C0360u, func_089C0360, Word, (Game &game, u32 out, u32 a1, u32 mode, Ptr<Object_089C0360_3> value_ref)) {
    Frame frame(game, 0x20u);
    if (signed_of(mode) > 0) {
        const u32 target_holder = frame.at(8u);
        func_089BEE4C(game, target_holder, a1);
        const Ptr<Object_089BF568> target = word(game, target_holder);
        if (target == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089C0360_source> source = value_ref->f0;
        if (source == 0u) gt_core_null_object_check(game);
        const u32 getter = source->f0->f54;
        low_word_before(game, getter);  // v0 at the call, for a getter that leaves it alone
        const float value = call_pointer(game, getter, {source}).f0;
        func_089BF568(game, target, value);
        return gt_core_holder_destroy(game, target_holder);
    } else {
        const u32 source_holder = frame.at(0u);
        func_089BEE4C(game, source_holder, a1);
        const Ptr<Object_089C0360_source_v2> source = word(game, source_holder);
        if (source == 0u) gt_core_null_object_check(game);
        const float value = source->f244;
        const u32 boxed = frame.at(4u);
        adhoc_new_float_object(game, boxed, value);
        if (out != boxed) gt_core_holder_reset(game, out, word(game, boxed));
        gt_core_holder_destroy(game, boxed);
        return gt_core_holder_destroy(game, source_holder);
    }
}

// Get / set of the float at +0x90: (out holder a0, mode a2, value reference a3).
GT_FUNCTION(0x089C2AC8u, func_089C2AC8, Void, (Game &game, u32 out, u32 a1, u32 mode, Ptr<Object_089C2AC8_3> value_ref)) {
    float_member_070(game, out, a1, mode, value_ref, 0x90u);
}

// Get / set of the float at +0x94: (out holder a0, mode a2, value reference a3).
GT_FUNCTION(0x089C2BB0u, func_089C2BB0, Void, (Game &game, u32 out, u32 a1, u32 mode, Ptr<Object_089C2AC8_3> value_ref)) {
    float_member_070(game, out, a1, mode, value_ref, 0x94u);
}

// Allocates a 0x2C-byte object, constructs it with 0x089C3684(object, a1, a2, f12, f13) and hands a pointer to it to
// 0x08965854 together with a0.
GT_FUNCTION(0x089C3C04u, func_089C3C04, Void, (Game &game, u32 owner, Ptr<Object_08809BB0_1> first, u32 second, float x, float y)) {
    Frame frame(game, 0x40u);
    const Ptr<Object_08965984> object = func_08A5BC20(game, 0x2Cu, 4u);
    func_089C3684(game, object, first, second, x, y);
    put(game, frame.at(0u), object);
    func_08965854(game, owner, frame.at(0u));
}

// Loads a data block (a1) into a new buffer and gives it to the object held by a0: if the signed bytes of its magic join
// to -0x8113B it is unpacked (size = minus the word at +4), otherwise a2 bytes are copied. Returns a0.
GT_FUNCTION(0x089C4DE0u, func_089C4DE0, Void, (Game &game, Ptr<Object_089C4DE0> holder, Ptr<u8> data, u32 size)) {
    Frame frame(game, 0x1850u);
    u32 magic = 0u;
    for (u32 i = 0u; i < 4u; ++i) magic |= static_cast<u32>(s8(data[i])) << (8u * i);
    const bool packed = magic + 0x0008113Bu == 0u;
    if (packed) size = 0u - unaligned_word(game, data + 4u);
    const Ptr<Object_0880D054_2> buffer = static_cast<u32>(gt_libc_malloc(game, size));
    if (packed) {
        const u32 stream = frame.at(0u);
        func_08B26B74(game, stream, buffer, data, 1u);
        func_08B24DB4(game, stream);
    } else {
        gt_libc_memcpy(game, buffer, data, size);
    }
    func_089E4C2C(game, holder, 0u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x1Cu, {object, buffer, size, 1u});
}

// Sets up `self` (a0): creates a 0x4D0-byte object stored in the holder at +0x38, then looks two entries up in a second
// object into the fields at +0x3C and +0x40.
GT_FUNCTION(0x089C6370u, func_089C6370, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 source_holder = frame.at(0u);
    const u32 raw_slot = frame.at(4u);
    const u32 new_holder = frame.at(8u);
    const u32 table_holder = frame.at(0xCu);
    const Ptr<Object_089771F4> created = func_08A5BC20(game, 0x4D0u, 4u);
    func_089C4180(game, created, self);
    put(game, raw_slot, created);
    func_08977AE4(game, new_holder, raw_slot);
    if (self + 0x38u != new_holder) gt_core_holder_reset(game, self + 0x38u, word(game, new_holder));
    gt_core_holder_destroy(game, new_holder);

    func_08A9DD14(game, source_holder);
    const u32 source = word(game, source_holder);
    if (source == 0u) gt_core_null_object_check(game);
    const u32 data = func_08A9BC30(game, source);
    func_08A7C0F0(game, table_holder, data);
    gt_core_holder_destroy(game, source_holder);

    Ptr<Object_08808D54> table = word(game, table_holder);
    if (table == 0u) gt_core_null_object_check(game);
    func_08A7CBE4(game, table, 0x08CA63ACu, self + 0x3Cu);
    table = word(game, table_holder);
    if (table == 0u) gt_core_null_object_check(game);
    func_08A7CBE4(game, table, 0x08CA63BCu, self + 0x40u);
    gt_core_holder_destroy(game, table_holder);
}

// Lookup of key (a1) in self (a0): the cached node at +0x2C if 0x08C00C10 moves off it, else a search of the container at
// +0x14. Returns the node's value (node + 0x14), or 0 when the search ends at the container's header.
GT_FUNCTION(0x089C7128u, func_089C7128, Word, (Game &game, Ptr<Object_089C7128> self, u32 key)) {
    Frame frame(game, 0x10u);
    const u32 cached = self->f2C;
    if (cached != 0u) {
        const u32 next = func_08C00C10(game, cached, key);
        if (next != self->f2C + 4u) {
            return next + 0x14u;
        }
    }
    const Ptr<Object_08C00B08_result> found = func_08C00B08(game, self + 0x14u, key);
    return found != self + 0x18u ? found + 0x14u : 0u;
}

// When count (a2) > 0: has the object referenced by a3 build a string (virtual +0xC) and passes it to virtual +0x108 of
// the object that 0x089C5850 yields.
GT_FUNCTION(0x089C7418u, MManager_loadGpbFromMC, Void, (Game &game, u32, u32 a1, u32 count, Ptr<Object_089C7418_3> value_ref)) {
    Frame frame(game, 0x30u);
    if (signed_of(count) <= 0) return;
    const u32 target_holder = frame.at(8u);
    const u32 text_slot = frame.at(4u);
    func_089C5850(game, target_holder, a1);
    const Ptr<Object_089C7418_target> target = word(game, target_holder);
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089C7418_table> table = target->f0;
    const u32 source = value_ref->f0;
    const u32 setter = table->f108;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {text_slot, source});
    call_address(game, setter, {target, text_slot});
    release_string_070(game.rt, game.ctx, word(game, text_slot), frame.at(0u));
    gt_core_holder_destroy(game, target_holder);
}

// When count (a2) > 0: has the object referenced by a3 build a string (virtual +0xC), asks 0x089C677C of the object that
// 0x089C5850 yields about it, and stores the answer as an integer object in the holder `out` (a0).
GT_FUNCTION(0x089C7508u, MManager_existGpbBinary, Void, (Game &game, u32 out, u32 a1, u32 count, Ptr<Object_089C7508_3> value_ref)) {
    Frame frame(game, 0x30u);
    if (signed_of(count) <= 0) return;
    const u32 target_holder = frame.at(8u);
    const u32 text_slot = frame.at(4u);
    const u32 boxed = frame.at(0xCu);
    func_089C5850(game, target_holder, a1);
    const Ptr<Object_089C677C> target = word(game, target_holder);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 source = value_ref->f0;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {text_slot, source});
    const u32 number = func_089C677C(game, target, text_slot);
    adhoc_new_integer_object(game, boxed, number);
    if (out != boxed) gt_core_holder_reset(game, out, word(game, boxed));
    gt_core_holder_destroy(game, boxed);
    release_string_070(game.rt, game.ctx, word(game, text_slot), frame.at(0u));
    gt_core_holder_destroy(game, target_holder);
}

} // namespace gt::game
