// Structured rewrites of functions from 08856EF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08856EF8 {

using namespace gt::game::structured;

namespace {

// Allocates a part of `size` bytes, constructs it with `constructor` and stores it at `offset` of the object `self` points to.
static void attach_part_019(Runtime &rt, AllegrexContext &ctx, u32 self, u32 size, u32 constructor, u32 offset) {
    const u32 object = word(rt, self);
    const u32 part = call(rt, ctx, 0x08B62344u, {size});
    call(rt, ctx, constructor, {part});
    put(rt, object + offset, part);
}

} // namespace

} // namespace st_08856EF8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08856EF8;

// The script accessor of one tuning value of a car: with `writing` clear it boxes what `getter` gives into `result`,
// else it passes the number held by `holder` to `setter`.
static u32 quicktune_attribute_019(Game &game, u32 result, u32 a1, u32 writing, u32 holder, u32 getter, u32 setter) {
    Frame frame(game, 0x20u);
    if (writing == 0u) {
        const u32 handle = frame.at(4u);
        func_088547C4(game, handle, a1);
        const u32 owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 parameter = func_08854678(game, owner);
        const u32 value = call_address(game, getter, {parameter}).v0;
        const u32 boxed = frame.at(8u);
        adhoc_new_integer_object(game, boxed, value);
        const u32 body = word(game, boxed);
        if (result != boxed) gt_core_holder_reset(game, result, body);
        gt_core_holder_destroy(game, boxed);
        return gt_core_holder_destroy(game, handle);
    }
    const u32 handle = frame.at(0u);
    func_088547C4(game, handle, a1);
    const u32 owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 parameter = func_08854678(game, owner);
    const u32 number = word(game, holder);
    if (number == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, number, 0x3Cu, {number}).v0;
    call_address(game, setter, {parameter, value});
    return gt_core_holder_destroy(game, handle);
}

// Script attribute quicktune_power: a2 = 0 reads it into the holder a0, else writes it from the holder a3.
GT_FUNCTION(0x08856EF8u, MCarParameter_quicktune_power, Word, (Game &game, u32 result, u32 a1, u32 writing, u32 holder)) {
    return quicktune_attribute_019(game, result, a1, writing, holder, guest::quicktune_power, guest::set_quicktune_power);
}

// Script attribute quicktune_weight: a2 = 0 reads it into the holder a0, else writes it from the holder a3.
GT_FUNCTION(0x08856FF8u, MCarParameter_quicktune_weight, Word, (Game &game, u32 result, u32 a1, u32 writing, u32 holder)) {
    return quicktune_attribute_019(game, result, a1, writing, holder, guest::quicktune_weight, guest::set_quicktune_weight);
}

// Script attribute quicktune_maxspeed: a2 = 0 reads it into the holder a0, else writes it from the holder a3.
GT_FUNCTION(0x088570F8u, MCarParameter_quicktune_maxspeed, Word, (Game &game, u32 result, u32 a1, u32 writing, u32 holder)) {
    return quicktune_attribute_019(game, result, a1, writing, holder, guest::quicktune_maxspeed, guest::set_quicktune_maxspeed);
}

// Sets up the object a0: passes it a temporary string through its virtual +0x108, takes a weak reference to the object
// 0x08A76A94 gives (kept at +0x38) and registers three handlers.
GT_FUNCTION(0x08858AC4u, func_08858AC4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(game, word(game, self) + 0x108u);
    func_08B85EB8(game, text, 0x08C9E5D0u, frame.at(1u));
    call_address(game, method, {self, text});
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
        if (uses <= 0) func_08B8542C(game, header);
    }
    const u32 shared = func_08A76A94(game);
    if (shared != 0u) gt_core_object_retain_weak(game, shared);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, shared);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08858D90u);
    func_08B87108(game, self, 0x08C9E5DCu, 0x08858958u);
    return func_08B87108(game, self, 0x08C9E5E8u, 0x08858870u);
}

// MRaceOperator::clear: under the mutex at a0 + 8, resets the fields of the object a0 points to, its parts, its helper at
// +0x78 and its four 0x188-byte entries.
GT_FUNCTION(0x0885C3C8u, RaceOperator_clear, Word, (Game &game, u32 self)) {
    const u32 mutex = self + 8u;
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, mutex);
        // The object pointer is read again for every store: a store can alias it.
        put(game, word(game, self) + 4u, 0u);
        put(game, word(game, self) + 8u, 0u);
        put(game, word(game, self) + 0xCu, 1u);
        put8(game, word(game, self) + 0x14u, 0u);
        put8(game, word(game, self) + 0x16u, 0u);
        put8(game, word(game, self) + 0x15u, 0u);
        put8(game, word(game, self) + 0x17u, 0u);
        put8(game, word(game, self) + 0x18u, 0u);
        put(game, word(game, self) + 0x10u, 0xFFFFFFFFu);
        put8(game, word(game, self) + 0x19u, 0u);
        const u32 object = word(game, self);
        put(game, object + 0x2Cu, 0xFFFFFFFFu);
        put(game, object + 0x28u, 0xFFFFFFFFu);
        const u32 first_owner = word(game, self);
        func_088D5AFC(game, word(game, first_owner + 0x7Cu));
        func_0889406C(game, word(game, word(game, self) + 0x80u));
        func_08893D08(game, word(game, word(game, self) + 0x84u));
        func_088D43E4(game, word(game, word(game, self) + 0x88u));
        const u32 helper = word(game, word(game, self) + 0x78u);
        if (helper != 0u) {
            const u32 held = word(game, helper + 4u);
            if (held != 0u) {
                call_virtual(game, held, 0u, {held, word(game, helper)});
                put(game, helper + 4u, 0u);
                put(game, helper, 0u);
            }
            func_08B64654(game, helper);
        }
        put(game, word(game, self) + 0x78u, 0u);
        for (u32 offset = 0u; offset != 0x620u; offset += 0x188u) {
            func_0885D5E0(game, word(game, word(game, self)) + offset);
        }
        u32 address = 0u;
        for (u32 index = 0u; index != 2u; ++index) {
            address = word(game, self) + index * 4u;
            put(game, address + 0x1Cu, 0xFFFFFFFFu);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

// Constructor of the race operator at a0: allocates its 0x138-byte object, four 0x188-byte entries and four parts, then
// clears it with MRaceOperator::clear.
GT_FUNCTION(0x0885C5C0u, func_0885C5C0, Word, (Game &game, u32 self)) {
    u32 cleared = 0u;
    {
        Frame frame(game, 0x20u);
        put(game, self + 4u, 0u);
        func_08B28DCC(game, self + 8u);
        const u32 block = static_cast<u32>(func_08B62344(game, 0x138u));
        put(game, self, block);
        gt_libc_memset(game, block, 0u, 0x138u);
        const u32 root = word(game, self);
        const u32 array = static_cast<u32>(func_08B6461C(game, 0x628u));
        const u32 entries = array + 8u;
        put(game, array + 4u, 4u);
        u32 entry = entries;
        for (s32 left = 4; left != 0; --left) {
            func_0885D720(game, entry);
            entry += 0x188u;
        }
        put(game, root, entries);
        put(game, word(game, self) + 0x78u, 0u);
        const u32 object = word(game, self);
        const u32 manager = func_08B0979C(game);
        const u32 value = func_08B0980C(game, manager);
        put(game, object + 0x8Cu, value);
        attach_part_019(game.rt, game.ctx, self, 8u, 0x088D65DCu, 0x7Cu);
        attach_part_019(game.rt, game.ctx, self, 8u, 0x08894444u, 0x80u);
        attach_part_019(game.rt, game.ctx, self, 8u, 0x08893F7Cu, 0x84u);
        attach_part_019(game.rt, game.ctx, self, 0x88u, 0x088D441Cu, 0x88u);
        cleared = word(game, self);
        put(game, cleared + 0x28u, 0xFFFFFFFFu);
        put(game, cleared + 0x2Cu, 0u);
    }
    return RaceOperator_clear(game, self);
}

// Under the mutex at a0 + 8, adds a record to the table of up to four (a1, a2, the byte a3, t0 and t1 describe it) and
// stamps it with the personal id and its index. Returns the index, or -1 when the table is full.
GT_FUNCTION(0x0885CBCCu, func_0885CBCC, Word, (Game &game, u32 self, u32 source, u32 parameter, u32 a3, u32 entries, u32 extra)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x30u);
    const u32 mutex = self + 8u;
    gt_libc_page_heap_heap_lock(game, mutex);
    const u32 table = word(game, self);
    s32 index = s32_at(game, table + 4u);
    if (index >= 4) {
        index = -1;
    } else {
        const u32 used = static_cast<u32>(index);
        const u32 record = word(game, table) + used * 392u;
        func_0885D480(game, record, source);
        func_0885DAB0(game, record, parameter);
        func_0885DBF4(game, record, flag, entries, extra);
        const u64 id = RaceOperator_personal_id(game, self);
        put(game, record + 0x38u, static_cast<u32>(id));
        put(game, record + 0x3Cu, static_cast<u32>(id >> 32) | (used << 24));
        put(game, word(game, self) + 4u, used + 1u);
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
    return static_cast<u32>(index);
}

// The spare entry a1 (48 bytes each, from +0xB8) of the record a0, or null when its word at +0x118 + 4 * a1 is -1.
GT_FUNCTION(0x0885DA7Cu, func_0885DA7C, Word, (Game &game, u32 record, u32 index)) {
    const u32 state = word(game, record + index * 4u + 0x118u);
    u32 entry = 0u;
    if (state != 0xFFFFFFFFu) entry = record + 0xB8u + index * 48u;
    return entry;
}

// Fills the record a0: copies the car parameter a2 (if any) with the target flag a1, and takes the two entries of the list
// a3 (if any), marking at +0x40 which were taken.
GT_FUNCTION(0x0885DBF4u, func_0885DBF4, Void, (Game &game, u32 record, u32 a1, u32 parameter, u32 list)) {
    const u32 target = a1 & 0xFFu;
    Frame frame(game, 0x30u);
    put8(game, record + 0x16u, 1u);
    if (parameter != 0u) {
        const u32 own = record + 0x50u;
        CarParameter_deep_copy(game, own, parameter);
        put8(game, record + 0x15u, 0u);
        CarParameter_set_target(game, own, target);
        CarParameter_deep_copy(game, record + 0x120u, own);
    } else {
        put8(game, record + 0x15u, 1u);
    }
    if (list != 0u) {
        for (u32 index = 0u; index != 2u; ++index) {
            const u32 item = word(game, list + index * 4u);
            if (item != 0u && parameter != 0u) {
                func_08897470(game, record + 0x58u + index * 0x30u, item);
                put8(game, record + 0x40u + index, 1u);
            } else {
                put8(game, record + 0x40u + index, 0u);
            }
            put(game, record + 0x44u + index * 4u, 0xFFFFFFFFu);
        }
    }
    put(game, record + 0x24u, 0xFFFFFFFFu);
    put(game, record + 0x1Cu, 0xFFFFFFFFu);
    put(game, record + 0x20u, 0xFFFFFFFFu);
}

// The signed byte at +4 of the data of entry a1 (80 bytes each, from +0x4120 of the block a0 points to); a1 itself when
// that byte is -1.
GT_FUNCTION(0x0885E61Cu, func_0885E61C, Word, (Game &game, u32 self, u32 index)) {
    const u32 entry = word(game, self) + index * 80u + 0x4120u;
    const u32 data = entry + word(game, entry + 0x24u);
    const s32 value = s8_at(game, data + 4u);
    return value == -1 ? index : static_cast<u32>(value);
}

} // namespace gt::game
