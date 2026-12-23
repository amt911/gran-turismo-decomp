// Structured rewrites of functions from 088F7490 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F7490 {

using namespace gt::game::structured;

// Tail-jumps through the 8-byte entry (target, flags) of the table 0x08CDD78C indexed by the byte at self + 0x100: a zero
// target returns; otherwise self moves by flags >> 1 and, with flags bit 0 set, the target is read at self + target.
void func_088F7490(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 entry = u8_at(rt, self + 0x100u) * 8u + 0x08CDD78Cu;
    const u32 target = word(rt, entry);
    const u32 flags = word(rt, entry + 4u);
    give(ctx, entry);
    if (target == 0u) return;
    const u32 offset = self + static_cast<u32>(signed_of(flags) >> 1);
    u32 next = target;
    if ((flags & 1u) != 0u) {
        give(ctx, offset);
        next = word(rt, word(rt, offset) + target);
    }
    tail_call(ctx, next, {});
}

// Tail-jumps through the 8-byte entry (target, flags) of the table 0x08CDD784 indexed by the byte at self + 0x100: a zero
// target returns; otherwise self moves by flags >> 1 and, with flags bit 0 set, the target is read at self + target.
void func_088F74DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 entry = u8_at(rt, self + 0x100u) * 8u + 0x08CDD784u;
    const u32 target = word(rt, entry);
    const u32 flags = word(rt, entry + 4u);
    give(ctx, entry);
    if (target == 0u) return;
    const u32 offset = self + static_cast<u32>(signed_of(flags) >> 1);
    u32 next = target;
    if ((flags & 1u) != 0u) {
        give(ctx, offset);
        next = word(rt, word(rt, offset) + target);
    }
    tail_call(ctx, next, {});
}

// Copies the two words at `from` (any alignment) to self + 0x24 and self + 0x28; v0 = from + 8.
void func_088F9420(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 from = argument(ctx, 1);
    const u32 low = unaligned_word(rt, from);
    const u32 high = unaligned_word(rt, from + 4u);
    put_unaligned(rt, self + 0x24u, low);
    put_unaligned(rt, self + 0x28u, high);
    give(ctx, from + 8u);
}

// Builds a record at self: vtables, a 0x4C-byte sub-record (0x08B62344) cleared and initialised with the owner stored at
// sub-record + 0x10, and the lazily initialised global 0x08D76148 stored at self + 0xC; v0 = the sub-record.
void func_088F9B68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    constexpr u32 kGuard = 0x08D76138u;
    constexpr u32 kGlobal = 0x08D76148u;
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    put(rt, self, 0x08CC3F38u);
    put(rt, self + 4u, 0u);
    const u32 record = call(rt, ctx, 0x08B62344u, {0x4Cu});
    put(rt, record, 0x08CC3F68u);
    put(rt, record + 4u, 0x08CC3FA0u);
    put(rt, record + 0x18u, 0x08CC3FBCu);
    put(rt, record + 8u, 0u);
    put(rt, record + 0xCu, 0u);
    put(rt, record + 0x10u, 0u);
    put8(rt, record + 0x14u, 0u);
    for (u32 at = record + 0x1Cu; at != record + 0x40u; at += 0xCu) {
        put(rt, at, 0u);
        put(rt, at + 4u, 0u);
        put(rt, at + 8u, 0u);
    }
    call(rt, ctx, 0x08B1C2BCu, {record + 0x40u});
    put(rt, self + 8u, record);
    if (u8_at(rt, kGuard) == 0u) {
        if (call(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
            put(rt, kGlobal, 0x08CC4060u);
            call(rt, ctx, 0x08B64494u, {kGuard});
        }
    }
    const u32 sub_record = word(rt, self + 8u);
    put(rt, self + 0xCu, kGlobal);
    put(rt, sub_record + 0x10u, owner);
    give(ctx, sub_record);
}

// Destroys the object at word(self): releases each element of its two vectors (words +0x10/+0x14 and +4/+8), destroys the
// ranges, moves them to the stack and clears them, then frees each old begin when non-null.
void func_088F9F00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    u32 object = word(rt, self);
    u32 element = word(rt, object + 0x10u);
    if (element != word(rt, object + 0x14u)) {
        do {
            call(rt, ctx, 0x08B03A40u, {word(rt, object + 0x1Cu), word(rt, element)});
            element += 4u;
            object = word(rt, self);
        } while (element != word(rt, object + 0x14u));
    }
    call(rt, ctx, 0x08BBB908u, {object + 0x10u, word(rt, object + 0x10u), word(rt, object + 0x14u)});
    object = word(rt, self);
    element = word(rt, object + 4u);
    if (element != word(rt, object + 8u)) {
        do {
            call(rt, ctx, 0x08B03A04u, {word(rt, object + 0x1Cu), static_cast<u32>(s16_at(rt, element))});
            element += 4u;
            object = word(rt, self);
        } while (element != word(rt, object + 8u));
    }
    call(rt, ctx, 0x08BBB6F8u, {object + 4u, word(rt, object + 4u), word(rt, object + 8u)});
    object = word(rt, self);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x10u), word(rt, object + 0x10u));
    put(rt, object + 0x10u, 0u);
    put(rt, frame.at(0x14u), word(rt, object + 0x14u));
    put(rt, object + 0x14u, 0u);
    put(rt, frame.at(0x18u), word(rt, object + 0x18u));
    put(rt, object + 0x18u, 0u);
    call(rt, ctx, 0x08BBB838u, {word(rt, frame.at(0x10u)), word(rt, frame.at(0x14u)), frame.at(1u)});
    const u32 first_begin = word(rt, frame.at(0x10u));
    if (first_begin != 0u) call(rt, ctx, 0x08B35254u, {first_begin});
    object = word(rt, self);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(4u), word(rt, object + 4u));
    put(rt, object + 4u, 0u);
    put(rt, frame.at(8u), word(rt, object + 8u));
    put(rt, object + 8u, 0u);
    put(rt, frame.at(0xCu), word(rt, object + 0xCu));
    put(rt, object + 0xCu, 0u);
    call(rt, ctx, 0x08BBBA34u, {word(rt, frame.at(4u)), word(rt, frame.at(8u)), frame.at(0u)});
    const u32 second_begin = word(rt, frame.at(4u));
    if (second_begin != 0u) call(rt, ctx, 0x08B35254u, {second_begin});
}

// Walks the polygon edge list built by 0x088FAD1C (self + 4) and tests the point against each edge; on a hit writes the
// edge's plane to `out` and returns the id given in t0, else -1.
void func_088FA8AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 point = argument(ctx, 2);
    const u32 direction = argument(ctx, 3);
    const u32 id = argument(ctx, 4);
    const float negated_x = -float_at(rt, direction);
    const float z = float_at(rt, direction + 8u);
    GuestFrame frame(ctx, 0xC0u);
    put(rt, frame.at(0x4u), direction);
    put_float(rt, frame.at(0x38u), z);
    put_float(rt, frame.at(0x3Cu), negated_x);
    put_float(rt, frame.at(0x30u), z);
    put_float(rt, frame.at(0x34u), negated_x);
    const u32 list = word(rt, self + 4u);
    put(rt, frame.at(0x10u), id);
    put(rt, frame.at(0x14u), id);
    call(rt, ctx, 0x088FAD1Cu, {frame.at(0x60u), list, frame.at(0x10u), direction, id});
    const u32 vertices = word(rt, frame.at(0x60u));
    u32 cursor = word(rt, frame.at(0x64u));
    const u32 end = word(rt, frame.at(0x68u));
    put(rt, frame.at(0x18u), vertices);
    put(rt, frame.at(0x1Cu), cursor);
    put(rt, frame.at(0x20u), end);
    u32 result = 0xFFFFFFFFu;
    while (cursor < end && vertices != 0u) {
        const s32 index = s16_at(rt, cursor);
        cursor += 2u;
        const u32 first = vertices + (static_cast<u32>(index) << 4);
        const s32 link = s16_at(rt, first + 0xCu);
        u32 second = first + 0x10u;
        if (link < 0) second += static_cast<u32>(link) << 4;
        const float point_z = float_at(rt, point + 8u);
        const float point_x = float_at(rt, point);
        const float first_z = float_at(rt, first + 8u);
        const float second_x = float_at(rt, second);
        const float second_z = float_at(rt, second + 8u);
        const float first_x = float_at(rt, first);
        put_float(rt, frame.at(0x44u), first_z - point_z);
        put_float(rt, frame.at(0x40u), first_x - point_x);
        put_float(rt, frame.at(0x48u), second_x - point_x);
        put_float(rt, frame.at(0x4Cu), second_z - point_z);
        call(rt, ctx, 0x08BBBE54u, {frame.at(0x40u), frame.at(0x30u)});
        const u32 low = given(ctx);
        const u32 high = given_high(ctx);
        put(rt, frame.at(0x70u), low);
        put(rt, frame.at(0x74u), high);
        put(rt, frame.at(0x8u), low);
        put(rt, frame.at(0xCu), high);
        call(rt, ctx, 0x08BBBF50u, {frame.at(0x50u), low, high});
        const float along_high = float_at(rt, frame.at(0x54u));
        const float along_low = float_at(rt, frame.at(0x50u));
        const float across_low = float_at(rt, frame.at(0x58u));
        const float along = along_low + along_high;
        const float across = across_low + float_at(rt, frame.at(0x5Cu));
        if (0.0f < along || across < 0.0f) continue;
        float cross = psp_mul(float_at(rt, frame.at(0x40u)), float_at(rt, frame.at(0x4Cu)));
        cross -= psp_mul(float_at(rt, frame.at(0x44u)), float_at(rt, frame.at(0x48u)));
        if (0.0f < cross) continue;
        const float end_x = float_at(rt, second);
        const float start_z = float_at(rt, first + 8u);
        const float end_z = float_at(rt, second + 8u);
        const float start_x = float_at(rt, first);
        put_float(rt, frame.at(0x28u), 0.0f);
        put_float(rt, frame.at(0x24u), end_z - start_z);
        put_float(rt, frame.at(0x2Cu), start_x - end_x);
        const u32 length = call(rt, ctx, 0x08BBBE8Cu, {frame.at(0x24u)});
        put(rt, frame.at(0x0u), length);
        call(rt, ctx, 0x08BBBEF8u, {frame.at(0x24u), length});
        const float normal_z = float_at(rt, frame.at(0x2Cu));
        const float normal_x = float_at(rt, frame.at(0x24u));
        const float normal_y = float_at(rt, frame.at(0x28u));
        put_float(rt, out + 8u, normal_z);
        put_float(rt, out, normal_x);
        put_float(rt, out + 4u, normal_y);
        const float base_z = float_at(rt, first + 8u);
        const float base_x = float_at(rt, first);
        put_float(rt, out + 0x18u, 0.0f);
        const float z_term = psp_mul(normal_z, base_z);
        const float x_term = psp_mul(normal_x, base_x);
        put_float(rt, out + 0x14u, 0.5f);
        put_float(rt, out + 0x10u, 0.5f);
        put_float(rt, out + 0xCu, -(x_term + z_term));
        result = id;
        break;
    }
    give(ctx, result);
}

// Box (three minimum floats at +0, three maximum at +0xC) against a point and direction: per axis 0x088FB274 writes the
// plane entering (or exiting) the slab into `near` / `far`, a point outside moving away answers 0, and the first case
// found continues in 0x088FB3D8(box, near, far, axis + 1); zero direction on all axes answers 0.
void func_088FB728(Runtime &rt, AllegrexContext &ctx) {
    const u32 box = argument(ctx, 0);
    const u32 near = argument(ctx, 1);
    const u32 far = argument(ctx, 2);
    const u32 point = argument(ctx, 3);
    const u32 direction = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    for (u32 axis = 0u;;) {
        const float at = float_at(rt, point + axis * 4u);
        const float low = float_at(rt, box + axis * 4u);
        if (at < low) {
            if (float_at(rt, direction + axis * 4u) <= 0.0f) {
                give(ctx, 0u);
                return;
            }
            call(rt, ctx, 0x088FB274u, {near, point, direction, axis}, {low});
            const float high = float_at(rt, box + 0xCu + axis * 4u);
            call(rt, ctx, 0x088FB274u, {far, point, direction, axis}, {high});
            call(rt, ctx, 0x088FB3D8u, {box, near, far, axis + 1u});
            return;
        }
        const float high = float_at(rt, box + 0xCu + axis * 4u);
        if (high < at) {
            if (0.0f <= float_at(rt, direction + axis * 4u)) {
                give(ctx, 0u);
                return;
            }
            call(rt, ctx, 0x088FB274u, {near, point, direction, axis}, {high});
            const float minimum = float_at(rt, box + axis * 4u);
            call(rt, ctx, 0x088FB274u, {far, point, direction, axis}, {minimum});
            call(rt, ctx, 0x088FB3D8u, {box, near, far, axis + 1u});
            return;
        }
        if (float_at(rt, direction + axis * 4u) != 0.0f) {
            call(rt, ctx, 0x08B79BACu, {near, point, 0xCu});
            const float heading = float_at(rt, direction + axis * 4u);
            const float plane = heading < 0.0f ? float_at(rt, box + axis * 4u)
                                               : float_at(rt, box + 0xCu + axis * 4u);
            call(rt, ctx, 0x088FB274u, {far, point, direction, axis}, {plane});
            call(rt, ctx, 0x088FB3D8u, {box, near, far, axis + 1u});
            return;
        }
        axis += 1u;
        if (axis == 3u) {
            give(ctx, 0u);
            return;
        }
    }
}

// Calls 0x08B1BE58 with the word at second + 0x10 and stores self + 0x10 + index * 8 at self + 0x2C, then tail-jumps to
// 0x088FBDC0 with (self, second, third).
void func_088FBE28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 slots = self + 0x10u;
    u32 slot = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        const u32 index = call(rt, ctx, 0x08B1BE58u, {word(rt, second + 0x10u)});
        slot = slots + index * 8u;
        put(rt, slots + 0x1Cu, slot);
        give(ctx, slot);
    }
    tail_call(ctx, 0x088FBDC0u, {self, second, third});
}

// Looks up entry i in the table at word(word(self)+0x20)+0x48+0x18: i*2 must be below the halfword at +0x10, its index
// (signed halfword at entry + 0x2C) below the halfword at +0x28; returns the word at +0xA4 + index*4, else 0.
void func_088FE5B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 i = argument(ctx, 1);
    const u32 node = word(rt, word(rt, self) + 0x20u);
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, word(rt, node + 0x48u) + 0x18u);
    if (table == 0u) {
        give(ctx, 0u);
        return;
    }
    if (!(signed_of(i * 2u) < static_cast<s32>(u16_at(rt, table + 0x10u)))) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = i * 96u + word(rt, table + 0x30u);
    const u32 index = static_cast<u32>(s16_at(rt, entry + 0x2Cu));
    if (!(signed_of(index) < static_cast<s32>(u16_at(rt, table + 0x28u)))) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, index * 4u + word(rt, table + 0xA4u)));
}

// Under the lock at self + 0x10: clears the byte at +0xB, runs 0x088FE6BC and 0x088FE308, unlocks, runs 0x08B28DC4, then
// releases the helper at +4 through its first virtual (helper, word(self)) and clears both words.
void func_088FE99C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 lock = self + 0x10u;
    call(rt, ctx, guest::heap_lock, {lock});
    put8(rt, self + 0xBu, 0u);
    call(rt, ctx, 0x088FE6BCu, {self});
    call(rt, ctx, 0x088FE308u, {self});
    call(rt, ctx, guest::heap_unlock, {lock});
    call(rt, ctx, 0x08B28DC4u, {lock});
    const u32 helper = word(rt, self + 4u);
    if (helper != 0u) {
        const u32 table = word(rt, helper);
        give(ctx, word(rt, table));
        call_pointer(rt, ctx, word(rt, table), {helper, word(rt, self)});
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
    }
}

// Binary search over the 0x28-byte entries of the table at word(self + 0x58) (keys at +0x24 relative to the first key,
// f12 the key shifted by +0x14 when negative): returns the last index whose key is below f12, or 0 when fewer than two.
void func_08900F94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    float x = float_argument(ctx, 0);
    const u32 table = word(rt, self + 0x58u);
    const float first_key = float_at(rt, table + 0x24u);
    const s32 count = static_cast<s32>(word(rt, self + 0x54u));
    x -= first_key;
    if (x < 0.0f) x += float_at(rt, self + 0x14u);
    if (count < 2) {
        give(ctx, 0u);
        return;
    }
    s32 high = count;
    s32 low = 1;
    do {
        const s32 mid = (high + low) / 2;
        float key = float_at(rt, table + 40u * static_cast<u32>(mid) + 0x24u) - first_key;
        if (key < 0.0f) key += float_at(rt, self + 0x14u);
        if (key < x) {
            low = mid + 1;
        } else {
            high = mid;
        }
    } while (low < high);
    give(ctx, static_cast<u32>(low - 1));
}

} // namespace st_088F7490
} // namespace gt::game

GT_DECOMP(0x088F7490u, gt::game::st_088F7490::func_088F7490, gt::ReturnKind::Word);
GT_DECOMP(0x088F74DCu, gt::game::st_088F7490::func_088F74DC, gt::ReturnKind::Word);
GT_DECOMP(0x088F9420u, gt::game::st_088F7490::func_088F9420, gt::ReturnKind::Word);
GT_DECOMP(0x088F9B68u, gt::game::st_088F7490::func_088F9B68, gt::ReturnKind::Word);
GT_DECOMP(0x088F9F00u, gt::game::st_088F7490::func_088F9F00, gt::ReturnKind::Word);
GT_DECOMP(0x088FA8ACu, gt::game::st_088F7490::func_088FA8AC, gt::ReturnKind::Word);
GT_DECOMP(0x088FB728u, gt::game::st_088F7490::func_088FB728, gt::ReturnKind::Word);
GT_DECOMP(0x088FBE28u, gt::game::st_088F7490::func_088FBE28, gt::ReturnKind::Word);
GT_DECOMP(0x088FE5B4u, gt::game::st_088F7490::func_088FE5B4, gt::ReturnKind::Word);
GT_DECOMP(0x088FE99Cu, gt::game::st_088F7490::func_088FE99C, gt::ReturnKind::Word);
GT_DECOMP(0x08900F94u, gt::game::st_088F7490::func_08900F94, gt::ReturnKind::Word);
