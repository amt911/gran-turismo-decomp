// Structured rewrites of functions from 08ABFBBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABFBBC {

using namespace gt::game::structured;

namespace {

// Destroys the array of 0x2C-byte elements held at owner+0x38 (count in the word before it), last element first, frees it
// and clears the field. With bit 0 of the half at owner+0x3E set the field is only cleared.
static void destroy_elements_828(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    const u32 elements = word(rt, owner + 0x38u);
    if (elements == 0u) return;
    if ((u16_at(rt, owner + 0x3Eu) & 1u) == 0u) {
        u32 element = elements + word(rt, elements - 4u) * 0x2Cu;
        if (elements != element) {
            do {
                element -= 0x2Cu;
                call_virtual(rt, ctx, element, 0u, {element});
            } while (word(rt, owner + 0x38u) != element);
        }
        call(rt, ctx, 0x08B61FC0u, {element - 4u});
    }
    put(rt, owner + 0x38u, 0u);
}

} // namespace

// Passes the object's field at +0x58 to 0x08B2235C when it is not null. a0 = object.
void func_08ABFBBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 field_58 = word(rt, argument(ctx, 0) + 0x58u);
    give(ctx, field_58);
    if (field_58 != 0u) tail_call(ctx, 0x08B2235Cu, {field_58});
}

// Calls 0x08AC0880(a0, two zeroed words on the stack, a1).
void func_08AC08D4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08AC0880u, {argument(ctx, 0), frame.at(0u), argument(ctx, 1)});
}

// 0x08AC0AC4(1, 0xFFFF).
void func_08AC0B08(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AC0AC4u, {1u, 0xFFFFu});
}

// 0x08AC0AC4(0, 0xFFFF).
void func_08AC0B14(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AC0AC4u, {0u, 0xFFFFu});
}

// Calls 0x08AC1060(a0, a1, four zeroed words, a copy of the 8 bytes at a2, low byte of a3), all records on the stack.
void func_08AC1264(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 source = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 low = word(rt, source), high = word(rt, source + 4u);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0xCu), high);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    give(ctx, low);
    call(rt, ctx, 0x08AC1060u, {argument(ctx, 0), argument(ctx, 1), frame.at(0u), frame.at(8u), flag});
}

// Destructor of the object in a0: destroys its element array and the member at +4, then continues in the base release 0x08B64654.
void func_08AC1364(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD6530u);
        destroy_elements_828(rt, ctx, self);
        put16(rt, self + 0x3Cu, 0u);
        call(rt, ctx, 0x08AC2680u, {self + 4u});
        put(rt, self, 0x08CD6578u);
        give(ctx, 0x08CD6578u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Clears the word at +0x40 of a0, then calls virtual +0x24 on each of the (half +0x3C) 0x2C-byte records at +0x38 and sets
// bit 1 of a record's word +0x20 when its word +8 is not zero.
void func_08AC1654(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = u16_at(rt, self + 0x3Cu);
    put(rt, self + 0x40u, 0u);
    if (count != 0u) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const u32 object = word(rt, self + 0x38u) + offset;
            call_virtual(rt, ctx, object, 0x24u, {object});
            ++index;
            const u32 record = word(rt, self + 0x38u) + offset;
            offset += 0x2Cu;
            if (word(rt, record + 8u) != 0u) put(rt, record + 0x20u, word(rt, record + 0x20u) | 2u);
        } while (index < u16_at(rt, self + 0x3Cu));
    }
    give(ctx, 0u);
}

// Reads the "TRGT" records of the block in a2 (offset of the first at half +0, count at half +2, size at byte +6 of each)
// into the two words at a1: for keys 0 and 1 of a record, the value 0x08AC2900 gives when 0x08AC2864 is not negative.
void func_08AC1934(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    const u32 block = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 second_key = frame.at(0u), first_key = frame.at(4u), reader = frame.at(8u), value = frame.at(0xCu);
    put(rt, out, 0u);
    put(rt, out + 4u, 0u);
    const u32 first = u16_at(rt, block);
    const u32 count = u16_at(rt, block + 2u);
    if (count == 0u) {
        give(ctx, first);
        return;
    }
    u32 record = block + first;
    s32 index = 0;
    do {
        call(rt, ctx, 0x08AC26A4u, {reader, record});
        const u32 kind = call(rt, ctx, 0x08AC2690u, {reader});
        ++index;
        if (kind == 0x54524754u) {  // "TRGT"
            call(rt, ctx, 0x08AC26D4u, {value, 0u});
            call(rt, ctx, 0x08AC2730u, {first_key, reader, 0u});
            put(rt, value, word(rt, first_key));
            call(rt, ctx, 0x08AC26DCu, {first_key});
            if (signed_of(call(rt, ctx, 0x08AC2864u, {value})) >= 0) put(rt, out, call(rt, ctx, 0x08AC2900u, {value}));
            call(rt, ctx, 0x08AC2730u, {second_key, reader, 1u});
            put(rt, value, word(rt, second_key));
            call(rt, ctx, 0x08AC26DCu, {second_key});
            if (signed_of(call(rt, ctx, 0x08AC2864u, {value})) >= 0) put(rt, out + 4u, call(rt, ctx, 0x08AC2900u, {value}));
            call(rt, ctx, 0x08AC26DCu, {value});
        }
        const u32 size = u8_at(rt, record + 6u);
        record += size;
        call(rt, ctx, 0x08AC26B4u, {reader});
    } while (index < signed_of(u16_at(rt, block + 2u)));
    give(ctx, 0u);
}

// Tears down the object in a0: destroys its element array and the member at +4 and leaves it with the base vtable.
void func_08AC1FE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD6530u);
    destroy_elements_828(rt, ctx, self);
    put16(rt, self + 0x3Cu, 0u);
    call(rt, ctx, 0x08AC2680u, {self + 4u});
    put(rt, self, 0x08CD6578u);
    give(ctx, 0x08CD6578u);
}

// Virtual +0x1C of the object in a0 with f12 passed on as 16.16 fixed point in a2.
void func_08AC2520(Runtime &rt, AllegrexContext &ctx) {
    const float scaled = float_argument(ctx, 0) * 65536.0f;
    const u32 table = word(rt, argument(ctx, 0));
    const u32 fixed = static_cast<u32>(gt::trunc_word(scaled));
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x1Cu), {argument(ctx, 0), argument(ctx, 1), fixed});
}

// 1 when the pointer at a0 is not null and the word at +4 of its target is not zero, else 0.
void func_08AC2894(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    give(ctx, object != 0u && word(rt, object + 4u) != 0u ? 1u : 0u);
}

// The float at +4 of the object the pointer at a0 refers to, or 0 when that pointer is null.
void func_08AC28E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    give_float(ctx, object != 0u ? float_at(rt, object + 4u) : 0.0f);
}

} // namespace st_08ABFBBC
} // namespace gt::game

GT_DECOMP(0x08ABFBBCu, gt::game::st_08ABFBBC::func_08ABFBBC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC08D4u, gt::game::st_08ABFBBC::func_08AC08D4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0B08u, gt::game::st_08ABFBBC::func_08AC0B08, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0B14u, gt::game::st_08ABFBBC::func_08AC0B14, gt::ReturnKind::Word);
GT_DECOMP(0x08AC1264u, gt::game::st_08ABFBBC::func_08AC1264, gt::ReturnKind::Word);
GT_DECOMP(0x08AC1364u, gt::game::st_08ABFBBC::func_08AC1364, gt::ReturnKind::Word);
GT_DECOMP(0x08AC1654u, gt::game::st_08ABFBBC::func_08AC1654, gt::ReturnKind::Word);
GT_DECOMP(0x08AC1934u, gt::game::st_08ABFBBC::func_08AC1934, gt::ReturnKind::Word);
GT_DECOMP(0x08AC1FE0u, gt::game::st_08ABFBBC::func_08AC1FE0, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2520u, gt::game::st_08ABFBBC::func_08AC2520, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2894u, gt::game::st_08ABFBBC::func_08AC2894, gt::ReturnKind::Word);
GT_DECOMP(0x08AC28E8u, gt::game::st_08ABFBBC::func_08AC28E8, gt::ReturnKind::Float);
