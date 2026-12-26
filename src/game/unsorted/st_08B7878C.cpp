// Structured rewrites of functions from 08B7878C on, in address order (each was a register-style body before; same address, same behaviour).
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
        return func_08B80324(game, byte, stream);
    }
    put8(game, word(game, stream), byte);
    const u32 cursor = word(game, stream);
    const u32 stored = u8_at(game, cursor);
    if (stored == 0xAu) {
        return func_08B80324(game, 0xAu, stream);
    }
    result = stored;
    put(game, stream, cursor + 1u);
    return result;
}

// Puts the byte argument 0 into the stream argument 1, handing over to 0x08B80324 when the buffer has to be dealt with.
GT_FUNCTION(0x08B7878Cu, func_08B7878C, Void, (Game &game, u32 byte, u32 stream)) {
    put_byte_428(game, byte, stream);
}

// Reads `count` blocks of `block` bytes from the stream (cursor at +0, bytes available at +4) into `destination`, refilling
// with 0x08B7B0CC. Returns `count`, or the whole blocks copied when the refill fails.
GT_FUNCTION(0x08B78850u, func_08B78850, Word, (Game &game, u32 destination, u32 block, u32 count, u32 stream)) {
    const u32 total = count * block;
    Frame frame(game, 0x20u);
    if (total == 0u) {
        return 0u;
    }
    u32 available = word(game, stream + 4u);
    if (signed_of(available) < 0) {
        available = 0u;
        put(game, stream + 4u, 0u);
    }
    u32 remaining = total;
    while (available < remaining) {
        remaining -= available;
        gt_libc_memcpy(game, destination, word(game, stream), available);
        destination += available;
        put(game, stream, word(game, stream) + available);
        if (func_08B7B0CC(game, stream) != 0u) {
            return (total - remaining) / block;
        }
        available = word(game, stream + 4u);
    }
    gt_libc_memcpy(game, destination, word(game, stream), remaining);
    const u32 left = word(game, stream + 4u);
    const u32 cursor = word(game, stream);
    put(game, stream, cursor + remaining);
    put(game, stream + 4u, left - remaining);
    return count;
}

// Tail-calls 0x08B78F3C with the record 0x08B796C4 returns and argument 0.
GT_FUNCTION(0x08B79048u, func_08B79048, Word, (Game &game, u32 object)) {
    u32 reent;
    {
        Frame frame(game, 0x10u);
        reent = func_08B796C4(game);
    }
    return func_08B78F3C(game, reent, object);
}

// Puts the byte argument 0 into the stream argument 1, handing over to 0x08B80324 when the buffer has to be dealt with.
GT_FUNCTION(0x08B7A340u, func_08B7A340, Word, (Game &game, u32 byte, u32 stream)) {
    return put_byte_428(game, byte, stream);
}

// Follows the chain of words starting at argument 1, recursing first, then tail-calls 0x08B354A4 on (argument 0, node).
GT_FUNCTION(0x08B7ADCCu, func_08B7ADCC, Void, (Game &game, u32 object, u32 node)) {
    {
        Frame frame(game, 0x10u);
        const u32 next = word(game, node);
        if (next != 0u) func_08B7ADCC(game, object, next);
    }
    func_08B354A4(game, object, node);
}

// Calls 0x08B807FC on the stream's descriptor (+0xE) with arguments 1 and 2. A result other than -1 is kept at +0x50 and sets
// flag bit 12 of +0xC; -1 clears it. Returns the result.
GT_FUNCTION(0x08B7B804u, func_08B7B804, Word, (Game &game, u32 stream, u32 buffer, u32 size)) {
    Frame frame(game, 0x10u);
    const u32 reent = func_08B796C4(game);
    const u32 result = func_08B807FC(game, reent, static_cast<u32>(s16_at(game, stream + 0xEu)), buffer, size);
    const u32 flags = u16_at(game, stream + 0xCu);
    if (result != 0xFFFFFFFFu) {
        put(game, stream + 0x50u, result);
        put16(game, stream + 0xCu, flags | 0x1000u);
    } else {
        put16(game, stream + 0xCu, flags & ~0x1000u);
    }
    return result;
}

// Tail-calls 0x08B805F8 with the record 0x08B796C4 returns and the stream's descriptor (+0xE).
GT_FUNCTION(0x08B7B898u, func_08B7B898, Word, (Game &game, u32 stream)) {
    u32 reent;
    u32 descriptor;
    {
        Frame frame(game, 0x10u);
        reent = func_08B796C4(game);
        descriptor = static_cast<u32>(s16_at(game, stream + 0xEu));
    }
    return func_08B805F8(game, reent, descriptor);
}

// `ungetc(character, stream)`: steps the read pointer (+0) back over the byte, using the push-back buffer (+0x30) or the
// record's own small one (+0x40). Returns the byte, or -1 when the stream cannot take it.
GT_FUNCTION(0x08B7EF8Cu, func_08B7EF8C, Word, (Game &game, u32 character, u32 stream)) {
    Frame frame(game, 0x10u);
    if (character == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    const u32 reent = func_08B796C4(game);
    if (word(game, reent + 0x38u) == 0u) {
        const u32 current = func_08B796C4(game);
        func_08B78430(game, current);
    }
    u32 flags = static_cast<u32>(s16_at(game, stream + 0xCu)) & ~0x20u;
    put16(game, stream + 0xCu, flags);
    if ((flags & 4u) == 0u) {
        if ((flags & 0x10u) == 0u) {
            return 0xFFFFFFFFu;
        }
        if ((flags & 8u) != 0u) {
            if (func_08B7807C(game, stream) != 0u) {
                return 0xFFFFFFFFu;
            }
            const u32 current = u16_at(game, stream + 0xCu);
            put(game, stream + 8u, 0u);
            flags = current & ~8u;
            put16(game, stream + 0xCu, flags);
            put(game, stream + 0x18u, 0u);
        }
        put16(game, stream + 0xCu, flags | 4u);
    }
    const u32 byte = character & 0xFFu;
    if (word(game, stream + 0x30u) != 0u) {
        if (s32_at(game, stream + 4u) >= s32_at(game, stream + 0x34u) && func_08B7EE5C(game, stream) != 0u) {
            return 0xFFFFFFFFu;
        }
        const u32 cursor = word(game, stream);
        put(game, stream, cursor - 1u);
        put8(game, cursor - 1u, byte);
        put(game, stream + 4u, word(game, stream + 4u) + 1u);
        return byte;
    }
    const u32 base = word(game, stream + 0x10u);
    const u32 cursor = word(game, stream);
    if (base != 0u && base < cursor && u8_at(game, cursor - 1u) == byte) {
        const u32 count = word(game, stream + 4u);
        put(game, stream, cursor - 1u);
        put(game, stream + 4u, count + 1u);
        return byte;
    }
    const u32 count = word(game, stream + 4u);
    put(game, stream + 4u, 1u);
    put(game, stream + 0x34u, 3u);
    put(game, stream + 0x3Cu, count);
    put(game, stream + 0x38u, cursor);
    put(game, stream + 0x30u, stream + 0x40u);
    put(game, stream, stream + 0x42u);
    put8(game, stream + 0x42u, byte);
    return byte;
}

// Writes the byte argument 0 to the stream argument 1, flushing with 0x08B7807C when the buffer (start +0x10, size +0x14) is
// full, or on a newline of a line-buffered stream (flag 1 of +0xC). Returns the byte, or -1.
GT_FUNCTION(0x08B80324u, func_08B80324, Word, (Game &game, u32 value, u32 stream)) {
    Frame frame(game, 0x10u);
    const u32 reent = func_08B796C4(game);
    if (word(game, reent + 0x38u) == 0u) {
        const u32 current = func_08B796C4(game);
        func_08B78430(game, current);
    }
    const u32 flags = u16_at(game, stream + 0xCu);
    put(game, stream + 8u, word(game, stream + 0x18u));
    u32 base = 0u;
    if ((flags & 8u) != 0u) base = word(game, stream + 0x10u);
    if (base == 0u) {
        if (func_08B804B0(game, stream) != 0u) {
            return 0xFFFFFFFFu;
        }
        base = word(game, stream + 0x10u);
    }
    u32 cursor = word(game, stream);
    const u32 byte = value & 0xFFu;
    const u32 pending = cursor - base;
    u32 used = pending + 1u;
    if (signed_of(pending) >= s32_at(game, stream + 0x14u)) {
        if (func_08B7807C(game, stream) != 0u) {
            return 0xFFFFFFFFu;
        }
        used = 1u;
        cursor = word(game, stream);
    }
    put(game, stream + 8u, word(game, stream + 8u) - 1u);
    put8(game, cursor, byte);
    const u32 size = word(game, stream + 0x14u);
    put(game, stream, cursor + 1u);
    if (size == used || ((u16_at(game, stream + 0xCu) & 1u) != 0u && byte == 0xAu)) {
        if (func_08B7807C(game, stream) != 0u) {
            return 0xFFFFFFFFu;
        }
    }
    return byte;
}

// Gets the record 0x08B82260 returns for (argument 0, 1), sets its +0x10 to 1 and its +0x14 to argument 1. Returns it.
GT_FUNCTION(0x08B815FCu, func_08B815FC, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08B82260(game, object, 1u);
    put(game, record + 0x10u, 1u);
    put(game, record + 0x14u, value);
    return record;
}

} // namespace gt::game

GT_DECOMP(0x08B7B660u, gt::game::st_08B7878C::func_08B7B660, gt::ReturnKind::Word);
