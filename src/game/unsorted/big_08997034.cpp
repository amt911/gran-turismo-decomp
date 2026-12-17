//
// 0x08997034(self, holder, descending): rebuilds self's stage table from holder's item list. holder[0] is the container; its
// virtual +0x7C answers the count n (a null holder[0] or n == 0 takes the release path below). A vector of 8-byte float pairs
// on the frame (sp + 0x34) is resized to span = (the smallest multiple of 3 >= n - 1) + 1, then for i in 0..n-1 the pair of
// item index (descending ? n - 1 - i : i) is stored at pair i: slot 0x84 fills a smart pointer (out, container, index) and
// slot 0x54 of that item answers each float; the freed temporaries go through 0x08A5B9EC. The tail is filled with the last
// pair (path A copies pair n-1 forward; path B pushes the pair at index 0 through 0x08BF15D4 when the vector is full).
// Then the stage array at self + 0x150 + 12 * bit (bit = bit 2 of the word at +0x12C, xored with 4) and its vector at +8 are
// resized to span / 3 elements of 0x24 bytes (0x08BF0CD0 shrink / 0x08BF1298 grow from the frame temporary at sp + 0x40 that
// 0x089961CC builds); the float at self + 4 * bit + 0x170 is cleared and, per element, four pairs go in through 0x089961E4
// (3 * g + k of the pair vector), 0x08996CBC and 0x08995CB0 run on it and its float is accumulated into self + 4 * bit + 0x170.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08997034 {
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
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kReportNull = 0x08A5BB7Cu;    // the null-object report, argument 0x08CA42E0
constexpr u32 kReportWhat = 0x08CA42E0u;
constexpr u32 kReleaseTemp = 0x08A5B9ECu;   // frees a smart pointer's slot

void func_08997034(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 descending = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(0x74u), self);

    // The release path (no container, or a container that answers 0 items): the stage vector at self + 0x150 + 12 * bit moves out of
    // the object into the frame (sp + 0x28 .. 0x30), is destroyed through 0x08BF0F4C (third argument: sp itself, the allocator slot
    // at the bottom of the frame) and freed through 0x08A5BC54; the float at self + 4 * bit + 0x170 is cleared.
    const auto release_stages = [&]() {
        const u32 bit = ((word(rt, self + 0x12Cu) ^ 4u) >> 2) & 1u;
        const u32 base = self + 0x150u + 12u * bit;
        put(rt, frame.at(0x2Cu), 0u);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x30u), 0u);
        put(rt, frame.at(0x28u), word(rt, base + 8u));
        put(rt, base + 8u, 0u);
        put(rt, frame.at(0x2Cu), word(rt, base + 0xCu));
        put(rt, base + 0xCu, 0u);
        put(rt, frame.at(0x30u), word(rt, base + 0x10u));
        put(rt, base + 0x10u, 0u);
        (void)call(rt, ctx, 0x08BF0F4Cu, {word(rt, frame.at(0x28u)), word(rt, frame.at(0x2Cu)), frame.at(0u)});
        const u32 moved = word(rt, frame.at(0x28u));
        const u32 moved_end = word(rt, frame.at(0x30u));
        if (moved != 0u) (void)call(rt, ctx, 0x08A5BC54u, {moved, ((moved_end - moved) >> 2) << 2, 4u});
        put_float(rt, self + 4u * bit + 0x170u, 0.0f);
        (void)call(rt, ctx, 0x08996200u, {self, 0u});
    };
    if (word(rt, holder) == 0u) {
        release_stages();
        return;
    }
    const u32 container = word(rt, holder);
    const u32 probe = call_indirect(rt, ctx, word(rt, word(rt, container) + 0x7Cu), {container});
    if (probe == 0u) {
        release_stages();
        return;
    }
    const u32 items = word(rt, holder);
    if (items == 0u) (void)call(rt, ctx, kReportNull, {kReportWhat});
    const u32 total = call_indirect(rt, ctx, word(rt, word(rt, items) + 0x7Cu), {items});
    // The pair vector on the frame (begin sp + 0x34, end sp + 0x38, capacity sp + 0x3C) starts empty.
    put(rt, frame.at(0x34u), 0u);
    put(rt, frame.at(0x38u), 0u);
    put(rt, frame.at(0x3Cu), 0u);
    const u32 last_index = total - 1u;
    u32 multiple = last_index;
    while (multiple % 3u != 0u) ++multiple;
    const u32 span = multiple + 1u;

    // Resize the pair vector on the frame (begin sp + 0x34, end sp + 0x38, capacity sp + 0x3C).
    const u32 end = word(rt, frame.at(0x38u));
    const u32 begin = word(rt, frame.at(0x34u));
    const u32 have = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    if (span < have) {
        (void)call(rt, ctx, 0x08BF1080u, {frame.at(0x34u), begin + 8u * span, end});  // a2 = the end pointer, still live in the original
    } else {
        (void)call(rt, ctx, 0x08BF1768u, {frame.at(0x34u), end, span - have, frame.at(0x18u)});
    }

    // One item's pair into pair `slot`: virtual 0x84 fills the smart pointer at out, virtual 0x54 of the item answers a float.
    // (The original reuses s0 for those stack slots -- lw s0, 0x14(sp) / 0x8(sp) / 0x4(sp) -- after saving the caller's s0, which
    // tools.sp_loads flags; the slots are the smart-pointer out values, not a saved register.)
    const auto store_pair = [&](u32 index, u32 slot, u32 outer_out, u32 inner_out, u32 other_out) {
        u32 item = word(rt, holder);
        if (item == 0u) (void)call(rt, ctx, kReportNull, {kReportWhat});
        call_indirect(rt, ctx, word(rt, word(rt, item) + 0x84u), {frame.at(outer_out), item, index});
        const u32 first = word(rt, frame.at(outer_out));
        if (first == 0u) (void)call(rt, ctx, kReportNull, {kReportWhat});
        call_indirect(rt, ctx, word(rt, word(rt, first) + 0x84u), {frame.at(inner_out), first, 0u});
        const u32 part = word(rt, frame.at(inner_out));
        if (part == 0u) (void)call(rt, ctx, kReportNull, {kReportWhat});
        const float low = call_indirect(rt, ctx, word(rt, word(rt, part) + 0x54u), {part}, {}).f0;
        put_float(rt, word(rt, frame.at(0x34u)) + 8u * slot, low);
        (void)call(rt, ctx, kReleaseTemp, {frame.at(inner_out)});
        const u32 again = word(rt, frame.at(outer_out));
        if (again == 0u) (void)call(rt, ctx, kReportNull, {kReportWhat});
        call_indirect(rt, ctx, word(rt, word(rt, again) + 0x84u), {frame.at(other_out), again, 1u});
        const u32 part2 = word(rt, frame.at(other_out));
        if (part2 == 0u) (void)call(rt, ctx, kReportNull, {kReportWhat});
        const float high = call_indirect(rt, ctx, word(rt, word(rt, part2) + 0x54u), {part2}, {}).f0;
        put_float(rt, word(rt, frame.at(0x34u)) + 8u * slot + 4u, high);
        (void)call(rt, ctx, kReleaseTemp, {frame.at(other_out)});
        (void)call(rt, ctx, kReleaseTemp, {frame.at(outer_out)});
    };

    if (descending != 0u) {
        for (u32 i = 0u, index = total - 1u; i != total; ++i, --index) store_pair(index, i, 0x14u, 0x8u, 0x4u);
        // Fill the tail with pair 0 (pushed through 0x08BF15D4 when the vector has no room).
        const u32 base = word(rt, frame.at(0x34u));
        const float low = float_at(rt, base);
        const float high = float_at(rt, base + 4u);
        put_float(rt, frame.at(0x20u), low);
        put_float(rt, frame.at(0x24u), high);
        if (total < span) {
            const u32 count = span - total;
            for (u32 i = 0u; i != count; ++i) {
                const u32 tail = word(rt, frame.at(0x38u));
                const u32 capacity = word(rt, frame.at(0x3Cu));
                if (tail == capacity) {
                    (void)call(rt, ctx, 0x08BF15D4u, {frame.at(0x34u), tail, frame.at(0x20u)});
                } else {
                    if (tail != 0u) {
                        put_float(rt, tail, low);
                        put_float(rt, tail + 4u, high);
                    }
                    put(rt, frame.at(0x38u), word(rt, frame.at(0x38u)) + 8u);
                }
            }
        }
    } else {
        for (u32 i = 0u; i != total; ++i) store_pair(i, i, 0x14u, 0x10u, 0xCu);
        // Fill the tail with pair total - 1, copied forward in place.
        if (total < span) {
            const u32 source = word(rt, frame.at(0x34u)) + 8u * (total - 1u);
            const float low = float_at(rt, source);
            const float high = float_at(rt, source + 4u);
            const u32 count = span - total;
            u32 offset = 8u * total;
            for (u32 i = 0u; i != count; ++i) {
                const u32 base = word(rt, frame.at(0x34u));
                put_float(rt, base + offset, low);
                put_float(rt, base + offset + 4u, high);
                offset += 8u;
            }
        }
    }

    // The stage array at self + 0x150 + 12 * bit: its vector at + 8 grows to span / 3 elements of 0x24 bytes.
    const u32 bit = ((word(rt, self + 0x12Cu) ^ 4u) >> 2) & 1u;
    const u32 base = self + 0x150u + 12u * bit;
    const u32 groups = (span - 1u) / 3u;
    put(rt, frame.at(0x70u), base + 8u);
    (void)call(rt, ctx, 0x089961CCu, {frame.at(0x40u)});
    const u32 begin2 = word(rt, base + 8u);
    const u32 end2 = word(rt, base + 0xCu);
    const u32 room = (end2 - begin2) / 36u;
    if (groups < room) {
        (void)call(rt, ctx, 0x08BF0CD0u, {base + 8u, begin2 + 36u * groups, end2});  // a2 = end2 (lw a2,4(v1) at 0x089974B8)
    } else {
        (void)call(rt, ctx, 0x08BF1298u, {base + 8u, end2, groups - room, frame.at(0x40u)});
    }
    put_float(rt, self + 4u * bit + 0x170u, 0.0f);
    for (u32 group = 0u; group != groups; ++group) {
        const u32 element = word(rt, word(rt, frame.at(0x70u))) + 0x24u * group;
        for (u32 k = 0u; k != 4u; ++k) {
            (void)call(rt, ctx, 0x089961E4u, {element, k, word(rt, frame.at(0x34u)) + 0x18u * group + 8u * k});
        }
        (void)call(rt, ctx, 0x08996CBCu, {element});
        const float reach = float_at(rt, self + 4u * bit + 0x170u) + call_result(rt, ctx, 0x08995CB0u, {element}).f0;
        put_float(rt, self + 4u * bit + 0x170u, reach);
    }
    (void)call(rt, ctx, 0x08BF0BF0u, {word(rt, frame.at(0x34u)), word(rt, frame.at(0x38u)), frame.at(1u)});
    if (word(rt, frame.at(0x34u)) != 0u) (void)call(rt, ctx, 0x08B35254u, {word(rt, frame.at(0x34u))});
    (void)call(rt, ctx, 0x08996200u, {self, 0u});
}
} // namespace
} // namespace big_08997034
} // namespace gt::game

GT_DECOMP(0x08997034u, gt::game::big_08997034::func_08997034, gt::ReturnKind::Word);
