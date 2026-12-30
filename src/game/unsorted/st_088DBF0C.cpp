// Structured rewrites of functions from 088DBF0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Per-frame step of the controller `self`: nothing while the byte at self+0x5BF is clear, else one step of the state
// machine at self+0x5C4 (0 switches it off and tail-calls 0x088E4380; 1-5 wait on callees and set the next state).
GT_FUNCTION(0x088DBF0Cu, update_network_finish_sequence, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    Ptr<Object_088DE24C_2> player = 0u;
    {
        GT_FRAME(0x10u);
        const u32 enabled = self->network_finish_enabled;
        if (enabled == 0u) {
            return;
        }
        const u32 state = self->network_finish_state;
        if (state >= 6u) {
            return;
        }
        switch (state) {
        case 0u: {
            const Ptr<Object_088DC180> inner = word(game, self + 0x130u);
            self->network_finish_enabled = 0u;
            inner->f18 = 0u;
            const Ptr<Object_088DC180> timed = word(game, self + 0x130u);
            timed->f28 = 0u;
            timed->f2C = 0u;
            const Ptr<Object_088DC180> last = word(game, self + 0x130u);
            last->finish_flag = 0u;
            player = self->race_session.channel.node.f4;
            break;
        }
        case 1u: {
            const Ptr<Object_088DC180> inner = word(game, self + 0x130u);
            if (inner->match_confirmed_flag == 0u) return;
            const u32 ready = func_088E48A4(game, self->race_session.channel.node.f4);
            if (ready == 0u) {
                self->network_finish_state = 2u;
                return;
            }
            const u64 deadline = get_ready_wide_value(game, self->race_session.channel.node.f4);
            const u32 low = static_cast<u32>(deadline);
            const u32 high = static_cast<u32>(deadline >> 32);
            if ((low | high) == 0u) {
                return;
            }
            const u64 now = get_time_milliseconds(game, self);
            const u32 carried = low + 0x3E8u;
            const u32 limit_high = high + (carried < low ? 1u : 0u);
            if (limit_high < static_cast<u32>(now >> 32) || (limit_high == static_cast<u32>(now >> 32) && carried < static_cast<u32>(now))) {
                self->network_finish_state = 2u;
                return;
            }
            return;
        }
        case 2u:
            request_race_finish(game, self, 0u);
            self->network_finish_state = 3u;
            return;
        case 3u: {
            if (func_088DA0BC(game, self) != 0u) return;
            if (do_network_entries_match(game, self) == 0u) {
                return;
            }
            set_record_byte_if_confirmed(game, self, 3u);
            const Ptr<Object_088DC180> inner = word(game, self + 0x130u);
            if (inner->session_result != 3u) return;
            const u64 now = get_time_milliseconds(game, self);
            const u32 carried = static_cast<u32>(now) + 0x5DCu;
            inner->f28 = carried;
            inner->f2C = static_cast<u32>(now >> 32) + (carried < static_cast<u32>(now) ? 1u : 0u);
            self->network_finish_state = 4u;
            return;
        }
        case 4u: {
            const Ptr<Object_088DC180> inner = word(game, self + 0x130u);
            inner->f18 = 1u;
            const u32 started = start_race_once(game, self, 0u, 0u);
            if (started != 0u) self->network_finish_state = 5u;
            return;
        }
        default: {
            if (func_088DA0BC(game, self) == 0u) {
                return;
            }
            if (do_network_entries_match(game, self) == 0u) {
                return;
            }
            set_record_byte_if_confirmed(game, self, 1u);
            const Ptr<Object_088DC180> inner = word(game, self + 0x130u);
            if (inner->session_result != 3u) self->network_finish_state = 0u;
            return;
        }
        }
    }
    clear_slot_present_flags(game, player);
}

} // namespace gt::game
