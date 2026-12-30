// Structured rewrites of functions from 08891650 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Moves the pending object at self+0xA4 into self+0 and its queued word into self+4 when pending is set; if the flag
// byte at self+0xAD is set, frees the new object and clears the flag; always clears self+0, self+4 and the bytes at
// self+0x10 and self+0x11. Returns the initial word at self+0 when it is null (and when the pending path is skipped).
GT_FUNCTION(0x08891650u, clear_and_free_data, Void, (Game &game, Ptr<Object_08891650> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> first = self->buffer;
    if (first == 0u) {
        return;
    }
    const Ptr<Object_0880D054_2> pending = self->pending_buffer;
    if (pending != 0u) {
        const u32 queued = self->queued;
        self->buffer = pending;
        self->pending_buffer = 0u;
        self->size = queued;
        self->queued = 0u;
    }
    const u32 flag = self->fAD;
    if (flag == 0u) {
        self->f10 = 0u;
        self->buffer = 0u;
        self->size = 0u;
        self->f11 = 0u;
        return;
    }
    gt_libc_free(game, self->buffer);
    self->fAD = 0u;
    self->f10 = 0u;
    self->buffer = 0u;
    self->size = 0u;
    self->f11 = 0u;
}

// Clears the words at self+0x30 and self+0x34, the byte at self+0x8448, the word at self+0x844C and the word at +0x41C
// of four slots 0x3E8 apart; returns self+0x10000 (v0 from the address computation).
GT_FUNCTION(0x08893160u, reset_callback_and_slots, Void, (Game &game, Ptr<Object_08893160> self)) {
    const u32 base = self + 0x10000u;
    put(game, base - 0x7BB4u, 0u);
    self->f30 = 0u;
    self->f34 = 0u;
    put8(game, base - 0x7BB8u, 0u);
    u32 cursor = self;
    for (u32 count = 4u; count != 0u; --count) {
        put(game, cursor + 0x41Cu, 0u);
        cursor += 0x3E8u;
    }
}

} // namespace gt::game
