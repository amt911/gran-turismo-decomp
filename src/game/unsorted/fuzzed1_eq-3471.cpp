// New batch main-3471: three functions drafted from tools.disasm for the formal proof (tools.equiv).
// Skipped (not drafted, unsure): 0x08AA0134, 0x08909038, 0x08A8CA60, 0x08A8CBA8, 0x089C8B14, 0x08885B90 (ll/sc),
// 0x08A58634, 0x08A4F8B4 (float and half-word stores), 0x08A8CA60/0x08A8CBA8 (list surgery, not checked against every path).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3471_f1 {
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

void store_word(Runtime &rt, u32 a, u32 v) { rt.memory().store32(a, v); }
void store_byte(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }

// 0x08B081F0 (a0 = base of a table of 0x70-byte records, a1 = count): for every pair (i, j) of records, four masked tests
// of the word at +0x6C; each test that matches calls 0x08BBBEC4 on a pair of sub-records. v0 and v1 are those of the last
// pair's fourth test; untouched when the count is <= 0.
void func_08B081F0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 base = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    if (count <= 0) return;
    for (s32 i = 0; i < count; ++i) {
        const u32 p = base + 0x70u * static_cast<u32>(i);
        for (s32 j = 0; j < count; ++j) {
            const u32 q = base + 0x70u * static_cast<u32>(j);
            // Test 1: bits 12..21 of the word at +0x6C agree (mask 0x003FF000).
            if ((word(rt, p + 0x6Cu) & 0x003FF000u) == (word(rt, q + 0x6Cu) & 0x003FF000u)) {
                call(rt, ctx, 0x08BBBEC4u, {p + 0x30u, q, word(rt, p + 0x6Cu), word(rt, q + 0x6Cu)});
                call(rt, ctx, 0x08BBBEC4u, {p + 0x3Cu, q + 0xCu, word(rt, p + 0x6Cu), word(rt, q + 0x6Cu)});
            }
            // Test 2: bits 12..21 of p agree with the top ten bits of q.
            if (((word(rt, p + 0x6Cu) >> 12) & 0x3FFu) == (word(rt, q + 0x6Cu) >> 22)) {
                call(rt, ctx, 0x08BBBEC4u, {p + 0x30u, q + 0x18u, word(rt, p + 0x6Cu), word(rt, q + 0x6Cu)});
                call(rt, ctx, 0x08BBBEC4u, {p + 0x3Cu, q + 0x24u, word(rt, p + 0x6Cu), word(rt, q + 0x6Cu)});
            }
            // Test 3: the top ten bits of p agree with bits 12..21 of q.
            if ((word(rt, p + 0x6Cu) >> 22) == ((word(rt, q + 0x6Cu) >> 12) & 0x3FFu)) {
                call(rt, ctx, 0x08BBBEC4u, {p + 0x48u, q, word(rt, p + 0x6Cu), word(rt, q + 0x6Cu)});
                call(rt, ctx, 0x08BBBEC4u, {p + 0x54u, q + 0xCu, word(rt, p + 0x6Cu), word(rt, q + 0x6Cu)});
            }
            // Test 4: the top ten bits agree (low 22 bits cleared on both sides). v0 = masked q, v1 = masked p at the test.
            ctx.gpr[2] = word(rt, q + 0x6Cu) & 0xFFC00000u;
            ctx.gpr[3] = word(rt, p + 0x6Cu) & 0xFFC00000u;
            if (ctx.gpr[3] == ctx.gpr[2]) {
                call(rt, ctx, 0x08BBBEC4u, {p + 0x48u, q + 0x18u, word(rt, p + 0x6Cu), word(rt, q + 0x6Cu)});
                call(rt, ctx, 0x08BBBEC4u, {p + 0x54u, q + 0x24u, word(rt, p + 0x6Cu), word(rt, q + 0x6Cu)});
            }
        }
    }
}

// 0x08918844 (a0 = object): sets its vtable; when the sub-object at +8 exists, sets its vtables and calls the constructors of
// its members, then clears the pointer at +8. Ends with v0 = 0x08CC5A98 and v1 = 0x08CC5A80 on both paths.

// 0x08AC6FE0 (a0 = object, a1, a2 = arguments): records the two bounds of a probe into the object and returns 1 on success.
// The probe is the 0x08C7AB** chain; every failure leaves the byte at +0x28 set and returns 0. Both paths end with the
// call to 0x08B3457C on the object.
bool probe_record(Runtime &rt, AllegrexContext &ctx, u32 obj, u32 sp, s32 r1) {
    store_word(rt, obj + 0x2Cu, static_cast<u32>(r1));
    if (call(rt, ctx, 0x08C7AB80u, {static_cast<u32>(r1)}) != 0u) return false;
    if (call(rt, ctx, 0x08C7AB68u, {word(rt, obj + 0x2Cu), sp + 0x4u}) != 0u) return false;
    const u32 val = word(rt, sp + 0x4u);
    store_word(rt, sp, 0u);
    const u32 half_src = static_cast<s32>(val) < 0 ? 0u : val;
    store_word(rt, obj + 0x30u, 2u);
    store_word(rt, obj + 0x38u, static_cast<u32>(static_cast<s32>(half_src) / 2));
    if (static_cast<s32>(call(rt, ctx, 0x08C7AB78u, {word(rt, obj + 0x2Cu), sp + 0x8u})) < 0) return false;
    store_word(rt, obj + 0x34u, word(rt, sp + 0x8u));
    store_word(rt, sp + 0xCu, 0u);
    store_word(rt, sp + 0x10u, 0u);
    store_word(rt, sp + 0x14u, 0u);
    if (static_cast<s32>(call(rt, ctx, 0x08C7AB70u, {word(rt, obj + 0x2Cu), sp + 0xCu, sp + 0x10u, sp + 0x14u})) < 0) {
        return false;
    }
    s32 lo = static_cast<s32>(word(rt, sp + 0x10u));
    u32 a0v = word(rt, sp + 0xCu);
    u32 v3 = word(rt, sp + 0x14u);
    const bool direct = lo < 0 || static_cast<s32>(a0v) < lo || static_cast<s32>(v3) < 0 ||
                        static_cast<s32>(a0v) < static_cast<s32>(v3);
    if (!direct) {
        call(rt, ctx, 0x08C7AB60u, {word(rt, obj + 0x2Cu), 0xFFFFFFFFu});
        lo = static_cast<s32>(word(rt, sp + 0x10u));
        a0v = word(rt, sp + 0xCu);
        v3 = word(rt, sp + 0x14u);
    }
    store_word(rt, obj + 0x3Cu, a0v);
    store_word(rt, obj + 0x40u, static_cast<u32>(lo));
    store_word(rt, obj + 0x44u, v3);
    return true;
}


}  // namespace
}  // namespace new_batch_main_3471_f1
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3471_f1::name, gt::ReturnKind::kind)
NEWM(0x08B081F0u, func_08B081F0, Word);
