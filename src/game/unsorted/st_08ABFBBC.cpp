// Structured rewrites of functions from 08ABFBBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08ABFBBC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ABFBBC;

// Passes the object's field at +0x58 to 0x08B2235C when it is not null. a0 = object.
GT_FUNCTION(0x08ABFBBCu, func_08ABFBBC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 field_58 = word(game, a0 + 0x58u);
    if (field_58 != 0u) return func_08B2235C(game, field_58, a1);
    return field_58;
}

// Calls 0x08AC0880(a0, two zeroed words on the stack, a1).
GT_FUNCTION(0x08AC08D4u, func_08AC08D4, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    func_08AC0880(game, a0, frame.at(0u), a1);
}

// 0x08AC0AC4(1, 0xFFFF).
GT_FUNCTION(0x08AC0B08u, func_08AC0B08, Void, (Game &game)) {
    func_08AC0AC4(game, 1u, 0xFFFFu);
}

// 0x08AC0AC4(0, 0xFFFF).
GT_FUNCTION(0x08AC0B14u, func_08AC0B14, Void, (Game &game)) {
    func_08AC0AC4(game, 0u, 0xFFFFu);
}

// Calls 0x08AC1060(a0, a1, four zeroed words, a copy of the 8 bytes at a2, low byte of a3), all records on the stack.
GT_FUNCTION(0x08AC1264u, func_08AC1264, Word, (Game &game, u32 a0, u32 a1, u32 source, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 flag = a3 & 0xFFu;
    const u32 low = word(game, source), high = word(game, source + 4u);
    put(game, frame.at(8u), low);
    put(game, frame.at(0xCu), high);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    return func_08AC1060(game, a0, a1, frame.at(0u), frame.at(8u), flag);
}

// Destructor of the object in a0: destroys its element array and the member at +4, then continues in the base release 0x08B64654.
GT_FUNCTION(0x08AC1364u, func_08AC1364, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD6530u);
        destroy_elements_828(game.rt, game.ctx, self);
        put16(game, self + 0x3Cu, 0u);
        func_08AC2680(game, self + 4u);
        put(game, self, 0x08CD6578u);
    }
    func_08B64654(game, self);
}

// Clears the word at +0x40 of a0, then calls virtual +0x24 on each of the (half +0x3C) 0x2C-byte records at +0x38 and sets
// bit 1 of a record's word +0x20 when its word +8 is not zero.
GT_FUNCTION(0x08AC1654u, func_08AC1654, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 count = u16_at(game, self + 0x3Cu);
    put(game, self + 0x40u, 0u);
    if (count != 0u) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const u32 object = word(game, self + 0x38u) + offset;
            call_virtual(game, object, 0x24u, {object});
            ++index;
            const u32 record = word(game, self + 0x38u) + offset;
            offset += 0x2Cu;
            if (word(game, record + 8u) != 0u) put(game, record + 0x20u, word(game, record + 0x20u) | 2u);
        } while (index < u16_at(game, self + 0x3Cu));
    }
    return 0u;
}

// Reads the "TRGT" records of the block in a2 (offset of the first at half +0, count at half +2, size at byte +6 of each)
// into the two words at a1: for keys 0 and 1 of a record, the value 0x08AC2900 gives when 0x08AC2864 is not negative.
GT_FUNCTION(0x08AC1934u, func_08AC1934, Void, (Game &game, u32, u32 out, u32 block)) {
    Frame frame(game, 0x40u);
    const u32 second_key = frame.at(0u), first_key = frame.at(4u), reader = frame.at(8u), value = frame.at(0xCu);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    const u32 first = u16_at(game, block);
    const u32 count = u16_at(game, block + 2u);
    if (count == 0u) {
        return;
    }
    u32 record = block + first;
    s32 index = 0;
    do {
        func_08AC26A4(game, reader, record);
        const u32 kind = func_08AC2690(game, reader);
        ++index;
        if (kind == 0x54524754u) {  // "TRGT"
            func_08AC26D4(game, value, 0u);
            func_08AC2730(game, first_key, reader, 0u);
            put(game, value, word(game, first_key));
            func_08AC26DC(game);
            if (signed_of(func_08AC2864(game, value)) >= 0) put(game, out, func_08AC2900(game, value));
            func_08AC2730(game, second_key, reader, 1u);
            put(game, value, word(game, second_key));
            func_08AC26DC(game);
            if (signed_of(func_08AC2864(game, value)) >= 0) put(game, out + 4u, func_08AC2900(game, value));
            func_08AC26DC(game);
        }
        const u32 size = u8_at(game, record + 6u);
        record += size;
        func_08AC26B4(game);
    } while (index < signed_of(u16_at(game, block + 2u)));
}

// Tears down the object in a0: destroys its element array and the member at +4 and leaves it with the base vtable.
GT_FUNCTION(0x08AC1FE0u, func_08AC1FE0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD6530u);
    destroy_elements_828(game.rt, game.ctx, self);
    put16(game, self + 0x3Cu, 0u);
    func_08AC2680(game, self + 4u);
    put(game, self, 0x08CD6578u);
    return 0x08CD6578u;
}

// Virtual +0x1C of the object in a0 with f12 passed on as 16.16 fixed point in a2.
GT_FUNCTION(0x08AC2520u, func_08AC2520, Word, (Game &game, u32 a0, u32 a1, float f0)) {
    const float scaled = f0 * 65536.0f;
    const u32 table = word(game, a0);
    const u32 fixed = static_cast<u32>(gt::trunc_word(scaled));
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x1Cu), {a0, a1, fixed}).v0;
}

// 1 when the pointer at a0 is not null and the word at +4 of its target is not zero, else 0.
GT_FUNCTION(0x08AC2894u, func_08AC2894, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    return object != 0u && word(game, object + 4u) != 0u ? 1u : 0u;
}

// The float at +4 of the object the pointer at a0 refers to, or 0 when that pointer is null.
GT_FUNCTION(0x08AC28E8u, func_08AC28E8, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    return object != 0u ? float_at(game, object + 4u) : 0.0f;
}

} // namespace gt::game
