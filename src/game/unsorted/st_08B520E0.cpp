// Structured rewrites of functions from 08B520E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards to 0x08B5209C with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08B520E0u, func_08B520E0, Word, (Game &game)) {
    return init_or_flush_static_streams_2(game, 1u, 0xFFFFu);
}

// Forwards to 0x08B5209C with the fixed arguments (0, 0xFFFF).
GT_FUNCTION(0x08B520ECu, func_08B520EC, Word, (Game &game)) {
    return init_or_flush_static_streams_2(game, 0u, 0xFFFFu);
}

} // namespace gt::game
