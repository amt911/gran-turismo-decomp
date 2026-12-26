// Functions that share the helpers of this file.
#include "gt/functions/0898.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release(Game &game, u32 chars, u32 allocator_slot) {
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(func_08B60804(game, chars - 4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, rep);
}

} // namespace

GT_FUNCTION(0x08988264u, func_08988264, Void, (Game &game, u32 self, u32 lookup)) {
    constexpr u32 kText = 0x08CA3960u;
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    Frame frame(game, 0x40u);
    func_08B88F44(game, frame.at(0x8u), self + 4u);
    func_08B85EB8(game, frame.at(0x4u), kText, frame.at(0x3u));

    const u32 key = word(game, frame.at(0x8u));
    const u32 text = word(game, frame.at(0x4u));
    const u32 key_length = word(game, key - 0xCu);
    const u32 text_length = word(game, text - 0xCu);
    put(game, frame.at(0xCu), key_length);
    put(game, frame.at(0x10u), text_length);
    const u32 shorter = text_length < key_length ? frame.at(0x10u) : frame.at(0xCu);
    u32 difference = key_length - text_length;
    const u32 compared = gt_libc_memcmp(game, key, text, word(game, shorter));
    if (compared != 0u) difference = compared;
    release(game, text, frame.at(0x2u));
    release(game, word(game, frame.at(0x8u)), frame.at(0x1u));
    if (difference != 0u) return;

    put(game, frame.at(0x14u), kEmptyStringRep + 0xCu);
    func_08987A74(game, lookup, frame.at(0x14u));
    const u32 found = func_08987A74(game, lookup, frame.at(0x14u));
    if (found == 0x101u) {
        const u32 entry = word(game, frame.at(0x14u));
        const u32 dst = word(game, self + 0xCu);
        const u32 value = func_08985D80(game, entry);
        put16(game, dst, value);
    }
    func_0898682C(game, lookup, 1u);
    release(game, word(game, frame.at(0x14u)), frame.at(0x0u));
}

} // namespace gt::game
