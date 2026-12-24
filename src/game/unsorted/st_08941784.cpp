// Structured rewrites of functions from 08941784 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08941784 {

using namespace gt::game::structured;

// a0 = object. Calls 0x0894A520(object) and stores (f(+0x6DC) * f(+0x6F8) * 4.0) / f0 at +0x6C0 of word(object + 8).
void func_0894A5BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 8u);
    const float divisor = call_float(rt, ctx, 0x0894A520u, {self});
    const float scale = float_at(rt, owner + 0x6DCu);
    const float factor = float_at(rt, owner + 0x6F8u);
    float result = psp_mul(scale, factor);
    result = psp_mul(result, 4.0f);
    result = result / divisor;
    put_float(rt, owner + 0x6C0u, result);
}

// a0 = object, a1 = second object. Takes a value from 0x0894D048(object, -1, 1) (or -1 for a null object) into
// 0x089466A0(second, value, 1), runs 0x0895FE28(object) and a chain of plug-in initialisers, and tail-calls 0x0893BA0C.
void func_0894D114(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), second = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u) {
            const u32 value = call(rt, ctx, 0x0894D048u, {object, 0xFFFFFFFFu, 0x1u});
            call(rt, ctx, 0x089466A0u, {second, value, 0x1u});
        } else {
            call(rt, ctx, 0x089466A0u, {second, 0xFFFFFFFFu, 0x1u});
        }
        call(rt, ctx, 0x0895FE28u, {object});
        call(rt, ctx, 0x089594D8u);
        call(rt, ctx, 0x0894E678u);
        call(rt, ctx, 0x0895EEF8u, {0x08CF35F0u, 0x08CDE700u, 0x4u, 0x2u});
        call(rt, ctx, 0x08958354u);
        call(rt, ctx, 0x08954898u);
        call(rt, ctx, 0x089513D8u);
        call(rt, ctx, 0x0895871Cu);
        call(rt, ctx, 0x0895B454u);
        call(rt, ctx, 0x089455E0u);
        call(rt, ctx, 0x08954F2Cu);
        call(rt, ctx, 0x08951F24u, {object, 0u});
    }
    tail_call(ctx, 0x0893BA0Cu, {});
}

// (world, i, a, b, source, tint, colour) -> whether car i was loaded: checks i < world->count and the slot from
// 0x0894CF40, binds it (0x089555B4), copies the setup, completes it (0x08957478) and builds it (0x089408D0) with the tint.
void func_0894D2E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 world = argument(ctx, 0), i = argument(ctx, 1);
    const u32 a = argument(ctx, 2), b = argument(ctx, 3);
    const u32 source = argument(ctx, 4), tint = argument(ctx, 5), colour = argument(ctx, 6);
    GuestFrame frame(ctx, 0x6D0u);
    if (!(signed_of(i) < signed_of(word(rt, world + 8u)))) {
        give(ctx, 0u);
        return;
    }
    const u32 slot = call(rt, ctx, 0x0894CF40u, {world, i});
    if (word(rt, slot + 4u) == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, slot + 8u, 0u);
    const u32 index = colour != 0u ? u8_at(rt, colour + 1u) : 255u;
    const u32 kind = call(rt, ctx, 0x0894D2C0u, {a});
    const u32 car = call(rt, ctx, 0x0894CFF8u, {world, i});
    call(rt, ctx, 0x089555B4u, {car, world, i});
    const u32 setup = frame.at(16u);
    for (u32 k = 0u; k < 1680u; k += 4u) put(rt, setup + k, word(rt, source + k));
    const u32 base = call(rt, ctx, 0x0894D048u, {world});
    call(rt, ctx, 0x08957478u, {setup, index, base, 0x08CA22B4u});
    call(rt, ctx, 0x0894BF50u, {frame.at(0u)});
    if (tint != 0u) {
        for (u32 k = 0u; k < 16u; ++k) put8(rt, frame.at(k), u8_at(rt, tint + k));
    }
    call(rt, ctx, 0x089408D0u, {car, setup, kind, b, i, frame.at(0u), 0u, index});
    give(ctx, 1u);
}

// a0 = object, state record = word(object + 8). Raises the limit at record + 0x534 from the manager's count through
// 0x0894F514, returns 0 when bit 2 of byte(record + 7) is clear or the signed byte +3 / byte +0xE is non-zero, else raises
// the limit from a quadratic in the record fields. Returns word(object) in v0.
void func_0894FCA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 base = word(rt, object);
    const u32 record = word(rt, object + 8u);
    const u32 manager = word(rt, base + 0x10u);
    if (manager != 0u) {
        const u32 count = call_virtual(rt, ctx, manager, 0x20u, {manager, u8_at(rt, record)});
        if (signed_of(count) > 0) {
            const float f1 = call_float(rt, ctx, 0x0894F514u, {object, frame.at(0u)},
                                        {psp_mul(static_cast<float>(signed_of(count)), float_of(0x3E8E38E4u))});
            if (f1 < float_at(rt, record + 0x534u)) {
                const bool flag_a = s8_at(rt, record + 0x510u) == 0;
                const bool flag_b = u8_at(rt, record + 0x5F8u) == 0;
                if (flag_a != flag_b) put_float(rt, record + 0x534u, f1);
            }
        }
    }
    if ((u8_at(rt, record + 7u) & 2u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const s32 signed_3 = s8_at(rt, record + 3u);
    if (signed_3 != 0) {
        give(ctx, static_cast<u32>(signed_3));
        return;
    }
    const u32 byte_e = u8_at(rt, record + 0xEu);
    if (byte_e != 0u) {
        give(ctx, byte_e);
        return;
    }
    const float f5 = call_float(rt, ctx, 0x0894F514u, {object, 0u}, {float_at(rt, record + 0x6C4u)});
    const u32 owner = word(rt, object);
    const float level = float_at(rt, record + 0x6C0u);
    const float share = float_at(rt, record + 0x538u);
    float linear = float_at(rt, owner + 0x3B0u);
    const float level_sq = psp_mul(level, level);
    linear = psp_mul(linear, share);
    const float quadratic = float_at(rt, owner + 0x3ACu);
    float value = float_at(rt, owner + 0x3A8u);
    const float curved = psp_mul(quadratic, level_sq);
    value = value - linear;
    value = value + curved;
    if (1.0f < value) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    const float result = psp_mul(value, f5);
    if (float_at(rt, record + 0x530u) < result) put_float(rt, record + 0x534u, result);
    give(ctx, owner);
}

} // namespace st_08941784
} // namespace gt::game

GT_DECOMP(0x0894A5BCu, gt::game::st_08941784::func_0894A5BC, gt::ReturnKind::Word);
GT_DECOMP(0x0894D114u, gt::game::st_08941784::func_0894D114, gt::ReturnKind::Word);
GT_DECOMP(0x0894D2E0u, gt::game::st_08941784::func_0894D2E0, gt::ReturnKind::Word);
GT_DECOMP(0x0894FCA8u, gt::game::st_08941784::func_0894FCA8, gt::ReturnKind::Word);
