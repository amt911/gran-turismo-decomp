// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CA2BC_r2011 {

using namespace gt::game::structured;

// (self, kind, low, high, radius, extra, point_out, normal_out): asks the world object at self + 0xC for a contact probe
// (frame + 0x38: mode 3, sub-kind 2 when kind == 4 else 0, contact kind from method +0x24 or 6) and runs its query with
// the 64-bit candidate at frame + 0x30. The listener at self + 0x14 may accept (frame + 0x2C cleared): point_out + 4
// becomes the hit y, normal_out (when given) the normal at frame + 0x18 normalised, and the accepted pair is returned;
// on rejection up to three candidates are tried (low/high, then frame + 0x58, then frame + 0x90). v0:v1 = the pair.
void func_088CA2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    u32 low = argument(ctx, 2);
    u32 high = argument(ctx, 3);
    const float radius = float_argument(ctx, 0);
    const float extra = float_argument(ctx, 1);
    const u32 point_out = argument(ctx, 4);
    const u32 normal_out = argument(ctx, 5);
    GuestFrame frame(ctx, 0xE0u);
    const Saved saved(rt, ctx, frame,
                      {{31u, 0xC4u}, {30u, 0xC0u}, {23u, 0xBCu}, {22u, 0xB8u}, {21u, 0xB4u}, {20u, 0xB0u},
                       {19u, 0xACu}, {18u, 0xA8u}, {17u, 0xA4u}, {16u, 0xA0u}});
    put(rt, frame.at(0x38u), 3u);
    put(rt, frame.at(0x3Cu), kind == 4u ? 2u : 0u);
    const u32 world = word(rt, self + 0xCu);
    if (call_virtual(rt, ctx, world, 0x18u, {world}) != 0u) {
        const u32 queried = word(rt, self + 0xCu);
        put(rt, frame.at(0x40u), call_virtual(rt, ctx, queried, 0x24u, {queried, kind}));
    } else {
        put(rt, frame.at(0x40u), 6u);
    }
    const u32 querier = word(rt, self + 0xCu);
    put(rt, frame.at(0x48u), bits_of(extra));
    put(rt, frame.at(0x44u), 0u);
    put(rt, frame.at(0x4Cu), 0u);
    const u32 helper = call_virtual(rt, ctx, querier, 0x1Cu, {querier});
    call_virtual(rt, ctx, helper, 8u, {helper, word(rt, self + 0xCu), frame.at(0x38u)});
    const float y = -float_at(rt, frame.at(0x64u));
    const float x = float_at(rt, frame.at(0x60u));
    const float z = float_at(rt, frame.at(0x68u));
    const u32 first_low = word(rt, frame.at(0x50u));
    const u32 first_high = word(rt, frame.at(0x54u));
    const u32 second_low = word(rt, frame.at(0x58u));
    const u32 second_high = word(rt, frame.at(0x5Cu));
    put(rt, frame.at(0x90u), first_low);
    call(rt, ctx, 0x089545BCu, {frame.at(0u)});
    put(rt, frame.at(0x94u), first_high);
    put8(rt, frame.at(0x2Cu), 1u);
    put_float(rt, frame.at(4u), radius);
    put_float(rt, point_out, x);
    put_float(rt, point_out + 8u, y);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(8u), y);
    for (u32 attempt = 0u; attempt < 3u; ++attempt) {
        if (attempt == 1u) {
            put(rt, frame.at(0x30u), second_low);
            put(rt, frame.at(0x34u), second_high);
        } else if (attempt == 2u) {
            put(rt, frame.at(0x30u), word(rt, frame.at(0x90u)));
            put(rt, frame.at(0x34u), word(rt, frame.at(0x94u)));
        } else {
            put(rt, frame.at(0x30u), low);
            put(rt, frame.at(0x34u), high);
        }
        const u32 listener = word(rt, self + 0x14u);
        if (listener != 0u) call_virtual(rt, ctx, listener, 0x18u, {listener, frame.at(0u)});
        if (u8_at(rt, frame.at(0x2Cu)) == 0u) {
            const u32 reflect_y = word(rt, frame.at(0xCu));
            low = word(rt, frame.at(0x30u));
            high = word(rt, frame.at(0x34u));
            put(rt, point_out + 4u, reflect_y);
            if (normal_out != 0u) {
                put(rt, frame.at(0x3Cu), word(rt, frame.at(0x1Cu)));
                put(rt, frame.at(0x38u), word(rt, frame.at(0x18u)));
                put(rt, frame.at(0x40u), word(rt, frame.at(0x20u)));
                put(rt, frame.at(0x44u), 0u);
                const float squared = call_float(rt, ctx, 0x08B4A744u, {frame.at(0x38u)});
                const float scale = 1.0f / std::sqrt(squared);
                call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x38u)}, {scale});
                put_float(rt, normal_out + 4u, float_at(rt, frame.at(0x3Cu)));
                put_float(rt, normal_out, float_at(rt, frame.at(0x38u)));
                put_float(rt, normal_out + 8u, float_at(rt, frame.at(0x40u)));
            }
            break;
        }
        if (attempt == 2u) {
            put_float(rt, point_out + 4u, z);
            if (normal_out != 0u) {
                put_float(rt, normal_out + 4u, 1.0f);
                put(rt, normal_out + 8u, 0u);
                put(rt, normal_out, 0u);
            }
        }
    }
    give_pair(ctx, low, high);
}

// (self, destination): size = 0x088D4808(self); when size > 0x60 memset(destination, 0, size); copies the 0x60 bytes at
// *(self) to destination; v0 = destination + size.
void func_088D5028(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 size = call(rt, ctx, 0x088D4808u, {self});
    if (signed_of(size) > 0x60) call(rt, ctx, guest::memset, {destination, 0u, size});
    const u32 source = word(rt, self);
    for (u32 offset = 0u; offset < 0x60u; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
    give(ctx, destination + size);
}

// Returns the byte-swapped halfword at +0x66 of the table behind object a0, at entry a1, sign-extended.
void func_088D61C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    const u32 entry = table + argument(ctx, 1) * 2u;
    const u32 halfword = u16_at(rt, entry + 0x66u);
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s16>((halfword << 16) | (halfword >> 16)))));
}

} // namespace st_088CA2BC_r2011
} // namespace gt::game

GT_DECOMP(0x088CA2BCu, gt::game::st_088CA2BC_r2011::func_088CA2BC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088D5028u, gt::game::st_088CA2BC_r2011::func_088D5028, gt::ReturnKind::Word);
GT_DECOMP(0x088D61C4u, gt::game::st_088CA2BC_r2011::func_088D61C4, gt::ReturnKind::Word);
