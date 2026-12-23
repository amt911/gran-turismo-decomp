// Structured rewrites of functions from 08BE09C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE09C0 {

using namespace gt::game::structured;

namespace {

// Copies the words at +4 / +8 and the five floats at +0xC..+0x1C of a record (all read before the first store).
// Returns the word read at +4.
static u32 copy_record_head_148(Runtime &rt, u32 to, u32 from) {
    const u32 field_4 = word(rt, from + 4u);
    const u32 field_8 = word(rt, from + 8u);
    float values[5];
    for (u32 i = 0u; i < 5u; ++i) values[i] = float_at(rt, from + 0xCu + i * 4u);
    put(rt, to + 4u, field_4);
    put(rt, to + 8u, field_8);
    for (u32 i = 0u; i < 5u; ++i) put_float(rt, to + 0xCu + i * 4u, values[i]);
    return field_4;
}

// Copies the four floats at +0x20..+0x2C of a record, one at a time.
static void copy_record_tail_148(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0x20u; offset < 0x30u; offset += 4u) put_float(rt, to + offset, float_at(rt, from + offset));
}

// Assigns one sub-object through 0x089641C4 (skipped on self-assignment), then copies its word at +0x10.
static void assign_member_148(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from) {
    if (to == from) return;
    call(rt, ctx, 0x089641C4u, {to, from});
    put(rt, to + 0x10u, word(rt, from + 0x10u));
}

// The function a bound member pointer (flags, entry) designates: bit 0 of the flags makes the entry an offset into the
// table found at the adjusted object; otherwise the entry is the function itself.
static u32 member_target_148(Runtime &rt, u32 self, u32 object, u32 flags) {
    if ((flags & 1u) == 0u) return word(rt, self + 0x30u);
    const u32 table = word(rt, object);
    return word(rt, table + word(rt, self + 0x30u));
}

} // namespace

// Runs the bound member function of a0 (+0x28 object, +0x30/+0x34 member pointer) with a1 published at +0x18 meanwhile,
// holding the shared block at +0x2C. Returns the word at +0x1C as the call left it.
void func_08BE09C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, self + 0x2Cu);
    retain_block(rt, ctx, block);
    const u32 flags = word(rt, self + 0x34u);
    put(rt, self + 0x18u, value);
    put8(rt, self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const u32 base = word(rt, self + 0x28u);
    const u32 object = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = member_target_148(rt, self, object, flags);
    call_pointer(rt, ctx, target, {object, base, flags});
    put(rt, self + 0x18u, 0u);
    const u32 result = word(rt, self + 0x1Cu);
    release_block(rt, ctx, block);
    give(ctx, result);
}

// Runs the bound member function of a0 (+0x28 object, +0x30/+0x34 member pointer) with a1 published at +0x18 meanwhile,
// holding the shared block at +0x2C. Returns the word at +0x1C as the call left it.
void func_08BE0FC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, self + 0x2Cu);
    retain_block(rt, ctx, block);
    const u32 flags = word(rt, self + 0x34u);
    put(rt, self + 0x18u, value);
    put8(rt, self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const u32 base = word(rt, self + 0x28u);
    const u32 object = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = member_target_148(rt, self, object, flags);
    call_pointer(rt, ctx, target, {object, base, flags});
    put(rt, self + 0x18u, 0u);
    const u32 result = word(rt, self + 0x1Cu);
    release_block(rt, ctx, block);
    give(ctx, result);
}

// Runs the bound member function of a0 (+0x28 object, +0x30/+0x34 member pointer), holding the shared block at +0x2C.
// Returns the word at +0x1C as the call left it.
void func_08BE16D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, self + 0x2Cu);
    retain_block(rt, ctx, block);
    const u32 flags = word(rt, self + 0x34u);
    put8(rt, self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const u32 base = word(rt, self + 0x28u);
    const u32 object = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = member_target_148(rt, self, object, flags);
    call_pointer(rt, ctx, target, {object, flags, base});
    const u32 result = word(rt, self + 0x1Cu);
    release_block(rt, ctx, block);
    give(ctx, result);
}

// Destructor of a0: drops one use of the object at +0x10 (its count is at +0x2C), tearing it down when it had none,
// and leaves the base vtable in a0.
void func_08BE38CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, self + 0x10u);
    put(rt, self, 0x08CC68A8u);
    call(rt, ctx, 0x08B34888u, {object});
    if (word(rt, object + 0x2Cu) == 0u) {
        const u32 member = object + 0x34u;
        call(rt, ctx, 0x08B34B24u, {object});
        const u32 owner = word(rt, member + 4u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, object + 0x34u)});
            put(rt, member + 4u, 0u);
            put(rt, object + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {object});
        call(rt, ctx, 0x08B64654u, {object});
    } else {
        u32 block = 0u;
        u32 owner = 0u;
        put(rt, object + 0x2Cu, word(rt, object + 0x2Cu) - 1u);
        if (word(rt, object + 0x2Cu) == 0u) {
            const u32 held = word(rt, object + 0x34u);
            if (held != 0u) {
                owner = word(rt, object + 0x38u);
                block = held;
                put(rt, object + 0x34u, 0u);
                put(rt, object + 0x38u, 0u);
            }
            if (u8_at(rt, object + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {object});
        }
        call(rt, ctx, 0x08B34B24u, {object});
        if (block != 0u) call_virtual(rt, ctx, block, 8u, {block});
        if (owner != 0u) call_virtual(rt, ctx, owner, 0u, {owner, block});
    }
    put(rt, self, 0x08CBF488u);
    give(ctx, 0x08CBF488u);
}

// Builds a 0x6C-byte object (from a record made out of a1, plus a2 and a3) into the shared pointer at a0
// (object, control block), then releases the temporary record's shared block.
void func_08BE449C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = frame.at(0u);
    call(rt, ctx, 0x08BE43B0u, {record, source, third, fourth});
    const u32 object = call(rt, ctx, 0x08B62344u, {0x6Cu});
    call(rt, ctx, 0x08962918u, {object, record, third, fourth});
    put(rt, out, object);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, control + 4u, 1u);
    put(rt, control, 0x08CC6940u);
    put(rt, control + 8u, 1u);
    put(rt, control + 0xCu, object);
    put(rt, out + 4u, control);
    if (control == 0u && object != 0u) {
        call(rt, ctx, 0x08962A20u, {object, object});
        call(rt, ctx, 0x08B64654u, {object});
    }
    call(rt, ctx, 0x08B8E380u, {out + 4u, object, object});
    release_block(rt, ctx, word(rt, record + 4u));
}

// Sets up a0 from a1 (through a temporary record) and a2, releases the record's shared block and makes the list head
// at a0 + 0x98 empty. Returns that head.
void func_08BE45C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 record = frame.at(0u);
    call(rt, ctx, 0x08BE43B0u, {record, source, third});
    call(rt, ctx, 0x08BE43B0u, {self, record});
    const u32 member = self + 8u;
    call(rt, ctx, 0x08B2C958u, {member, word(rt, self), third});
    put(rt, self + 0x68u, call(rt, ctx, 0x08B2D1A8u, {member}));
    call(rt, ctx, 0x08B28D34u, {self + 0x6Cu});
    release_block(rt, ctx, word(rt, record + 4u));
    const u32 head = self + 0x98u;
    put(rt, head, head);
    put(rt, head + 4u, head);
    give(ctx, head);
}

// Erase of 0x40-byte records in the vector a0 (end at +4): moves [a2, end) down to a1, finishes with 0x08BE5988 and
// pulls the end back by the erased bytes. Returns a1.
void func_08BE5CB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const s32 count = signed_of(word(rt, self + 4u) - source) >> 6;
    u32 to = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i != count; ++i) {
            copy_record_head_148(rt, to, from);
            call(rt, ctx, 0x089FB570u, {to + 0x20u, from + 0x20u});
            call(rt, ctx, 0x089FB570u, {to + 0x30u, from + 0x30u});
            from += 0x40u;
            to += 0x40u;
        }
    }
    call(rt, ctx, 0x08BE5988u, {to, word(rt, self + 4u), frame.at(0u)});
    const u32 erased = (source - destination) & ~0x3Fu;
    put(rt, self + 4u, word(rt, self + 4u) - erased);
    give(ctx, destination);
}

// Fills the 0x30-byte records of [a0, a1) with the record at a2 (+0 is left alone).
void func_08BE5F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    for (u32 record = first; record != last; record += 0x30u) {
        give(ctx, copy_record_head_148(rt, record, source));
        copy_record_tail_148(rt, record, source);
    }
}

// Erase of 0x60-byte records in the vector a0 (end at +4): assigns [a2, end) onto a1, finishes with 0x08BE59D4 and
// pulls the end back by the erased bytes. Returns a1.
void func_08BE6244(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    // (end - source) / 0x60: an exact division by 3 of the count of 0x20-byte units
    const s32 count = signed_of(static_cast<u32>(signed_of(word(rt, self + 4u) - source) >> 5) * 0xAAAAAAABu);
    u32 to = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i != count; ++i) {
            copy_record_head_148(rt, to, from);
            assign_member_148(rt, ctx, to + 0x20u, from + 0x20u);
            assign_member_148(rt, ctx, to + 0x40u, from + 0x40u);
            from += 0x60u;
            to += 0x60u;
        }
    }
    call(rt, ctx, 0x08BE59D4u, {to, word(rt, self + 4u), frame.at(0u)});
    const u32 erased = (source - destination) & ~0x1Fu;
    put(rt, self + 4u, word(rt, self + 4u) - erased);
    give(ctx, destination);
}

// Uninitialised copy of the 0x30-byte records [a0, a1) to a2, giving each the vtable 0x08CCDE00 (a null destination is
// skipped). Returns the end of the destination.
void func_08BE64BC(Runtime &rt, AllegrexContext &ctx) {
    u32 from = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 to = argument(ctx, 2);
    for (; from != last; from += 0x30u, to += 0x30u) {
        if (to == 0u) continue;
        copy_record_head_148(rt, to, from);
        put(rt, to, 0x08CCDE00u);
        copy_record_tail_148(rt, to, from);
    }
    give(ctx, to);
}

// Resizes the vector of 0x30-byte entries at a0 + 0xA8 to a1 entries: 0x08BE5A78 cuts the tail, 0x08BE6708 appends
// copies of a default entry built on the stack.
void func_08BE6A8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 size = argument(ctx, 1);
    const u32 vector = self + 0xA8u;
    GuestFrame frame(ctx, 0x40u);
    const u32 entry = frame.at(0u);
    call(rt, ctx, 0x089D76A8u, {entry});
    const u32 first = word(rt, self + 0xA8u);
    const u32 end = word(rt, vector + 4u);
    // (end - first) / 0x30: an exact division by 3 of the count of 0x10-byte units
    const u32 count = static_cast<u32>(signed_of(end - first) >> 4) * 0xAAAAAAABu;
    put(rt, entry, 0x08CCDE00u);
    for (u32 offset = 0x20u; offset < 0x30u; offset += 4u) put(rt, entry + offset, 0u);
    if (size < count) {
        call(rt, ctx, 0x08BE5A78u, {vector, first + size * 0x30u, end, entry});
    } else {
        call(rt, ctx, 0x08BE6708u, {vector, end, size - count, entry});
    }
    put(rt, entry, 0x08CCDE00u);
    give(ctx, 0x08CCDE00u);
    call(rt, ctx, 0x089D6684u, {entry});
}

// Fills the 0x60-byte records of [a0, a1) with the record at a2: the head fields and the two sub-objects at +0x20 and
// +0x40.
void func_08BE7730(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (u32 record = first; record != last; record += 0x60u) {
        give(ctx, copy_record_head_148(rt, record, source));
        assign_member_148(rt, ctx, record + 0x20u, source + 0x20u);
        assign_member_148(rt, ctx, record + 0x40u, source + 0x40u);
    }
}

} // namespace st_08BE09C0
} // namespace gt::game

GT_DECOMP(0x08BE09C0u, gt::game::st_08BE09C0::func_08BE09C0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE0FC4u, gt::game::st_08BE09C0::func_08BE0FC4, gt::ReturnKind::Word);
GT_DECOMP(0x08BE16D0u, gt::game::st_08BE09C0::func_08BE16D0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE38CCu, gt::game::st_08BE09C0::func_08BE38CC, gt::ReturnKind::Word);
GT_DECOMP(0x08BE449Cu, gt::game::st_08BE09C0::func_08BE449C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE45C4u, gt::game::st_08BE09C0::func_08BE45C4, gt::ReturnKind::Word);
GT_DECOMP(0x08BE5CB8u, gt::game::st_08BE09C0::func_08BE5CB8, gt::ReturnKind::Word);
GT_DECOMP(0x08BE5F04u, gt::game::st_08BE09C0::func_08BE5F04, gt::ReturnKind::Word);
GT_DECOMP(0x08BE6244u, gt::game::st_08BE09C0::func_08BE6244, gt::ReturnKind::Word);
GT_DECOMP(0x08BE64BCu, gt::game::st_08BE09C0::func_08BE64BC, gt::ReturnKind::Word);
GT_DECOMP(0x08BE6A8Cu, gt::game::st_08BE09C0::func_08BE6A8C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE7730u, gt::game::st_08BE09C0::func_08BE7730, gt::ReturnKind::Word);
