// Structured rewrites of functions from 0895E6A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0895E6A8 {

using namespace gt::game::structured;

namespace {

// The object in a holder slot; a null one is reported first.
static u32 held_object_r525(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA59E4u});
    return object;
}

// Drops one use of a string's characters and frees its block on the last one; the shared empty string is left alone.
static void release_text_r525(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 scratch) {
    const u32 block = characters - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, scratch});
}

} // namespace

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

} // namespace st_0895E6A8
} // namespace gt::game

GT_DECOMP(0x0895E6A8u, gt::game::st_0895E6A8::func_0895E6A8, gt::ReturnKind::Word);
