// Structured rewrites of functions from 08B831BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls platform::audio_change_channel_config(table[index]) on the table of pointers at 0x08D740EC when index (a0) < 4 (unsigned); v0 is then the
// callee's result (0x80440010 if it leaves v0 alone), and 0x80440010 when the index is out of range.
GT_FUNCTION(0x08B831BCu, set_output_channel_config, Void, (Game &game, u32 index, u32 channel_config)) {
    GT_FRAME(0x10u);
    if (index >= 4u) {
        return;
    }
    const u32 entry = table_08D740EC[index];
    platform::audio_change_channel_config(game, entry, channel_config);
}

} // namespace gt::game
