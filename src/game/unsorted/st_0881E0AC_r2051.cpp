// Structured rewrites of functions from 0881E0AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881E0AC_r2051 {

using namespace gt::game::structured;

// Counts the cells of the table's rows (second argument: result array or 0) that pass the two name filters (third and
// fourth arguments); with a result, an entry is made for each such cell and the array of them is assigned to it.
void func_0881F5CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    const u32 want_named = argument(ctx, 2) & 0xFFu;
    const bool exclude_named = (argument(ctx, 3) & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x60u);
    const u32 filler = frame.at(0u), array = frame.at(4u), entry = frame.at(8u);
    const u32 saved_result = frame.at(0x20u);
    const u32 capacity = word(rt, table + 8u);
    put(rt, saved_result, result);
    put(rt, frame.at(0x1Cu), capacity);
    put(rt, frame.at(0x24u), want_named);
    call(rt, ctx, 0x08A98C1Cu, {array, capacity});
    const u32 rows = word(rt, table);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x14u), rows);
    if (signed_of(rows) > 0) {
        put(rt, frame.at(0x10u), 0u);
        u32 row_offset = 0u;
        while (true) {
            for (u32 column = 0u; column != 0x20u; ++column) {
                const u32 row_at = word(rt, table + 0x30u) + row_offset;
                const u32 kind = u8_at(rt, row_at + column + 2u) & 0xFu;
                if (kind == 0u) continue;
                const u32 id = u16_at(rt, row_at);
                bool pass = true;
                if (word(rt, frame.at(0x24u)) != 0u) {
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
            const u32 next_row = word(rt, frame.at(0x10u)) + 1u;
            const u32 row_count = word(rt, frame.at(0x14u));
            row_offset += 0x22u;
            put(rt, frame.at(0x10u), next_row);
            if (next_row == row_count) break;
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

} // namespace st_0881E0AC_r2051
} // namespace gt::game

GT_DECOMP(0x0881F5CCu, gt::game::st_0881E0AC_r2051::func_0881F5CC, gt::ReturnKind::Word);
