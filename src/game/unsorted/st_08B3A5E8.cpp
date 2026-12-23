// Structured rewrites of functions from 08B3A5E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3A5E8 {

using namespace gt::game::structured;

// Printf-style report: a0 is unused, a1..t3 are the values. Hands their stack copy to 0x08B3DF80 with the message at
// 0x08CB563C, then to the hook at 0x08D694F0 if one is installed.
void func_08B3A5E8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    for (u32 n = 1u; n < 8u; ++n) put(rt, frame.at(0x20u + n * 4u), argument(ctx, n));
    const u32 values = frame.at(0x24u);
    call(rt, ctx, 0x08B3DF80u, {0x08CB563Cu, values, 2u, 0u});
    const u32 hook = word(rt, 0x08D694F0u);
    if (hook != 0u) {
        call_pointer(rt, ctx, hook, {0x08CB563Cu, values, 0u});
    } else {
        give(ctx, hook);
    }
}

// Runs 0x08B3DF80(a0, a1, 1, 0), then continues in the hook at 0x08D694EC with (a0, a1, 0) if one is installed.
void func_08B3A6AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    u32 hook;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B3DF80u, {first, second, 1u, 0u});
        hook = word(rt, 0x08D694ECu);
        give(ctx, 0x08D70000u);  // the upper half of the hook's address
    }
    if (hook != 0u) tail_call(ctx, hook, {first, second, 0u});
}

// Constructor: builds the base with 0x08B3E0AC(a0, a2, a3), then stores a1 at +0x2C and the vtable 0x08CDA960.
void func_08B3DFD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B3E0ACu, {object, argument(ctx, 2), argument(ctx, 3)});
    const u32 vtable = 0x08CDA960u;
    put(rt, object + 0x2Cu, value);
    put(rt, object, vtable);
    give(ctx, vtable);
}

// Fills the record at a0: a1 kind (half), a2 name (may be null), a3 data to copy (null: zeroed), t0 data size, t1 word,
// t2 / t3 bytes; on the stack a half, a byte, a signed half and the heap the two data blocks come from.
void func_08B3E45C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    const u32 data = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    const u32 field_10 = argument(ctx, 5);
    const u32 field_14 = argument(ctx, 6) & 0xFFu;
    const u32 field_15 = argument(ctx, 7) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 field_28 = static_cast<u32>(s16_at(rt, frame.at(0x48u)));
    const u32 heap = word(rt, frame.at(0x4Cu));
    const u32 field_8 = u8_at(rt, frame.at(0x44u));
    const u32 field_16 = u16_at(rt, frame.at(0x40u));
    call(rt, ctx, 0x08B3E280u, {object});
    put16(rt, object, kind);
    put8(rt, object + 8u, field_8);
    put(rt, object + 0xCu, size);
    const u32 block = call(rt, ctx, 0x08B2CB18u, {heap, size, 0x10u});
    put(rt, object + 4u, block);
    if (data != 0u) {
        call(rt, ctx, guest::memcpy, {block, data, word(rt, object + 0xCu)});
    } else {
        call(rt, ctx, guest::memset, {block, 0u, word(rt, object + 0xCu)});
    }
    put(rt, object + 0x10u, field_10);
    const u32 second_size = word(rt, object + 0xCu);
    put8(rt, object + 0x14u, field_14);
    put16(rt, object + 0x16u, field_16);
    put8(rt, object + 0x15u, field_15);
    put16(rt, object + 0x28u, field_28);
    const u32 second_block = call(rt, ctx, 0x08B2CB18u, {heap, second_size, 0x10u});
    const u32 length = word(rt, object + 0xCu);
    put(rt, object + 0x58u, second_block);
    call(rt, ctx, guest::memset, {second_block, 0u, length});
    if (name != 0u) call(rt, ctx, 0x08B7C830u, {object + 0x34u, name, 0x20u});
    put(rt, object + 0x5Cu, heap);
}

// Copies from a1 into the object's buffer (+4, size at +0xC), then keeps a2 and a3 at +0x18 and +0x1C.
void func_08B3E670(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 field_18 = argument(ctx, 2);
    const u32 field_1C = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::memcpy, {word(rt, object + 4u), argument(ctx, 1), word(rt, object + 0xCu)});
    put(rt, object + 0x18u, field_18);
    put(rt, object + 0x1Cu, field_1C);
}

// Runs 0x08B3E714 on each of the 32 entries of 0x18 bytes starting at a0.
void func_08B3EAE4(Runtime &rt, AllegrexContext &ctx) {
    u32 entry = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (u32 index = 0u; index < 32u; ++index, entry += 0x18u) call(rt, ctx, 0x08B3E714u, {entry});
}

// Copies a 0x16-byte record from a1 to a0: eight halves followed by six bytes.
void func_08B3F7CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 tail = unaligned_word(rt, source + 0x10u);
    const u32 field_0 = u16_at(rt, source);
    const u32 field_2 = u16_at(rt, source + 2u);
    const u32 field_4 = u16_at(rt, source + 4u);
    put_unaligned(rt, target + 0x10u, tail);
    const u32 byte_14 = u8_at(rt, source + 0x14u);
    const u32 field_6 = u16_at(rt, source + 6u);
    const u32 field_C = u16_at(rt, source + 0xCu);
    put8(rt, target + 0x14u, byte_14);
    const u32 field_E = u16_at(rt, source + 0xEu);
    const u32 field_8 = u16_at(rt, source + 8u);
    const u32 byte_15 = u8_at(rt, source + 0x15u);
    const u32 field_A = u16_at(rt, source + 0xAu);
    put16(rt, target, field_0);
    put8(rt, target + 0x15u, byte_15);
    put16(rt, target + 2u, field_2);
    put16(rt, target + 4u, field_4);
    put16(rt, target + 6u, field_6);
    put16(rt, target + 8u, field_8);
    put16(rt, target + 0xAu, field_A);
    put16(rt, target + 0xCu, field_C);
    put16(rt, target + 0xEu, field_E);
    give(ctx, byte_15);
}

// When the object's method +0x94 answers -1, returns its byte +0xBA; otherwise whether methods +0x94 and +0x90 agree.
void func_08B40238(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (call_virtual(rt, ctx, object, 0x94u, {object}) == 0xFFFFFFFFu) {
        give(ctx, u8_at(rt, object + 0xBAu));
        return;
    }
    const u32 current = call_virtual(rt, ctx, object, 0x94u, {object});
    const u32 other = call_virtual(rt, ctx, object, 0x90u, {object});
    give(ctx, current == other ? 1u : 0u);
}

// Adds an entry to the list at a0 + 0x8DC: a1 record to copy, a2 word, a3 flag byte, t0 id (-1: take one from the list;
// 0: id 0, only with the flag set). Returns the id, or -1 when nothing was added.
void func_08B402E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 field_8 = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 requested = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 list = object + 0x8DCu;
    u32 id = 0u;
    u32 stamp_low = 0u;
    u32 stamp_high = 0u;
    if (requested == 0xFFFFFFFFu) {
        const u32 free_id = call(rt, ctx, 0x08B3F3D0u, {list});
        if (signed_of(free_id) < 0) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        id = free_id & 0xFFFFu;
    } else if (requested != 0u) {
        if (signed_of(requested) < 0) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        id = requested & 0xFFFFu;
    } else {
        if (flag == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        const u32 clock = word(rt, object + 0xB0u);
        stamp_low = call_virtual(rt, ctx, clock, 0x3Cu, {clock});
        stamp_high = given_high(ctx);
    }
    const u32 entry = call(rt, ctx, 0x08B2CB18u, {object + 0xCCu, 0x50u, 0x10u});
    if (entry != 0u) call(rt, ctx, 0x08B3F478u, {entry});
    put16(rt, entry, id);
    put(rt, entry + 8u, field_8);
    put8(rt, entry + 4u, flag);
    call(rt, ctx, 0x08B3F7CCu, {entry + 0x12u, source});
    const u32 time_low = call_virtual(rt, ctx, object, 0x8Cu, {object, 0u});
    put(rt, entry + 0x30u, time_low);
    put(rt, entry + 0x34u, given_high(ctx));
    put(rt, entry + 0x38u, stamp_low);
    put(rt, entry + 0x3Cu, stamp_high);
    call(rt, ctx, 0x08B3EE94u, {list, entry});
    give(ctx, u16_at(rt, entry));
}

// Under the lock at a0 + 0x12C: takes what 0x08B3F2B8 finds in the list at a0 + 0x8DC and, if anything, passes it to
// 0x08B3E7FC(a1, found). Returns 1 then, else 0.
void func_08B4043C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 lock = object + 0x12Cu;
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 found = call(rt, ctx, 0x08B3F2B8u, {object + 0x8DCu});
    u32 taken = 0u;
    if (found != 0u) {
        taken = 1u;
        call(rt, ctx, 0x08B3E7FCu, {record, found});
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, taken);
}

// Under the lock at a0 + 0x12C: if method +0xBC says so runs method +0x48; if method +0xA4 says so runs method +0x4C of
// the object at +0xB0. Clears the byte at +0xB7.
void func_08B40718(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 lock = object + 0x12Cu;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        if (call_virtual(rt, ctx, object, 0xBCu, {object}) != 0u) call_virtual(rt, ctx, object, 0x48u, {object});
        if (call_virtual(rt, ctx, object, 0xA4u, {object}) != 0u) {
            const u32 child = word(rt, object + 0xB0u);
            if (child != 0u) {
                call_virtual(rt, ctx, child, 0x4Cu, {child});
            } else {
                give(ctx, child);
            }
        }
        put8(rt, object + 0xB7u, 0u);
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// If object a0 is active (method +0xA4) and not busy (method +0xA0) and 0x08B4043C yields a record, marks the result at a3
// (byte 1, word +4 = a1) and hands the record to 0x08B40950 with a2, a3, t0 and the byte t1. Returns its answer, else 0.
void func_08B40A74(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 tag = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 result = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    const u32 flag = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x70u);
    const u32 record = frame.at(0u);
    if (call_virtual(rt, ctx, object, 0xA4u, {object}) != 0u && call_virtual(rt, ctx, object, 0xA0u, {object}) == 0u) {
        call(rt, ctx, 0x08B3F478u, {record});
        if (call(rt, ctx, 0x08B4043Cu, {object, record}) != 0u) {
            put8(rt, result, 1u);
            put(rt, result + 4u, tag);
            give(ctx, 1u);
            call(rt, ctx, 0x08B40950u, {object, record, second, result, third, flag});
            return;
        }
    }
    give(ctx, 0u);
}

} // namespace st_08B3A5E8
} // namespace gt::game

GT_DECOMP(0x08B3A5E8u, gt::game::st_08B3A5E8::func_08B3A5E8, gt::ReturnKind::Word);
GT_DECOMP(0x08B3A6ACu, gt::game::st_08B3A5E8::func_08B3A6AC, gt::ReturnKind::Word);
GT_DECOMP(0x08B3DFD0u, gt::game::st_08B3A5E8::func_08B3DFD0, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E45Cu, gt::game::st_08B3A5E8::func_08B3E45C, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E670u, gt::game::st_08B3A5E8::func_08B3E670, gt::ReturnKind::Word);
GT_DECOMP(0x08B3EAE4u, gt::game::st_08B3A5E8::func_08B3EAE4, gt::ReturnKind::Word);
GT_DECOMP(0x08B3F7CCu, gt::game::st_08B3A5E8::func_08B3F7CC, gt::ReturnKind::Word);
GT_DECOMP(0x08B40238u, gt::game::st_08B3A5E8::func_08B40238, gt::ReturnKind::Word);
GT_DECOMP(0x08B402E4u, gt::game::st_08B3A5E8::func_08B402E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B4043Cu, gt::game::st_08B3A5E8::func_08B4043C, gt::ReturnKind::Word);
GT_DECOMP(0x08B40718u, gt::game::st_08B3A5E8::func_08B40718, gt::ReturnKind::Word);
GT_DECOMP(0x08B40A74u, gt::game::st_08B3A5E8::func_08B40A74, gt::ReturnKind::Word);
