// Structured rewrites of functions from 08AAAB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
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
GT_FUNCTION(0x08AAAB6Cu, write_name_index, Void, (Game &game, Ptr<Object_08AA8F38> self, u32 key)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08A71B00> holder = self->stream;
    if (holder == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32[3], name, 4u);
    const Ptr<Object_0896BF44> map = address_of(self->map);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&name[0]), key, frame.at(2u));
    const Ptr<Object_08B5F174> found = write_name_index_lower_bound(game, map, &name[0]);

    Ptr<Object_08B5F174> node = found;
    bool insert = self + 0xCu == found;
    if (!insert) {
        const Ptr<Object_08838DA8_1> name_data = name[0];
        const u32 name_length = word(game, name_data - 0xCu);
        const Ptr<Object_08838DA8_1> node_data = found->entry.f0;
        const u32 node_length = word(game, node_data - 0xCu);
        name[1] = name_length;
        name[2] = node_length;
        const u32 shorter = node_length < name_length ? node_length : name_length;
        u32 difference = name_length - node_length;
        const u32 order = gt_libc_memcmp(game, name_data, node_data, shorter);
        if (order != 0u) difference = order;
        if (signed_of(difference) < 0) insert = true;
    }
    if (insert) {
        const u32 entry = frame.at(0x10u);
        String_copy(game, entry, &name[0]);
        put(game, frame.at(0x14u), 0u);
        node = write_name_index_hinted_insert(game, map, found, entry);
        const u32 entry_string = word(game, entry);
        const u32 entry_rep = entry_string - 0xCu;
        if (entry_rep != &g_empty_string_sentinel &&
            signed_of(exchange_and_add(game, entry_string - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, entry_rep);
        }
    }

    const Ptr<Object_08A5D460> value = node->entry.key;
    write_variable_length_integer(game, holder, value->function);
    const u32 name_string = name[0];
    const u32 name_rep = name_string - 0xCu;
    if (name_rep != &g_empty_string_sentinel &&
        signed_of(exchange_and_add(game, name_string - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, name_rep);
    }
}

} // namespace gt::game

