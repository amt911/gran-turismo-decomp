// Structured rewrites of functions from 08ACBA58 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A2.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns 1 (in v0 and v1) when the object self points to has both bytes +0xA4 and +0xA5 clear; otherwise 0 in both.
GT_FUNCTION(0x08ACBA58u, are_both_flags_clear, Word, (Game &game, Ptr<Object_08A2AA84> self)) {
    const Ptr<Object_08ACBBA8> object = self->netconf;
    u32 result = 1u;
    if (object->fA4 != 0u || object->fA5 != 0u) result = 0u;
    return result;
}

// Tail call of 0x08ACC314 with (1, 0xFFFF).
GT_FUNCTION(0x08ACC440u, func_08ACC440, Word, (Game &game)) {
    return step_reference_counter(game, 1u, 0xFFFFu);
}

// Tail call of 0x08ACC314 with (0, 0xFFFF).
GT_FUNCTION(0x08ACC44Cu, func_08ACC44C, Word, (Game &game)) {
    return step_reference_counter(game, 0u, 0xFFFFu);
}

// Tail call of 0x08ACC8F0 with the word self points to.
GT_FUNCTION(0x08ACC93Cu, func_08ACC93C, Word, (Game &game, Ptr<Object_08ACC6B4> self)) {
    return get_second_locked_word(game, self->dialog);
}

// Record a0 + index (a1) * 236; if its byte +0x41D is clear, sets it, stores value (a2) at +0x3E0 and tail-calls
// 0x08ACE96C(a0, record + 0x334, value, record). An already-set record returns v0 = index.
GT_FUNCTION(0x08ACE9DCu, start_record_worker_once, Void, (Game &game, Ptr<Object_08ACCB50> base, u32 index, Ptr<Object_08ACE9DC_2> value)) {
    const u32 record = base + index * 236u;
    if (u8_at(game, record + 0x41Du) != 0u) {
        return;
    }
    put8(game, record + 0x41Du, 1u);
    put(game, record + 0x3E0u, value);
    start_record_tagged_worker(game, base, record + 0x334u);
}

// Tail call of 0x08ACF190 with (1, 0xFFFF).
GT_FUNCTION(0x08ACF2BCu, func_08ACF2BC, Word, (Game &game)) {
    return step_reference_counter_2(game, 1u, 0xFFFFu);
}

// Tail call of 0x08ACF190 with (0, 0xFFFF).
GT_FUNCTION(0x08ACF2C8u, func_08ACF2C8, Word, (Game &game)) {
    return step_reference_counter_2(game, 0u, 0xFFFFu);
}

// Tail call of 0x08ACFF50 with (1, 0xFFFF).
GT_FUNCTION(0x08ACFF74u, func_08ACFF74, Word, (Game &game)) {
    return initialize_static_descriptor(game, 1u, 0xFFFFu);
}

// Tail call of 0x08AD00F8 with (1, 0xFFFF).
GT_FUNCTION(0x08AD0224u, func_08AD0224, Word, (Game &game)) {
    return step_reference_counter_3(game, 1u, 0xFFFFu);
}

// Tail call of 0x08AD00F8 with (0, 0xFFFF).
GT_FUNCTION(0x08AD0230u, func_08AD0230, Word, (Game &game)) {
    return step_reference_counter_3(game, 0u, 0xFFFFu);
}

} // namespace gt::game
