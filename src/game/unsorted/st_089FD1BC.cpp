// Structured rewrites of functions from 089FD1BC on, in address order (each was a register-style body before; same address, same behaviour).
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

// Sets up `self`: calls its virtual +0x108 with a name, replaces the weakly held object at +0x38 with a new one, registers two handlers.
void func_089FD1BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call_with_name_355(rt, ctx, self, 0x08CA878Cu, frame.at(4u), frame.at(1u), frame.at(0u));
    const u32 made = call(rt, ctx, 0x089BA3DCu);
    if (made != 0u) call(rt, ctx, guest::object_retain_weak, {made});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, made);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x089FCE88u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x089FD0D8u});
}

// Sets up `self`: calls its virtual +0x108 with a name, replaces the weakly held object at +0x38 with a new one, registers three handlers.
void func_089FDE5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call_with_name_355(rt, ctx, self, 0x08CA8818u, frame.at(4u), frame.at(1u), frame.at(0u));
    const u32 made = call(rt, ctx, 0x08A76A94u);
    if (made != 0u) call(rt, ctx, guest::object_retain_weak, {made});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, made);
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CA8820u, 0x089FDC8Cu, 0u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA8828u, 0x089FDD0Cu, 0x089FDD0Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA8834u, 0x089FDBBCu});
}

// Mode dispatcher (a2 = mode, a3 = value): mode 0 runs 0x089B8BA0 on the object's member +0x78, mode 1 passes a holder made from the value
// to the object's virtual +0x1D4. The object comes from 0x089FF65C; other modes do nothing.
void func_089FFB74(Runtime &rt, AllegrexContext &ctx) {
    const u32 second_argument = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 object_holder = frame.at(0u);
    if (mode == 0u) {
        call(rt, ctx, 0x089FF65Cu, {object_holder, second_argument, mode, value});
        const u32 object = word(rt, object_holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8A30u});
        call(rt, ctx, 0x089B8BA0u, {object + 0x78u});
        call(rt, ctx, guest::holder_destroy, {object_holder});
        return;
    }
    give(ctx, 1u);  // the constant the mode is compared with
    if (mode != 1u) return;
    const u32 value_holder = frame.at(4u);
    call(rt, ctx, 0x089FF65Cu, {object_holder, second_argument, mode, value});
    call(rt, ctx, 0x089AB370u, {value_holder, value});
    const u32 object = word(rt, object_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8A30u});
    call_virtual(rt, ctx, object, 0x1D4u, {object, word(rt, value_holder)});
    call(rt, ctx, guest::holder_destroy, {value_holder});
    call(rt, ctx, guest::holder_destroy, {object_holder});
}

// Calls virtual +0x22C (with the two float arguments) on every object of the list at self+0xF4, then 0x0896ABF4 on self with the same floats.
void func_08A004F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        for (u32 child = word(rt, self + 0xF4u); child != 0u; child = call(rt, ctx, 0x08968A38u, {child})) {
            call_virtual(rt, ctx, child, 0x22Cu, {child}, {x, y});
        }
    }
    // A call after the frame is closed, not tail_call: the callee takes two float arguments.
    call(rt, ctx, 0x0896ABF4u, {self}, {x, y});
}

// Bounding box of the children of `object` (list at +0xF4) that have flag 0x1000 in +0xE0; its width and height are given to the object
// with 0x0896A9C4.
void func_08A00E2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 height_slot = frame.at(0u), width_slot = frame.at(4u);
    float left = 0.0f, top = 0.0f, width = 0.0f, height = 0.0f;
    for (u32 child = word(rt, object + 0xF4u); child != 0u; child = call(rt, ctx, 0x08968A38u, {child})) {
        const u32 flags = word(rt, child + 0xE0u) & 0x1000u;
        give(ctx, flags);
        if (flags == 0u) continue;
        put(rt, frame.at(0x10u), 0u);
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x18u), 0u);
        put(rt, frame.at(0x1Cu), 0u);
        const u32 vtable = word(rt, child);
        give(ctx, vtable);
        call(rt, ctx, word(rt, vtable + 0x1A8u), {child, frame.at(0x18u), frame.at(0x1Cu)});
        put(rt, height_slot, 0u);
        put(rt, width_slot, 0u);
        call(rt, ctx, 0x0896A9C4u, {child, height_slot, width_slot, 0u, 0u});
        const float x = float_at(rt, frame.at(0x10u));
        const float new_left = left < x ? left : x;
        const float y = float_at(rt, frame.at(0x14u));
        const float new_top = top < y ? top : y;
        float right = width + left;
        const float child_right = x + float_at(rt, frame.at(0x18u));
        if (right < child_right) right = child_right;
        float bottom = top + height;
        const float child_bottom = y + float_at(rt, frame.at(0x1Cu));
        if (bottom < child_bottom) bottom = child_bottom;
        width = right - new_left;
        height = bottom - new_top;
        top = new_top;
        left = new_left;
    }
    put_float(rt, width_slot, width);
    put_float(rt, height_slot, height);
    call(rt, ctx, 0x0896A9C4u, {object, 0u, 0u, width_slot, height_slot});
}

// Under the lock at 0x08CF5D34, rebuilds the string held at self+0x108 from the text at +0x104 (when `force` is set or nothing is held yet),
// then sets the word +0x114 to 1.
void func_08A02110(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 force = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 lock = 0x08CF5D34u;
    call(rt, ctx, guest::heap_lock, {lock});
    if (force != 0u || word(rt, self + 0x108u) == 0u) {
        const u32 held = self + 0x108u;
        const u32 source = self + 0x104u;
        if (word(rt, word(rt, source) - 0xCu) != 0u) {
            const u32 made_holder = frame.at(4u);
            const u32 made = call(rt, ctx, 0x089BD4DCu, {self, 0x08CF6ED8u});
            const u32 flags = word(rt, self + 0x110u);
            call(rt, ctx, 0x089A50A0u,
                 {made_holder, made, source, bit_field(flags, 3u, 1u), bit_field(flags, 2u, 1u), bit_field(flags, 1u, 1u)});
            if (held != made_holder) call(rt, ctx, guest::holder_reset, {held, word(rt, made_holder)});
            call(rt, ctx, guest::holder_destroy, {made_holder});
        } else {
            const u32 empty_holder = frame.at(0u);
            call(rt, ctx, 0x089E4C14u, {empty_holder, 0x08CF6ED8u});
            if (held != empty_holder) call(rt, ctx, guest::holder_reset, {held, word(rt, empty_holder)});
            call(rt, ctx, guest::holder_destroy, {empty_holder});
        }
    }
    put(rt, self + 0x114u, 1u);
    give(ctx, 1u);
    call(rt, ctx, guest::heap_unlock, {lock});
}

// Has `object` (a1) fill a stack-built formatter through its virtual +8, turns that into a string with 0x089ECF44 and stores it in the
// string at self+0x104 (a0).
void func_08A03354(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 text_slot = frame.at(4u);
    const u32 format_slot = frame.at(8u);
    const u32 sink = frame.at(0xCu);
    const u32 empty_text = 0x08D74FD0u + 0xCu;
    const u32 target = self + 0x104u;
    const u32 vtable = word(rt, object);
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), empty_text);
    put(rt, format_slot, empty_text);
    put(rt, sink, 0x08CCD9D8u);
    put(rt, frame.at(0x18u), format_slot);
    call_pointer(rt, ctx, word(rt, vtable + 8u), {object, sink, vtable});
    const u32 sink_text = word(rt, frame.at(0x10u));
    put(rt, sink, 0x08CCD990u);
    release_string_355(rt, ctx, sink_text, frame.at(2u));
    call(rt, ctx, 0x089ECF44u, {text_slot, object, format_slot});
    call(rt, ctx, 0x08B855E0u, {target, text_slot});
    release_string_355(rt, ctx, word(rt, text_slot), frame.at(1u));
    const u32 format_text = word(rt, format_slot);
    give(ctx, format_text);
    release_string_355(rt, ctx, format_text, frame.at(0u));
}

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

// Reads two floats of `object` (a1) and passes them, as the last half of a {0, 0, first, second} record, to its virtual +0x10C.
void func_08A073E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const float first = call_float(rt, ctx, 0x089A8B68u, {object});
    const float second = call_float(rt, ctx, 0x089A8B80u, {object});
    const u32 vtable = word(rt, object);
    put_float(rt, frame.at(8u), first);
    put_float(rt, frame.at(0xCu), second);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    const u32 method = word(rt, vtable + 0x10Cu);
    give(ctx, 0x08C90000u);  // v0 holds the upper half of the global's address when the method starts
    call(rt, ctx, method, {object, word(rt, 0x08C8CC00u), 2u, frame.at(0u), 0u, 0u});
}

// Builds into `result` (a0) from the name that 0x08B20968 gives for bits 6-7 of record+0x1A0 (a1 = record); returns `result`.
void func_08A08384(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 names = frame.at(4u);
    call(rt, ctx, 0x08B20920u, {names, 0x08C8DDACu});
    const u32 name = call(rt, ctx, 0x08B20968u, {names, bit_field(word(rt, record + 0x1A0u), 6u, 2u)});
    call(rt, ctx, 0x08B85EB8u, {result, name, frame.at(0u)});
    give(ctx, result);
}

// Returns the first of the three values that 0x08A0AD9C gives for the object.
void func_08A0ADE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A0AD9Cu, {object, frame.at(0u), frame.at(4u), frame.at(8u)});
    give_float(ctx, float_at(rt, frame.at(0u)));
}

// Returns the second of the three values that 0x08A0AD9C gives for the object.
void func_08A0AE10(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A0AD9Cu, {object, frame.at(0u), frame.at(4u), frame.at(8u)});
    give_float(ctx, float_at(rt, frame.at(4u)));
}

} // namespace st_089FD1BC
} // namespace gt::game

GT_DECOMP(0x089FD1BCu, gt::game::st_089FD1BC::func_089FD1BC, gt::ReturnKind::Word);
GT_DECOMP(0x089FDE5Cu, gt::game::st_089FD1BC::func_089FDE5C, gt::ReturnKind::Word);
GT_DECOMP(0x089FFB74u, gt::game::st_089FD1BC::func_089FFB74, gt::ReturnKind::Word);
GT_DECOMP(0x08A004F8u, gt::game::st_089FD1BC::func_08A004F8, gt::ReturnKind::Word);
GT_DECOMP(0x08A00E2Cu, gt::game::st_089FD1BC::func_08A00E2C, gt::ReturnKind::Word);
GT_DECOMP(0x08A02110u, gt::game::st_089FD1BC::func_08A02110, gt::ReturnKind::Word);
GT_DECOMP(0x08A03354u, gt::game::st_089FD1BC::func_08A03354, gt::ReturnKind::Word);
GT_DECOMP(0x08A05FA4u, gt::game::st_089FD1BC::func_08A05FA4, gt::ReturnKind::Word);
GT_DECOMP(0x08A073E0u, gt::game::st_089FD1BC::func_08A073E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A08384u, gt::game::st_089FD1BC::func_08A08384, gt::ReturnKind::Word);
GT_DECOMP(0x08A0ADE8u, gt::game::st_089FD1BC::func_08A0ADE8, gt::ReturnKind::Float);
GT_DECOMP(0x08A0AE10u, gt::game::st_089FD1BC::func_08A0AE10, gt::ReturnKind::Float);
