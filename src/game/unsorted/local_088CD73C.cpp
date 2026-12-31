// Functions that share the helpers of this file.
#include "gt/types/0888.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x088CD73Cu, fill_settings_from_source, Void, (Game &game, Ptr<Object_0888A2A8> settings, Ptr<Object_08867D0C_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    const auto remember = [&](const GuestResult &result) {
        low_word_before(game, result.v0);
        high_word_before(game, result.v1);
    };
    const auto get = [&](u32 slot) {
        const GuestResult result = call_virtual(game, source, slot, {source});
        remember(result);
        return result;
    };
    // These getters are reached through the table pointer, so the second result word keeps what it held before the call.
    const auto get_keeping_high = [&](u32 slot) {
        const Ptr<Object_088CD73C_table> table = source->method_table;
        const GuestResult result = call_pointer(game, word(game, table + slot), {source, table});
        remember(result);
        return result;
    };
    settings->f24 = get(0x8u).v0;
    settings->f25 = get(0xCu).v0;
    settings->f26 = get(0x10u).v0;
    settings->f27 = get(0x14u).v0;
    const GuestResult pair_38 = get(0x38u);
    settings->f0 = pair_38.v0;
    settings->f4 = pair_38.v1;
    settings->f34 = get(0x3Cu).v0;
    set_setting_bits_r01(game, settings, get(0x40u).v0, 16u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x44u).v0, 17u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x48u).v0, 8u, 5u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x4Cu).v0, 13u, 1u);
    settings->f28 = get_keeping_high(0x50u).v0;
    settings->f2A = get(0x54u).v0;
    set_setting_bits_r01(game, settings, get(0x58u).v0, 14u, 1u);
    const GuestResult pair_5c = get_keeping_high(0x5Cu);
    settings->f8 = pair_5c.v0;
    settings->fC = pair_5c.v1;
    settings->f2C = get(0x60u).v0;
    settings->f18 = get(0x64u).v0;
    set_setting_bits_r01(game, settings, get(0x68u).v0, 18u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x6Cu).v0, 15u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x70u).v0, 19u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x78u).v0, 20u, 1u);
    set_setting_bits_r01(game, settings, get_keeping_high(0x7Cu).v0, 21u, 1u);
    const GuestResult pair_80 = get_keeping_high(0x80u);
    settings->f10 = pair_80.v0;
    settings->f14 = pair_80.v1;
    const GuestResult pair_84 = get(0x84u);
    const u32 low = pair_84.v0;
    const u32 high = pair_84.v1;
    settings->f38 = low;
    local_4 = high;
    local_14 = high;
    local_10 = low;
    local_0 = low;
    const Ptr<Object_088CD73C_table> table = source->method_table;
    settings->f3C = call_pointer(game, table->fill_settings_callback, {source, 0u, table}).v0;
    settings->f30 = get(0x74u).v0;
}

} // namespace gt::game
