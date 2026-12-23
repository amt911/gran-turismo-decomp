// Structured rewrites of functions from 089A6F84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A6F84 {

using namespace gt::game::structured;

// Locks the page heap mutex (0x08CF4994), stores value into self + 0x1C, then tail-calls the unlock.
void func_089A6F84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {0x08CF4994u});
        put(rt, self + 0x1Cu, value);
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CF4994u});
}

// Forwards (a0, a2, a3) to 0x08978080: the second argument is dropped and the last two move down one.
void func_089A890C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08978080u, {argument(ctx, 0), argument(ctx, 2), argument(ctx, 3)});
}

// Tail-calls 0x089A91D4 with (1, 0xFFFF).
void func_089A92F4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089A91D4u, {1u, 0xFFFFu});
}

// Tail-calls 0x089A91D4 with (0, 0xFFFF).
void func_089A9300(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089A91D4u, {0u, 0xFFFFu});
}

// Moves current toward target by at most step: returns target when |target - current| < snap, otherwise adds or
// subtracts step depending on which side current is (small differences of the wrong side snap to target).
void func_089A94EC(Runtime &rt, AllegrexContext &ctx) {
    const float target = float_argument(ctx, 0);
    const float initial = float_argument(ctx, 1);
    float current = initial;
    const float snap = float_argument(ctx, 2);
    const float step = float_argument(ctx, 3);
    const float diff = target - initial;
    const float delta = diff * step;
    if (std::fabs(diff) < snap) {
        const float grown = snap * step;
        if (0.0f < diff)
            current = current + grown;
        else
            current = current - grown;
        if (std::fabs(target - current) <= grown) current = target;
        give_float(ctx, current);
        return;
    }
    const float small = float_of(0x3C23D70Au);
    const float magnitude = std::fabs(delta);
    if (magnitude < small) current = target;
    else current = current + delta;
    give_float(ctx, current);
}

// Updates self's position channels (x at +0x7C, y at +0x88, z at +0x94) toward targets at +0xE4/+0xE8/+0xEC by a step
// from dt (60 per second, scaled by 0x3E666667), under the mutex 0x08CF4A2C; flags at +0xC0, +0xFC, +0xFD, +0xFA must be set
// and +0x6D clear. z only moves once x and y have both arrived, and then sets +0xFB.
void func_089AA708(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float dt = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x089A8920u, {self});
    give(ctx, word(rt, self + 0xC0u));
    if (given(ctx) == 0u) return;
    give(ctx, u8_at(rt, self + 0xFCu));
    if (given(ctx) == 0u) return;
    give(ctx, u8_at(rt, self + 0xFDu));
    if (given(ctx) == 0u) return;
    give(ctx, u8_at(rt, self + 0x6Du));
    if (given(ctx) != 0u) return;
    give(ctx, u8_at(rt, self + 0xFAu));
    if (given(ctx) == 0u) return;

    const u32 lock = 0x08CF4A2Cu;
    call(rt, ctx, 0x08B344E0u, {lock});
    const u32 x_channel = self + 0x74u;
    const u32 y_channel = self + 0x80u;
    const float target_x = float_at(rt, self + 0xE4u);
    const float current_x = float_at(rt, x_channel + 8u);
    const float one = 1.0f;
    const float step = psp_mul(psp_mul(dt, 60.0f), float_of(0x3E666667u));
    const float target_y = float_at(rt, self + 0xE8u);
    const float current_y = float_at(rt, y_channel + 8u);
    const float d1 = std::fabs(target_x - current_x);
    const float d2 = std::fabs(target_y - current_y);

    if (d1 < one) {
        put_float(rt, x_channel + 8u, target_x);
        put(rt, self + 0x74u, 0u);
        put(rt, x_channel + 4u, 0u);
    } else {
        const float moved = call_float(rt, ctx, 0x089A94ECu, {}, {target_x, current_x, 8.0f, step});
        put_float(rt, x_channel + 8u, moved);
        put(rt, self + 0x74u, 0u);
        put(rt, x_channel + 4u, 0u);
    }

    if (d2 < one) {
        put(rt, y_channel, 0u);
        put_float(rt, y_channel + 8u, target_y);
        put(rt, y_channel + 4u, 0u);
    } else {
        const float moved = call_float(rt, ctx, 0x089A94ECu, {}, {target_y, current_y, 8.0f, step});
        put_float(rt, y_channel + 8u, moved);
        put(rt, y_channel, 0u);
        put(rt, y_channel + 4u, 0u);
    }

    if (d1 < one && d2 < one) {
        const u32 z_channel = self + 0x8Cu;
        const float target_z = float_at(rt, self + 0xECu);
        const float current_z = float_at(rt, z_channel + 8u);
        if (std::fabs(target_z - current_z) < one) {
            put_float(rt, z_channel + 8u, target_z);
            put(rt, z_channel + 4u, 0u);
            put(rt, self + 0x8Cu, 0u);
            put8(rt, self + 0xFAu, 0u);
        } else {
            call(rt, ctx, 0x08B29034u, {z_channel}, {target_z, step});
        }
        give(ctx, 1u);
        put8(rt, self + 0xFBu, 1u);
    }
    tail_call(ctx, 0x08B3457Cu, {lock});
}

// Under the mutex 0x08CF4A2C: copies f12 / f13 into the object's floats at +0xE4 / +0xE8 when the byte flags +0xF8 /
// +0xF9 are zero, calls 0x089A8A78(object, +0xE4, +0xE8), resets the channels at +0x74 / +0x80 for the zero flags, and
// writes +0xFA = 1 unless both flags are zero; tail-calls the unlock.
void func_089AA9BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = 0x08CF4A2Cu;
    call(rt, ctx, 0x08B344E0u, {lock});
    if (u8_at(rt, object + 0xF8u) == 0u) put_float(rt, object + 0xE4u, x);
    if (u8_at(rt, object + 0xF9u) == 0u) put_float(rt, object + 0xE8u, y);
    call(rt, ctx, 0x089A8A78u, {object, object + 0xE4u, object + 0xE8u});
    if (u8_at(rt, object + 0xF8u) == 0u) {
        const float current_x = float_at(rt, object + 0xE4u);
        put(rt, object + 0x74u, 0u);
        put(rt, object + 0x78u, 0u);
        put_float(rt, object + 0x7Cu, current_x);
    }
    if (u8_at(rt, object + 0xF9u) == 0u) {
        const float current_y = float_at(rt, object + 0xE8u);
        put(rt, object + 0x80u, 0u);
        put(rt, object + 0x84u, 0u);
        put_float(rt, object + 0x88u, current_y);
    }
    const u32 flag_a = u8_at(rt, object + 0xF8u);
    const u32 flag_b = u8_at(rt, object + 0xF9u);
    const u32 result = flag_a != 0u ? flag_a : flag_b;
    give_pair(ctx, result, (flag_a != 0u || flag_b != 0u) ? 1u : 0u);
    put8(rt, object + 0xFAu, (flag_a != 0u || flag_b != 0u) ? 1u : 0u);
    tail_call(ctx, 0x08B3457Cu, {lock});
}

// Under the mutex 0x08CF4A2C: adds dx (f12) to the float at +0xE4 and dy (f13) to +0xE8 while the byte flags +0xF8 /
// +0xF9 are zero, calls 0x089A8A78(self, +0xE4, +0xE8), copies them into the channels at +0x7C / +0x88 for the zero
// flags, and writes +0xFA = 1 unless both flags are zero; tail-calls the unlock.
void func_089AAA94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float dx = float_argument(ctx, 0);
    const float dy = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = 0x08CF4A2Cu;
    call(rt, ctx, 0x08B344E0u, {lock});
    if (u8_at(rt, self + 0xF8u) == 0u) put_float(rt, self + 0xE4u, float_at(rt, self + 0xE4u) + dx);
    if (u8_at(rt, self + 0xF9u) == 0u) put_float(rt, self + 0xE8u, float_at(rt, self + 0xE8u) + dy);
    call(rt, ctx, 0x089A8A78u, {self, self + 0xE4u, self + 0xE8u});
    if (u8_at(rt, self + 0xF8u) == 0u) {
        put(rt, self + 0x74u, 0u);
        put_float(rt, self + 0x7Cu, float_at(rt, self + 0xE4u));
        put(rt, self + 0x78u, 0u);
    }
    if (u8_at(rt, self + 0xF9u) == 0u) {
        put(rt, self + 0x80u, 0u);
        put_float(rt, self + 0x88u, float_at(rt, self + 0xE8u));
        put(rt, self + 0x84u, 0u);
    }
    const u32 flag_a = u8_at(rt, self + 0xF8u);
    const u32 flag_b = u8_at(rt, self + 0xF9u);
    const u32 result = flag_a != 0u ? flag_a : flag_b;
    give_pair(ctx, result, (flag_a != 0u || flag_b != 0u) ? 1u : 0u);
    put8(rt, self + 0xFAu, (flag_a != 0u || flag_b != 0u) ? 1u : 0u);
    tail_call(ctx, 0x08B3457Cu, {lock});
}

// Allocates a float object into the stack slot (0x08A87EEC, f12 = 60.0), assigns it to self's holder (0x08A5BAD8) unless
// self is the slot itself, then destroys the slot (0x08A5B9EC).
void func_089ADF28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    call(rt, ctx, 0x08A87EECu, {slot}, {60.0f});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

// Builds and installs self's fields +0xB8, +0xBC and +0xC0 from guest factories, then calls 0x089AF5E8(self, 1) and
// 0x08BFA998(self + 0x12C, 10); the temporaries are destroyed in turn. v0 is the last destroy's.
void func_089AF6A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 a = frame.at(0x14u);
    const u32 t = frame.at(0xCu);
    const u32 r = frame.at(0x10u);
    const u32 b = frame.at(0x18u);
    const u32 c = frame.at(0x1Cu);
    const u32 n1 = frame.at(8u);
    const u32 n2 = frame.at(4u);
    const u32 field_b8 = self + 0xB8u;

    call(rt, ctx, 0x089C9C34u, {a});
    const u32 handle = word(rt, a);
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA518Cu});
    call(rt, ctx, 0x08B85EB8u, {t, 0x08CA51DCu, frame.at(1u)});
    call(rt, ctx, 0x089C5D04u, {r, handle, t});
    if (field_b8 != r) call(rt, ctx, 0x08A5BAD8u, {field_b8, word(rt, r)});
    call(rt, ctx, 0x08A5B9ECu, {r});
    {
        const u32 block = word(rt, t);
        if (block != 0u && block - 0xCu != 0x08D74FD0u && s32_at(rt, block - 4u) <= 0) call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(0u)});
    }

    call(rt, ctx, 0x089A5CF0u, {b});
    const u32 owner = word(rt, self + 0xB8u);
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA50D4u});
    call(rt, ctx, 0x08A69B3Cu, {n1, 0x08CA51ECu});
    call(rt, ctx, 0x08A7BFD0u, {owner, b, n1});
    call(rt, ctx, 0x08A69D68u, {n1});

    call(rt, ctx, 0x089E2350u, {c});
    put(rt, self + 0xBCu, word(rt, b));
    const u32 target = word(rt, b);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5170u});
    call(rt, ctx, 0x08A69B3Cu, {n2, 0x08CA51F8u});
    call(rt, ctx, 0x08A7BFD0u, {target, c, n2});
    call(rt, ctx, 0x08A69D68u, {n2});

    const u32 holder = word(rt, c);
    if (holder != 0u) {
        put(rt, self + 0xC0u, holder);
    } else {
        const u32 source = word(rt, b);
        if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5170u});
        put(rt, self + 0xC0u, word(rt, source + 0xF4u));
    }

    call(rt, ctx, 0x089AF5E8u, {self, 1u});
    call(rt, ctx, 0x08BFA998u, {self + 0x12Cu, 0xAu});
    call(rt, ctx, 0x08A5B9ECu, {c});
    call(rt, ctx, 0x08A5B9ECu, {b});
    call(rt, ctx, 0x08A5B9ECu, {a});
}

// Only mode 1 (a2) does anything: fills a value object at frame +0 with 0x089AB370, calls 0x089AFF3C(word, value) where the
// value is 0 if holder->+0 is zero else the word of 0x08969244(temp, holder) (destroyed after), then destroys the first.
void func_089AFF8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(4u);
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x089AB370u, {first});
    const bool empty = word(rt, holder) == 0u;
    if (empty) {
        const u32 object = word(rt, first);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA50C4u});
        call(rt, ctx, 0x089AFF3Cu, {object, 0u});
    } else {
        call(rt, ctx, 0x08969244u, {second, holder});
        const u32 object = word(rt, first);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA50C4u});
        call(rt, ctx, 0x089AFF3Cu, {object, word(rt, second)});
        call(rt, ctx, 0x08A5B9ECu, {second});
    }
    call(rt, ctx, 0x08A5B9ECu, {first});
}

} // namespace st_089A6F84
} // namespace gt::game

GT_DECOMP(0x089A6F84u, gt::game::st_089A6F84::func_089A6F84, gt::ReturnKind::Word);
GT_DECOMP(0x089A890Cu, gt::game::st_089A6F84::func_089A890C, gt::ReturnKind::Word);
GT_DECOMP(0x089A92F4u, gt::game::st_089A6F84::func_089A92F4, gt::ReturnKind::Word);
GT_DECOMP(0x089A9300u, gt::game::st_089A6F84::func_089A9300, gt::ReturnKind::Word);
GT_DECOMP(0x089A94ECu, gt::game::st_089A6F84::func_089A94EC, gt::ReturnKind::Float);
GT_DECOMP(0x089AA708u, gt::game::st_089A6F84::func_089AA708, gt::ReturnKind::Word);
GT_DECOMP(0x089AA9BCu, gt::game::st_089A6F84::func_089AA9BC, gt::ReturnKind::Word);
GT_DECOMP(0x089AAA94u, gt::game::st_089A6F84::func_089AAA94, gt::ReturnKind::Word);
GT_DECOMP(0x089ADF28u, gt::game::st_089A6F84::func_089ADF28, gt::ReturnKind::Word);
GT_DECOMP(0x089AF6A0u, gt::game::st_089A6F84::func_089AF6A0, gt::ReturnKind::Word);
GT_DECOMP(0x089AFF8Cu, gt::game::st_089A6F84::func_089AFF8C, gt::ReturnKind::Word);
