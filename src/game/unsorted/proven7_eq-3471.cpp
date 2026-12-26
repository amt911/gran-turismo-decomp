// New batch main-3471: three functions drafted from tools.disasm for the formal proof (tools.equiv).
// Skipped (not drafted, unsure): 0x08AA0134, 0x08909038, 0x08A8CA60, 0x08A8CBA8, 0x089C8B14, 0x08885B90 (ll/sc),
// 0x08A58634, 0x08A4F8B4 (float and half-word stores), 0x08A8CA60/0x08A8CBA8 (list surgery, not checked against every path).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3471_p7 {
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
}  // namespace new_batch_main_3471_p7
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3471_p7::name, gt::ReturnKind::kind)
