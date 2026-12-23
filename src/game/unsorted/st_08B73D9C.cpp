// Structured rewrites of functions from 08B73D9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B73D9C {

using namespace gt::game::structured;

// Copies each non-null field of the holder's block table into the scene's (306 entries, sizes in the byte table 0x08D72BB4).
// a0 = scene, a1 = holder. Returns 0 if the scene's +0x74 is set, else **holder+0x74 - scene+0x4CC + holder+0x4E4.
void func_08B73D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 scene = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 sizes = 0x08D72BB4u;
    const u32 sizes_end = 0x08D72CE6u;
    if (word(rt, holder + 0x74u) == 0u) {
        const u32 kind = u8_at(rt, sizes + 0x1Du);
        const u32 value = word(rt, holder + 0x4CCu);
        if (kind != 4u) {
            give(ctx, 4u);
            call(rt, ctx, 0x08B77B04u, {value});
            return;
        }
        put(rt, frame.at(0u), value);
        put(rt, holder + 0x74u, frame.at(0u));
    }
    u32 target = scene;
    u32 source = holder;
    for (u32 size = sizes; size != sizes_end; ++size) {
        const u32 from = word(rt, source);
        const u32 to = word(rt, target);
        if (from != 0u && to != 0u && to != from) call(rt, ctx, guest::memcpy, {to, from, u8_at(rt, size)});
        target += 4u;
        source += 4u;
    }
    if (word(rt, scene + 0x74u) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 kind = u8_at(rt, sizes + 0x1Du);
    const u32 field = word(rt, holder + 0x74u);
    if (kind != 4u) {
        give(ctx, 4u);
        call(rt, ctx, 0x08B77B04u, {field});
        return;
    }
    const u32 offset = word(rt, field) - word(rt, scene + 0x4CCu);
    give(ctx, offset + word(rt, holder + 0x4E4u));
}

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8.
void func_08B7564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x9F0u);
    for (;;) {
        const u32 failed = call(rt, ctx, 0x08B7394Cu, {target, frame.at(0u)});
        const u32 current = word(rt, target + 0x4D0u);
        const u32 mode = current != word(rt, source + 0x10u) ? 0u : 4u;
        if (failed != 0u) {
            give(ctx, 2u);
            return;
        }
        const u32 callback = word(rt, frame.at(0x9B0u));
        give(ctx, callback);
        if (callback != 0u) {
            const u32 answer = call_pointer(rt, ctx, callback,
                                            {1u, mode | 2u, word(rt, source), word(rt, source + 4u), source, target});
            if (answer == 7u) return;
            give(ctx, 2u);
            if (answer != 8u) return;
        }
        if (mode != 0u) {
            call(rt, ctx, 0x08B77B04u, {target});
            return;
        }
        call(rt, ctx, 0x08B75204u, {target, frame.at(0u)});
    }
}

// Reads a format string (a0): needs 'z' at +9, skips the header, then walks the operators after the 'z'.
// 'P' follows a reference, 'L' skips a byte, 'R' returns the byte at the position; anything else returns 0.
void func_08B75F68(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 header = text + 9u;
    if (u8_at(rt, header) != 0x7Au) {
        give(ctx, 0u);
        return;
    }
    const u32 length = call(rt, ctx, guest::strlen, {header});
    u32 position = call(rt, ctx, 0x08B75D14u, {header + length + 1u, frame.at(4u)});
    position = call(rt, ctx, 0x08B75D48u, {position, frame.at(8u)});
    const u32 flag = u8_at(rt, text + 8u);
    u32 next = position + 1u;
    if (flag != 1u) next = call(rt, ctx, 0x08B75D14u, {position, frame.at(4u)});
    position = call(rt, ctx, 0x08B75D14u, {next, frame.at(4u)});
    u32 cursor = header + 1u;
    u32 operation = u8_at(rt, cursor);
    while (operation != 0x52u) {
        if (operation == 0x50u) {
            position = call(rt, ctx, 0x08B75DA0u, {u8_at(rt, position) & 0x7Fu, 0u, position + 1u, frame.at(0u)});
        } else if (operation == 0x4Cu) {
            position += 1u;
        } else {
            give(ctx, 0u);
            return;
        }
        cursor += 1u;
        operation = u8_at(rt, cursor);
    }
    give(ctx, u8_at(rt, position));
}

// Under a lock, unlinks the node for the key (a0) from one of two lists and returns it (0 for a null or empty key).
// In the second list a node with bit 0 of +0x10 matches through its object's first word, and that object is freed.
void func_08B76940(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (key == 0u || word(rt, key) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 lock_word = 0x08D72CECu;
    const u32 token = call(rt, ctx, 0x08C7A888u);
    u32 slot = 0x08D72CF8u;
    u32 node = word(rt, slot);
    put(rt, lock_word, token);
    while (node != 0u) {
        if (word(rt, node + 0xCu) == key) {
            const u32 next = word(rt, node + 0x14u);
            const u32 held = word(rt, lock_word);
            put(rt, slot, next);
            call(rt, ctx, 0x08C7A8A8u, {held});
            give(ctx, node);
            return;
        }
        slot = node + 0x14u;
        node = word(rt, node + 0x14u);
    }
    slot = 0x08D72CF4u;
    node = word(rt, slot);
    while (node != 0u) {
        if ((word(rt, node + 0x10u) & 1u) != 0u) {
            if (word(rt, word(rt, node + 0xCu)) == key) {
                put(rt, slot, word(rt, node + 0x14u));
                call(rt, ctx, guest::free, {word(rt, node + 0xCu)});
                call(rt, ctx, 0x08C7A8A8u, {word(rt, lock_word)});
                give(ctx, node);
                return;
            }
        } else if (word(rt, node + 0xCu) == key) {
            const u32 next = word(rt, node + 0x14u);
            const u32 held = word(rt, lock_word);
            put(rt, slot, next);
            call(rt, ctx, 0x08C7A8A8u, {held});
            give(ctx, node);
            return;
        }
        slot = node + 0x14u;
        node = word(rt, node + 0x14u);
    }
    call(rt, ctx, 0x08C7A8A8u, {token});
    const u32 replacement = call(rt, ctx, 0x08B77B04u);
    put(rt, slot, replacement);
    call(rt, ctx, guest::free, {word(rt, node + 0xCu)});
    call(rt, ctx, 0x08C7A8A8u, {word(rt, lock_word)});
    give(ctx, node);
}

// Releases the object held in the global 0x08D72D08 through 0x08C7A978 and clears the global.
void func_08B77A54(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = 0x08D72D08u;
    const u32 object = word(rt, holder);
    if (object == 0u) return;
    call(rt, ctx, 0x08C7A978u, {object});
    put(rt, holder, 0u);
}

// bsearch(key, base, count, size, compare): the matching element of the sorted array, or 0.
void func_08B77C14(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 size = argument(ctx, 3);
    const u32 compare = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    if (count != 0u && size != 0u) {
        u32 low = 0u;
        u32 high = count;
        while (low < high) {
            const u32 middle = (low + high) >> 1;
            const u32 element = base + size * middle;
            give(ctx, low + high);
            const s32 order = signed_of(call(rt, ctx, compare, {key, element}));
            if (order < 0) {
                high = middle;
            } else if (order > 0) {
                low = middle + 1u;
            } else {
                give(ctx, element);
                return;
            }
        }
    }
    give(ctx, 0u);
}

// Flushes the pending output of a stream (a0) through its write callback at +0x24; returns 0, or -1 with flag 0x40 set.
// A null stream tail-calls 0x08B794F4 to run this function over the streams of the global context.
void func_08B7807C(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        if (stream != 0u) {
            const u32 state = call(rt, ctx, 0x08B796C4u, {stream});
            if (word(rt, state + 0x38u) == 0u) {
                const u32 fresh = call(rt, ctx, 0x08B796C4u);
                call(rt, ctx, 0x08B78430u, {fresh});
            }
            const s32 flags = s16_at(rt, stream + 0xCu);
            u32 status = 0u;
            if ((flags & 8) != 0) {
                u32 data = word(rt, stream + 0x10u);
                if (data != 0u) {
                    s32 remaining = signed_of(word(rt, stream) - data);
                    put(rt, stream, data);
                    put(rt, stream + 8u, (flags & 3) == 0 ? word(rt, stream + 0x14u) : 0u);
                    while (remaining > 0) {
                        const u32 writer = word(rt, stream + 0x24u);
                        const u32 written = call_pointer(rt, ctx, writer,
                                                         {word(rt, stream + 0x1Cu), data, static_cast<u32>(remaining)});
                        remaining = signed_of(static_cast<u32>(remaining) - written);
                        data += written;
                        if (signed_of(written) <= 0) {
                            put16(rt, stream + 0xCu, u16_at(rt, stream + 0xCu) | 0x40u);
                            status = 0xFFFFFFFFu;
                            break;
                        }
                    }
                }
            }
            give(ctx, status);
            return;
        }
    }
    tail_call(ctx, 0x08B794F4u, {word(rt, 0x08CE0E60u), 0x08B7807Cu});
}

// Initializes the context (a0): its handler and counters, then registers the objects at +4, +8 and +0xC with 0x08B78360.
void func_08B78430(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 last_object;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x3Cu, 0x08B785A4u);
        const u32 first_object = word(rt, self + 4u);
        put(rt, self + 0x38u, 1u);
        put(rt, self + 0x260u, 3u);
        put(rt, self + 0x264u, self + 0x268u);
        put(rt, self + 0x25Cu, 0u);
        give(ctx, 3u);
        call(rt, ctx, 0x08B78360u, {first_object, 4u, 0u, self});
        call(rt, ctx, 0x08B78360u, {word(rt, self + 8u), 9u, 1u, self});
        last_object = word(rt, self + 0xCu);
    }
    tail_call(ctx, 0x08B78360u, {last_object, 0xAu, 2u, self});
}

// Takes a free 0x5C-byte record (halfword +0xC zero) from the chain of pools at context+0x25C, adding a pool if needed.
// a0 = where the error code goes; returns the reset record, or 0 with *a0 = 0xC.
void func_08B784B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 error = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 global = 0x08CE0E60u;
    u32 context = word(rt, global);
    if (word(rt, context + 0x38u) == 0u) {
        call(rt, ctx, 0x08B78430u, {context});
        context = word(rt, global);
    }
    u32 pool = context + 0x25Cu;
    for (;;) {
        const s32 last = signed_of(word(rt, pool + 4u) - 1u);
        const u32 records = word(rt, pool + 8u);
        if (last >= 0) {
            u32 record = records;
            for (s32 index = 0;; ++index) {
                if (s16_at(rt, record + 0xCu) == 0) {
                    put16(rt, record + 0xCu, 1u);
                    put16(rt, record + 0xEu, 0xFFFFFFFFu);
                    put(rt, record, 0u);
                    put(rt, record + 8u, 0u);
                    put(rt, record + 4u, 0u);
                    put(rt, record + 0x10u, 0u);
                    put(rt, record + 0x14u, 0u);
                    put(rt, record + 0x18u, 0u);
                    put(rt, record + 0x30u, 0u);
                    put(rt, record + 0x34u, 0u);
                    put(rt, record + 0x44u, 0u);
                    put(rt, record + 0x48u, 0u);
                    give(ctx, record);
                    return;
                }
                if (index == last) break;
                record += 0x5Cu;
            }
        }
        u32 next = word(rt, pool);
        if (next == 0u) {
            next = call(rt, ctx, 0x08B783B8u, {error, 4u});
            put(rt, pool, next);
            if (next == 0u) {
                put(rt, error, 0xCu);
                give(ctx, 0u);
                return;
            }
        }
        pool = next;
    }
}

// The current position of a stream (a1), corrected for what is buffered; a0 = where the error code goes.
// Returns -1 if the stream has no seek callback (error 0x1D) or the seek fails.
void func_08B78F3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 error = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 state = call(rt, ctx, 0x08B796C4u);
    if (word(rt, state + 0x38u) == 0u) {
        const u32 fresh = call(rt, ctx, 0x08B796C4u);
        call(rt, ctx, 0x08B78430u, {fresh});
    }
    if (word(rt, stream + 0x28u) == 0u) {
        put(rt, error, 0x1Du);
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08B7807Cu, {stream});
    u32 flags = u16_at(rt, stream + 0xCu);
    u32 position;
    if ((flags & 0x1000u) != 0u) {
        position = word(rt, stream + 0x50u);
    } else {
        const u32 handle = word(rt, stream + 0x1Cu);
        position = call_pointer(rt, ctx, word(rt, stream + 0x28u), {handle, 0u, 1u});
        if (position == 0xFFFFFFFFu) {
            give(ctx, position);
            return;
        }
        flags = u16_at(rt, stream + 0xCu);
    }
    if ((flags & 4u) != 0u) {
        const u32 unread = word(rt, stream + 4u);
        const u32 pushed_back = word(rt, stream + 0x30u);
        position -= unread;
        if (pushed_back != 0u) position -= word(rt, stream + 0x3Cu);
    } else if ((flags & 8u) != 0u) {
        const u32 cursor = word(rt, stream);
        if (cursor != 0u) position += cursor - word(rt, stream + 0x10u);
    }
    give(ctx, position);
}

// Looks up the current thread's record (key at +0x37C of $k0's object) in the 32-bucket table 0x08D72D1C and returns its
// +4 word; with no context or no record it reports through 0x08C7A960 and returns the global 0x08CE0E60.
void func_08B79E68(Runtime &rt, AllegrexContext &ctx) {
    const u32 kernel = argument(ctx, 22u);  // $k0
    GuestFrame frame(ctx, 0x10u);
    const u32 thread = kernel != 0u ? word(rt, kernel + 4u) : 0u;
    u32 message = 0x08CB5E9Cu;
    if (thread != 0u) {
        const u32 token = call(rt, ctx, 0x08C7A888u);
        const u32 key = word(rt, thread + 0x37Cu);
        const u32 offset = static_cast<u32>(signed_of(key) % 32) * 4u;
        u32 chain = 0x08D72D1Cu;
        do {
            const u32 entry = chain + offset;
            if (word(rt, entry + 0x84u) == key) {
                const u32 record = word(rt, entry + 4u);
                call(rt, ctx, 0x08C7A8A8u, {token});
                give(ctx, record);
                return;
            }
            chain = word(rt, chain);
        } while (chain != 0u);
        call(rt, ctx, 0x08C7A8A8u, {token});
        message = 0x08CB5EBCu;
    }
    call(rt, ctx, 0x08C7A960u, {message, 0x08C96E90u});
    give(ctx, word(rt, 0x08CE0E60u));
}

// Constructs the context object at a0: links, cleared fields, the random generator seed at +0xB0 and a zeroed block at +0x268.
void func_08B7A13C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 8u, self + 0x2C4u);
    put(rt, self + 0xCu, self + 0x320u);
    put(rt, self, 0u);
    put(rt, self + 4u, self + 0x268u);
    put(rt, self + 0x10u, 0u);
    for (u32 index = 0u; index < 0x19u; ++index) put8(rt, self + 0x14u + index, 0u);
    put(rt, self + 0x34u, 0x08CB5EE0u);
    put(rt, self + 0x30u, 0u);
    for (u32 offset = 0x38u; offset <= 0x5Cu; offset += 4u) put(rt, self + offset, 0u);
    put8(rt, self + 0x60u, 0u);
    for (u32 index = 0u; index < 0x24u; ++index) put8(rt, self + 0x7Cu + index, 0u);
    put(rt, self + 0xA8u, 1u);
    put(rt, self + 0xACu, 0u);
    put16(rt, self + 0xB0u, 0x330Eu);
    put16(rt, self + 0xB2u, 0xABCDu);
    put16(rt, self + 0xB4u, 0x1234u);
    put16(rt, self + 0xB6u, 0xE66Du);
    put16(rt, self + 0xB8u, 0xDEECu);
    put16(rt, self + 0xBAu, 5u);
    put16(rt, self + 0xBCu, 0xBu);
    put(rt, self + 0xA0u, 0u);
    for (u32 offset = 0xC0u; offset <= 0xD4u; offset += 4u) put(rt, self + offset, 0u);
    for (u32 offset = 0xFCu; offset <= 0x120u; offset += 4u) put(rt, self + offset, 0u);
    put8(rt, self + 0xD8u, 0u);
    put8(rt, self + 0xE0u, 0u);
    put(rt, self + 0xF8u, 0u);
    for (u32 offset = 0x148u; offset <= 0x154u; offset += 4u) put(rt, self + offset, 0u);
    put(rt, self + 0x254u, 0u);
    put(rt, self + 0x1D4u, 0u);
    for (u32 offset = 0x258u; offset <= 0x264u; offset += 4u) put(rt, self + offset, 0u);
    call(rt, ctx, guest::memset, {self + 0x268u, 0u, 0x114u});
    put(rt, self + 0x37Cu, 0u);
}

} // namespace st_08B73D9C
} // namespace gt::game

GT_DECOMP(0x08B73D9Cu, gt::game::st_08B73D9C::func_08B73D9C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7564Cu, gt::game::st_08B73D9C::func_08B7564C, gt::ReturnKind::Word);
GT_DECOMP(0x08B75F68u, gt::game::st_08B73D9C::func_08B75F68, gt::ReturnKind::Word);
GT_DECOMP(0x08B76940u, gt::game::st_08B73D9C::func_08B76940, gt::ReturnKind::Word);
GT_DECOMP(0x08B77A54u, gt::game::st_08B73D9C::func_08B77A54, gt::ReturnKind::Word);
GT_DECOMP(0x08B77C14u, gt::game::st_08B73D9C::func_08B77C14, gt::ReturnKind::Word);
GT_DECOMP(0x08B7807Cu, gt::game::st_08B73D9C::func_08B7807C, gt::ReturnKind::Word);
GT_DECOMP(0x08B78430u, gt::game::st_08B73D9C::func_08B78430, gt::ReturnKind::Word);
GT_DECOMP(0x08B784B0u, gt::game::st_08B73D9C::func_08B784B0, gt::ReturnKind::Word);
GT_DECOMP(0x08B78F3Cu, gt::game::st_08B73D9C::func_08B78F3C, gt::ReturnKind::Word);
GT_DECOMP(0x08B79E68u, gt::game::st_08B73D9C::func_08B79E68, gt::ReturnKind::Word);
GT_DECOMP(0x08B7A13Cu, gt::game::st_08B73D9C::func_08B7A13C, gt::ReturnKind::Word);
