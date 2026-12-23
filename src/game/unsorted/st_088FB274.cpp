// Structured rewrites of functions from 088FB274 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088FB274 {

using namespace gt::game::structured;

namespace {

// Reverses the four bytes of a word: the records these two lookups read are stored big-endian (`wsbw`).
static u32 byte_swapped_743(u32 value) {
    return __builtin_bswap32(value);
}

} // namespace

// Evaluates a quadratic Bezier at t: a0 is the 3-float output, a1 / a2 the control-point triples, a3 the index used
// for the two control points the parameter is compared against and f12 the parameter. f0..f2 and f12 are left as the asm leaves them.
void func_088FB274(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 index = argument(ctx, 3) << 2;
    give(ctx, index + first);
    const float at_first = float_at(rt, index + first);
    const float at_second = float_at(rt, index + second);
    const float t = (float_argument(ctx, 0) - at_first) / at_second;
    put_float(rt, out, float_at(rt, first) + psp_mul(t, float_at(rt, second)));
    put_float(rt, out + 4u, float_at(rt, first + 4u) + psp_mul(t, float_at(rt, second + 4u)));
    put_float(rt, out + 8u, float_at(rt, first + 8u) + psp_mul(t, float_at(rt, second + 8u)));
}

// Builds three components in a0 from the pair at a1 / a2 and the parameter f12: the component at index a3 is the
// parameter itself, the others are the linear combination of the two arrays. v0 ends as 2 (the last index compared).
void func_088FB338(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    const float parameter = float_argument(ctx, 0);
    const u32 offset = index << 2;
    const float a = float_at(rt, offset + first);
    const float b = float_at(rt, offset + second);
    const float inverse = 1.0f / (b - a);
    const float weight_first = inverse * (b - parameter);
    const float weight_second = inverse * (parameter - a);
    for (u32 k = 0u; k < 3u; ++k) {
        float component = parameter;
        if (index != k) {
            component = psp_mul(weight_first, float_at(rt, first + k * 4u)) + psp_mul(weight_second, float_at(rt, second + k * 4u));
        }
        put_float(rt, out + k * 4u, component);
    }
    give(ctx, 2u);
}

// Gets the object from virtual slot +0x34 of `self` with a and b, then forwards (a, b) to 0x0890640C on its member at
// +0x34 unless the object is null or its owner's +0x2C is set. v0 is the owner's +0x2C test result on the early exits.
void func_088FBDC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call_virtual(rt, ctx, self, 0x34u, {self, a, b});
    }
    give(ctx, object);
    if (object == 0u) return;
    const u32 owner = word(rt, object + 4u);
    const u32 flag = word(rt, owner + 0x2Cu);
    give(ctx, flag);
    if (flag != 0u) return;
    tail_call(ctx, 0x0890640Cu, {object + 0x34u, a, b});
}

// Tail call to 0x088FBE8C with (1, 0xFFFF).
void func_088FBF4C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088FBE8Cu, {1u, 0xFFFFu});
}

// Replaces the object at self+0x10 (with its shared block at self+0x14): builds a record 0x08CC51A8 from (first, second),
// shares it, calls the member described by the global pair 0x08C8A4E0 (stored at +0x2C == 0 -> direct call, else a 0x14-byte
// node 0x08CC51D0 at p+0x34 with the static 0x08D76498 at +4), then releases the old block and the temporary references.
void func_088FD0F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    u32 object = call(rt, ctx, 0x08B62344u, {0x548u});
    call(rt, ctx, 0x088FCA30u, {object, first, second, 1u});
    put(rt, object, 0x08CC51A8u);
    put(rt, frame.at(0u), object);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, block + 4u, 1u);
    put(rt, block, 0x08CC51B8u);
    put(rt, block + 8u, 1u);
    put(rt, block + 0xCu, object);
    put(rt, frame.at(4u), block);
    call(rt, ctx, 0x08B8E380u, {frame.at(4u), object, object, 1u});
    {
        const u32 old_object = word(rt, self + 0x10u);
        const u32 new_object = word(rt, frame.at(0u));
        const u32 old_block = word(rt, self + 0x14u);
        const u32 new_block = word(rt, frame.at(4u));
        put(rt, frame.at(0u), old_object);
        put(rt, self + 0x14u, new_block);
        put(rt, self + 0x10u, new_object);
        put(rt, frame.at(4u), old_block);
        if (old_block != 0u) release_block(rt, ctx, old_block);
    }
    const u32 current = word(rt, self + 0x10u);
    const u32 pair_low = word(rt, 0x08C8A4E0u);
    const u32 pair_high = word(rt, 0x08C8A4E4u);
    put(rt, frame.at(0xCu), pair_high);
    put(rt, frame.at(8u), pair_low);
    const GuestResult member = call_full(rt, ctx, 0x08BBC08Cu, {frame.at(8u), pair_high, pair_low, current});
    const u32 shared = word(rt, self + 0x14u);
    put(rt, frame.at(0x10u), member.v0);
    put(rt, frame.at(0x14u), member.v1);
    put(rt, frame.at(0x20u), member.v0);
    put(rt, frame.at(0x24u), member.v1);
    const u32 target = word(rt, self + 0x10u);
    retain_block(rt, ctx, shared);
    const u32 owner = word(rt, current + 4u);
    const u32 adjust = word(rt, frame.at(0x14u));
    const u32 function = word(rt, frame.at(0x10u));
    retain_block(rt, ctx, shared);
    call(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) == 0u) {
        const u32 receiver = target + static_cast<u32>(signed_of(adjust) >> 1);
        u32 target_function = function;
        if ((adjust & 1u) != 0u) target_function = word(rt, word(rt, receiver) + function);
        give(ctx, target_function);
        call_pointer(rt, ctx, target_function, {receiver});
    } else {
        const u32 slot = owner + 0x34u;
        retain_block(rt, ctx, shared);
        const u32 node = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, node, 0x08CC51D0u);
        put(rt, node + 4u, target);
        put(rt, node + 8u, shared);
        retain_block(rt, ctx, shared);
        put(rt, node + 0x10u, adjust);
        put(rt, node + 0xCu, function);
        if (word(rt, slot) != node) {
            const u32 previous = word(rt, slot + 4u);
            if (previous != 0u) {
                call_virtual(rt, ctx, previous, 0u, {previous});
                put(rt, slot + 4u, 0u);
                put(rt, slot, 0u);
            }
            put(rt, slot, node);
            u32 statics = 0x08D76498u;
            if (u8_at(rt, 0x08D761B8u) == 0u) {
                if (call(rt, ctx, 0x08B6441Cu, {0x08D761B8u}) != 0u) {
                    put(rt, statics, 0x08CC51E8u);
                    call(rt, ctx, 0x08B64494u, {0x08D761B8u});
                }
            }
            put(rt, slot + 4u, statics);
        }
        if (shared != 0u) release_block(rt, ctx, shared);
    }
    call(rt, ctx, 0x08B34B24u, {owner});
    if (shared != 0u) {
        release_block(rt, ctx, shared);
        release_block(rt, ctx, shared);
    }
}

// Reads a big-endian word from the table at global 0x08CE9EF8 indexed by the member at object+0x14.
void func_088FD9AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = word(rt, 0x08CE9EF8u);
    const u32 base = byte_swapped_743(word(rt, argument(ctx, 0) + 0x14u)) + (index << 2);
    give(ctx, byte_swapped_743(word(rt, base)));
}

// Calls 0x088FDB9C(self, n - 1) when 0x088FDA84(self, n - 1) is non-zero (n = 0x088FDA60()), else returns 0.0f.
void func_088FDC18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 last = call(rt, ctx, 0x088FDA60u, {self}) - 1u;
        if (call(rt, ctx, 0x088FDA84u, {self, last}) != 0u) {
            tail_call(ctx, 0x088FDB9Cu, {self, last});
            return;
        }
    }
    give_float(ctx, 0.0f);
}

// Same lookup as 0x088FD9AC: a big-endian word from the table at 0x08CE9EF8 indexed by object+0x14.
void func_088FDDD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = word(rt, 0x08CE9EF8u);
    const u32 base = byte_swapped_743(word(rt, argument(ctx, 0) + 0x14u)) + (index << 2);
    give(ctx, byte_swapped_743(word(rt, base)));
}

// Float helper on the four float arguments f12-f15: returns (1 - f13) + (1 - f13) * (1 - (1 - f12)(1 - f15)) * f14.
void func_0890010C(Runtime &rt, AllegrexContext &ctx) {
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    const float w = float_argument(ctx, 3);
    const float inv_w = 1.0f - w;
    const float inv_x = 1.0f - x;
    const float inv_y = 1.0f - y;
    const float product = inv_x * inv_w;
    const float base = 1.0f - inv_y;
    const float rest = 1.0f - product;
    const float weighted = inv_y * rest * z;
    give_float(ctx, base + weighted);
}

// Tail call to 0x089004E4 with (1, 0xFFFF).
void func_089005A4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089004E4u, {1u, 0xFFFFu});
}

// Builds a message (name at frame+0xC, body at frame+0x18) from self+0xC, sends it through the handler at target (or
// the static default 0x08D75878, initialised under the guard 0x08D75290), applies the reply, then calls 0x089000CC(self)
// and destroys the message.
void func_089005B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 payload = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 name = frame.at(0xCu);
    const u32 message = frame.at(0x18u);
    call(rt, ctx, 0x08BBD250u, {name, self + 0xCu});
    call(rt, ctx, 0x08B196B8u, {message, name, payload, 0u});
    call(rt, ctx, 0x08B18A98u, {name});
    const u32 handler = word(rt, target);
    u32 receiver;
    if (handler != 0u) {
        receiver = call_virtual(rt, ctx, handler, 8u, {handler});
    } else {
        if (u8_at(rt, 0x08D75290u) == 0u) {
            if (call(rt, ctx, 0x08B6441Cu, {0x08D75290u}) != 0u) {
                put(rt, 0x08D75878u + 4u, 0u);
                put(rt, 0x08D75878u + 8u, 0u);
                put(rt, 0x08D75878u, 0u);
                call(rt, ctx, 0x08B64494u, {0x08D75290u});
            }
        }
        receiver = 0x08D75878u;
    }
    const u32 reply = call(rt, ctx, 0x08B18F18u, {receiver});
    if (reply != 0u) {
        const u32 result = frame.at(0u);
        call(rt, ctx, 0x08B19244u, {result, reply, target});
        call(rt, ctx, 0x08B18BF0u, {message, result});
        call(rt, ctx, 0x08B18A98u, {result});
    }
    call(rt, ctx, 0x089000CCu, {self});
    call(rt, ctx, 0x08B18A98u, {message});
}

} // namespace st_088FB274
} // namespace gt::game

GT_DECOMP(0x088FB274u, gt::game::st_088FB274::func_088FB274, gt::ReturnKind::Word);
GT_DECOMP(0x088FB338u, gt::game::st_088FB274::func_088FB338, gt::ReturnKind::Word);
GT_DECOMP(0x088FBDC0u, gt::game::st_088FB274::func_088FBDC0, gt::ReturnKind::Word);
GT_DECOMP(0x088FBF4Cu, gt::game::st_088FB274::func_088FBF4C, gt::ReturnKind::Word);
GT_DECOMP(0x088FD0F0u, gt::game::st_088FB274::func_088FD0F0, gt::ReturnKind::Word);
GT_DECOMP(0x088FD9ACu, gt::game::st_088FB274::func_088FD9AC, gt::ReturnKind::Word);
GT_DECOMP(0x088FDC18u, gt::game::st_088FB274::func_088FDC18, gt::ReturnKind::Float);
GT_DECOMP(0x088FDDD4u, gt::game::st_088FB274::func_088FDDD4, gt::ReturnKind::Word);
GT_DECOMP(0x0890010Cu, gt::game::st_088FB274::func_0890010C, gt::ReturnKind::Float);
GT_DECOMP(0x089005A4u, gt::game::st_088FB274::func_089005A4, gt::ReturnKind::Word);
GT_DECOMP(0x089005B0u, gt::game::st_088FB274::func_089005B0, gt::ReturnKind::Word);
