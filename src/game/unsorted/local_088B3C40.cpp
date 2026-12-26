// Functions that share the helpers of this file.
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
        Frame frame(game, 0x10u);
        if (phase == 1u) {
            result = 0xFFFFu;
            if (priority == 0xFFFFu) {
                const u32 low = word(game, 0x08D75F48u);
                const u32 high = word(game, 0x08D75F4Cu);
                const u32 next_low = low + 1u;
                const u32 carry = next_low < low ? 1u : 0u;
                const u32 next_high = carry + high;
                result = low;
                put(game, 0x08D75F48u, next_low);
                put(game, 0x08D75F4Cu, next_high);
                if (next_low == phase && next_high == 0u) {
                    const u32 flag = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, 0x08D75F50u))));
                    result = flag;
                    if (flag == 0u) {
                        const u32 accepted = static_cast<u32>(func_08B6441C(game, 0x08D75F50u));
                        result = accepted;
                        if (accepted != 0u) {
                            constexpr u32 record = 0x08D75F5Cu;
                            put(game, record + 0x18u, 0x1001u);
                            put(game, record + 0xCu, 0x08D75F68u);
                            put(game, record + 0x10u, 0u);
                            put(game, record + 4u, 0u);
                            put(game, record + 8u, 0u);
                            put(game, record + 0x14u, 0x08D75F68u);
                            put(game, record + 0x1Cu, 0u);
                            put(game, record + 0x20u, 0u);
                            put(game, record + 0x24u, 0u);
                            put(game, record, 0u);
                            func_08B64494(game, 0x08D75F50u);
                            frame.close();
                            return func_08B77B1C(game, registered);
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
GT_FUNCTION(0x088B3C40u, func_088B3C40, Word, (Game &game, u32 phase, u32 priority)) {
    return guard_static_init(game, 0x088B276Cu, phase, priority);
}

// One-time static init guarded by phase and priority; returns the check result or the registered value.
GT_FUNCTION(0x088C4910u, func_088C4910, Word, (Game &game, u32 phase, u32 priority)) {
    return guard_static_init(game, 0x088C4868u, phase, priority);
}

} // namespace gt::game
