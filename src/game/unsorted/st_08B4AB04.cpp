// Structured rewrites of functions from 08B4AB04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4AB04 {

using namespace gt::game::structured;

// Creates the object at self+8 when absent (0x44 bytes, vtable 0x08CDBAB8, fields zeroed); then sets bytes 0x2E / 0x2C at
// +0x11 / +0x12, the word at 0x08C95FF4 at +0x30 / +0x34, the pointer 0x08C95DF8 at +8 / +0x14 / +0x1C / +0x24, zeroes the
// rest and copies the 11 bytes of the table at 0x08CE0E18 to +0x38. v0 = table + 10.
void func_08B60910(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = argument(ctx, 0);
    u32 object = word(rt, self + 8u);
    if (object == 0u) {
        object = call(rt, ctx, 0x08B62344u, {0x44u});
        put8(rt, object + 0x11u, 0u);
        put8(rt, object + 0x12u, 0u);
        put(rt, object + 0x30u, 0u);
        put(rt, object + 0x34u, 0u);
        put(rt, object, 0x08CDBAB8u);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0xCu, 0u);
        put8(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put(rt, object + 0x24u, 0u);
        put(rt, object + 0x28u, 0u);
        put(rt, object + 0x2Cu, 0u);
        put8(rt, object + 0x43u, 0u);
        put(rt, self + 8u, object);
    }
    put8(rt, object + 0x11u, 0x2Eu);
    const u32 text = unaligned_word(rt, 0x08C95FF4u);
    put8(rt, object + 0x12u, 0x2Cu);
    put(rt, object + 0x30u, text);
    put(rt, object + 0x24u, 0x08C95DF8u);
    put(rt, object + 0x34u, text);
    put(rt, object + 8u, 0x08C95DF8u);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x14u, 0x08C95DF8u);
    put(rt, object + 0x18u, 0u);
    put(rt, object + 0x1Cu, 0x08C95DF8u);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    u32 last_entry = 0u;
    for (u32 index = 0u; index != 0xBu; ++index) {
        last_entry = word(rt, 0x08CE0E18u) + index;
        put8(rt, word(rt, self + 8u) + 0x38u + index, u8_at(rt, last_entry));
    }
    give(ctx, last_entry);
}

// Same as 08B60910 with the vtable 0x08CDBAC8 for the new object (0x44 bytes, fields zeroed); copies 11 table bytes to +0x38.
void func_08B60C98(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = argument(ctx, 0);
    u32 object = word(rt, self + 8u);
    if (object == 0u) {
        object = call(rt, ctx, 0x08B62344u, {0x44u});
        put8(rt, object + 0x11u, 0u);
        put8(rt, object + 0x12u, 0u);
        put(rt, object + 0x30u, 0u);
        put(rt, object + 0x34u, 0u);
        put(rt, object, 0x08CDBAC8u);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0xCu, 0u);
        put8(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put(rt, object + 0x24u, 0u);
        put(rt, object + 0x28u, 0u);
        put(rt, object + 0x2Cu, 0u);
        put8(rt, object + 0x43u, 0u);
        put(rt, self + 8u, object);
    }
    put8(rt, object + 0x11u, 0x2Eu);
    const u32 text = unaligned_word(rt, 0x08C95FF4u);
    put8(rt, object + 0x12u, 0x2Cu);
    put(rt, object + 0x30u, text);
    put(rt, object + 0x24u, 0x08C95DF8u);
    put(rt, object + 0x34u, text);
    put(rt, object + 8u, 0x08C95DF8u);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x14u, 0x08C95DF8u);
    put(rt, object + 0x18u, 0u);
    put(rt, object + 0x1Cu, 0x08C95DF8u);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    u32 last_entry = 0u;
    for (u32 index = 0u; index != 0xBu; ++index) {
        last_entry = word(rt, 0x08CE0E18u) + index;
        put8(rt, word(rt, self + 8u) + 0x38u + index, u8_at(rt, last_entry));
    }
    give(ctx, last_entry);
}

} // namespace st_08B4AB04
} // namespace gt::game

GT_DECOMP(0x08B60910u, gt::game::st_08B4AB04::func_08B60910, gt::ReturnKind::Word);
GT_DECOMP(0x08B60C98u, gt::game::st_08B4AB04::func_08B60C98, gt::ReturnKind::Word);
