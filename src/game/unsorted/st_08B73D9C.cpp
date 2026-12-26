// Structured rewrites of functions from 08B73D9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B73D9C {

using namespace gt::game::structured;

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

} // namespace st_08B73D9C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B73D9C;

// Reads a format string (a0): needs 'z' at +9, skips the header, then walks the operators after the 'z'.
// 'P' follows a reference, 'L' skips a byte, 'R' returns the byte at the position; anything else returns 0.
GT_FUNCTION(0x08B75F68u, func_08B75F68, Word, (Game &game, u32 text)) {
    Frame frame(game, 0x20u);
    const u32 header = text + 9u;
    if (u8_at(game, header) != 0x7Au) {
        return 0u;
    }
    const u32 length = gt_libc_strlen(game, header);
    u32 position = func_08B75D14(game, header + length + 1u, frame.at(4u));
    position = func_08B75D48(game, position, frame.at(8u));
    const u32 flag = u8_at(game, text + 8u);
    u32 next = position + 1u;
    if (flag != 1u) next = func_08B75D14(game, position, frame.at(4u));
    position = func_08B75D14(game, next, frame.at(4u));
    u32 cursor = header + 1u;
    u32 operation = u8_at(game, cursor);
    while (operation != 0x52u) {
        if (operation == 0x50u) {
            position = func_08B75DA0(game, u8_at(game, position) & 0x7Fu, 0u, position + 1u, frame.at(0u));
        } else if (operation == 0x4Cu) {
            position += 1u;
        } else {
            return 0u;
        }
        cursor += 1u;
        operation = u8_at(game, cursor);
    }
    return u8_at(game, position);
}

// Under a lock, unlinks the node for the key (a0) from one of two lists and returns it (0 for a null or empty key).
// In the second list a node with bit 0 of +0x10 matches through its object's first word, and that object is freed.
GT_FUNCTION(0x08B76940u, func_08B76940, Word, (Game &game, u32 key)) {
    Frame frame(game, 0x10u);
    if (key == 0u || word(game, key) == 0u) {
        return 0u;
    }
    const u32 lock_word = 0x08D72CECu;
    const u32 token = call_address(game, 0x08C7A888u, {key}).v0;
    u32 slot = 0x08D72CF8u;
    u32 node = word(game, slot);
    put(game, lock_word, token);
    while (node != 0u) {
        if (word(game, node + 0xCu) == key) {
            const u32 next = word(game, node + 0x14u);
            const u32 held = word(game, lock_word);
            put(game, slot, next);
            call_address(game, 0x08C7A8A8u, {held});
            return node;
        }
        slot = node + 0x14u;
        node = word(game, node + 0x14u);
    }
    slot = 0x08D72CF4u;
    node = word(game, slot);
    while (node != 0u) {
        if ((word(game, node + 0x10u) & 1u) != 0u) {
            if (word(game, word(game, node + 0xCu)) == key) {
                put(game, slot, word(game, node + 0x14u));
                gt_libc_free(game, word(game, node + 0xCu));
                call_address(game, 0x08C7A8A8u, {word(game, lock_word)});
                return node;
            }
        } else if (word(game, node + 0xCu) == key) {
            const u32 next = word(game, node + 0x14u);
            const u32 held = word(game, lock_word);
            put(game, slot, next);
            call_address(game, 0x08C7A8A8u, {held});
            return node;
        }
        slot = node + 0x14u;
        node = word(game, node + 0x14u);
    }
    call_address(game, 0x08C7A8A8u, {token});
    const u32 replacement = static_cast<u32>(func_08B77B04(game));
    put(game, slot, replacement);
    gt_libc_free(game, word(game, node + 0xCu));
    call_address(game, 0x08C7A8A8u, {word(game, lock_word)});
    return node;
}

// Releases the object held in the global 0x08D72D08 through 0x08C7A978 and clears the global.
GT_FUNCTION(0x08B77A54u, func_08B77A54, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 holder = 0x08D72D08u;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, 0x08C7A978u, {object});
    put(game, holder, 0u);
}

// bsearch(key, base, count, size, compare): the matching element of the sorted array, or 0.
GT_FUNCTION(0x08B77C14u, gt_libc_bsearch, Word, (Game &game, u32 key, u32 base, u32 count, u32 size, u32 compare)) {
    Frame frame(game, 0x30u);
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
GT_FUNCTION(0x08B7807Cu, func_08B7807C, Word, (Game &game, u32 stream)) {
    {
        Frame frame(game, 0x10u);
        if (stream != 0u) {
            const u32 state = func_08B796C4(game);
            if (word(game, state + 0x38u) == 0u) {
                const u32 fresh = func_08B796C4(game);
                func_08B78430(game, fresh);
            }
            const s32 flags = s16_at(game, stream + 0xCu);
            u32 status = 0u;
            if ((flags & 8) != 0) {
                u32 data = word(game, stream + 0x10u);
                if (data != 0u) {
                    s32 remaining = signed_of(word(game, stream) - data);
                    put(game, stream, data);
                    put(game, stream + 8u, (flags & 3) == 0 ? word(game, stream + 0x14u) : 0u);
                    while (remaining > 0) {
                        const u32 writer = word(game, stream + 0x24u);
                        const u32 written = call_pointer(game, writer, {word(game, stream + 0x1Cu), data, static_cast<u32>(remaining)}).v0;
                        remaining = signed_of(static_cast<u32>(remaining) - written);
                        data += written;
                        if (signed_of(written) <= 0) {
                            put16(game, stream + 0xCu, u16_at(game, stream + 0xCu) | 0x40u);
                            status = 0xFFFFFFFFu;
                            break;
                        }
                    }
                }
            }
            return status;
        }
    }
    return func_08B794F4(game, word(game, 0x08CE0E60u), 0x08B7807Cu);
}

// Initializes the context (a0): its handler and counters, then registers the objects at +4, +8 and +0xC with 0x08B78360.
GT_FUNCTION(0x08B78430u, func_08B78430, Void, (Game &game, u32 self)) {
    u32 last_object;
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x3Cu, 0x08B785A4u);
        const u32 first_object = word(game, self + 4u);
        put(game, self + 0x38u, 1u);
        put(game, self + 0x260u, 3u);
        put(game, self + 0x264u, self + 0x268u);
        put(game, self + 0x25Cu, 0u);
        func_08B78360(game, first_object, 4u, 0u);
        func_08B78360(game, word(game, self + 8u), 9u, 1u);
        last_object = word(game, self + 0xCu);
    }
    func_08B78360(game, last_object, 0xAu, 2u);
}

// Takes a free 0x5C-byte record (halfword +0xC zero) from the chain of pools at context+0x25C, adding a pool if needed.
// a0 = where the error code goes; returns the reset record, or 0 with *a0 = 0xC.
GT_FUNCTION(0x08B784B0u, func_08B784B0, Word, (Game &game, u32 error)) {
    Frame frame(game, 0x10u);
    const u32 global = 0x08CE0E60u;
    u32 context = word(game, global);
    if (word(game, context + 0x38u) == 0u) {
        func_08B78430(game, context);
        context = word(game, global);
    }
    u32 pool = context + 0x25Cu;
    for (;;) {
        const s32 last = signed_of(word(game, pool + 4u) - 1u);
        const u32 records = word(game, pool + 8u);
        if (last >= 0) {
            u32 record = records;
            for (s32 index = 0;; ++index) {
                if (s16_at(game, record + 0xCu) == 0) {
                    put16(game, record + 0xCu, 1u);
                    put16(game, record + 0xEu, 0xFFFFFFFFu);
                    put(game, record, 0u);
                    put(game, record + 8u, 0u);
                    put(game, record + 4u, 0u);
                    put(game, record + 0x10u, 0u);
                    put(game, record + 0x14u, 0u);
                    put(game, record + 0x18u, 0u);
                    put(game, record + 0x30u, 0u);
                    put(game, record + 0x34u, 0u);
                    put(game, record + 0x44u, 0u);
                    put(game, record + 0x48u, 0u);
                    return record;
                }
                if (index == last) break;
                record += 0x5Cu;
            }
        }
        u32 next = word(game, pool);
        if (next == 0u) {
            next = func_08B783B8(game, error, 4u);
            put(game, pool, next);
            if (next == 0u) {
                put(game, error, 0xCu);
                return 0u;
            }
        }
        pool = next;
    }
}

// The current position of a stream (a1), corrected for what is buffered; a0 = where the error code goes.
// Returns -1 if the stream has no seek callback (error 0x1D) or the seek fails.
GT_FUNCTION(0x08B78F3Cu, func_08B78F3C, Word, (Game &game, u32 error, u32 stream)) {
    Frame frame(game, 0x10u);
    const u32 state = func_08B796C4(game);
    if (word(game, state + 0x38u) == 0u) {
        const u32 fresh = func_08B796C4(game);
        func_08B78430(game, fresh);
    }
    if (word(game, stream + 0x28u) == 0u) {
        put(game, error, 0x1Du);
        return 0xFFFFFFFFu;
    }
    func_08B7807C(game, stream);
    u32 flags = u16_at(game, stream + 0xCu);
    u32 position;
    if ((flags & 0x1000u) != 0u) {
        position = word(game, stream + 0x50u);
    } else {
        const u32 handle = word(game, stream + 0x1Cu);
        position = call_pointer(game, word(game, stream + 0x28u), {handle, 0u, 1u}).v0;
        if (position == 0xFFFFFFFFu) {
            return position;
        }
        flags = u16_at(game, stream + 0xCu);
    }
    if ((flags & 4u) != 0u) {
        const u32 unread = word(game, stream + 4u);
        const u32 pushed_back = word(game, stream + 0x30u);
        position -= unread;
        if (pushed_back != 0u) position -= word(game, stream + 0x3Cu);
    } else if ((flags & 8u) != 0u) {
        const u32 cursor = word(game, stream);
        if (cursor != 0u) position += cursor - word(game, stream + 0x10u);
    }
    return position;
}

// Constructs the context object at a0: links, cleared fields, the random generator seed at +0xB0 and a zeroed block at +0x268.
GT_FUNCTION(0x08B7A13Cu, func_08B7A13C, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, self + 8u, self + 0x2C4u);
    put(game, self + 0xCu, self + 0x320u);
    put(game, self, 0u);
    put(game, self + 4u, self + 0x268u);
    put(game, self + 0x10u, 0u);
    for (u32 index = 0u; index < 0x19u; ++index) put8(game, self + 0x14u + index, 0u);
    put(game, self + 0x34u, 0x08CB5EE0u);
    put(game, self + 0x30u, 0u);
    for (u32 offset = 0x38u; offset <= 0x5Cu; offset += 4u) put(game, self + offset, 0u);
    put8(game, self + 0x60u, 0u);
    for (u32 index = 0u; index < 0x24u; ++index) put8(game, self + 0x7Cu + index, 0u);
    put(game, self + 0xA8u, 1u);
    put(game, self + 0xACu, 0u);
    put16(game, self + 0xB0u, 0x330Eu);
    put16(game, self + 0xB2u, 0xABCDu);
    put16(game, self + 0xB4u, 0x1234u);
    put16(game, self + 0xB6u, 0xE66Du);
    put16(game, self + 0xB8u, 0xDEECu);
    put16(game, self + 0xBAu, 5u);
    put16(game, self + 0xBCu, 0xBu);
    put(game, self + 0xA0u, 0u);
    for (u32 offset = 0xC0u; offset <= 0xD4u; offset += 4u) put(game, self + offset, 0u);
    for (u32 offset = 0xFCu; offset <= 0x120u; offset += 4u) put(game, self + offset, 0u);
    put8(game, self + 0xD8u, 0u);
    put8(game, self + 0xE0u, 0u);
    put(game, self + 0xF8u, 0u);
    for (u32 offset = 0x148u; offset <= 0x154u; offset += 4u) put(game, self + offset, 0u);
    put(game, self + 0x254u, 0u);
    put(game, self + 0x1D4u, 0u);
    for (u32 offset = 0x258u; offset <= 0x264u; offset += 4u) put(game, self + offset, 0u);
    result = gt_libc_memset(game, self + 0x268u, 0u, 0x114u);
    put(game, self + 0x37Cu, 0u);
    return result;
}

} // namespace gt::game

GT_DECOMP(0x08B79E68u, gt::game::st_08B73D9C::func_08B79E68, gt::ReturnKind::Word);
