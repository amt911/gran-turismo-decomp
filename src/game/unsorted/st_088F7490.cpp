// Structured rewrites of functions from 088F7490 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-jumps through the 8-byte entry (target, flags) of the table 0x08CDD78C indexed by the byte at self + 0x100: a zero
// target returns; otherwise self moves by flags >> 1 and, with flags bit 0 set, the target is read at self + target.
GT_FUNCTION(0x088F7490u, func_088F7490, Void, (Game &game, u32 self, u32 a1)) {
    const u32 entry = u8_at(game, self + 0x100u) * 8u + 0x08CDD78Cu;
    const u32 target = word(game, entry);
    const u32 flags = word(game, entry + 4u);
    if (target == 0u) return;
    const u32 offset = self + static_cast<u32>(signed_of(flags) >> 1);
    u32 next = target;
    if ((flags & 1u) != 0u) {
        next = word(game, word(game, offset) + target);
    }
    call_address(game, next, {self, a1});
}

// Tail-jumps through the 8-byte entry (target, flags) of the table 0x08CDD784 indexed by the byte at self + 0x100: a zero
// target returns; otherwise self moves by flags >> 1 and, with flags bit 0 set, the target is read at self + target.
GT_FUNCTION(0x088F74DCu, func_088F74DC, Void, (Game &game, u32 self, u32 a1)) {
    const u32 entry = u8_at(game, self + 0x100u) * 8u + 0x08CDD784u;
    const u32 target = word(game, entry);
    const u32 flags = word(game, entry + 4u);
    if (target == 0u) return;
    const u32 offset = self + static_cast<u32>(signed_of(flags) >> 1);
    u32 next = target;
    if ((flags & 1u) != 0u) {
        next = word(game, word(game, offset) + target);
    }
    call_address(game, next, {self, a1});
}

// Builds a record at self: vtables, a 0x4C-byte sub-record (0x08B62344) cleared and initialised with the owner stored at
// sub-record + 0x10, and the lazily initialised global 0x08D76148 stored at self + 0xC; v0 = the sub-record.
GT_FUNCTION(0x088F9B68u, func_088F9B68, Word, (Game &game, u32 self, u32 owner)) {
    constexpr u32 kGuard = 0x08D76138u;
    constexpr u32 kGlobal = 0x08D76148u;
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    put(game, self, 0x08CC3F38u);
    put(game, self + 4u, 0u);
    const u32 record = static_cast<u32>(func_08B62344(game, 0x4Cu));
    put(game, record, 0x08CC3F68u);
    put(game, record + 4u, 0x08CC3FA0u);
    put(game, record + 0x18u, 0x08CC3FBCu);
    put(game, record + 8u, 0u);
    put(game, record + 0xCu, 0u);
    put(game, record + 0x10u, 0u);
    put8(game, record + 0x14u, 0u);
    for (u32 at = record + 0x1Cu; at != record + 0x40u; at += 0xCu) {
        put(game, at, 0u);
        put(game, at + 4u, 0u);
        put(game, at + 8u, 0u);
    }
    func_08B1C2BC(game, record + 0x40u);
    put(game, self + 8u, record);
    if (u8_at(game, kGuard) == 0u) {
        if (static_cast<u32>(func_08B6441C(game, kGuard)) != 0u) {
            put(game, kGlobal, 0x08CC4060u);
            func_08B64494(game, kGuard);
        }
    }
    const u32 sub_record = word(game, self + 8u);
    put(game, self + 0xCu, kGlobal);
    put(game, sub_record + 0x10u, owner);
    return sub_record;
}

// Destroys the object at word(self): releases each element of its two vectors (words +0x10/+0x14 and +4/+8), destroys the
// ranges, moves them to the stack and clears them, then frees each old begin when non-null.
GT_FUNCTION(0x088F9F00u, func_088F9F00, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    u32 object = word(game, self);
    u32 element = word(game, object + 0x10u);
    if (element != word(game, object + 0x14u)) {
        do {
            func_08B03A40(game, word(game, object + 0x1Cu), word(game, element));
            element += 4u;
            object = word(game, self);
        } while (element != word(game, object + 0x14u));
    }
    func_08BBB908(game, object + 0x10u, word(game, object + 0x10u), word(game, object + 0x14u));
    object = word(game, self);
    element = word(game, object + 4u);
    if (element != word(game, object + 8u)) {
        do {
            func_08B03A04(game, word(game, object + 0x1Cu), static_cast<u32>(s16_at(game, element)));
            element += 4u;
            object = word(game, self);
        } while (element != word(game, object + 8u));
    }
    func_08BBB6F8(game, object + 4u, word(game, object + 4u), word(game, object + 8u));
    object = word(game, self);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x10u), word(game, object + 0x10u));
    put(game, object + 0x10u, 0u);
    put(game, frame.at(0x14u), word(game, object + 0x14u));
    put(game, object + 0x14u, 0u);
    put(game, frame.at(0x18u), word(game, object + 0x18u));
    put(game, object + 0x18u, 0u);
    func_08BBB838(game, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)));
    const u32 first_begin = word(game, frame.at(0x10u));
    if (first_begin != 0u) gt_libc_free(game, first_begin);
    object = word(game, self);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(4u), word(game, object + 4u));
    put(game, object + 4u, 0u);
    put(game, frame.at(8u), word(game, object + 8u));
    put(game, object + 8u, 0u);
    put(game, frame.at(0xCu), word(game, object + 0xCu));
    put(game, object + 0xCu, 0u);
    func_08BBBA34(game, word(game, frame.at(4u)), word(game, frame.at(8u)));
    const u32 second_begin = word(game, frame.at(4u));
    if (second_begin != 0u) gt_libc_free(game, second_begin);
}

// Walks the polygon edge list built by 0x088FAD1C (self + 4) and tests the point against each edge; on a hit writes the
// edge's plane to `out` and returns the id given in t0, else -1.
GT_FUNCTION(0x088FA8ACu, func_088FA8AC, Word, (Game &game, u32 self, u32 out, u32 point, u32 direction, u32 id)) {
    const float negated_x = -float_at(game, direction);
    const float z = float_at(game, direction + 8u);
    Frame frame(game, 0xC0u);
    put(game, frame.at(0x4u), direction);
    put_float(game, frame.at(0x38u), z);
    put_float(game, frame.at(0x3Cu), negated_x);
    put_float(game, frame.at(0x30u), z);
    put_float(game, frame.at(0x34u), negated_x);
    const u32 list = word(game, self + 4u);
    put(game, frame.at(0x10u), id);
    put(game, frame.at(0x14u), id);
    func_088FAD1C(game, frame.at(0x60u), list, frame.at(0x10u));
    const u32 vertices = word(game, frame.at(0x60u));
    u32 cursor = word(game, frame.at(0x64u));
    const u32 end = word(game, frame.at(0x68u));
    put(game, frame.at(0x18u), vertices);
    put(game, frame.at(0x1Cu), cursor);
    put(game, frame.at(0x20u), end);
    u32 result = 0xFFFFFFFFu;
    while (cursor < end && vertices != 0u) {
        const s32 index = s16_at(game, cursor);
        cursor += 2u;
        const u32 first = vertices + (static_cast<u32>(index) << 4);
        const s32 link = s16_at(game, first + 0xCu);
        u32 second = first + 0x10u;
        if (link < 0) second += static_cast<u32>(link) << 4;
        const float point_z = float_at(game, point + 8u);
        const float point_x = float_at(game, point);
        const float first_z = float_at(game, first + 8u);
        const float second_x = float_at(game, second);
        const float second_z = float_at(game, second + 8u);
        const float first_x = float_at(game, first);
        put_float(game, frame.at(0x44u), first_z - point_z);
        put_float(game, frame.at(0x40u), first_x - point_x);
        put_float(game, frame.at(0x48u), second_x - point_x);
        put_float(game, frame.at(0x4Cu), second_z - point_z);
        const u64 both = func_08BBBE54(game, frame.at(0x40u), frame.at(0x30u));
        const u32 low = static_cast<u32>(both);
        const u32 high = static_cast<u32>(both >> 32);
        put(game, frame.at(0x70u), low);
        put(game, frame.at(0x74u), high);
        put(game, frame.at(0x8u), low);
        put(game, frame.at(0xCu), high);
        func_08BBBF50(game, frame.at(0x50u), low, high);
        const float along_high = float_at(game, frame.at(0x54u));
        const float along_low = float_at(game, frame.at(0x50u));
        const float across_low = float_at(game, frame.at(0x58u));
        const float along = along_low + along_high;
        const float across = across_low + float_at(game, frame.at(0x5Cu));
        if (0.0f < along || across < 0.0f) continue;
        float cross = psp_mul(float_at(game, frame.at(0x40u)), float_at(game, frame.at(0x4Cu)));
        cross -= psp_mul(float_at(game, frame.at(0x44u)), float_at(game, frame.at(0x48u)));
        if (0.0f < cross) continue;
        const float end_x = float_at(game, second);
        const float start_z = float_at(game, first + 8u);
        const float end_z = float_at(game, second + 8u);
        const float start_x = float_at(game, first);
        put_float(game, frame.at(0x28u), 0.0f);
        put_float(game, frame.at(0x24u), end_z - start_z);
        put_float(game, frame.at(0x2Cu), start_x - end_x);
        const u32 length = func_08BBBE8C(game, frame.at(0x24u));
        put(game, frame.at(0x0u), length);
        func_08BBBEF8(game, frame.at(0x24u), length);
        const float normal_z = float_at(game, frame.at(0x2Cu));
        const float normal_x = float_at(game, frame.at(0x24u));
        const float normal_y = float_at(game, frame.at(0x28u));
        put_float(game, out + 8u, normal_z);
        put_float(game, out, normal_x);
        put_float(game, out + 4u, normal_y);
        const float base_z = float_at(game, first + 8u);
        const float base_x = float_at(game, first);
        put_float(game, out + 0x18u, 0.0f);
        const float z_term = psp_mul(normal_z, base_z);
        const float x_term = psp_mul(normal_x, base_x);
        put_float(game, out + 0x14u, 0.5f);
        put_float(game, out + 0x10u, 0.5f);
        put_float(game, out + 0xCu, -(x_term + z_term));
        result = id;
        break;
    }
    return result;
}

// Box (three minimum floats at +0, three maximum at +0xC) against a point and direction: per axis 0x088FB274 writes the
// plane entering (or exiting) the slab into `near` / `far`, a point outside moving away answers 0, and the first case
// found continues in 0x088FB3D8(box, near, far, axis + 1); zero direction on all axes answers 0.
GT_FUNCTION(0x088FB728u, func_088FB728, Word, (Game &game, u32 box, u32 near, u32 far, u32 point, u32 direction)) {
    Frame frame(game, 0x40u);
    for (u32 axis = 0u;;) {
        const float at = float_at(game, point + axis * 4u);
        const float low = float_at(game, box + axis * 4u);
        if (at < low) {
            if (float_at(game, direction + axis * 4u) <= 0.0f) {
                return 0u;
            }
            func_088FB274(game, near, point, direction, axis, low);
            const float high = float_at(game, box + 0xCu + axis * 4u);
            func_088FB274(game, far, point, direction, axis, high);
            return func_088FB3D8(game, box, near, far, axis + 1u);
        }
        const float high = float_at(game, box + 0xCu + axis * 4u);
        if (high < at) {
            if (0.0f <= float_at(game, direction + axis * 4u)) {
                return 0u;
            }
            func_088FB274(game, near, point, direction, axis, high);
            const float minimum = float_at(game, box + axis * 4u);
            func_088FB274(game, far, point, direction, axis, minimum);
            return func_088FB3D8(game, box, near, far, axis + 1u);
        }
        if (float_at(game, direction + axis * 4u) != 0.0f) {
            gt_libc_memmove(game, near, point, 0xCu);
            const float heading = float_at(game, direction + axis * 4u);
            const float plane = heading < 0.0f ? float_at(game, box + axis * 4u)
                                               : float_at(game, box + 0xCu + axis * 4u);
            func_088FB274(game, far, point, direction, axis, plane);
            return func_088FB3D8(game, box, near, far, axis + 1u);
        }
        axis += 1u;
        if (axis == 3u) {
            return 0u;
        }
    }
}

// Calls 0x08B1BE58 with the word at second + 0x10 and stores self + 0x10 + index * 8 at self + 0x2C, then tail-jumps to
// 0x088FBDC0 with (self, second, third).
GT_FUNCTION(0x088FBE28u, func_088FBE28, Void, (Game &game, u32 self, u32 second, u32 third)) {
    const u32 slots = self + 0x10u;
    u32 slot = 0u;
    {
        Frame frame(game, 0x20u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        const u32 index = func_08B1BE58(game, word(game, second + 0x10u));
        slot = slots + index * 8u;
        put(game, slots + 0x1Cu, slot);
    }
    func_088FBDC0(game, self, second, third);
}

// Looks up entry i in the table at word(word(self)+0x20)+0x48+0x18: i*2 must be below the halfword at +0x10, its index
// (signed halfword at entry + 0x2C) below the halfword at +0x28; returns the word at +0xA4 + index*4, else 0.
GT_FUNCTION(0x088FE5B4u, func_088FE5B4, Word, (Game &game, u32 self, u32 i)) {
    const u32 node = word(game, word(game, self) + 0x20u);
    if (node == 0u) {
        return 0u;
    }
    const u32 table = word(game, word(game, node + 0x48u) + 0x18u);
    if (table == 0u) {
        return 0u;
    }
    if (!(signed_of(i * 2u) < static_cast<s32>(u16_at(game, table + 0x10u)))) {
        return 0u;
    }
    const u32 entry = i * 96u + word(game, table + 0x30u);
    const u32 index = static_cast<u32>(s16_at(game, entry + 0x2Cu));
    if (!(signed_of(index) < static_cast<s32>(u16_at(game, table + 0x28u)))) {
        return 0u;
    }
    return word(game, index * 4u + word(game, table + 0xA4u));
}

// Under the lock at self + 0x10: clears the byte at +0xB, runs 0x088FE6BC and 0x088FE308, unlocks, runs 0x08B28DC4, then
// releases the helper at +4 through its first virtual (helper, word(self)) and clears both words.
GT_FUNCTION(0x088FE99Cu, func_088FE99C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 lock = self + 0x10u;
    gt_libc_page_heap_heap_lock(game, lock);
    put8(game, self + 0xBu, 0u);
    func_088FE6BC(game, self);
    func_088FE308(game, self);
    gt_libc_page_heap_heap_unlock(game, lock);
    func_08B28DC4(game, lock);
    const u32 helper = word(game, self + 4u);
    if (helper != 0u) {
        const u32 table = word(game, helper);
        call_pointer(game, word(game, table), {helper, word(game, self)});
        put(game, self, 0u);
        put(game, self + 4u, 0u);
    }
}

} // namespace gt::game
