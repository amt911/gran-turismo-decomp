// Structured rewrites of functions from 0895BC94 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08BA.hpp"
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
GT_FUNCTION(0x0895BC94u, init_scaled_byte_constants, Void, (Game &game)) {
    const Ptr<u8> flag = table_scaled_byte_constants_is_ready;
    const float scale = float_of(0x3C23D70Au);
    if (*flag != 0u) {
        return;
    }
    g_launch_follow_high = static_cast<float>(g_launch_follow_high_source) * scale;
    g_launch_follow_low = static_cast<float>(g_launch_follow_low_source) * scale;
    g_08CDE4F4 = static_cast<float>(g_08CDE4F9) * scale;
    g_launch_follow_rise_factor = static_cast<float>(g_launch_follow_rise_source) * scale;
    *flag = 1u;
}

// Tail-calls 0x0895F128 with (1, 0xFFFF).
GT_FUNCTION(0x0895F14Cu, func_0895F14C, Word, (Game &game)) {
    return run_static_initializer(game, 1u, 0xFFFFu);
}

// Reads the object at object[8]; answers 5 when its byte at +0x67A is 0x14, else 4. a0 = object.
GT_FUNCTION(0x0895F158u, get_code_from_type_byte, Word, (Game &game, Ptr<Object_08955774> object)) {
    const Ptr<Object_08955774_q> inner = object->entity;
    const u32 flag = inner->state;
    return (flag ^ 0x14u) != 0u ? 5u : 4u;
}

// Answers 1 (also in a1) unless the object at a0 is not ready: its halfword at +0x30 is zero and 0x08CDE70D is zero, or
// the byte at +0x32 is zero and 0x08CF3650 is zero and the byte at +0x33 is zero.
GT_FUNCTION(0x0895FF70u, is_ready, Word, (Game &game, Ptr<Object_0895FF70> object)) {
    u32 ready = 1u;
    if (object->f30 == 0u) {
        if (g_wheel_drive_brake_flag == 0u) {
            ready = 0u;
        } else if (object->f32 == 0u) {
            if (g_wheel_drive_brake_disabled != 0u || object->f33 == 0u) ready = 0u;
        }
    }
    return ready;
}

// Builds the two-slot holder `out` (a0) for the resource request at a2 for `owner` (a1): when the request's size (word +0)
// is non-zero allocates a buffer through 0x089624EC and 0x08BE476C into out[0]/out[1]; when its name (word +4) is
// non-zero builds a text and its control block (0x08CC2FA8) and stores the result of 0x08BE449C into out[8]/out[0xC].
GT_FUNCTION(0x08962AC0u, create_request_buffer_and_text, Void, (Game &game, Ptr<Object_08962AC0> out, u32 owner, Ptr<Object_08962AC0_2> request)) {
    GT_FRAME(0x40u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x38u}});
    GT_LOCAL(u32, slot0, 0u);
    GT_LOCAL(u32, slot4, 4u);
    const u32 slot8 = frame.at(0x8u);
    const u32 slot12 = frame.at(0xCu);
    const u32 slot16 = frame.at(0x10u);
    const u32 slot20 = frame.at(0x14u);
    const u32 size = request->size;
    const u32 name = request->name;
    out->f0 = 0u;
    out->first_block = 0u;
    out->f8 = 0u;
    out->second_block = 0u;
    if (size != 0u) {
        const Ptr<Object_08BE476C_1> answer = func_089624EC(game, owner);
        make_shared_pool_object(game, slot16, answer, size, 0x80u);
        const u32 pointer = word(game, slot16);
        const u32 holder = word(game, slot20);
        out->f0 = pointer;
        if (holder != out->first_block) {
            retain_block(game, holder);
            release_block(game, out->first_block);
            out->first_block = holder;
        }
        release_block(game, word(game, slot20));
    }
    if (name != 0u) {
        const Ptr<Object_08962AC0_answer_2> answer_2 = func_089624F4(game, owner);
        const Ptr<Object_08962AC0_answer_2> second = answer_2;
        if (second->f0 != 0u) {
            const u32 answer_3 = get_block_word(game, second->f0, name, 0x80u);
            const u32 text = answer_3;
            const u32 holder = second->f4;
            const Ptr<Object_089625E0> base = second->f0;
            retain_block(game, holder);
            slot0 = text;
            retain_block(game, holder);
            retain_block(game, holder);
            const Ptr<Object_08BAED0C> answer_4 = static_cast<u32>(operator_new(game, 0x18u));
            const Ptr<Object_08BAED0C> block = answer_4;
            block->f4 = 1u;
            block->method_table = methods_08CC2FA8;
            block->f8 = 1u;
            block->text = text;
            block->base_object = base;
            block->f14 = holder;
            retain_block(game, holder);
            slot4 = block;
            release_block(game, holder);
            if (slot4 == 0u) free_block_4(game, base, text);
            release_block(game, holder);
            ignore_variadic_arguments(game, address_of(slot4), text, text);
            release_block(game, holder);
        } else {
            slot0 = 0u;
            slot4 = 0u;
        }
        const Ptr<Object_089625E0> base = second->f0;
        make_shared_object(game, slot8, address_of(slot0), name, base == 0u ? 0u : base + 8u);
        release_block(game, slot4);
        const u32 created = word(game, slot8);
        const u32 created_holder = word(game, slot12);
        out->f8 = created;
        if (created_holder != out->second_block) {
            retain_block(game, created_holder);
            release_block(game, out->second_block);
            out->second_block = created_holder;
        }
        release_block(game, word(game, slot12));
    }
}

} // namespace gt::game

