// Structured rewrites of functions from 08AD8464 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD8464 {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_08AD8464
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AD8464;

// Asks 0x08ADA094 for a block for handle -1 with this buffer, size and tag, and answers what it returns.
GT_FUNCTION(0x08ADA488u, create_block_without_handle, Word, (Game &game, u32 buffer, u32 size, u32 tag)) {
    GT_FRAME(0x10u);
    return create_block_entry(game, 0xFFFFFFFFu, buffer, size, tag);
}

// Looks up the record for 0x08C90C4C with 0x08AD9E74; rounds its +0x1C up to a multiple of `step` and +0x20 less that
// growth down to a multiple of `round`, storing step/round/aligned/base at +0x30/+0x34/+0x28/+0x2C.
GT_FUNCTION(0x08ADA644u, align_buffer_range, Word, (Game &game, u32 index, u32 step, u32 round)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADA094_source> record = get_active_entry(game, index, text_08C90C4C);
    if (record == 0u) return record;
    const u32 offset = record->offset;
    u32 aligned = offset;
    if (static_cast<s32>(step) > 0) aligned = static_cast<u32>(quotient(static_cast<s32>(offset + step - 1u), static_cast<s32>(step))) * step;
    u32 base = record->available - (aligned - offset);
    if (static_cast<s32>(round) > 0) base = static_cast<u32>(quotient(static_cast<s32>(base), static_cast<s32>(round))) * round;
    record->rounding = round;
    record->f28 = aligned;
    record->length = base;
    record->hook = step;
    return base;
}

// Copies `count` bytes from `source` into the buffer 0x08AD9E74 gives for (owner, 0x08C90CDC) in chunks (0x08ADA968 /
// 0x08B79A88, reported with 0x08ADA778), setting the buffer's +0x15 byte after each chunk; answers the bytes copied.
GT_FUNCTION(0x08ADABE0u, write_to_ring_buffer_2, Word, (Game &game, u32 owner, u32 source, u32 count)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ADABE0_buffer> buffer = get_active_entry(game, owner, text_08C90CDC);
    if (buffer == 0u) return 0u;
    u32 done = 0u;
    if (static_cast<s32>(count) <= 0) return 0u;
    do {
        const Ptr<Object_08ADA778_1> available = get_contiguous_free_size(game, owner);
        const Ptr<Object_08ADA778_1> remaining = count - done;
        Ptr<Object_08ADA778_1> chunk = remaining;
        if (!(static_cast<s32>(remaining) < static_cast<s32>(available)))
            chunk = get_contiguous_free_size(game, owner);
        if (static_cast<s32>(chunk) <= 0) break;
        const Ptr<Object_0880D054_2> storage = get_write_pointer(game, owner);
        gt_libc_memcpy(game, storage, source + done, chunk);
        done += chunk;
        commit_written_bytes(game, owner, chunk);
        buffer->f15 = 1u;
    } while (static_cast<s32>(done) < static_cast<s32>(count));
    return done;
}

} // namespace gt::game

