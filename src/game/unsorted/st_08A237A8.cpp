// Structured rewrites of functions from 08A237A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A237A8 {

using namespace gt::game::structured;

namespace {

// Drops one reference to a library string (count at characters-4, record header at characters-0xC); the shared empty
// string 0x08D74FD0 is left alone. scratch is the stack byte the deallocation call receives.
static void release_string_360(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 scratch) {
    const u32 record = characters - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (record == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {record, scratch});
    }
}
// Destroys and frees the object whose pointer is stored at `field`, if any, then clears the pointer.
static void delete_pointee_360(Runtime &rt, AllegrexContext &ctx, u32 field) {
    const u32 pointee = word(rt, field);
    give(ctx, pointee);
    if (pointee == 0u) return;
    call(rt, ctx, 0x08ABB678u, {pointee});
    call(rt, ctx, 0x08ABB5F0u, {word(rt, field)});
    put(rt, field, 0u);
}

} // namespace

// If the object (argument 0) has a buffer at +0x6C: calls 0x08AB9144 on the object, frees the buffer and clears the pointer.
void func_08A237A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 buffer = word(rt, self + 0x6Cu);
    give(ctx, buffer);
    if (buffer != 0u) {
        call(rt, ctx, 0x08AB9144u, {self, 0u, 0u});
        call(rt, ctx, guest::free, {word(rt, self + 0x6Cu)});
        put(rt, self + 0x6Cu, 0u);
    }
}

// Replaces the object's +0x6C buffer by a new one aligned to 0x80 with the size in argument 1, then tail-calls 0x08AB9144
// with the object, the buffer and the size.
void func_08A237EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 size = argument(ctx, 1);
    u32 buffer;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A237A8u, {self});
        buffer = call(rt, ctx, guest::memalign, {0x80u, size});
        put(rt, self + 0x6Cu, buffer);
    }
    tail_call(ctx, 0x08AB9144u, {self, buffer, size});
}

// When the object's +0x58 pointer is set, deletes what its +0x5C and +0x60 pointers hold.
void func_08A23838(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 field_58 = word(rt, object + 0x58u);
    give(ctx, field_58);
    if (field_58 == 0u) return;
    delete_pointee_360(rt, ctx, object + 0x5Cu);
    delete_pointee_360(rt, ctx, object + 0x60u);
}

// When argument 2 is positive: 0x08A23C8C builds a holder on the stack, the object at *argument 3 has its virtual +0x3C
// called, and 0x08A23A1C gets the held pointer with that result.
void func_08A23E10(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 object_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(count) <= 0) return;
    call(rt, ctx, 0x08A23C8Cu, {frame.at(0u), argument(ctx, 1), count, object_slot});
    const u32 held = word(rt, frame.at(0u));
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CAACE0u});
    const u32 object = word(rt, object_slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAACC8u});
    const u32 value = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08A23A1Cu, {held, value});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Constructor of the object in argument 0: its two list links (+0x10, +0x34), vtables, default fields and the resource
// 0x08ABB9E8 returns at +0x58; both links then point back to the object.
void func_08A24D04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first_link = self + 0x10u;
    call(rt, ctx, 0x08AB9270u, {self});
    const u32 second_link = self + 0x34u;
    call(rt, ctx, 0x08AB9284u, {first_link});
    call(rt, ctx, 0x08AB9284u, {second_link});
    const u32 vtable = 0x08D74FDCu;
    put(rt, self + 0x68u, vtable);
    put_float(rt, self + 0x88u, 1.0f);
    put(rt, self + 0x58u, 0u);
    put(rt, self + 0x5Cu, 0u);
    put(rt, self + 0x60u, 0u);
    put(rt, self + 0x64u, vtable);
    put(rt, self + 0x6Cu, 0u);
    put(rt, self + 0x70u, 0u);
    put_float(rt, self + 0x74u, 1.0f);
    put(rt, self + 0x78u, 0u);
    put_float(rt, self + 0x7Cu, 1.0f);
    put_float(rt, self + 0x80u, 1.0f);
    put(rt, self + 0x84u, 0u);
    give_float(ctx, 1.0f);
    put(rt, self + 0x58u, call(rt, ctx, 0x08ABB9E8u, {0u}));
    put(rt, first_link + 0x10u, self);
    put(rt, second_link + 0x10u, self);
}

// When argument 1 is positive: gets an owner for argument 2, looks up its language index and sets the unit system at
// 0x08D6950C from it.
void func_08A25428(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(count) <= 0) return;
    call(rt, ctx, 0x08A6C410u, {frame.at(0u), source});
    const u32 owner = word(rt, frame.at(0u));
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CAAFC4u});
    const u32 name = call(rt, ctx, 0x08A6BFFCu, {owner});
    const u32 language = call(rt, ctx, guest::get_language_index, {name});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::set_unit_system_by_language, {0x08D6950Cu, language});
}

// Stores in the holder of argument 0 the value made from the string table (0x08CDEBF8) entry that the word at 0x08D6950C
// selects, releasing the temporary string.
void func_08A26124(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 value = frame.at(8u);
    const u32 index = word(rt, 0x08D6950Cu);
    call(rt, ctx, 0x08B85EB8u, {text, word(rt, 0x08CDEBF8u + index * 4u), frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {value, text});
    if (self != value) call(rt, ctx, guest::holder_reset, {self, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});
    release_string_360(rt, ctx, word(rt, text), frame.at(0u));
}

// Static constructor/destructor dispatch: with priority (argument 1) 0xFFFF, phase (argument 0) 1 tail-calls 0x08A26D68
// and phase 0 tail-calls 0x08A26DA8, both on 0x08CF64FC.
void func_08A26E3C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08A26D68u, {0x08CF64FCu});
    } else if (phase == 0u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08A26DA8u, {0x08CF64FCu});
    }
}

// When argument 1 is positive: the object at *argument 2 writes a string (virtual +0xC), 0x08ABDCBC consumes it and the
// string is released.
void func_08A28D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 1);
    const u32 object_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(count) <= 0) return;
    const u32 object = word(rt, object_slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAB54Cu});
    call_virtual(rt, ctx, object, 0xCu, {frame.at(4u), object});
    call(rt, ctx, 0x08ABDCBCu, {word(rt, frame.at(4u))});
    release_string_360(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
}

// Static constructor/destructor dispatch: with priority (argument 1) 0xFFFF, phase (argument 0) 1 constructs the objects
// at 0x08CF6558 and 0x08CF6540, phase 0 destroys them in reverse order.
void func_08A29688(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    if (phase != 1u && phase != 0u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    if (phase == 1u) {
        {
            GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08BDAFB4u, {0x08CF6558u, 0x08CAB9E0u, 0u});
        }
        tail_call(ctx, 0x08C19C20u, {0x08CF6540u, 0x08CAB9ECu});
    } else {
        {
            GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08C19C60u, {0x08CF6540u});
        }
        tail_call(ctx, 0x08BDB080u, {0x08CF6558u});
    }
}

// Stores in the holder of argument 0 the value 0x08A76AAC makes from 0x08CF6ED8.
void func_08A29A4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76AACu, {frame.at(0u), 0x08CF6ED8u});
    if (self != frame.at(0u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08A237A8
} // namespace gt::game

GT_DECOMP(0x08A237A8u, gt::game::st_08A237A8::func_08A237A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A237ECu, gt::game::st_08A237A8::func_08A237EC, gt::ReturnKind::Word);
GT_DECOMP(0x08A23838u, gt::game::st_08A237A8::func_08A23838, gt::ReturnKind::Word);
GT_DECOMP(0x08A23E10u, gt::game::st_08A237A8::func_08A23E10, gt::ReturnKind::Word);
GT_DECOMP(0x08A24D04u, gt::game::st_08A237A8::func_08A24D04, gt::ReturnKind::Word);
GT_DECOMP(0x08A25428u, gt::game::st_08A237A8::func_08A25428, gt::ReturnKind::Word);
GT_DECOMP(0x08A26124u, gt::game::st_08A237A8::func_08A26124, gt::ReturnKind::Word);
GT_DECOMP(0x08A26E3Cu, gt::game::st_08A237A8::func_08A26E3C, gt::ReturnKind::Word);
GT_DECOMP(0x08A28D8Cu, gt::game::st_08A237A8::func_08A28D8C, gt::ReturnKind::Word);
GT_DECOMP(0x08A29688u, gt::game::st_08A237A8::func_08A29688, gt::ReturnKind::Word);
GT_DECOMP(0x08A29A4Cu, gt::game::st_08A237A8::func_08A29A4C, gt::ReturnKind::Word);
