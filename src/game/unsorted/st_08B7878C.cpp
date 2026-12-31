// Structured rewrites of functions from 08B7878C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7878C {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_08B7878C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B7878C;

// Puts `byte` into the stream (cursor at +0, room at +8, limit at +0x18). With no room left 0x08B80324 takes over, when the
// room is under the limit or when the byte stored is a newline. v0 is the byte as stored.
static u32 put_byte_428(Game &game, u32 byte, u32 stream) {
    u32 result = 0u;
    const u32 room = word(game, stream + 8u) - 1u;
    put(game, stream + 8u, room);
    if (signed_of(room) >= 0) {
        put8(game, word(game, stream), byte);
        const u32 cursor = word(game, stream);
        const u32 stored = u8_at(game, cursor);
        put(game, stream, cursor + 1u);
        return stored;
    }
    if (signed_of(room) < s32_at(game, stream + 0x18u)) {
        return put_character(game, byte, stream);
    }
    put8(game, word(game, stream), byte);
    const u32 cursor = word(game, stream);
    const u32 stored = u8_at(game, cursor);
    if (stored == 0xAu) {
        return put_character(game, 0xAu, stream);
    }
    result = stored;
    put(game, stream, cursor + 1u);
    return result;
}

// Puts the byte argument 0 into the stream argument 1, handing over to 0x08B80324 when the buffer has to be dealt with.
GT_FUNCTION(0x08B7878Cu, put_byte_to_stream, Void, (Game &game, u32 byte, Ptr<Object_08B6197C_1> stream)) {
    put_byte_428(game, byte, stream);
}

// Reads `count` blocks of `block` bytes from the stream (cursor at +0, bytes available at +4) into `destination`, refilling
// with 0x08B7B0CC. Returns `count`, or the whole blocks copied when the refill fails.
GT_FUNCTION(0x08B78850u, read_stream_blocks, Word, (Game &game, u32 destination, u32 block, u32 count, Ptr<Object_08B6197C_1> stream)) {
    const u32 total = count * block;
    GT_FRAME(0x20u);
    if (total == 0u) {
        return 0u;
    }
    u32 available = stream->unread_count;
    if (signed_of(available) < 0) {
        available = 0u;
        stream->unread_count = 0u;
    }
    u32 remaining = total;
    while (available < remaining) {
        remaining -= available;
        gt_libc_memcpy(game, destination, address_of(stream->cursor->f0[0u]), available);
        destination += available;
        stream->cursor = stream->cursor + available;
        if (refill_read_buffer(game, stream) != 0u) {
            return (total - remaining) / block;
        }
        available = stream->unread_count;
    }
    gt_libc_memcpy(game, destination, address_of(stream->cursor->f0[0u]), remaining);
    const u32 left = stream->unread_count;
    const Ptr<Object_08B7B3C0_1> cursor = stream->cursor;
    stream->cursor = cursor + remaining;
    stream->unread_count = left - remaining;
    return count;
}

// Tail-calls 0x08B78F3C with the record 0x08B796C4 returns and argument 0.
GT_FUNCTION(0x08B79048u, get_current_stream_position, Word, (Game &game, Ptr<Object_08B6197C_1> object)) {
    u32 reent;
    {
        GT_FRAME(0x10u);
        reent = libc_reent(game);
    }
    return get_stream_position_3(game, reent, object);
}

// Puts the byte argument 0 into the stream argument 1, handing over to 0x08B80324 when the buffer has to be dealt with.
GT_FUNCTION(0x08B7A340u, put_byte_to_stream_2, Word, (Game &game, u32 byte, Ptr<Object_08B6197C_1> stream)) {
    return put_byte_428(game, byte, stream);
}

// Follows the chain of words starting at argument 1, recursing first, then tail-calls 0x08B354A4 on (argument 0, node).
GT_FUNCTION(0x08B7ADCCu, apply_to_chain_in_reverse, Void, (Game &game, Ptr<Object_08B35E30> object, Ptr<Object_08B7ADCC_1> node)) {
    {
        GT_FRAME(0x10u);
        const u32 next = node->next;
        if (next != 0u) apply_to_chain_in_reverse(game, object, next);
    }
    func_08B354A4(game, object, node);
}

// Calls 0x08B807FC on the stream's descriptor (+0xE) with arguments 1 and 2. A result other than -1 is kept at +0x50 and sets
// flag bit 12 of +0xC; -1 clears it. Returns the result.
GT_FUNCTION(0x08B7B804u, seek_stream_file, Word, (Game &game, Ptr<Object_08B7B804> stream, u32 buffer, u32 size)) {
    GT_FRAME(0x10u);
    const u32 reent = libc_reent(game);
    const u32 result = seek_file_storing_errno(game, reent, static_cast<u32>(stream->fE), buffer, size);
    const u32 flags = stream->fC;
    if (result != 0xFFFFFFFFu) {
        stream->position = result;
        stream->fC = flags | 0x1000u;
    } else {
        stream->fC = flags & ~0x1000u;
    }
    return result;
}

// Tail-calls 0x08B805F8 with the record 0x08B796C4 returns and the stream's descriptor (+0xE).
GT_FUNCTION(0x08B7B898u, close_stream_file, Word, (Game &game, Ptr<Object_08B7B898> stream)) {
    u32 reent;
    u32 descriptor;
    {
        GT_FRAME(0x10u);
        reent = libc_reent(game);
        descriptor = static_cast<u32>(stream->descriptor);
    }
    return close_file_storing_errno(game, reent, descriptor);
}

// `ungetc(character, stream)`: steps the read pointer (+0) back over the byte, using the push-back buffer (+0x30) or the
// record's own small one (+0x40). Returns the byte, or -1 when the stream cannot take it.
GT_FUNCTION(0x08B7EF8Cu, push_back_character_3, Word, (Game &game, u32 character, Ptr<Object_08B6197C_1> stream)) {
    GT_FRAME(0x10u);
    if (character == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    const Ptr<Object_08B7EF8C_reent> reent = libc_reent(game);
    if (reent->f38 == 0u) {
        const u32 current = libc_reent(game);
        initialize_standard_streams(game, current);
    }
    u32 flags = static_cast<u32>(s16(stream->flags)) & ~0x20u;
    stream->flags = flags;
    if ((flags & 4u) == 0u) {
        if ((flags & 0x10u) == 0u) {
            return 0xFFFFFFFFu;
        }
        if ((flags & 8u) != 0u) {
            if (flush_stream_2(game, stream) != 0u) {
                return 0xFFFFFFFFu;
            }
            const u32 current = stream->flags;
            stream->free_space = 0u;
            flags = current & ~8u;
            stream->flags = flags;
            stream->f18 = 0u;
        }
        stream->flags = flags | 4u;
    }
    const u32 byte = character & 0xFFu;
    if (stream->ungetc_pointer != 0u) {
        if (signed_of(stream->unread_count) >= signed_of(stream->pushback_capacity) && grow_pushback_buffer(game, stream) != 0u) {
            return 0xFFFFFFFFu;
        }
        const Ptr<Object_08B7B3C0_1> cursor = stream->cursor;
        stream->cursor = cursor - 1u;
        put8(game, cursor - 1u, byte);
        stream->unread_count += 1u;
        return byte;
    }
    const Ptr<Object_08B7B3C0_1> base = stream->buffer_start;
    const Ptr<Object_08B7B3C0_1> cursor = stream->cursor;
    if (base != 0u && base < cursor && u8_at(game, cursor - 1u) == byte) {
        const u32 count = stream->unread_count;
        stream->cursor = cursor - 1u;
        stream->unread_count = count + 1u;
        return byte;
    }
    const u32 count = stream->unread_count;
    stream->unread_count = 1u;
    stream->pushback_capacity = 3u;
    stream->saved_count = count;
    stream->saved_position = cursor;
    stream->ungetc_pointer = address_of(stream->ungetc_buffer);
    stream->cursor = stream + 0x42u;
    stream->ungetc_buffer.f2 = byte;
    return byte;
}

// Writes the byte argument 0 to the stream argument 1, flushing with 0x08B7807C when the buffer (start +0x10, size +0x14) is
// full, or on a newline of a line-buffered stream (flag 1 of +0xC). Returns the byte, or -1.
GT_FUNCTION(0x08B80324u, put_character, Word, (Game &game, u32 value, Ptr<Object_08B6197C_1> stream)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B80324_reent> reent = libc_reent(game);
    if (reent->f38 == 0u) {
        const Ptr<Object_08B35E30> current = libc_reent(game);
        initialize_standard_streams(game, current);
    }
    const u32 flags = stream->flags;
    stream->free_space = stream->f18;
    Ptr<Object_08B7B3C0_1> base = 0u;
    if ((flags & 8u) != 0u) base = stream->buffer_start;
    if (base == 0u) {
        if (prepare_stream_for_writing_2(game, stream) != 0u) {
            return 0xFFFFFFFFu;
        }
        base = stream->buffer_start;
    }
    Ptr<Object_08B7B3C0_1> cursor = stream->cursor;
    const u32 byte = value & 0xFFu;
    const u32 pending = cursor - base;
    u32 used = pending + 1u;
    if (signed_of(pending) >= signed_of(stream->capacity)) {
        if (flush_stream_2(game, stream) != 0u) {
            return 0xFFFFFFFFu;
        }
        used = 1u;
        cursor = stream->cursor;
    }
    stream->free_space -= 1u;
    cursor->f0[0u] = byte;
    const u32 size = stream->capacity;
    stream->cursor = cursor + 1u;
    if (size == used || ((stream->flags & 1u) != 0u && byte == 0xAu)) {
        if (flush_stream_2(game, stream) != 0u) {
            return 0xFFFFFFFFu;
        }
    }
    return byte;
}

// Gets the record 0x08B82260 returns for (argument 0, 1), sets its +0x10 to 1 and its +0x14 to argument 1. Returns it.
GT_FUNCTION(0x08B815FCu, create_big_integer, Word, (Game &game, Ptr<Object_08B35E30> object, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B81630_1> record = allocate_block_of_class(game, object, 1u);
    record->count = 1u;
    record->f14[0u] = value;
    return record;
}

} // namespace gt::game

