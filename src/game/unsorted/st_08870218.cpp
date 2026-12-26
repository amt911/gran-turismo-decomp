// Structured rewrites of functions from 08870218 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0887.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08870218
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08870218;

// Destructor of the object at self: releases the child at +0x80 of the object at self+0xC (virtual +0x2C), then the object at
// self+0x10 (virtual +0, with the one at self+0xC), and continues in the base destructor 0x08B64654.
GT_FUNCTION(0x08870218u, func_08870218, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 owner = word(game, self + 0xCu);
        put(game, self, 0x08CBF948u);
        const u32 child = word(game, owner + 0x80u);
        if (child != 0u) {
            call_virtual(game, child, 0x2Cu, {child});
            put(game, word(game, self + 0xCu) + 0x80u, 0u);
        }
        const u32 next = word(game, self + 0x10u);
        if (next != 0u) {
            call_virtual(game, next, 0u, {next, word(game, self + 0xCu)});
            put(game, self + 0x10u, 0u);
            put(game, self + 0xCu, 0u);
        }
        put(game, self, 0x08CBF428u);
    }
    func_08B64654(game, self);
}

// Destructor of a node: releases the object at self+0x10 (virtual +0, with the one at self+0xC), clears both links and continues
// in the base destructor 0x08B64654.
GT_FUNCTION(0x08871338u, func_08871338, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBF9A0u);
        const u32 next = word(game, self + 0x10u);
        if (next != 0u) {
            call_virtual(game, next, 0u, {next, word(game, self + 0xCu)});
            put(game, self + 0x10u, 0u);
            put(game, self + 0xCu, 0u);
        }
        put(game, self, 0x08CBF428u);
    }
    func_08B64654(game, self);
}

// Unless flag (a1) is set: replaces the child held by the holder at self+0xC with the one object (a2) creates (its virtual +0x18),
// and binds the new child to self.
GT_FUNCTION(0x088713A4u, func_088713A4, Void, (Game &game, u32 self, u32 flag, u32 object)) {
    u32 child = 0u;
    u32 table = 0u;
    u32 target = 0u;
    {
        Frame frame(game, 0x20u);
        if (flag != 0u) return;
        u32 holder = word(game, self + 0xCu);
        const u32 old_child = word(game, holder);
        if (old_child != 0u) {
            call_virtual(game, old_child, 0x2Cu, {old_child});
            put(game, word(game, self + 0xCu), 0u);
            holder = word(game, self + 0xCu);
        }
        u32 created = 0u;
        if (object != 0u) created = call_virtual(game, object, 0x18u, {object}).v0;
        put(game, holder, created);
        const u32 bound_holder = word(game, self + 0xCu);
        child = word(game, bound_holder);
        if (child == 0u) {
            return;
        }
        const u32 attach = word(game, word(game, child) + 8u);
        const u32 manager = func_0887BD94(game, 5u);
        call_address(game, attach, {child, manager});
        const u32 attached = word(game, word(game, self + 0xCu));
        call_virtual(game, attached, 0x14u, {attached, self});
        const u32 named_holder = word(game, self + 0xCu);
        const u32 named = word(game, named_holder);
        call_virtual(game, named, 0x18u, {named, 0x08B96774u, named_holder});
        child = word(game, word(game, self + 0xCu));
        table = word(game, child);
        target = word(game, table + 0x28u);
    }
    call_address(game, target, {child});
}

// Initialises the node in the slot at a0: gives it a new 0x70-byte object of three parts, and sets up once the shared static
// object at 0x08D7537C that the node points to.
GT_FUNCTION(0x08871908u, func_08871908, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_0887E1E0(game, self);
    put(game, self, 0x08CBF9A0u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x70u));
    put(game, block, 0u);
    const u32 first_part = block + 4u;
    put_float(game, first_part, 1.0f);
    reset_part_310(game, first_part);
    put_float(game, first_part + 4u, 2.0f);
    const u32 second_part = block + 0x28u;
    put(game, second_part, 0u);
    reset_part_310(game, second_part);
    put_float(game, second_part + 4u, 1.0f);
    const u32 third_part = block + 0x4Cu;
    put(game, third_part, 0u);
    reset_part_310(game, third_part);
    put_float(game, third_part + 4u, 1.0f);
    put(game, first_part + 0x20u, word(game, first_part + 0x20u) | 4u);
    put(game, self + 0xCu, block);
    const u32 guard = 0x08D75370u;
    const u32 shared = 0x08D7537Cu;
    const s32 initialised = s8_at(game, guard);
    if (initialised != 0) {
    } else if (static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, shared, 0x08CBF9C8u);
        func_08B64494(game, guard);
    }
    put(game, self + 0x10u, shared);
}

// Destructor of the object at self: releases the object at self+0x60 (virtual +0, with the value at self+0x5C), destroys the
// member at self+0xC and continues in the base destructor 0x08B64654.
GT_FUNCTION(0x08872150u, func_08872150, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0xCu, 0x08CBFA2Cu);
        put(game, self, 0x08CBFA00u);
        const u32 owned = word(game, self + 0x60u);
        if (owned != 0u) {
            call_virtual(game, owned, 0u, {owned, word(game, self + 0x5Cu)});
            put(game, self + 0x60u, 0u);
            put(game, self + 0x5Cu, 0u);
        }
        put(game, self + 0xCu, 0x08CD7310u);
        func_08AF484C(game, self + 0xCu);
        put(game, self, 0x08CBF428u);
    }
    func_08B64654(game, self);
}

// Builds two 4-float vectors, {0, 0, -f12, 1} and {0, 1, 0, 0}, transforms both by the matrix made from the position (a1) and the
// three angles (a2), and hands the position and both results to the member at self+0xC.
GT_FUNCTION(0x088726B8u, func_088726B8, Void, (Game &game, u32 self, u32 position, u32 angles, float f0)) {
    const float depth = -f0;
    Frame frame(game, 0xD0u);
    const u32 point = frame.at(0u);
    const u32 up = frame.at(0x10u);
    const u32 matrix = frame.at(0x20u);
    const u32 translation = frame.at(0x60u);
    const u32 member = self + 0xCu;
    put_float(game, point + 8u, depth);
    put_float(game, point + 0xCu, 1.0f);
    put_float(game, up + 4u, 1.0f);
    put(game, point, 0u);
    put(game, point + 4u, 0u);
    put(game, up, 0u);
    put(game, up + 8u, 0u);
    put(game, up + 0xCu, 0u);
    func_08B4E648(game, matrix);
    const u32 x = word(game, position);
    const u32 y = word(game, position + 4u);
    const u32 z = word(game, position + 8u);
    put(game, translation + 0x30u, x);
    put(game, translation + 0x34u, y);
    put(game, translation + 0x38u, z);
    put_float(game, translation + 0x3Cu, 1.0f);
    put_float(game, translation, 1.0f);
    put_float(game, translation + 0x14u, 1.0f);
    put_float(game, translation + 0x28u, 1.0f);
    put(game, translation + 0x10u, 0u);
    put(game, translation + 0x20u, 0u);
    put(game, translation + 4u, 0u);
    put(game, translation + 0x24u, 0u);
    put(game, translation + 8u, 0u);
    put(game, translation + 0x18u, 0u);
    put(game, translation + 0xCu, 0u);
    put(game, translation + 0x1Cu, 0u);
    put(game, translation + 0x2Cu, 0u);
    func_08B4E9D4(game, matrix, translation);
    func_08B4F3B0(game, matrix, float_at(game, angles + 4u));
    func_08B4F2E4(game, matrix, float_at(game, angles));
    func_08B4F47C(game, matrix, float_at(game, angles + 8u));
    func_08B4A774(game, point, matrix, point);
    // The second matrix is made from whatever that call left in a1: the original does not load it again.
    func_08B4E648(game, matrix);
    func_08B4F3B0(game, matrix, float_at(game, angles + 4u));
    func_08B4F2E4(game, matrix, float_at(game, angles));
    func_08B4F47C(game, matrix, float_at(game, angles + 8u));
    func_08B4A774(game, up, matrix, up);
    func_08AF43B4(game, member, position);
    func_08AF43D0(game, member, point);
    func_08AF43EC(game, member, up);
}

// When the byte at self+0x74 is set, hands the matrices made from self+0x80 and self+0xC0 to the target (a1) and clears it.
GT_FUNCTION(0x088728C0u, func_088728C0, Void, (Game &game, u32 self, u32 output)) {
    Frame frame(game, 0x90u);
    const u32 pending = u8_at(game, self + 0x74u);
    if (pending == 0u) return;
    const u32 first = frame.at(0x40u);
    const u32 second = frame.at(0u);
    func_08B4E734(game, first, self + 0x80u);
    func_08AF4478(game, output, first, 1.0f);
    func_08B4E734(game, second, self + 0xC0u);
    func_08AF4504(game, output, second);
    put8(game, self + 0x74u, 0u);
}

// Sets bit 1 of the flags of the object at self+0x5C to enabled (a1), then assigns the C string (a2) to its member at +0x104 when
// it is not empty; otherwise 0x08B958A8 builds a temporary string from that member, which is released at once.
GT_FUNCTION(0x08873194u, func_08873194, Void, (Game &game, u32 self, u32 a1, u32 source)) {
    const u32 enabled = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 empty_string = 0x08D75298u;
    const u32 object = word(game, self + 0x5Cu);
    put(game, object + 0x100u, with_bit_field(word(game, object + 0x100u), enabled, 1u, 1u));
    if (source != 0u && u8_at(game, source) != 0u) {
        const u32 target = word(game, self + 0x5Cu);
        const u32 length = gt_libc_strlen(game, source);
        func_08B945C4(game, target + 0x104u, source, length);
        return;
    }
    const u32 target = word(game, self + 0x5Cu);
    put(game, frame.at(4u), empty_string + 0xCu);
    func_08B958A8(game, frame.at(4u), target + 0x104u);
    const u32 data = word(game, frame.at(4u));
    const u32 string = data - 0xCu;
    if (string == empty_string) return;
    if (signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B93554(game, string);
}

// Releases the shared pointers whose control blocks are at self+0x18 and then self+0x10; the last destroy call is a tail call.
GT_FUNCTION(0x08873FA4u, func_08873FA4, Void, (Game &game, u32 self)) {
    u32 block = 0u;
    {
        Frame frame(game, 0x10u);
        release_block(game, word(game, self + 0x18u));
        block = word(game, self + 0x10u);
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const u32 table = word(game, block);
    const u32 target = word(game, table + 0xCu);
    call_address(game, target, {block});
}

} // namespace gt::game
