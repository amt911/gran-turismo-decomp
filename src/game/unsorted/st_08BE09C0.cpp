// Structured rewrites of functions from 08BE09C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08BE09C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BE09C0;

// Runs the bound member function of a0 (+0x28 object, +0x30/+0x34 member pointer) with a1 published at +0x18 meanwhile,
// holding the shared block at +0x2C. Returns the word at +0x1C as the call left it.
GT_FUNCTION(0x08BE09C0u, func_08BE09C0, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 block = word(game, self + 0x2Cu);
    retain_block(game, block);
    const u32 flags = word(game, self + 0x34u);
    put(game, self + 0x18u, value);
    put8(game, self + 0xEu, 0u);
    put(game, self + 0x1Cu, 0u);
    const u32 base = word(game, self + 0x28u);
    const u32 object = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = member_target_148(game, self, object, flags);
    call_pointer(game, target, {object, base, flags});
    put(game, self + 0x18u, 0u);
    const u32 result = word(game, self + 0x1Cu);
    release_block(game, block);
    return result;
}

// Runs the bound member function of a0 (+0x28 object, +0x30/+0x34 member pointer) with a1 published at +0x18 meanwhile,
// holding the shared block at +0x2C. Returns the word at +0x1C as the call left it.
GT_FUNCTION(0x08BE0FC4u, func_08BE0FC4, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 block = word(game, self + 0x2Cu);
    retain_block(game, block);
    const u32 flags = word(game, self + 0x34u);
    put(game, self + 0x18u, value);
    put8(game, self + 0xEu, 0u);
    put(game, self + 0x1Cu, 0u);
    const u32 base = word(game, self + 0x28u);
    const u32 object = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = member_target_148(game, self, object, flags);
    call_pointer(game, target, {object, base, flags});
    put(game, self + 0x18u, 0u);
    const u32 result = word(game, self + 0x1Cu);
    release_block(game, block);
    return result;
}

// Runs the bound member function of a0 (+0x28 object, +0x30/+0x34 member pointer), holding the shared block at +0x2C.
// Returns the word at +0x1C as the call left it.
GT_FUNCTION(0x08BE16D0u, func_08BE16D0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 block = word(game, self + 0x2Cu);
    retain_block(game, block);
    const u32 flags = word(game, self + 0x34u);
    put8(game, self + 0xEu, 0u);
    put(game, self + 0x1Cu, 0u);
    const u32 base = word(game, self + 0x28u);
    const u32 object = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = member_target_148(game, self, object, flags);
    call_pointer(game, target, {object, flags, base});
    const u32 result = word(game, self + 0x1Cu);
    release_block(game, block);
    return result;
}

// Destructor of a0: drops one use of the object at +0x10 (its count is at +0x2C), tearing it down when it had none,
// and leaves the base vtable in a0.
GT_FUNCTION(0x08BE38CCu, func_08BE38CC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, self + 0x10u);
    put(game, self, 0x08CC68A8u);
    func_08B34888(game, object);
    if (word(game, object + 0x2Cu) == 0u) {
        const u32 member = object + 0x34u;
        func_08B34B24(game, object);
        const u32 owner = word(game, member + 4u);
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, word(game, object + 0x34u)});
            put(game, member + 4u, 0u);
            put(game, object + 0x34u, 0u);
        }
        func_08B28BE0(game);
        func_08B64654(game, object);
    } else {
        u32 block = 0u;
        u32 owner = 0u;
        put(game, object + 0x2Cu, word(game, object + 0x2Cu) - 1u);
        if (word(game, object + 0x2Cu) == 0u) {
            const u32 held = word(game, object + 0x34u);
            if (held != 0u) {
                owner = word(game, object + 0x38u);
                block = held;
                put(game, object + 0x34u, 0u);
                put(game, object + 0x38u, 0u);
            }
            if (u8_at(game, object + 0x30u) != 0u) func_08B34C1C(game, object);
        }
        func_08B34B24(game, object);
        if (block != 0u) call_virtual(game, block, 8u, {block});
        if (owner != 0u) call_virtual(game, owner, 0u, {owner, block});
    }
    put(game, self, 0x08CBF488u);
    return 0x08CBF488u;
}

// Builds a 0x6C-byte object (from a record made out of a1, plus a2 and a3) into the shared pointer at a0
// (object, control block), then releases the temporary record's shared block.
GT_FUNCTION(0x08BE449Cu, func_08BE449C, Void, (Game &game, u32 out, u32 source, u32 third, u32 fourth)) {
    Frame frame(game, 0x30u);
    const u32 record = frame.at(0u);
    func_08BE43B0(game, record, source);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x6Cu));
    func_08962918(game, object, record, third);
    put(game, out, object);
    const u32 control = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, control + 4u, 1u);
    put(game, control, 0x08CC6940u);
    put(game, control + 8u, 1u);
    put(game, control + 0xCu, object);
    put(game, out + 4u, control);
    if (control == 0u && object != 0u) {
        func_08962A20(game, object);
        func_08B64654(game, object);
    }
    func_08B8E380(game, out + 4u, object, object);
    release_block(game, word(game, record + 4u));
}

// Sets up a0 from a1 (through a temporary record) and a2, releases the record's shared block and makes the list head
// at a0 + 0x98 empty. Returns that head.
GT_FUNCTION(0x08BE45C4u, func_08BE45C4, Void, (Game &game, u32 self, u32 source, u32 third)) {
    Frame frame(game, 0x20u);
    const u32 record = frame.at(0u);
    func_08BE43B0(game, record, source);
    func_08BE43B0(game, self, record);
    const u32 member = self + 8u;
    func_08B2C958(game, member, word(game, self), third);
    put(game, self + 0x68u, func_08B2D1A8(game, member));
    func_08B28D34(game, self + 0x6Cu);
    release_block(game, word(game, record + 4u));
    const u32 head = self + 0x98u;
    put(game, head, head);
    put(game, head + 4u, head);
}

// Erase of 0x40-byte records in the vector a0 (end at +4): moves [a2, end) down to a1, finishes with 0x08BE5988 and
// pulls the end back by the erased bytes. Returns a1.
GT_FUNCTION(0x08BE5CB8u, func_08BE5CB8, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x40u);
    const s32 count = signed_of(word(game, self + 4u) - source) >> 6;
    u32 to = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i != count; ++i) {
            copy_record_head_148(game, to, from);
            func_089FB570(game, to + 0x20u, from + 0x20u);
            func_089FB570(game, to + 0x30u, from + 0x30u);
            from += 0x40u;
            to += 0x40u;
        }
    }
    func_08BE5988(game, to, word(game, self + 4u), frame.at(0u));
    const u32 erased = (source - destination) & ~0x3Fu;
    put(game, self + 4u, word(game, self + 4u) - erased);
}

// Fills the 0x30-byte records of [a0, a1) with the record at a2 (+0 is left alone).
GT_FUNCTION(0x08BE5F04u, func_08BE5F04, Void, (Game &game, u32 first, u32 last, u32 source)) {
    for (u32 record = first; record != last; record += 0x30u) {
        (void)(copy_record_head_148(game, record, source));
        copy_record_tail_148(game, record, source);
    }
}

// Uninitialised copy of the 0x30-byte records [a0, a1) to a2, giving each the vtable 0x08CCDE00 (a null destination is
// skipped). Returns the end of the destination.
GT_FUNCTION(0x08BE64BCu, func_08BE64BC, Word, (Game &game, u32 from, u32 last, u32 to)) {
    for (; from != last; from += 0x30u, to += 0x30u) {
        if (to == 0u) continue;
        copy_record_head_148(game, to, from);
        put(game, to, 0x08CCDE00u);
        copy_record_tail_148(game, to, from);
    }
    return to;
}

// Resizes the vector of 0x30-byte entries at a0 + 0xA8 to a1 entries: 0x08BE5A78 cuts the tail, 0x08BE6708 appends
// copies of a default entry built on the stack.
GT_FUNCTION(0x08BE6A8Cu, func_08BE6A8C, Word, (Game &game, u32 self, u32 size)) {
    const u32 vector = self + 0xA8u;
    Frame frame(game, 0x40u);
    const u32 entry = frame.at(0u);
    func_089D76A8(game, entry);
    const u32 first = word(game, self + 0xA8u);
    const u32 end = word(game, vector + 4u);
    // (end - first) / 0x30: an exact division by 3 of the count of 0x10-byte units
    const u32 count = static_cast<u32>(signed_of(end - first) >> 4) * 0xAAAAAAABu;
    put(game, entry, 0x08CCDE00u);
    for (u32 offset = 0x20u; offset < 0x30u; offset += 4u) put(game, entry + offset, 0u);
    if (size < count) {
        func_08BE5A78(game, vector, first + size * 0x30u, end);
    } else {
        func_08BE6708(game, vector, end, size - count, entry);
    }
    put(game, entry, 0x08CCDE00u);
    return func_089D6684(game, entry);
}

// Fills the 0x60-byte records of [a0, a1) with the record at a2: the head fields and the two sub-objects at +0x20 and
// +0x40.
GT_FUNCTION(0x08BE7730u, func_08BE7730, Void, (Game &game, u32 first, u32 last, u32 source)) {
    Frame frame(game, 0x30u);
    for (u32 record = first; record != last; record += 0x60u) {
        (void)(copy_record_head_148(game, record, source));
        assign_member_148(game.rt, game.ctx, record + 0x20u, source + 0x20u);
        assign_member_148(game.rt, game.ctx, record + 0x40u, source + 0x40u);
    }
}

} // namespace gt::game
