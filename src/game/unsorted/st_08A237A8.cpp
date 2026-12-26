// Structured rewrites of functions from 08A237A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08A237A8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A237A8;

// If the object (argument 0) has a buffer at +0x6C: calls 0x08AB9144 on the object, frees the buffer and clears the pointer.
GT_FUNCTION(0x08A237A8u, func_08A237A8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 buffer = word(game, self + 0x6Cu);
    if (buffer != 0u) {
        func_08AB9144(game, self, 0u, 0u);
        gt_libc_free(game, word(game, self + 0x6Cu));
        put(game, self + 0x6Cu, 0u);
    }
}

// Replaces the object's +0x6C buffer by a new one aligned to 0x80 with the size in argument 1, then tail-calls 0x08AB9144
// with the object, the buffer and the size.
GT_FUNCTION(0x08A237ECu, func_08A237EC, Void, (Game &game, u32 self, u32 size)) {
    u32 buffer;
    {
        Frame frame(game, 0x10u);
        func_08A237A8(game, self);
        buffer = static_cast<u32>(gt_libc_memalign(game, 0x80u, size));
        put(game, self + 0x6Cu, buffer);
    }
    func_08AB9144(game, self, buffer, size);
}

// When the object's +0x58 pointer is set, deletes what its +0x5C and +0x60 pointers hold.
GT_FUNCTION(0x08A23838u, func_08A23838, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 field_58 = word(game, object + 0x58u);
    if (field_58 == 0u) return;
    delete_pointee_360(game.rt, game.ctx, object + 0x5Cu);
    delete_pointee_360(game.rt, game.ctx, object + 0x60u);
}

// When argument 2 is positive: 0x08A23C8C builds a holder on the stack, the object at *argument 3 has its virtual +0x3C
// called, and 0x08A23A1C gets the held pointer with that result.
GT_FUNCTION(0x08A23E10u, MEngineSound_allocate, Void, (Game &game, u32, u32 a1, u32 count, u32 object_slot)) {
    Frame frame(game, 0x20u);
    if (signed_of(count) <= 0) return;
    func_08A23C8C(game, frame.at(0u), a1);
    const u32 held = word(game, frame.at(0u));
    if (held == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, object_slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
    func_08A23A1C(game, held, value);
    gt_core_holder_destroy(game, frame.at(0u));
}

// Constructor of the object in argument 0: its two list links (+0x10, +0x34), vtables, default fields and the resource
// 0x08ABB9E8 returns at +0x58; both links then point back to the object.
GT_FUNCTION(0x08A24D04u, func_08A24D04, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 first_link = self + 0x10u;
    func_08AB9270(game, self);
    const u32 second_link = self + 0x34u;
    func_08AB9284(game, first_link);
    func_08AB9284(game, second_link);
    const u32 vtable = 0x08D74FDCu;
    put(game, self + 0x68u, vtable);
    put_float(game, self + 0x88u, 1.0f);
    put(game, self + 0x58u, 0u);
    put(game, self + 0x5Cu, 0u);
    put(game, self + 0x60u, 0u);
    put(game, self + 0x64u, vtable);
    put(game, self + 0x6Cu, 0u);
    put(game, self + 0x70u, 0u);
    put_float(game, self + 0x74u, 1.0f);
    put(game, self + 0x78u, 0u);
    put_float(game, self + 0x7Cu, 1.0f);
    put_float(game, self + 0x80u, 1.0f);
    put(game, self + 0x84u, 0u);
    put(game, self + 0x58u, func_08ABB9E8(game, 0u));
    put(game, first_link + 0x10u, self);
    put(game, second_link + 0x10u, self);
}

// When argument 1 is positive: gets an owner for argument 2, looks up its language index and sets the unit system at
// 0x08D6950C from it.
GT_FUNCTION(0x08A25428u, MUnit_SetUnitSystemByLanguage, Void, (Game &game, u32, u32 count, u32 source)) {
    Frame frame(game, 0x20u);
    if (signed_of(count) <= 0) return;
    func_08A6C410(game, frame.at(0u), source);
    const u32 owner = word(game, frame.at(0u));
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 name = func_08A6BFFC(game, owner);
    const u32 language = UnitSystem_get_language_index(game, name);
    gt_core_holder_destroy(game, frame.at(0u));
    UnitSystem_set_unit_system_by_language(game, 0x08D6950Cu, language);
}

// Stores in the holder of argument 0 the value made from the string table (0x08CDEBF8) entry that the word at 0x08D6950C
// selects, releasing the temporary string.
GT_FUNCTION(0x08A26124u, MUnit_GetUnitKeywordOfVelocity, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 value = frame.at(8u);
    const u32 index = word(game, 0x08D6950Cu);
    func_08B85EB8(game, text, word(game, 0x08CDEBF8u + index * 4u), frame.at(1u));
    func_08A6D2D4(game, value, text);
    if (self != value) gt_core_holder_reset(game, self, word(game, value));
    gt_core_holder_destroy(game, value);
    release_string_360(game.rt, game.ctx, word(game, text), frame.at(0u));
}

// Static constructor/destructor dispatch: with priority (argument 1) 0xFFFF, phase (argument 0) 1 tail-calls 0x08A26D68
// and phase 0 tail-calls 0x08A26DA8, both on 0x08CF64FC.
GT_FUNCTION(0x08A26E3Cu, func_08A26E3C, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08A26D68(game, 0x08CF64FCu);
    } else if (phase == 0u) {
        if (priority == 0xFFFFu) return func_08A26DA8(game, 0x08CF64FCu);
    }
    return 0xFFFFu;
}

// When argument 1 is positive: the object at *argument 2 writes a string (virtual +0xC), 0x08ABDCBC consumes it and the
// string is released.
GT_FUNCTION(0x08A28D8Cu, MProductInformation_SetGameProductNumberShort, Void, (Game &game, u32, u32 count, u32 object_slot)) {
    Frame frame(game, 0x20u);
    if (signed_of(count) <= 0) return;
    const u32 object = word(game, object_slot);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {frame.at(4u), object});
    func_08ABDCBC(game, word(game, frame.at(4u)));
    release_string_360(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
}

// Static constructor/destructor dispatch: with priority (argument 1) 0xFFFF, phase (argument 0) 1 constructs the objects
// at 0x08CF6558 and 0x08CF6540, phase 0 destroys them in reverse order.
GT_FUNCTION(0x08A29688u, func_08A29688, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase != 1u && phase != 0u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    if (phase == 1u) {
        {
            Frame frame(game, 0x10u);
            func_08BDAFB4(game, 0x08CF6558u, 0x08CAB9E0u, 0u);
        }
        return func_08C19C20(game, 0x08CF6540u, 0x08CAB9ECu);
    } else {
        {
            Frame frame(game, 0x10u);
            func_08C19C60(game, 0x08CF6540u);
        }
        return func_08BDB080(game, 0x08CF6558u);
    }
}

// Stores in the holder of argument 0 the value 0x08A76AAC makes from 0x08CF6ED8.
GT_FUNCTION(0x08A29A4Cu, MSystemConfiguration_GetDisplayResolution, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_08A76AAC(game, frame.at(0u), 0x08CF6ED8u);
    if (self != frame.at(0u)) gt_core_holder_reset(game, self, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
