// Big function 0x08BA9DB8 (a0 = the vector, a1 = the position, a2 = the count, a3 = the value to insert).
// The libstdc++ `vector<element>::insert(position, count, value)` for an 8-byte element {word +0, shared-pointer
// control block +4}; the vector is {begin +0, end +4, end of storage +8}. With room the elements behind the position
// move up (shared-pointer assignments, one use of the old block released each) and the value goes in; without room a
// fresh block of size + max(size, count) elements is built (operator new 0x08B35DA0, free 0x08B35254, the length_error
// throw 0x08B5ADDC with the message at 0x08CA0740 when size + count would not fit).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BA9DB8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal` with its argument registers set as the original sets them before the `jal` (a0 in order): what the
// call does not pass keeps the value the context holds. Afterwards v0 / v1 / f0 are the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `ll v0 / addiu / sc` on a use count (always succeeds on one core): v1 = the address, v0 = 1 afterwards.
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
// The decrement: `ll a0 ... sc`, a0 = the count before, v0 = 1. Answers whether the count was 1.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 before = word(rt, address);
    put(rt, address, before - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = before;
    ctx.gpr[2] = 1u;
    return before == 1u;
}

// `virtual (*object)[slot](object)`: v1 = the vtable, v0 = the target before the call.
void call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    ctx.gpr[2] = word(rt, table + slot);
    (void)call_set(rt, ctx, ctx.gpr[2], {object});
}

// One use of a shared block goes away: at zero its slot 8 runs, then the weak count (+8) goes down and at zero slot 0xC.
void release(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (!count_down(rt, ctx, block + 4u)) return;
    call_slot(rt, ctx, block, 8u);
    if (!count_down(rt, ctx, block + 8u)) return;
    call_slot(rt, ctx, block, 0xCu);
}

} // namespace

void func_08BA9DB8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 vector = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    put(rt, frame.at(0x20u), count);
    if (count == 0u) return;

    const u32 end = word(rt, vector + 4u);
    const u32 room = static_cast<u32>(static_cast<s32>(word(rt, vector + 8u) - end) >> 3);
    if (room < count) {
        // No room: size + max(size, count) elements in a fresh block.
        const u32 begin = word(rt, vector);
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
        put(rt, frame.at(8u), size);
        if (0x1FFFFFFFu - size < count) {
            (void)call_set(rt, ctx, 0x08B5ADDCu, {0x08CA0740u});  // the length_error throw: does not return
            return;
        }
        const u32 grow = size < count ? word(rt, frame.at(0x20u)) : word(rt, frame.at(8u));
        const u32 total = size + grow;
        u32 bytes;
        u32 block = 0u;
        if (total < size) {  // wrapped: the original asks for -8 bytes
            bytes = 0xFFFFFFF8u;
            block = call_set(rt, ctx, 0x08B35DA0u, {bytes});
        } else {
            bytes = total << 3;
            if (total != 0u) block = call_set(rt, ctx, 0x08B35DA0u, {bytes});
        }
        const u32 front = call_set(rt, ctx, 0x08BA9158u, {word(rt, vector), position, block, frame.at(3u)});
        // The fill's own result is not used (it leaves v0 alone): the copy behind it starts after `count` elements
        // from `front`, which the original keeps in s0 across the call.
        (void)call_set(rt, ctx, 0x08BA9108u, {front, word(rt, frame.at(0x20u)), value, frame.at(2u)});
        const u32 new_end = call_set(rt, ctx, 0x08BA9158u,
                                     {position, word(rt, vector + 4u), front + (word(rt, frame.at(0x20u)) << 3), frame.at(1u)});
        (void)call_set(rt, ctx, 0x08BA8D90u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
        const u32 old_begin = word(rt, vector);
        if (old_begin != 0u) (void)call_set(rt, ctx, 0x08B35254u, {old_begin});
        ctx.gpr[2] = block + bytes;
        put(rt, vector + 8u, block + bytes);
        put(rt, vector + 4u, new_end);
        put(rt, vector, block);
        return;
    }

    // Room: the value is copied to a frame element first (one more use of its block).
    const u32 element = frame.at(0xCu);
    const u32 block = word(rt, value + 4u);
    put(rt, frame.at(0x10u), block);
    put(rt, element, word(rt, value));
    if (block != 0u) count_up(rt, ctx, block + 4u);
    const u32 old_end = end;
    const u32 after = static_cast<u32>(static_cast<s32>(old_end - position) >> 3);
    if (count < after) {
        // Fewer new elements than follow the position: the last `count` go up past the end, the rest are assigned
        // backwards (shared-pointer assignment), the new value fills the gap.
        (void)call_set(rt, ctx, 0x08BA91A8u, {old_end - (count << 3), old_end, old_end, frame.at(6u)});
        const u32 moved = word(rt, frame.at(0x20u));
        put(rt, vector + 4u, word(rt, vector + 4u) + (moved << 3));
        u32 source = old_end - (moved << 3);
        u32 target = old_end;
        ctx.gpr[2] = moved << 3; // what the fill below finds in v0 when nothing is assigned
        const s32 middle = static_cast<s32>(source - position) >> 3;
        for (s32 step = 0; step < middle; ++step) {
            source -= 8u;
            target -= 8u;
            const u32 old_block = word(rt, target + 4u);
            ctx.gpr[2] = word(rt, source);
            put(rt, target, ctx.gpr[2]);
            const u32 new_block = word(rt, source + 4u);
            if (new_block == old_block) continue;
            if (new_block != 0u) count_up(rt, ctx, new_block + 4u);
            const u32 previous = word(rt, target + 4u);
            if (previous != 0u) release(rt, ctx, previous);
            put(rt, target + 4u, new_block);
        }
        const u32 filled = word(rt, frame.at(0x20u));
        (void)call_set(rt, ctx, 0x08BA9600u, {position, position + (filled << 3), element});
    } else {
        // At least as many new elements as follow: the surplus is constructed at the end, the followers move up behind
        // it, the value overwrites the old range.
        (void)call_set(rt, ctx, 0x08BA9068u, {old_end, count - after, element, frame.at(5u)});
        const u32 grown = word(rt, vector + 4u) + ((word(rt, frame.at(0x20u)) - after) << 3);
        put(rt, vector + 4u, grown);
        (void)call_set(rt, ctx, 0x08BA90B8u, {position, old_end, grown, frame.at(4u)});
        put(rt, vector + 4u, word(rt, vector + 4u) + (after << 3));
        ctx.gpr[2] = after << 3; // the fill leaves v0 alone for an empty range
        (void)call_set(rt, ctx, 0x08BA9600u, {position, old_end, element});
    }

    // Release the frame element's block (`lw s0, 0x10($sp)`: the word stored above).
    const u32 held = word(rt, frame.at(0x10u));
    if (held != 0u) release(rt, ctx, held);
}

} // namespace big_08BA9DB8
} // namespace gt::game

GT_DECOMP(0x08BA9DB8u, gt::game::big_08BA9DB8::func_08BA9DB8, gt::ReturnKind::Word);
