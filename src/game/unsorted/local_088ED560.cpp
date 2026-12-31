// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 reset_state(Game &game, u32 self) {
    GT_FRAME(0x10u);
    gt_libc_memset(game, self + 0x4u, 0u, 0xA0u);
    put(game, self + 0x548u, 0xFFFFFFFFu);
    put(game, self + 0x54Cu, 0xFFFFFFFFu);
    put(game, self + 0x530u, 0u);
    func_088EF408(game);
    put8(game, self + 0x525u, 1u);
    put(game, self + 0x53Cu, 0u);
    put(game, self + 0x540u, 0u);
    put(game, self + 0x4ECu, 0u);
    put(game, self + 0x4F0u, 0u);
    put8(game, self + 0x524u, 1u);
    put(game, self + 0x208u, 0u);
    put(game, self + 0x20Cu, 0u);
    put(game, self + 0x51Cu, 0u);
    for (const u32 offset : {0x520u, 0x522u, 0x523u, 0x554u, 0x526u, 0x527u}) put8(game, self + offset, 0u);
    put(game, self + 0x200u, 0u);
    put(game, self + 0x518u, 0u);
    for (const u32 offset : {0x528u, 0x529u, 0x52Au}) put8(game, self + offset, 0u);
    put16(game, self + 0x128u, 0xFFFFu);
    const u32 first_entry = self + 0x128u;
    put(game, first_entry + 0x8u, 0u);
    put(game, first_entry + 0xCu, 0u);
    put16(game, first_entry + 0x2u, 0u);
    put(game, first_entry + 0x4u, 0u);
    put(game, self + 0x500u, 0u);
    put(game, self + 0x504u, 0u);
    put8(game, self + 0x52Bu, 0u);
    put8(game, self + 0x52Cu, 0u);
    put(game, self + 0x124u, 0u);
    put(game, self + 0x550u, 0u);
    const u32 second_entry = self + 0x178u;
    put(game, second_entry + 0x8u, 0u);
    put(game, second_entry + 0xCu, 0u);
    put16(game, second_entry + 0x2u, 0u);
    put(game, second_entry + 0x4u, 0u);
    put(game, self + 0x510u, 0xFFFFFFFFu);
    put8(game, self + 0x52Du, 0xFFu);
    put8(game, self + 0x52Eu, 0xFFu);
    put16(game, self + 0x178u, 0xFFFFu);
    put(game, self + 0x4E0u, 0u);
    put(game, self + 0x4E4u, 0u);
    put8(game, self + 0x514u, 0u);
    put8(game, self + 0x52Fu, 0xFFu);
    put(game, self + 0x4E8u, 0u);
    zero_embedded_object_state(game, self + 0x4C0u);
    for (u32 slot = 0; slot < 4u; ++slot) {
        const u32 pair_value = self + 8u * slot;
        put(game, pair_value + 0x468u, 0u);
        put(game, pair_value + 0x46Cu, 0u);
        put(game, pair_value + 0x488u, 0u);
        put(game, pair_value + 0x48Cu, 0u);
        const u32 flags = self + slot;
        put8(game, flags + 0x210u, 0u);
        put8(game, flags + 0x460u, 0u);
        put8(game, flags + 0x4B0u, 0u);
        put8(game, flags + 0x4B4u, 0xFFu);
        put8(game, flags + 0x4ACu, 0u);
        put8(game, flags + 0x4B8u, 0u);
        put(game, self + 0x28u + 0x28u * slot, 0u);
        put8(game, flags + 0x4A8u, 0xFFu);
    }
    return func_088EEEB0(game, word(game, self + 0x118u));
}

} // namespace

GT_FUNCTION(0x088ED560u, reset_and_configure_object, Void, (Game &game, Ptr<Object_088EB410> self)) {
    const Ptr<Object_088E49C8_1> result = reset_state(game, self);
    func_088ECB0C(game, self, result);
}

} // namespace gt::game
