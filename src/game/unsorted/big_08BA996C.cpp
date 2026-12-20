// 0x08BA996C (a0 = vector, a1 = position, a2 = count, a3 = value): vector<holder>::insert(position, count, value)
// for a holder of two words (object, shared control block). Written from tools.disasm, with the v0 of every point the
// original leaves it at (it is the stale input of the 0x08BA9388 / 0x0888879C callees, whose empty-range exits return
// their entry v0): the retained copy's `sc` result 1, end - position, count * 8, the loop's per-iteration values.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BA996C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// ---- the libstdc++ shared count. Every `ll/sc` pair leaves 1 in v0 (the store-conditional's success); a call leaves
// its result there.
void shared_retain(Runtime &rt, AllegrexContext &ctx, u32 control) {
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
    ctx.gpr[2] = 1u;
}
void shared_release(Runtime &rt, AllegrexContext &ctx, u32 control) {
    const u32 strong = word(rt, control + 4u);
    put(rt, control + 4u, strong - 1u);
    ctx.gpr[2] = 1u;
    if (strong != 1u) return;
    ctx.gpr[2] = call_guest(rt, ctx, word(rt, word(rt, control) + 8u), {control});
    const u32 weak = word(rt, control + 8u);
    put(rt, control + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return;
    ctx.gpr[2] = call_guest(rt, ctx, word(rt, word(rt, control) + 0xCu), {control});
}
// One loop iteration of the backward shift (0x08BA9A5C..): holder = {object +0, control +4}; v0 is the loaded source
// object, then 1 after a retain / release, or a vtable call's result.
void shared_assign(Runtime &rt, AllegrexContext &ctx, u32 dest, u32 source) {
    const u32 object = word(rt, source);
    ctx.gpr[2] = object;
    const u32 previous = word(rt, dest + 4u);
    put(rt, dest, object);
    const u32 control = word(rt, source + 4u);
    if (control == previous) return;
    if (control != 0u) shared_retain(rt, ctx, control);
    if (previous != 0u) shared_release(rt, ctx, previous);
    put(rt, dest + 4u, control);
}
struct HolderVectorHelpers {
    u32 copy_tail;           // 0x08BA9338: copies [a0, a1) to a2
    u32 fill_range;          // 0x08BA9388: assigns the holder at a2 to [a0, a1)
    u32 destroy_holder;      // 0x0888879C: releases the holder at a0
    u32 move_backward;       // 0x08BA91F8
    u32 move_forward;        // 0x08BA9248
    u32 copy_uninitialized;  // 0x08BA92E8
    u32 fill_uninitialized;  // 0x08BA9298
    u32 destroy_range;       // 0x08B8E594
};
constexpr u32 kThrowLength = 0x08B5ADDCu;
constexpr u32 kAllocate = 0x08B35DA0u;
constexpr u32 kDeallocate = 0x08B35254u;
constexpr s32 kHolderShift = 3;  // 8-byte holders
constexpr u32 kHolderSize = 8u;
constexpr u32 kMaxHolders = 0x1FFFFFFFu;
constexpr u32 kNoBytes = 0xFFFFFFF8u;  // the `addiu s4, zero, -8` the overflow path keeps

s32 holder_count(u32 later, u32 earlier) { return static_cast<s32>(later - earlier) >> kHolderShift; }

void holder_vector_insert(Runtime &rt, AllegrexContext &ctx, const HolderVectorHelpers &h, u32 length_message) {
    const u32 vector = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    if (count == 0u) return;  // v0 is left as it came in
    const u32 end = word(rt, vector + 4u);
    if (static_cast<u32>(holder_count(word(rt, vector + 8u), end)) < count) {
        // No room: size + max(size, count) holders, then three range copies.
        const u32 begin = word(rt, vector);
        const s32 size = holder_count(end, begin);
        if (kMaxHolders - static_cast<u32>(size) < count) {
            put(rt, frame.at(8u), static_cast<u32>(size));
            call(rt, ctx, kThrowLength, {length_message});
            return;
        }
        const u32 more = static_cast<u32>(size) >= count ? static_cast<u32>(size) : count;  // movz picks the larger
        const u32 grown = static_cast<u32>(size) + more;
        u32 bytes = kNoBytes;
        u32 fresh = 0u;
        bool allocate = true;
        if (grown >= static_cast<u32>(size)) {
            bytes = grown << kHolderShift;
            allocate = grown != 0u;
        }
        if (allocate) fresh = call(rt, ctx, kAllocate, {bytes});
        const u32 original_begin = word(rt, vector);
        const u32 filled_to = call(rt, ctx, h.copy_uninitialized, {original_begin, position, fresh, frame.at(3u)});
        call(rt, ctx, h.fill_uninitialized, {filled_to, count, value, frame.at(2u)});
        const u32 copied_to = call(rt, ctx, h.copy_uninitialized,
                                   {position, word(rt, vector + 4u), filled_to + count * kHolderSize, frame.at(1u)});
        const u32 end_before = word(rt, vector + 4u);
        const u32 begin_for_destroy = word(rt, vector);
        call(rt, ctx, h.destroy_range, {begin_for_destroy, end_before, frame.at(0u)});
        const u32 begin_after = word(rt, vector);
        if (begin_after != 0u) call(rt, ctx, kDeallocate, {begin_after, end_before, frame.at(0u)});
        const u32 new_end = fresh + bytes;
        put(rt, vector + 8u, new_end);
        put(rt, vector + 4u, copied_to);
        put(rt, vector, fresh);
        ctx.gpr[2] = new_end;
        return;
    }
    // Room: a retained copy of the value on the frame, then either a backward shift or a move out and a fill.
    const u32 object = word(rt, value);
    const u32 control = word(rt, value + 4u);
    put(rt, frame.at(0xCu), object);
    put(rt, frame.at(0x10u), control);
    ctx.gpr[2] = object;
    if (control != 0u) shared_retain(rt, ctx, control);
    const u32 end_now = word(rt, vector + 4u);
    ctx.gpr[2] = end_now - position;  // subu v0, t0, s6
    const u32 after = static_cast<u32>(holder_count(end_now, position));
    if (count < after) {
        call(rt, ctx, h.copy_tail, {end_now - count * kHolderSize, end_now, end_now, frame.at(6u)});
        ctx.gpr[2] = count << kHolderShift;
        const u32 source = end_now - count * kHolderSize;
        const s32 moves = holder_count(source, position);
        put(rt, vector + 4u, word(rt, vector + 4u) + count * kHolderSize);
        for (s32 index = 0; index < moves; ++index) {
            const u32 step = (static_cast<u32>(index) + 1u) * kHolderSize;
            shared_assign(rt, ctx, end_now - step, source - step);
        }
        call(rt, ctx, h.fill_range, {position, position + count * kHolderSize, frame.at(0xCu)});
    } else {
        call(rt, ctx, h.move_backward, {end_now, count - after, frame.at(0xCu), frame.at(5u)});
        const u32 moved = word(rt, vector + 4u) + (count - after) * kHolderSize;
        ctx.gpr[2] = (count - after) << kHolderShift;
        put(rt, vector + 4u, moved);
        call(rt, ctx, h.move_forward, {position, end_now, moved, frame.at(4u)});
        const u32 moved_again = word(rt, vector + 4u) + after * kHolderSize;
        ctx.gpr[2] = after << kHolderShift;
        put(rt, vector + 4u, moved_again);
        call(rt, ctx, h.fill_range, {position, end_now, frame.at(0xCu)});
    }
    call(rt, ctx, h.destroy_holder, {frame.at(0xCu)});
}

void func_08BA996C(Runtime &rt, AllegrexContext &ctx) {
    holder_vector_insert(rt, ctx,
                         HolderVectorHelpers{0x08BA9338u, 0x08BA9388u, 0x0888879Cu, 0x08BA91F8u, 0x08BA9248u,
                                             0x08BA92E8u, 0x08BA9298u, 0x08B8E594u},
                         0x08CA0740u);
}

} // namespace
} // namespace big_08BA996C
} // namespace gt::game

GT_DECOMP(0x08BA996Cu, gt::game::big_08BA996C::func_08BA996C, gt::ReturnKind::Word);
