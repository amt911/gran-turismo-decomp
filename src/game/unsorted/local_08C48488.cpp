// Functions that share the helpers of this file.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_element(Runtime &rt, u32 to, u32 from) {
    constexpr u32 kElementBytes = 0xF0u;
    for (u32 i = 0u; i < kElementBytes; i += 4u) put(rt, to + i, word(rt, from + i));
}

} // namespace

GT_FUNCTION(0x08C48488u, func_08C48488, Void, (Game &game, u32 container, u32 position, u32 source)) {
    constexpr u32 kElementBytes = 0xF0u;
    Frame frame(game, 0x140u);
    put(game, frame.at(0x100u), position);
    const u32 end = word(game, container + 4u);

    if (end != word(game, container + 8u)) {  // room left: in-place insert
        if (end != 0u) copy_element(game, end, end - kElementBytes);
        put(game, container + 4u, word(game, container + 4u) + kElementBytes);
        copy_element(game, frame.at(4u), source);
        const u32 last = end - kElementBytes;
        const u32 moved = static_cast<u32>(static_cast<u64>((static_cast<u32>(static_cast<s32>(last - position) >> 4))) * static_cast<u64>(0xEEEEEEEFu));
        if (static_cast<s32>(moved) > 0) {
            u32 from = last - kElementBytes;
            u32 to = end - kElementBytes;
            for (u32 i = 0u; i != moved; ++i) {
                copy_element(game, to, from);
                from -= kElementBytes;
                to -= kElementBytes;
            }
        }
        copy_element(game, position, frame.at(4u));
          // the last word of the copy loop the original leaves in v0
        return;
    }

    // end == capacity: grow to twice the element count, copy both halves around the new element.
    const u32 begin = word(game, container);
    const u32 count = static_cast<u32>(static_cast<u64>((static_cast<u32>(static_cast<s32>(end - begin) >> 4))) * static_cast<u64>(0xEEEEEEEFu));
    u32 scaled = count;
    if (count == 0x11111111u) scaled = static_cast<u32>(func_08B5ADDC(game, 0x08CB4AD4u));

    u32 buffer;
    u32 extent_256;  // frame + 0x10C
    u32 extent_16;   // frame + 0x108
    if (scaled == 0u) {
        extent_256 = 0x100u;
        extent_16 = 0x10u;
        put(game, frame.at(0x10Cu), extent_256);
        put(game, frame.at(0x108u), extent_16);
        buffer = static_cast<u32>(gt_libc_malloc(game, kElementBytes));
        put(game, frame.at(0x104u), buffer);
    } else {
        const u32 twice = scaled << 1;
        if (twice < scaled) {  // the original's overflow branch
            extent_256 = 0x11111100u;
            extent_16 = 0x11111110u;
            put(game, frame.at(0x10Cu), extent_256);
            put(game, frame.at(0x108u), extent_16);
            buffer = static_cast<u32>(gt_libc_malloc(game, 0xFFFFFFF0u));
            put(game, frame.at(0x104u), buffer);
        } else if (twice == 0u) {
            buffer = 0u;
            extent_256 = 0u;
            extent_16 = 0u;
            put(game, frame.at(0x104u), 0u);
            put(game, frame.at(0x108u), extent_16);
            put(game, frame.at(0x10Cu), extent_256);
        } else {
            extent_256 = twice << 8;
            extent_16 = twice << 4;
            put(game, frame.at(0x10Cu), extent_256);
            put(game, frame.at(0x108u), extent_16);
            buffer = static_cast<u32>(gt_libc_malloc(game, extent_256 - extent_16));
            put(game, frame.at(0x104u), buffer);
        }
    }

    const u32 inserted = func_08C481C8(game, word(game, container), position, buffer);
    if (inserted != 0u) copy_element(game, inserted, source);
    const u32 new_end =
        func_08C481C8(game, position, word(game, container + 4u), inserted + kElementBytes);
    func_08C47014(game, word(game, container), word(game, container + 4u));
    if (word(game, container) != 0u) (void)gt_libc_free(game, word(game, container));

    const u32 capacity_end = buffer + (extent_256 - extent_16);
    put(game, container + 4u, new_end);
    put(game, container + 8u, capacity_end);
    put(game, container, buffer);
}

} // namespace gt::game
