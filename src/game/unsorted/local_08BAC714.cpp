// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

void copy_element(Game &game, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x1Cu; offset += 4u) put(game, destination + offset, word(game, source + offset));
    put8(game, destination + 0x1Cu, u8_at(game, source + 0x1Cu));
}

} // namespace

// vector::insert(position, count, value) over 32-byte elements of a vector {begin +0, end +4, capacity end +8}.
// With room the value is copied to the frame and the tail shifted; without room a larger block replaces the old one.
GT_FUNCTION(0x08BAC714u, insert_n_elements, Void, (Game &game, Ptr<Object_08BAC46C> vector, Ptr<Object_08BAC354_1> position, u32 count, Ptr<Object_08BAC5AC_2> value)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_30, 0x30u);
    local_30 = count;
    if (count == 0u) return;
    const Ptr<Object_08BAC354_1> end = vector->end;
    if (static_cast<u32>(signed_of(vector->capacity - end) >> 5) >= count) {
        const u32 temporary = frame.at(0xCu);
        copy_element(game, temporary, value);
        const u32 after = static_cast<u32>(signed_of(end - position) >> 5);
        if (count < after) {
            copy_32_byte_records(game, end - (count << 5), end, pointer_cast<Object_08BAC354_2>(end));
            const u32 shift = word(game, frame.at(0x30u)) << 5;
            u32 source = end - shift;
            const s32 middle = signed_of(source - position) >> 5;
            vector->end = vector->end + shift;
            u32 destination = end;
            for (s32 step = 0; step < middle; ++step) {
                source -= 0x20u;
                destination -= 0x20u;
                copy_element(game, destination, source);
            }
            fill_slot_range_from_source(game, position, position + (word(game, frame.at(0x30u)) << 5), temporary);
            return;
        }
        fill_vector_tail_records(game, pointer_cast<Object_08BAC688>(end), count - after, temporary);
        const u32 overflow = (word(game, frame.at(0x30u)) - after) << 5;
        const Ptr<Object_08BAC354_1> new_end = vector->end + overflow;
        vector->end = new_end;
        copy_vector_suffix_to_new_end(game, position, end, pointer_cast<Object_08BAC618_2>(new_end));
        vector->end = vector->end + (after << 5);
        fill_slot_range_from_source(game, position, end, temporary);
        return;
    }
    const u32 size = static_cast<u32>(signed_of(end - vector->begin) >> 5);
    put(game, frame.at(8u), size);
    if (0x07FFFFFFu - size < count) throw_length_error(game, text_08CA08A4);
    const u32 larger = word(game, frame.at(size < count ? 0x30u : 8u));
    const u32 capacity = size + larger;
    u32 bytes = 0xFFFFFFE0u;
    if (capacity >= size) bytes = capacity << 5;
    Ptr<Object_08BAC354_1> block = 0u;
    if (capacity < size || capacity != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const Ptr<Object_08BAC5AC> copied = copy_record_range(game, vector->begin, position, block);
    fill_reallocated_vector_records(game, copied, local_30, value);
    const Ptr<Object_08BAC5AC> tail = (local_30 << 5) + copied;
    const Ptr<Object_08BAC354_1> new_end = copy_record_range(game, position, vector->end, pointer_cast<Object_08BAC354_1>(tail));
    func_08BAC238(game, vector->begin, vector->end);
    if (vector->begin != 0u) gt_libc_free(game, vector->begin);
    vector->capacity = block + bytes;
    vector->end = new_end;
    vector->begin = block;
}

} // namespace gt::game
