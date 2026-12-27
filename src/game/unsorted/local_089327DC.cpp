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
GT_FUNCTION(0x089327DCu, func_089327DC, Word, (Game &game, Ptr<Object_089327DC> self)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089364AC> container = func_089363FC(game);
    const u32 low = self->f28;
    const u32 high = self->f2C;
    func_08936584(game, container, 0u, low, high, frame.at(0u));
    return Slot::Half == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x0u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x0u)));
}

GT_FUNCTION(0x08932818u, func_08932818, Word, (Game &game, Ptr<Object_08932818> self)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089364AC> container = func_089363FC(game);
    const u32 low = self->f28;
    const u32 high = self->f2C;
    func_08936584(game, container, 0u, low, high, frame.at(0u));
    return Slot::Half == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x2u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x2u)));
}

GT_FUNCTION(0x08932854u, func_08932854, Word, (Game &game, Ptr<Object_08932854> self)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089364AC> container = func_089363FC(game);
    const u32 low = self->f78;
    const u32 high = self->f7C;
    func_08936584(game, container, 0u, low, high, frame.at(0u));
    return Slot::Half == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x6u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x6u)));
}

GT_FUNCTION(0x089328CCu, func_089328CC, Word, (Game &game, Ptr<Object_089328CC> self)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089364AC> container = func_089363FC(game);
    const u32 low = self->f38;
    const u32 high = self->f3C;
    func_08936584(game, container, 0u, low, high, frame.at(0u));
    return Slot::UnsignedByte == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x11u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x11u)));
}

GT_FUNCTION(0x08932908u, func_08932908, Word, (Game &game, Ptr<Object_08932908> self)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089364AC> container = func_089363FC(game);
    const u32 low = self->f28;
    const u32 high = self->f2C;
    func_08936584(game, container, 0u, low, high, frame.at(0u));
    return Slot::UnsignedByte == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x17u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x17u)));
}

GT_FUNCTION(0x08935FC8u, func_08935FC8, Word, (Game &game, Ptr<Object_08935FC8> self)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089364AC> container = func_089363FC(game);
    const u32 low = self->f28;
    const u32 high = self->f2C;
    func_08936584(game, container, 0u, low, high, frame.at(0u));
    return Slot::Half == Slot::Half ? static_cast<u32>(u16_at(game, frame.at(0x4u)))
                                     : static_cast<u32>(u8_at(game, frame.at(0x4u)));
}

} // namespace gt::game
