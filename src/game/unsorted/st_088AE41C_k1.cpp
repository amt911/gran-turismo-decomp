// Structured rewrites of functions from 088AE41C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AE41C_k1 {

using namespace gt::game::structured;

namespace {

// Inserts the low `size` bits of value at `position` of the flag word at settings + 0x34; v1 is left holding the new word.
static void set_setting_bits_r01(Runtime &rt, AllegrexContext &ctx, u32 settings, u32 value, unsigned position, unsigned size) {
    const u32 flags = with_bit_field(word(rt, settings + 0x34u), value, position, size);
    put(rt, settings + 0x34u, flags);
    give_pair(ctx, value, flags);
}

} // namespace

// Fills a settings record (argument 0) from the virtual getters of a source object (argument 1).
void func_088CD73C(Runtime &rt, AllegrexContext &ctx) {
    const u32 settings = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const auto get = [&](u32 slot) { return call_virtual(rt, ctx, source, slot, {source}); };
    // These getters are reached through a1, so v1 (the second result word) keeps what it held before the call.
    const auto get_keeping_high = [&](u32 slot) {
        const u32 table = word(rt, source);
        return call_pointer(rt, ctx, word(rt, table + slot), {source, table});
    };
    put8(rt, settings + 0x24u, get(0x8u));
    put8(rt, settings + 0x25u, get(0xCu));
    put8(rt, settings + 0x26u, get(0x10u));
    put8(rt, settings + 0x27u, get(0x14u));
    put(rt, settings, get(0x38u));
    put(rt, settings + 0x4u, given_high(ctx));
    put8(rt, settings + 0x34u, get(0x3Cu));
    set_setting_bits_r01(rt, ctx, settings, get(0x40u), 16u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x44u), 17u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x48u), 8u, 5u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x4Cu), 13u, 1u);
    put16(rt, settings + 0x28u, get_keeping_high(0x50u));
    put16(rt, settings + 0x2Au, get(0x54u));
    set_setting_bits_r01(rt, ctx, settings, get(0x58u), 14u, 1u);
    put(rt, settings + 0x8u, get_keeping_high(0x5Cu));
    put(rt, settings + 0xCu, given_high(ctx));
    put16(rt, settings + 0x2Cu, get(0x60u));
    put(rt, settings + 0x18u, get(0x64u));
    set_setting_bits_r01(rt, ctx, settings, get(0x68u), 18u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x6Cu), 15u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x70u), 19u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x78u), 20u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x7Cu), 21u, 1u);
    put(rt, settings + 0x10u, get_keeping_high(0x80u));
    put(rt, settings + 0x14u, given_high(ctx));
    const u32 low = get(0x84u);
    const u32 high = given_high(ctx);
    put(rt, settings + 0x38u, low);
    put(rt, frame.at(0x4u), high);
    put(rt, frame.at(0x14u), high);
    put(rt, frame.at(0x10u), low);
    put(rt, frame.at(0x0u), low);
    const u32 table = word(rt, source);
    put(rt, settings + 0x3Cu, call_pointer(rt, ctx, word(rt, table + 0x88u), {source, 0u, table}));
    put(rt, settings + 0x30u, get(0x74u));
}

} // namespace st_088AE41C_k1
} // namespace gt::game

GT_DECOMP(0x088CD73Cu, gt::game::st_088AE41C_k1::func_088CD73C, gt::ReturnKind::Word);
