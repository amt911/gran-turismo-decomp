// New batch main-2076 (draft, unverified): re-drafts of functions the gate rejected or that two drafters skipped.
// Every body is hand-written structured C from tools.disasm; delay slots are read as "before the branch / call", the
// frame is the prologue's `addiu sp, sp, -N`, `v0` ends as the asm leaves it on every path (a branch-likely delay slot
// does not run when the branch is not taken), and every argument register a callee reads is passed. The callee-saved
// registers are only written where the original keeps a value a callee can see (a saved-register block), and are put
// back before the return or the tail call.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2076 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// The `lui` half a relocated address loads on its own (0x08CB22F8 -> 0x08CB0000, 0x08CFFAAC -> 0x08D00000).
constexpr u32 high_half(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
// ll / sc decrement of the word at `address`: true when it was 1 (nothing else runs here, so sc always succeeds).
bool decrement_reaches_zero(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old == 1u;
}

// 0x0891FD68 (a0 = self): vtable 0x08CC5DC8; thirteen words from +0x250 (step 4) are released when non-null through
// their second virtual (called with the object, v0 holding the vtable as the `jalr $v1` leaves it) and cleared; then a
// tail call to 0x08925FF8(self).

// 0x08C7A064 (a0 = self, a1 = source): copies the source's header word, its four relative offsets (each word at
// pointer - 0xC) applied to self, and the six payload words into the new object, then 0x08C771D4(self + 0xC) and
// 0x08C54A7C(self + (*self)->offset, self + 0xC).

// 0x08B17848 (a0 = self, a1 / a2 / a3 / t0 / t1): 0x08B34888(0x08D61100, a1, a2, a3); the base at +0x24, the masked
// flag byte at +0x28, 0x08B26B28(self, a3, t0); +0x1C = a1 + a2, +0x14 / +0x18 = a1; 0x08B7B2E4(self + 0x2C) (which
// stores s0-s7, sp, fp, ra and f20-f31 there, so the s-registers hold the asm's values) and 0x08B25968(self) when it
// answers 0; 0x08B34B24(0x08D61100). v0 = word(+0x1C) - word(+0x14).

// 0x0882D758 (a0 = self): base 0x08A2A154, vtable 0x08CBBBC0; a 0x10-byte block built by 0x08865D1C with
// 0x08A21F8C(block + 8, 0x08CF6ED8) and 0x08835AA8(block + 0xC) stored at +0x18; the guarded 0x08D75160 global
// (vtable 0x08CBE908) initialized once; +0x1C = 0x08D75168, then 0x08860050(block) answers into +0x14.

// 0x089DE0D8 (a0 = self, a1 = source of float pairs, a2 = count): the vector at self + 0xEC + 12 * bit7(self+0x140)
// grown by 0x08BF1080(begin field, begin + index, end) when it has room, else by 0x08BF1768(field, end,
// count - room, sp); then `count` pairs copied in. v0 = self + 12 * bit7 when it copied, else the grow's result.
void func_089DE0D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 flag = (word(rt, self + 0x140u) >> 7) & 1u;
    const u32 field = self + 0xECu + flag * 12u;
    const u32 begin = word(rt, field);
    const u32 end = word(rt, field + 4u);
    const u32 room = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    u32 answer;
    ctx.gpr[2] = room; // v0 holds the room the grow calls get
    if (count < room) {
        answer = call(rt, ctx, 0x08BF1080u, {field, begin + count * 8u, end});
    } else {
        answer = call(rt, ctx, 0x08BF1768u, {field, end, count - room, frame.at(0u)});
    }
    if (count != 0u) {
        u32 target = begin;
        for (u32 i = 0u; i < count; ++i) {
            put_float(rt, target, float_at(rt, source + i * 8u));
            put_float(rt, target + 4u, float_at(rt, source + i * 8u + 4u));
            target += 8u;
        }
        answer = self + flag * 12u;
    }
    ctx.gpr[2] = answer;
}

// 0x089DE240: the same copy through the vector at self + 0x104 + 12 * bit8(self+0x140).
void func_089DE240(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 flag = (word(rt, self + 0x140u) >> 8) & 1u;
    const u32 field = self + 0x104u + flag * 12u;
    const u32 begin = word(rt, field);
    const u32 end = word(rt, field + 4u);
    const u32 room = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    u32 answer;
    ctx.gpr[2] = room; // v0 holds the room the grow calls get
    if (count < room) {
        answer = call(rt, ctx, 0x08BF1080u, {field, begin + count * 8u, end});
    } else {
        answer = call(rt, ctx, 0x08BF1768u, {field, end, count - room, frame.at(0u)});
    }
    if (count != 0u) {
        u32 target = begin;
        for (u32 i = 0u; i < count; ++i) {
            put_float(rt, target, float_at(rt, source + i * 8u));
            put_float(rt, target + 4u, float_at(rt, source + i * 8u + 4u));
            target += 8u;
        }
        answer = self + flag * 12u;
    }
    ctx.gpr[2] = answer;
}

// Copy-construct a vector of words (0x08B2A9D0 / 0x08B2AEC4, a0 = out, a1 = source {allocator, begin, end}):
// length check, 0x08B62344(bytes), 0x08C503D4(block, count, &0, &byte), then the words copied while dest <= end - 4.
// v0 = 1: the loop's final `sltu`, whose `beql` delay does not run once the branch is not taken.
void copy_vector(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    put(rt, out, word(rt, source));
    put(rt, out + 4u, 0u);
    put(rt, out + 8u, 0u);
    put(rt, out + 0xCu, 0u);
    const u32 begin = word(rt, source + 4u);
    const u32 end = word(rt, source + 8u);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (0x3FFFFFFFu < count) {
        call(rt, ctx, 0x08B5A9C8u, {out});
    }
    const u32 bytes = count << 2;
    const u32 block = call(rt, ctx, 0x08B62344u, {bytes});
    put(rt, out + 0xCu, block + bytes);
    put(rt, out + 4u, block);
    put(rt, out + 8u, block);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08C503D4u, {block, count, frame.at(4u), frame.at(0u)});
    put(rt, out + 8u, block + bytes);
    u32 dest = word(rt, out + 4u);
    u32 src = word(rt, source + 4u);
    const u32 last = dest + bytes - 4u;
    for (;;) {
        if (last < dest) break;
        const u32 next = word(rt, src);
        src += 4u;
        put(rt, dest, next);
        dest += 4u;
    }
    ctx.gpr[2] = 1u;
}
// 0x08B1A06C (a0): 0x08B1A02C(word(a0)) answers.

// 0x08B779F0 / 0x08B77AAC / 0x08B77AC8: thunks that keep their arguments and answer their callee's v0.

// 0x08BAA4E0 (a0 = first element, a1 = one past the last): stores 0x08CC1AA8 at +0xA4 of every 0xAC-byte element while
// incrementing; equal arguments store nothing and leave v0 at the `lui` half 0x08CC0000.

// 0x08AA60D4 / 0x08AA6150 (a0 = self): 0x08AA5E24(self) runs (arguments kept) and v0 = self.

// 0x08ACC980 (a0 = self): 0x08ACC8C0(self) then a tail call to 0x08ACC944(self).
// 0x08ACC9A8: the same through 0x08ACC8D8.

// 0x08AA602C (a0 = self, a1 masked to a half): 0x08AA5DB4(self, a1 & 0xFFFF) and v0 = self.

// 0x08B2E030: 0x08B2DF58's answer plus 0x7E90, and v1 += the unsigned carry of that add.

// 0x08C31B00 (a0 = self, a1 masked to a half): 0x08AA9360(self, a1 & 0xFFFF) and v0 = self.

// 0x08B193CC (a0 = self): 0x08B1935C(self) answers a1, then a tail call to 0x08B18C78(self, that).

} // namespace
} // namespace new_batch_main_2076
} // namespace gt::game

#define NEW2076(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2076::name, gt::ReturnKind::kind)
NEW2076(0x089DE0D8u, func_089DE0D8, Word);
NEW2076(0x089DE240u, func_089DE240, Word);
