// Structured rewrites of functions from 08B5C7D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5C7D0 {

using namespace gt::game::structured;

// Forwards a0 and t1 to 0x08C7464C and returns a0.
void func_08B608A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C7464Cu, {value, argument(ctx, 5)});
    give(ctx, value);
}

// Creates the object at self+8 when absent (0x44 bytes, vtable 0x08CDBAB8, fields zeroed); then sets bytes 0x2E / 0x2C at
// +0x11 / +0x12, the word at 0x08C95FF4 at +0x30 / +0x34, the pointer 0x08C95DF8 at +8 / +0x14 / +0x1C / +0x24, zeroes the
// rest and copies the 11 bytes of the table at 0x08CE0E18 to +0x38. v0 = table + 10.
void func_08B60910(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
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
    const u32 table = word(rt, 0x08CE0E18u);
    u32 index = 0u;
    do {
        put8(rt, object + 0x38u + index, u8_at(rt, table + index));
        index += 1u;
    } while (index != 0xBu);
    give(ctx, table + index - 1u);
}

// Stores the vtable 0x08CDB800 at [self], calls virtual slot +4 of the object at self+8 when set, calls 0x08B5C280(self)
// and tail-calls 0x08B64654(self).
void func_08B60AF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 inner = word(rt, self + 8u);
        put(rt, self, 0x08CDB800u);
        if (inner != 0u) call_virtual(rt, ctx, inner, 4u, {inner});
        call(rt, ctx, 0x08B5C280u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Same as 08B60AF8 with the vtable 0x08CDB838.
void func_08B60C2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 inner = word(rt, self + 8u);
        put(rt, self, 0x08CDB838u);
        if (inner != 0u) call_virtual(rt, ctx, inner, 4u, {inner});
        call(rt, ctx, 0x08B5C280u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Same as 08B60910 with the vtable 0x08CDBAC8 for the new object (0x44 bytes, fields zeroed); copies 11 table bytes to +0x38.
void func_08B60C98(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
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
    const u32 table = word(rt, 0x08CE0E18u);
    u32 index = 0u;
    do {
        put8(rt, object + 0x38u + index, u8_at(rt, table + index));
        index += 1u;
    } while (index != 0xBu);
    give(ctx, table + index - 1u);
}

// Same as 08B60AF8 with the vtable 0x08CDB798.
void func_08B60FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 inner = word(rt, self + 8u);
        put(rt, self, 0x08CDB798u);
        if (inner != 0u) call_virtual(rt, ctx, inner, 4u, {inner});
        call(rt, ctx, 0x08B5C280u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// (a0 = object, a1 = byte address, a2 / a3 / t0 = values): 0x08B79794(0, 0), 0x08B7BBF4(first), 0x08B79794(0, object+0x10),
// 0x08B7BC8C(byte address, a2, a3, t0), 0x08B79794(0, second) and 0x08B35254(second); clears the byte at the address when
// the last lookup gave zero. Returns what 0x08B35254 leaves.
void func_08B61010(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), byte_address = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2), arg3 = argument(ctx, 3), arg4 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}});
    const u32 first = call(rt, ctx, 0x08B79794u, {0u, 0u});
    const u32 second = call(rt, ctx, 0x08B7BBF4u, {first});
    call(rt, ctx, 0x08B79794u, {0u, word(rt, object + 0x10u)});
    call(rt, ctx, 0x08B7BC8Cu, {byte_address, arg2, arg3, arg4});
    const u32 result = call(rt, ctx, 0x08B79794u, {0u, second});
    call(rt, ctx, guest::free, {second});
    if (result == 0u) put8(rt, byte_address, 0u);
}

// 0x08B61664(a0, a1, a2), then tail-calls 0x08B61484(result, a1, a2).
void func_08B617A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), second = argument(ctx, 1), third = argument(ctx, 2);
    const u32 found = call(rt, ctx, 0x08B61664u, {first, second, third});
    tail_call(ctx, 0x08B61484u, {found, second, third});
}

// (a0, a1, a2 = count, a3, t0): when count is non-zero, 0x08B61484(0x08B61664(a0), a1, count) is the answer if it differs
// from count; otherwise 0x08B61484(0x08B61664(a0), a3, t0) is added to the total.
void func_08B617E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0), first_pointer = argument(ctx, 1), count = argument(ctx, 2);
    const u32 second_pointer = argument(ctx, 3), second_count = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    u32 total = 0u;
    if (count != 0u) {
        const u32 stream = call(rt, ctx, 0x08B61664u, {target});
        total = call(rt, ctx, 0x08B61484u, {stream, first_pointer, count});
        if (total != count) {
            give(ctx, total);
            return;
        }
    }
    const u32 stream = call(rt, ctx, 0x08B61664u, {target});
    total += call(rt, ctx, 0x08B61484u, {stream, second_pointer, second_count});
    give(ctx, total);
}

} // namespace st_08B5C7D0
} // namespace gt::game

GT_DECOMP(0x08B608A0u, gt::game::st_08B5C7D0::func_08B608A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B60910u, gt::game::st_08B5C7D0::func_08B60910, gt::ReturnKind::Word);
GT_DECOMP(0x08B60AF8u, gt::game::st_08B5C7D0::func_08B60AF8, gt::ReturnKind::Word);
GT_DECOMP(0x08B60C2Cu, gt::game::st_08B5C7D0::func_08B60C2C, gt::ReturnKind::Word);
GT_DECOMP(0x08B60C98u, gt::game::st_08B5C7D0::func_08B60C98, gt::ReturnKind::Word);
GT_DECOMP(0x08B60FA4u, gt::game::st_08B5C7D0::func_08B60FA4, gt::ReturnKind::Word);
GT_DECOMP(0x08B61010u, gt::game::st_08B5C7D0::func_08B61010, gt::ReturnKind::Word);
GT_DECOMP(0x08B617A8u, gt::game::st_08B5C7D0::func_08B617A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B617E4u, gt::game::st_08B5C7D0::func_08B617E4, gt::ReturnKind::Word);
