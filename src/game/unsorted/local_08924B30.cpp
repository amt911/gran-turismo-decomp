// Functions that share the helpers of this file.
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

GuestResult call_virtual_v1(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(game, object);
    const u32 target = word(game, table + slot);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, arguments, {});
    return result;
}

} // namespace

// 0x08924B30 (a0 = this, a2, a3): a constructor. Base init 0x08925FE4(this), the vtable 0x08CC5FC0 at +0, ten sub-objects initialised
// by 0x089263EC (offsets 0x10, 0x3C, 0x68, 0x94, 0xC0, 0xEC, 0x118, 0x144, 0x174, 0x1A0) each followed by its vtable word, six
// records of 0x2C at +0x1E0 and +0x264 by 0x08926398, a2 / a3 at +8 / +0xC, 0x08926488 on four of the members, 0x08926514 on
// +0x118 / +0x174 with a table chosen by a3 == 2, then a virtual call (slot 8) on the six records; ends with +0x1D0..+0x1DC zeroed, v0 = this + 0x1D0.
GT_FUNCTION(0x08924B30u, func_08924B30, Void, (Game &game, u32 self, u32 a1, u32 arg_c, u32 arg_d)) {
    Frame frame(game, 0x40u);
    func_08925FE4(game, self, a1);
    put(game, self, 0x08CC5FC0u);
    constexpr u32 kPlain = 0x08CC61C0u;
    constexpr u32 kAlt = 0x08CC6150u;
    constexpr u32 kBase = 0x08CC6198u;
    func_089263EC(game, self + 0x10u);
    put(game, self + 0x10u, kPlain);
    func_089263EC(game, self + 0x3Cu);
    put(game, self + 0x3Cu, kPlain);
    func_089263EC(game, self + 0x68u);
    put(game, self + 0x68u, kPlain);
    func_089263EC(game, self + 0x94u);
    put(game, self + 0x94u, kPlain);
    func_089263EC(game, self + 0xC0u);
    put(game, self + 0xC0u, kPlain);
    func_089263EC(game, self + 0xECu);
    put(game, self + 0xECu, kPlain);
    func_089263EC(game, self + 0x118u);
    put(game, self + 0x118u, kBase);
    func_089263EC(game, self + 0x144u);
    put(game, self + 0x144u, kAlt);
    func_089263EC(game, self + 0x174u);
    put(game, self + 0x174u, kBase);
    func_089263EC(game, self + 0x1A0u);
    put(game, self + 0x1A0u, kAlt);
    for (u32 record = 0; record < 3u; ++record) func_08926398(game, self + 0x1E0u + 0x2Cu * record);
    for (u32 record = 0; record < 3u; ++record) func_08926398(game, self + 0x264u + 0x2Cu * record);
    put(game, self + 8u, arg_c);
    put(game, self + 0xCu, arg_d);
    constexpr u32 kText = 0x08CDDC60u;
    func_08926488(game, self + 0x10u, kText, 1u);
    func_08926488(game, self + 0x3Cu, kText, 1u);
    func_08926488(game, self + 0xC0u, kText, 1u);
    func_08926488(game, self + 0xECu, kText, 1u);
    const u32 text_b = arg_d == 2u ? 0x08CDDC18u : 0x08CDDC30u;
    func_08926514(game, self + 0x118u, text_b, 1u);
    func_08926514(game, self + 0x174u, text_b, 1u);
    for (u32 record = 0; record < 3u; ++record) {
        const u32 first = self + 0x1E0u + 0x2Cu * record;
        call_virtual_v1(game, first, 8u, {first, 0x08CDDC00u, 1u});
        const u32 second = self + 0x264u + 0x2Cu * record;
        call_virtual_v1(game, second, 8u, {second, 0x08CDDBE8u, 1u});
    }
    const u32 block = self + 0x1D0u;
    put(game, block, 0u);
    put(game, block + 0xCu, 0u);
    put(game, block + 4u, 0u);
    put(game, block + 8u, 0u);
}

} // namespace gt::game
