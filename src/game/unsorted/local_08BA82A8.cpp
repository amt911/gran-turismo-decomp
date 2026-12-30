// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_shared(Game &game, u32 object) {
    const u32 old = word(game, object + 4u);
    put(game, object + 4u, old - 1u);
    if (old != 1u) return;
    call_virtual(game, object, 8u, {object});
    const u32 weak = word(game, object + 8u);
    put(game, object + 8u, weak - 1u);
    if (weak == 1u) call_virtual(game, object, 0xCu, {object});
}

struct InsertOps {
    u32 tail_shift;    // 0x08BA8164 / 0x08BA9338
    u32 fill;          // 0x08BA7770 / 0x08BA9388
    u32 spread;        // 0x08BA8024 / 0x08BA91F8
    u32 shift_tail;    // 0x08BA8074 / 0x08BA9248
    u32 assign_range;  // 0x08BA8114 / 0x08BA92E8
    u32 fill_range;    // 0x08BA80C4 / 0x08BA9298
    u32 destroy_temp;  // 0x088875CC / 0x0888879C
    u32 destroy_old;   // 0x08B8E5D8 / 0x08B8E594
    u32 message;       // 0x08CA0718 / 0x08CA0740
};

void insert_vector(Game &game, u32 vector, u32 position, u32 count, u32 value, const InsertOps &ops) {
    GT_FRAME(0x60u);
    put(game, frame.at(0x20u), count);
    if (count == 0u) return;
    const u32 end = word(game, vector + 4u);
    const u32 room = static_cast<u32>(signed_of((word(game, vector + 8u) - end)) >> 3);
    if (room < count) {
        const u32 base = word(game, vector);
        const u32 size = static_cast<u32>(signed_of((end - base)) >> 3);
        put(game, frame.at(8u), size);
        if (0x1FFFFFFFu - size < count) throw_length_error(game, ops.message);
        const u32 grow = size < count ? count : size;
        const u32 total = size + grow;
        u32 bytes = 0xFFFFFFF8u;
        u32 block = 0u;
        if (!(total < size)) bytes = total << 3;
        if (total < size || total != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
        const u32 front = call_address(game, ops.assign_range, {word(game, vector), position, block, frame.at(3u)}).v0;
        call_address(game, ops.fill_range, {front, count, value, frame.at(2u)});
        const u32 back = call_address(game, ops.assign_range, {position, word(game, vector + 4u), front + (count << 3), frame.at(1u)}).v0;
        call_address(game, ops.destroy_old, {word(game, vector), word(game, vector + 4u), frame.at(0u)});
        if (word(game, vector) != 0u) gt_libc_free(game, word(game, vector));
        put(game, vector + 8u, block + bytes);
        put(game, vector + 4u, back);
        put(game, vector, block);
        return;
    }
    const u32 temporary = frame.at(0xCu);
    const u32 control = word(game, value + 4u);
    put(game, temporary + 4u, control);
    put(game, temporary, word(game, value));
    if (control != 0u) {
                           u32 address = control + 4u;
                           put(game, address, word(game, address) + 1u);
                       }
    const u32 begin = word(game, vector + 4u);
    const u32 before = static_cast<u32>(signed_of((begin - position)) >> 3);
    if (count < before) {
        call_address(game, ops.tail_shift, {begin - (count << 3), begin, begin, frame.at(6u)});
        const u32 source_end = begin - (count << 3);
        const u32 middle = static_cast<u32>(signed_of((source_end - position)) >> 3);
        put(game, vector + 4u, word(game, vector + 4u) + (count << 3));
        if (signed_of(middle) > 0) {
            u32 source = source_end;
            u32 destination = begin;
            for (u32 index = 0u; index != middle; ++index) {
                source -= 8u;
                destination -= 8u;
                const u32 moved = word(game, source);
                const u32 previous = word(game, destination + 4u);
                put(game, destination, moved);
                const u32 next = word(game, source + 4u);
                const u32 slot = destination + 4u;
                if (next == previous) continue;
                if (next != 0u) {
                                    u32 address = next + 4u;
                                    put(game, address, word(game, address) + 1u);
                                }
                const u32 old = word(game, slot);
                if (old != 0u) release_shared(game, old);
                put(game, slot, next);
            }
        }
        call_address(game, ops.fill, {position, position + (count << 3), temporary});
    } else {
        call_address(game, ops.spread, {begin, count - before, temporary, frame.at(5u)});
        const u32 new_begin = word(game, vector + 4u) + ((count - before) << 3);
        put(game, vector + 4u, new_begin);
        call_address(game, ops.shift_tail, {position, begin, new_begin, frame.at(4u)});
        put(game, vector + 4u, word(game, vector + 4u) + (before << 3));
        call_address(game, ops.fill, {position, begin, temporary});
    }
    call_address(game, ops.destroy_temp, {temporary});
}

constexpr InsertOps kInsert82A8{0x08BA8164u, 0x08BA7770u, 0x08BA8024u, 0x08BA8074u,
                                0x08BA8114u, 0x08BA80C4u, 0x088875CCu, 0x08B8E5D8u, text_08CA0718};

} // namespace

GT_FUNCTION(0x08BA82A8u, insert_vector_copies, Void, (Game &game, Ptr<Object_08B8EA8C> vector, Ptr<Object_08BA7B0C_2> position, u32 count, Ptr<Object_08BA82A8_3> value)) {
    insert_vector(game, vector, position, count, value, kInsert82A8);
}

} // namespace gt::game
