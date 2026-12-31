// Functions that share the helpers of this file.
#include "gt/types/0884.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Binary search in [begin, end) of 8-byte records sorted by the string at +0: returns the first record whose string is not
// below the string at key_at. The caller's a3 is stored as a byte at sp+0 (the empty comparator object).
u32 search_records(Game &game, u32 begin, u32 end, u32 key_at, u32 comparator) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    s32 count = signed_of(end - begin) >> 3;
    u32 first = begin;
    local_0 = comparator;
    if (count > 0) {
        const u32 key = word(game, key_at);
        do {
            const s32 half = count >> 1;
            const u32 middle = (static_cast<u32>(half) << 3) + first;
            const s32 order = signed_of(gt_libc_strcmp(game, word(game, middle), key));
            const s32 rest = signed_of(static_cast<u32>(count) - static_cast<u32>(half));
            count = half;
            if (order < 0) {
                first = middle + 8u;
                count = rest - 1;
            }
        } while (count > 0);
    }
    return first;
}

} // namespace

// If count > 0: builds on the stack a table of 16-bit ids from the list the constructor makes of `object` (each element's virtual
// +0x3C, bytes swapped), packs `collection` and hands both to set_grid_list.
GT_FUNCTION(0x08847B38u, MRaceParameter_setGridList, Void, (Game &game, u32, u32 collection, u32 count, Ptr<Object_0881E0AC_3> object)) {
    VariableFrame frame(game, 0x50u);
    Frame fixed(game, 0u);  // the fixed frame, for the prologue's stores; closed before the alloca
    const SavedAndReloaded saved(game, fixed, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {21u, 0x34u},
                                               {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    fixed.close();
    VisibleRegisters visible(game);
    const u32 base = frame.at(0u);
    visible.set(8u, base);
    visible.set(6u, collection);
    if (signed_of(count) <= 0) return;
    const Ptr<u32> holder = base + 4u;
    visible.set(7u, holder);
    hArray_holder_from(game, holder, object);
    const Ptr<Object_08847B38_list> list = word(game, base + 4u);
    if (list == 0u) gt_core_null_object_check(game);
    const s32 entries = signed_of(list->end - list->start) >> 2;
    visible.set(3u, static_cast<u32>(entries));
    const Ptr<u16> table = frame.alloca_bytes(static_cast<u32>(entries), 0x1Eu, 4u);
    visible.set(5u, table);
    Ptr<u16> slot = table;
    for (s32 index = 0; index < entries; ++index) {
        visible.set(1u, slot);
        visible.set(2u, static_cast<u32>(index));
        const u32 item = word(game, word(game, word(game, base + 4u) + 0x14u) + static_cast<u32>(index) * 4u);
        if (item == 0u) gt_core_null_object_check(game);
        const u32 id = call_virtual(game, item, 0x3Cu, {item}).v0;
        *slot = ((id & 0x00FF00FFu) << 8u) | ((id & 0xFF00FF00u) >> 8u);
        ++slot;
    }
    mRaceParameter_holder_from(game, base, collection);
    const u32 built = word(game, base);
    if (built == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08861CB0_1> packed = func_08846E50(game, built);
    visible.set(0u, packed);
    gt_core_holder_destroy(game, base);
    set_grid_list(game, packed, table);
    gt_core_holder_destroy(game, holder);
}

// First record in [first, last) whose name is not below the string at key_at.
GT_FUNCTION(0x08BDA464u, find_lower_bound_by_name, Word, (Game &game, u32 first, u32 last, u32 key_at)) {
    const u32 comparator = later_argument(game, 3);
    return search_records(game, first, last, key_at, comparator);
}

// First record in [first, last) whose name is not below the string at key_at.
GT_FUNCTION(0x08C40B10u, lower_bound_by_name_2, Word, (Game &game, u32 first, u32 last, u32 key_at)) {
    const u32 comparator = later_argument(game, 3);
    return search_records(game, first, last, key_at, comparator);
}

// First record in [first, last) whose name is not below the string at key_at.
GT_FUNCTION(0x08C40C04u, lower_bound_by_name_3, Word, (Game &game, u32 first, u32 last, u32 key_at)) {
    const u32 comparator = later_argument(game, 3);
    return search_records(game, first, last, key_at, comparator);
}

} // namespace gt::game
