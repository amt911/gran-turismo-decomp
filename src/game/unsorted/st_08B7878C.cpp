// Structured rewrites of functions from 08B7878C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7878C {

using namespace gt::game::structured;

namespace {

// Puts `byte` into the stream (cursor at +0, room at +8, limit at +0x18). With no room left 0x08B80324 takes over, when the
// room is under the limit or when the byte stored is a newline. v0 is the byte as stored.
static void put_byte_428(Runtime &rt, AllegrexContext &ctx) {
    const u32 byte = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    const u32 room = word(rt, stream + 8u) - 1u;
    put(rt, stream + 8u, room);
    if (signed_of(room) >= 0) {
        put8(rt, word(rt, stream), byte);
        const u32 cursor = word(rt, stream);
        const u32 stored = u8_at(rt, cursor);
        put(rt, stream, cursor + 1u);
        give(ctx, stored);
        return;
    }
    if (signed_of(room) < s32_at(rt, stream + 0x18u)) {
        give(ctx, 1u);
        tail_call(ctx, 0x08B80324u, {byte, stream});
        return;
    }
    put8(rt, word(rt, stream), byte);
    const u32 cursor = word(rt, stream);
    const u32 stored = u8_at(rt, cursor);
    if (stored == 0xAu) {
        give(ctx, 0xAu);
        tail_call(ctx, 0x08B80324u, {0xAu, stream});
        return;
    }
    give(ctx, stored);
    put(rt, stream, cursor + 1u);
}

} // namespace

// Puts the byte argument 0 into the stream argument 1, handing over to 0x08B80324 when the buffer has to be dealt with.
void func_08B7878C(Runtime &rt, AllegrexContext &ctx) {
    put_byte_428(rt, ctx);
}

// Reads `count` blocks of `block` bytes from the stream (cursor at +0, bytes available at +4) into `destination`, refilling
// with 0x08B7B0CC. Returns `count`, or the whole blocks copied when the refill fails.
void func_08B78850(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 block = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 stream = argument(ctx, 3);
    const u32 total = count * block;
    GuestFrame frame(ctx, 0x20u);
    if (total == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 available = word(rt, stream + 4u);
    if (signed_of(available) < 0) {
        available = 0u;
        put(rt, stream + 4u, 0u);
    }
    u32 remaining = total;
    while (available < remaining) {
        remaining -= available;
        call(rt, ctx, guest::memcpy, {destination, word(rt, stream), available});
        destination += available;
        put(rt, stream, word(rt, stream) + available);
        if (call(rt, ctx, 0x08B7B0CCu, {stream}) != 0u) {
            give(ctx, (total - remaining) / block);
            return;
        }
        available = word(rt, stream + 4u);
    }
    call(rt, ctx, guest::memcpy, {destination, word(rt, stream), remaining});
    const u32 left = word(rt, stream + 4u);
    const u32 cursor = word(rt, stream);
    put(rt, stream, cursor + remaining);
    put(rt, stream + 4u, left - remaining);
    give(ctx, count);
}

// Tail-calls 0x08B78F3C with the record 0x08B796C4 returns and argument 0.
void func_08B79048(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 reent;
    {
        GuestFrame frame(ctx, 0x10u);
        reent = call(rt, ctx, 0x08B796C4u);
    }
    tail_call(ctx, 0x08B78F3Cu, {reent, object});
}

// Puts the byte argument 0 into the stream argument 1, handing over to 0x08B80324 when the buffer has to be dealt with.
void func_08B7A340(Runtime &rt, AllegrexContext &ctx) {
    put_byte_428(rt, ctx);
}

// Follows the chain of words starting at argument 1, recursing first, then tail-calls 0x08B354A4 on (argument 0, node).
void func_08B7ADCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 next = word(rt, node);
        give(ctx, next);
        if (next != 0u) call(rt, ctx, 0x08B7ADCCu, {object, next});
    }
    tail_call(ctx, 0x08B354A4u, {object, node});
}

// Builds a string record on the stack (text, length, callback 0x08B7B5D0, the variable arguments a3 and t0-t3) and passes it
// with arguments 0 and 2 to 0x08B7F220.
void func_08B7B660(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 format = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    for (u32 i = 0u; i < 5u; ++i) put(rt, frame.at(0x7Cu + i * 4u), argument(ctx, 3u + i));
    put(rt, frame.at(4u), text);
    put(rt, frame.at(0x14u), text);
    put16(rt, frame.at(0x10u), 4u);
    const u32 length = call(rt, ctx, guest::strlen, {text});
    put(rt, frame.at(0x18u), length);
    put(rt, frame.at(0x24u), 0x08B7B5D0u);
    put(rt, frame.at(8u), length);
    put(rt, frame.at(0x34u), 0u);
    put(rt, frame.at(0x48u), 0u);
    put(rt, frame.at(0u), frame.at(0x7Cu));
    call(rt, ctx, 0x08B7F220u, {target, frame.at(4u), format, frame.at(0x7Cu), frame.at(0x7Cu)});
}

// Calls 0x08B807FC on the stream's descriptor (+0xE) with arguments 1 and 2. A result other than -1 is kept at +0x50 and sets
// flag bit 12 of +0xC; -1 clears it. Returns the result.
void func_08B7B804(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 reent = call(rt, ctx, 0x08B796C4u);
    const u32 result = call(rt, ctx, 0x08B807FCu,
                            {reent, static_cast<u32>(s16_at(rt, stream + 0xEu)), buffer, size});
    const u32 flags = u16_at(rt, stream + 0xCu);
    if (result != 0xFFFFFFFFu) {
        put(rt, stream + 0x50u, result);
        put16(rt, stream + 0xCu, flags | 0x1000u);
    } else {
        put16(rt, stream + 0xCu, flags & ~0x1000u);
    }
    give(ctx, result);
}

// Tail-calls 0x08B805F8 with the record 0x08B796C4 returns and the stream's descriptor (+0xE).
void func_08B7B898(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    u32 reent;
    u32 descriptor;
    {
        GuestFrame frame(ctx, 0x10u);
        reent = call(rt, ctx, 0x08B796C4u);
        descriptor = static_cast<u32>(s16_at(rt, stream + 0xEu));
    }
    tail_call(ctx, 0x08B805F8u, {reent, descriptor});
}

// Tail-calls 0x08B7BC20 (string duplication) with the record 0x08B796C4 returns and argument 0.
void func_08B7BBF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    u32 reent;
    {
        GuestFrame frame(ctx, 0x10u);
        reent = call(rt, ctx, 0x08B796C4u);
    }
    tail_call(ctx, 0x08B7BC20u, {reent, text});
}

// `ungetc(character, stream)`: steps the read pointer (+0) back over the byte, using the push-back buffer (+0x30) or the
// record's own small one (+0x40). Returns the byte, or -1 when the stream cannot take it.
void func_08B7EF8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 character = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0xFFFFFFFFu);
    if (character == 0xFFFFFFFFu) return;
    const u32 reent = call(rt, ctx, 0x08B796C4u);
    if (word(rt, reent + 0x38u) == 0u) {
        const u32 current = call(rt, ctx, 0x08B796C4u);
        call(rt, ctx, 0x08B78430u, {current});
    }
    u32 flags = static_cast<u32>(s16_at(rt, stream + 0xCu)) & ~0x20u;
    put16(rt, stream + 0xCu, flags);
    if ((flags & 4u) == 0u) {
        if ((flags & 0x10u) == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        if ((flags & 8u) != 0u) {
            if (call(rt, ctx, 0x08B7807Cu, {stream}) != 0u) {
                give(ctx, 0xFFFFFFFFu);
                return;
            }
            const u32 current = u16_at(rt, stream + 0xCu);
            put(rt, stream + 8u, 0u);
            flags = current & ~8u;
            put16(rt, stream + 0xCu, flags);
            put(rt, stream + 0x18u, 0u);
        }
        put16(rt, stream + 0xCu, flags | 4u);
    }
    const u32 byte = character & 0xFFu;
    if (word(rt, stream + 0x30u) != 0u) {
        if (s32_at(rt, stream + 4u) >= s32_at(rt, stream + 0x34u) && call(rt, ctx, 0x08B7EE5Cu, {stream}) != 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        const u32 cursor = word(rt, stream);
        put(rt, stream, cursor - 1u);
        put8(rt, cursor - 1u, byte);
        put(rt, stream + 4u, word(rt, stream + 4u) + 1u);
        give(ctx, byte);
        return;
    }
    const u32 base = word(rt, stream + 0x10u);
    const u32 cursor = word(rt, stream);
    if (base != 0u && base < cursor && u8_at(rt, cursor - 1u) == byte) {
        const u32 count = word(rt, stream + 4u);
        put(rt, stream, cursor - 1u);
        put(rt, stream + 4u, count + 1u);
        give(ctx, byte);
        return;
    }
    const u32 count = word(rt, stream + 4u);
    put(rt, stream + 4u, 1u);
    put(rt, stream + 0x34u, 3u);
    put(rt, stream + 0x3Cu, count);
    put(rt, stream + 0x38u, cursor);
    put(rt, stream + 0x30u, stream + 0x40u);
    put(rt, stream, stream + 0x42u);
    put8(rt, stream + 0x42u, byte);
    give(ctx, byte);
}

// Writes the byte argument 0 to the stream argument 1, flushing with 0x08B7807C when the buffer (start +0x10, size +0x14) is
// full, or on a newline of a line-buffered stream (flag 1 of +0xC). Returns the byte, or -1.
void func_08B80324(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 reent = call(rt, ctx, 0x08B796C4u);
    if (word(rt, reent + 0x38u) == 0u) {
        const u32 current = call(rt, ctx, 0x08B796C4u);
        call(rt, ctx, 0x08B78430u, {current});
    }
    const u32 flags = u16_at(rt, stream + 0xCu);
    put(rt, stream + 8u, word(rt, stream + 0x18u));
    u32 base = 0u;
    if ((flags & 8u) != 0u) base = word(rt, stream + 0x10u);
    if (base == 0u) {
        if (call(rt, ctx, 0x08B804B0u, {stream}) != 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        base = word(rt, stream + 0x10u);
    }
    u32 cursor = word(rt, stream);
    const u32 byte = value & 0xFFu;
    const u32 pending = cursor - base;
    u32 used = pending + 1u;
    if (signed_of(pending) >= s32_at(rt, stream + 0x14u)) {
        if (call(rt, ctx, 0x08B7807Cu, {stream}) != 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        used = 1u;
        cursor = word(rt, stream);
    }
    put(rt, stream + 8u, word(rt, stream + 8u) - 1u);
    put8(rt, cursor, byte);
    const u32 size = word(rt, stream + 0x14u);
    put(rt, stream, cursor + 1u);
    if (size == used || ((u16_at(rt, stream + 0xCu) & 1u) != 0u && byte == 0xAu)) {
        if (call(rt, ctx, 0x08B7807Cu, {stream}) != 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    give(ctx, byte);
}

// Gets the record 0x08B82260 returns for (argument 0, 1), sets its +0x10 to 1 and its +0x14 to argument 1. Returns it.
void func_08B815FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08B82260u, {object, 1u});
    put(rt, record + 0x10u, 1u);
    put(rt, record + 0x14u, value);
}

} // namespace st_08B7878C
} // namespace gt::game

GT_DECOMP(0x08B7878Cu, gt::game::st_08B7878C::func_08B7878C, gt::ReturnKind::Word);
GT_DECOMP(0x08B78850u, gt::game::st_08B7878C::func_08B78850, gt::ReturnKind::Word);
GT_DECOMP(0x08B79048u, gt::game::st_08B7878C::func_08B79048, gt::ReturnKind::Word);
GT_DECOMP(0x08B7A340u, gt::game::st_08B7878C::func_08B7A340, gt::ReturnKind::Word);
GT_DECOMP(0x08B7ADCCu, gt::game::st_08B7878C::func_08B7ADCC, gt::ReturnKind::Word);
GT_DECOMP(0x08B7B660u, gt::game::st_08B7878C::func_08B7B660, gt::ReturnKind::Word);
GT_DECOMP(0x08B7B804u, gt::game::st_08B7878C::func_08B7B804, gt::ReturnKind::Word);
GT_DECOMP(0x08B7B898u, gt::game::st_08B7878C::func_08B7B898, gt::ReturnKind::Word);
GT_DECOMP(0x08B7BBF4u, gt::game::st_08B7878C::func_08B7BBF4, gt::ReturnKind::Word);
GT_DECOMP(0x08B7EF8Cu, gt::game::st_08B7878C::func_08B7EF8C, gt::ReturnKind::Word);
GT_DECOMP(0x08B80324u, gt::game::st_08B7878C::func_08B80324, gt::ReturnKind::Word);
GT_DECOMP(0x08B815FCu, gt::game::st_08B7878C::func_08B815FC, gt::ReturnKind::Word);
