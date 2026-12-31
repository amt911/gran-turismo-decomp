// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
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
    constexpr u32 kEmptyRep = data_shared_empty_cell;
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) > 0) return;
    free_memory_3(game, rep);
}

} // namespace

GT_FUNCTION(0x088B0818u, set_shared_value_by_key, Void, (Game &game, Ptr<Object_088B0818> self, u32 key, Ptr<Object_088B0818_2> pair_value)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32[3], local_4, 4u);
    const Ptr<Object_08ACD404_1> lock = self + 0x20u;
    RecursiveLock_acquire(game, lock);
    if (pair_value->f0 != 0u) {
        String_construct_characters(game, pointer_cast<Object_08B93CD8>(&local_4[0]), key, frame.at(2u));
        const Ptr<Object_08B5F174> found = find_string_lower_bound(game, address_of(self->f8), address_of(local_4[0]));
        bool insert = found == self + 0xCu;
        Ptr<Object_08B5F174> node = found;
        if (!insert) {
            const u32 key_length = word(game, local_4[0] - 0xCu);
            const u32 node_length = word(game, found->entry.f0 - 0xCu);
            local_4[1] = key_length;
            local_4[2] = node_length;
            const u32 shorter = node_length < key_length ? node_length : key_length;
            const s32 compared = static_cast<s32>(gt_libc_memcmp(game, local_4[0], found->entry.f0, shorter));
            insert = (compared != 0 ? compared : static_cast<s32>(key_length - node_length)) < 0;
        }
        if (insert) {
            copy_construct_string(game, frame.at(0x10u), pointer_cast<Object_088B0AA0>(&local_4[0]));
            put(game, frame.at(0x14u), 0u);
            put(game, frame.at(0x18u), 0u);
            node = insert_key_with_hint(game, address_of(self->f8), found, frame.at(0x10u));
            release_counted(game, word(game, frame.at(0x18u)));
            release_string(game, word(game, frame.at(0x10u)), frame.at(1u));
        }
        const Ptr<Object_088AFB3C_next> control = pair_value->control;
        const Ptr<Object_08A5D460> object = pair_value->f0;
        if (control != 0u) own_count_up(game, control + 8u);
        node->entry.key = object;
        if (control != 0u) own_count_up(game, control + 8u);
        release_counted(game, node->entry.f8);
        node->entry.f8 = control;
        release_counted(game, control);
        release_string(game, local_4[0], frame.at(0u));
    }
    RecursiveLock_release(game, lock);
}

} // namespace gt::game
