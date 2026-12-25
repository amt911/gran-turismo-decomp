// Structured rewrites of functions from 088DE8D4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Updates record `index` (760 bytes each, table at object+0xC0) of the object unless its state at +4 is 3.
// Returns 0 when it is 3 or 0x088DE24C answers 0, else 1.
void func_088DE8D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = word(rt, object + 0xC0u) + index * 760u;
    if (word(rt, record + 4u) == 3u) {
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, 0x088DE24Cu, {object, 0u, 0u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x088DB3CCu, {object, index});
    const u32 field_640 = word(rt, object + 0x640u);
    if (field_640 != 0u && word(rt, record + 0x1Cu) == 0u) call(rt, ctx, 0x088E46BCu, {field_640, index});
    if (u8_at(rt, record + 0x2B4u) != 0u) {
        put(rt, record + 0x2C8u, 3u);
        const u32 field_90 = word(rt, object + 0x90u);
        const u32 field_94 = word(rt, object + 0x94u);
        const u64 result = call_wide(rt, ctx, 0x088D9C24u, {object, 0u, field_90, field_94});
        put(rt, record + 0x2D0u, static_cast<u32>(result));
        put(rt, record + 0x2D4u, static_cast<u32>(result >> 32));
        put8(rt, record + 0x2B4u, 0u);
    }
    call(rt, ctx, 0x088D9BBCu, {object, 0u, 0u});
    const u32 field_14C = word(rt, object + 0x14Cu);
    if (field_14C != 0u) call(rt, ctx, 0x088F8A20u, {field_14C, index});
    give(ctx, 1u);
}

// Walks the object's entries (0x2F8 bytes, table at +0xC0) if the list at +0x65C has room for 0x088DAA8C's count.
// Returns 1 when 0x088E884C accepted at least one entry, else 0.
void func_088DF220(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 list = object + 0x65Cu;
    const u32 list_end = word(rt, list + 4u);
    const u32 list_begin = word(rt, object + 0x65Cu);
    const s32 room = signed_of(list_end - list_begin) >> 4;
    if (room < signed_of(call(rt, ctx, 0x088DAA8Cu, {object}))) {
        give(ctx, 0u);
        return;
    }
    u32 found = 0u;
    u32 offset = 0u;
    for (s32 index = 0; index < signed_of(call(rt, ctx, 0x088D9F80u, {object})); ++index, offset += 0x2F8u) {
        const u32 entry = word(rt, object + 0xC0u) + offset;
        if (u8_at(rt, entry + 0x11u) != 0u) {
            call(rt, ctx, 0x088E8108u, {entry});
        } else if (u8_at(rt, entry + 0x10u) == 0u) {
            const u32 key = call(rt, ctx, 0x088E7F14u, {entry});
            if (key != 0xFFFFFFFFu) {
                const u32 slot = word(rt, list) + key * 16u;
                if (call(rt, ctx, 0x088E884Cu, {entry, slot, key, list + 0xCu}) != 0u) found = 1u;
            }
        }
    }
    give(ctx, found);
}

// Copies to `out` (a2) the four words that record `index` (a1) of object a0 answers through its child's virtual
// getter (+0x40 when the flag a3 is set, else +0x38). Returns 1, or 0 when the index or the child is missing.
void func_088E060C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(index) < 0 || !(signed_of(index) < signed_of(call(rt, ctx, 0x088D9F80u, {object})))) {
        give(ctx, 0u);
        return;
    }
    const u32 child = word(rt, word(rt, object + 0xC0u) + index * 760u + 0xCu);
    if (child == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 quad = call_virtual(rt, ctx, child, flag != 0u ? 0x40u : 0x38u, {child});
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, out + offset, word(rt, quad + offset));
    give(ctx, 1u);
}

// When object+0x5D0 and +0x5D4 are set, visits the records of the list 0x088FE398 gives for object+0x14 and hands
// every 0x30-byte entry of each record with a non-negative state to 0x088E0984.
void func_088E0A58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, object + 0x5D0u) == 0u || word(rt, object + 0x5D4u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 list = call(rt, ctx, 0x088FE398u, {word(rt, object + 0x14u)});
    if (list == 0u) return;
    const s32 count = s32_at(rt, list + 0x10u);
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    s32 index = 0;
    do {
        const u32 record = word(rt, list + 0x14u) + static_cast<u32>(index) * 0x20u;
        const u32 state = call(rt, ctx, 0x088FE620u, {word(rt, object + 0x14u), word(rt, record + 4u)});
        if (signed_of(state) >= 0) {
            u32 offset = 0u;
            for (s32 item = 0; item < s32_at(rt, record + 8u); ++item, offset += 0x30u) {
                const u32 entry = word(rt, record + 0xCu) + offset;
                call(rt, ctx, 0x088E0984u, {object, state, entry, entry + 0x10u, 0u, 0u});
            }
        }
        ++index;
    } while (index < s32_at(rt, list + 0x10u));
    give(ctx, 0u);
}

// If the owner's list (+0x65C..+0x660) has room, stamps each pending entry (+0x77C, 0x38 bytes) with the time and,
// when 0x088E8348 accepts its state (+0xC0, 0x2F8 bytes), queues task 0x088DCFD0 for it on +0x718 and marks it done.
void func_088E1404(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 list_end = word(rt, owner + 0x660u);
    const u32 list_begin = word(rt, owner + 0x65Cu);
    const s32 room = signed_of(list_end - list_begin) >> 4;
    if (room < signed_of(call(rt, ctx, 0x088DAA8Cu, {owner}))) return;
    const u32 lock = owner + 0xC8u;
    u32 state_offset = 0u;
    u32 entry_offset = 0u;
    for (s32 index = 0; index < signed_of(call(rt, ctx, 0x088D9F80u, {owner}));
         ++index, state_offset += 0x2F8u, entry_offset += 0x38u) {
        const u32 entry = word(rt, owner + 0x77Cu) + entry_offset;
        const u32 state = word(rt, owner + 0xC0u) + state_offset;
        call(rt, ctx, guest::heap_lock, {lock});
        const u32 id = word(rt, entry + 0x20u);
        const bool pending = u8_at(rt, entry + 0x2Cu) == 0u && id != 0xFFFFFFFFu;
        call(rt, ctx, guest::heap_unlock, {lock});
        if (!pending) continue;
        const u32 stamp_low = word(rt, entry + 0x30u);
        const u32 stamp_high = word(rt, entry + 0x34u);
        if (stamp_low == 0xFFFFFFFFu && stamp_high == 0xFFFFFFFFu) {
            const u64 now = call_wide(rt, ctx, 0x08B2E05Cu);
            put(rt, entry + 0x30u, static_cast<u32>(now));
            put(rt, entry + 0x34u, static_cast<u32>(now >> 32));
        }
        if (call(rt, ctx, 0x088E8348u, {state}) == 0u) {
            call(rt, ctx, 0x08B2E05Cu);
            continue;
        }
        put(rt, frame.at(8u), 0x088DCFD0u);
        put(rt, frame.at(0xCu), entry);
        call(rt, ctx, 0x08B1A338u, {frame.at(0u), owner + 0x718u, frame.at(8u)});
        release_block(rt, ctx, word(rt, frame.at(4u)));
        put8(rt, entry + 0x2Cu, 1u);
    }
    give(ctx, 0u);
}

// Builds up to two objects for the kinds 0x08B092F0 and 0x08B09308 answer (the second stands in when the first is 0)
// and returns the 8-byte wrapper 0x088E4114 makes of them, or 0 without a first object.
void func_088E3FB8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    u32 primary_kind = call(rt, ctx, 0x08B092F0u);
    u32 secondary_kind = call(rt, ctx, 0x08B09308u);
    bool fell_back = false;
    if (primary_kind == 0u) {
        primary_kind = secondary_kind;
        fell_back = true;
        secondary_kind = 0u;
    }
    const u32 primary = make_of_kind_039(rt, ctx, primary_kind);
    const u32 secondary = make_of_kind_039(rt, ctx, secondary_kind);
    if (primary != 0u && fell_back) put(rt, primary + 0x534u, 1u);
    if (secondary != 0u) put(rt, secondary + 0x534u, 2u);
    u32 wrapper = 0u;
    if (primary != 0u) {
        wrapper = call(rt, ctx, 0x08B62344u, {8u});
        call(rt, ctx, 0x088E4114u, {wrapper, primary, secondary});
    }
    give(ctx, wrapper);
}

// Under the lock at (*a0)+0x1C8, zeroes the 64-bit value at (*a0) + 0x488 + index * 8 (index = a1).
void func_088E4804(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 lock;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {word(rt, handle) + 0x1C8u});
        const u32 slot = word(rt, handle) + index * 8u;
        put(rt, slot + 0x488u, 0u);
        put(rt, slot + 0x48Cu, 0u);
        lock = word(rt, handle) + 0x1C8u;
    }
    give_pair(ctx, 0u, 0u);
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Passes its arguments to 0x088E511C; on a non-zero answer, tail calls virtual +0x7C of *a0 with them
// reordered: (*a0, a1, t0, t1, 1, a2).
void func_088E5234(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 4);
    const u32 fifth = argument(ctx, 5);
    u32 object;
    u32 table;
    u32 method;
    {
        GuestFrame frame(ctx, 0x20u);
        if (call(rt, ctx, 0x088E511Cu, {self, second, third, argument(ctx, 3), fourth, fifth}) == 0u) return;
        object = word(rt, self);
        table = word(rt, object);
        method = word(rt, table + 0x7Cu);
    }
    give(ctx, table);
    tail_call(ctx, method, {object, second, fourth, fifth, 1u, third});
}

// Unless (*a0)+0xA4 is already set, stores there what virtual +0x18 of the factory a1 returns, sets that new member up
// (virtuals +8, +0x14, +0x18), clears (*a0)+0x50C and +0x508 and tail calls its virtual +0x28.
void func_088E537C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 factory = argument(ctx, 1);
    u32 last;
    u32 table;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 inner = word(rt, self);
        if (word(rt, inner + 0xA4u) != 0u) return;
        put(rt, inner + 0xA4u, call_virtual(rt, ctx, factory, 0x18u, {factory}));
        u32 member = word(rt, word(rt, self) + 0xA4u);
        call_virtual(rt, ctx, member, 8u, {member, 0x1010u});
        member = word(rt, word(rt, self) + 0xA4u);
        // The third argument of these two calls is what the original happens to hold there.
        call_virtual(rt, ctx, member, 0x14u, {member, self, word(rt, member)});
        const u32 current = word(rt, self);
        member = word(rt, current + 0xA4u);
        call_virtual(rt, ctx, member, 0x18u, {member, 0x08BB86BCu, current});
        put(rt, word(rt, self) + 0x50Cu, 0u);
        put(rt, word(rt, self) + 0x508u, 0u);
        last = word(rt, word(rt, self) + 0xA4u);
        table = word(rt, last);
        method = word(rt, table + 0x28u);
    }
    give(ctx, table);
    tail_call(ctx, method, {last});
}

// Shuts down the children at a0+4 and a0+0 that are active (byte +0x521): waits while their word +0x508 is 1,
// releases what they hold and clears the flag. Ends with 0x08B09918(0x08B0979C()).
void func_088E57CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 last;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B2E2B8u, {0x2710u});
        for (u32 slot = 2u; slot != 0u; --slot) {
            const u32 child = word(rt, self + (slot - 1u) * 4u);
            if (child == 0u || u8_at(rt, child + 0x521u) == 0u) continue;
            put(rt, child + 0x50Cu, 0u);
            if (word(rt, child + 0x508u) == 1u) {
                do {
                    call(rt, ctx, 0x08B2E2B8u, {0x1F4u});
                } while (word(rt, child + 0x508u) == 1u);
            }
            call_virtual(rt, ctx, child, 0xCu, {child});
            const u32 converted = call(rt, ctx, 0x088EEEB0u, {word(rt, child + 0x118u)});
            call(rt, ctx, 0x088ECB14u, {child, converted});
            call(rt, ctx, 0x088ED6F4u, {child, 0u});
            const u32 resource = word(rt, child + 0xA8u);
            put(rt, child + 0x530u, 0u);
            put8(rt, child + 0x525u, 0u);
            call(rt, ctx, 0x08B08D54u, {resource});
            call(rt, ctx, 0x08B08D84u, {word(rt, child + 0xA8u), 0u});
            call(rt, ctx, 0x08B09040u, {word(rt, child + 0xA8u), 0u});
            put8(rt, child + 0x521u, 0u);
        }
        last = call(rt, ctx, 0x08B0979Cu);
    }
    tail_call(ctx, 0x08B09918u, {last});
}

// Unless (*a0)+0x534 is 1 or the two records from virtual +0x50 disagree, fills the record 0x088ED374 gives with
// {a1, a2} and, if a3 is not null, its five words. Returns 1 when a record was filled, else 0.
void func_088E5E60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 head = word(rt, self);
    if (word(rt, head + 0x534u) == 1u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::heap_lock, {head + 0xECu});
    u32 object = word(rt, self);
    const u32 found = call_virtual(rt, ctx, object, 0x50u, {object, word(rt, object + 0x548u)});
    object = word(rt, self);
    u32 other = call_virtual(rt, ctx, object, 0x50u, {object, 0xFFFFFFFFu});
    if (found != 0u && other != 0u) {
        if (word(rt, found + 0x28u) != word(rt, other + 0x28u)) {
            other = 0u;
        } else if (word(rt, found + 0x2Cu) != word(rt, other + 0x2Cu)) {
            other = 0u;
        }
    }
    call(rt, ctx, guest::heap_unlock, {word(rt, self) + 0xECu});
    if (other == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::heap_lock, {word(rt, self) + 0xC4u});
    const u32 partner = word(rt, self + 4u);
    if (partner != 0u) call(rt, ctx, guest::heap_lock, {partner + 0xC4u});
    const u32 record = call(rt, ctx, 0x088ED374u, {word(rt, self), 1u});
    if (record != 0u) {
        put(rt, record, first);
        put(rt, record + 4u, second);
        put8(rt, record + 8u, 1u);
        put8(rt, record + 9u, 0u);
        if (extra != 0u) {
            // All five are read before the first is written.
            const u32 word_10 = word(rt, extra + 0x10u);
            const u32 word_0 = word(rt, extra);
            const u32 word_4 = word(rt, extra + 4u);
            const u32 word_8 = word(rt, extra + 8u);
            const u32 word_c = word(rt, extra + 0xCu);
            put(rt, record + 0xCu, word_0);
            put(rt, record + 0x10u, word_4);
            put(rt, record + 0x14u, word_8);
            put(rt, record + 0x18u, word_c);
            put(rt, record + 0x1Cu, word_10);
            put8(rt, record + 9u, 1u);
        }
    }
    const u32 partner_after = word(rt, self + 4u);
    if (partner_after != 0u) call(rt, ctx, guest::heap_unlock, {partner_after + 0xC4u});
    call(rt, ctx, guest::heap_unlock, {word(rt, self) + 0xC4u});
    give(ctx, record != 0u ? 1u : 0u);
}

// When a1 is not null: virtual +0x3C on *a0 (and on a0+4 if set), then under their locks writes {0, signed byte *a1,
// flag 0} into the record 0x088ED374 gives.
void func_088E5FE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 lock;
    {
        GuestFrame frame(ctx, 0x10u);
        if (source == 0u) return;
        const u32 object = word(rt, self);
        call_virtual(rt, ctx, object, 0x3Cu, {object, source});
        const u32 partner = word(rt, self + 4u);
        if (partner != 0u) call_virtual(rt, ctx, partner, 0x3Cu, {partner, source});
        call(rt, ctx, guest::heap_lock, {word(rt, self) + 0xC4u});
        const u32 partner_to_lock = word(rt, self + 4u);
        if (partner_to_lock != 0u) call(rt, ctx, guest::heap_lock, {partner_to_lock + 0xC4u});
        const u32 record = call(rt, ctx, 0x088ED374u, {word(rt, self), 0u});
        put(rt, record, 0u);
        const s32 value = s8_at(rt, source);
        put8(rt, record + 8u, 0u);
        put(rt, record + 4u, static_cast<u32>(value));
        const u32 partner_to_unlock = word(rt, self + 4u);
        if (partner_to_unlock != 0u) {
            call(rt, ctx, guest::heap_unlock, {partner_to_unlock + 0xC4u});
        } else {
            give(ctx, 0u);
        }
        lock = word(rt, self) + 0xC4u;
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

} // namespace st_088DE8D4
} // namespace gt::game

GT_DECOMP(0x088DE8D4u, gt::game::st_088DE8D4::func_088DE8D4, gt::ReturnKind::Word);
GT_DECOMP(0x088DF220u, gt::game::st_088DE8D4::func_088DF220, gt::ReturnKind::Word);
GT_DECOMP(0x088E060Cu, gt::game::st_088DE8D4::func_088E060C, gt::ReturnKind::Word);
GT_DECOMP(0x088E0A58u, gt::game::st_088DE8D4::func_088E0A58, gt::ReturnKind::Word);
GT_DECOMP(0x088E1404u, gt::game::st_088DE8D4::func_088E1404, gt::ReturnKind::Word);
GT_DECOMP(0x088E3FB8u, gt::game::st_088DE8D4::func_088E3FB8, gt::ReturnKind::Word);
GT_DECOMP(0x088E4804u, gt::game::st_088DE8D4::func_088E4804, gt::ReturnKind::Word);
GT_DECOMP(0x088E5234u, gt::game::st_088DE8D4::func_088E5234, gt::ReturnKind::Word);
GT_DECOMP(0x088E537Cu, gt::game::st_088DE8D4::func_088E537C, gt::ReturnKind::Word);
GT_DECOMP(0x088E57CCu, gt::game::st_088DE8D4::func_088E57CC, gt::ReturnKind::Word);
GT_DECOMP(0x088E5E60u, gt::game::st_088DE8D4::func_088E5E60, gt::ReturnKind::Word);
GT_DECOMP(0x088E5FE4u, gt::game::st_088DE8D4::func_088E5FE4, gt::ReturnKind::Word);
