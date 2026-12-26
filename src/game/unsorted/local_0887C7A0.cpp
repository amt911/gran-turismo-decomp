// Functions that share the helpers of this file.
#include "gt/functions/0887.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Constructor of `self`: a new 0x368-byte block for `owner` at +4 (24 + 48 entries of 12 bytes) and, at +8, the address of a lazily
// initialised static.
GT_FUNCTION(0x0887C7A0u, func_0887C7A0, Void, (Game &game, u32 self, u32 owner)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CBFE88u);

    const u32 block = static_cast<u32>(func_08B62344(game, 0x368u));
    put(game, block, owner);
    u32 entry = block + 4u;
    for (u32 i = 0u; i < 24u; ++i, entry += 0xCu) func_08AC26A4(game, entry + 8u, 0u);
    entry = block + 0x124u;
    for (u32 i = 0u; i < 48u; ++i, entry += 0xCu) func_08AC26A4(game, entry + 8u, 0u);
    put16(game, block + 0x364u, 0u);
    put16(game, block + 0x366u, 0u);
    put(game, self + 4u, block);

    const u32 guard = 0x08D753F8u;
    const u32 instance = 0x08D75400u;
    if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, instance, 0x08CBFED8u);
        func_08B64494(game, guard);
    }
    put(game, self + 8u, instance);
}

// object = a0: when word +0x640 is set runs 0x088DBF0C, 0x088DBE80 and 0x088DBC40 on it; then one of the byte flags at
// +0x20 / +0x22 / +0x23 (or word +0x30 == 2 with byte +0x1F) picks a handler, else loops over 0x088D636C(object+4) into
// 0x088DD144(object, index, value, 0, 0); every path runs 0x088E06E8(object) and tail-calls 0x088DF63C(object).
GT_FUNCTION(0x088E1310u, func_088E1310, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    if (word(game, object + 0x640u) != 0u) {
        func_088DBF0C(game, object);
        func_088DBE80(game, object);
        func_088DBC40(game, object);
    }
    const auto finish = [&]() {
        func_088E06E8(game, object);
        frame.close();
        return func_088DF63C(game, object);
    };
    if (u8_at(game, object + 0x20u) != 0u) {
        func_088DD7D8(game, object);
        put8(game, object + 0x20u, 0u);
        finish();
        return;
    }
    if (u8_at(game, object + 0x22u) != 0u) {
        func_088E0CB8(game, object);
        finish();
        return;
    }
    if (u8_at(game, object + 0x23u) != 0u || (word(game, object + 0x30u) == 2u && u8_at(game, object + 0x1Fu) != 0u)) {
        func_088DDB6C(game, object);
        finish();
        return;
    }
    for (u32 index = 0u;; ++index) {
        const s32 count = static_cast<s32>(func_088D9F80(game, object));
        if (!(static_cast<s32>(index) < count)) break;
        const u32 value = func_088D636C(game, object + 4u, index);
        func_088DD144(game, object, index, value, 0u, 0u);
    }
    finish();
}

// The 64-bit entry of object `object` whose rank equals `key` and whose value equals `value`. (0, 0x1F) when key is
// 0x1F; (-1, -1) when there is none, giving up at the first rank above key.
GT_FUNCTION(0x0892F95Cu, func_0892F95C, DoubleWord, (Game &game, u32 object, u32 key, u32 value)) {
    Frame frame(game, 0x30u);
    if (key == 0x1Fu) return pair(0u, 0x1Fu);
    const s32 count = static_cast<s32>(func_0892F868(game, object));
    for (s32 index = 0; index < count; ++index) {
        const u64 entry = func_0892F878(game, object, static_cast<u32>(index));
        const u32 low = static_cast<u32>(entry);
        const u32 high = static_cast<u32>(entry >> 32);
        const u32 manager = func_089363FC(game);
        const u32 rank = func_0893656C(game, manager, static_cast<u32>(index), low, high);
        if (key == rank && func_0892F890(game, object, static_cast<u32>(index)) == value) return pair(low, high);
        if (key < rank) break;
    }
    return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
}

} // namespace gt::game
