// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void own_count_up(Runtime &rt, u32 address) {
    put(rt, address, word(rt, address) + 1u);
}

void release_counted(Game &game, u32 control) {
    if (control == 0u) return;
    const u32 old = word(game, control + 8u);
    put(game, control + 8u, old - 1u);
    if (old != 1u) return;
    call_pointer(game, word(game, word(game, control) + 0xCu), {control});
}

void release_string(Game &game, u32 chars, u32 allocator) {
    constexpr u32 kEmptyRep = 0x08D75298u;
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(func_08B60804(game, chars - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B93554(game, rep);
}

} // namespace

GT_FUNCTION(0x088B0818u, func_088B0818, Void, (Game &game, u32 self, u32 key, u32 pair_value)) {
    Frame frame(game, 0x50u);
    const u32 lock = self + 0x20u;
    func_08B34888(game, lock);
    if (word(game, pair_value) != 0u) {
        func_08B93CD8(game, frame.at(4u), key, frame.at(2u));
        const u32 found = func_08BAEE1C(game, self + 8u, frame.at(4u));
        bool insert = found == self + 0xCu;
        u32 node = found;
        if (!insert) {
            const u32 key_length = word(game, word(game, frame.at(4u)) - 0xCu);
            const u32 node_length = word(game, word(game, found + 0x10u) - 0xCu);
            put(game, frame.at(8u), key_length);
            put(game, frame.at(0xCu), node_length);
            const u32 shorter = node_length < key_length ? node_length : key_length;
            const s32 compared = static_cast<s32>(gt_libc_memcmp(game, word(game, frame.at(4u)), word(game, found + 0x10u), shorter));
            insert = (compared != 0 ? compared : static_cast<s32>(key_length - node_length)) < 0;
        }
        if (insert) {
            func_08B9432C(game, frame.at(0x10u), frame.at(4u));
            put(game, frame.at(0x14u), 0u);
            put(game, frame.at(0x18u), 0u);
            node = func_08BAFA9C(game, self + 8u, found, frame.at(0x10u));
            release_counted(game, word(game, frame.at(0x18u)));
            release_string(game, word(game, frame.at(0x10u)), frame.at(1u));
        }
        const u32 control = word(game, pair_value + 4u);
        const u32 object = word(game, pair_value);
        if (control != 0u) own_count_up(game, control + 8u);
        put(game, node + 0x14u, object);
        if (control != 0u) own_count_up(game, control + 8u);
        release_counted(game, word(game, node + 0x18u));
        put(game, node + 0x18u, control);
        release_counted(game, control);
        release_string(game, word(game, frame.at(4u)), frame.at(0u));
    }
    func_08B34B24(game, lock);
}

} // namespace gt::game
