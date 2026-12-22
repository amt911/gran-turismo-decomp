// Big function 0x08B8B0BC (written by hand from the asm).
//
// libstdc++'s __insertion_sort over 24-byte elements {word +0, word +4, a vector of halfwords at +8 (begin, end,
// capacity)}; a0 = first, a1 = last. Elements order by their halfword vector (0x08B8A72C(begin, end, begin, end) is a
// lexicographical compare). For each element after the first, a copy of it (its vector copied into a fresh block through
// 0x08A5BC20 / 0x08B8A654) either goes to the front, the range [first, current) sliding one element up (0x08B8AD88
// assigns the vectors), or is inserted into the sorted part with 0x08B8AFE8 through a second copy of the value; the
// copies' blocks are released (0x08B8A644 walks them, 0x08A5BC54 frees them).
// v0 on exit: an empty range returns the v0 it was entered with; otherwise it is what the last pass left — the free's
// result, or (capacity - begin) >> 1 of the value copy when it holds no block.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B8B0BC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kElement = 0x18u;
constexpr u32 kAllocate = 0x08A5BC20u;   // (bytes, 4): a block
constexpr u32 kFree = 0x08A5BC54u;       // (block, bytes, 4)
constexpr u32 kCopyRange = 0x08B8A654u;  // (first, last, destination, ...): the end of the copy
constexpr u32 kDestroyRange = 0x08B8A644u;
constexpr u32 kLess = 0x08B8A72Cu;       // (begin1, end1, begin2, end2)
constexpr u32 kAssign = 0x08B8AD88u;     // (destination vector, source vector)
constexpr u32 kLinearInsert = 0x08B8AFE8u;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

void func_08B8B0BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    GuestFrame frame(ctx, 0x80u);
    if (first == last) return;
    u32 current = first + kElement;
    if (current == last) return;
    do {
        // The value: the element's two words and a copy of its vector (frame + 0x28: begin, end, capacity).
        put(rt, frame.at(0x20u), word(rt, current));
        put(rt, frame.at(0x24u), word(rt, current + 4u));
        put(rt, frame.at(0x2Cu), 0u);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x30u), 0u);
        const u32 bytes = (word(rt, current + 0xCu) - word(rt, current + 8u)) & ~1u;
        const u32 block = call(rt, ctx, kAllocate, {bytes, 4u});
        put(rt, frame.at(0x28u), block);
        put(rt, frame.at(0x2Cu), block);
        put(rt, frame.at(0x30u), block + bytes);
        const u32 block_end = call(rt, ctx, kCopyRange, {word(rt, current + 8u), word(rt, current + 0xCu), block, frame.at(3u)});
        put(rt, frame.at(0x2Cu), block_end);
        const u32 below = call(rt, ctx, kLess, {word(rt, frame.at(0x28u)), block_end, word(rt, first + 8u), word(rt, first + 0xCu)});
        u32 next = current + kElement;
        if (below != 0u) {
            // Smaller than the first element: slide [first, current) up by one, the value takes the first slot.
            const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(current - first) >> 3) * 0xAAAAAAABu);
            u32 destination = current;
            for (s32 done = 0; done < count; ++done) {
                const u32 source = destination - kElement;
                put(rt, destination, word(rt, source));
                put(rt, destination + 4u, word(rt, source + 4u));
                if (destination + 8u != source + 8u) (void)call(rt, ctx, kAssign, {destination + 8u, source + 8u});
                destination -= kElement;
            }
            put(rt, first, word(rt, frame.at(0x20u)));
            put(rt, first + 4u, word(rt, frame.at(0x24u)));
            if (first + 8u != frame.at(0x28u)) (void)call(rt, ctx, kAssign, {first + 8u, frame.at(0x28u)});
        } else {
            // A second copy of the value at frame + 8, then the unguarded linear insert against it.
            put(rt, frame.at(8u), word(rt, frame.at(0x20u)));
            put(rt, frame.at(0xCu), word(rt, frame.at(0x24u)));
            put(rt, frame.at(0x10u), 0u);
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x18u), 0u);
            const u32 copy_bytes = (word(rt, frame.at(0x2Cu)) - word(rt, frame.at(0x28u))) & ~1u;
            const u32 copy_block = call(rt, ctx, kAllocate, {copy_bytes, 4u});
            const u32 copy_capacity = copy_block + copy_bytes;
            put(rt, frame.at(0x18u), copy_capacity);
            put(rt, frame.at(0x10u), copy_block);
            put(rt, frame.at(0x14u), copy_block);
            const u32 copy_end = call(rt, ctx, kCopyRange,
                                      {word(rt, frame.at(0x28u)), word(rt, frame.at(0x2Cu)), copy_block, frame.at(2u)});
            put(rt, frame.at(0x14u), copy_end);
            (void)call(rt, ctx, kLinearInsert, {current, frame.at(8u), copy_capacity});
            (void)call(rt, ctx, kDestroyRange, {word(rt, frame.at(0x10u)), word(rt, frame.at(0x14u)), frame.at(1u)});
            const u32 begin = word(rt, frame.at(0x10u));
            const s32 span = static_cast<s32>(word(rt, frame.at(0x18u)) - begin) >> 1;
            ctx.gpr[2] = static_cast<u32>(span);
            if (begin != 0u) (void)call(rt, ctx, kFree, {begin, static_cast<u32>(span) << 1, 4u});
        }
        // The value's block is released.
        (void)call(rt, ctx, kDestroyRange, {word(rt, frame.at(0x28u)), word(rt, frame.at(0x2Cu)), frame.at(0u)});
        const u32 value_begin = word(rt, frame.at(0x28u));
        const s32 value_span = static_cast<s32>(word(rt, frame.at(0x30u)) - value_begin) >> 1;
        ctx.gpr[2] = static_cast<u32>(value_span);
        if (value_begin != 0u) (void)call(rt, ctx, kFree, {value_begin, static_cast<u32>(value_span) << 1, 4u});
        current = next;
    } while (current != last);
}

} // namespace
} // namespace big_08B8B0BC
} // namespace gt::game

GT_DECOMP(0x08B8B0BCu, gt::game::big_08B8B0BC::func_08B8B0BC, gt::ReturnKind::Word);
