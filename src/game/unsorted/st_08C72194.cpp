// Structured rewrites of functions from 08C72194 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08C72C84u, func_08C72C84, Word, (Game &game, u32 out, u32 object)) {
    Frame frame(game, 0x30u);
    call_virtual(game, object, 0x10u, {frame.at(0u), object});
    for (u32 i = 0; i < 8u; ++i) put(game, out + 4u * i, word(game, frame.at(4u * i)));
    return out;
}

// Bytes left in the buffer (+0xC minus +8); when none, tail-calls the virtual +0x1C.
GT_FUNCTION(0x08C73010u, func_08C73010, Word, (Game &game, u32 self)) {
    const u32 end = word(game, self + 0xCu);
    const u32 left = end - word(game, self + 8u);
    if (left != 0u) {
        return left;
    }
    const u32 table = word(game, self);
    const u32 method = word(game, table + 0x1Cu);
    return call_pointer(game, method, {self}).v0;
}

// Next byte of the buffer at +8 when below the end +0xC; otherwise tail-calls the virtual +0x24.
GT_FUNCTION(0x08C73070u, func_08C73070, Word, (Game &game, u32 self)) {
    const u32 cursor = word(game, self + 8u);
    if (cursor < word(game, self + 0xCu)) {
        return u8_at(game, cursor);
    }
    const u32 table = word(game, self);
    const u32 method = word(game, table + 0x24u);
    return call_pointer(game, method, {self, cursor}).v0;
}

// Pops the last byte if it equals a1; otherwise tail-calls the virtual +0x2C with (a1 & 0xFF, end, a1).
GT_FUNCTION(0x08C7309Cu, func_08C7309C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 end = word(game, self + 8u);
    const u32 begin = word(game, self + 4u);
    const s32 wanted = static_cast<s8>(a1);
    if (begin < end && s8_at(game, end - 1u) == wanted) {
        put(game, self + 8u, end - 1u);
        return u8_at(game, end - 1u);
    }
    const u32 table = word(game, self);
    const u32 method = word(game, table + 0x2Cu);
    return call_pointer(game, method, {self, static_cast<u32>(wanted) & 0xFFu, end, static_cast<u32>(wanted)}).v0;
}

// Stores the sign-extended byte a2 at a0 when a1 == 1; otherwise tail-calls memset(a0, value, a1). v0 = 1 when stored.
GT_FUNCTION(0x08C73790u, func_08C73790, Void, (Game &game, u32 target, u32 kind, u32 a2)) {
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(a2)));
    if (kind == 1u) {
        put8(game, target, value);
        return;
    }
    gt_libc_memset(game, target, value, kind);
}

// Finds the byte a1 in the buffer (word at holder) from offset a2 on; returns the index or -1.
GT_FUNCTION(0x08C73A28u, func_08C73A28, Word, (Game &game, u32 holder, u32 character, u32 offset)) {
    Frame frame(game, 0x10u);
    const u32 buffer = word(game, holder);
    const u32 length = word(game, buffer - 0xCu);
    if (offset < length) {
        const u32 found = func_08B79998(game, buffer + offset, static_cast<u32>(static_cast<s8>(character)), length - offset);
        if (found != 0u) {
            return found - buffer;
        }
    }
    return 0xFFFFFFFFu;
}

} // namespace gt::game

