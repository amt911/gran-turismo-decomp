// Structured rewrites of functions from 08B78808 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B78808 {

using namespace gt::game::structured;

// Measures the string in argument 0, keeps {string, length, {&string, 1, length}} on the stack and runs 0x08B79074(argument 1, &record).
void func_08B78808(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0u), text);
    const u32 length = call(rt, ctx, guest::strlen, {text});
    put(rt, frame.at(4u), length);
    put(rt, frame.at(8u), frame.at(0u));
    put(rt, frame.at(0xCu), 1u);
    put(rt, frame.at(0x10u), length);
    call(rt, ctx, 0x08B79074u, {destination, frame.at(8u)});
}

// fseeko of the C library: (reent, FILE, offset, whence). Moves inside the read buffer when it can, otherwise seeks the file
// (block-aligned for optimized streams). Returns 0, or -1 with errno in the reent.
void func_08B789A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 reent = argument(ctx, 0);
    const u32 file = argument(ctx, 1);
    u32 offset = argument(ctx, 2);
    u32 whence = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);

    if (word(rt, call(rt, ctx, 0x08B796C4u, {reent}) + 0x38u) == 0u) {
        const u32 current = call(rt, ctx, 0x08B796C4u, {reent});
        call(rt, ctx, 0x08B78430u, {current});
    }
    const u32 mode = u16_at(rt, file + 0xCu);
    if ((mode & 0x100u) != 0u && (mode & 8u) != 0u) call(rt, ctx, 0x08B7807Cu, {file});
    const u32 seek = word(rt, file + 0x28u);
    if (seek == 0u) {
        put(rt, reent, 0x1Du);
        give(ctx, 0xFFFFFFFFu);
        return;
    }

    // Frees an ungetc buffer that is not the stream's own one; true when the allocator was called.
    const auto release_ungetc = [&](u32 base) -> bool {
        if (base == 0u) return false;
        if (base == file + 0x40u) {
            put(rt, file + 0x30u, 0u);
            return false;
        }
        const u32 current = call(rt, ctx, 0x08B796C4u);
        call(rt, ctx, 0x08B354A4u, {current, word(rt, file + 0x30u)});
        put(rt, file + 0x30u, 0u);
        return true;
    };
    // Flushes, seeks with the caller's offset and whence, and empties the read buffer.
    const auto flush_and_seek = [&]() -> u32 {
        if (call(rt, ctx, 0x08B7807Cu, {file}) != 0u) return 0xFFFFFFFFu;
        if (call(rt, ctx, seek, {word(rt, file + 0x1Cu), offset, whence}) == 0xFFFFFFFFu) return 0xFFFFFFFFu;
        release_ungetc(word(rt, file + 0x30u));
        const u32 flags = u16_at(rt, file + 0xCu);
        const u32 base = word(rt, file + 0x10u);
        put16(rt, file + 0xCu, flags & ~0x20u);
        put(rt, file, base);
        put(rt, file + 4u, 0u);
        return 0u;
    };

    u32 position = 0u;
    bool have_position = false;
    if (whence == 1u) {
        call(rt, ctx, 0x08B7807Cu, {file});
        u32 flags = u16_at(rt, file + 0xCu);
        if ((flags & 0x1000u) != 0u) {
            position = word(rt, file + 0x50u);
        } else {
            position = call(rt, ctx, seek, {word(rt, file + 0x1Cu), 0u, 1u});
            if (position == 0xFFFFFFFFu) {
                give(ctx, 0xFFFFFFFFu);
                return;
            }
            flags = u16_at(rt, file + 0xCu);
        }
        if ((flags & 4u) != 0u) {
            position -= word(rt, file + 4u);
            if (word(rt, file + 0x30u) != 0u) position -= word(rt, file + 0x3Cu);
        } else if ((flags & 8u) != 0u && word(rt, file) != 0u) {
            position += word(rt, file) - word(rt, file + 0x10u);
        }
        offset += position;
        whence = 0u;
        have_position = true;
    } else if (whence != 2u && whence != 0u) {
        put(rt, reent, 0x16u);
        give(ctx, 0xFFFFFFFFu);
        return;
    }

    if (word(rt, file + 0x10u) == 0u) call(rt, ctx, 0x08B797F0u, {file});
    u32 flags = u16_at(rt, file + 0xCu);
    if ((flags & 0x81Au) != 0u) {
        give(ctx, flush_and_seek());
        return;
    }
    if ((flags & 0x400u) == 0u) {
        // Only a regular file behind the default seek function can be optimized.
        bool regular = false;
        if (seek == 0x08B7B804u) {
            const s32 handle = s16_at(rt, file + 0xEu);
            if (handle >= 0) {
                const u32 failed = call(rt, ctx, 0x08B78EC8u, {reent, static_cast<u32>(handle), frame.at(0u)});
                flags = u16_at(rt, file + 0xCu);
                regular = failed == 0u && (word(rt, frame.at(4u)) & 0xF000u) == 0x8000u;
            }
        }
        if (!regular) {
            put16(rt, file + 0xCu, flags | 0x800u);
            give(ctx, flush_and_seek());
            return;
        }
        put(rt, file + 0x4Cu, 0x400u);
        flags |= 0x400u;
        put16(rt, file + 0xCu, flags);
    }

    u32 target = offset;
    if (whence != 0u) {
        const s32 handle = s16_at(rt, file + 0xEu);
        if (call(rt, ctx, 0x08B78EC8u, {reent, static_cast<u32>(handle), frame.at(0u)}) != 0u) {
            give(ctx, flush_and_seek());
            return;
        }
        const u32 size = word(rt, frame.at(0x10u));
        flags = u16_at(rt, file + 0xCu);
        target = offset + size;
    }

    if (!have_position) {
        if ((flags & 0x1000u) != 0u) {
            position = word(rt, file + 0x50u);
        } else {
            position = call(rt, ctx, seek, {word(rt, file + 0x1Cu), 0u, 1u});
            if (position == 0xFFFFFFFFu) {
                give(ctx, flush_and_seek());
                return;
            }
            flags = u16_at(rt, file + 0xCu);
        }
    }
    // The window of file positions the buffer covers: [window_start, window_start + window_size).
    const u32 unread = word(rt, file + 4u);
    const u32 ungetc = word(rt, file + 0x30u);
    if (!have_position) position -= unread;
    u32 window_start = 0u;
    u32 window_size = 0u;
    u32 base = 0u;
    if (ungetc != 0u) {
        const u32 saved_unread = word(rt, file + 0x3Cu);
        if (!have_position) position -= saved_unread;
        const u32 saved_end = word(rt, file + 0x38u);
        base = word(rt, file + 0x10u);
        const u32 span = saved_end - base;
        window_size = span + saved_unread;
        window_start = unread + position - span;
    } else {
        const u32 next = word(rt, file);
        base = word(rt, file + 0x10u);
        const u32 consumed = next - base;
        window_size = consumed + unread;
        window_start = position - consumed;
    }

    if ((flags & 0x2000u) == 0u && signed_of(target) >= signed_of(window_start) && target < window_size + window_start) {
        const u32 skip = target - window_start;
        put(rt, file, base + skip);
        put(rt, file + 4u, window_size - skip);
        if (release_ungetc(ungetc)) flags = u16_at(rt, file + 0xCu);
        put16(rt, file + 0xCu, flags & ~0x20u);
        give(ctx, 0u);
        return;
    }

    const u32 mask = 0u - word(rt, file + 0x4Cu);
    const u32 aligned = target & mask;
    give(ctx, mask);
    if (call(rt, ctx, seek, {word(rt, file + 0x1Cu), aligned, 0u}) == 0xFFFFFFFFu) {
        give(ctx, flush_and_seek());
        return;
    }
    const u32 start = word(rt, file + 0x10u);
    const u32 pushed = word(rt, file + 0x30u);
    put(rt, file + 4u, 0u);
    put(rt, file, start);
    release_ungetc(pushed);
    const u32 status = u16_at(rt, file + 0xCu);
    const u32 remaining = target - aligned;
    put16(rt, file + 0xCu, status & ~0x20u);
    if (remaining == 0u) {
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, 0x08B7B0CCu, {file}) != 0u) {
        give(ctx, flush_and_seek());
        return;
    }
    const u32 filled = word(rt, file + 4u);
    if (filled < remaining) {
        give(ctx, flush_and_seek());
        return;
    }
    const u32 next = word(rt, file);
    put(rt, file + 4u, filled - remaining);
    put(rt, file, next + remaining);
    give(ctx, 0u);
}

// getc on a {next byte, count left} stream: returns the next byte, or goes to 0x08B7B298 when the count runs out.
void func_08B79698(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 left = word(rt, stream + 4u) - 1u;
    put(rt, stream + 4u, left);
    if (signed_of(left) < 0) {
        give(ctx, left);
        tail_call(ctx, 0x08B7B298u, {stream});
        return;
    }
    const u32 next = word(rt, stream);
    const u32 value = u8_at(rt, next);
    put(rt, stream, next + 1u);
    give(ctx, value);
}

// memchr: (start, byte, count) returns the address of the first matching byte, or 0.
void func_08B79998(Runtime &rt, AllegrexContext &ctx) {
    const u32 start = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1) & 0xFFu;
    const u32 count = argument(ctx, 2);
    for (u32 i = 0u; i < count; ++i) {
        if (u8_at(rt, start + i) == wanted) {
            give(ctx, start + i);
            return;
        }
    }
    give(ctx, 0u);
}

// Removes the key at object+0x37C from the chain of 32-bucket tables at 0x08D72D1C, between 0x08C7A888 and 0x08C7A8A8 (lock and
// unlock by their shape). Returns the key, or -1 when no table holds it.
void func_08B7A0A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 key = word(rt, object + 0x37Cu);
    const u32 owner = call(rt, ctx, 0x08C7A888u, {object});
    const u32 offset = static_cast<u32>(signed_of(key) % 32) * 4u;
    u32 table = 0x08D72D1Cu;
    u32 entry = table + offset;
    while (true) {
        if (word(rt, entry + 0x84u) == key) {
            put(rt, entry + 0x84u, 0u);
            put(rt, entry + 4u, 0u);
            break;
        }
        table = word(rt, table);
        entry = offset + table;
        if (table == 0u) {
            key = 0xFFFFFFFFu;
            break;
        }
    }
    call(rt, ctx, 0x08C7A8A8u, {owner, entry, owner});
    give(ctx, key);
}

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

// Goes on to 0x08B7807C (flush) when both bits 0 and 3 of the halfword at stream+0xC are set; otherwise returns 0.
void func_08B7B0A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 bits = u16_at(rt, stream + 0xCu) & 9u;
    give(ctx, 0u);
    if (bits == 9u) tail_call(ctx, 0x08B7807Cu, {stream, 9u});
}

// strrchr: the last occurrence of the character in the string, found with repeated 0x08B7BA50 (strchr), or 0.
void func_08B7C9E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 character = argument(ctx, 1);
    if (character == 0u) {
        give(ctx, string);
        tail_call(ctx, 0x08B7BA50u, {string, character});
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    u32 position = string;
    u32 last = 0u;
    while (true) {
        give(ctx, position);
        const u32 found = call(rt, ctx, 0x08B7BA50u, {position, character});
        if (found == 0u) break;
        last = found;
        position = found + 1u;
    }
    give(ctx, last);
}

// strlcpy-like: (destination, source, room) copies up to `room` bytes, stopping after the terminator. Returns the source length
// (the bytes after the first one are counted even when they do not fit).
void func_08B7E820(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    u32 source = argument(ctx, 1);
    const u32 room = argument(ctx, 2);
    u32 length = 0u;
    u32 byte = u8_at(rt, source);
    if (room != 0u) {
        put8(rt, destination, byte);
        ++destination;
        ++source;
        while (byte != 0u) {
            ++length;
            byte = u8_at(rt, source);
            if (length == room) break;
            ++source;
            put8(rt, destination, byte);
            ++destination;
        }
        if (byte == 0u) {
            give(ctx, length);
            return;
        }
    }
    while (byte != 0u) {
        ++source;
        byte = u8_at(rt, source);
        ++length;
    }
    give(ctx, length);
}

// Calls 0x08B80668(a0, a1, scratch) with a stack buffer as the third argument.
void func_08B807B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B80668u, {first, second, frame.at(0u)});
}

// isspace-like: bit 3 of the character class table at 0x08C96BD9 for a character below 0x100, else 0.
void func_08B807D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 character = argument(ctx, 0);
    give(ctx, character < 0x100u ? u8_at(rt, 0x08C96BD9u + character) & 8u : 0u);
}

// Pushes the block in argument 1 onto the free list of its size class (block+4) in the arena's table at +0x4C.
void func_08B82318(Runtime &rt, AllegrexContext &ctx) {
    const u32 arena = argument(ctx, 0);
    const u32 block = argument(ctx, 1);
    if (block == 0u) return;
    const u32 size_class = word(rt, block + 4u);
    const u32 slot = word(rt, arena + 0x4Cu) + size_class * 4u;
    put(rt, block, word(rt, slot));
    put(rt, slot, block);
    give(ctx, slot);
}

} // namespace st_08B78808
} // namespace gt::game

GT_DECOMP(0x08B78808u, gt::game::st_08B78808::func_08B78808, gt::ReturnKind::Word);
GT_DECOMP(0x08B789A4u, gt::game::st_08B78808::func_08B789A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B79698u, gt::game::st_08B78808::func_08B79698, gt::ReturnKind::Word);
GT_DECOMP(0x08B79998u, gt::game::st_08B78808::func_08B79998, gt::ReturnKind::Word);
GT_DECOMP(0x08B7A0A8u, gt::game::st_08B78808::func_08B7A0A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B7AE14u, gt::game::st_08B78808::func_08B7AE14, gt::ReturnKind::Word);
GT_DECOMP(0x08B7B0A8u, gt::game::st_08B78808::func_08B7B0A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B7C9E4u, gt::game::st_08B78808::func_08B7C9E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B7E820u, gt::game::st_08B78808::func_08B7E820, gt::ReturnKind::Word);
GT_DECOMP(0x08B807B8u, gt::game::st_08B78808::func_08B807B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B807D4u, gt::game::st_08B78808::func_08B807D4, gt::ReturnKind::Word);
GT_DECOMP(0x08B82318u, gt::game::st_08B78808::func_08B82318, gt::ReturnKind::Word);
