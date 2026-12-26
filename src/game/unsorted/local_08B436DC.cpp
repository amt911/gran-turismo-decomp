// Functions that share the helpers of this file.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Binary search over the 8-byte records [begin, end), ordered by the string their first word points to; `key_at` points to the key.
// With key_first it returns the first record past the key (upper bound), otherwise the first one not before it (lower bound).
static u32 search_records(Game &game, u32 begin, u32 end, u32 key_at, bool key_first) {
    u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    u32 first = begin;
    if (static_cast<s32>(count) <= 0) return first;
    const u32 key = word(game, key_at);
    do {
        const u32 half = static_cast<u32>(static_cast<s32>(count) >> 1);
        const u32 middle = (half << 3) + first;
        const u32 order = key_first ? gt_libc_strcmp(game, key, word(game, middle)) : gt_libc_strcmp(game, word(game, middle), key);
        const u32 rest = count - half;
        count = half;
        const bool advance = key_first ? static_cast<s32>(order) >= 0 : static_cast<s32>(order) < 0;
        if (advance) {
            first = middle + 8u;
            count = rest - 1u;
        }
    } while (static_cast<s32>(count) > 0);
    return first;
}

} // namespace

// For a record of kind 0xC with its flag set: finds the used slot keyed by the record's id in the table at self+0x454, stores what
// the object's method 0x90 gives in that slot's entry and hands both to func_08B43554.
GT_FUNCTION(0x08B436DCu, func_08B436DC, Void, (Game &game, u32 self, u32, u32, u32 record, u32 kind, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    if (kind != 0xCu || u8_at(game, record + 0xAu) == 0u) return;
    const u32 table = self + 0x454u;
    const u32 count = word(game, table + 0x480u);
    if (count == 0u) return;
    const u32 wanted = static_cast<u32>(s16_at(game, record + 8u));
    u32 index = 0u;
    while (u8_at(game, table + 0x400u + index) == 0u || word(game, table + 0x200u + index * 4u) != wanted) {
        index += 1u;
        if (count == index) return;
    }
    if (static_cast<s32>(index) < 0) return;
    const u32 slot = word(game, table + (index << 2));
    if (slot == 0u) return;
    const u32 entry = word(game, slot);
    if (entry == 0u) return;
    const u32 produced = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(call_virtual(game, self, 0x90u, {self}).v0)));
    const u32 id = static_cast<u32>(s16_at(game, entry));
    put16(game, entry + 0x16u, produced);
    frame.close();
    func_08B43554(game, self, id, produced);
}

// Lower bound of the string key at `key_at` in the records [begin, end).
GT_FUNCTION(0x08C3FDC4u, func_08C3FDC4, Word, (Game &game, u32 begin, u32 end, u32 key_at, u32 comparator)) {
    Frame frame(game, 0x30u);
    put8(game, frame.at(0u), comparator);
    return search_records(game, begin, end, key_at, false);
}

// Lower bound of the string key at `key_at` in the records [begin, end).
GT_FUNCTION(0x08C40CF8u, func_08C40CF8, Word, (Game &game, u32 begin, u32 end, u32 key_at, u32 comparator)) {
    Frame frame(game, 0x30u);
    put8(game, frame.at(0u), comparator);
    return search_records(game, begin, end, key_at, false);
}

// Upper bound of the string key at `key_at` in the records [begin, end).
GT_FUNCTION(0x08C4230Cu, func_08C4230C, Word, (Game &game, u32 begin, u32 end, u32 key_at, u32 comparator)) {
    Frame frame(game, 0x30u);
    put8(game, frame.at(0u), comparator);
    return search_records(game, begin, end, key_at, true);
}

// Lower bound of the string key at `key_at` in the records [begin, end).
GT_FUNCTION(0x08C42398u, func_08C42398, Word, (Game &game, u32 begin, u32 end, u32 key_at, u32 comparator)) {
    Frame frame(game, 0x30u);
    put8(game, frame.at(0u), comparator);
    return search_records(game, begin, end, key_at, false);
}

} // namespace gt::game
