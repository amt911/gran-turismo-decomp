// Structured rewrites of functions from 08870218 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08870218 {

using namespace gt::game::structured;

namespace {

// Clears the two pairs of words at +8 and +0x10..+0x1C of one part of the object 0x08871908 builds, and its low three flag bits.
static void reset_part_310(Runtime &rt, u32 part) {
    for (u32 offset = 8u; offset <= 0x1Cu; offset += 4u) put(rt, part + offset, 0u);
    put(rt, part + 0x20u, word(rt, part + 0x20u) & ~7u);
}

} // namespace

// Destructor of the object at self: releases the child at +0x80 of the object at self+0xC (virtual +0x2C), then the object at
// self+0x10 (virtual +0, with the one at self+0xC), and continues in the base destructor 0x08B64654.
void func_08870218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, self + 0xCu);
        put(rt, self, 0x08CBF948u);
        const u32 child = word(rt, owner + 0x80u);
        if (child != 0u) {
            call_virtual(rt, ctx, child, 0x2Cu, {child});
            put(rt, word(rt, self + 0xCu) + 0x80u, 0u);
        }
        const u32 next = word(rt, self + 0x10u);
        if (next != 0u) {
            call_virtual(rt, ctx, next, 0u, {next, word(rt, self + 0xCu)});
            put(rt, self + 0x10u, 0u);
            put(rt, self + 0xCu, 0u);
        }
        put(rt, self, 0x08CBF428u);
    }
    give(ctx, 0x08CBF428u);
    tail_call(ctx, 0x08B64654u, {self});
}

// Rotates the object at self+0xC by three angles in degrees (f13, then f14, then f12) and puts back its four floats at +0x30.
void func_0887051C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float angle_12 = float_argument(ctx, 0);
    const float angle_13 = float_argument(ctx, 1);
    const float angle_14 = float_argument(ctx, 2);
    const float radians_per_degree = float_of(0x3C8EFA35u);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, self + 0xCu);
    const u32 x = word(rt, object + 0x30u);
    const u32 y = word(rt, object + 0x34u);
    const u32 z = word(rt, object + 0x38u);
    const u32 w = word(rt, object + 0x3Cu);
    call(rt, ctx, 0x08B4F174u, {object}, {angle_13 * radians_per_degree});
    call(rt, ctx, 0x08B4F47Cu, {word(rt, self + 0xCu)}, {angle_14 * radians_per_degree});
    call(rt, ctx, 0x08B4F2E4u, {word(rt, self + 0xCu)}, {angle_12 * radians_per_degree});
    const u32 target = word(rt, self + 0xCu);
    put(rt, target + 0x30u, x);
    put(rt, target + 0x34u, y);
    put(rt, target + 0x38u, z);
    put(rt, target + 0x3Cu, w);
    give(ctx, target);
}

// Per-frame update of the record at self+0xC with the owner at self+8: applies its three pending values and its pending block,
// then advances the angle at record+0x90 by (object's virtual +0x1C) * 0x0886B0F8(owner) * record[0x94] and rotates by it.
void func_088705D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0xD0u);
    const u32 record = word(rt, self + 0xCu);
    const u32 owner = word(rt, self + 8u);
    const u32 values = frame.at(0u);
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 entry = record + 0xCu * i;
        if (u8_at(rt, entry + 0x98u) == 0u) continue;
        const u32 name = word(rt, entry + 0xA0u);
        float value = float_at(rt, entry + 0x9Cu);
        if (call(rt, ctx, 0x0886CBE8u, {owner, values, name}) != 0u) value = value + float_at(rt, values + 0x30u + 4u * i);
        put_float(rt, record + 0x30u + 4u * i, value);
        put8(rt, entry + 0x98u, 0u);
    }
    const u32 text = word(rt, record + 0x88u);
    if (word(rt, text - 0xCu) != 0u) {
        const u32 block = frame.at(0x40u);
        if (call(rt, ctx, 0x0886CBE8u, {owner, block, text}) != 0u) {
            if (u8_at(rt, record + 0x8Cu) != 0u) {
                const u32 x = word(rt, block + 0x30u);
                const u32 y = word(rt, block + 0x34u);
                const u32 z = word(rt, block + 0x38u);
                const u32 w = word(rt, block + 0x3Cu);
                put(rt, record + 0x30u, x);
                put(rt, record + 0x34u, y);
                put(rt, record + 0x38u, z);
                put(rt, record + 0x3Cu, w);
                call(rt, ctx, 0x08B4E9D4u, {record, record + 0x40u});
            } else {
                call(rt, ctx, 0x08B4E9CCu, {record, block, record + 0x40u});
            }
        }
    }
    const float step = call_float(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object});
    const float factor = call_float(rt, ctx, 0x0886B0F8u, {word(rt, self + 8u)});
    const float amount = psp_mul(step, factor);
    give(ctx, self + 0xCu);
    const u32 current = word(rt, self + 0xCu);
    const float rate = float_at(rt, current + 0x94u);
    float angle = float_at(rt, current + 0x90u);
    if (!(rate == 0.0f)) {
        angle = angle + psp_mul(amount, rate);
        put_float(rt, current + 0x90u, angle);
        if (angle <= -180.0f) {
            do {
                angle = angle + 360.0f;
            } while (angle <= -180.0f);
            put_float(rt, current + 0x90u, angle);
        }
        if (180.0f < angle) {
            do {
                angle = angle - 360.0f;
            } while (180.0f < angle);
            put_float(rt, current + 0x90u, angle);
        }
    }
    if (angle == 0.0f) return;
    const u32 x = word(rt, current + 0x30u);
    const u32 y = word(rt, current + 0x34u);
    const u32 z = word(rt, current + 0x38u);
    const u32 w = word(rt, current + 0x3Cu);
    call(rt, ctx, 0x08B4F174u, {current}, {float_at(rt, current + 0x90u) * float_of(0x3C8EFA35u)});
    put(rt, current + 0x30u, x);
    put(rt, current + 0x34u, y);
    put(rt, current + 0x38u, z);
    put(rt, current + 0x3Cu, w);
}

// Destructor of a node: releases the object at self+0x10 (virtual +0, with the one at self+0xC), clears both links and continues
// in the base destructor 0x08B64654.
void func_08871338(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBF9A0u);
        const u32 next = word(rt, self + 0x10u);
        if (next != 0u) {
            call_virtual(rt, ctx, next, 0u, {next, word(rt, self + 0xCu)});
            put(rt, self + 0x10u, 0u);
            put(rt, self + 0xCu, 0u);
        }
        put(rt, self, 0x08CBF428u);
    }
    give(ctx, 0x08CBF428u);
    tail_call(ctx, 0x08B64654u, {self});
}

// Unless flag (a1) is set: replaces the child held by the holder at self+0xC with the one object (a2) creates (its virtual +0x18),
// and binds the new child to self.
void func_088713A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    u32 child = 0u;
    u32 table = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        if (flag != 0u) return;
        u32 holder = word(rt, self + 0xCu);
        const u32 old_child = word(rt, holder);
        if (old_child != 0u) {
            call_virtual(rt, ctx, old_child, 0x2Cu, {old_child});
            put(rt, word(rt, self + 0xCu), 0u);
            holder = word(rt, self + 0xCu);
        }
        u32 created = 0u;
        if (object != 0u) created = call_virtual(rt, ctx, object, 0x18u, {object});
        put(rt, holder, created);
        const u32 bound_holder = word(rt, self + 0xCu);
        child = word(rt, bound_holder);
        if (child == 0u) {
            give(ctx, bound_holder);
            return;
        }
        const u32 attach = word(rt, word(rt, child) + 8u);
        const u32 manager = call(rt, ctx, 0x0887BD94u, {5u});
        call(rt, ctx, attach, {child, manager});
        const u32 attached = word(rt, word(rt, self + 0xCu));
        call_virtual(rt, ctx, attached, 0x14u, {attached, self});
        const u32 named_holder = word(rt, self + 0xCu);
        const u32 named = word(rt, named_holder);
        call_virtual(rt, ctx, named, 0x18u, {named, 0x08B96774u, named_holder});
        child = word(rt, word(rt, self + 0xCu));
        table = word(rt, child);
        target = word(rt, table + 0x28u);
    }
    give(ctx, table);
    tail_call(ctx, target, {child});
}

// Passes three sums of floats of the object at self+0xC, each converted by 0x08B70F28, to 0x08B96B54 on the output (a1) under
// the keys 0x08C9F858, 0x08C9F868 and 0x08C9F878.
void func_08871614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    u32 low = 0u;
    u32 high = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 source = word(rt, self + 0xCu);
        const float x = float_at(rt, source + 4u) + float_at(rt, source + 0x1Cu);
        const float y = float_at(rt, source + 0x28u) + float_at(rt, source + 0x40u);
        const float z = float_at(rt, source + 0x4Cu) + float_at(rt, source + 0x64u);
        const GuestResult first = call_full(rt, ctx, 0x08B70F28u, {}, {x});
        call(rt, ctx, 0x08B96B54u, {output, 0x08C9F858u, first.v0, first.v1});
        const GuestResult second = call_full(rt, ctx, 0x08B70F28u, {}, {y});
        call(rt, ctx, 0x08B96B54u, {output, 0x08C9F868u, second.v0, second.v1});
        const GuestResult third = call_full(rt, ctx, 0x08B70F28u, {}, {z});
        low = third.v0;
        high = third.v1;
    }
    tail_call(ctx, 0x08B96B54u, {output, 0x08C9F878u, low, high});
}

// Initialises the node in the slot at a0: gives it a new 0x70-byte object of three parts, and sets up once the shared static
// object at 0x08D7537C that the node points to.
void func_08871908(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0887E1E0u, {self});
    put(rt, self, 0x08CBF9A0u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x70u});
    put(rt, block, 0u);
    const u32 first_part = block + 4u;
    put_float(rt, first_part, 1.0f);
    reset_part_310(rt, first_part);
    put_float(rt, first_part + 4u, 2.0f);
    const u32 second_part = block + 0x28u;
    put(rt, second_part, 0u);
    reset_part_310(rt, second_part);
    put_float(rt, second_part + 4u, 1.0f);
    const u32 third_part = block + 0x4Cu;
    put(rt, third_part, 0u);
    reset_part_310(rt, third_part);
    put_float(rt, third_part + 4u, 1.0f);
    put(rt, first_part + 0x20u, word(rt, first_part + 0x20u) | 4u);
    put(rt, self + 0xCu, block);
    const u32 guard = 0x08D75370u;
    const u32 shared = 0x08D7537Cu;
    const s32 initialised = s8_at(rt, guard);
    if (initialised != 0) {
        give(ctx, static_cast<u32>(initialised));
    } else if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, shared, 0x08CBF9C8u);
        give(ctx, 0x08CBF9C8u);
        call(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
    }
    put(rt, self + 0x10u, shared);
}

// Destructor of the object at self: releases the object at self+0x60 (virtual +0, with the value at self+0x5C), destroys the
// member at self+0xC and continues in the base destructor 0x08B64654.
void func_08872150(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0xCu, 0x08CBFA2Cu);
        put(rt, self, 0x08CBFA00u);
        const u32 owned = word(rt, self + 0x60u);
        if (owned != 0u) {
            call_virtual(rt, ctx, owned, 0u, {owned, word(rt, self + 0x5Cu)});
            put(rt, self + 0x60u, 0u);
            put(rt, self + 0x5Cu, 0u);
        }
        put(rt, self + 0xCu, 0x08CD7310u);
        call(rt, ctx, 0x08AF484Cu, {self + 0xCu});
        put(rt, self, 0x08CBF428u);
    }
    give(ctx, 0x08CBF428u);
    tail_call(ctx, 0x08B64654u, {self});
}

// Builds two 4-float vectors, {0, 0, -f12, 1} and {0, 1, 0, 0}, transforms both by the matrix made from the position (a1) and the
// three angles (a2), and hands the position and both results to the member at self+0xC.
void func_088726B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 angles = argument(ctx, 2);
    const float depth = -float_argument(ctx, 0);
    GuestFrame frame(ctx, 0xD0u);
    const u32 point = frame.at(0u);
    const u32 up = frame.at(0x10u);
    const u32 matrix = frame.at(0x20u);
    const u32 translation = frame.at(0x60u);
    const u32 member = self + 0xCu;
    put_float(rt, point + 8u, depth);
    put_float(rt, point + 0xCu, 1.0f);
    put_float(rt, up + 4u, 1.0f);
    put(rt, point, 0u);
    put(rt, point + 4u, 0u);
    put(rt, up, 0u);
    put(rt, up + 8u, 0u);
    put(rt, up + 0xCu, 0u);
    call(rt, ctx, 0x08B4E648u, {matrix, position}, {depth});
    const u32 x = word(rt, position);
    const u32 y = word(rt, position + 4u);
    const u32 z = word(rt, position + 8u);
    put(rt, translation + 0x30u, x);
    put(rt, translation + 0x34u, y);
    put(rt, translation + 0x38u, z);
    put_float(rt, translation + 0x3Cu, 1.0f);
    put_float(rt, translation, 1.0f);
    put_float(rt, translation + 0x14u, 1.0f);
    put_float(rt, translation + 0x28u, 1.0f);
    put(rt, translation + 0x10u, 0u);
    put(rt, translation + 0x20u, 0u);
    put(rt, translation + 4u, 0u);
    put(rt, translation + 0x24u, 0u);
    put(rt, translation + 8u, 0u);
    put(rt, translation + 0x18u, 0u);
    put(rt, translation + 0xCu, 0u);
    put(rt, translation + 0x1Cu, 0u);
    put(rt, translation + 0x2Cu, 0u);
    call(rt, ctx, 0x08B4E9D4u, {matrix, translation});
    call(rt, ctx, 0x08B4F3B0u, {matrix}, {float_at(rt, angles + 4u)});
    call(rt, ctx, 0x08B4F2E4u, {matrix}, {float_at(rt, angles)});
    call(rt, ctx, 0x08B4F47Cu, {matrix}, {float_at(rt, angles + 8u)});
    const GuestResult composed = call_full(rt, ctx, 0x08B4A774u, {point, matrix, point});
    // The second matrix is made from whatever that call left in a1: the original does not load it again.
    call(rt, ctx, 0x08B4E648u, {matrix, composed.a1});
    call(rt, ctx, 0x08B4F3B0u, {matrix}, {float_at(rt, angles + 4u)});
    call(rt, ctx, 0x08B4F2E4u, {matrix}, {float_at(rt, angles)});
    call(rt, ctx, 0x08B4F47Cu, {matrix}, {float_at(rt, angles + 8u)});
    call(rt, ctx, 0x08B4A774u, {up, matrix, up});
    call(rt, ctx, 0x08AF43B4u, {member, position});
    call(rt, ctx, 0x08AF43D0u, {member, point});
    call(rt, ctx, 0x08AF43ECu, {member, up});
}

// When the byte at self+0x74 is set, hands the matrices made from self+0x80 and self+0xC0 to the target (a1) and clears it.
void func_088728C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    GuestFrame frame(ctx, 0x90u);
    const u32 pending = u8_at(rt, self + 0x74u);
    give(ctx, pending);
    if (pending == 0u) return;
    const u32 first = frame.at(0x40u);
    const u32 second = frame.at(0u);
    call(rt, ctx, 0x08B4E734u, {first, self + 0x80u});
    call(rt, ctx, 0x08AF4478u, {output, first}, {1.0f});
    call(rt, ctx, 0x08B4E734u, {second, self + 0xC0u});
    call(rt, ctx, 0x08AF4504u, {output, second});
    put8(rt, self + 0x74u, 0u);
}

// Sets bit 1 of the flags of the object at self+0x5C to enabled (a1), then assigns the C string (a2) to its member at +0x104 when
// it is not empty; otherwise 0x08B958A8 builds a temporary string from that member, which is released at once.
void func_08873194(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 enabled = argument(ctx, 1) & 0xFFu;
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 empty_string = 0x08D75298u;
    const u32 object = word(rt, self + 0x5Cu);
    put(rt, object + 0x100u, with_bit_field(word(rt, object + 0x100u), enabled, 1u, 1u));
    if (source != 0u && u8_at(rt, source) != 0u) {
        const u32 target = word(rt, self + 0x5Cu);
        const u32 length = call(rt, ctx, guest::strlen, {source});
        call(rt, ctx, 0x08B945C4u, {target + 0x104u, source, length});
        return;
    }
    const u32 target = word(rt, self + 0x5Cu);
    put(rt, frame.at(4u), empty_string + 0xCu);
    call(rt, ctx, 0x08B958A8u, {frame.at(4u), target + 0x104u, source});
    const u32 data = word(rt, frame.at(4u));
    give(ctx, data);
    const u32 string = data - 0xCu;
    if (string == empty_string) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {string, frame.at(0u)});
}

// Releases the shared pointers whose control blocks are at self+0x18 and then self+0x10; the last destroy call is a tail call.
void func_08873FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 block = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        release_block(rt, ctx, word(rt, self + 0x18u));
        block = word(rt, self + 0x10u);
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
    }
    const u32 table = word(rt, block);
    const u32 target = word(rt, table + 0xCu);
    give(ctx, table);
    tail_call(ctx, target, {block});
}

} // namespace st_08870218
} // namespace gt::game

GT_DECOMP(0x08870218u, gt::game::st_08870218::func_08870218, gt::ReturnKind::Word);
GT_DECOMP(0x0887051Cu, gt::game::st_08870218::func_0887051C, gt::ReturnKind::Word);
GT_DECOMP(0x088705D4u, gt::game::st_08870218::func_088705D4, gt::ReturnKind::Word);
GT_DECOMP(0x08871338u, gt::game::st_08870218::func_08871338, gt::ReturnKind::Word);
GT_DECOMP(0x088713A4u, gt::game::st_08870218::func_088713A4, gt::ReturnKind::Word);
GT_DECOMP(0x08871614u, gt::game::st_08870218::func_08871614, gt::ReturnKind::Word);
GT_DECOMP(0x08871908u, gt::game::st_08870218::func_08871908, gt::ReturnKind::Word);
GT_DECOMP(0x08872150u, gt::game::st_08870218::func_08872150, gt::ReturnKind::Word);
GT_DECOMP(0x088726B8u, gt::game::st_08870218::func_088726B8, gt::ReturnKind::Word);
GT_DECOMP(0x088728C0u, gt::game::st_08870218::func_088728C0, gt::ReturnKind::Word);
GT_DECOMP(0x08873194u, gt::game::st_08870218::func_08873194, gt::ReturnKind::Word);
GT_DECOMP(0x08873FA4u, gt::game::st_08870218::func_08873FA4, gt::ReturnKind::Word);
