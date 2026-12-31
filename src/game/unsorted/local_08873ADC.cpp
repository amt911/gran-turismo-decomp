// Functions that share the helpers of this file.
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Empties one of the two {entry, block} slots of an owner and drops the shared block it held.
void release_slot(Game &game, u32 owner, u32 index) {
    const u32 block = word(game, owner + 0x18u + index * 8u);
    put(game, owner + 0x14u + index * 8u, 0u);
    put(game, owner + 0x18u + index * 8u, 0u);
    release_block(game, block);
}

// True when the owner is flagged (+0x26 bit 0) and the entry of the slot that is not current (+0x25) is ready (+0x18 bit 0).
bool pending_entry_ready(Game &game, u32 owner) {
    if ((u16_at(game, owner + 0x26u) & 1u) == 0u) return false;
    const u32 other = 1u - u8_at(game, owner + 0x25u);
    const u32 entry = word(game, owner + 0x14u + other * 8u);
    return entry != 0u && (word(game, entry + 0x18u) & 1u) != 0u;
}

// Drops the pending slot when its entry has bit 1 set; otherwise drops the current slot and makes the other one current.
// `holder` points to the owner, which is read again after the calls.
void advance_slots(Game &game, u32 holder) {
    const u32 owner = word(game, holder);
    const u32 state = u8_at(game, owner + 0x25u);
    const u32 other = 1u - state;
    const u32 entry = word(game, owner + 0x14u + other * 8u);
    if ((word(game, entry + 0x18u) & 2u) != 0u) {
        release_slot(game, owner, other);
        return;
    }
    release_slot(game, owner, state);
    const u32 current = word(game, holder);
    put8(game, current + 0x25u, 1u - u8_at(game, current + 0x25u));
}

// Clears bit 16 of the word at +0x24.
void clear_pending_bit(Game &game, u32 owner) { put(game, owner + 0x24u, word(game, owner + 0x24u) & ~0x10000u); }

} // namespace

// Advances the slots of the two owners held by `self` (+0xC, then +0x14), passing `argument` to decrement_count_atomically after each one that was ready.
// Returns 1 when the second owner is not flagged, 0 when its entry is not ready, else what the last call returns.
GT_FUNCTION(0x08873ADCu, advance_ready_slots, Word, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_0886AF24> argument, float)) {
    GT_FRAME(0x10u);
    if (pending_entry_ready(game, self->first_record.holder)) {
        advance_slots(game, self + 0xCu);
        clear_pending_bit(game, self->first_record.holder);
        decrement_count_atomically(game, argument);
    }
    const Ptr<Object_08873ADC_node> node = pointer_cast<Object_08873ADC_node>(self->second_record.holder);
    if ((u16_at(game, node + 0x26u) & 1u) == 0u) return 1u;
    if (!pending_entry_ready(game, node)) return 0u;
    advance_slots(game, self + 0x14u);
    clear_pending_bit(game, self->second_record.holder);
    frame.close();
    return decrement_count_atomically(game, argument);
}

} // namespace gt::game
