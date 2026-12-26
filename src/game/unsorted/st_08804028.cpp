// Structured rewrites of functions from 08804028 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The object both factories build: 0x1C bytes, vtable 0x08CB8BD8, members at +0x14 and +0x18, handed to the owner
// through a frame slot.
static u32 create_object_300(Game &game, u32 owner, u32 first, u32 second) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 0x1Cu, 4u);
    func_08A76ACC(game, object);
    put(game, object, 0x08CB8BD8u);
    func_08A80FA4(game, object + 0x14u, first);
    func_08A983E8(game, object + 0x18u, second);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, owner, frame.at(0u));
}

// Runs the static constructor list (cursor at 0x08CDC504) once, then registers 0x08C7C430 with 0x08B76A84 and sets
// the done flag at 0x08CE1400.
GT_FUNCTION(0x08804028u, func_08804028, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 done = u8_at(game, 0x08CE1400u);
    if (done != 0u) {
        return done;
    }
    u32 cursor = word(game, 0x08CDC504u);
    u32 constructor = word(game, cursor);
    while (constructor != 0u) {
        cursor += 4u;
        put(game, 0x08CDC504u, cursor);
        call_address(game, constructor, {});
        cursor = word(game, 0x08CDC504u);
        constructor = word(game, cursor);
    }
    func_08B76A84(game, 0x08C7C430u);
    put8(game, 0x08CE1400u, 1u);
    return 1u;
}

// Static initialiser dispatch: for priority 0xFFFF, phase 1 goes to 0x08B2AFE0 and phase 0 to 0x08B2B020, both with
// the table at 0x08CE141C.
GT_FUNCTION(0x0880451Cu, func_0880451C, Word, (Game &game, u32 phase, u32 priority)) {
    if (priority != 0xFFFFu) return 0xFFFFu;
    if (phase == 1u) {
        return func_08B2AFE0(game, 0x08CE141Cu);
    } else if (phase == 0u) {
        return func_08B2B020(game, 0x08CE141Cu);
    }
    return 0xFFFFu;
}

// Static initialiser dispatch: for priority 0xFFFF, phase 1 goes to 0x08ACFA08 and phase 0 to 0x08ACFCF8, both with
// the table at 0x08CE1F38.
GT_FUNCTION(0x08805034u, func_08805034, Word, (Game &game, u32 phase, u32 priority)) {
    if (priority != 0xFFFFu) return 0xFFFFu;
    if (phase == 1u) {
        return func_08ACFA08(game, 0x08CE1F38u);
    } else if (phase == 0u) {
        return func_08ACFCF8(game, 0x08CE1F38u);
    }
    return 0xFFFFu;
}

// Static initialiser dispatch (phase, priority 0xFFFF): phase 1 builds the objects around 0x08CE27F4 and registers
// 0x08805238, phase 0 goes to 0x08AD09EC.
GT_FUNCTION(0x08805320u, func_08805320, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority != 0xFFFFu) return;
        {
            Frame frame(game, 0x10u);
            func_08AD09AC(game, 0x08CE27F4u);
            func_08AC2B20(game, 0x08CE27F0u, 0x08CE27F4u, 0x08CDC5ACu);
        }
        func_08AC2B64(game, 0x08CE27E8u, 0x08805238u, 0u);
    } else if (phase == 0u) {
        if (priority == 0xFFFFu) func_08AD09EC(game, 0x08CE27F4u);
    }
}

// (unused, a1 = key, a2 = count, a3 = object slot): if count > 0, asks the object for an index (virtual +0x3C) and
// writes it, with its word of the table at 0x08C87CEC, into the record found for the key.
GT_FUNCTION(0x08806558u, adhoc_init_0021D8_setRank, Void, (Game &game, u32, u32 key, s32 count, u32 object_slot)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    const u32 object = word(game, object_slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 index = call_virtual(game, object, 0x3Cu, {object}).v0;
    func_08A57854(game, frame.at(0u), key);
    u32 entry = word(game, frame.at(0u));
    if (entry == 0u) gt_core_null_object_check(game);
    u32 record = word(game, entry + 0x1Cu);
    if (record == 0u) {
        entry = word(game, entry + 0x18u);
        if (entry == 0u) gt_core_null_object_check(game);
        record = word(game, entry + 0xCu);
    }
    gt_core_holder_destroy(game, frame.at(0u));
    const u32 table_entry = 0x08C87CECu + index * 4u;
    const u32 value = word(game, table_entry);
    put(game, record, index);
    put(game, record + 4u, value);
}

// (result, a1 = pointer to text): builds a 60-byte value from the text; if its copy starts with a nonzero word,
// assigns the string 0x08CF6ED8 to result, else assigns what 0x08A32350 produces. Returns result.
GT_FUNCTION(0x08808690u, func_08808690, Void, (Game &game, u32 result, u32 text_slot)) {
    Frame frame(game, 0xA0u);
    const u32 built = frame.at(0x50u);
    const u32 copy = frame.at(8u);
    const u32 holder = frame.at(0u);
    func_08B10204(game, built, word(game, text_slot), 1u);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, copy + offset, word(game, built + offset));
    if (word(game, copy) != 0u) {
        func_08A40C14(game, result, 0x08CF6ED8u);
        return;
    }
    func_08A32A94(game, holder);
    const u32 source = word(game, holder);
    u32 item = word(game, frame.at(0x28u));
    if (source == 0u) {
        gt_core_null_object_check(game);
        item = word(game, frame.at(0x28u));
    }
    func_08A32350(game, source, item, word(game, frame.at(0x18u)));
    gt_libc_free(game, item);
    const u32 published = word(game, holder);
    if (published == 0u) gt_core_null_object_check(game);
    func_08A40C24(game, result, published + 0x14u);
    gt_core_holder_destroy(game, holder);
}

// (owner, first, second): creates an object with the two members and hands it to the owner.
GT_FUNCTION(0x08808948u, func_08808948, Void, (Game &game, u32 owner, u32 first, u32 second)) {
    create_object_300(game, owner, first, second);
}

// (owner, first, second): creates an object with the two members and hands it to the owner.
GT_FUNCTION(0x08808CC8u, func_08808CC8, Word, (Game &game, u32 owner, u32 first, u32 second)) {
    return create_object_300(game, owner, first, second);
}

// Initialises self: sends it the text 0x08C98334 (virtual +0x108), installs a new weakly retained object at +0x38 and
// registers its handlers.
GT_FUNCTION(0x0880AFACu, func_0880AFAC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 handler = word(game, word(game, self) + 0x108u);
    func_08B85EB8(game, frame.at(4u), 0x08C98334u, frame.at(1u));
    call_pointer(game, handler, {self, frame.at(4u)});
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u && signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, header);
    }
    const u32 object = func_08965B18(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, object);
    func_08B8850C(game, self, 0x08CF6F14u, 0x0880B53Cu);
    func_08B87108(game, self, 0x08C9839Cu, 0x0880AD64u);
    func_08B87108(game, self, 0x08C983A4u, 0x0880B2D8u);
    func_08B87108(game, self, 0x08C983ACu, 0x0880AE0Cu);
    return func_08B87108(game, self, 0x08C983B0u, 0x0880B0F8u);
}

// Constructs self: vtables, a zeroed 28-byte block at +0xE8 and at +0xEC the global at 0x08D75000, which is set up
// when 0x08B6441C answers non-zero for the guard byte at 0x08D74FF8.
GT_FUNCTION(0x0880B41Cu, func_0880B41C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_0896BDF8(game, self);
    put(game, self, 0x08CBA3A0u);
    put(game, self + 0x38u, 0x08CBA5D8u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x1Cu));
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    put8(game, block + 8u, 0u);
    for (u32 i = 0u; i < 4u; ++i) put(game, block + 0xCu + i * 4u, 0u);
    put(game, self + 0xE8u, block);
    const u32 guard = 0x08D74FF8u;
    const u32 global = 0x08D75000u;
    if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, global, 0x08CBCBD0u);
        func_08B64494(game, guard);
    }
    put(game, self + 0xECu, global);
}

// (self, value): runs 0x0886923C and 0x088692E8 on the member at +0x30, then stores value at +0x200.
GT_FUNCTION(0x0880B5E8u, func_0880B5E8, Word, (Game &game, u32 self, u32 value)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_0886923C(game);
    result = func_088692E8(game, self + 0x30u);
    put(game, self + 0x200u, value);
    return result;
}

} // namespace gt::game
