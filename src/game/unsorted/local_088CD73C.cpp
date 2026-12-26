// Functions that share the helpers of this file.
#include "gt/functions/088C.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static void set_setting_bits_r01(Game &game, u32 settings, u32 value, unsigned position, unsigned size) {
    const u32 flags = with_bit_field(word(game, settings + 0x34u), value, position, size);
    put(game, settings + 0x34u, flags);
    low_word_before(game, value);
    high_word_before(game, flags);
}

} // namespace

// Fills a settings record (settings) from the virtual getters of a source object (source).
GT_FUNCTION(0x088CD73Cu, func_088CD73C, Void, (Game &game, u32 settings, u32 source)) {
    Frame frame(game, 0x30u);
    const auto remember = [&](const GuestResult &result) {
        low_word_before(game, result.v0);
        high_word_before(game, result.v1);
    };
    const auto get = [&](u32 slot) {
        const GuestResult result = call_virtual(game, source, slot, {source});
        remember(result);
        return result;
    };
    // These getters are reached through a1, so v1 (the second result word) keeps what it held before the call.
    const auto get_keeping_high = [&](u32 slot) {
        const u32 table = word(game, source);
        const GuestResult result = call_pointer(game, word(game, table + slot), {source, table});
        remember(result);
        return result;
    };
    put8(game, settings + 0x24u, get(0x8u).v0);
    put8(game, settings + 0x25u, get(0xCu).v0);
    put8(game, settings + 0x26u, get(0x10u).v0);
    put8(game, settings + 0x27u, get(0x14u).v0);
    const GuestResult r38 = get(0x38u);
    put(game, settings, r38.v0);
    put(game, settings + 0x4u, r38.v1);
    put8(game, settings + 0x34u, get(0x3Cu).v0);
    set_setting_bits_r01(game, settings, get(0x40u).v0, 16u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x44u).v0, 17u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x48u).v0, 8u, 5u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x4Cu).v0, 13u, 1u);
    put16(game, settings + 0x28u, get_keeping_high(0x50u).v0);
    put16(game, settings + 0x2Au, get(0x54u).v0);
    set_setting_bits_r01(game, settings, get(0x58u).v0, 14u, 1u);
    const GuestResult r5c = get_keeping_high(0x5Cu);
    put(game, settings + 0x8u, r5c.v0);
    put(game, settings + 0xCu, r5c.v1);
    put16(game, settings + 0x2Cu, get(0x60u).v0);
    put(game, settings + 0x18u, get(0x64u).v0);
    set_setting_bits_r01(game, settings, get(0x68u).v0, 18u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x6Cu).v0, 15u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x70u).v0, 19u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x78u).v0, 20u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x7Cu).v0, 21u, 1u);
    const GuestResult r80 = get_keeping_high(0x80u);
    put(game, settings + 0x10u, r80.v0);
    put(game, settings + 0x14u, r80.v1);
    const GuestResult r84 = get(0x84u);
    const u32 low = r84.v0;
    const u32 high = r84.v1;
    put(game, settings + 0x38u, low);
    put(game, frame.at(0x4u), high);
    put(game, frame.at(0x14u), high);
    put(game, frame.at(0x10u), low);
    put(game, frame.at(0x0u), low);
    const u32 table = word(game, source);
    put(game, settings + 0x3Cu, call_pointer(game, word(game, table + 0x88u), {source, 0u, table}).v0);
    put(game, settings + 0x30u, get(0x74u).v0);
}

} // namespace gt::game
