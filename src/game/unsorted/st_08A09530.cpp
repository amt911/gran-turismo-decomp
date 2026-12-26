// Structured rewrites of functions from 08A09530 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A09530 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the reference-counted text whose characters start at `text`; the shared empty text is left alone.
static void release_text_083(Runtime &rt, AllegrexContext &ctx, u32 text, u32 spare) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, spare});
}

// Builds a {tag, empty text, -1, target} record at `record`, hands it to virtual +8 of `stream`, then releases the record's text.
static void read_record_083(Runtime &rt, AllegrexContext &ctx, u32 stream, u32 record, u32 spare, u32 tag, u32 target, u32 third,
                            u32 fourth) {
    put(rt, record + 4u, 0x08D74FD0u + 0xCu);
    put(rt, record + 8u, 0xFFFFFFFFu);
    put(rt, record, tag);
    put(rt, record + 0xCu, target);
    call_virtual(rt, ctx, stream, 8u, {stream, record, third, fourth});
    const u32 text = word(rt, record + 4u);
    put(rt, record, 0x08CCD990u);
    release_text_083(rt, ctx, text, spare);
}

} // namespace

// Reads a word from `stream` (a1) and passes it to 0x08A0D024 with self (a0).
void func_08A0E284(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = frame.at(4u);
    read_record_083(rt, ctx, stream, frame.at(8u), frame.at(0u), 0x08CCD978u, value, word(rt, stream), argument(ctx, 3));
    call(rt, ctx, 0x08A0D024u, {self, word(rt, value)});
}

// Reads a word from `stream` (a1) and passes it to 0x08A0D4F8 with self (a0).
void func_08A0E33C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = frame.at(4u);
    read_record_083(rt, ctx, stream, frame.at(8u), frame.at(0u), 0x08CCD978u, value, word(rt, stream), argument(ctx, 3));
    call(rt, ctx, 0x08A0D4F8u, {self, word(rt, value)});
}

} // namespace st_08A09530
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A09530;

// Under the lock at 0x08CF61B0: tells the member at `member_offset` about (key, object), then, if the field at `field_offset` is set,
// stores a handle to the object in the entry 0x08A98C1C gives and passes that entry on with the key.
static u32 publish_object_083(Game &game, u32 object, u32 key, u32 member_offset, u32 field_offset) {
    Frame frame(game, 0x50u);
    const u32 lock = 0x08CF61B0u;
    gt_libc_page_heap_heap_lock(game, lock);
    if (word(game, object + member_offset) != 0u) {
        const u32 pair = frame.at(0x20u), pair_end = frame.at(0x28u);
        for (u32 slot = pair; slot != pair_end; slot += 4u) func_08A76AA0(game, slot);

        const u32 key_handle = frame.at(0x18u);
        put(game, frame.at(0x14u), key);
        func_08A76AAC(game, key_handle, frame.at(0x14u));
        if (pair != key_handle) gt_core_holder_reset(game, pair, word(game, key_handle));
        gt_core_holder_destroy(game, key_handle);

        const u32 object_handle = frame.at(0x10u);
        put(game, frame.at(0xCu), object);
        func_08A76AAC(game, object_handle, frame.at(0xCu));
        if (frame.at(0x24u) != object_handle) {
            gt_core_holder_reset(game, frame.at(0x24u), word(game, object_handle));
        }
        gt_core_holder_destroy(game, object_handle);

        const u32 result = frame.at(0x1Cu);
        func_08A76AA0(game, result);
        const u32 member = word(game, object + member_offset);
        if (member == 0u) gt_core_null_object_check(game);
        call_virtual(game, member, 0xCCu, {member, result, 2u, pair});
        gt_core_holder_destroy(game, result);
        for (u32 slot = pair_end; slot != pair;) {
            slot -= 4u;
            gt_core_holder_destroy(game, slot);
        }
    }
    if (word(game, object + field_offset) != 0u) {
        const u32 entry_handle = frame.at(0x1Cu), object_handle = frame.at(8u);
        func_08A98C1C(game, entry_handle, 1u);
        const u32 destination = word(game, word(game, entry_handle) + 0x14u);
        put(game, frame.at(4u), object);
        func_08A76AAC(game, object_handle, frame.at(4u));
        if (destination != object_handle) gt_core_holder_reset(game, destination, word(game, object_handle));
        gt_core_holder_destroy(game, object_handle);
        func_0899C97C(game, frame.at(0u), key, object, object + field_offset, entry_handle);
        func_089A9324(game, key, frame.at(0u));
        gt_core_holder_destroy(game, frame.at(0u));
        gt_core_holder_destroy(game, entry_handle);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Stores `enabled` in bit 5 of the flags at self+0x1A0; when set and the vector at self+0x100 is empty, resizes it to one
// 16-byte element per cell of the grid (bounds at +0xE8..+0xF8, step 4) and initialises each element from self+0x10C.
GT_FUNCTION(0x08A09530u, func_08A09530, Void, (Game &game, u32 self, u32 a1)) {
    const u32 enabled = a1 & 0xFFu;
    Frame frame(game, 0x30u);
    const u32 flags = with_bit_field(word(game, self + 0x1A0u), enabled, 5u, 1u);
    put(game, self + 0x1A0u, flags);
    if ((flags & 0x20u) == 0u) {
        return;
    }
    const u32 elements = self + 0x100u;
    const u32 old_begin = word(game, elements);
    const u32 old_end = word(game, elements + 4u);
    if (old_begin != old_end) {
        return;
    }
    const u32 max_x = word(game, self + 0xECu), max_y = word(game, self + 0xF8u);
    const u32 min_x = word(game, self + 0xE8u), min_y = word(game, self + 0xF4u);
    const s32 columns = (signed_of(max_x - min_x) >> 2) + 1;
    const s32 rows = (signed_of(max_y - min_y) >> 2) + 1;
    const s32 count = signed_of(static_cast<u32>(columns) * static_cast<u32>(rows));
    const u32 element = frame.at(0u);
    func_089FA09C(game, element);
    const u32 end = word(game, elements + 4u);
    const u32 begin = word(game, elements);
    const s32 size = signed_of(end - begin) >> 4;
    if (static_cast<u32>(count) < static_cast<u32>(size)) {
        func_08C122C8(game, elements, begin + static_cast<u32>(count) * 16u, end);
    } else {
        func_08C12BDC(game, elements, end, static_cast<u32>(count - size), element);
    }
    func_089F9B74(game, element);
    for (s32 i = 0; i < count; ++i) {
        func_089FB570(game, word(game, elements) + static_cast<u32>(i) * 16u, self + 0x10Cu);
    }
}

// Has `stream` (a1) fill the member at self+0x130, then calls 0x08A075E4 on self (a0).
GT_FUNCTION(0x08A0A4ECu, func_08A0A4EC, Word, (Game &game, u32 self, u32 stream)) {
    Frame frame(game, 0x30u);
    read_record_083(game.rt, game.ctx, stream, frame.at(4u), frame.at(0u), 0x08CCE190u, self + 0x130u, self + 0x130u, word(game, stream));
    return func_08A075E4(game, self);
}

// Has `stream` (a1) fill the member at self+0x180, then calls 0x08A0761C on self (a0).
GT_FUNCTION(0x08A0A5A0u, func_08A0A5A0, Word, (Game &game, u32 self, u32 stream)) {
    Frame frame(game, 0x30u);
    read_record_083(game.rt, game.ctx, stream, frame.at(4u), frame.at(0u), 0x08CCE190u, self + 0x180u, self + 0x180u, word(game, stream));
    return func_08A0761C(game, self);
}

// Passes the result of 0x0896422C to 0x08B2A034 together with the original a1, a2 and a3.
GT_FUNCTION(0x08A0AD9Cu, func_08A0AD9C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 first = a1, second = a2, third = a3;
    u32 found = 0u;
    {
        Frame frame(game, 0x10u);
        found = func_0896422C(game, a0);
    }
    func_08B2A034(game, found, first, second, third);
}

// When mode (a2) is 2, reads a target object from args (a3), stores a value in its +0x1C and replaces the weak
// reference in its +0x20.
GT_FUNCTION(0x08A0BC44u, func_08A0BC44, Word, (Game &game, u32, u32 a1, u32 mode, u32 args)) {
    Frame frame(game, 0x30u);
    if (mode != 2u) {
        return 2u;
    }
    const u32 target_handle = frame.at(0u), value_handle = frame.at(4u), object_handle = frame.at(8u);
    func_08A0BC04(game, target_handle, a1);
    func_089AB370(game, value_handle, args);
    func_08969244(game, object_handle, args + 4u);
    u32 target = word(game, target_handle);
    if (target == 0u) gt_core_null_object_check(game);
    put(game, target + 0x1Cu, word(game, value_handle));
    target = word(game, target_handle);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, object_handle);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const u32 previous = word(game, target + 0x20u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, target + 0x20u, object);
    gt_core_holder_destroy(game, object_handle);
    gt_core_holder_destroy(game, value_handle);
    return gt_core_holder_destroy(game, target_handle);
}

// Destructor of the object in a0: releases the weak owner (+0x74) and the holders at +0x70..+0x64, runs the base
// destructor 0x089BBAC8 and frees the 0x78-byte block.
GT_FUNCTION(0x08A102D8u, func_08A102D8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 owner = word(game, self + 0x74u);
        put(game, self, 0x08CB9110u);
        put(game, self + 0x38u, 0x08CB92DCu);
        if (owner != 0u) gt_core_object_release_weak(game, owner);
        gt_core_holder_destroy(game, self + 0x70u);
        gt_core_holder_destroy(game, self + 0x6Cu);
        gt_core_holder_destroy(game, self + 0x68u);
        gt_core_holder_destroy(game, self + 0x64u);
        func_089BBAC8(game, self);
    }
    func_08A5BC54(game, self);
}

// (out, source, mode, args). Mode 0: puts a bool object made from bit 19 of the source object's +0x60 into the holder `out`.
// Mode 1: asks args[0] (virtual +0x30) and calls virtual +0x1B4 (yes) or +0x1B0 (no) of the source object.
GT_FUNCTION(0x08A10468u, func_08A10468, Word, (Game &game, u32 out, u32 source, u32 mode, u32 args)) {
    Frame frame(game, 0x20u);
    if (mode == 0u) {
        const u32 holder = frame.at(8u);
        func_08A0FD80(game, holder, source);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 result = frame.at(0xCu);
        adhoc_new_bool_object(game, result, bit_field(word(game, object + 0x60u), 19u, 1u));
        if (out != result) gt_core_holder_reset(game, out, word(game, result));
        gt_core_holder_destroy(game, result);
        return gt_core_holder_destroy(game, holder);
    }
    if (mode != 1u) {
        return 1u;
    }
    const u32 asked = word(game, args);
    if (asked == 0u) gt_core_null_object_check(game);
    const bool yes = call_virtual(game, asked, 0x30u, {asked}).v0 != 0u;
    const u32 holder = frame.at(yes ? 4u : 0u);
    func_08A0FD80(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, yes ? 0x1B4u : 0x1B0u, {object});
    return gt_core_holder_destroy(game, holder);
}

// (object, key): under the lock, notifies the member at +0x6C and, when +0x64 is set, records the object for the key.
GT_FUNCTION(0x08A10820u, func_08A10820, Void, (Game &game, u32 object, u32 key)) {
    publish_object_083(game, object, key, 0x6Cu, 0x64u);
}

// (object, key): under the lock, notifies the member at +0x70 and, when +0x68 is set, records the object for the key.
GT_FUNCTION(0x08A10A88u, func_08A10A88, Word, (Game &game, u32 object, u32 key)) {
    return publish_object_083(game, object, key, 0x70u, 0x68u);
}

} // namespace gt::game

GT_DECOMP(0x08A0E284u, gt::game::st_08A09530::func_08A0E284, gt::ReturnKind::Word);
GT_DECOMP(0x08A0E33Cu, gt::game::st_08A09530::func_08A0E33C, gt::ReturnKind::Word);
