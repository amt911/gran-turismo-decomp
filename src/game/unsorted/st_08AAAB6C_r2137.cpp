// Structured rewrites of functions from 08AAAB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A5.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAAB6C_r2137 {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_08AAAB6C_r2137
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AAAB6C_r2137;

// Looks `key` (a1) up in the map at self+8 (0x08C31D6C), inserts a new node when absent or ordered before the node found,
// then hands the word at +4 of the node's value and the holder self+4 to 0x08A71B00; returns the value and releases the key.
GT_FUNCTION(0x08AAAB6Cu, func_08AAAB6C, Void, (Game &game, Ptr<Object_08AA8F38> self, Ptr<u8> key)) {
    Frame frame(game, 0x40u);
    const Ptr<Object_08A71B00> holder = self->f4;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 name = frame.at(4u);
    const Ptr<Object_0896BF44> map = address_of(self->f8);
    func_08B85EB8(game, name, key, frame.at(2u));
    const Ptr<Object_08B5F174> found = func_08C31D6C(game, map, name);

    Ptr<Object_08B5F174> node = found;
    bool insert = self + 0xCu == found;
    if (!insert) {
        const Ptr<Object_08838DA8_1> name_data = word(game, name);
        const u32 name_length = word(game, name_data - 0xCu);
        const Ptr<Object_08838DA8_1> node_data = found->f10.f0;
        const u32 node_length = word(game, node_data - 0xCu);
        put(game, frame.at(8u), name_length);
        put(game, frame.at(0xCu), node_length);
        const u32 shorter = node_length < name_length ? node_length : name_length;
        u32 difference = name_length - node_length;
        const u32 order = gt_libc_memcmp(game, name_data, node_data, shorter);
        if (order != 0u) difference = order;
        if (signed_of(difference) < 0) insert = true;
    }
    if (insert) {
        const u32 entry = frame.at(0x10u);
        func_08B88F44(game, entry, name);
        put(game, frame.at(0x14u), 0u);
        node = func_08C335FC(game, map, found, entry);
        const u32 entry_string = word(game, entry);
        const u32 entry_rep = entry_string - 0xCu;
        if (entry_rep != 0x08D74FD0u &&
            signed_of(func_08B60804(game, entry_string - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, entry_rep);
        }
    }

    const Ptr<Object_08A5D460> value = node->f10.f4;
    func_08A71B00(game, holder, value->f4.f0[0u]);
    const u32 name_string = word(game, name);
    const u32 name_rep = name_string - 0xCu;
    if (name_rep != 0x08D74FD0u &&
        signed_of(func_08B60804(game, name_string - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, name_rep);
    }
}

} // namespace gt::game

