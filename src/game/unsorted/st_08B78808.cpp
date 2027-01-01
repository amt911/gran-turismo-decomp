// Structured rewrites of functions from 08B78808 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C96.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B78808 {

using namespace gt::game::structured;

} // namespace st_08B78808
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B78808;

// Measures the string in argument 0, keeps {string, length, {&string, 1, length}} on the stack and runs 0x08B79074(argument 1, &record).
GT_FUNCTION(0x08B78808u, write_string_to_stream_2, Void, (Game &game, u32 text, Ptr<Object_08B6197C_1> destination)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], local_0, 0u);
    local_0[0] = text;
    const u32 length = gt_libc_strlen(game, text);
    local_0[1] = length;
    put(game, frame.at(8u), address_of(local_0[0]));
    put(game, frame.at(0xCu), 1u);
    put(game, frame.at(0x10u), length);
    write_vectors_to_stream(game, destination, frame.at(8u));
}

// fseeko of the C library: (reent, FILE, offset, whence). Moves inside the read buffer when it can, otherwise seeks the file
// (block-aligned for optimized streams). Returns 0, or -1 with errno in the reent.
GT_FUNCTION(0x08B789A4u, seek_stream_reentrant, Word, (Game &game, Ptr<u32> reent, Ptr<Object_08B6197C_1> file, u32 offset, u32 whence)) {
    GT_FRAME(0x70u);

    if (Ptr<Object_08B789A4_given>(libc_reent(game))->f38 == 0u) {
        const Ptr<Object_08B35E30> current = libc_reent(game);
        initialize_standard_streams(game, current);
    }
    const u32 mode = file->flags;
    if ((mode & 0x100u) != 0u && (mode & 8u) != 0u) flush_stream_2(game, file);
    const u32 seek = file->seek;
    if (seek == 0u) {
        *reent = 0x1Du;
        return 0xFFFFFFFFu;
    }

    // Frees an ungetc buffer that is not the stream's own one; true when the allocator was called.
    const auto release_ungetc = [&](Ptr<Object_08B789A4_base_release_ungetc> base) -> bool {
        if (base == 0u) return false;
        if (base == file + 0x40u) {
            file->ungetc_pointer = 0u;
            return false;
        }
        const u32 current = libc_reent(game);
        func_08B354A4(game, current, file->ungetc_pointer);
        file->ungetc_pointer = 0u;
        return true;
    };
    // Flushes, seeks with the caller's offset and whence, and empties the read buffer.
    const auto flush_and_seek = [&]() -> u32 {
        if (flush_stream_2(game, file) != 0u) return 0xFFFFFFFFu;
        if (call_address(game, seek, {file->handle, offset, whence}).v0 == 0xFFFFFFFFu) return 0xFFFFFFFFu;
        release_ungetc(file->ungetc_pointer);
        const u32 flags = file->flags;
        const Ptr<Object_08B7B3C0_1> base = file->buffer_start;
        file->flags = flags & ~0x20u;
        file->cursor = base;
        file->unread_count = 0u;
        return 0u;
    };

    u32 position = 0u;
    bool have_position = false;
    if (whence == 1u) {
        flush_stream_2(game, file);
        u32 flags = file->flags;
        if ((flags & 0x1000u) != 0u) {
            position = file->ungetc_buffer.f10;
        } else {
            low_word_before(game, 0u);  // the flag test that leads here leaves 0
            position = call_address(game, seek, {file->handle, 0u, 1u}).v0;
            if (position == 0xFFFFFFFFu) {
                return 0xFFFFFFFFu;
            }
            flags = file->flags;
        }
        if ((flags & 4u) != 0u) {
            position -= file->unread_count;
            if (file->ungetc_pointer != 0u) position -= file->saved_count;
        } else if ((flags & 8u) != 0u && file->cursor != 0u) {
            position += file->cursor - file->buffer_start;
        }
        offset += position;
        whence = 0u;
        have_position = true;
    } else if (whence != 2u && whence != 0u) {
        *reent = 0x16u;
        return 0xFFFFFFFFu;
    }

    if (file->buffer_start == 0u) allocate_stream_buffer(game, file);
    u32 flags = file->flags;
    if ((flags & 0x81Au) != 0u) {
        return flush_and_seek();
    }
    if ((flags & 0x400u) == 0u) {
        // Only a regular file behind the default seek function can be optimized.
        bool regular = false;
        if (seek == 0x08B7B804u) {
            const s32 handle = file->descriptor;
            if (handle >= 0) {
                const u32 failed = call_and_store_error(game, pointer_cast<Object_08B78EC8>(reent), static_cast<u32>(handle), frame.at(0u));
                flags = file->flags;
                regular = failed == 0u && (word(game, frame.at(4u)) & 0xF000u) == 0x8000u;
            }
        }
        if (!regular) {
            file->flags = flags | 0x800u;
            return flush_and_seek();
        }
        file->ungetc_buffer.fC = 0x400u;
        flags |= 0x400u;
        file->flags = flags;
    }

    u32 target = offset;
    if (whence != 0u) {
        const s32 handle = file->descriptor;
        if (call_and_store_error(game, pointer_cast<Object_08B78EC8>(reent), static_cast<u32>(handle), frame.at(0u)) != 0u) {
            return flush_and_seek();
        }
        const u32 size = word(game, frame.at(0x10u));
        flags = file->flags;
        target = offset + size;
    }

    if (!have_position) {
        if ((flags & 0x1000u) != 0u) {
            position = file->ungetc_buffer.f10;
        } else {
            low_word_before(game, 0u);  // the flag test that leads here leaves 0
            position = call_address(game, seek, {file->handle, 0u, 1u}).v0;
            if (position == 0xFFFFFFFFu) {
                return flush_and_seek();
            }
            flags = file->flags;
        }
    }
    // The window of file positions the buffer covers: [window_start, window_start + window_size).
    const u32 unread = file->unread_count;
    const Ptr<Object_08B789A4_base_release_ungetc> ungetc = file->ungetc_pointer;
    if (!have_position) position -= unread;
    u32 window_start = 0u;
    u32 window_size = 0u;
    Ptr<Object_08B7B3C0_1> base = 0u;
    if (ungetc != 0u) {
        const u32 saved_unread = file->saved_count;
        if (!have_position) position -= saved_unread;
        const Ptr<Object_08B7B3C0_1> saved_end = file->saved_position;
        base = file->buffer_start;
        const u32 span = saved_end - base;
        window_size = span + saved_unread;
        window_start = unread + position - span;
    } else {
        const Ptr<Object_08B7B3C0_1> next = file->cursor;
        base = file->buffer_start;
        const u32 consumed = next - base;
        window_size = consumed + unread;
        window_start = position - consumed;
    }

    if ((flags & 0x2000u) == 0u && signed_of(target) >= signed_of(window_start) && target < window_size + window_start) {
        const u32 skip = target - window_start;
        file->cursor = base + skip;
        file->unread_count = window_size - skip;
        if (release_ungetc(ungetc)) flags = file->flags;
        file->flags = flags & ~0x20u;
        return 0u;
    }

    const u32 mask = 0u - file->ungetc_buffer.fC;
    const u32 aligned = target & mask;
    low_word_before(game, mask);
    if (call_address(game, seek, {file->handle, aligned, 0u}).v0 == 0xFFFFFFFFu) {
        return flush_and_seek();
    }
    const Ptr<Object_08B7B3C0_1> start = file->buffer_start;
    const Ptr<Object_08B789A4_base_release_ungetc> pushed = file->ungetc_pointer;
    file->unread_count = 0u;
    file->cursor = start;
    release_ungetc(pushed);
    const u32 status = file->flags;
    const u32 remaining = target - aligned;
    file->flags = status & ~0x20u;
    if (remaining == 0u) {
        return 0u;
    }
    if (refill_read_buffer(game, file) != 0u) {
        return flush_and_seek();
    }
    const u32 filled = file->unread_count;
    if (filled < remaining) {
        return flush_and_seek();
    }
    const Ptr<Object_08B7B3C0_1> next = file->cursor;
    file->unread_count = filled - remaining;
    file->cursor = next + remaining;
    return 0u;
}

// getc on a {next byte, count left} stream: returns the next byte, or goes to 0x08B7B298 when the count runs out.
GT_FUNCTION(0x08B79698u, get_stream_char, Word, (Game &game, Ptr<Object_08B6197C_1> stream)) {
    const u32 left = stream->unread_count - 1u;
    stream->unread_count = left;
    if (signed_of(left) < 0) {
        return read_stream_byte(game, stream);
    }
    const Ptr<Object_08B7B3C0_1> next = stream->cursor;
    const u32 value = next->f0[0u];
    stream->cursor = next + 1u;
    return value;
}

// memchr: (start, byte, count) returns the address of the first matching byte, or 0.
GT_FUNCTION(0x08B79998u, find_byte_in_memory, Word, (Game &game, Ptr<u8> start, u32 wanted_word, u32 count)) {
    const u32 wanted = wanted_word & 0xFFu;
    for (u32 i = 0u; i < count; ++i) {
        if (start[i] == wanted) {
            return start + i;
        }
    }
    return 0u;
}

// Removes the key at object+0x37C from the chain of 32-bucket tables at 0x08D72D1C, between platform::cpu_suspend_intr and platform::cpu_resume_intr (lock and
// unlock by their shape). Returns the key, or -1 when no table holds it.
GT_FUNCTION(0x08B7A0A8u, remove_thread_record, Word, (Game &game, Ptr<Object_08B35E30> object)) {
    GT_FRAME(0x10u);
    u32 key = object->key;
    const u32 owner = platform::cpu_suspend_intr(game);
    const u32 offset = static_cast<u32>(signed_of(key) % 32) * 4u;
    Ptr<Object_08B7A0A8_table> table = pointer_cast<Object_08B7A0A8_table>(&g_thread_record_chain);
    Ptr<Object_08B7A0A8_entry> entry = table + offset;
    while (true) {
        if (entry->key == key) {
            entry->key = 0u;
            entry->f4 = 0u;
            break;
        }
        table = table->next;
        entry = offset + table;
        if (table == 0u) {
            key = 0xFFFFFFFFu;
            break;
        }
    }
    platform::cpu_resume_intr(game, owner);
    return key;
}

// Goes on to 0x08B7807C (flush) when both bits 0 and 3 of the halfword at stream+0xC are set; otherwise returns 0.
GT_FUNCTION(0x08B7B0A8u, flush_if_line_buffered, Word, (Game &game, Ptr<Object_08B6197C_1> stream)) {
    const u32 bits = stream->flags & 9u;
    if (bits == 9u) return flush_stream_2(game, stream);
    return 0u;
}

// strrchr: the last occurrence of the character in the string, found with repeated 0x08B7BA50 (strchr), or 0.
GT_FUNCTION(0x08B7C9E4u, find_last_char_3, Word, (Game &game, Ptr<u8> string, u32 character)) {
    if (character == 0u) {
        return find_char_in_string(game, string, character);
    }
    GT_FRAME(0x10u);
    Ptr<u8> position = string;
    Ptr<Object_08B7C9E4_found> last = 0u;
    while (true) {
        const Ptr<Object_08B7C9E4_found> found = find_char_in_string(game, position, character);
        if (found == 0u) break;
        last = found;
        position = address_of(found->f1);
    }
    return last;
}

// strlcpy-like: (destination, source, room) copies up to `room` bytes, stopping after the terminator. Returns the source length
// (the bytes after the first one are counted even when they do not fit).
GT_FUNCTION(0x08B7E820u, copy_string_bounded_2, Word, (Game &game, u32 destination, u32 source, u32 room)) {
    u32 length = 0u;
    u32 byte = *Ptr<u8>{source};
    if (room != 0u) {
        *Ptr<u8>{destination} = byte;
        ++destination;
        ++source;
        while (byte != 0u) {
            ++length;
            byte = *Ptr<u8>{source};
            if (length == room) break;
            ++source;
            *Ptr<u8>{destination} = byte;
            ++destination;
        }
        if (byte == 0u) {
            return length;
        }
    }
    while (byte != 0u) {
        ++source;
        byte = *Ptr<u8>{source};
        ++length;
    }
    return length;
}

// Calls 0x08B80668(a0, a1, scratch) with a stack buffer as the third argument.
GT_FUNCTION(0x08B807B8u, get_environment_value, Word, (Game &game, u32 first, Ptr<u8> second)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    return find_environment_value(game, first, second, &local_0);
}

// isspace-like: bit 3 of the character class table at 0x08C96BD9 for a character below 0x100, else 0.
GT_FUNCTION(0x08B807D4u, is_space_2, Word, (Game &game, u32 character)) {
    return character < 0x100u ? table_character_classes[character] & 8u : 0u;
}

// Pushes the block in argument 1 onto the free list of its size class (block+4) in the arena's table at +0x4C.
GT_FUNCTION(0x08B82318u, free_block_2, Void, (Game &game, Ptr<Object_08B35E30> arena, Ptr<Object_08B82318_1> block)) {
    if (block == 0u) return;
    const u32 size_class = block->size_class;
    const Ptr<Object_08B7AE14_table> slot = arena->block_table + size_class * 4u;
    block->next = slot->head;
    slot->head = block;
}

} // namespace gt::game

