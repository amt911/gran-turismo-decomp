// Functions that share the helpers of this file.
#include "gt/functions/0887.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_shared(Game &game, u32 object) {
    if (!own_count_down(game, object + 4u)) return;
    {
        const u32 table = word(game, object);
        const u32 function = word(game, table + 8u);
        const GuestResult result = call_pointer(game, function, {object});
    }
    if (own_count_down(game, object + 8u)) {
                                                  const u32 table = word(game, object);
                                                  const u32 function = word(game, table + 0xCu);
                                                  const GuestResult result = call_pointer(game, function, {object});
                                              }
}

} // namespace

// func_08876664(self = a0): fills five pairs of shared pointers (self + 4 .. + 0x28): each pair is a 0x38-byte
// object (vtable 0x08CBFCF8, the empty wide-string data 0x08D7529C at +0xC / +0x10 / +0x30) and a 0x10-byte
// control block (vtable 0x08CBFD78, counts 1 / 1) pointing back at it; func_08B8E380 links the pair, the previous
// pair is released. v0 = 5.
GT_FUNCTION(0x08876664u, func_08876664, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    constexpr u32 kEmptyData = 0x08D75298u + 0xCu;

    put(game, self, 0u);
    for (u32 offset = 4u; offset <= 0x28u; offset += 4u) put(game, self + offset, 0u);

    u32 pair_value = self + 4u;
    u32 index = 0;
    do {
        const u32 object = static_cast<u32>(func_08B62344(game, 0x38u));
        put(game, object, 0x08CBFD38u);
        put(game, object + 0x04u, 0u);
        put(game, object + 0x08u, 0u);
        put(game, object + 0x0Cu, kEmptyData);
        put(game, object + 0x10u, kEmptyData);
        put(game, object + 0x14u, 0u);
        put(game, object + 0x18u, 0u);
        put(game, object + 0x1Cu, 0u);
        put(game, object + 0x20u, 0u);
        put8(game, object + 0x24u, 0u);
        put8(game, object + 0x25u, 0u);
        const u32 flags = word(game, object + 0x24u);
        put(game, object, 0x08CBFCF8u);
        put(game, object + 0x24u, flags & ~0x00010000u);  // ins v0, zero, 16, 1
        put(game, object + 0x30u, kEmptyData);

        put(game, frame.at(0u), object);
        const u32 control = static_cast<u32>(func_08B62344(game, 0x10u));
        put(game, control, 0x08CBFD78u);
        put(game, control + 0x04u, 1u);
        put(game, control + 0x08u, 1u);
        put(game, control + 0x0Cu, object);
        put(game, frame.at(4u), control);
        func_08B8E380(game, frame.at(4u), object, object);

        const u32 old_object = word(game, pair_value);
        const u32 old_control = word(game, pair_value + 4u);
        put(game, pair_value, object);
        put(game, pair_value + 4u, control);
        put(game, frame.at(0u), old_object);
        put(game, frame.at(4u), old_control);
        if (old_control != 0u) {
            if (own_count_down(game, old_control + 4u)) {
                {
                    const u32 table = word(game, old_control);
                    const u32 function = word(game, table + 8u);
                    const u32 result = call_pointer(game, function, {old_control}).v0;
                }
                if (own_count_down(game, old_control + 8u)) {
                                                                   const u32 table = word(game, old_control);
                                                                   const u32 function = word(game, table + 0xCu);
                                                                   const u32 result = call_pointer(game, function, {old_control}).v0;
                                                               }
            }
        }
        index += 1;
        pair_value += 8u;
    } while (index != 5u);
    return 5u;
}

// func_08B905CC(self = a0): destructor of the shared-pointer list: func_08B8FE44(self + 0x20 word, self + 0x24 word,
// frame) runs first, func_08B35254 frees the +0x20 object, then the four owned controls at +0x1C / +0x14 / +0xC / +4
// are released in that order. Return value left as the original leaves it.
GT_FUNCTION(0x08B905CCu, func_08B905CC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);

    func_08B8FE44(game, word(game, self + 0x20u), word(game, self + 0x24u), sp);
    const u32 object = word(game, self + 0x20u);
    if (object != 0u) gt_libc_free(game, object);

    u32 owned = word(game, self + 0x1Cu);
    if (owned != 0u) release_shared(game, owned);
    owned = word(game, self + 0x14u);
    if (owned != 0u) release_shared(game, owned);
    owned = word(game, self + 0x0Cu);
    if (owned != 0u) release_shared(game, owned);
    owned = word(game, self + 0x04u);
    if (owned != 0u) release_shared(game, owned);
}

} // namespace gt::game
