// Structured rewrites of functions from 0895BC94 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/car_physics.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_0895BC94
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0895BC94;

// One-shot setup: when the flag byte 0x08CF35EC is clear, scales four byte counters (0x08CDE505, 0x08CDE504, 0x08CDE4F9,
// 0x08CDE4F8) by 0.01 into the floats at 0x08CDE500, 0x08CDE4FC, 0x08CDE4F4, 0x08CDE4F0, sets the flag and answers 1;
// once set, answers 0x08CE0000.
GT_FUNCTION(0x0895BC94u, func_0895BC94, Void, (Game &game)) {
    const Ptr<u8> flag = 0x08CF35ECu;
    const float scale = float_of(0x3C23D70Au);
    if (*flag != 0u) {
        return;
    }
    put_float(game, 0x08CDE500u, static_cast<float>(u8_at(game, 0x08CDE505u)) * scale);
    put_float(game, 0x08CDE4FCu, static_cast<float>(u8_at(game, 0x08CDE504u)) * scale);
    put_float(game, 0x08CDE4F4u, static_cast<float>(u8_at(game, 0x08CDE4F9u)) * scale);
    put_float(game, 0x08CDE4F0u, static_cast<float>(u8_at(game, 0x08CDE4F8u)) * scale);
    *flag = 1u;
}

// Tail-calls 0x0895F128 with (1, 0xFFFF).
GT_FUNCTION(0x0895F14Cu, func_0895F14C, Word, (Game &game)) {
    return func_0895F128(game, 1u, 0xFFFFu);
}

// Reads the object at object[8]; answers 5 when its byte at +0x67A is 0x14, else 4. a0 = object.
GT_FUNCTION(0x0895F158u, func_0895F158, Word, (Game &game, u32 object)) {
    const u32 inner = word(game, object + 8u);
    const u32 flag = u8_at(game, inner + 0x67Au);
    return (flag ^ 0x14u) != 0u ? 5u : 4u;
}

// Answers 1 (also in a1) unless the object at a0 is not ready: its halfword at +0x30 is zero and 0x08CDE70D is zero, or
// the byte at +0x32 is zero and 0x08CF3650 is zero and the byte at +0x33 is zero.
GT_FUNCTION(0x0895FF70u, func_0895FF70, Word, (Game &game, u32 object)) {
    u32 ready = 1u;
    if (u16_at(game, object + 0x30u) == 0u) {
        if (u8_at(game, 0x08CDE70Du) == 0u) {
            ready = 0u;
        } else if (u8_at(game, object + 0x32u) == 0u) {
            if (u8_at(game, 0x08CF3650u) != 0u || u8_at(game, object + 0x33u) == 0u) ready = 0u;
        }
    }
    return ready;
}

// Builds the two-slot holder `out` (a0) for the resource request at a2 for `owner` (a1): when the request's size (word +0)
// is non-zero allocates a buffer through 0x089624EC and 0x08BE476C into out[0]/out[1]; when its name (word +4) is
// non-zero builds a text and its control block (0x08CC2FA8) and stores the result of 0x08BE449C into out[8]/out[0xC].
GT_FUNCTION(0x08962AC0u, func_08962AC0, Void, (Game &game, u32 out, u32 owner, u32 request)) {
    Frame frame(game, 0x40u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x38u}});
    const u32 slot0 = frame.at(0x0u);
    const u32 slot4 = frame.at(0x4u);
    const u32 slot8 = frame.at(0x8u);
    const u32 slot12 = frame.at(0xCu);
    const u32 slot16 = frame.at(0x10u);
    const u32 slot20 = frame.at(0x14u);
    const u32 size = word(game, request);
    const u32 name = word(game, request + 4u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put(game, out + 8u, 0u);
    put(game, out + 12u, 0u);
    if (size != 0u) {
        const u32 answer = func_089624EC(game, owner);
        func_08BE476C(game, slot16, answer, size, 0x80u);
        const u32 pointer = word(game, slot16);
        const u32 holder = word(game, slot20);
        put(game, out, pointer);
        if (holder != word(game, out + 4u)) {
            retain_block(game, holder);
            release_block(game, word(game, out + 4u));
            put(game, out + 4u, holder);
        }
        release_block(game, word(game, slot20));
    }
    if (name != 0u) {
        const u32 answer_2 = func_089624F4(game, owner);
        const u32 second = answer_2;
        if (word(game, second) != 0u) {
            const u32 answer_3 = func_089625E0(game, word(game, second), name, 0x80u);
            const u32 text = answer_3;
            const u32 holder = word(game, second + 4u);
            const u32 base = word(game, second);
            retain_block(game, holder);
            put(game, slot0, text);
            retain_block(game, holder);
            retain_block(game, holder);
            const u32 answer_4 = static_cast<u32>(func_08B62344(game, 0x18u));
            const u32 block = answer_4;
            put(game, block + 4u, 1u);
            put(game, block, 0x08CC2FA8u);
            put(game, block + 8u, 1u);
            put(game, block + 0xCu, text);
            put(game, block + 0x10u, base);
            put(game, block + 0x14u, holder);
            retain_block(game, holder);
            put(game, slot4, block);
            release_block(game, holder);
            if (word(game, slot4) == 0u) func_0896264C(game, base, text);
            release_block(game, holder);
            func_08B8E380(game, slot4, text, text);
            release_block(game, holder);
        } else {
            put(game, slot0, 0u);
            put(game, slot4, 0u);
        }
        const u32 base = word(game, second);
        func_08BE449C(game, slot8, slot0, name, base == 0u ? 0u : base + 8u);
        release_block(game, word(game, slot4));
        const u32 created = word(game, slot8);
        const u32 created_holder = word(game, slot12);
        put(game, out + 8u, created);
        if (created_holder != word(game, out + 12u)) {
            retain_block(game, created_holder);
            release_block(game, word(game, out + 12u));
            put(game, out + 12u, created_holder);
        }
        release_block(game, word(game, slot12));
    }
}

} // namespace gt::game

