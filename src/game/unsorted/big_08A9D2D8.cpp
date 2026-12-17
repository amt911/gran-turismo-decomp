// Big function 0x08A9D2D8 (draft from the equivalence fuzzer's pool, fixed against the asm; verified by synthetic cases).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A9D2D8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0 holds its answer (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// ---- 0x08A9D2D8 ----
// (a0 = object, a1 = the name string object, a2 = a pointer to another string object): splits the name along its last '/'
// (0x08BFD224) and '.', keeps the directory in the frame string at +0x34 and the extension in +0x3C, and resolves the name
// through 08A9C7B8 / 08A5BAD8 into the object at frame +0x40; when that has entries, 08A9C1C0 consumes them. v0 = 1 when the
// name was already accepted (0x08A9C778) or the entry list was consumed, else 0. Every string temporary is released where
// the asm releases it (empty representation 0x08D74FD0, free through 08B8542C).
void func_08A9D2D8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const u32 self = ctx.gpr[4];  // s5
    const u32 name = ctx.gpr[5];  // s1
    const u32 other = ctx.gpr[6]; // s4
    const u32 empty_rep = 0x08D74FD0u;
    auto release_temp = [&](u32 slot, u32 scratch) {
        const u32 data = word(rt, slot);
        const u32 header = data - 0xCu;
        if (header == empty_rep) return;
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    };

    if (word(rt, other) == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
    if (call(rt, ctx, 0x08A7BDBCu, {word(rt, other)}) == 0u) {
        if (word(rt, other) == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
        call(rt, ctx, 0x08A7BE18u, {word(rt, other), word(rt, self + 0x34u)});
    }
    if (call(rt, ctx, 0x08A9C778u, {self, name, other}) != 0u) {
        ctx.gpr[2] = 1u;
        return;
    }

    // Two copies of the "empty" name at frame +0x2C / +0x30, the second from the caller's name.
    const u32 empty_value = call(rt, ctx, 0x08A5CC40u);
    call(rt, ctx, 0x08B88F44u, {frame.at(0x2Cu), empty_value});
    call(rt, ctx, 0x08B88F44u, {frame.at(0x30u), name});
    if (call(rt, ctx, 0x08AA43CCu, {name, name}) == 0u) {
        const u32 prefix = call(rt, ctx, 0x08A5CC40u);
        call(rt, ctx, 0x08B89124u, {frame.at(0x28u), prefix, name});
        call(rt, ctx, 0x08B855E0u, {frame.at(0x30u), frame.at(0x28u)});
        release_temp(frame.at(0x28u), frame.at(0xBu));
    }

    // The last '/' (0xFFFFFFFF when absent) splits directory from base name.
    const u32 slash = call(rt, ctx, 0x08BFD224u, {frame.at(0x30u), 0x2Fu, 0xFFFFFFFFu});
    u32 start = 0u; // s1
    if (slash != 0xFFFFFFFFu) {
        start = slash + 1u;
        call(rt, ctx, 0x08B8D96Cu, {frame.at(0x24u), frame.at(0x30u), 0u, start});
        call(rt, ctx, 0x08A5CC14u, {frame.at(0x24u)});
        release_temp(frame.at(0x24u), frame.at(0xAu));
    }
    call(rt, ctx, 0x08B8D96Cu, {frame.at(0x34u), frame.at(0x30u), 0u, start});
    if (word(rt, word(rt, frame.at(0x30u)) - 0xCu) < start) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB2680u});  // std::__throw_out_of_range: does not return
        return;
    }

    // The first '.' of the base name splits it from the extension (+0x3C); the frame +0x38 string holds the rest.
    call(rt, ctx, 0x08B8D96Cu, {frame.at(0x38u), frame.at(0x30u), start, 0xFFFFFFFFu});
    put(rt, frame.at(0x3Cu), empty_rep + 0xCu);
    const u32 dot = call(rt, ctx, 0x08BFD224u, {frame.at(0x38u), 0x2Eu, 0xFFFFFFFFu}); // s1
    if (dot == 0xFFFFFFFFu) {
        call(rt, ctx, 0x08B89054u, {frame.at(0x34u), frame.at(0x38u)});
    } else {
        call(rt, ctx, 0x08B8D96Cu, {frame.at(0x20u), frame.at(0x38u), 0u, dot});
        call(rt, ctx, 0x08B89054u, {frame.at(0x34u), frame.at(0x20u)});
        release_temp(frame.at(0x20u), frame.at(9u));
        if (word(rt, word(rt, frame.at(0x38u)) - 0xCu) < dot) {
            call(rt, ctx, 0x08B5AEDCu, {0x08CB2680u});  // does not return
            return;
        }
        call(rt, ctx, 0x08B8D96Cu, {frame.at(0x1Cu), frame.at(0x38u), dot, 0xFFFFFFFFu});
        call(rt, ctx, 0x08B855E0u, {frame.at(0x3Cu), frame.at(0x1Cu)});
        release_temp(frame.at(0x1Cu), frame.at(8u));
    }

    call(rt, ctx, 0x08A90470u, {frame.at(0x40u), 0x08CF6ED8u});

    // With an extension in +0x3C, compare it (0x08B85EB8 finds the last '.' of it); a non-zero answer skips the second name.
    u32 comparison = 0u; // s0
    bool compared = false;
    if (word(rt, word(rt, frame.at(0x3Cu)) - 0xCu) != 0u) {
        call(rt, ctx, 0x08B85EB8u, {frame.at(0xCu), 0x08CB2698u, frame.at(7u)});
        const u32 left = word(rt, frame.at(0x3Cu));  // a0
        const u32 right = word(rt, frame.at(0xCu));  // s1
        const u32 left_length = word(rt, left - 0xCu);  // a3
        put(rt, frame.at(0x44u), left_length);
        const u32 right_length = word(rt, right - 0xCu); // v1
        put(rt, frame.at(0x48u), right_length);
        // `movz $t0, $v0, $a2`: the scratch word at 0x44 (the left length) is picked when the right one is not shorter.
        const u32 pick = right_length < left_length ? frame.at(0x48u) : frame.at(0x44u);
        const u32 difference = left_length - right_length; // s0
        const u32 answer = call(rt, ctx, 0x08B36170u, {left, right, word(rt, pick)});
        comparison = answer != 0u ? answer : difference;
        compared = true;
        if (right - 0xCu != empty_rep) {
            if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {right - 4u, 0xFFFFFFFFu})) <= 0)
                call(rt, ctx, 0x08B8542Cu, {right - 0xCu, frame.at(6u)});
        }
    }

    if (!compared || comparison == 0u) {
        call(rt, ctx, 0x08B88F44u, {frame.at(0x4Cu), frame.at(0x34u)});
        call(rt, ctx, 0x08BEED1Cu, {frame.at(0x4Cu), 0x08CB2698u, 4u});
        call(rt, ctx, 0x08A9C7B8u, {frame.at(0x18u), self, frame.at(0x4Cu)});
        call(rt, ctx, 0x08A5BAD8u, {frame.at(0x40u), word(rt, frame.at(0x18u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
        release_temp(frame.at(0x4Cu), frame.at(5u));
    }

    u32 result = 0u; // s2
    const u32 resolved = word(rt, frame.at(0x40u));
    if (resolved != 0u) {
        const u32 entries = word(rt, resolved + 0x30u); // s0
        if (entries == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2580u});
        if ((static_cast<s32>(word(rt, entries + 0x20u) - word(rt, entries + 0x1Cu)) >> 2) != 0) {
            call(rt, ctx, 0x08A76AA0u, {frame.at(0x10u)});
            call(rt, ctx, 0x08A9C1C0u,
                 {frame.at(0x14u), self, frame.at(0x40u), other, frame.at(0x10u), 0u, 0u});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
            result = 1u;
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x40u)});
    release_temp(frame.at(0x3Cu), frame.at(4u));
    release_temp(frame.at(0x38u), frame.at(3u));
    release_temp(frame.at(0x34u), frame.at(2u));
    release_temp(frame.at(0x30u), frame.at(1u));
    call(rt, ctx, 0x08A5CC14u, {frame.at(0x2Cu)});
    release_temp(frame.at(0x2Cu), frame.at(0u));
    ctx.gpr[2] = result;
}


} // namespace
} // namespace big_08A9D2D8
} // namespace gt::game

#define BIG08A9D2D8(address, name, kind) GT_DECOMP(address, gt::game::big_08A9D2D8::name, gt::ReturnKind::kind)
BIG08A9D2D8(0x08A9D2D8u, func_08A9D2D8, Word);
