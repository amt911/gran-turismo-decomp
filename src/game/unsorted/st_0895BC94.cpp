// Structured rewrites of functions from 0895BC94 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0895BC94 {

using namespace gt::game::structured;

namespace {

// The float in guest register f`n` (the float arguments are f12-f19, float_argument n = f12 + n) and the high result word v1.
static float register_value(const AllegrexContext &ctx, unsigned n) { return ctx.fpr[n]; }
static void give_high(AllegrexContext &ctx, u32 value) { ctx.gpr[3] = value; }

// Holds guest register f20 at `held` during a scope, spilling the previous value into the frame slot; restored on exit.
class HeldFloat20 {
public:
    HeldFloat20(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 slot, float held)
        : ctx_(ctx), saved_(register_value(ctx, 20u)) {
        put_float(rt, frame.at(slot), saved_);
        ctx_.fpr[20] = held;
    }
    ~HeldFloat20() { ctx_.fpr[20] = saved_; }
    HeldFloat20(const HeldFloat20 &) = delete;
    HeldFloat20 &operator=(const HeldFloat20 &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_;
};

} // namespace

// One-shot setup: when the flag byte 0x08CF35EC is clear, scales four byte counters (0x08CDE505, 0x08CDE504, 0x08CDE4F9,
// 0x08CDE4F8) by 0.01 into the floats at 0x08CDE500, 0x08CDE4FC, 0x08CDE4F4, 0x08CDE4F0, sets the flag and answers 1;
// once set, answers 0x08CE0000.
void func_0895BC94(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = 0x08CF35ECu;
    const float scale = float_of(0x3C23D70Au);
    if (u8_at(rt, flag) != 0u) {
        give(ctx, 0x08CE0000u);
        return;
    }
    put_float(rt, 0x08CDE500u, static_cast<float>(u8_at(rt, 0x08CDE505u)) * scale);
    put_float(rt, 0x08CDE4FCu, static_cast<float>(u8_at(rt, 0x08CDE504u)) * scale);
    put_float(rt, 0x08CDE4F4u, static_cast<float>(u8_at(rt, 0x08CDE4F9u)) * scale);
    put_float(rt, 0x08CDE4F0u, static_cast<float>(u8_at(rt, 0x08CDE4F8u)) * scale);
    put8(rt, flag, 1u);
    give(ctx, 1u);
}

// Scans the four entries func_08955300(owner, index) returns (index 0..3) for the first whose float at +0x90 is not 0
// (f20 is held at 0 during the scan and restored at the end); answers 1 when one is found, 0 otherwise. a0 = owner.
void func_0895C0C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const HeldFloat20 zero_f20(rt, ctx, frame, 0x10u, 0.0f);
    for (u32 index = 0u; index != 4u; ++index) {
        call(rt, ctx, 0x08955300u, {owner, index});
        const float value = float_at(rt, given(ctx) + 0x90u);
        if (!(value == 0.0f)) {
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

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

// Float helper: scales f14 by 2*pi, squares f13, multiplies f12 by the scaled f14 and then f14 by that product, divides by
// the squared f13 and stores the results to *a1 (f14) and *a0 (f13).
void func_0895EDD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out_ratio = argument(ctx, 0);
    const u32 out_angle = argument(ctx, 1);
    const float angle = register_value(ctx, 14u);
    const float radius = register_value(ctx, 13u);
    const float factor = register_value(ctx, 12u);
    const float full_turn = float_of(0x40C90FDBu);
    const float turned = angle * full_turn;
    const float radius_sq = radius * radius;
    const float product = turned * factor;
    const float result = turned * product;
    put_float(rt, out_angle, result);
    put_float(rt, out_ratio, result / radius_sq);
}

// Tail-calls 0x0895F128 with (1, 0xFFFF).
void func_0895F14C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0895F128u, {1u, 0xFFFFu});
}

// Reads the object at object[8]; answers 5 when its byte at +0x67A is 0x14, else 4. a0 = object.
void func_0895F158(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 inner = word(rt, object + 8u);
    const u32 flag = u8_at(rt, inner + 0x67Au);
    give(ctx, (flag ^ 0x14u) != 0u ? 5u : 4u);
}

// Answers 1 (also in a1) unless the object at a0 is not ready: its halfword at +0x30 is zero and 0x08CDE70D is zero, or
// the byte at +0x32 is zero and 0x08CF3650 is zero and the byte at +0x33 is zero.
void func_0895FF70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 ready = 1u;
    if (u16_at(rt, object + 0x30u) == 0u) {
        if (u8_at(rt, 0x08CDE70Du) == 0u) {
            ready = 0u;
        } else if (u8_at(rt, object + 0x32u) == 0u) {
            if (u8_at(rt, 0x08CF3650u) != 0u || u8_at(rt, object + 0x33u) == 0u) ready = 0u;
        }
    }
    give(ctx, ready);
}

// Locks object + 0x40 (0x08B34888), inserts value into object + 8 (0x08BE4120) and counts its entries (0x08BE3B38 with
// 0x80); when the count equals object[0x3C] calls 0x08B34CA0, then tail-calls the unlock 0x08B34B24(object + 0x40).
// v1 holds object[0x3C]. a0 = object, a1 = value.
void func_0896264C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}});
        const u32 lock = object + 0x40u;
        const u32 inner = object + 8u;
        call(rt, ctx, 0x08B34888u, {lock});
        call(rt, ctx, 0x08BE4120u, {inner, value});
        const u32 count = call(rt, ctx, 0x08BE3B38u, {inner, 0x80u});
        const u32 expected = word(rt, object + 0x3Cu);
        give_high(ctx, expected);
        if (count == expected) call(rt, ctx, 0x08B34CA0u, {lock});
    }
    tail_call(ctx, 0x08B34B24u, {object + 0x40u});
}

// Builds the two-slot holder `out` (a0) for the resource request at a2 for `owner` (a1): when the request's size (word +0)
// is non-zero allocates a buffer through 0x089624EC and 0x08BE476C into out[0]/out[1]; when its name (word +4) is
// non-zero builds a text and its control block (0x08CC2FA8) and stores the result of 0x08BE449C into out[8]/out[0xC].
void func_08962AC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 request = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame,
                      {{21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x38u}});
    const u32 slot0 = frame.at(0x0u);
    const u32 slot4 = frame.at(0x4u);
    const u32 slot8 = frame.at(0x8u);
    const u32 slot12 = frame.at(0xCu);
    const u32 slot16 = frame.at(0x10u);
    const u32 slot20 = frame.at(0x14u);
    const u32 size = word(rt, request);
    const u32 name = word(rt, request + 4u);
    put(rt, out, 0u);
    put(rt, out + 4u, 0u);
    put(rt, out + 8u, 0u);
    put(rt, out + 12u, 0u);
    if (size != 0u) {
        call(rt, ctx, 0x089624ECu, {owner});
        call(rt, ctx, 0x08BE476Cu, {slot16, given(ctx), size, 0x80u});
        const u32 pointer = word(rt, slot16);
        const u32 holder = word(rt, slot20);
        give(ctx, pointer);
        put(rt, out, pointer);
        if (holder != word(rt, out + 4u)) {
            retain_block(rt, ctx, holder);
            release_block(rt, ctx, word(rt, out + 4u));
            put(rt, out + 4u, holder);
        }
        release_block(rt, ctx, word(rt, slot20));
    }
    if (name != 0u) {
        call(rt, ctx, 0x089624F4u, {owner});
        const u32 second = given(ctx);
        if (word(rt, second) != 0u) {
            call(rt, ctx, 0x089625E0u, {word(rt, second), name, 0x80u});
            const u32 text = given(ctx);
            const u32 holder = word(rt, second + 4u);
            const u32 base = word(rt, second);
            retain_block(rt, ctx, holder);
            put(rt, slot0, text);
            retain_block(rt, ctx, holder);
            retain_block(rt, ctx, holder);
            call(rt, ctx, 0x08B62344u, {0x18u});
            const u32 block = given(ctx);
            put(rt, block + 4u, 1u);
            put(rt, block, 0x08CC2FA8u);
            put(rt, block + 8u, 1u);
            put(rt, block + 0xCu, text);
            put(rt, block + 0x10u, base);
            put(rt, block + 0x14u, holder);
            retain_block(rt, ctx, holder);
            put(rt, slot4, block);
            release_block(rt, ctx, holder);
            if (word(rt, slot4) == 0u) call(rt, ctx, 0x0896264Cu, {base, text});
            release_block(rt, ctx, holder);
            call(rt, ctx, 0x08B8E380u, {slot4, text, text});
            release_block(rt, ctx, holder);
        } else {
            put(rt, slot0, 0u);
            put(rt, slot4, 0u);
        }
        const u32 base = word(rt, second);
        give(ctx, base);
        call(rt, ctx, 0x08BE449Cu, {slot8, slot0, name, base == 0u ? 0u : base + 8u});
        release_block(rt, ctx, word(rt, slot4));
        const u32 created = word(rt, slot8);
        const u32 created_holder = word(rt, slot12);
        give(ctx, created);
        put(rt, out + 8u, created);
        if (created_holder != word(rt, out + 12u)) {
            retain_block(rt, ctx, created_holder);
            release_block(rt, ctx, word(rt, out + 12u));
            put(rt, out + 12u, created_holder);
        }
        release_block(rt, ctx, word(rt, slot12));
    }
}

} // namespace st_0895BC94
} // namespace gt::game

GT_DECOMP(0x0895BC94u, gt::game::st_0895BC94::func_0895BC94, gt::ReturnKind::Word);
GT_DECOMP(0x0895C0C8u, gt::game::st_0895BC94::func_0895C0C8, gt::ReturnKind::Word);
GT_DECOMP(0x0895E6A8u, gt::game::st_0895BC94::func_0895E6A8, gt::ReturnKind::Word);
GT_DECOMP(0x0895EDD8u, gt::game::st_0895BC94::func_0895EDD8, gt::ReturnKind::Word);
GT_DECOMP(0x0895F14Cu, gt::game::st_0895BC94::func_0895F14C, gt::ReturnKind::Word);
GT_DECOMP(0x0895F158u, gt::game::st_0895BC94::func_0895F158, gt::ReturnKind::Word);
GT_DECOMP(0x0895FF70u, gt::game::st_0895BC94::func_0895FF70, gt::ReturnKind::Word);
GT_DECOMP(0x0896264Cu, gt::game::st_0895BC94::func_0896264C, gt::ReturnKind::Word);
GT_DECOMP(0x08962AC0u, gt::game::st_0895BC94::func_08962AC0, gt::ReturnKind::Word);
