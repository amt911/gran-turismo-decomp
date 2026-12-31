// Functions that share the helpers of this file.
#include "gt/types/0896.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08B8.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_shared(Game &game, u32 object) {
    if (!own_count_down(game, object + 4u)) return;
    call_virtual(game, object, 8u, {object});
    if (!own_count_down(game, object + 8u)) return;
    call_virtual(game, object, 0xCu, {object});
}

void assign_shared(Game &game, u32 destination, u32 source) {
    const u32 pointer = word(game, source);
    const u32 block = word(game, source + 4u);
    const u32 old = word(game, destination + 4u);
    put(game, destination, pointer);
    if (block == old) return;
    if (block != 0u) {
                         u32 address = block + 4u;
                         put(game, address, word(game, address) + 1u);
                     }
    if (old != 0u) release_shared(game, old);
    put(game, destination + 4u, block);
}

} // namespace

// --- 0x0887B40C -------------------------------------------------------------------------------------------------------------
// (self = a0, first = a1, second = a2): builds a two-position element from self (0x089626C8's v0/v1 minus first /
// second) through 0x08962AC0, appends it to the 16-byte-element vector built at sp+0x3C (0x08B904D8(…, 1); a full
// vector goes through 0x08B8F81C with a1 = end) with both shared members' use counts raised, destroys the temporary,
// builds the second element and moves it into the frame element at sp+0x48 with 0x08B8F81C-free reference counting
// (up on the new block, 0x08B8ED98-style release with the virtual slots 8/0xC on the old), then hands the vector to
// self+0x10 (0x08B9A958), destroys the frame element and releases the vector (0x08B8FE44, 0x08B35254).
GT_FUNCTION(0x0887B40Cu, rebuild_two_position_entries, Void, (Game &game, Ptr<Object_0887B060> self, u32 first, u32 second)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(Object_08962AC0_2, local_4, 4u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(Object_08962AC0, local_2C, 0x2Cu);
    const Ptr<Object_08B9A958> across_with = address_of(self->pair_holder);
    clear_seven_words_3(game, frame.at(0x58u));
    copy_assign_holder(game, across_with, frame.at(0x58u));
    release_shared_blocks_2(game, frame.at(0x64u));
    destroy_shared_entry_range_2(game, word(game, frame.at(0x58u)), word(game, frame.at(0x5Cu)), frame.at(1u));
    if (word(game, frame.at(0x58u)) != 0u) gt_libc_free(game, word(game, frame.at(0x58u)));
    const u64 position = get_free_block_sizes(game, self);
    put(game, frame.at(0x80u), static_cast<u32>(position));
    put(game, frame.at(0x14u), static_cast<u32>(position));
    put(game, frame.at(0x10u), static_cast<u32>(position >> 32) - second);
    put(game, frame.at(0xCu), static_cast<u32>(position) - first);
    put(game, frame.at(0x84u), static_cast<u32>(position >> 32));
    put(game, frame.at(0x18u), static_cast<u32>(position >> 32));
    for (u32 offset = 0x3Cu; offset <= 0x54u; offset += 4u) put(game, frame.at(offset), 0u);
    func_08B904D8(game, frame.at(0x3Cu), 1u);
    create_request_buffer_and_text(game, &local_2C, self, frame.at(0xCu));
    Ptr<Object_08B8F81C_1> end = word(game, frame.at(0x40u));
    if (end == word(game, frame.at(0x44u))) {
        insert_shared_record(game, frame.at(0x3Cu), end, pointer_cast<Object_08B8F81C_2>(&local_2C));
    } else {
        if (end != 0u) {
            end->f0 = local_2C.f0;
            const Ptr<Object_0887B40C_first_block> first_block = local_2C.first_block;
            end->first_block = first_block;
            if (first_block != 0u) {
                                       Ptr<Object_0887B40C_address> address = address_of(first_block->position_entry);
                                       address->f0 += 1u;
                                       high_word_before(game, address);
                                   }
            end->f8 = local_2C.f8;
            const Ptr<Object_0887B40C_second_block> second_block = local_2C.second_block;
            end->second_block = second_block;
            if (second_block != 0u) {
                                        Ptr<Object_0887B40C_address_v2> address = address_of(second_block->position_entry);
                                        address->f0 += 1u;
                                        high_word_before(game, address);
                                    }
        }
        ++end;
        put(game, frame.at(0x40u), end);
    }
    release_shared_blocks_2(game, pointer_cast<Object_08B8ED98>(&local_2C));
    const u64 second_position = get_free_block_sizes(game, self);
    local_4.size = static_cast<u32>(second_position);
    put(game, frame.at(0x80u), static_cast<u32>(second_position));
    local_4.name = static_cast<u32>(second_position >> 32);
    put(game, frame.at(0x84u), static_cast<u32>(second_position >> 32));
    create_request_buffer_and_text(game, pointer_cast<Object_08962AC0>(&local_1C), self, &local_4);
    assign_shared(game, frame.at(0x48u), address_of(local_1C));
    assign_shared(game, frame.at(0x50u), address_of(local_24));
    release_shared_blocks_2(game, pointer_cast<Object_08B8ED98>(&local_1C));
    copy_assign_holder(game, across_with, frame.at(0x3Cu));
    release_shared_blocks_2(game, frame.at(0x48u));
    destroy_shared_entry_range_2(game, word(game, frame.at(0x3Cu)), word(game, frame.at(0x40u)), frame.at(0u));
    if (word(game, frame.at(0x3Cu)) != 0u) gt_libc_free(game, word(game, frame.at(0x3Cu)));
}

} // namespace gt::game
