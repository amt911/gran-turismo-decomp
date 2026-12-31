// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call(Game &game, u32 target, std::initializer_list<u32> arguments = {}) {
    const u32 result = call_address(game, target, arguments, {}).v0;
    return result;
}

} // namespace

// 0x088934C4(self = a0): under the lock at self + 4 (0x08B344EC) swaps the index bytes self[0] and self[2] (each read as a
// signed byte when used below), then for each of the signed byte self[3] planes (1000 bytes apart) copies the 0x14C-byte
// row at self + 0x38 + plane * 1000 + (old self[2]) * 0x14C onto the one at (old self[0]) * 0x14C, and finally copies the
// 0x26D0-byte block at self + 0xFD8 + (old self[2]) * 0x26D0 onto the one at (old self[0]) * 0x26D0. Ends with a tail call
// of 0x08B34584(self + 4).
GT_FUNCTION(0x088934C4u, swap_and_copy_buffers, Word, (Game &game, Ptr<Object_088934C4> self)) {
    GT_FRAME(0x10u);
    (void)own_call(game, 0x08B344ECu, {self + 4u});
    const u32 old_first = u8(self->first_index);
    const u32 old_second = u8(self->second_index);
    const s32 planes = self->plane_count;
    self->second_index = static_cast<u8>(old_first);
    self->first_index = static_cast<u8>(old_second);
    if (planes <= 0) {
    } else {
        for (s32 plane = 0; plane < self->plane_count; ++plane) {  // the count is re-read: a copy can overwrite the header
            const s32 source_index = self->first_index;
            const s32 target_index = self->second_index;
            const u32 row = self + 0x38u + static_cast<u32>(plane) * 1000u;
            const u32 source = row + static_cast<u32>(source_index) * 0x14Cu;
            const u32 target = row + static_cast<u32>(target_index) * 0x14Cu;
            for (u32 offset = 0; offset < 0x178u - 0x38u; offset += 0x10u) {
                for (u32 index = 0; index < 4u; ++index) {
                    put(game, target + offset + 4u * index, word(game, source + offset + 4u * index));
                }
            }
            for (u32 index = 0; index < 3u; ++index) {
                put(game, target + 0x178u - 0x38u + 4u * index, word(game, source + 0x178u - 0x38u + 4u * index));
            }
        }
    }
    const s32 source_index = self->first_index;
    const s32 target_index = self->second_index;
    const u32 source = self + 0xFD8u + static_cast<u32>(source_index) * 0x26D0u;
    const u32 target = self + 0xFD8u + static_cast<u32>(target_index) * 0x26D0u;
    for (u32 offset = 0; offset < 0x26D0u; offset += 0x10u) {
        for (u32 index = 0; index < 4u; ++index) {
            put(game, target + offset + 4u * index, word(game, source + offset + 4u * index));
        }
    }
    frame.close();
    return unlock_mutex_2(game, address_of(self->mutex));
}

} // namespace gt::game
