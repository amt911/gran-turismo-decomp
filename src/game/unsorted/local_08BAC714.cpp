// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08BAC714u, func_08BAC714, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x60u);
    put(game, frame.at(0x30u), count);
    if (count == 0u) return;
    const u32 end = word(game, vector + 4u);
    if (static_cast<u32>(signed_of(word(game, vector + 8u) - end) >> 5) >= count) {
        const u32 temporary = frame.at(0xCu);
        copy_element(game, temporary, value);
        const u32 after = static_cast<u32>(signed_of(end - position) >> 5);
        if (count < after) {
            func_08BAC354(game, end - (count << 5), end, end);
            const u32 shift = word(game, frame.at(0x30u)) << 5;
            u32 source = end - shift;
            const s32 middle = signed_of(source - position) >> 5;
            put(game, vector + 4u, word(game, vector + 4u) + shift);
            u32 destination = end;
            for (s32 step = 0; step < middle; ++step) {
                source -= 0x20u;
                destination -= 0x20u;
                copy_element(game, destination, source);
            }
            func_08BAC3C0(game, position, position + (word(game, frame.at(0x30u)) << 5), temporary);
            return;
        }
        func_08BAC688(game, end, count - after, temporary);
        const u32 overflow = (word(game, frame.at(0x30u)) - after) << 5;
        const u32 new_end = word(game, vector + 4u) + overflow;
        put(game, vector + 4u, new_end);
        func_08BAC618(game, position, end, new_end);
        put(game, vector + 4u, word(game, vector + 4u) + (after << 5));
        func_08BAC3C0(game, position, end, temporary);
        return;
    }
    const u32 size = static_cast<u32>(signed_of(end - word(game, vector)) >> 5);
    put(game, frame.at(8u), size);
    if (0x07FFFFFFu - size < count) func_08B5ADDC(game, 0x08CA08A4u);
    const u32 larger = word(game, frame.at(size < count ? 0x30u : 8u));
    const u32 capacity = size + larger;
    u32 bytes = 0xFFFFFFE0u;
    if (capacity >= size) bytes = capacity << 5;
    u32 block = 0u;
    if (capacity < size || capacity != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const u32 copied = func_08BAC53C(game, word(game, vector), position, block);
    func_08BAC5AC(game, copied, word(game, frame.at(0x30u)), value);
    const u32 tail = (word(game, frame.at(0x30u)) << 5) + copied;
    const u32 new_end = func_08BAC53C(game, position, word(game, vector + 4u), tail);
    func_08BAC238(game, word(game, vector), word(game, vector + 4u));
    if (word(game, vector) != 0u) gt_libc_free(game, word(game, vector));
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, new_end);
    put(game, vector, block);
}

} // namespace gt::game
