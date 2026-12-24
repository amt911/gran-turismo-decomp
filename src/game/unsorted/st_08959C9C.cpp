// Structured rewrites of functions from 08959C9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08959C9C {

using namespace gt::game::structured;

// Clears self through 0x0895E63C, then for a non-zero low byte of `mode` fills self from the 0x08CDE6xx tables while the
// flag 0x08CF35EE is set and, for a valid ordered 9-byte `record`, writes its scaled fields into self and answers 1.
// a0 = self, a1 = record, a2 = mode. Other exits leave 0x08CF0000 (mode 0 or b0 == 0 unflagged), the last table byte
// (b0 == 0 flagged) or 0 (failed order checks) in v0.
void func_0895E6A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    call(rt, ctx, 0x0895E63Cu, {self, record, mode});
    if ((mode & 0xFFu) == 0u) {
        give(ctx, 0x08CF0000u);
        return;
    }

    constexpr float kThousandth = 0.001f;
    constexpr float kHundredth = 0.01f;
    constexpr float kNegHundredth = -0.01f;
    const float tiny = float_of(0x38D5FEBFu);
    constexpr float kTenThousand = 10000.0f;
    constexpr float kNegTenThousand = -10000.0f;

    u32 result = 0x08CF0000u;
    if (u8_at(rt, 0x08CF35EEu) != 0u) {
        put_float(rt, self + 0x30u, static_cast<float>(s16_at(rt, 0x08CDE6FEu)) * kThousandth);
        put_float(rt, self + 0x34u, static_cast<float>(s16_at(rt, 0x08CDE6FCu)) * kThousandth);
        put_float(rt, self + 0x38u, static_cast<float>(s16_at(rt, 0x08CDE6FAu)) * kThousandth);
        put_float(rt, self + 0x3Cu, static_cast<float>(s16_at(rt, 0x08CDE6F8u)) * kThousandth);
        put_float(rt, self + 0x40u, static_cast<float>(s16_at(rt, 0x08CDE6F6u)) * kThousandth);
        put_float(rt, self + 0x44u, static_cast<float>(s16_at(rt, 0x08CDE6F4u)) * kThousandth);
        put_float(rt, self + 0x48u, static_cast<float>(s16_at(rt, 0x08CDE6F2u)) * kThousandth);
        put_float(rt, self + 0x4Cu, static_cast<float>(s16_at(rt, 0x08CDE6F0u)) * kThousandth * tiny);
        put_float(rt, self + 0x50u, static_cast<float>(u8_at(rt, 0x08CDE6EFu)) * kNegHundredth);
        put_float(rt, self + 0x54u, static_cast<float>(u8_at(rt, 0x08CDE6EEu)) * kHundredth);
        put_float(rt, self + 0x58u, static_cast<float>(u8_at(rt, 0x08CDE6EDu)) * kHundredth);
        put_float(rt, self + 0x60u, 1.0f);
        put_float(rt, self + 0x5Cu, static_cast<float>(u8_at(rt, 0x08CF35EDu)) * kHundredth);
        put8(rt, self + 0x69u, 1u);
        put_float(rt, self + 0x64u, static_cast<float>(u8_at(rt, 0x08CDE6ECu)) * kHundredth);
        result = u8_at(rt, 0x08CDE6ECu);
    }

    const u32 b0 = u8_at(rt, record);
    if (b0 == 0u) {
        give(ctx, result);
        return;
    }
    const u32 b7 = u8_at(rt, record + 7u);
    if (!(b7 < b0)) {
        give(ctx, 0u);
        return;
    }
    const u32 b8 = u8_at(rt, record + 8u);
    const u32 b1 = u8_at(rt, record + 1u);
    if (!(b8 < b1)) {
        give(ctx, 0u);
        return;
    }
    if (!(u8_at(rt, record + 5u) < b7)) {
        give(ctx, 0u);
        return;
    }
    if (!(u8_at(rt, record + 6u) < b8)) {
        give(ctx, 0u);
        return;
    }
    if (!(u8_at(rt, record + 2u) < b1)) {
        give(ctx, 0u);
        return;
    }

    put_float(rt, self + 0x18u, static_cast<float>(b0) * kTenThousand);
    put_float(rt, self + 0x1Cu, static_cast<float>(b1) * kHundredth);
    put_float(rt, self + 0x20u, static_cast<float>(100u - u8_at(rt, record + 2u)) * kHundredth);
    if (u8_at(rt, self + 0x69u) == 0u) {
        put_float(rt, self + 0x00u, static_cast<float>(u8_at(rt, record + 3u)) * kNegTenThousand);
        put_float(rt, self + 0x04u, static_cast<float>(u8_at(rt, record + 4u)) * kHundredth);
    } else {
        put(rt, self + 0x00u, 0u);
        put(rt, self + 0x04u, 0u);
    }
    put_float(rt, self + 0x08u, static_cast<float>(u8_at(rt, record + 5u)) * kTenThousand);
    put_float(rt, self + 0x0Cu, static_cast<float>(u8_at(rt, record + 6u)) * kHundredth);
    put_float(rt, self + 0x10u, static_cast<float>(u8_at(rt, record + 7u)) * kTenThousand);
    put_float(rt, self + 0x14u, static_cast<float>(u8_at(rt, record + 8u)) * kHundredth);
    const u32 table = 0x08CDE508u;
    put_float(rt, self + 0x24u, static_cast<float>(u8_at(rt, table + 0x10Au)) / 100.0f);
    put8(rt, self + 0x68u, 1u);
    put_float(rt, self + 0x28u, static_cast<float>(u8_at(rt, table + 0x10Eu)) / 100.0f);
    put_float(rt, self + 0x2Cu, static_cast<float>(u8_at(rt, table + 0x10Fu)) / -100.0f);
    give(ctx, 1u);
}

// Fills the float block at object from the bytes and halfwords of record: [4] = byte1 * 0.01 * deg, [8] = byte2 * 100,
// [0xC] = byte3, [0x14] = half4 * 1000, [0x18] = half6 * 1000, [0x20] = a3, [0x1C] = 0; 0x08946734(object + 0x24, 2,
// object + 0x14, object + 0x1C, 0, 0); [0x10] = 1 / a3, [0x34] = a2 + a3, [0x30] = 0, [0x38] = byte8 / 100, [0x3C] = byte9
// / 100; 0x08946734(object + 0x40, 2, object + 0x30, object + 0x38, 0, 0); [0x4C] = byteA * deg / 100, [0x50] = byteB *
// deg / 100; tail-calls 0x08946734(object + 0x54, 2, object + 0x30, object + 0x4C, 0, 0).
void func_0895EEF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const float thousand = float_of(0x447A0000u);
    const float degrees = float_of(0x3C8EFA35u);
    const float hundred = 100.0f;
    const auto as_float = [](u32 value) { return static_cast<float>(static_cast<s32>(value)); };
    const float f22 = as_float(arg3);
    const float inverse = 1.0f / f22;
    {
        GuestFrame frame(ctx, 0x30u);
        put_float(rt, object + 4u, psp_mul(psp_mul(as_float(u8_at(rt, record + 1u)), float_of(0x3C23D70Au)), degrees));
        put_float(rt, object + 8u, psp_mul(as_float(u8_at(rt, record + 2u)), hundred));
        put_float(rt, object + 0xCu, as_float(u8_at(rt, record + 3u)));
        put(rt, object + 0x1Cu, 0u);
        put_float(rt, object + 0x14u, psp_mul(as_float(static_cast<u32>(s16_at(rt, record + 4u))), thousand));
        put_float(rt, object + 0x20u, f22);
        put_float(rt, object + 0x18u, psp_mul(as_float(static_cast<u32>(s16_at(rt, record + 6u))), thousand));
        call(rt, ctx, 0x08946734u, {object + 0x24u, 2u, object + 0x14u, object + 0x1Cu, 0u, 0u});
        put(rt, object + 0x30u, 0u);
        put_float(rt, object + 0x34u, as_float(arg3 + arg2));
        put_float(rt, object + 0x10u, inverse);
        put_float(rt, object + 0x38u, as_float(u8_at(rt, record + 8u)) / hundred);
        put_float(rt, object + 0x3Cu, as_float(u8_at(rt, record + 9u)) / hundred);
        call(rt, ctx, 0x08946734u, {object + 0x40u, 2u, object + 0x30u, object + 0x38u, 0u, 0u});
        put_float(rt, object + 0x4Cu, psp_mul(as_float(u8_at(rt, record + 0xAu)), degrees) / hundred);
        put_float(rt, object + 0x50u, psp_mul(as_float(u8_at(rt, record + 0xBu)), degrees) / hundred);
        tail_call(ctx, 0x08946734u, {object + 0x54u, 2u, object + 0x30u, object + 0x4Cu, 0u, 0u});
    }
}

} // namespace st_08959C9C
} // namespace gt::game

GT_DECOMP(0x0895E6A8u, gt::game::st_08959C9C::func_0895E6A8, gt::ReturnKind::Word);
GT_DECOMP(0x0895EEF8u, gt::game::st_08959C9C::func_0895EEF8, gt::ReturnKind::Word);
