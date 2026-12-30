// Structured rewrites of functions from 08ACA438 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/films.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Loops on the record at self(a0) + 0x164: locks it (0x08B344E0), reads flags +0x305 (enabled), +0x306 (stop), +0x304
// (zero flag), probes platform::mpeg_ringbuffer_available_size(self + 0x1C0) while enabled and not stopping, unlocks (0x08B3457C). When stop is set,
// tail-calls 0x08ACE768(self) after closing the frame; else 0x08ACE7A8(self) if probe >= 1 and zero flag clear, or 0x08B2E2B8(0x1388).
GT_FUNCTION(0x08ACE898u, run_ringbuffer_feed_loop, Word, (Game &game, Ptr<Object_08ACCB50> self)) {
    const Ptr<Object_08ACD7F4_1> record = self + 0x164u;
    {
        GT_FRAME(0x20u);
        for (;;) {
            gt_libc_page_heap_heap_lock(game, record);
            const u32 enabled = self->enabled;
            u32 stop = self->stop_requested & 0xFFu;
            const u32 zero_flag = self->is_running & 0xFFu;
            u32 idle = 1u;
            if (enabled == 0u) {
                stop = 1u;
            } else if (stop == 0u) {
                const u32 answer = platform::mpeg_ringbuffer_available_size(game, self + 0x1C0u);
                idle = answer < 1u ? 1u : 0u;
            }
            gt_libc_page_heap_heap_unlock(game, record);
            if (stop != 0u) break;
            if (idle == 0u && zero_flag == 0u) {
                feed_ringbuffer_and_wake_waiters(game, self);
            } else {
                sleep_microseconds(game, 0x1388u);
            }
        }
    }
    return mark_running(game, self);
}

} // namespace gt::game
