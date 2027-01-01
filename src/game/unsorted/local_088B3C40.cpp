// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// One-time static init guarded by a phase/priority pair; returns the check result or the registered value.
u32 guard_static_init(Game &game, u32 registered, u32 phase, u32 priority) {
    u32 result = 1u;
    {
        GT_FRAME(0x10u);
        if (phase == 1u) {
            result = 0xFFFFu;
            if (priority == 0xFFFFu) {
                const u32 low = g_static_objects_low;
                const u32 high = g_static_objects_high;
                const u32 next_low = low + 1u;
                const u32 carry = next_low < low ? 1u : 0u;
                const u32 next_high = carry + high;
                result = low;
                g_static_objects_low = next_low;
                g_static_objects_high = next_high;
                if (next_low == phase && next_high == 0u) {
                    const u32 flag = static_cast<u32>(static_cast<s32>(static_cast<s8>(g_pool_state_is_ready->is_initialized)));
                    result = flag;
                    if (flag == 0u) {
                        const u32 accepted = static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_pool_state_is_ready)));
                        result = accepted;
                        if (accepted != 0u) {
                            constexpr u32 record = &g_pool_state;
                            put(game, record + 0x18u, 0x1001u);
                            put(game, record + 0xCu, &g_pool_list_sentinel);
                            put(game, record + 0x10u, 0u);
                            put(game, record + 4u, 0u);
                            put(game, record + 8u, 0u);
                            put(game, record + 0x14u, &g_pool_list_sentinel);
                            put(game, record + 0x1Cu, 0u);
                            put(game, record + 0x20u, 0u);
                            put(game, record + 0x24u, 0u);
                            put(game, record, 0u);
                            cxa_guard_release(game, &g_pool_state_is_ready);
                            frame.close();
                            return libc_atexit(game, registered);
                        }
                    }
                }
            }
        }
    }
    return result;
}

} // namespace

// One-time static init guarded by phase and priority; returns the check result or the registered value.
GT_FUNCTION(0x088B3C40u, init_global_list_once, Word, (Game &game, u32 phase, u32 priority)) {
    return guard_static_init(game, 0x088B276Cu, phase, priority);
}

// One-time static init guarded by phase and priority; returns the check result or the registered value.
GT_FUNCTION(0x088C4910u, run_guarded_static_init, Word, (Game &game, u32 phase, u32 priority)) {
    return guard_static_init(game, 0x088C4868u, phase, priority);
}

} // namespace gt::game
