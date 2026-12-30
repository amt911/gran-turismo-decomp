// Functions that share the helpers of this file.
#include "gt/globals/08CB4.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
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

GT_FUNCTION(0x08C48488u, insert_240_byte_element, Void, (Game &game, Ptr<Object_08AFD994_1> container, Ptr<Object_08C46E38_1> position, Ptr<Object_08B02938_1> source)) {
    constexpr u32 kElementBytes = 0xF0u;
    GT_FRAME(0x140u);
    put(game, frame.at(0x100u), position);
    const Ptr<Object_08C46E38_1> end = pointer_cast<Object_08C46E38_1>(container->record_array.end);

    if (end != container->record_array.capacity) {  // room left: in-place insert
        if (end != 0u) copy_element(game, end, end - kElementBytes);
        container->record_array.end = container->record_array.end + kElementBytes;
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
    const Ptr<Object_08AFD524> begin = pointer_cast<Object_08AFD524>(container->record_array.begin);
    const u32 count = static_cast<u32>(static_cast<u64>((static_cast<u32>(static_cast<s32>(end - begin) >> 4))) * static_cast<u64>(0xEEEEEEEFu));
    u32 scaled = count;
    if (count == 0x11111111u) scaled = static_cast<u32>(throw_length_error(game, text_08CB4AD4));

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

    const Ptr<Object_08C48488_inserted> inserted = copy_240_byte_record_range(game, container->record_array.begin, position, buffer);
    if (inserted != 0u) copy_element(game, inserted, source);
    const u32 new_end =
        copy_240_byte_record_range(game, position, pointer_cast<Object_08C46E38_1>(container->record_array.end), address_of(inserted->fF0));
    func_08C47014(game, pointer_cast<Object_08AFD524>(container->record_array.begin), pointer_cast<Object_08C46E38_1>(container->record_array.end));
    if (container->record_array.begin != 0u) (void)gt_libc_free(game, container->record_array.begin);

    const u32 capacity_end = buffer + (extent_256 - extent_16);
    container->record_array.end = new_end;
    container->record_array.capacity = capacity_end;
    container->record_array.begin = pointer_cast<Object_08B014BC_1>(Ptr<Object_08AFD524>(buffer));
}

} // namespace gt::game
