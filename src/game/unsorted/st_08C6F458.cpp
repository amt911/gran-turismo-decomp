// Structured rewrites of functions from 08C6F458 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C6.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C6F458 {

using namespace gt::game::structured;

} // namespace st_08C6F458
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C6F458;

// Has 0x08B78850 fill the buffer a1 (limit word at a0+0x20, a2 passed on); keeps the last byte written at a0+0x24 (-1 if none). Returns the count.
GT_FUNCTION(0x08C6F458u, StdioSyncFilebuf_xsgetn, Word, (Game &game, Ptr<Object_08C6F458> self, u32 buffer, u32 a2)) {
    GT_FRAME(0x10u);
    const u32 count = read_stream_blocks(game, buffer, 1u, a2, self->stream);
    if (signed_of(count) > 0) {
        self->current_char = u8_at(game, buffer + count - 1u);
    } else {
        self->current_char = 0xFFFFFFFFu;
    }
    return count;
}

// Takes the next byte of the stream buffer a0: virtual +0x24 answering -1 means none. Returns the byte or -1.
GT_FUNCTION(0x08C72FC4u, Streambuf_uflow, Word, (Game &game, Ptr<Object_08C72FC4> self)) {
    GT_FRAME(0x10u);
    u32 byte = 0xFFFFFFFFu;
    if (call_virtual(game, self, 0x24u, {self}).v0 != 0xFFFFFFFFu) {
        const Ptr<Object_08C72FC4_next> next = self->next;
        byte = next->f0;
        self->next = next + 1u;
    }
    return byte;
}

// Skips one byte of the stream buffer a0 (cursor +8, end +0xC; virtual +0x28 when empty) and peeks the next (virtual +0x24 when empty).
GT_FUNCTION(0x08C733ECu, advance_and_peek_byte, Word, (Game &game, Ptr<Object_08C733EC> self)) {
    u32 underflow = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C733EC_next> next = self->next;
        u32 skipped;
        if (next < self->end) {
            skipped = next->f0;
            self->next = next + 1u;
        } else {
            skipped = call_virtual(game, self, 0x28u, {self, next + 1u}).v0;
        }
        if (skipped + 1u == 0u) {
            return 0xFFFFFFFFu;
        }
        const Ptr<Object_08C733EC_next> peeked = self->next;
        if (peeked < self->end) {
            return peeked->f0;
        }
        underflow = self->method_table->f24;
        low_word_before(game, underflow);
    }
    return call_pointer(game, underflow, {self}).v0;
}

} // namespace gt::game

