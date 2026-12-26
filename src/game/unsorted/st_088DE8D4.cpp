// Structured rewrites of functions from 088DE8D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DE8D4 {

using namespace gt::game::structured;

namespace {

// Allocates and constructs the 0x5C0-byte object for a kind (0x10 or 0x100); any other kind gives null.
static u32 make_of_kind_039(Runtime &rt, AllegrexContext &ctx, u32 kind) {
    if (kind != 0x10u && kind != 0x100u) return 0u;
    const u32 object = call(rt, ctx, 0x08B62344u, {0x5C0u});
    if (kind == 0x10u) {
        call(rt, ctx, 0x088EB088u, {object, 1u});
    } else {
        call(rt, ctx, 0x088EAA7Cu, {object});
    }
    return object;
}

} // namespace

} // namespace st_088DE8D4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088DE8D4;

// Updates record `index` (760 bytes each, table at object+0xC0) of the object unless its state at +4 is 3.
// Returns 0 when it is 3 or 0x088DE24C answers 0, else 1.
GT_FUNCTION(0x088DE8D4u, func_088DE8D4, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 record = word(game, object + 0xC0u) + index * 760u;
    if (word(game, record + 4u) == 3u) {
        return 0u;
    }
    if (func_088DE24C(game, object, 0u, 0u) == 0u) {
        return 0u;
    }
    func_088DB3CC(game, object, index);
    const u32 field_640 = word(game, object + 0x640u);
    if (field_640 != 0u && word(game, record + 0x1Cu) == 0u) func_088E46BC(game, field_640, index);
    if (u8_at(game, record + 0x2B4u) != 0u) {
        put(game, record + 0x2C8u, 3u);
        const u32 field_90 = word(game, object + 0x90u);
        const u32 field_94 = word(game, object + 0x94u);
        const u64 result = func_088D9C24(game, object, 0u, field_90, field_94);
        put(game, record + 0x2D0u, static_cast<u32>(result));
        put(game, record + 0x2D4u, static_cast<u32>(result >> 32));
        put8(game, record + 0x2B4u, 0u);
    }
    func_088D9BBC(game, object, 0u, 0u);
    const u32 field_14C = word(game, object + 0x14Cu);
    if (field_14C != 0u) func_088F8A20(game, field_14C, index);
    return 1u;
}

// Walks the object's entries (0x2F8 bytes, table at +0xC0) if the list at +0x65C has room for 0x088DAA8C's count.
// Returns 1 when 0x088E884C accepted at least one entry, else 0.
GT_FUNCTION(0x088DF220u, func_088DF220, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 list = object + 0x65Cu;
    const u32 list_end = word(game, list + 4u);
    const u32 list_begin = word(game, object + 0x65Cu);
    const s32 room = signed_of(list_end - list_begin) >> 4;
    if (room < signed_of(func_088DAA8C(game, object))) {
        return;
    }
    u32 found = 0u;
    u32 offset = 0u;
    for (s32 index = 0; index < signed_of(func_088D9F80(game, object)); ++index, offset += 0x2F8u) {
        const u32 entry = word(game, object + 0xC0u) + offset;
        if (u8_at(game, entry + 0x11u) != 0u) {
            func_088E8108(game, entry);
        } else if (u8_at(game, entry + 0x10u) == 0u) {
            const u32 key = func_088E7F14(game, entry);
            if (key != 0xFFFFFFFFu) {
                const u32 slot = word(game, list) + key * 16u;
                if (func_088E884C(game, entry, slot, key, list + 0xCu) != 0u) found = 1u;
            }
        }
    }
}

// Copies to `out` (a2) the four words that record `index` (a1) of object a0 answers through its child's virtual
// getter (+0x40 when the flag a3 is set, else +0x38). Returns 1, or 0 when the index or the child is missing.
GT_FUNCTION(0x088E060Cu, func_088E060C, Word, (Game &game, u32 object, u32 index, u32 out, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x20u);
    if (signed_of(index) < 0 || !(signed_of(index) < signed_of(func_088D9F80(game, object)))) {
        return 0u;
    }
    const u32 child = word(game, word(game, object + 0xC0u) + index * 760u + 0xCu);
    if (child == 0u) {
        return 0u;
    }
    const u32 quad = call_virtual(game, child, flag != 0u ? 0x40u : 0x38u, {child}).v0;
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, out + offset, word(game, quad + offset));
    return 1u;
}

// When object+0x5D0 and +0x5D4 are set, visits the records of the list 0x088FE398 gives for object+0x14 and hands
// every 0x30-byte entry of each record with a non-negative state to 0x088E0984.
GT_FUNCTION(0x088E0A58u, func_088E0A58, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    if (word(game, object + 0x5D0u) == 0u || word(game, object + 0x5D4u) == 0u) {
        return;
    }
    const u32 list = func_088FE398(game, word(game, object + 0x14u));
    if (list == 0u) return;
    const s32 count = s32_at(game, list + 0x10u);
    if (count <= 0) {
        return;
    }
    s32 index = 0;
    do {
        const u32 record = word(game, list + 0x14u) + static_cast<u32>(index) * 0x20u;
        const u32 state = func_088FE620(game, word(game, object + 0x14u), word(game, record + 4u));
        if (signed_of(state) >= 0) {
            u32 offset = 0u;
            for (s32 item = 0; item < s32_at(game, record + 8u); ++item, offset += 0x30u) {
                const u32 entry = word(game, record + 0xCu) + offset;
                func_088E0984(game, object, state, entry, entry + 0x10u, 0u, 0u);
            }
        }
        ++index;
    } while (index < s32_at(game, list + 0x10u));
}

// If the owner's list (+0x65C..+0x660) has room, stamps each pending entry (+0x77C, 0x38 bytes) with the time and,
// when 0x088E8348 accepts its state (+0xC0, 0x2F8 bytes), queues task 0x088DCFD0 for it on +0x718 and marks it done.
GT_FUNCTION(0x088E1404u, func_088E1404, Void, (Game &game, u32 owner)) {
    Frame frame(game, 0x40u);
    const u32 list_end = word(game, owner + 0x660u);
    const u32 list_begin = word(game, owner + 0x65Cu);
    const s32 room = signed_of(list_end - list_begin) >> 4;
    if (room < signed_of(func_088DAA8C(game, owner))) return;
    const u32 lock = owner + 0xC8u;
    u32 state_offset = 0u;
    u32 entry_offset = 0u;
    for (s32 index = 0; index < signed_of(func_088D9F80(game, owner));
         ++index, state_offset += 0x2F8u, entry_offset += 0x38u) {
        const u32 entry = word(game, owner + 0x77Cu) + entry_offset;
        const u32 state = word(game, owner + 0xC0u) + state_offset;
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 id = word(game, entry + 0x20u);
        const bool pending = u8_at(game, entry + 0x2Cu) == 0u && id != 0xFFFFFFFFu;
        gt_libc_page_heap_heap_unlock(game, lock);
        if (!pending) continue;
        const u32 stamp_low = word(game, entry + 0x30u);
        const u32 stamp_high = word(game, entry + 0x34u);
        if (stamp_low == 0xFFFFFFFFu && stamp_high == 0xFFFFFFFFu) {
            const u64 now = func_08B2E05C(game);
            put(game, entry + 0x30u, static_cast<u32>(now));
            put(game, entry + 0x34u, static_cast<u32>(now >> 32));
        }
        if (func_088E8348(game, state) == 0u) {
            func_08B2E05C(game);
            continue;
        }
        put(game, frame.at(8u), 0x088DCFD0u);
        put(game, frame.at(0xCu), entry);
        func_08B1A338(game, frame.at(0u), owner + 0x718u, frame.at(8u));
        release_block(game, word(game, frame.at(4u)));
        put8(game, entry + 0x2Cu, 1u);
    }
}

// Builds up to two objects for the kinds 0x08B092F0 and 0x08B09308 answer (the second stands in when the first is 0)
// and returns the 8-byte wrapper 0x088E4114 makes of them, or 0 without a first object.
GT_FUNCTION(0x088E3FB8u, func_088E3FB8, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    u32 primary_kind = func_08B092F0(game);
    u32 secondary_kind = func_08B09308(game);
    bool fell_back = false;
    if (primary_kind == 0u) {
        primary_kind = secondary_kind;
        fell_back = true;
        secondary_kind = 0u;
    }
    const u32 primary = make_of_kind_039(game.rt, game.ctx, primary_kind);
    const u32 secondary = make_of_kind_039(game.rt, game.ctx, secondary_kind);
    if (primary != 0u && fell_back) put(game, primary + 0x534u, 1u);
    if (secondary != 0u) put(game, secondary + 0x534u, 2u);
    u32 wrapper = 0u;
    if (primary != 0u) {
        wrapper = static_cast<u32>(func_08B62344(game, 8u));
        func_088E4114(game, wrapper, primary, secondary);
    }
    return wrapper;
}

// Under the lock at (*a0)+0x1C8, zeroes the 64-bit value at (*a0) + 0x488 + index * 8 (index = a1).
GT_FUNCTION(0x088E4804u, func_088E4804, Void, (Game &game, u32 handle, u32 index)) {
    u32 lock;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, word(game, handle) + 0x1C8u);
        const u32 slot = word(game, handle) + index * 8u;
        put(game, slot + 0x488u, 0u);
        put(game, slot + 0x48Cu, 0u);
        lock = word(game, handle) + 0x1C8u;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Passes its arguments to 0x088E511C; on a non-zero answer, tail calls virtual +0x7C of *a0 with them
// reordered: (*a0, a1, t0, t1, 1, a2).
GT_FUNCTION(0x088E5234u, func_088E5234, Void, (Game &game, u32 self, u32 second, u32 third, u32, u32 fourth, u32 fifth)) {
    u32 object;
    u32 table;
    u32 method;
    {
        Frame frame(game, 0x20u);
        if (func_088E511C(game, self) == 0u) return;
        object = word(game, self);
        table = word(game, object);
        method = word(game, table + 0x7Cu);
    }
    call_address(game, method, {object, second, fourth, fifth, 1u, third});
}

// Unless (*a0)+0xA4 is already set, stores there what virtual +0x18 of the factory a1 returns, sets that new member up
// (virtuals +8, +0x14, +0x18), clears (*a0)+0x50C and +0x508 and tail calls its virtual +0x28.
GT_FUNCTION(0x088E537Cu, func_088E537C, Void, (Game &game, u32 self, u32 factory)) {
    u32 last;
    u32 table;
    u32 method;
    {
        Frame frame(game, 0x10u);
        const u32 inner = word(game, self);
        if (word(game, inner + 0xA4u) != 0u) return;
        put(game, inner + 0xA4u, call_virtual(game, factory, 0x18u, {factory}).v0);
        u32 member = word(game, word(game, self) + 0xA4u);
        call_virtual(game, member, 8u, {member, 0x1010u});
        member = word(game, word(game, self) + 0xA4u);
        // The third argument of these two calls is what the original happens to hold there.
        call_virtual(game, member, 0x14u, {member, self, word(game, member)});
        const u32 current = word(game, self);
        member = word(game, current + 0xA4u);
        call_virtual(game, member, 0x18u, {member, 0x08BB86BCu, current});
        put(game, word(game, self) + 0x50Cu, 0u);
        put(game, word(game, self) + 0x508u, 0u);
        last = word(game, word(game, self) + 0xA4u);
        table = word(game, last);
        method = word(game, table + 0x28u);
    }
    call_address(game, method, {last});
}

// Shuts down the children at a0+4 and a0+0 that are active (byte +0x521): waits while their word +0x508 is 1,
// releases what they hold and clears the flag. Ends with 0x08B09918(0x08B0979C()).
GT_FUNCTION(0x088E57CCu, func_088E57CC, Void, (Game &game, u32 self)) {
    u32 last;
    {
        Frame frame(game, 0x20u);
        func_08B2E2B8(game, 0x2710u);
        for (u32 slot = 2u; slot != 0u; --slot) {
            const u32 child = word(game, self + (slot - 1u) * 4u);
            if (child == 0u || u8_at(game, child + 0x521u) == 0u) continue;
            put(game, child + 0x50Cu, 0u);
            if (word(game, child + 0x508u) == 1u) {
                do {
                    func_08B2E2B8(game, 0x1F4u);
                } while (word(game, child + 0x508u) == 1u);
            }
            call_virtual(game, child, 0xCu, {child});
            const u32 converted = func_088EEEB0(game, word(game, child + 0x118u));
            func_088ECB14(game, child, converted);
            func_088ED6F4(game, child, 0u);
            const u32 resource = word(game, child + 0xA8u);
            put(game, child + 0x530u, 0u);
            put8(game, child + 0x525u, 0u);
            func_08B08D54(game, resource);
            func_08B08D84(game, word(game, child + 0xA8u), 0u);
            func_08B09040(game, word(game, child + 0xA8u), 0u);
            put8(game, child + 0x521u, 0u);
        }
        last = func_08B0979C(game);
    }
    func_08B09918(game, last);
}

// Unless (*a0)+0x534 is 1 or the two records from virtual +0x50 disagree, fills the record 0x088ED374 gives with
// {a1, a2} and, if a3 is not null, its five words. Returns 1 when a record was filled, else 0.
GT_FUNCTION(0x088E5E60u, func_088E5E60, Word, (Game &game, u32 self, u32 first, u32 second, u32 extra)) {
    Frame frame(game, 0x20u);
    const u32 head = word(game, self);
    if (word(game, head + 0x534u) == 1u) {
        return 0u;
    }
    gt_libc_page_heap_heap_lock(game, head + 0xECu);
    u32 object = word(game, self);
    const u32 found = call_virtual(game, object, 0x50u, {object, word(game, object + 0x548u)}).v0;
    object = word(game, self);
    u32 other = call_virtual(game, object, 0x50u, {object, 0xFFFFFFFFu}).v0;
    if (found != 0u && other != 0u) {
        if (word(game, found + 0x28u) != word(game, other + 0x28u)) {
            other = 0u;
        } else if (word(game, found + 0x2Cu) != word(game, other + 0x2Cu)) {
            other = 0u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, word(game, self) + 0xECu);
    if (other == 0u) {
        return 0u;
    }
    gt_libc_page_heap_heap_lock(game, word(game, self) + 0xC4u);
    const u32 partner = word(game, self + 4u);
    if (partner != 0u) gt_libc_page_heap_heap_lock(game, partner + 0xC4u);
    const u32 record = func_088ED374(game, word(game, self), 1u);
    if (record != 0u) {
        put(game, record, first);
        put(game, record + 4u, second);
        put8(game, record + 8u, 1u);
        put8(game, record + 9u, 0u);
        if (extra != 0u) {
            // All five are read before the first is written.
            const u32 word_10 = word(game, extra + 0x10u);
            const u32 word_0 = word(game, extra);
            const u32 word_4 = word(game, extra + 4u);
            const u32 word_8 = word(game, extra + 8u);
            const u32 word_c = word(game, extra + 0xCu);
            put(game, record + 0xCu, word_0);
            put(game, record + 0x10u, word_4);
            put(game, record + 0x14u, word_8);
            put(game, record + 0x18u, word_c);
            put(game, record + 0x1Cu, word_10);
            put8(game, record + 9u, 1u);
        }
    }
    const u32 partner_after = word(game, self + 4u);
    if (partner_after != 0u) gt_libc_page_heap_heap_unlock(game, partner_after + 0xC4u);
    gt_libc_page_heap_heap_unlock(game, word(game, self) + 0xC4u);
    return record != 0u ? 1u : 0u;
}

// When a1 is not null: virtual +0x3C on *a0 (and on a0+4 if set), then under their locks writes {0, signed byte *a1,
// flag 0} into the record 0x088ED374 gives.
GT_FUNCTION(0x088E5FE4u, func_088E5FE4, Void, (Game &game, u32 self, u32 source)) {
    u32 lock;
    {
        Frame frame(game, 0x10u);
        if (source == 0u) return;
        const u32 object = word(game, self);
        call_virtual(game, object, 0x3Cu, {object, source});
        const u32 partner = word(game, self + 4u);
        if (partner != 0u) call_virtual(game, partner, 0x3Cu, {partner, source});
        gt_libc_page_heap_heap_lock(game, word(game, self) + 0xC4u);
        const u32 partner_to_lock = word(game, self + 4u);
        if (partner_to_lock != 0u) gt_libc_page_heap_heap_lock(game, partner_to_lock + 0xC4u);
        const u32 record = func_088ED374(game, word(game, self), 0u);
        put(game, record, 0u);
        const s32 value = s8_at(game, source);
        put8(game, record + 8u, 0u);
        put(game, record + 4u, static_cast<u32>(value));
        const u32 partner_to_unlock = word(game, self + 4u);
        if (partner_to_unlock != 0u) {
            gt_libc_page_heap_heap_unlock(game, partner_to_unlock + 0xC4u);
        }
        lock = word(game, self) + 0xC4u;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
