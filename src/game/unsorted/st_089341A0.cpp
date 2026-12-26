// Structured rewrites of functions from 089341A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089341A0 {

using namespace gt::game::structured;

// Sets the mode of object a0 to the one named a1 (0 if none of the nine matches) and, when it changes, gives every shown
// widget and the title the text built from the object's prefix, the item's name and the mode's name.
void func_08936A00(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kModeNames = 0x08CDDE0Cu;
    constexpr u32 kItemNames = 0x08CDDE40u;
    constexpr u32 kPageItems = 0x08CDDEF0u;  // signed bytes, ended by 0x2C
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x130u);

    u32 mode = 0u;
    for (u32 i = 0u; i != 9u; ++i) {
        if (call(rt, ctx, guest::strcmp, {name, word(rt, kModeNames + i * 4u)}) == 0u) {
            mode = i;
            break;
        }
    }
    if (mode == word(rt, self + 8u)) {
        give(ctx, 0x08CE0000u);  // the high half of the tables' address, loaded in the branch's delay slot
        return;
    }
    put(rt, self + 8u, mode);

    const u32 text = frame.at(0u);
    const u32 prefix = self + 0xCu;
    const auto compose = [&](u32 item, u32 suffix) {
        call(rt, ctx, 0x08B7BB6Cu, {text, prefix});
        call(rt, ctx, 0x08B7B9ACu, {text, word(rt, kItemNames + item * 4u)});
        call(rt, ctx, 0x08B7B9ACu, {text, word(rt, kModeNames + word(rt, self + 8u) * 4u)});
        call(rt, ctx, 0x08B7B9ACu, {text, suffix});
    };
    const auto apply = [&](u32 function, u32 widget) {
        call(rt, ctx, function, {widget, text, word(rt, widget + 4u), word(rt, widget + 8u)});
    };

    for (u32 item = 0u; item != 0x2Cu; ++item) {
        if (call(rt, ctx, 0x08936498u, {self, item}) != 0u) {
            compose(item, 0x08CA21C8u);
            apply(0x08938B0Cu, word(rt, self + item * 4u + 0x13Cu));
        }
    }
    for (u32 cursor = kPageItems;; ++cursor) {
        const s32 item = s8_at(rt, cursor);
        if (item == 0x2C) break;
        const u32 index = static_cast<u32>(item);
        if (call(rt, ctx, 0x08936498u, {self, index}) != 0u) {
            compose(index, 0x08CA21D0u);
            apply(0x08937F60u, word(rt, self + index * 4u + 0x8Cu));
        }
    }
    call(rt, ctx, 0x08B7BB6Cu, {text, prefix});
    call(rt, ctx, 0x08B7B9ACu, {text, word(rt, kModeNames + word(rt, self + 8u) * 4u)});
    call(rt, ctx, 0x08B7B9ACu, {text, 0x08CA21D8u});
    apply(0x08937CA0u, word(rt, self + 0x1F0u));
}

} // namespace st_089341A0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089341A0;

// Looks up the record of the 64-bit id (a0, a1); when its first pair names another existing record, creates a 0xD0-byte
// object at 0x08CF2968 and fills it from that record. Answers 1 then, else 0.
GT_FUNCTION(0x08934F78u, func_08934F78, Void, (Game &game, u32 id_low, u32 id_high)) {
    constexpr u32 kObject = 0x08CF2968u;
    Frame frame(game, 0x30u);
    const u32 holder = func_089363FC(game);
    if (func_089368DC(game, holder, 0u, id_low, id_high) == 0u) {
        return;
    }
    const u32 again = func_089363FC(game);
    func_08936584(game, again, 0u, id_low, id_high, frame.at(0u));
    if (word(game, frame.at(0u)) == 0xFFFFFFFFu && word(game, frame.at(4u)) == 0xFFFFFFFFu) {
        return;
    }
    const u32 third = func_089363FC(game);
    if (func_089368DC(game, third, 0u, word(game, frame.at(0u)), word(game, frame.at(4u))) == 0u) {
        return;
    }
    put(game, kObject, static_cast<u32>(func_08B62344(game, 0xD0u)));
    const u32 fourth = func_089363FC(game);
    const u32 object = word(game, kObject);
    func_08936584(game, fourth, 0u, word(game, frame.at(0u)), word(game, frame.at(4u)), object);
}

// Whether one of the entries of object a0, read one by one into a2 from the object's first one on, has a1 + 1 in its
// +4 word. a1 must be below the count 0x0893273C gives.
GT_FUNCTION(0x08935D44u, func_08935D44, Void, (Game &game, u32 object, u32 position, u32 entry)) {
    Frame frame(game, 0x20u);
    const s32 count = signed_of(func_0893273C(game, object));
    if (signed_of(position) >= count) {
        return;
    }
    const u32 holder = func_089363FC(game);
    const u32 table = word(game, holder + 0x1DCu);
    const u64 id = func_08932730(game, object);
    const u32 again = func_089363FC(game);
    const u32 record = func_08936578(game, again, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32));
    const u32 first = func_089386DC(game, table, record);
    if (first != 0xFFFFFFFFu && count > 0) {
        const u32 wanted = position + 1u;
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            func_08938984(game, table, first + i, entry);
            if (word(game, entry + 4u) == wanted) {
                return;
            }
        }
    }
}

// Has 0x08B10170 build a 0x3C-byte block from a1-a3, stores a2 and a3 at +4 and +8 of widget a0 and hands a copy of the
// block to 0x08937DCC. Answers a3 when that succeeds, else -1.
GT_FUNCTION(0x08937F60u, func_08937F60, Word, (Game &game, u32 widget, u32 a1, u32 field_4, u32 field_8)) {
    Frame frame(game, 0xA0u);
    const u32 built = frame.at(0x40u);
    const u32 copy = frame.at(0u);
    func_08B10170(game, built, a1, field_4, field_8, 1u);
    for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(game, copy + offset, word(game, built + offset));
    const u32 first = word(game, built + 0x30u);
    const u32 third = word(game, built + 0x38u);
    const u32 second = word(game, built + 0x34u);
    put(game, copy + 0x30u, first);
    put(game, copy + 0x38u, third);
    put(game, copy + 0x34u, second);
    put(game, widget + 4u, field_4);
    put(game, widget + 8u, field_8);
    const u32 done = func_08937DCC(game, widget);
    return done != 0u ? field_8 : 0xFFFFFFFFu;
}

// Binary search of the code a1 in the table of a0 (8-byte rows: bit length, symbol, code), trying lengths 9 to 32. Writes
// the symbol to a2 and answers the length, or 0 when no row matches.
GT_FUNCTION(0x089382B0u, func_089382B0, Word, (Game &game, u32 self, u32 code, u32 symbol)) {
    const u32 header = word(game, self + 0x10u);
    const u32 rows = word(game, self + 0x18u);
    const u32 count = word(game, header + 4u);
    for (u32 length = 9u; length != 33u; ++length) {
        const u32 key = code & ((1u << (length & 31u)) - 1u);
        s32 below = -1;
        s32 above = signed_of(count);
        do {
            const s32 middle = signed_of(static_cast<u32>(below) + static_cast<u32>(above)) >> 1;
            const u32 row = rows + static_cast<u32>(middle) * 8u;
            const u32 row_length = u8_at(game, row);
            const u32 row_code = word(game, row + 4u);
            const u32 row_symbol = u8_at(game, row + 1u);
            if (row_code == key && row_length == length) {
                put8(game, symbol, row_symbol);
                return length;
            }
            if (row_length < length || (row_length == length && row_code < key)) {
                below = middle;
            } else {
                above = middle;
            }
        } while (static_cast<u32>(above) != static_cast<u32>(below) + 1u);
    }
    return 0u;
}

// Counts the entries of table a0 equal to a1, from the one 0x089386DC finds on; -1 when it finds none.
GT_FUNCTION(0x08938770u, func_08938770, Word, (Game &game, u32 self, u32 wanted)) {
    Frame frame(game, 0x10u);
    u32 index = func_089386DC(game, self, wanted);
    if (index == 0xFFFFFFFFu) {
        return 0xFFFFFFFFu;
    }
    u32 matches = 1u;
    for (;;) {
        const u32 next = index + 1u;
        u32 value = 0xFFFFFFFFu;
        if (signed_of(next) >= 0) {
            const u32 table = word(game, self + 4u);
            if (signed_of(next) < s32_at(game, table + 8u)) value = word(game, table + next * 8u + 0x10u);
        }
        if (value != wanted) break;
        if (signed_of(index) >= s32_at(game, word(game, self + 4u) + 8u)) break;
        index = next;
        ++matches;
    }
    return matches;
}

} // namespace gt::game

GT_DECOMP(0x08936A00u, gt::game::st_089341A0::func_08936A00, gt::ReturnKind::Word);
