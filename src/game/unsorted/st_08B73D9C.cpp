// Structured rewrites of functions from 08B73D9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B73D9C {

using namespace gt::game::structured;

} // namespace st_08B73D9C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B73D9C;

// Reads a format string (a0): needs 'z' at +9, skips the header, then walks the operators after the 'z'.
// 'P' follows a reference, 'L' skips a byte, 'R' returns the byte at the position; anything else returns 0.
GT_FUNCTION(0x08B75F68u, get_augmentation_encoding, Word, (Game &game, Ptr<Object_08B75F68> text)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08B75D48_1, local_8, 8u);
    const Ptr<u8> header = address_of(text->header);
    if (*header != 0x7Au) {
        return 0u;
    }
    const u32 length = gt_libc_strlen(game, header);
    Ptr<u8> position = read_unsigned_varint_3(game, address_of(header[length + 1u]), address_of(local_4));
    position = read_signed_varint_3(game, position, &local_8);
    const u32 flag = text->f8;
    Ptr<u8> next = address_of(position[1u]);
    if (flag != 1u) next = read_unsigned_varint_3(game, position, address_of(local_4));
    position = read_unsigned_varint_3(game, next, address_of(local_4));
    Ptr<u8> cursor = address_of(header[1u]);
    u32 operation = *cursor;
    while (operation != 0x52u) {
        if (operation == 0x50u) {
            position = read_encoded_value_3(game, *position & 0x7Fu, 0u, address_of(position[1u]), address_of(local_0));
        } else if (operation == 0x4Cu) {
            ++position;
        } else {
            return 0u;
        }
        ++cursor;
        operation = *cursor;
    }
    return *position;
}

// Under a lock, unlinks the node for the key (a0) from one of two lists and returns it (0 for a null or empty key).
// In the second list a node with bit 0 of +0x10 matches through its object's first word, and that object is freed.
GT_FUNCTION(0x08B76940u, unlink_record_by_key, Word, (Game &game, Ptr<u32> key)) {
    GT_FRAME(0x10u);
    if (key == 0u || *key == 0u) {
        return 0u;
    }
    const Ptr<Object_08B76940_lock_word> lock_word = &g_lock_word;
    const u32 token = platform::cpu_suspend_intr(game);
    u32 slot = &g_record_list_head;
    u32 node = Ptr<Object_08B76940_slot>(slot)->f0;
    lock_word->token = token;
    while (node != 0u) {
        if (Ptr<Object_08B76940_next>(node)->fC == key) {
            const Ptr<Object_08B76940_next> next = Ptr<Object_08B76940_next>(node)->f14.f0;
            const u32 held = lock_word->token;
            Ptr<Object_08B76940_slot>(slot)->f0 = next;
            platform::cpu_resume_intr(game, held);
            return node;
        }
        slot = node + 0x14u;
        node = Ptr<Object_08B76940_next>(node)->f14.f0;
    }
    slot = &g_frame_record_root;
    node = Ptr<Object_08B76940_slot_v2>(slot)->f0;
    while (node != 0u) {
        if ((Ptr<Object_08B76940_next_v2>(node)->f10 & 1u) != 0u) {
            if (*Ptr<Object_08B76940_next_v2>(node)->fC == key) {
                Ptr<Object_08B76940_slot_v2>(slot)->f0 = Ptr<Object_08B76940_next_v2>(node)->f14.f0;
                gt_libc_free(game, Ptr<Object_08B76940_next_v2>(node)->fC);
                platform::cpu_resume_intr(game, lock_word->token);
                return node;
            }
        } else if (Ptr<Object_08B76940_next_v2>(node)->fC == key) {
            const Ptr<Object_08B76940_next_v2> next = Ptr<Object_08B76940_next_v2>(node)->f14.f0;
            const u32 held = lock_word->token;
            Ptr<Object_08B76940_slot_v2>(slot)->f0 = next;
            platform::cpu_resume_intr(game, held);
            return node;
        }
        slot = node + 0x14u;
        node = Ptr<Object_08B76940_next_v2>(node)->f14.f0;
    }
    platform::cpu_resume_intr(game, token);
    const Ptr<Object_08B76940_next_v2> replacement = static_cast<u32>(func_08B77B04(game));
    Ptr<Object_08B76940_slot_v2>(slot)->f0 = replacement;
    gt_libc_free(game, Ptr<Object_08B76940_next_v2>(node)->fC);
    platform::cpu_resume_intr(game, lock_word->token);
    return node;
}

// Releases the object held in the global 0x08D72D08 through platform::free_partition_memory and clears the global.
GT_FUNCTION(0x08B77A54u, free_heap_block_3, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B77A54_holder> holder = &g_heap_block_holder;
    const u32 object = holder->f0;
    if (object == 0u) return;
    platform::free_partition_memory(game, object);
    holder->f0 = 0u;
}

// bsearch(key, base, count, size, compare): the matching element of the sorted array, or 0.
GT_FUNCTION(0x08B77C14u, gt_libc_bsearch, Word, (Game &game, u32 key, u32 base, u32 count, u32 size, u32 compare)) {
    GT_FRAME(0x30u);
    if (count != 0u && size != 0u) {
        u32 low = 0u;
        u32 high = count;
        while (low < high) {
            const u32 middle = (low + high) >> 1;
            const u32 element = base + size * middle;
            const s32 order = signed_of(call_address(game, compare, {key, element}).v0);
            if (order < 0) {
                high = middle;
            } else if (order > 0) {
                low = middle + 1u;
            } else {
                return element;
            }
        }
    }
    return 0u;
}

// Flushes the pending output of a stream (a0) through its write callback at +0x24; returns 0, or -1 with flag 0x40 set.
// A null stream tail-calls 0x08B794F4 to run this function over the streams of the global context.
GT_FUNCTION(0x08B7807Cu, flush_stream_2, Word, (Game &game, Ptr<Object_08B6197C_1> stream)) {
    {
        GT_FRAME(0x10u);
        if (stream != 0u) {
            const Ptr<Object_08B7807C_state> state = libc_reent(game);
            if (state->f38 == 0u) {
                const Ptr<Object_08B35E30> fresh = libc_reent(game);
                initialize_standard_streams(game, fresh);
            }
            const s32 flags = s16(stream->flags);
            u32 status = 0u;
            if ((flags & 8) != 0) {
                Ptr<Object_08B7B3C0_1> data = stream->buffer_start;
                if (data != 0u) {
                    s32 remaining = signed_of(stream->cursor - data);
                    stream->cursor = data;
                    stream->free_space = (flags & 3) == 0 ? u32(stream->capacity) : 0u;
                    while (remaining > 0) {
                        const u32 writer = stream->writer;
                        const u32 written = call_pointer(game, writer, {stream->handle, data, static_cast<u32>(remaining)}).v0;
                        remaining = signed_of(static_cast<u32>(remaining) - written);
                        data += written;
                        if (signed_of(written) <= 0) {
                            stream->flags |= 0x40u;
                            status = 0xFFFFFFFFu;
                            break;
                        }
                    }
                }
            }
            return status;
        }
    }
    return for_each_live_record(game, g_default_thread_data, 0x08B7807Cu);
}

// Initializes the context (a0): its handler and counters, then registers the objects at +4, +8 and +0xC with 0x08B78360.
GT_FUNCTION(0x08B78430u, initialize_standard_streams, Void, (Game &game, Ptr<Object_08B35E30> self)) {
    u32 last_object;
    {
        GT_FRAME(0x10u);
        self->destroy_callback = 0x08B785A4u;
        const Ptr<Object_08B78360> first_object = self->first_stream;
        self->initialized = 1u;
        self->stream_pool.count = 3u;
        self->stream_pool.records = address_of(self->stream_pool.record_data);
        self->stream_pool.next = 0u;
        construct_context_registered_object(game, first_object, 4u, 0u);
        construct_context_registered_object(game, self->f8, 9u, 1u);
        last_object = self->last_stream;
    }
    construct_context_registered_object(game, last_object, 0xAu, 2u);
}

// Takes a free 0x5C-byte record (halfword +0xC zero) from the chain of pools at context+0x25C, adding a pool if needed.
// a0 = where the error code goes; returns the reset record, or 0 with *a0 = 0xC.
GT_FUNCTION(0x08B784B0u, allocate_stream_record, Word, (Game &game, Ptr<u32> error)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B784B0_global> global = pointer_cast<Object_08B784B0_global>(&g_default_thread_data);
    Ptr<Object_08B35E30> context = global->f0;
    if (context->initialized == 0u) {
        initialize_standard_streams(game, context);
        context = global->f0;
    }
    Ptr<Object_08B783B8_result> pool = address_of(context->stream_pool);
    for (;;) {
        const s32 last = signed_of(pool->count - 1u);
        const Ptr<Object_08B784B0_result> records = pool->records;
        if (last >= 0) {
            Ptr<Object_08B784B0_result> record = records;
            for (s32 index = 0;; ++index) {
                if (s16(record->flags) == 0) {
                    record->flags = 1u;
                    record->fE = 0xFFFFFFFFu;
                    record->f0 = 0u;
                    record->f8 = 0u;
                    record->f4 = 0u;
                    record->f10 = 0u;
                    record->f14 = 0u;
                    record->f18 = 0u;
                    record->f30 = 0u;
                    record->f34 = 0u;
                    record->f44 = 0u;
                    record->f48 = 0u;
                    return record;
                }
                if (index == last) break;
                ++record;
            }
        }
        Ptr<Object_08B783B8_result> next = pool->next;
        if (next == 0u) {
            next = allocate_record_block(game, error, 4u);
            pool->next = next;
            if (next == 0u) {
                *error = 0xCu;
                return 0u;
            }
        }
        pool = next;
    }
}

// The current position of a stream (a1), corrected for what is buffered; a0 = where the error code goes.
// Returns -1 if the stream has no seek callback (error 0x1D) or the seek fails.
GT_FUNCTION(0x08B78F3Cu, get_stream_position_3, Word, (Game &game, Ptr<u32> error, Ptr<Object_08B6197C_1> stream)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B78F3C_state> state = libc_reent(game);
    if (state->f38 == 0u) {
        const Ptr<Object_08B35E30> fresh = libc_reent(game);
        initialize_standard_streams(game, fresh);
    }
    if (stream->seek == 0u) {
        *error = 0x1Du;
        return 0xFFFFFFFFu;
    }
    flush_stream_2(game, stream);
    u32 flags = stream->flags;
    u32 position;
    if ((flags & 0x1000u) != 0u) {
        position = stream->ungetc_buffer.f10;
    } else {
        const Ptr<Object_08B6197C_1> handle = stream->handle;
        position = call_pointer(game, stream->seek, {handle, 0u, 1u}).v0;
        if (position == 0xFFFFFFFFu) {
            return position;
        }
        flags = stream->flags;
    }
    if ((flags & 4u) != 0u) {
        const u32 unread = stream->unread_count;
        const Ptr<Object_08B789A4_base_release_ungetc> pushed_back = stream->ungetc_pointer;
        position -= unread;
        if (pushed_back != 0u) position -= stream->saved_count;
    } else if ((flags & 8u) != 0u) {
        const Ptr<Object_08B7B3C0_1> cursor = stream->cursor;
        if (cursor != 0u) position += cursor - stream->buffer_start;
    }
    return position;
}

// Constructs the context object at a0: links, cleared fields, the random generator seed at +0xB0 and a zeroed block at +0x268.
GT_FUNCTION(0x08B7A13Cu, construct_reent_context, Word, (Game &game, Ptr<Object_08B7A13C> self)) {
    GT_FRAME(0x10u);
    self->f8 = self + 0x2C4u;
    self->fC = self + 0x320u;
    self->f0 = 0u;
    self->f4 = self + 0x268u;
    self->f10 = 0u;
    for (u32 index = 0u; index < 0x19u; ++index) self->f14[index] = 0u;
    self->f34 = data_08CB5EE0;
    self->f30 = 0u;
    for (u32 offset = 0x38u; offset <= 0x5Cu; offset += 4u) put(game, self + offset, 0u);
    self->f60 = 0u;
    for (u32 index = 0u; index < 0x24u; ++index) self->f7C[index] = 0u;
    self->fA8 = 1u;
    self->fAC = 0u;
    self->fB0 = 0x330Eu;
    self->fB2 = 0xABCDu;
    self->fB4 = 0x1234u;
    self->fB6 = 0xE66Du;
    self->fB8 = 0xDEECu;
    self->fBA = 5u;
    self->fBC = 0xBu;
    self->fA0 = 0u;
    for (u32 offset = 0xC0u; offset <= 0xD4u; offset += 4u) put(game, self + offset, 0u);
    for (u32 offset = 0xFCu; offset <= 0x120u; offset += 4u) put(game, self + offset, 0u);
    self->fD8 = 0u;
    self->fE0 = 0u;
    self->fF8 = 0u;
    for (u32 offset = 0x148u; offset <= 0x154u; offset += 4u) put(game, self + offset, 0u);
    self->f254 = 0u;
    self->f1D4 = 0u;
    for (u32 offset = 0x258u; offset <= 0x264u; offset += 4u) put(game, self + offset, 0u);
    const u32 result = gt_libc_memset(game, address_of(self->f268), 0u, 0x114u);
    self->f37C = 0u;
    return result;
}

} // namespace gt::game

