// Functions that share the helpers of this file.
#include "gt/types/0893.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class Slot { Half, UnsignedByte };

} // namespace

// ---- the 0x089327DC getter family: v0 = a halfword or byte of a block 0x08936584 fills ----
GT_FUNCTION(0x089327DCu, get_record_first_halfword, Word, (Game &game, Ptr<Object_089327DC> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> container = SpecDB_instance(game);
    const u32 low = self->first_halfword_low;
    const u32 high = self->first_halfword_high;
    load_record_by_key(game, container, 0u, low, high, frame.at(0u));
    return Slot::Half == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x0u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x0u)));
}

GT_FUNCTION(0x08932818u, get_record_second_halfword, Word, (Game &game, Ptr<Object_08932818> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> container = SpecDB_instance(game);
    const u32 low = self->f28;
    const u32 high = self->second_halfword_high;
    load_record_by_key(game, container, 0u, low, high, frame.at(0u));
    return Slot::Half == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x2u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x2u)));
}

GT_FUNCTION(0x08932854u, get_record_fourth_halfword, Word, (Game &game, Ptr<Object_08932854> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> container = SpecDB_instance(game);
    const u32 low = self->fourth_halfword_low;
    const u32 high = self->fourth_halfword_high;
    load_record_by_key(game, container, 0u, low, high, frame.at(0u));
    return Slot::Half == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x6u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x6u)));
}

GT_FUNCTION(0x089328CCu, get_record_byte_seventeen, Word, (Game &game, Ptr<Object_089328CC> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> container = SpecDB_instance(game);
    const u32 low = self->key_low;
    const u32 high = self->key_high;
    load_record_by_key(game, container, 0u, low, high, frame.at(0u));
    return Slot::UnsignedByte == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x11u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x11u)));
}

GT_FUNCTION(0x08932908u, get_record_byte_twenty_three, Word, (Game &game, Ptr<Object_08932908> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> container = SpecDB_instance(game);
    const u32 low = self->f28;
    const u32 high = self->f2C;
    load_record_by_key(game, container, 0u, low, high, frame.at(0u));
    return Slot::UnsignedByte == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x17u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x17u)));
}

GT_FUNCTION(0x08935FC8u, get_record_third_halfword, Word, (Game &game, Ptr<Object_08935FC8> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> container = SpecDB_instance(game);
    const u32 low = self->key_low;
    const u32 high = self->key_high;
    load_record_by_key(game, container, 0u, low, high, frame.at(0u));
    return Slot::Half == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x4u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x4u)));
}

} // namespace gt::game
