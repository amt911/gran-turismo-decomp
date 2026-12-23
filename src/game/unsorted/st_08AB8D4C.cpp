// Structured rewrites of functions from 08AB8D4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB8D4C {

using namespace gt::game::structured;

// Soft knee over several channels: for each channel pointer pair (sources, destinations) and count samples, shapes
// |sample| / threshold through the knee/curve and writes sample / (1 + gain). t0/t1 are the per-element source and
// destination byte steps in elements (scaled by 4 here); f12 = threshold, f13 = knee, f14 = curve.
void func_08AB8D4C(Runtime &rt, AllegrexContext &ctx) {
    u32 sources = argument(ctx, 0);
    u32 destinations = argument(ctx, 1);
    const s32 channels = static_cast<s32>(argument(ctx, 2));
    const s32 count = static_cast<s32>(argument(ctx, 3));
    const u32 source_step = argument(ctx, 4) * 4u;
    const u32 destination_step = argument(ctx, 5) * 4u;
    const float threshold = float_argument(ctx, 0);
    const float knee = float_argument(ctx, 1);
    const float curve = float_argument(ctx, 2);
    if (channels <= 0) return;
    const float inverse_threshold = 1.0f / threshold;
    for (s32 channel = 0; channel != channels; ++channel, sources += 4u, destinations += 4u) {
        u32 source = word(rt, sources);
        if (count <= 0) continue;
        u32 destination = word(rt, destinations);
        for (s32 index = 0; index != count; ++index) {
            const float sample = float_at(rt, source);
            const float over = inverse_threshold * std::fabs(sample) - 1.0f;
            float square = 0.0f;
            float excess = over;
            if (over < 0.0f) {
                excess = 0.0f;
            } else {
                square = over * over;
            }
            const float shaped = curve * square;
            float gain = excess * knee + shaped;
            if (!(gain < excess)) gain = excess;
            source += source_step;
            put_float(rt, destination, sample / (gain + 1.0f));
            destination += destination_step;
        }
    }
}

// Constructor: calls 0x08AB94A4(this), installs vtable 0x08CD5F28, clears +0x10..+0x1C and +0x20; v0 = vtable.
void func_08AB92C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AB94A4u, {self});
    put(rt, self, 0x08CD5F28u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    give(ctx, 0x08CD5F28u);
}

// Clears a byte at a2 and words at a3 and t0 when each pointer is non-null.
void func_08AB9ED0(Runtime &rt, AllegrexContext &ctx) {
    const u32 byte_ptr = argument(ctx, 2);
    const u32 first_ptr = argument(ctx, 3);
    const u32 second_ptr = argument(ctx, 4);
    if (byte_ptr != 0u) put8(rt, byte_ptr, 0u);
    if (first_ptr != 0u) put(rt, first_ptr, 0u);
    if (second_ptr != 0u) put(rt, second_ptr, 0u);
}

// Constructor (a0 = this): vtable 0x08CD5FB8, links the node at +4 in front of the list head at 0x08D77180, calls
// 0x08C3C138(this + 0xC, this, 0x08D70000), stores -1 at +0x18; v0 = -1.
void func_08ABA064(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD5FB8u);
    const u32 node = self + 4u;
    const u32 previous = word(rt, 0x08D77180u);
    put(rt, node + 4u, self);
    put(rt, node, previous);
    put(rt, 0x08D77180u, node);
    const u32 table_page = 0x08D70000u;
    call(rt, ctx, 0x08C3C138u, {self + 0xCu, self, table_page});
    put(rt, self + 0x18u, 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
}

// a1 points to a node whose +8 holds an object; if non-null, tail-calls the object's virtual slot +0x40(object, node).
void func_08ABA964(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = word(rt, argument(ctx, 1) + 8u);
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 object = word(rt, node);
    tail_call(ctx, word(rt, word(rt, object) + 0x40u), {object, node});
}

// a1 points to a node whose +8 holds an object; if non-null, tail-calls the object's virtual slot +0x3C(object, node).
void func_08ABA9D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = word(rt, argument(ctx, 1) + 8u);
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 object = word(rt, node);
    tail_call(ctx, word(rt, word(rt, object) + 0x3Cu), {object, node});
}

// a0 = self, a1 = node: locks self + 0x14 (0x08B34888), and if node+0x10 is clear marks it and appends node to the
// self+0x44/0x48 list under the lock (0x08B28BE8); then tail-calls 0x08B34B24(self + 0x14).
void func_08ABAB9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 lock = self + 0x14u;
        call(rt, ctx, 0x08B34888u, {lock});
        if (u8_at(rt, node + 0x10u) == 0u) {
            put8(rt, node + 0x10u, 1u);
            const u32 last = word(rt, self + 0x48u);
            if (last == 0u) {
                put(rt, self + 0x44u, node);
            } else {
                put(rt, last + 4u, node);
            }
            put(rt, self + 0x48u, node);
            call(rt, ctx, 0x08B28BE8u, {lock});
        }
    }
    tail_call(ctx, 0x08B34B24u, {self + 0x14u});
}

// If a0 and *a0 are non-null, tail-calls the virtual slot +0x38 of *a0 with (object, holder).
void func_08ABB5F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    if (holder == 0u) return;
    const u32 object = word(rt, holder);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    tail_call(ctx, word(rt, word(rt, object) + 0x38u), {object, holder});
}

} // namespace st_08AB8D4C
} // namespace gt::game

GT_DECOMP(0x08AB8D4Cu, gt::game::st_08AB8D4C::func_08AB8D4C, gt::ReturnKind::Void);
GT_DECOMP(0x08AB92C8u, gt::game::st_08AB8D4C::func_08AB92C8, gt::ReturnKind::Word);
GT_DECOMP(0x08AB9ED0u, gt::game::st_08AB8D4C::func_08AB9ED0, gt::ReturnKind::Word);
GT_DECOMP(0x08ABA064u, gt::game::st_08AB8D4C::func_08ABA064, gt::ReturnKind::Word);
GT_DECOMP(0x08ABA964u, gt::game::st_08AB8D4C::func_08ABA964, gt::ReturnKind::Word);
GT_DECOMP(0x08ABA9D8u, gt::game::st_08AB8D4C::func_08ABA9D8, gt::ReturnKind::Word);
GT_DECOMP(0x08ABAB9Cu, gt::game::st_08AB8D4C::func_08ABAB9C, gt::ReturnKind::Word);
GT_DECOMP(0x08ABB5F0u, gt::game::st_08AB8D4C::func_08ABB5F0, gt::ReturnKind::Word);
