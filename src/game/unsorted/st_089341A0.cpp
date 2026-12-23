// Structured rewrites of functions from 089341A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089341A0 {

using namespace gt::game::structured;

// Unless the owner's 64-bit id (+0xF0/+0xF4) is all ones, looks it up and copies byte 5 of its record to owner+0x15D.
// Answers 0 when the lookup of the id fails, 1 otherwise.
void func_089341A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 id_low = word(rt, owner + 0xF0u);
    const u32 id_high = word(rt, owner + 0xF4u);
    if (id_low != 0xFFFFFFFFu || id_high != 0xFFFFFFFFu) {
        const u32 holder = call(rt, ctx, 0x089363FCu);
        if (call(rt, ctx, 0x089368DCu, {holder, 0u, id_low, id_high}) == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 again = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u, {again, 0u, id_low, id_high, frame.at(0u)});
        put8(rt, owner + 0x15Du, u8_at(rt, frame.at(5u)));
    }
    give(ctx, 1u);
}

// Looks up the record of the 64-bit id (a0, a1); when its first pair names another existing record, creates a 0xD0-byte
// object at 0x08CF2968 and fills it from that record. Answers 1 then, else 0.
void func_08934F78(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kObject = 0x08CF2968u;
    const u32 id_low = argument(ctx, 0);
    const u32 id_high = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = call(rt, ctx, 0x089363FCu, {id_low, id_high});
    if (call(rt, ctx, 0x089368DCu, {holder, 0u, id_low, id_high}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 again = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {again, 0u, id_low, id_high, frame.at(0u)});
    if (word(rt, frame.at(0u)) == 0xFFFFFFFFu && word(rt, frame.at(4u)) == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 third = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu, {third, 0u, word(rt, frame.at(0u)), word(rt, frame.at(4u))}) == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, kObject, call(rt, ctx, 0x08B62344u, {0xD0u}));
    const u32 fourth = call(rt, ctx, 0x089363FCu);
    const u32 object = word(rt, kObject);
    call(rt, ctx, 0x08936584u, {fourth, 0u, word(rt, frame.at(0u)), word(rt, frame.at(4u)), object});
    give(ctx, 1u);
}

// Fills the object a0 from the records of the 64-bit id (a2, a3) and of the id that first record names. Answers 0 when a
// lookup fails or one of the pairs at +0x18..+0x60 is all ones, else whether 0x0892ED70 accepts the object.
void func_08935640(Runtime &rt, AllegrexContext &ctx) {
    // {offset in the object, offset in the second record}, in the order they are stored.
    static constexpr u32 kFields[][2] = {
        {0x1Cu, 0x04u}, {0x20u, 0x08u}, {0x24u, 0x0Cu}, {0x28u, 0x28u}, {0x2Cu, 0x2Cu}, {0x30u, 0x58u},
        {0x34u, 0x5Cu}, {0x38u, 0x48u}, {0x3Cu, 0x4Cu}, {0x40u, 0x50u}, {0x44u, 0x54u}, {0x48u, 0x10u},
        {0x4Cu, 0x14u}, {0x50u, 0xB8u}, {0x54u, 0xBCu}, {0x58u, 0xC0u}, {0x5Cu, 0xC4u}, {0x60u, 0xC8u},
        {0x64u, 0xCCu}, {0x68u, 0x40u}, {0x6Cu, 0x44u}, {0x70u, 0x38u}, {0x74u, 0x3Cu}, {0x78u, 0x30u},
        {0x7Cu, 0x34u}, {0x80u, 0x70u}, {0x84u, 0x74u}, {0x88u, 0x78u}, {0x8Cu, 0x7Cu}, {0x90u, 0x80u},
        {0x94u, 0x84u}, {0x98u, 0x88u}, {0x9Cu, 0x8Cu}, {0xA0u, 0x60u}, {0xA4u, 0x64u}, {0xA8u, 0x68u},
        {0xACu, 0x6Cu}, {0xB0u, 0xA8u}, {0xB4u, 0xACu}, {0xB8u, 0xA0u}, {0xBCu, 0xA4u}, {0xC0u, 0xB0u},
        {0xC4u, 0xB4u}, {0xC8u, 0x98u}, {0xCCu, 0x9Cu}, {0xD0u, 0x90u}, {0xD4u, 0x94u}, {0xD8u, 0x18u},
        {0xDCu, 0x1Cu}, {0xE0u, 0x20u}, {0xE4u, 0x24u},
    };
    const u32 object = argument(ctx, 0);
    const u32 id_low = argument(ctx, 2);
    const u32 id_high = argument(ctx, 3);
    GuestFrame frame(ctx, 0x150u);
    const u32 first_record = frame.at(0u);
    const u32 second_record = frame.at(0x18u);

    const u32 holder = call(rt, ctx, 0x089363FCu, {object, argument(ctx, 1), id_low, id_high});
    if (call(rt, ctx, 0x089368DCu, {holder, 0u, id_low, id_high}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 second_holder = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {second_holder, 0u, id_low, id_high, first_record});
    if (word(rt, first_record + 8u) == 0xFFFFFFFFu && word(rt, first_record + 0xCu) == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 third_holder = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu,
             {third_holder, 0u, word(rt, first_record + 8u), word(rt, first_record + 0xCu)}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 fourth_holder = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u,
         {fourth_holder, 0u, word(rt, first_record + 8u), word(rt, first_record + 0xCu), second_record});
    call(rt, ctx, 0x089322CCu, {object});

    put(rt, object, word(rt, first_record));
    put(rt, object + 4u, word(rt, first_record + 4u));
    put(rt, object + 0x18u, word(rt, second_record));
    put(rt, object + 8u, id_low);
    put(rt, object + 0xCu, id_high);
    for (const auto &field : kFields) put(rt, object + field[0], word(rt, second_record + field[1]));
    put(rt, object + 0xE8u, 0xFFFFFFFFu);
    put(rt, object + 0xECu, 0xFFFFFFFFu);

    for (u32 offset = 0x18u; offset <= 0x60u; offset += 8u) {
        if (word(rt, object + offset) == 0xFFFFFFFFu && word(rt, object + offset + 4u) == 0xFFFFFFFFu) {
            give(ctx, 0u);
            return;
        }
    }
    call(rt, ctx, 0x08934238u, {object});
    const u32 extra_low = word(rt, first_record + 0x10u);
    const u32 extra_high = word(rt, first_record + 0x14u);
    put8(rt, object + 0x10u, 0u);
    if (extra_low != 0xFFFFFFFFu || extra_high != 0xFFFFFFFFu) {
        call(rt, ctx, 0x089354CCu, {object, 0u, extra_low, extra_high});
    }
    give(ctx, call(rt, ctx, 0x0892ED70u, {object}) != 0u ? 1u : 0u);
}

// Whether one of the entries of object a0, read one by one into a2 from the object's first one on, has a1 + 1 in its
// +4 word. a1 must be below the count 0x0893273C gives.
void func_08935D44(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 entry = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 count = signed_of(call(rt, ctx, 0x0893273Cu, {object, position, entry}));
    if (signed_of(position) >= count) {
        give(ctx, 0u);
        return;
    }
    const u32 holder = call(rt, ctx, 0x089363FCu);
    const u32 table = word(rt, holder + 0x1DCu);
    const u64 id = call_wide(rt, ctx, 0x08932730u, {object});
    const u32 again = call(rt, ctx, 0x089363FCu);
    const u32 record = call(rt, ctx, 0x08936578u, {again, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32)});
    const u32 first = call(rt, ctx, 0x089386DCu, {table, record});
    if (first != 0xFFFFFFFFu && count > 0) {
        const u32 wanted = position + 1u;
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            call(rt, ctx, 0x08938984u, {table, first + i, entry});
            if (word(rt, entry + 4u) == wanted) {
                give(ctx, 1u);
                return;
            }
        }
    }
    give(ctx, 0u);
}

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

// Has 0x08B10170 build a 0x3C-byte block from a1-a3, stores a2 and a3 at +4 and +8 of widget a0 and hands a copy of the
// block to 0x08937DCC. Answers a3 when that succeeds, else -1.
void func_08937F60(Runtime &rt, AllegrexContext &ctx) {
    const u32 widget = argument(ctx, 0);
    const u32 field_4 = argument(ctx, 2);
    const u32 field_8 = argument(ctx, 3);
    GuestFrame frame(ctx, 0xA0u);
    const u32 built = frame.at(0x40u);
    const u32 copy = frame.at(0u);
    call(rt, ctx, 0x08B10170u, {built, argument(ctx, 1), field_4, field_8, 1u});
    for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(rt, copy + offset, word(rt, built + offset));
    const u32 first = word(rt, built + 0x30u);
    const u32 third = word(rt, built + 0x38u);
    const u32 second = word(rt, built + 0x34u);
    put(rt, copy + 0x30u, first);
    put(rt, copy + 0x38u, third);
    put(rt, copy + 0x34u, second);
    put(rt, widget + 4u, field_4);
    put(rt, widget + 8u, field_8);
    const u32 done = call(rt, ctx, 0x08937DCCu, {widget, second, copy + 0x30u, built + 0x30u});
    give(ctx, done != 0u ? field_8 : 0xFFFFFFFFu);
}

// Binary search of the code a1 in the table of a0 (8-byte rows: bit length, symbol, code), trying lengths 9 to 32. Writes
// the symbol to a2 and answers the length, or 0 when no row matches.
void func_089382B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 code = argument(ctx, 1);
    const u32 symbol = argument(ctx, 2);
    const u32 header = word(rt, self + 0x10u);
    const u32 rows = word(rt, self + 0x18u);
    const u32 count = word(rt, header + 4u);
    for (u32 length = 9u; length != 33u; ++length) {
        const u32 key = code & ((1u << (length & 31u)) - 1u);
        s32 below = -1;
        s32 above = signed_of(count);
        do {
            const s32 middle = signed_of(static_cast<u32>(below) + static_cast<u32>(above)) >> 1;
            const u32 row = rows + static_cast<u32>(middle) * 8u;
            const u32 row_length = u8_at(rt, row);
            const u32 row_code = word(rt, row + 4u);
            const u32 row_symbol = u8_at(rt, row + 1u);
            if (row_code == key && row_length == length) {
                put8(rt, symbol, row_symbol);
                give(ctx, length);
                return;
            }
            if (row_length < length || (row_length == length && row_code < key)) {
                below = middle;
            } else {
                above = middle;
            }
        } while (static_cast<u32>(above) != static_cast<u32>(below) + 1u);
    }
    give(ctx, 0u);
}

// Counts the entries of table a0 equal to a1, from the one 0x089386DC finds on; -1 when it finds none.
void func_08938770(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 index = call(rt, ctx, 0x089386DCu, {self, wanted});
    if (index == 0xFFFFFFFFu) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    u32 matches = 1u;
    for (;;) {
        const u32 next = index + 1u;
        u32 value = 0xFFFFFFFFu;
        if (signed_of(next) >= 0) {
            const u32 table = word(rt, self + 4u);
            if (signed_of(next) < s32_at(rt, table + 8u)) value = word(rt, table + next * 8u + 0x10u);
        }
        if (value != wanted) break;
        if (signed_of(index) >= s32_at(rt, word(rt, self + 4u) + 8u)) break;
        index = next;
        ++matches;
    }
    give(ctx, matches);
}

} // namespace st_089341A0
} // namespace gt::game

GT_DECOMP(0x089341A0u, gt::game::st_089341A0::func_089341A0, gt::ReturnKind::Word);
GT_DECOMP(0x08934F78u, gt::game::st_089341A0::func_08934F78, gt::ReturnKind::Word);
GT_DECOMP(0x08935640u, gt::game::st_089341A0::func_08935640, gt::ReturnKind::Word);
GT_DECOMP(0x08935D44u, gt::game::st_089341A0::func_08935D44, gt::ReturnKind::Word);
GT_DECOMP(0x08936A00u, gt::game::st_089341A0::func_08936A00, gt::ReturnKind::Word);
GT_DECOMP(0x08937F60u, gt::game::st_089341A0::func_08937F60, gt::ReturnKind::Word);
GT_DECOMP(0x089382B0u, gt::game::st_089341A0::func_089382B0, gt::ReturnKind::Word);
GT_DECOMP(0x08938770u, gt::game::st_089341A0::func_08938770, gt::ReturnKind::Word);
