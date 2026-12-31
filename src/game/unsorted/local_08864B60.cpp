// Functions that share the helpers of this file.
#include "gt/types/0896.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Assigns a shared pointer pair, retaining the new control block and releasing the previous one.
void assign_pair(Game &game, u32 destination, u32 pointer, u32 control) {
    const u32 previous = word(game, destination + 4u);
    put(game, destination, pointer);
    if (control == previous) return;
    retain_block(game, control);
    release_block(game, previous);
    put(game, destination + 4u, control);
}

// Reads the next value pair from the state object.
u64 wait_value(Game &game, u32 state) {
    return get_free_block_sizes(game, state);
}

// Builds an element in place and retains its two control blocks.
void construct_element(Game &game, u32 destination, u32 source) {
    put(game, destination, word(game, source));
    const u32 second = word(game, source + 4u);
    put(game, destination + 4u, second);
    retain_block(game, second);
    put(game, destination + 8u, word(game, source + 8u));
    const u32 fourth = word(game, source + 0xCu);
    put(game, destination + 0xCu, fourth);
    retain_block(game, fourth);
}

} // namespace

// 0x08864B60(a0 = state object, a1 = count, a2 + a3 = the words the first element is built from).
GT_FUNCTION(0x08864B60u, carve_request_buffers, Void, (Game &game, Ptr<Object_08863348> self, u32 count, u32 first_word, u32 second_word)) {
    GT_FRAME(0xE0u);
    GT_LOCAL(Object_08963418_1, local_2C, 0x2Cu);
    GT_LOCAL(Object_08962AC0_2, local_34, 0x34u);
    GT_LOCAL(Object_08962AC0_2, local_3C, 0x3Cu);
    GT_LOCAL(Object_08962AC0, local_44, 0x44u);
    GT_LOCAL(Object_08962AC0, local_54, 0x54u);
    GT_LOCAL(Object_08962AC0, local_64, 0x64u);
    GT_LOCAL(u32[2], local_84, 0x84u);
    GT_LOCAL(u32[2], local_8C, 0x8Cu);
    GT_LOCAL(u32[2], local_94, 0x94u);
    GT_LOCAL(u32[2], local_9C, 0x9Cu);
    const Ptr<Object_08864B60_state> state = address_of(self->state);

    // 0x089624FC(&state): the pair is already built (either pointer word set) -> nothing to do.
    if (has_first_or_third_word(game, pointer_cast<Object_088D8B20_1>(state)) != 0u) return;

    // 0x08864BA8: the element {a2, a3} built into the local at sp+0x74 and copied into the pair at +0x44CC.
    local_2C.second_id = second_word;
    local_2C.first_id = first_word;
    construct_shared_object_pair(game, frame.at(0x74u), &local_2C);
    assign_pair(game, state, word(game, frame.at(0x74u)), word(game, frame.at(0x78u)));
    assign_pair(game, state + 8u, word(game, frame.at(0x7Cu)), word(game, frame.at(0x80u)));
    release_shared_blocks_2(game, frame.at(0x74u));

    // 0x08864D00: the two value pairs the constructors below read, and the four temporary smart pointers
    // (+0x84, +0x8C, +0x94, +0x9C) plus the element vector (+0xA4), all empty.
    local_34.name = 0x00113000u;
    local_3C.name = 0x00142800u;
    for (const u32 offset : {0x84u, 0x88u, 0x8Cu, 0x90u, 0x94u, 0x98u, 0x9Cu, 0xA0u, 0xA4u, 0xA8u, 0xACu})
        put(game, frame.at(offset), 0u);

    // 0x08864D54: two waits; only when both halves of the value pass their thresholds is the element path
    // taken, otherwise the state at +0x44DC is only cleared and the pair copied down (the `else` below).
    const u64 current = wait_value(game, state);
    put(game, frame.at(0x28u), static_cast<u32>(current >> 32));
    put(game, frame.at(0xB0u), static_cast<u32>(current));
    put(game, frame.at(0xB4u), static_cast<u32>(current >> 32));
    put(game, frame.at(0x24u), static_cast<u32>(current));
    bool build = false;
    if (static_cast<u32>(current) > 0x00068FFFu) {
        const u64 later = wait_value(game, state);
        put(game, frame.at(0x1Cu), static_cast<u32>(later));
        put(game, frame.at(0xB0u), static_cast<u32>(later));
        put(game, frame.at(0xB4u), static_cast<u32>(later >> 32));
        put(game, frame.at(0x20u), static_cast<u32>(later >> 32));
        build = static_cast<u32>(later >> 32) > 0x00112FFFu;
    }

    if (!build) {
        // 0x08864D9C: the two temporaries take copies of the pair at +0x44CC, then straight to the members.
        assign_pair(game, address_of(local_84[0]), state->f0, state->f4);
        assign_pair(game, address_of(local_8C[0]), state->f8, state->fC);
    } else {
        // 0x08865940: the element built from {0x69000, 0x113000} fills the two temporaries.
        local_34.size = 0x00069000u;
        create_request_buffer_and_text(game, &local_64, state, &local_34);
        assign_pair(game, address_of(local_84[0]), local_64.f0, local_64.first_block);
        assign_pair(game, address_of(local_8C[0]), local_64.f8, local_64.second_block);
        release_block(game, local_64.second_block);
        release_block(game, local_64.first_block);

        // 0x088650E4: room for `count` elements, then one wait per element; a wait that no longer passes
        // abandons the vector where it is (the element loop's `break`), a full run reads the closing element.
        func_08B904D8(game, frame.at(0xA4u), count);
        bool completed = true;
        if (static_cast<s32>(count) > 0) {
            completed = false;
            for (u32 index = 0u;;) {
                const u64 head = wait_value(game, state);
                put(game, frame.at(0x18u), static_cast<u32>(head >> 32));
                put(game, frame.at(0xB0u), static_cast<u32>(head));
                put(game, frame.at(0xB4u), static_cast<u32>(head >> 32));
                put(game, frame.at(0x14u), static_cast<u32>(head));
                if (static_cast<u32>(head) <= 0x0002BBFFu) break;
                const u64 tail = wait_value(game, state);
                put(game, frame.at(0x0Cu), static_cast<u32>(tail));
                put(game, frame.at(0xB0u), static_cast<u32>(tail));
                put(game, frame.at(0xB4u), static_cast<u32>(tail >> 32));
                put(game, frame.at(0x10u), static_cast<u32>(tail >> 32));
                if (static_cast<u32>(tail >> 32) <= 0x001427FFu) break;

                // 0x08865974: the element built from {0x2BC00, 0x142800}, appended to the vector: at
                // _M_finish while there is room, else 0x08B8F81C (the reallocating insert) does it.
                local_3C.size = 0x0002BC00u;
                create_request_buffer_and_text(game, &local_54, state, &local_3C);
                const Ptr<Object_08B8F81C_1> finish = word(game, frame.at(0xA8u));
                if (finish != word(game, frame.at(0xACu))) {
                    if (finish != 0u) construct_element(game, finish, address_of(local_54));
                    put(game, frame.at(0xA8u), word(game, frame.at(0xA8u)) + 0x10u);
                } else {
                    insert_shared_record(game, frame.at(0xA4u), finish, pointer_cast<Object_08B8F81C_2>(&local_54));
                }
                release_block(game, local_54.second_block);
                release_block(game, local_54.first_block);
                if (++index == count) {
                    completed = true;
                    break;
                }
            }
        }
        if (completed) {
            // 0x088652A0: the closing element from the value's two words becomes the third and fourth
            // temporaries, and the element's own references are dropped.
            const u64 value = wait_value(game, state);
            put(game, frame.at(0x04u), static_cast<u32>(value));
            put(game, frame.at(0xB0u), static_cast<u32>(value));
            put(game, frame.at(0x08u), static_cast<u32>(value >> 32));
            put(game, frame.at(0xB4u), static_cast<u32>(value >> 32));
            create_request_buffer_and_text(game, &local_44, state, frame.at(0x04u));
            assign_pair(game, address_of(local_94[0]), local_44.f0, local_44.first_block);
            assign_pair(game, address_of(local_9C[0]), local_44.f8, local_44.second_block);
            release_block(game, local_44.second_block);
            release_block(game, local_44.first_block);
        }
    }

    // 0x088654D8: the four members of the sub-object at self+0x44DC take the temporaries in order, the
    // vector is copied into the member at +0x20, the local vector's elements are destroyed and its buffer freed.
    const Ptr<Object_088D8CA8_1> members = address_of(self->shared_members);
    assign_pair(game, members, local_84[0], local_84[1]);
    assign_pair(game, members + 8u, local_8C[0], local_8C[1]);
    assign_pair(game, members + 0x10u, local_94[0], local_94[1]);
    assign_pair(game, members + 0x18u, local_9C[0], local_9C[1]);
    assign_shared_entry_vector(game, address_of(members->entry_vector), frame.at(0xA4u));
    destroy_shared_entry_range_2(game, word(game, frame.at(0xA4u)), word(game, frame.at(0xA8u)), frame.at(0u));
    if (word(game, frame.at(0xA4u)) != 0u) gt_libc_free(game, word(game, frame.at(0xA4u)));

    // 0x08865790: the temporaries still hold their own references; release them in reverse order.
    release_block(game, local_9C[1]);
    release_block(game, local_94[1]);
    release_block(game, local_8C[1]);
    release_block(game, local_84[1]);
}

} // namespace gt::game
