// Structured rewrites of functions from 089FD1BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089FD1BC {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters start at `text` (header 0xC bytes before); the static empty string is left alone.
static void release_string_355(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Calls self's virtual +0x108 with a temporary string made from `name`, then releases the string.
static void call_with_name_355(Runtime &rt, AllegrexContext &ctx, u32 self, u32 name, u32 string_slot, u32 allocator, u32 scratch) {
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {string_slot, name, allocator});
    call(rt, ctx, method, {self, string_slot});
    release_string_355(rt, ctx, word(rt, string_slot), scratch);
}

// Copies `source` into the sub-object `target` and its word +0x10, unless they are the same object.
static void copy_sub_object_355(Runtime &rt, AllegrexContext &ctx, u32 target, u32 source) {
    if (source == target) return;
    call(rt, ctx, 0x089641C4u, {target, source});
    put(rt, target + 0x10u, word(rt, source + 0x10u));
}

} // namespace

// Copies `source` (a2) into record `index` (a1) of the vector of 96-byte records at object+0xA8. A record in state 0 (word +8) also copies it
// to the previous record when that one is in state 1; a record in state 1 also copies it to the next one when that one is in state 0.
void func_08A05FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 vector = object + 0xA8u;
    const u32 offset = index * 96u;
    copy_sub_object_355(rt, ctx, word(rt, vector) + offset + 0x20u, source);
    u32 begin = word(rt, vector);
    if (word(rt, begin + offset + 8u) == 0u && signed_of(index - 1u) >= 0) {
        const u32 previous = begin + (index - 1u) * 96u;
        if (word(rt, previous + 8u) == 1u) copy_sub_object_355(rt, ctx, previous + 0x20u, source);
    }
    begin = word(rt, vector);
    const u32 record = begin + offset;
    give(ctx, record);
    if (word(rt, record + 8u) != 1u) return;
    const s32 count = signed_of(word(rt, vector + 4u) - begin) / 96;
    give(ctx, 0xAAAAAAABu);  // the constant of the division by 96
    const u32 next_index = index + 1u;
    if (signed_of(next_index) >= count) return;
    const u32 next = begin + next_index * 96u;
    give(ctx, next);
    if (word(rt, next + 8u) != 0u) return;
    copy_sub_object_355(rt, ctx, next + 0x20u, source);
}

} // namespace st_089FD1BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089FD1BC;

// Sets up `self`: calls its virtual +0x108 with a name, replaces the weakly held object at +0x38 with a new one, registers two handlers.
GT_FUNCTION(0x089FD1BCu, func_089FD1BC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    call_with_name_355(game.rt, game.ctx, self, 0x08CA878Cu, frame.at(4u), frame.at(1u), frame.at(0u));
    const u32 made = func_089BA3DC(game);
    if (made != 0u) gt_core_object_retain_weak(game, made);
    const u32 old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, made);
    func_08B8850C(game, self, 0x08CF6F14u, 0x089FCE88u);
    return func_08B8A004(game, self, 0x08CF6F24u, 0x089FD0D8u);
}

// Sets up `self`: calls its virtual +0x108 with a name, replaces the weakly held object at +0x38 with a new one, registers three handlers.
GT_FUNCTION(0x089FDE5Cu, func_089FDE5C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    call_with_name_355(game.rt, game.ctx, self, 0x08CA8818u, frame.at(4u), frame.at(1u), frame.at(0u));
    const u32 made = func_08A76A94(game);
    if (made != 0u) gt_core_object_retain_weak(game, made);
    const u32 old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, made);
    func_08B8D51C(game, self, 0x08CA8820u, 0x089FDC8Cu, 0u);
    func_08B878E8(game, self, 0x08CA8828u, 0x089FDD0Cu, 0x089FDD0Cu);
    return func_08B87108(game, self, 0x08CA8834u, 0x089FDBBCu);
}

// Mode dispatcher (a2 = mode, a3 = value): mode 0 runs 0x089B8BA0 on the object's member +0x78, mode 1 passes a holder made from the value
// to the object's virtual +0x1D4. The object comes from 0x089FF65C; other modes do nothing.
GT_FUNCTION(0x089FFB74u, MCompositeActor_clearChild, Word, (Game &game, u32, u32 second_argument, u32 mode, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 object_holder = frame.at(0u);
    if (mode == 0u) {
        func_089FF65C(game, object_holder, second_argument);
        const u32 object = word(game, object_holder);
        if (object == 0u) gt_core_null_object_check(game);
        func_089B8BA0(game, object + 0x78u);
        return gt_core_holder_destroy(game, object_holder);
    }
      // the constant the mode is compared with
    if (mode != 1u) return 1u;
    const u32 value_holder = frame.at(4u);
    func_089FF65C(game, object_holder, second_argument);
    func_089AB370(game, value_holder, value);
    const u32 object = word(game, object_holder);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x1D4u, {object, word(game, value_holder)});
    gt_core_holder_destroy(game, value_holder);
    return gt_core_holder_destroy(game, object_holder);
}

// Calls virtual +0x22C (with the two float arguments) on every object of the list at self+0xF4, then 0x0896ABF4 on self with the same floats.
GT_FUNCTION(0x08A004F8u, func_08A004F8, Word, (Game &game, u32 self, float x, float y)) {
    {
        Frame frame(game, 0x20u);
        for (u32 child = word(game, self + 0xF4u); child != 0u; child = func_08968A38(game, child)) {
            call_virtual(game, child, 0x22Cu, {child}, {x, y});
        }
    }
    // A call after the frame is closed, not tail_call: the callee takes two float arguments.
    return func_0896ABF4(game, self, x, y);
}

// Bounding box of the children of `object` (list at +0xF4) that have flag 0x1000 in +0xE0; its width and height are given to the object
// with 0x0896A9C4.
GT_FUNCTION(0x08A00E2Cu, func_08A00E2C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 height_slot = frame.at(0u), width_slot = frame.at(4u);
    float left = 0.0f, top = 0.0f, width = 0.0f, height = 0.0f;
    for (u32 child = word(game, object + 0xF4u); child != 0u; child = func_08968A38(game, child)) {
        const u32 flags = word(game, child + 0xE0u) & 0x1000u;
        if (flags == 0u) continue;
        put(game, frame.at(0x10u), 0u);
        put(game, frame.at(0x14u), 0u);
        put(game, frame.at(0x18u), 0u);
        put(game, frame.at(0x1Cu), 0u);
        const u32 vtable = word(game, child);
        low_word_before(game, vtable);
        call_address(game, word(game, vtable + 0x1A8u), {child, frame.at(0x18u), frame.at(0x1Cu)});
        put(game, height_slot, 0u);
        put(game, width_slot, 0u);
        func_0896A9C4(game, child, height_slot, width_slot, 0u, 0u);
        const float x = float_at(game, frame.at(0x10u));
        const float new_left = left < x ? left : x;
        const float y = float_at(game, frame.at(0x14u));
        const float new_top = top < y ? top : y;
        float right = width + left;
        const float child_right = x + float_at(game, frame.at(0x18u));
        if (right < child_right) right = child_right;
        float bottom = top + height;
        const float child_bottom = y + float_at(game, frame.at(0x1Cu));
        if (bottom < child_bottom) bottom = child_bottom;
        width = right - new_left;
        height = bottom - new_top;
        top = new_top;
        left = new_left;
    }
    put_float(game, width_slot, width);
    put_float(game, height_slot, height);
    func_0896A9C4(game, object, 0u, 0u, width_slot, height_slot);
}

// Under the lock at 0x08CF5D34, rebuilds the string held at self+0x108 from the text at +0x104 (when `force` is set or nothing is held yet),
// then sets the word +0x114 to 1.
GT_FUNCTION(0x08A02110u, func_08A02110, Word, (Game &game, u32 self, u32 a1)) {
    const u32 force = a1 & 0xFFu;
    Frame frame(game, 0x30u);
    const u32 lock = 0x08CF5D34u;
    gt_libc_page_heap_heap_lock(game, lock);
    if (force != 0u || word(game, self + 0x108u) == 0u) {
        const u32 held = self + 0x108u;
        const u32 source = self + 0x104u;
        if (word(game, word(game, source) - 0xCu) != 0u) {
            const u32 made_holder = frame.at(4u);
            const u32 made = func_089BD4DC(game, self);
            const u32 flags = word(game, self + 0x110u);
            func_089A50A0(game, made_holder, made, source, bit_field(flags, 3u, 1u), bit_field(flags, 2u, 1u), bit_field(flags, 1u, 1u));
            if (held != made_holder) gt_core_holder_reset(game, held, word(game, made_holder));
            gt_core_holder_destroy(game, made_holder);
        } else {
            const u32 empty_holder = frame.at(0u);
            func_089E4C14(game, empty_holder, 0x08CF6ED8u);
            if (held != empty_holder) gt_core_holder_reset(game, held, word(game, empty_holder));
            gt_core_holder_destroy(game, empty_holder);
        }
    }
    put(game, self + 0x114u, 1u);
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Has `object` (a1) fill a stack-built formatter through its virtual +8, turns that into a string with 0x089ECF44 and stores it in the
// string at self+0x104 (a0).
GT_FUNCTION(0x08A03354u, func_08A03354, Void, (Game &game, u32 self, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 text_slot = frame.at(4u);
    const u32 format_slot = frame.at(8u);
    const u32 sink = frame.at(0xCu);
    const u32 empty_text = 0x08D74FD0u + 0xCu;
    const u32 target = self + 0x104u;
    const u32 vtable = word(game, object);
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), empty_text);
    put(game, format_slot, empty_text);
    put(game, sink, 0x08CCD9D8u);
    put(game, frame.at(0x18u), format_slot);
    call_pointer(game, word(game, vtable + 8u), {object, sink, vtable});
    const u32 sink_text = word(game, frame.at(0x10u));
    put(game, sink, 0x08CCD990u);
    release_string_355(game.rt, game.ctx, sink_text, frame.at(2u));
    func_089ECF44(game, text_slot, object, format_slot);
    func_08B855E0(game, target, text_slot);
    release_string_355(game.rt, game.ctx, word(game, text_slot), frame.at(1u));
    const u32 format_text = word(game, format_slot);
    release_string_355(game.rt, game.ctx, format_text, frame.at(0u));
}

// Reads two floats of `object` (a1) and passes them, as the last half of a {0, 0, first, second} record, to its virtual +0x10C.
GT_FUNCTION(0x08A073E0u, func_08A073E0, Void, (Game &game, u32, u32 object)) {
    Frame frame(game, 0x30u);
    const float first = func_089A8B68(game, object);
    const float second = func_089A8B80(game, object);
    const u32 vtable = word(game, object);
    put_float(game, frame.at(8u), first);
    put_float(game, frame.at(0xCu), second);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    const u32 method = word(game, vtable + 0x10Cu);
    low_word_before(game, 0x08C90000u);  // v0 holds the upper half of the global's address when the method starts
    call_address(game, method, {object, word(game, 0x08C8CC00u), 2u, frame.at(0u), 0u, 0u});
}

// Builds into `result` (a0) from the name that 0x08B20968 gives for bits 6-7 of record+0x1A0 (a1 = record); returns `result`.
GT_FUNCTION(0x08A08384u, func_08A08384, Void, (Game &game, u32 result, u32 record)) {
    Frame frame(game, 0x20u);
    const u32 names = frame.at(4u);
    func_08B20920(game, names, 0x08C8DDACu);
    const u32 name = func_08B20968(game, names, bit_field(word(game, record + 0x1A0u), 6u, 2u));
    func_08B85EB8(game, result, name, frame.at(0u));
}

// Returns the first of the three values that 0x08A0AD9C gives for the object.
GT_FUNCTION(0x08A0ADE8u, func_08A0ADE8, Float, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    func_08A0AD9C(game, object, frame.at(0u), frame.at(4u), frame.at(8u));
    return float_at(game, frame.at(0u));
}

// Returns the second of the three values that 0x08A0AD9C gives for the object.
GT_FUNCTION(0x08A0AE10u, func_08A0AE10, Float, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    func_08A0AD9C(game, object, frame.at(0u), frame.at(4u), frame.at(8u));
    return float_at(game, frame.at(4u));
}

} // namespace gt::game

GT_DECOMP(0x08A05FA4u, gt::game::st_089FD1BC::func_08A05FA4, gt::ReturnKind::Word);
