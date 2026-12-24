// Structured rewrites of functions from 08B8B33C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8B33C {

using namespace gt::game::structured;

// Stores in *out what 0x08B8D8B4 builds from at most `count` bytes of the string at `position`; a position past the end calls the
// error handler 0x08B5AEDC first, and the call's own v0 (not the loaded data) stays in v0 at the end of that path.
void func_08B8D96C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 string = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, string);
    const u32 length = word(rt, data - 0xCu);
    if (length < position) {
        give(ctx, 0x08C9C3CCu);  // the error handler leaves its own v0
        call(rt, ctx, 0x08B5AEDCu, {0x08C9C3CCu});
    }
    const u32 rest = length - position;
    if (!(count < rest)) count = rest;
    const u32 result = call(rt, ctx, 0x08B8D8B4u, {data + position, data + count + position, frame.at(0u), count});
    put(rt, out, result);
}

// reserve(vector, count) for 16-byte elements (begin, end, capacity end): moves the elements to a new block of `count` if the
// capacity is smaller. More than 0x0FFFFFFF elements raises the length error.
void func_08B904D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < count) {
        call(rt, ctx, 0x08B5ADDCu, {0x08C9F59Cu});  // throws
        // Should it return, the original goes on with whatever it left in the argument registers.
        count = argument(ctx, 1);
    }
    const u32 begin = word(rt, self);
    const u32 capacity = static_cast<u32>(signed_of(word(rt, self + 8u) - begin) >> 4);
    if (!(capacity < count)) {
        give(ctx, 0u);  // the failed `capacity < count` test
        return;
    }
    const u32 end = word(rt, self + 4u);
    const u32 used = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 16u;
        block = call(rt, ctx, 0x08B35DA0u, {bytes});
    }
    call(rt, ctx, 0x08B9045Cu, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, self);
    const u32 old_end = word(rt, self + 4u);
    call(rt, ctx, 0x08B8FE44u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, self);
    if (old_block != 0u) call(rt, ctx, 0x08B35254u, {old_block});
    put(rt, self + 8u, block + bytes);
    put(rt, self + 4u, block + used * 16u);
    put(rt, self, block);
    give(ctx, block + used * 16u);
}

// Clones the 0x20-byte object at `source` into a new block from 0x08B62344(0x20) with vtable 0x08CC0308; fields +4..+0x1C
// are copied and the new block is returned in v0.
void func_08B9ED9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {0x20u});
    put(rt, copy, 0x08CC0308u);
    for (u32 offset = 4u; offset <= 0x1Cu; offset += 4u) put(rt, copy + offset, word(rt, source + offset));
    give(ctx, copy);
}

// Destroys the object at a0: 0x08CC1918 vtable, clears the records from +0x40 down to +0x28 through 08BA76B8 and frees
// each held pointer with guest::free, releases the node at +0x1C, calls 08B8E5D8(+8, +0xC, sp), frees +8, then sets the
// 0x08CBF518 vtable and calls 08B64654.
void func_08BA7990(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08CC1918u);
    const u32 end = self + 0x28u;
    u32 node = self + 0x40u;
    while (node != end) {
        call(rt, ctx, 0x08BA76B8u, {word(rt, node), word(rt, node + 4u), frame.at(1u)});
        const u32 held = word(rt, node);
        if (held != 0u) call(rt, ctx, guest::free, {held});
        node -= 0xCu;
    }
    const u32 element = word(rt, self + 0x1Cu);
    put(rt, self, 0x08CC18E0u);
    if (element != 0u) release_block(rt, ctx, element);
    call(rt, ctx, 0x08B8E5D8u, {word(rt, self + 8u), word(rt, self + 0xCu), frame.at(0u)});
    const u32 member = word(rt, self + 8u);
    if (member != 0u) call(rt, ctx, guest::free, {member});
    put(rt, self, 0x08CBF518u);
    call(rt, ctx, 0x08B64654u, {self});
}

} // namespace st_08B8B33C
} // namespace gt::game

GT_DECOMP(0x08B8D96Cu, gt::game::st_08B8B33C::func_08B8D96C, gt::ReturnKind::Word);
GT_DECOMP(0x08B904D8u, gt::game::st_08B8B33C::func_08B904D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B9ED9Cu, gt::game::st_08B8B33C::func_08B9ED9C, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7990u, gt::game::st_08B8B33C::func_08BA7990, gt::ReturnKind::Word);
