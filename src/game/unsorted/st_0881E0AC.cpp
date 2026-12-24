// Structured rewrites of functions from 0881E0AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881E0AC {

using namespace gt::game::structured;

// Gives `out` (a0) a new list with, for each car name in the argument list (a3), an item for every entry of that car whose
// byte at +2 has a non-zero low nibble, or one empty item when it has none. a1 refers to the car collection.
void func_0881E0AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 reference = argument(ctx, 1);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    const u32 empty_item = frame.at(0u);
    const u32 item = frame.at(4u);
    const u32 names_holder = frame.at(0xCu);
    const u32 list_holder = frame.at(0x10u);
    put(rt, frame.at(0x28u), out);
    call(rt, ctx, 0x0881BD98u, {frame.at(8u), reference});
    const u32 engine = word(rt, frame.at(8u));
    if (engine == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    const u32 engine_object = call(rt, ctx, 0x0881B068u, {engine});
    put(rt, frame.at(0x24u), engine_object);
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    call(rt, ctx, 0x08A98674u, {names_holder, arguments});
    call(rt, ctx, 0x08A98A70u, {list_holder});
    put(rt, frame.at(0x20u), 0u);
    for (u32 index = 0u;; ++index) {
        const u32 names = word(rt, names_holder);
        if (names == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        const u32 begin = word(rt, names + 0x14u);
        const s32 size = signed_of(word(rt, names + 0x18u) - begin) >> 2;
        if (!(index < static_cast<u32>(size))) break;
        const u32 name_object = word(rt, begin + index * 4u);
        if (name_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
        const u32 code_low = call_virtual(rt, ctx, name_object, 0x50u, {name_object});
        const u32 code_high = given_high(ctx);
        const s32 count = signed_of(call(rt, ctx, 0x08930458u, {code_low, code_high}));
        const u32 entries = call(rt, ctx, 0x0881A840u, {engine_object, 0u, code_low, code_high});
        bool added = false;
        for (s32 position = 0; position < count; ++position) {
            const u32 flags = u8_at(rt, entries + static_cast<u32>(position) + 2u) & 0xFu;
            if (flags == 0u) continue;
            const u32 list = word(rt, list_holder);
            if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
            call(rt, ctx, 0x0884CD28u, {item, 0u, code_low, code_high, static_cast<u32>(position), flags});
            const u32 list_entries = list + 0x14u;
            const u32 finish = word(rt, list_entries + 4u);
            if (finish == word(rt, list_entries + 8u)) {
                call(rt, ctx, 0x08B8A03Cu, {list_entries, finish, item});
            } else if (finish != 0u) {
                call(rt, ctx, 0x08A76ABCu, {finish, item});
                put(rt, list_entries + 4u, word(rt, list_entries + 4u) + 4u);
            } else {
                put(rt, list_entries + 4u, finish + 4u);
            }
            call(rt, ctx, guest::holder_destroy, {item});
            added = true;
        }
        if (added) {
            put(rt, frame.at(0x20u), word(rt, frame.at(0x20u)) + 1u);
            continue;
        }
        const u32 list = word(rt, list_holder);
        if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        call(rt, ctx, 0x0884CD28u, {empty_item, 0u, code_low, code_high, 0u, 0u});
        const u32 list_entries = list + 0x14u;
        const u32 finish = word(rt, list_entries + 4u);
        if (finish == word(rt, list_entries + 8u)) {
            call(rt, ctx, 0x08B8A03Cu, {list_entries, finish, empty_item});
        } else if (finish != 0u) {
            call(rt, ctx, 0x08A76ABCu, {finish, empty_item});
            put(rt, list_entries + 4u, word(rt, list_entries + 4u) + 4u);
        } else {
            put(rt, list_entries + 4u, finish + 4u);
        }
        call(rt, ctx, guest::holder_destroy, {empty_item});
        put(rt, frame.at(0x20u), word(rt, frame.at(0x20u)) + 1u);
    }
    const u32 target = word(rt, frame.at(0x28u));
    if (target != list_holder) call(rt, ctx, guest::holder_reset, {target, word(rt, list_holder)});
    call(rt, ctx, guest::holder_destroy, {list_holder});
    call(rt, ctx, guest::holder_destroy, {names_holder});
}

// Counts the cells of the table's rows (second argument: result array or 0) that pass the two name filters (third and
// fourth arguments); with a result, an entry is made for each such cell and the array of them is assigned to it.
void func_0881F5CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    const bool want_named = (argument(ctx, 2) & 0xFFu) != 0u;
    const bool exclude_named = (argument(ctx, 3) & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x60u);
    const u32 filler = frame.at(0u), array = frame.at(4u), entry = frame.at(8u);
    const u32 saved_result = frame.at(0x20u);
    const u32 capacity = word(rt, table + 8u);
    put(rt, saved_result, result);
    put(rt, frame.at(0x1Cu), capacity);
    put(rt, frame.at(0x24u), want_named ? 1u : 0u);
    call(rt, ctx, 0x08A98C1Cu, {array, capacity});
    const u32 rows = word(rt, table);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x14u), rows);
    if (signed_of(rows) > 0) {
        put(rt, frame.at(0x10u), 0u);
        for (s32 row = 0; row != s32_at(rt, frame.at(0x14u)); ++row) {
            const u32 row_offset = static_cast<u32>(row) * 0x22u;
            for (u32 column = 0u; column != 0x20u; ++column) {
                const u32 row_at = word(rt, table + 0x30u) + row_offset;
                const u32 kind = u8_at(rt, row_at + column + 2u) & 0xFu;
                if (kind == 0u) continue;
                const u32 id = u16_at(rt, row_at);
                bool pass = true;
                if (want_named) {
                    const u32 name = call(rt, ctx, 0x0892C7C8u, {id, 0u});
                    const u32 first_match = call(rt, ctx, 0x08937A60u, {0x08C98F20u, name});
                    const u32 second_match = call(rt, ctx, 0x08937A60u, {0x08C99284u, name});
                    pass = first_match != 0u && second_match == 0u;
                }
                if (exclude_named) {
                    const u32 name = call(rt, ctx, 0x0892C7C8u, {id, 0u});
                    if (call(rt, ctx, 0x08937A60u, {0x08C98F20u, name}) != 0u) continue;
                } else if (!pass) {
                    continue;
                }
                if (word(rt, saved_result) != 0u) {
                    call(rt, ctx, 0x0884CD28u, {entry, 0u, id, 0u, column, kind});
                    const s32 limit = s32_at(rt, frame.at(0x1Cu));
                    const s32 count = s32_at(rt, frame.at(0x18u));
                    const u32 holder = word(rt, array);
                    if (count < limit) {
                        const u32 slot = word(rt, word(rt, array) + 0x14u) + static_cast<u32>(count) * 4u;
                        if (slot != entry) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, entry)});
                    } else {
                        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
                        const u32 entries = holder + 0x14u;
                        const u32 finish = word(rt, entries + 4u);
                        if (finish == word(rt, entries + 8u)) {
                            call(rt, ctx, 0x08B8A03Cu, {entries, finish, entry});
                        } else if (finish != 0u) {
                            call(rt, ctx, 0x08A76ABCu, {finish, entry});
                            put(rt, entries + 4u, word(rt, entries + 4u) + 4u);
                        } else {
                            put(rt, entries + 4u, finish + 4u);
                        }
                    }
                    call(rt, ctx, guest::holder_destroy, {entry});
                }
                put(rt, frame.at(0x18u), word(rt, frame.at(0x18u)) + 1u);
            }
            put(rt, frame.at(0x10u), static_cast<u32>(row + 1));
        }
    }
    if (word(rt, saved_result) != 0u) {
        const u32 holder = word(rt, array);
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        const u32 entries = holder + 0x14u;
        call(rt, ctx, 0x08A76AA0u, {filler});
        const u32 begin = word(rt, holder + 0x14u);
        const u32 finish = word(rt, entries + 4u);
        const u32 size = static_cast<u32>(signed_of(finish - begin) >> 2);
        const u32 wanted = word(rt, frame.at(0x18u));
        if (wanted < size) {
            call(rt, ctx, 0x08B85798u, {entries, begin + wanted * 4u, finish});
        } else {
            call(rt, ctx, 0x08B85F30u, {entries, finish, wanted - size, filler});
        }
        call(rt, ctx, guest::holder_destroy, {filler});
        const u32 target = word(rt, saved_result);
        if (target != array) call(rt, ctx, guest::holder_reset, {target, word(rt, array)});
    }
    call(rt, ctx, guest::holder_destroy, {array});
    give(ctx, word(rt, frame.at(0x18u)));
}

// For two 0x30-byte records from a2: applies the count from 0x088D698C, and for a used record sets it up (bytes t1, sign of
// t0) and passes it to 0x0885DF24 with a3 and a flag (t2 or from the table). Tail-calls 0x088F8A84(a0->[0x5B4], a1, t0 >= 0).
void func_0885F938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 record = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const s32 count_input = signed_of(argument(ctx, 4));
    const u32 first_flag = argument(ctx, 5) & 0xFFu;
    const u32 second_flag = argument(ctx, 6) & 0xFFu;
    const u32 negative = count_input < 0 ? 1u : 0u;
    const u32 count = negative != 0u ? 0u : static_cast<u32>(count_input);
    u32 final_count = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(4u), value);
        put(rt, frame.at(0u), count);
        u32 entry = self + index * 0x50u + 0x4120u;
        for (u32 i = 0u; i != 2u; ++i) {
            const u32 found = call(rt, ctx, 0x088D698Cu, {word(rt, self + 0x5ACu)});
            const bool positive = signed_of(found) > 0;
            if (positive) call(rt, ctx, 0x08897130u, {record, found});
            // a1 is still `found` (0x088977D4 ignores it) and a0 becomes `record` again
            const u32 state = call(rt, ctx, 0x088977D4u, {record, found});
            if (state != 0xFFFFFFFFu) {
                // a0 is reloaded with `record` in the delay slot; a1 takes first_flag
                call(rt, ctx, 0x0889715Cu, {record, first_flag});
                call(rt, ctx, 0x088975B4u, {record, negative});
                if (call(rt, ctx, 0x088D4D9Cu, {word(rt, self + 0x5ACu) + 4u}) == 1u) {
                    if (index == 2u) call(rt, ctx, 0x088975B4u, {record, 1u});
                }
                const s32 selection = s8_at(rt, entry + 4u);
                u32 flag = second_flag;
                if (selection != -1) flag = u8_at(rt, self + static_cast<u32>(selection) * 0x50u + 0x4138u);
                call(rt, ctx, 0x0885DF24u, {self, index, word(rt, frame.at(4u)), record, i, flag});
            }
            ++entry;
            record += 0x30u;
        }
        final_count = word(rt, frame.at(0u));
    }
    tail_call(ctx, 0x088F8A84u, {word(rt, self + 0x5B4u), index, final_count});
}

// Passes three sums of floats of the object at self+0xC, each converted by 0x08B70F28, to 0x08B96B54 on the output (a1) under
// the keys 0x08C9F858, 0x08C9F868 and 0x08C9F878.
void func_08871614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    u32 low = 0u;
    u32 high = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{16u, 0u}, {31u, 4u}});
        const u32 source = word(rt, self + 0xCu);
        const float x = float_at(rt, source + 4u) + float_at(rt, source + 0x1Cu);
        const float y = float_at(rt, source + 0x28u) + float_at(rt, source + 0x40u);
        const float z = float_at(rt, source + 0x4Cu) + float_at(rt, source + 0x64u);
        const GuestResult first = call_full(rt, ctx, 0x08B70F28u, {}, {x});
        call(rt, ctx, 0x08B96B54u, {output, 0x08C9F858u, first.v0, first.v1});
        const GuestResult second = call_full(rt, ctx, 0x08B70F28u, {}, {y});
        call(rt, ctx, 0x08B96B54u, {output, 0x08C9F868u, second.v0, second.v1});
        // the third result stays in v0/v1 for the tail call
        call_full(rt, ctx, 0x08B70F28u, {}, {z});
        low = given(ctx);
        high = given_high(ctx);
    }
    tail_call(ctx, 0x08B96B54u, {output, 0x08C9F878u, low, high});
}

} // namespace st_0881E0AC
} // namespace gt::game

GT_DECOMP(0x0881E0ACu, gt::game::st_0881E0AC::func_0881E0AC, gt::ReturnKind::Word);
GT_DECOMP(0x0881F5CCu, gt::game::st_0881E0AC::func_0881F5CC, gt::ReturnKind::Word);
GT_DECOMP(0x0885F938u, gt::game::st_0881E0AC::func_0885F938, gt::ReturnKind::Word);
GT_DECOMP(0x08871614u, gt::game::st_0881E0AC::func_08871614, gt::ReturnKind::Word);
