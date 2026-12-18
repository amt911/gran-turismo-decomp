// Big function 0x08C0E874 (a0 = container, a1 = position, a2 = count, a3 = element): vector<12-byte element>::insert(position, count, value).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C0E874 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


// v0 / v1 / f0 of a callee stay in the context, as after the original's `jal`.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A call with no argument register set by hand (the callee only takes what the caller already has).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A call with the argument registers set as the original sets them before the `jal` (a0-a3, t0-t3 in order): what the
// callee does not take keeps the caller's value.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// The compiler's multiply for an element count divided by 12 (the code takes the low half: `mult` then `mflo`):
// `lui 0xAAAA; ori 0xAAAB`.
constexpr u32 kElementEstimate = 0xAAAAAAABu;
// MIPS `ins rt, rs, pos, size` with rs = $zero: clears `size` bits at `pos`.
constexpr u32 insert_zero(u32 value, unsigned position, unsigned size) {
    return value & ~(((1u << size) - 1u) << position);
}

// 0x08C0E874(container = a0, position = a1, count = a2, elements = a3): inserts `count` copies of the 12-byte element
// range at a3 into the container's block at `position`. The container is {block at +0, position field at +4, end at +8}
// of 12-byte elements. The count estimate is `((end - pos) >> 2) * 0xAAAAAAAB` (the compiler's multiply, the low half
// as the code takes it). Not below `count` grows the block: bytes = (est + max(est, count)) * 12 through
// 0x08A5BC20, then 0x08C0E0F8(block, position, new_block, &flag), 0x08C0E1AC(new_block, count, a3, &flag),
// 0x08C0E0F8(position, pos, count * 12 + temp, &flag), 0x08C0DC90(block, pos, &flag), the old block freed with
// 0x08A5BC54, and the three fields replaced. Otherwise a temporary 12-byte guard object is set on the frame (its block
// from 0x08B35840(0x10, size), size = ((a3+4 - *a3) & ~0x1F), filled by 0x08C0D7F8), the tail moved when the distance
// to `position` is below `count` (0x08C0E054 then a backward 0x08C0E654 loop) or the head filled (0x08C0E30C,
// 0x08C0E258), 0x08C0E814 closes it, 0x08BE5888 destroys the guard and 0x08B35254 frees it. v0 is the entry v0 with
// count == 0, else the last call's.
// The compared cases need a0 = a container whose +0 is a live block (shapes: a0 struct 16, +0 ptr) and a3 = a live
// 12-byte range (shapes: a3 struct 16).
void func_08C0E874(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 elements = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), count);  // the `sw` in the count test's delay slot
    if (count == 0u) return;
    const u32 estimate =
        static_cast<u32>(static_cast<s32>(word(rt, container + 8u) - word(rt, container + 4u)) >> 2) * kElementEstimate;
    if (estimate < count) {
        const u32 distance =
            static_cast<u32>(static_cast<s32>(word(rt, container + 4u) - word(rt, container)) >> 2) * kElementEstimate;
        put(rt, frame.at(0xCu), distance);
        if (0x15555555u - distance < count) (void)call_set(rt, ctx, 0x08B5ADDCu, {0x08CA8644u});
        const u32 limit = distance < count ? count : distance;
        const u32 total = distance + limit;
        const u32 bytes = total < distance ? 0xFFFFFFFCu : (total << 4) - (total << 2);
        const u32 block = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        const u32 first = call_set(rt, ctx, 0x08C0E0F8u, {word(rt, container), position, block, frame.at(5u)});
        (void)call_set(rt, ctx, 0x08C0E1ACu, {first, count, elements, frame.at(4u)});
        // asm: s0 = v0 in each `jal`'s delay slot, so s0 is the result of the call before.
        const u32 end_position = call_set(
            rt, ctx, 0x08C0E0F8u, {position, word(rt, container + 4u), (count << 4) - (count << 2) + first, frame.at(3u)});
        (void)call_set(rt, ctx, 0x08C0DC90u, {word(rt, container), word(rt, container + 4u), frame.at(2u)});
        const u32 old_block = word(rt, container);
        if (old_block != 0u)
            (void)call_set(rt, ctx, 0x08A5BC54u,
                           {old_block, static_cast<u32>(static_cast<s32>(word(rt, container + 8u) - old_block) >> 2) << 2,
                            4u});
        // asm: s2 (= the allocation) is the block, s2 + s4 the end (`addu v0, s2, s4`).
        put(rt, container + 8u, block + bytes);
        put(rt, container + 4u, end_position);
        put(rt, container, block);
        ctx.gpr[2] = block + bytes;
        return;
    }
    const u32 range_begin = word(rt, elements);
    const u32 range_size = insert_zero(word(rt, elements + 4u) - range_begin, 0u, 5u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    const u32 temp_block = call_set(rt, ctx, 0x08B35840u, {0x10u, range_size});
    put(rt, frame.at(0x18u), temp_block + range_size);
    put(rt, frame.at(0x10u), temp_block);
    put(rt, frame.at(0x14u), temp_block);
    // asm re-reads both range words after the allocation (`lw a1, 4(s3)` / `lw a0, 0(s3)` after the `jal`).
    const u32 guard_end =
        call_set(rt, ctx, 0x08C0D7F8u, {word(rt, elements), word(rt, elements + 4u), temp_block, frame.at(1u)});
    put(rt, frame.at(0x14u), guard_end);
    const u32 begin = word(rt, container + 4u);
    const u32 shifted = static_cast<u32>(static_cast<s32>(begin - position) >> 2);
    const u32 ahead = shifted * kElementEstimate;
    if (count < ahead) {
        (void)call_set(rt, ctx, 0x08C0E054u, {begin - ((count << 4) - (count << 2)), begin, begin, frame.at(8u)});
        const u32 moved = begin - ((count << 4) - (count << 2));
        const u32 steps = static_cast<u32>(static_cast<s32>(moved - position) >> 2) * kElementEstimate;
        put(rt, container + 4u, word(rt, container + 4u) + ((count << 4) - (count << 2)));  // asm re-reads +4 after the call
        if (static_cast<s32>(steps) > 0) {  // `blez s3`: signed
            u32 source = begin - 0xCu;
            u32 target = moved - 0xCu;
            for (u32 done = 0u;;) {
                if (source != target) (void)call_set(rt, ctx, 0x08C0E654u, {source, target});
                if (++done == steps) break;
                source -= 0xCu;
                target -= 0xCu;
            }
        }
        (void)call_set(rt, ctx, 0x08C0E814u, {position, position + ((count << 4) - (count << 2)), frame.at(0x10u)});
    } else {
        const u32 guard = frame.at(0x10u);
        (void)call_set(rt, ctx, 0x08C0E30Cu, {begin, count - ahead, guard, frame.at(7u)});
        const u32 extra = count - ahead;
        const u32 filled = word(rt, container + 4u) + ((extra << 4) - (extra << 2));
        put(rt, container + 4u, filled);
        (void)call_set(rt, ctx, 0x08C0E258u, {position, begin, filled, frame.at(6u)});
        put(rt, container + 4u, word(rt, container + 4u) + (shifted << 2));
        (void)call_set(rt, ctx, 0x08C0E814u, {position, begin, guard});
    }
    const u32 guard_block = word(rt, frame.at(0x10u));
    (void)call_set(rt, ctx, 0x08BE5888u, {guard_block, word(rt, frame.at(0x14u)), frame.at(0u)});
    if (word(rt, frame.at(0x10u)) != 0u) (void)call_set(rt, ctx, 0x08B35254u, {word(rt, frame.at(0x10u))});  // asm re-reads sp+0x10
}


} // namespace
} // namespace big_08C0E874
} // namespace gt::game

GT_DECOMP(0x08C0E874u, gt::game::big_08C0E874::func_08C0E874, gt::ReturnKind::Word);
