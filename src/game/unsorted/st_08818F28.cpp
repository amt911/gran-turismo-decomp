// Structured rewrites of functions from 08818F28 on, in address order (each was a register-style body before; same address, same behaviour).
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

// The low nibble of byte (t0 + 2) of the record 0x0881A840 returns for the arguments it passes on.
void func_0881A8C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 offset = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x0881A840u, {});
    give(ctx, u8_at(rt, record + offset + 0x2u) & 0xFu);
}

} // namespace st_08818F28
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08818F28;

// When 0x0881A8C0(object, a1, a2, a3, t0) is positive, stores t0, a2 and a3 at object + 0xC, +0x10 and +0x14 and returns
// 1 (v1 = 1), otherwise stores nothing and returns 0 (v1 = 0).
GT_FUNCTION(0x0881A968u, func_0881A968, Word, (Game &game, u32 object, u32 a1, u32 second, u32 third, u32 fourth)) {
    Frame frame(game, 0x20u);
    const u32 answer = func_0881A8C0(game, object, a1, second, third, fourth);
    if (signed_of(answer) <= 0) {
        return 0u;
    }
    put(game, object + 0xCu, fourth);
    put(game, object + 0x10u, second);
    put(game, object + 0x14u, third);
    return 1u;
}

// Removes the last entry (key a2 & 0xFFFF, tag t0 & 0xFF) from the table at a1 (4-byte entries, up to 100, a zero key ends
// it): the entries after it shift down and the last slot is cleared. Returns 1 (v0 = v1) when one was found, else 0.
GT_FUNCTION(0x0881AB64u, func_0881AB64, Void, (Game &game, u32, u32 table, u32 a2, u32, u32 a4)) {
    const u32 key = a2 & 0xFFFFu;
    const u32 tag = a4 & 0xFFu;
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
            u32 out = in;
            const u32 count = after - static_cast<u32>(found);
            for (u32 k = 0u; k < count; ++k) {
                const u32 next_key = u16_at(game, in + 4u);
                const u32 next_tag = u16_at(game, in + 6u);
                put16(game, out, next_key);
                put16(game, out + 2u, next_tag);
                in += 4u;
                out += 4u;
            }
        }
        const u32 cleared = table + (last * 4u);
        put8(game, cleared + 2u, 0u);
        put16(game, cleared, 0u);
    }
}

// Scans the 0x1E 8-byte entries at object + 0x354 for the one whose key pair (a2, a3) of 0x088A5EE0 and value of
// 0x088A6164 equal (a2, a3, t0); returns its index, or -1 when the key pair is (-1, -1) or none matches.
GT_FUNCTION(0x0881AD9Cu, CarCollection_get_index_favorite, Word,
            (Game &game, u32 a0, u32, u32 wanted_key1, u32 wanted_key2, u32 wanted_value)) {
    Frame frame(game, 0x30u);
    u32 probe = a0 + 0x354u;
    u32 index = 0u;
    for (;;) {
        const u64 key = CarParameter_car_code(game, probe);
        const u32 current = probe;
        probe += 8u;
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
GT_FUNCTION(0x0881AFA0u, CarCollection_update_param_for_favorite, Word, (Game &game, u32 self, u32 item)) {
    Frame frame(game, 0x20u);
    const u64 key = CarParameter_car_code(game, item);
    const u32 extra = CarParameter_color(game, item);
    const s32 index = signed_of(CarCollection_get_index_favorite(game, self, item, static_cast<u32>(key), static_cast<u32>(key >> 32), extra));
    const u32 entry = self + 0x354u + static_cast<u32>(index) * 8u;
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
GT_FUNCTION(0x0881E7D0u, MCarCollection_getFavorite, Void, (Game &game, u32 result, u32 a1, u32 argc, u32 argv)) {
    Frame frame(game, 0x40u);
    if (signed_of(argc) <= 0) return;
    const u32 owner_slot = frame.at(8u);
    func_0881BD98(game, owner_slot, a1);
    const u32 owner = func_0881B068(game, checked_holder_505(game.rt, game.ctx, owner_slot, 0x08C98F48u));
    gt_core_holder_destroy(game, owner_slot);
    func_0881BF5C(game, owner, argc, argv, frame.at(0x10u), frame.at(0xCu));
    const u32 key_low = word(game, frame.at(0x10u));
    const u32 key_high = word(game, frame.at(0x14u));
    const u32 extra = word(game, frame.at(0xCu));
    if (key_low == 0xFFFFFFFFu && key_high == 0xFFFFFFFFu) {
        const u32 slot = frame.at(4u);
        adhoc_new_bool_object(game, slot, 0u);
        move_holder_505(game.rt, game.ctx, result, slot);
        return;
    }
    const u32 entry = CarCollection_get_favorite(game, owner, 0u, key_low, key_high, extra);
    func_08857EE4(game, frame.at(0u), entry, 0u);
    move_holder_505(game.rt, game.ctx, result, frame.at(0u));
}

// Binary search of `count` (a2) entries from offset a1 in the table at base (a0) with entry stride a3: asks
// compare(base, offset) where offset = start + (count / 2) * stride (signed 64-bit multiply, low word); zero returns
// that offset, negative halves the count, positive moves the start up to it. Returns the start when nothing is left.
GT_FUNCTION(0x0881FB90u, func_0881FB90, Word, (Game &game, u32 base, u32 start, u32 count, u32 stride, u32 compare)) {
    Frame frame(game, 0x30u);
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
GT_FUNCTION(0x0881FC44u, func_0881FC44, Word, (Game &game, float f0)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(8u), bits_of(f0));
    return func_0881FB90(game, frame.at(0u), word(game, 0x08CE2ACCu), word(game, 0x08CE2AD0u), 0x10u, 0x0881FB5Cu);
}

} // namespace gt::game

GT_DECOMP_NESTED(0x0881A8C0u, gt::game::st_08818F28::func_0881A8C0, gt::ReturnKind::Word);
