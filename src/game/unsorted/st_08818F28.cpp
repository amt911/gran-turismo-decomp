// Structured rewrites of functions from 08818F28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08818F28 {

using namespace gt::game::structured;

namespace {

// The object held by a pointer slot, reported through the release-build check when it is null.
static u32 checked_holder_505(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 class_name) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}

// Moves the holder in `slot` into `destination` (unless they are the same slot) and destroys the slot.
static void move_holder_505(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 slot) {
    if (destination != slot) call(rt, ctx, guest::holder_reset, {destination, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

} // namespace

} // namespace st_08818F28
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08818F28;

// When 0x0881A8C0(object, a1, a2, a3, t0) is positive, stores t0, a2 and a3 at object + 0xC, +0x10 and +0x14 and returns
// 1 (v1 = 1), otherwise stores nothing and returns 0 (v1 = 0).
GT_FUNCTION(0x0881A968u, store_car_if_owned, Word, (Game &game, Ptr<Object_0881A774> object, u32 a1, u32 second, u32 third, u32 fourth)) {
    GT_FRAME(0x20u);
    const u32 answer = get_color_owned_count(game, object, a1, second, third, fourth);
    if (signed_of(answer) <= 0) {
        return 0u;
    }
    object->f0[0u].fC = fourth;
    object->id_low = second;
    object->id_high = third;
    return 1u;
}

// Removes the last entry (key key_word & 0xFFFF, tag t0 & 0xFF) from the table at a1 (4-byte entries, up to 100, a zero key ends
// it): the entries after it shift down and the last slot is cleared. Returns 1 (v0 = v1) when one was found, else 0.
GT_FUNCTION(0x0881AB64u, remove_keyed_entry, Void, (Game &game, Ptr<Object_0881A880>, Ptr<Object_0881AB64_1> table, u32 key_word, Ptr<Object_0881A880>, u32 tag_word)) {
    const u32 key = key_word & 0xFFFFu;
    const u32 tag = tag_word & 0xFFu;
    u32 entry = table;
    s32 found = -1;
    u32 index = 0u;
    u32 last = 0x64u;
    for (;;) {
        const u32 entry_key = u16_at(game, entry);
        if (entry_key == key && (u8_at(game, entry + 2u) ^ tag) == 0u) found = static_cast<s32>(index);
        entry += 4u;
        if (entry_key == 0u) {
            last = index - 1u;
            break;
        }
        index += 1u;
        if (index == 0x64u) {
            last = 0x63u;
            break;
        }
    }
    if (found >= 0) {
        const u32 after = last + 1u;
        if (static_cast<u32>(found) < after) {
            u32 in = table + (static_cast<u32>(found) * 4u);
            Ptr<Object_0881AB64_cleared> out = in;
            const u32 count = after - static_cast<u32>(found);
            for (u32 k = 0u; k < count; ++k) {
                const u32 next_key = u16_at(game, in + 4u);
                const u32 next_tag = u16_at(game, in + 6u);
                out->next_key = next_key;
                put16(game, out + 2u, next_tag);
                in += 4u;
                ++out;
            }
        }
        const Ptr<Object_0881AB64_cleared> cleared = address_of(table->cleared_entries[last]);
        cleared->f2 = 0u;
        cleared->next_key = 0u;
    }
}

// Scans the 0x1E 8-byte entries at object + 0x354 for the one whose key pair (a2, a3) of 0x088A5EE0 and value of
// 0x088A6164 equal (a2, a3, t0); returns its index, or -1 when the key pair is (-1, -1) or none matches.
GT_FUNCTION(0x0881AD9Cu, CarCollection_get_index_favorite, Word,
            (Game &game, Ptr<Object_0881A880> self, u32, u32 wanted_key1, u32 wanted_key2, u32 wanted_value)) {
    GT_FRAME(0x30u);
    Ptr<Object_0881AFA0_1> probe = address_of(self->favorite_entries[0u]);
    u32 index = 0u;
    for (;;) {
        const u64 key = CarParameter_car_code(game, probe);
        const Ptr<Object_0881AFA0_1> current = probe;
        ++probe;
        const u32 value = CarParameter_color(game, current);
        if (static_cast<u32>(key) == wanted_key1 && static_cast<u32>(key >> 32) == wanted_key2 && value == wanted_value) break;
        index += 1u;
        if (static_cast<u32>(key) == 0xFFFFFFFFu && static_cast<u32>(key >> 32) == 0xFFFFFFFFu) {
            index = 0xFFFFFFFFu;
            break;
        }
        if (index == 0x1Eu) {
            index = 0xFFFFFFFFu;
            break;
        }
    }
    return index;
}

// Copies `item` (a1) into the entry of self's table at +0x354 whose key (0x088A5EE0, 0x088A6164) matches item's, using
// 0x0881AD9C to find it; returns 1 (v0 = v1) when found, else 0.
GT_FUNCTION(0x0881AFA0u, CarCollection_update_param_for_favorite, Word, (Game &game, Ptr<Object_0881A880> self, Ptr<Object_0881AFA0_1> item)) {
    GT_FRAME(0x20u);
    const u64 key = CarParameter_car_code(game, item);
    const u32 extra = CarParameter_color(game, item);
    const s32 index = signed_of(CarCollection_get_index_favorite(game, self, item, static_cast<u32>(key), static_cast<u32>(key >> 32), extra));
    const Ptr<Object_0881AFA0_1> entry = address_of(self->favorite_entries[index]);
    u32 result = 0u;
    if (index >= 0) {
        CarParameter_deep_copy(game, entry, item);
        result = 1u;
    }
    return result;
}

// Script native (result holder a0, argc a2, argv a3): with arguments, parses a key with 0x0881BF5C(owner, argc, argv,
// &key, &extra) where owner comes from 0x0881BD98/0x0881B068. A key of (-1, -1) makes the result a false boolean
// (0x08A97A6C), otherwise the entry 0x0881AEC8 finds for the key (a2, a3, t0) becomes the value (0x08857EE4).
GT_FUNCTION(0x0881E7D0u, MCarCollection_getFavorite, Void, (Game &game, u32 result, u32 source, u32 argc, u32 argv)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_0881BF5C_4, local_C, 0xCu);
    GT_LOCAL(Object_0881BF5C_3, local_10, 0x10u);
    if (signed_of(argc) <= 0) return;
    GT_LOCAL(u32, owner_slot, 8u);
    mCarCollection_holder_from(game, &owner_slot, source);
    const Ptr<Object_0881A880> owner = func_0881B068(game, checked_holder_505(game.rt, game.ctx, address_of(owner_slot), text_08C98F48));
    gt_core_holder_destroy(game, &owner_slot);
    parse_car_argument(game, address_of(owner->row_count), argc, argv, &local_10, &local_C);
    const u32 key_low = local_10.code_low;
    const u32 key_high = local_10.code_high;
    const u32 extra = local_C.index;
    if (key_low == 0xFFFFFFFFu && key_high == 0xFFFFFFFFu) {
        const u32 slot = frame.at(4u);
        adhoc_new_bool_object(game, slot, 0u);
        move_holder_505(game.rt, game.ctx, result, slot);
        return;
    }
    const Ptr<Object_08857B24_1> entry = CarCollection_get_favorite(game, owner, 0u, key_low, key_high, extra);
    make_car_parameter_holder(game, address_of(local_0), entry, 0u);
    move_holder_505(game.rt, game.ctx, result, address_of(local_0));
}

// Binary search of `count` (a2) entries from offset a1 in the table at base (a0) with entry stride a3: asks
// compare(base, offset) where offset = start + (count / 2) * stride (signed 64-bit multiply, low word); zero returns
// that offset, negative halves the count, positive moves the start up to it. Returns the start when nothing is left.
GT_FUNCTION(0x0881FB90u, binary_search_table, Word, (Game &game, u32 base, u32 start, u32 count, u32 stride, u32 compare)) {
    GT_FRAME(0x30u);
    for (;;) {
        const u32 half = count >> 1;
        if (half == 0u) break;
        const s64 product = static_cast<s64>(static_cast<s32>(half)) * static_cast<s32>(stride);
        const u32 offset = start + static_cast<u32>(product);
        const s32 answer = signed_of(call_address(game, compare, {base, offset}).v0);
        if (answer == 0) {
            start = offset;
            break;
        }
        if (answer < 0) {
            count = half;
            continue;
        }
        count -= half;
        start = offset;
    }
    return start;
}

// Searches the 16-word table at 0x08CE2ACC (0x08CE2AD0) for the float argument f12 with comparator 0x0881FB5C; returns the
// found index.
GT_FUNCTION(0x0881FC44u, find_table_index_by_value, Word, (Game &game, float search_value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(8u), bits_of(search_value));
    return binary_search_table(game, frame.at(0u), g_entry_array, g_entry_array_count, 0x10u, 0x0881FB5Cu);
}

} // namespace gt::game

