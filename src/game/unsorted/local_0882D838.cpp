// Functions that share the helpers of this file.
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Constructs the object: base constructor, table, a new 0x10-byte member at +0x18, the once-only static record at +0x1C
// and the handle of the member at +0x14.
GT_FUNCTION(0x0882D838u, func_0882D838, Void, (Game &game, u32 self)) {
    constexpr u32 guard = 0x08D75160u;
    constexpr u32 record = 0x08D75168u;
    Frame frame(game, 0x20u);
    func_08A2A154(game, self);
    put(game, self, 0x08CBBBC0u);
    const u32 member = static_cast<u32>(func_08B62344(game, 0x10u));
    func_08865D1C(game, member);
    func_08A21F8C(game, member + 8u, 0x08CF6ED8u);
    func_08835AA8(game, member + 0xCu, 0x08CF6ED8u);
    put(game, self + 0x18u, member);
    if (u8_at(game, guard) == 0u && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, record, 0x08CBE908u);
        func_08B64494(game, guard);
    }
    const u32 held = word(game, self + 0x18u);
    put(game, self + 0x1Cu, record);
    const u32 handle = func_08860050(game, held);
    put(game, self + 0x14u, handle);
}

// Lower bound of the key (key_ref points at the string pointer) in the tree at header + 8; a node has its children at +8 / +0xC
// and its key string at +0x10, with the length 0xC before the text. Gives the node with an equal key, else the sentinel (header + 4).
GT_FUNCTION(0x08C1B84Cu, func_08C1B84C, Word, (Game &game, u32 header, u32 key_ref)) {
    const u32 sentinel = header + 4u;
    Frame frame(game, 0x30u);
    const auto compare = [&game, &frame](u32 left, u32 right, u32 left_slot) {
        const u32 left_length = word(game, left - 0xCu);
        const u32 right_length = word(game, right - 0xCu);
        // The original picks the shorter length through these two stack words.
        put(game, frame.at(left_slot), left_length);
        put(game, frame.at(left_slot ^ 4u), right_length);
        const u32 result = gt_libc_memcmp(game, left, right, left_length < right_length ? left_length : right_length);
        return static_cast<s32>(result != 0u ? result : left_length - right_length);
    };
    u32 best = sentinel;
    u32 node = word(game, header + 8u);
    if (node != 0u) {
        const u32 key = word(game, key_ref);
        while (node != 0u) {
            if (compare(word(game, node + 0x10u), key, 4u) < 0) {
                node = word(game, node + 0xCu);
            } else {
                best = node;
                node = word(game, node + 0x8u);
            }
        }
        if (best != sentinel && compare(word(game, key_ref), word(game, best + 0x10u), 0u) < 0) best = sentinel;
    }
    return best;
}

} // namespace gt::game
