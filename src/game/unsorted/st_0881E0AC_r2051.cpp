// Structured rewrites of functions from 0881E0AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C98.hpp"
#include "gt/globals/08C99.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Counts the cells of the table's rows (second argument: result array or 0) that pass the two name filters (third and
// fourth arguments); with a result, an entry is made for each such cell and the array of them is assigned to it.
GT_FUNCTION(0x0881F5CCu, list_filtered_cars, Word, (Game &game, Ptr<Object_0881F5CC> table, u32 result, u32 want_named_word, u32 exclude_named_word)) {
    const u32 want_named = want_named_word & 0xFFu;
    const bool exclude_named = (exclude_named_word & 0xFFu) != 0u;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, filler, 0u);
    GT_LOCAL(u32, array, 4u);
    const u32 entry = frame.at(8u);
    const u32 saved_result = frame.at(0x20u);
    const u32 capacity = table->capacity;
    put(game, saved_result, result);
    put(game, frame.at(0x1Cu), capacity);
    put(game, frame.at(0x24u), want_named);
    ArrayObject_make(game, &array, capacity);
    const u32 rows = table->row_count;
    local_18 = 0u;
    put(game, frame.at(0x14u), rows);
    if (signed_of(rows) > 0) {
        put(game, frame.at(0x10u), 0u);
        u32 row_offset = 0u;
        while (true) {
            for (u32 column = 0u; column != 0x20u; ++column) {
                const Ptr<Object_0881F5CC_row_at_> row_at = table->row_array + row_offset;
                const u32 kind = row_at->kinds[column] & 0xFu;
                if (kind == 0u) continue;
                const u32 id = row_at->id;
                bool pass = true;
                if (word(game, frame.at(0x24u)) != 0u) {
                    const u32 name = get_record_byte_by_key(game, id, 0u);
                    const u32 first_match = is_named_flag_set(game, text_08C98F20, name);
                    const u32 second_match = is_named_flag_set(game, text_08C99284, name);
                    pass = first_match != 0u && second_match == 0u;
                }
                if (exclude_named) {
                    const u32 name = get_record_byte_by_key(game, id, 0u);
                    if (is_named_flag_set(game, text_08C98F20, name) != 0u) continue;
                } else if (!pass) {
                    continue;
                }
                if (word(game, saved_result) != 0u) {
                    func_0884CD28(game, entry, 0u, id, 0u, column, kind);
                    const s32 limit = s32_at(game, frame.at(0x1Cu));
                    const s32 count = s32_at(game, address_of(local_18));
                    const Ptr<Object_0881F5CC_holder> holder = array;
                    if (count < limit) {
                        const u32 slot = word(game, array + 0x14u) + static_cast<u32>(count) * 4u;
                        if (slot != entry) gt_core_holder_reset(game, slot, word(game, entry));
                    } else {
                        if (holder == 0u) gt_core_null_object_check(game);
                        const Ptr<Object_08B8A03C> entries = address_of(holder->f14);
                        const Ptr<Object_08B859C4_1> finish = entries->end;
                        if (finish == entries->capacity) {
                            insert_into_holder_vector(game, entries, finish, entry);
                        } else if (finish != 0u) {
                            Holder_copy_3(game, finish, entry);
                            entries->end = entries->end + 4u;
                        } else {
                            entries->end = finish + 4u;
                        }
                    }
                    gt_core_holder_destroy(game, entry);
                }
                local_18 = local_18 + 1u;
            }
            const u32 next_row = word(game, frame.at(0x10u)) + 1u;
            const u32 row_count = word(game, frame.at(0x14u));
            row_offset += 0x22u;
            put(game, frame.at(0x10u), next_row);
            if (next_row == row_count) break;
        }
    }
    if (word(game, saved_result) != 0u) {
        const Ptr<Object_0881F5CC_holder_v2> holder = array;
        if (holder == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0881F5CC_entries> entries = address_of(holder->f14);
        Holder_make_empty(game, address_of(filler));
        const u32 begin = word(game, holder + 0x14u);
        const Ptr<u32> finish = entries->f4;
        const u32 size = static_cast<u32>(signed_of(finish - begin) >> 2);
        const u32 wanted = local_18;
        if (wanted < size) {
            erase_holder_range(game, pointer_cast<Object_089E8408_current>(entries), begin + wanted * 4u, finish);
        } else {
            fill_insert_holder_copies(game, pointer_cast<Object_089E8408_current>(entries), finish, wanted - size, &filler);
        }
        gt_core_holder_destroy(game, &filler);
        const u32 target = word(game, saved_result);
        if (target != address_of(array)) gt_core_holder_reset(game, target, array);
    }
    gt_core_holder_destroy(game, &array);
    return local_18;
}

} // namespace gt::game
