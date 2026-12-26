// Structured rewrites of functions from 08B78808 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B78808 {

using namespace gt::game::structured;

// Tears down the arena in argument 0 unless it is the main one: frees its chains, tables and buffers, runs its callback and
// frees the data of the flagged records, then ends in 0x08B7ADCC on the record chain.
void func_08B7AE14(Runtime &rt, AllegrexContext &ctx) {
    const u32 arena = argument(ctx, 0);
    u32 head = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        if (word(rt, 0x08CE0E60u) == arena) {
            give(ctx, 0x08CE0000u);
            return;
        }
        const u32 block = word(rt, arena + 0x40u);
        if (block != 0u) {
            put(rt, block + 4u, word(rt, arena + 0x44u));
            put(rt, block + 8u, 1u << (word(rt, arena + 0x44u) & 31u));
            call(rt, ctx, 0x08B82318u, {arena, block, block});
        }
        u32 node = word(rt, arena + 0x48u);
        while (node != 0u) {
            const u32 next = word(rt, node);
            call(rt, ctx, 0x08B82318u, {arena, node});
            node = next;
        }
        u32 table = word(rt, arena + 0x4Cu);
        if (table != 0u) {
            for (u32 i = 0u; i < 15u; ++i) {
                u32 entry = word(rt, table + i * 4u);
                if (entry == 0u) continue;
                do {
                    const u32 next = word(rt, entry);
                    call(rt, ctx, 0x08B354A4u, {arena, entry});
                    entry = next;
                } while (entry != 0u);
                table = word(rt, arena + 0x4Cu);
            }
            call(rt, ctx, 0x08B354A4u, {arena, table});
        }
        u32 ring = word(rt, arena + 0x148u);
        const u32 sentinel = arena + 0x14Cu;
        if (ring != 0u && ring != sentinel) {
            do {
                const u32 next = word(rt, ring);
                call(rt, ctx, 0x08B354A4u, {arena, ring});
                ring = next;
            } while (ring != sentinel);
        }
        const u32 buffer = word(rt, arena + 0x54u);
        u32 second = buffer;  // what the second argument register holds when the callback is called
        if (buffer != 0u) second = call_full(rt, ctx, 0x08B354A4u, {arena, buffer}).a1;
        const u32 enabled = word(rt, arena + 0x38u);
        if (enabled == 0u) {
            give(ctx, 0u);
            return;
        }
        call_pointer(rt, ctx, word(rt, arena + 0x3Cu), {arena, second});
        for (u32 chain = arena + 0x25Cu; chain != 0u; chain = word(rt, chain)) {
            const u32 count = word(rt, chain + 4u);
            give(ctx, count - 1u);
            u32 record = word(rt, chain + 8u);
            if (signed_of(count - 1u) < 0) continue;
            u32 done = 0u;
            do {
                const u32 flag = u16_at(rt, record + 0xCu) & 0x80u;
                give(ctx, flag);
                ++done;
                if (flag != 0u) {
                    const u32 data = word(rt, record + 0x10u);
                    give(ctx, data);
                    if (data != 0u) {
                        call(rt, ctx, 0x08B354A4u, {arena, data});
                        put(rt, record + 0x10u, 0u);
                    }
                }
                record += 0x5Cu;
            } while (count != done);
        }
        head = word(rt, arena + 0x25Cu);
        if (head == 0u) return;
    }
    tail_call(ctx, 0x08B7ADCCu, {arena, head});
}

} // namespace st_08B78808
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B78808;

// Measures the string in argument 0, keeps {string, length, {&string, 1, length}} on the stack and runs 0x08B79074(argument 1, &record).
GT_FUNCTION(0x08B78808u, func_08B78808, Void, (Game &game, u32 text, u32 destination)) {
    Frame frame(game, 0x30u);
    put(game, frame.at(0u), text);
    const u32 length = gt_libc_strlen(game, text);
    put(game, frame.at(4u), length);
    put(game, frame.at(8u), frame.at(0u));
    put(game, frame.at(0xCu), 1u);
    put(game, frame.at(0x10u), length);
    func_08B79074(game, destination, frame.at(8u));
}

// fseeko of the C library: (reent, FILE, offset, whence). Moves inside the read buffer when it can, otherwise seeks the file
// (block-aligned for optimized streams). Returns 0, or -1 with errno in the reent.
GT_FUNCTION(0x08B789A4u, func_08B789A4, Word, (Game &game, u32 reent, u32 file, u32 offset, u32 whence)) {
    Frame frame(game, 0x70u);

    if (word(game, func_08B796C4(game) + 0x38u) == 0u) {
        const u32 current = func_08B796C4(game);
        func_08B78430(game, current);
    }
    const u32 mode = u16_at(game, file + 0xCu);
    if ((mode & 0x100u) != 0u && (mode & 8u) != 0u) func_08B7807C(game, file);
    const u32 seek = word(game, file + 0x28u);
    if (seek == 0u) {
        put(game, reent, 0x1Du);
        return 0xFFFFFFFFu;
    }

    // Frees an ungetc buffer that is not the stream's own one; true when the allocator was called.
    const auto release_ungetc = [&](u32 base) -> bool {
        if (base == 0u) return false;
        if (base == file + 0x40u) {
            put(game, file + 0x30u, 0u);
            return false;
        }
        const u32 current = func_08B796C4(game);
        func_08B354A4(game, current, word(game, file + 0x30u));
        put(game, file + 0x30u, 0u);
        return true;
    };
    // Flushes, seeks with the caller's offset and whence, and empties the read buffer.
    const auto flush_and_seek = [&]() -> u32 {
        if (func_08B7807C(game, file) != 0u) return 0xFFFFFFFFu;
        if (call_address(game, seek, {word(game, file + 0x1Cu), offset, whence}).v0 == 0xFFFFFFFFu) return 0xFFFFFFFFu;
        release_ungetc(word(game, file + 0x30u));
        const u32 flags = u16_at(game, file + 0xCu);
        const u32 base = word(game, file + 0x10u);
        put16(game, file + 0xCu, flags & ~0x20u);
        put(game, file, base);
        put(game, file + 4u, 0u);
        return 0u;
    };

    u32 position = 0u;
    bool have_position = false;
    if (whence == 1u) {
        func_08B7807C(game, file);
        u32 flags = u16_at(game, file + 0xCu);
        if ((flags & 0x1000u) != 0u) {
            position = word(game, file + 0x50u);
        } else {
            position = call_address(game, seek, {word(game, file + 0x1Cu), 0u, 1u}).v0;
            if (position == 0xFFFFFFFFu) {
                return 0xFFFFFFFFu;
            }
            flags = u16_at(game, file + 0xCu);
        }
        if ((flags & 4u) != 0u) {
            position -= word(game, file + 4u);
            if (word(game, file + 0x30u) != 0u) position -= word(game, file + 0x3Cu);
        } else if ((flags & 8u) != 0u && word(game, file) != 0u) {
            position += word(game, file) - word(game, file + 0x10u);
        }
        offset += position;
        whence = 0u;
        have_position = true;
    } else if (whence != 2u && whence != 0u) {
        put(game, reent, 0x16u);
        return 0xFFFFFFFFu;
    }

    if (word(game, file + 0x10u) == 0u) func_08B797F0(game, file);
    u32 flags = u16_at(game, file + 0xCu);
    if ((flags & 0x81Au) != 0u) {
        return flush_and_seek();
    }
    if ((flags & 0x400u) == 0u) {
        // Only a regular file behind the default seek function can be optimized.
        bool regular = false;
        if (seek == 0x08B7B804u) {
            const s32 handle = s16_at(game, file + 0xEu);
            if (handle >= 0) {
                const u32 failed = func_08B78EC8(game, reent, static_cast<u32>(handle), frame.at(0u));
                flags = u16_at(game, file + 0xCu);
                regular = failed == 0u && (word(game, frame.at(4u)) & 0xF000u) == 0x8000u;
            }
        }
        if (!regular) {
            put16(game, file + 0xCu, flags | 0x800u);
            return flush_and_seek();
        }
        put(game, file + 0x4Cu, 0x400u);
        flags |= 0x400u;
        put16(game, file + 0xCu, flags);
    }

    u32 target = offset;
    if (whence != 0u) {
        const s32 handle = s16_at(game, file + 0xEu);
        if (func_08B78EC8(game, reent, static_cast<u32>(handle), frame.at(0u)) != 0u) {
            return flush_and_seek();
        }
        const u32 size = word(game, frame.at(0x10u));
        flags = u16_at(game, file + 0xCu);
        target = offset + size;
    }

    if (!have_position) {
        if ((flags & 0x1000u) != 0u) {
            position = word(game, file + 0x50u);
        } else {
            position = call_address(game, seek, {word(game, file + 0x1Cu), 0u, 1u}).v0;
            if (position == 0xFFFFFFFFu) {
                return flush_and_seek();
            }
            flags = u16_at(game, file + 0xCu);
        }
    }
    // The window of file positions the buffer covers: [window_start, window_start + window_size).
    const u32 unread = word(game, file + 4u);
    const u32 ungetc = word(game, file + 0x30u);
    if (!have_position) position -= unread;
    u32 window_start = 0u;
    u32 window_size = 0u;
    u32 base = 0u;
    if (ungetc != 0u) {
        const u32 saved_unread = word(game, file + 0x3Cu);
        if (!have_position) position -= saved_unread;
        const u32 saved_end = word(game, file + 0x38u);
        base = word(game, file + 0x10u);
        const u32 span = saved_end - base;
        window_size = span + saved_unread;
        window_start = unread + position - span;
    } else {
        const u32 next = word(game, file);
        base = word(game, file + 0x10u);
        const u32 consumed = next - base;
        window_size = consumed + unread;
        window_start = position - consumed;
    }

    if ((flags & 0x2000u) == 0u && signed_of(target) >= signed_of(window_start) && target < window_size + window_start) {
        const u32 skip = target - window_start;
        put(game, file, base + skip);
        put(game, file + 4u, window_size - skip);
        if (release_ungetc(ungetc)) flags = u16_at(game, file + 0xCu);
        put16(game, file + 0xCu, flags & ~0x20u);
        return 0u;
    }

    const u32 mask = 0u - word(game, file + 0x4Cu);
    const u32 aligned = target & mask;
    low_word_before(game, mask);
    if (call_address(game, seek, {word(game, file + 0x1Cu), aligned, 0u}).v0 == 0xFFFFFFFFu) {
        return flush_and_seek();
    }
    const u32 start = word(game, file + 0x10u);
    const u32 pushed = word(game, file + 0x30u);
    put(game, file + 4u, 0u);
    put(game, file, start);
    release_ungetc(pushed);
    const u32 status = u16_at(game, file + 0xCu);
    const u32 remaining = target - aligned;
    put16(game, file + 0xCu, status & ~0x20u);
    if (remaining == 0u) {
        return 0u;
    }
    if (func_08B7B0CC(game, file) != 0u) {
        return flush_and_seek();
    }
    const u32 filled = word(game, file + 4u);
    if (filled < remaining) {
        return flush_and_seek();
    }
    const u32 next = word(game, file);
    put(game, file + 4u, filled - remaining);
    put(game, file, next + remaining);
    return 0u;
}

// getc on a {next byte, count left} stream: returns the next byte, or goes to 0x08B7B298 when the count runs out.
GT_FUNCTION(0x08B79698u, func_08B79698, Word, (Game &game, u32 stream)) {
    const u32 left = word(game, stream + 4u) - 1u;
    put(game, stream + 4u, left);
    if (signed_of(left) < 0) {
        return func_08B7B298(game, stream);
    }
    const u32 next = word(game, stream);
    const u32 value = u8_at(game, next);
    put(game, stream, next + 1u);
    return value;
}

// memchr: (start, byte, count) returns the address of the first matching byte, or 0.
GT_FUNCTION(0x08B79998u, func_08B79998, Word, (Game &game, u32 start, u32 a1, u32 count)) {
    const u32 wanted = a1 & 0xFFu;
    for (u32 i = 0u; i < count; ++i) {
        if (u8_at(game, start + i) == wanted) {
            return start + i;
        }
    }
    return 0u;
}

// Removes the key at object+0x37C from the chain of 32-bucket tables at 0x08D72D1C, between 0x08C7A888 and 0x08C7A8A8 (lock and
// unlock by their shape). Returns the key, or -1 when no table holds it.
GT_FUNCTION(0x08B7A0A8u, func_08B7A0A8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    u32 key = word(game, object + 0x37Cu);
    const u32 owner = call_address(game, 0x08C7A888u, {object}).v0;
    const u32 offset = static_cast<u32>(signed_of(key) % 32) * 4u;
    u32 table = 0x08D72D1Cu;
    u32 entry = table + offset;
    while (true) {
        if (word(game, entry + 0x84u) == key) {
            put(game, entry + 0x84u, 0u);
            put(game, entry + 4u, 0u);
            break;
        }
        table = word(game, table);
        entry = offset + table;
        if (table == 0u) {
            key = 0xFFFFFFFFu;
            break;
        }
    }
    call_address(game, 0x08C7A8A8u, {owner, entry, owner});
    return key;
}

// Goes on to 0x08B7807C (flush) when both bits 0 and 3 of the halfword at stream+0xC are set; otherwise returns 0.
GT_FUNCTION(0x08B7B0A8u, func_08B7B0A8, Word, (Game &game, u32 stream)) {
    const u32 bits = u16_at(game, stream + 0xCu) & 9u;
    if (bits == 9u) return func_08B7807C(game, stream);
    return 0u;
}

// strrchr: the last occurrence of the character in the string, found with repeated 0x08B7BA50 (strchr), or 0.
GT_FUNCTION(0x08B7C9E4u, func_08B7C9E4, Word, (Game &game, u32 string, u32 character)) {
    if (character == 0u) {
        return func_08B7BA50(game, string, character);
    }
    Frame frame(game, 0x10u);
    u32 position = string;
    u32 last = 0u;
    while (true) {
        const u32 found = func_08B7BA50(game, position, character);
        if (found == 0u) break;
        last = found;
        position = found + 1u;
    }
    return last;
}

// strlcpy-like: (destination, source, room) copies up to `room` bytes, stopping after the terminator. Returns the source length
// (the bytes after the first one are counted even when they do not fit).
GT_FUNCTION(0x08B7E820u, func_08B7E820, Word, (Game &game, u32 destination, u32 source, u32 room)) {
    u32 length = 0u;
    u32 byte = u8_at(game, source);
    if (room != 0u) {
        put8(game, destination, byte);
        ++destination;
        ++source;
        while (byte != 0u) {
            ++length;
            byte = u8_at(game, source);
            if (length == room) break;
            ++source;
            put8(game, destination, byte);
            ++destination;
        }
        if (byte == 0u) {
            return length;
        }
    }
    while (byte != 0u) {
        ++source;
        byte = u8_at(game, source);
        ++length;
    }
    return length;
}

// Calls 0x08B80668(a0, a1, scratch) with a stack buffer as the third argument.
GT_FUNCTION(0x08B807B8u, func_08B807B8, Word, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    return func_08B80668(game, first, second, frame.at(0u));
}

// isspace-like: bit 3 of the character class table at 0x08C96BD9 for a character below 0x100, else 0.
GT_FUNCTION(0x08B807D4u, func_08B807D4, Word, (Game &game, u32 character)) {
    return character < 0x100u ? u8_at(game, 0x08C96BD9u + character) & 8u : 0u;
}

// Pushes the block in argument 1 onto the free list of its size class (block+4) in the arena's table at +0x4C.
GT_FUNCTION(0x08B82318u, func_08B82318, Void, (Game &game, u32 arena, u32 block)) {
    if (block == 0u) return;
    const u32 size_class = word(game, block + 4u);
    const u32 slot = word(game, arena + 0x4Cu) + size_class * 4u;
    put(game, block, word(game, slot));
    put(game, slot, block);
}

} // namespace gt::game

GT_DECOMP(0x08B7AE14u, gt::game::st_08B78808::func_08B7AE14, gt::ReturnKind::Word);
