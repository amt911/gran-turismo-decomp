// Structured rewrites of functions from 08C50EA4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C50EA4 {

using namespace gt::game::structured;

// Sets the vtable 0x08CD93D8 on the object at a0, calls 0x08C4F124(word(a0 + 8), word(a0 + 0xC), sp), frees the pointer
// at +8 when set, then the vtable becomes 0x08CD9428 and v0 is that value.
void func_08C50EA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    put(rt, self, 0x08CD93D8u);
    call(rt, ctx, 0x08C4F124u, {word(rt, self + 8u), word(rt, self + 0xCu), frame.at(0u)});
    const u32 owner = word(rt, self + 8u);
    if (owner != 0u) call(rt, ctx, guest::free, {owner});
    put(rt, self, 0x08CD9428u);
    give(ctx, 0x08CD9428u);
}

// Frees a circular list (head in a0): every node's member at +0x14 is released (0x08B61FC0) when present and the node is
// freed (guest::free), walking the ring until the next node is the head again. v0 ends as the last call's result.
void func_08C52288(Runtime &rt, AllegrexContext &ctx) {
    const u32 head = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, head);
    while (node != head) {
        const u32 inner = word(rt, node + 0x14u);
        const u32 next = word(rt, node);
        if (inner != 0u) call(rt, ctx, 0x08B61FC0u, {inner});
        call(rt, ctx, guest::free, {node});
        node = next;
    }
}

// Object constructor: base constructor 0x08B65660(object), vtable 0x08CDB088 at +0 and zeroed fields (words at +0x70,
// +0x78, +0x7C, +0x80, +0x84; bytes at +0x74 and +0x75). v0 = the vtable.
void func_08C546DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    call(rt, ctx, 0x08B65660u, {object});
    put(rt, object, 0x08CDB088u);
    put(rt, object + 0x84u, 0u);
    put(rt, object + 0x70u, 0u);
    put8(rt, object + 0x74u, 0u);
    put8(rt, object + 0x75u, 0u);
    put(rt, object + 0x78u, 0u);
    put(rt, object + 0x7Cu, 0u);
    put(rt, object + 0x80u, 0u);
    give(ctx, 0x08CDB088u);
}

// Same object constructor as func_08C546DC: base constructor 0x08B65660(object), vtable 0x08CDB088, zeroed fields. v0 = the vtable.
void func_08C54728(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    call(rt, ctx, 0x08B65660u, {object});
    put(rt, object, 0x08CDB088u);
    put(rt, object + 0x84u, 0u);
    put(rt, object + 0x70u, 0u);
    put8(rt, object + 0x74u, 0u);
    put8(rt, object + 0x75u, 0u);
    put(rt, object + 0x78u, 0u);
    put(rt, object + 0x7Cu, 0u);
    put(rt, object + 0x80u, 0u);
    give(ctx, 0x08CDB088u);
}

// (a0 = this, a1 = a signed byte): the object at +0x7C holds a 256-byte table at +0x1D and a flag at +0x1C (0 empty, 1 built,
// 2 mismatch). An empty table is filled 0..255, built by the virtual at +0x1C, compared with guest::memcmp, then the virtual
// at +0x18 is called with the byte; a built one reads the table entry. v0 = the sign-extended answer, or what 0x08B5A9FC leaves
// when there is no object.
void func_08C5477C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x110u);
    const u32 object = word(rt, self + 0x7Cu);
    if (object == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {self, byte});
        return;
    }
    if (s8_at(rt, object + 0x1Cu) != 0) {
        give(ctx, static_cast<u32>(static_cast<s32>(s8_at(rt, object + 0x1Du + (byte & 0xFFu)))));
        return;
    }
    for (u32 i = 0u; i != 0x100u; ++i) put8(rt, frame.at(0u) + i, i);
    const u32 table = object + 0x1Du;
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, frame.at(0u), frame.at(0x100u), table});
    put8(rt, object + 0x1Cu, 1u);
    const u32 mismatch = call(rt, ctx, guest::memcmp, {frame.at(0u), table, 0x100u});
    if (mismatch != 0u) put8(rt, object + 0x1Cu, 2u);
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, byte});
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s8>(given(ctx)))));
}

// Tail-calls the function pointer in a1 with a0 as its argument (t9 = a1, a0 passed through).
void func_08C55554(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 1);
    tail_call(ctx, target, {argument(ctx, 0), target});
}

// (a0 = object, a1 = source stream; v0 = object): the object's words +0 and +4 become -1 and +8..+0x1C zero; the source's
// sub-object (a1 + word(word(a1) - 0xC)) must have none of bits 0 and 2 set at +0x14, else the object is returned as it is.
// Otherwise its stream at +0x78 is asked (virtual +0x10) for eight words into sp + 0x20 with (sp + 0x20, stream, 0, 0, 1, 8)
// and those eight words go to the object's +0..+0x1C and to sp.
void func_08C557CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    Saved saved(rt, ctx, frame, {{17u, 0x44u}, {16u, 0x40u}, {31u, 0x48u}});
    put(rt, object, 0xFFFFFFFFu);
    put(rt, object + 4u, 0xFFFFFFFFu);
    for (u32 offset = 8u; offset <= 0x1Cu; offset += 4u) put(rt, object + offset, 0u);
    const u32 sub = source + word(rt, word(rt, source) - 0xCu);
    if ((word(rt, sub + 0x14u) & 5u) != 0u) {
        give(ctx, object);
        return;
    }
    const u32 stream = word(rt, sub + 0x78u);
    call_pointer(rt, ctx, word(rt, word(rt, stream) + 0x10u), {frame.at(0x20u), stream, 0u, 0u, 1u, 8u});
    for (u32 index = 0u; index < 8u; ++index) {
        const u32 value = word(rt, frame.at(0x20u + 4u * index));
        put(rt, object + 4u * index, value);
        put(rt, frame.at(4u * index), value);
    }
    give(ctx, object);
}

// Constructor: vtable 0x08CDB174 at self, 0x08CDB088 at self + 8, self + 4 cleared, self + 8 built (0x08B6543C), then the
// caller tail-calls 0x08B64654(self).
void func_08C55D88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CDB174u);
        put(rt, self + 8u, 0x08CDB088u);
        call(rt, ctx, 0x08B6543Cu, {self + 8u});
        put(rt, self + 4u, 0u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// (a0 = object, a1 = a signed byte): the object's +4 word is cleared and 0x08C55FDC(frame, object, 1) is run; when the frame's
// first byte is zero the object is returned. Otherwise the object's stream at +0x78 (through the vtable's -0xC adjust) is
// inspected: with room left (word +4 < word +8) the byte before the end is dropped when it matches the argument; when not, the
// stream's virtual +0x2C is called with the argument's low byte. A -1 answer from it runs 0x08C54CFC(object + adjust, word +0x14 | 1)
// first. The object is the return value.
void func_08C56804(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 value = static_cast<s32>(static_cast<s8>(argument(ctx, 1)));
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    put(rt, object + 4u, 0u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), object, 1u});
    if (u8_at(rt, frame.at(0u)) == 0u) {
        give(ctx, object);
        return;
    }
    const u32 vtable = word(rt, object);
    const u32 adjust = word(rt, vtable - 0xCu);
    const u32 stream = word(rt, object + adjust + 0x78u);
    const u32 mark = object + adjust;
    if (stream != 0u) {
        const u32 position = word(rt, stream + 4u);
        const u32 end = word(rt, stream + 8u);
        if (position < end) {
            if (s8_at(rt, end - 1u) == value) {
                put(rt, stream + 8u, end - 1u);
                give(ctx, object);
                return;
            }
        }
        const u32 result = call_pointer(rt, ctx, word(rt, word(rt, stream) + 0x2Cu), {stream, static_cast<u32>(value) & 0xFFu});
        if (result == 0xFFFFFFFFu) {
            call(rt, ctx, 0x08C54CFCu, {mark, word(rt, mark + 0x14u) | 1u});
            give(ctx, object);
            return;
        }
    } else {
        call(rt, ctx, 0x08C54CFCu, {mark, word(rt, mark + 0x14u) | 1u});
    }
    give(ctx, object);
}

// (a0 = object, a1 = destination, a2 = limit): calls 0x08C55FDC(frame byte, object, 1); when its byte is set, the object's
// source (begin..end bytes, or the virtual at +0x1C when empty) gives a count, and the virtual at +0x20 copies min(limit, count)
// into the destination; a count of -1 sets bit 1 of the block's flags via 0x08C54CFC. Returns the object's word at +4.
void func_08C5693C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 limit = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    put(rt, frame.at(0x10u), limit);
    put(rt, object + 4u, 0u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), object, 1u});
    if (u8_at(rt, frame.at(0u)) != 0u) {
        const u32 base = object + word(rt, word(rt, object) - 0xCu);
        const u32 source = word(rt, base + 0x78u);
        const u32 count = word(rt, source + 0xCu) - word(rt, source + 8u);
        u32 available = count;
        if (count == 0u) available = call_pointer(rt, ctx, word(rt, word(rt, source) + 0x1Cu), {source});
        put(rt, frame.at(4u), available);
        if (static_cast<s32>(available) > 0) {
            const u32 now = object + word(rt, word(rt, object) - 0xCu);
            const u32 stream = word(rt, now + 0x78u);
            const u32 amount = static_cast<s32>(limit) < static_cast<s32>(available) ? limit : available;
            const u32 copied = call_pointer(rt, ctx, word(rt, word(rt, stream) + 0x20u), {stream, destination, amount});
            put(rt, object + 4u, copied);
        } else if (available == 0xFFFFFFFFu) {
            const u32 block = object + word(rt, word(rt, object) - 0xCu);
            call(rt, ctx, 0x08C54CFCu, {block, word(rt, block + 0x14u) | 2u});
        }
    }
    give(ctx, word(rt, object + 4u));
}

// (a0 = object; v0 = the object): the object's word +4 is cleared and 0x08C55FDC(sp, object, 1) is asked; when its byte at sp is
// set, the stream at the sub-object's +0x78 (object + word(word(object) - 0xC) + 0x78) gives the next byte — from its buffer
// at +8 while that is below the end at +0xC, else from its virtual +0x28 — and a -1 marks the sub-object (its +0x14 or-ed with
// 2 through 0x08C54CFC), any other byte setting the object's word +4.
void func_08C56CB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    put(rt, object + 4u, 0u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), object, 1u});
    if (u8_at(rt, frame.at(0u)) == 0u) {
        give(ctx, object);
        return;
    }
    const u32 stream = word(rt, object + word(rt, word(rt, object) - 0xCu) + 0x78u);
    const u32 current = word(rt, stream + 8u);
    const u32 end = word(rt, stream + 0xCu);
    u32 byte;
    if (current < end) {
        byte = u8_at(rt, current);
        put(rt, stream + 8u, current + 1u);
    } else {
        byte = call_pointer(rt, ctx, word(rt, word(rt, stream) + 0x28u), {stream});
    }
    if (byte == 0xFFFFFFFFu) {
        const u32 base = object + word(rt, word(rt, object) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {base, word(rt, base + 0x14u) | 2u});
    } else {
        put(rt, object + 4u, 1u);
    }
    give(ctx, object);
}

// Calls 0x08C5477C(object + the offset-to-top word at the vtable's -0xC, 0xA), then tail-calls 0x08C56DDC(object, a1, the result).
void func_08C57034(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 argument_1 = argument(ctx, 1);
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        const u32 vtable = word(rt, object);
        result = call(rt, ctx, 0x08C5477Cu, {object + word(rt, vtable - 0xCu), 0xAu});
    }
    tail_call(ctx, 0x08C56DDCu, {object, argument_1, result});
}

} // namespace st_08C50EA4
} // namespace gt::game

GT_DECOMP(0x08C50EA4u, gt::game::st_08C50EA4::func_08C50EA4, gt::ReturnKind::Word);
GT_DECOMP(0x08C52288u, gt::game::st_08C50EA4::func_08C52288, gt::ReturnKind::Word);
GT_DECOMP(0x08C546DCu, gt::game::st_08C50EA4::func_08C546DC, gt::ReturnKind::Word);
GT_DECOMP(0x08C54728u, gt::game::st_08C50EA4::func_08C54728, gt::ReturnKind::Word);
GT_DECOMP(0x08C5477Cu, gt::game::st_08C50EA4::func_08C5477C, gt::ReturnKind::Word);
GT_DECOMP(0x08C55554u, gt::game::st_08C50EA4::func_08C55554, gt::ReturnKind::Word);
GT_DECOMP(0x08C557CCu, gt::game::st_08C50EA4::func_08C557CC, gt::ReturnKind::Word);
GT_DECOMP(0x08C55D88u, gt::game::st_08C50EA4::func_08C55D88, gt::ReturnKind::Word);
GT_DECOMP(0x08C56804u, gt::game::st_08C50EA4::func_08C56804, gt::ReturnKind::Word);
GT_DECOMP(0x08C5693Cu, gt::game::st_08C50EA4::func_08C5693C, gt::ReturnKind::Word);
GT_DECOMP(0x08C56CB4u, gt::game::st_08C50EA4::func_08C56CB4, gt::ReturnKind::Word);
GT_DECOMP(0x08C57034u, gt::game::st_08C50EA4::func_08C57034, gt::ReturnKind::Word);
