// Structured rewrites of functions from 08C72194 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C72194 {

using namespace gt::game::structured;

} // namespace st_08C72194
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C72194;

// Copies the 8 words a1's vtable +0x10 method writes to a stack buffer into the output a0 (8 words). v0 = a0.
GT_FUNCTION(0x08C72C84u, copy_virtual_result, Word, (Game &game, Ptr<u32> out, u32 object)) {
    GT_FRAME(0x30u);
    call_virtual(game, object, 0x10u, {frame.at(0u), object});
    for (u32 i = 0; i < 8u; ++i) out[i] = word(game, frame.at(4u * i));
    return out;
}

// Bytes left in the buffer (+0xC minus +8); when none, tail-calls the virtual +0x1C.
GT_FUNCTION(0x08C73010u, get_available_byte_count, Word, (Game &game, Ptr<Object_08C73010> self)) {
    const u32 end = self->fC;
    const u32 left = end - self->f8;
    if (left != 0u) {
        return left;
    }
    const Ptr<Object_08C73010_table> table = self->method_table;
    const u32 method = table->method;
    return call_pointer(game, method, {self}).v0;
}

// Next byte of the buffer at +8 when below the end +0xC; otherwise tail-calls the virtual +0x24.
GT_FUNCTION(0x08C73070u, peek_next_byte, Word, (Game &game, Ptr<Object_08C73070> self)) {
    const Ptr<u8> cursor = self->cursor;
    if (cursor < self->fC) {
        return *cursor;
    }
    const Ptr<Object_08C73070_table> table = self->f0;
    const u32 method = table->method;
    return call_pointer(game, method, {self, cursor}).v0;
}

// Pops the last byte if it equals value; otherwise tail-calls the virtual +0x2C with (value & 0xFF, end, value).
GT_FUNCTION(0x08C7309Cu, put_back_byte, Word, (Game &game, Ptr<Object_08C7309C> self, u32 value)) {
    const u32 end = self->end;
    const u32 begin = self->begin;
    const s32 wanted = static_cast<s8>(value);
    if (begin < end && s8_at(game, end - 1u) == wanted) {
        self->end = end - 1u;
        return u8_at(game, end - 1u);
    }
    const Ptr<Object_08C7309C_table> table = self->f0;
    const u32 method = table->method;
    return call_pointer(game, method, {self, static_cast<u32>(wanted) & 0xFFu, end, static_cast<u32>(wanted)}).v0;
}

// Stores the sign-extended byte fill_byte at a0 when a1 == 1; otherwise tail-calls memset(a0, value, a1). v0 = 1 when stored.
GT_FUNCTION(0x08C73790u, fill_bytes_3, Void, (Game &game, Ptr<u8> target, u32 kind, u32 fill_byte)) {
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(fill_byte)));
    if (kind == 1u) {
        *target = value;
        return;
    }
    gt_libc_memset(game, target, value, kind);
}

// Finds the byte a1 in the buffer (word at holder) from offset a2 on; returns the index or -1.
GT_FUNCTION(0x08C73A28u, find_character_2, Word, (Game &game, Ptr<Object_08C73A28> holder, u32 character, u32 offset)) {
    GT_FRAME(0x10u);
    const u32 buffer = holder->buffer;
    const u32 length = word(game, buffer - 0xCu);
    if (offset < length) {
        const u32 found = find_byte_in_memory(game, buffer + offset, static_cast<u32>(static_cast<s8>(character)), length - offset);
        if (found != 0u) {
            return found - buffer;
        }
    }
    return 0xFFFFFFFFu;
}

} // namespace gt::game

