// Structured rewrites of functions from 08C74D38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// String fill-and-copy: runs 0x08C74B68(destination, offset, length, count), then copies `count` bytes from source to
// word(destination)+offset (a single byte when count is 1); returns destination.
GT_FUNCTION(0x08C74D38u, replace_string_range_3, Word, (Game &game, Ptr<Object_08C74D38> self, u32 offset, u32 length, Ptr<u8> source, u32 count)) {
    GT_FRAME(0x20u);
    replace_with_gap(game, pointer_cast<Object_08C74B68>(self), offset, length, count);
    if (count == 0u) {
        return self;
    }
    const Ptr<Object_0880D054_2> destination = self->f0 + offset;
    if (count == 1u) {
        destination->buffer[0u] = *source;
        return self;
    }
    gt_libc_memcpy(game, destination, source, count);
    return self;
}

// String member (a0 = string, a1 = value, filler_byte = a signed byte): tail-calls 0x08C74FAC(a0, 0, length, value, (s32)(s8)filler_byte).
GT_FUNCTION(0x08C75158u, func_08C75158, Word, (Game &game, Ptr<u32> string, u32 value, u32 filler_byte)) {
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(filler_byte)));
    const u32 length = word(game, *string - 0xCu);
    return func_08C74FAC(game, string, 0u, length, value, filler);
}

// String member (a0 = string, a1 = end position, a2 = value, filler_byte = a signed byte): tail-calls 0x08C74FAC(a0, a1 - data, 0,
// value, (s32)(s8)filler_byte) with the string data.
GT_FUNCTION(0x08C751B0u, func_08C751B0, Word, (Game &game, Ptr<Object_08C751B0> string, u32 end, u32 value, u32 filler_byte)) {
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(filler_byte)));
    const u32 data = string->f0;
    return func_08C74FAC(game, string, end - data, 0u, value, filler);
}

// String member (a0 = string): if the signed word before the data is non-negative, calls 0x08C75524(string); returns word(string).
GT_FUNCTION(0x08C75648u, get_mutable_data, Word, (Game &game, Ptr<Object_08C75648> self)) {
    const u32 data = self->f0;
    GT_FRAME(0x10u);
    if (s32_at(game, data - 4u) >= 0) {
        mark_string_unshareable_2(game, pointer_cast<Object_08C75524>(self));
        return self->f0;
    }
    return data;
}

// String assign (a0 = string, a1 = source): length = strlen(source), then tail-calls 0x08C75AF8(a0, source, length).
GT_FUNCTION(0x08C75C14u, assign_c_string, Word, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 length = gt_libc_strlen(game, source);
    frame.close();
    return func_08C75AF8(game, self, source, length);
}

// String append (a0 = string, a1 = source): length = strlen(source), then tail-calls 0x08C75AF8(a0, source, length).
GT_FUNCTION(0x08C75C54u, func_08C75C54, Word, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 length = gt_libc_strlen(game, source);
    frame.close();
    return func_08C75AF8(game, self, source, length);
}

} // namespace gt::game
