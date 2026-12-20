// Big function 0x08962AC0 (a0 = the result block, a1 = the shared-pool owner holder, a2 = the request {size, name}):
// builds two shared objects out of the pool holder in a1 and stores them in the four result words.
//   * out[0..3] start at zero. When request.size (a2[0]) is nonzero, 0x08BE476C(tmp, a1, size, 0x80) allocates it
//     (tmp = {pointer, shared holder}); the pointer goes to out[0], the holder is retained into out[1] (the old
//     out[1] is released) and the temporary's reference is dropped.
//   * When request.name (a2[1]) is nonzero, the second holder at a1+8 supplies its base: 0x089625E0 allocates the
//     name text, a 0x18-byte control block {vtable 0x08CC2FA8, 1, 1, text, base, holder} is built (0x0896264C
//     frees the text if that allocation came back null), 0x08B8E380 links the shared pointer, then
//     0x08BE449C(tmp2, {text, block}, name, base + 8 or 0) creates the second object into out[2] / out[3].
// A shared holder keeps a retain counter at +4 and a weak counter at +8; the virtual slots +8 / +0xC of the holder run
// when each counter falls from 1 to 0 (the original does the counting with ll/sc; v0 is 1 after each successful sc).
// Sibling of 0x08963814 (the same code with other helper functions).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08962AC0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kPoolOwner = 0x089624ECu;      // identity on a1
constexpr u32 kHolderAt8 = 0x089624F4u;      // a1 + 8
constexpr u32 kAllocate = 0x08BE476Cu;       // (out {ptr, holder}, owner holder, size, align)
constexpr u32 kAllocateText = 0x089625E0u;   // (a1+8 holder, name, 0x80)
constexpr u32 kFreeText = 0x0896264Cu;       // (base, text)
constexpr u32 kLink = 0x08B8E380u;           // (shared pointer out, text, text)
constexpr u32 kCreate = 0x08BE449Cu;         // (out {ptr, holder}, {text, block}, name, base)
constexpr u32 kOperatorNew = 0x08B62344u;
constexpr u32 kControlVtable = 0x08CC2FA8u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

void call_slot(Runtime &rt, AllegrexContext &ctx, u32 value, u32 slot) {
    const u32 table = word(rt, value);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    const GuestResult result = call_guest(rt, ctx, function, {value}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// One more reference on a non-null holder (ll/sc: v0 = 1 afterwards).
void retain(Runtime &rt, AllegrexContext &ctx, u32 value) {
    if (value == 0u) return;
    put(rt, value + 4u, word(rt, value + 4u) + 1u);
    ctx.gpr[2] = 1u;
}

// Drops one reference; the virtuals run as the counters reach zero.
void release(Runtime &rt, AllegrexContext &ctx, u32 value) {
    if (value == 0u) return;
    const u32 count = word(rt, value + 4u);
    put(rt, value + 4u, count - 1u);
    ctx.gpr[2] = 1u;
    if (count != 1u) return;
    call_slot(rt, ctx, value, 0x08u);
    const u32 weak = word(rt, value + 8u);
    put(rt, value + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak == 1u) call_slot(rt, ctx, value, 0x0Cu);
}

void func_08962AC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 request = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const u32 size = word(rt, request);
    const u32 name = word(rt, request + 4u);
    put(rt, out, 0u);
    put(rt, out + 4u, 0u);
    put(rt, out + 8u, 0u);
    put(rt, out + 12u, 0u);
    if (size != 0u) {
        call(rt, ctx, kPoolOwner, {owner});
        call(rt, ctx, kAllocate, {frame.at(0x10u), ctx.gpr[2], size, 0x80u});
        const u32 pointer = word(rt, frame.at(0x10u));
        u32 holder = word(rt, frame.at(0x14u));
        ctx.gpr[2] = pointer;
        put(rt, out, pointer);
        if (holder != word(rt, out + 4u)) {
            retain(rt, ctx, holder);
            release(rt, ctx, word(rt, out + 4u));
            put(rt, out + 4u, holder);
            holder = word(rt, frame.at(0x14u));
        }
        release(rt, ctx, holder);
    }
    if (name == 0u) return;
    call(rt, ctx, kHolderAt8, {owner});
    const u32 second = ctx.gpr[2];
    const u32 manager = word(rt, second);
    if (manager == 0u) {
        put(rt, frame.at(0x00u), 0u);
        put(rt, frame.at(0x04u), 0u);
    } else {
        call(rt, ctx, kAllocateText, {manager, name, 0x80u});
        const u32 text = ctx.gpr[2];
        const u32 holder = word(rt, second + 4u);
        const u32 base = word(rt, second);
        retain(rt, ctx, holder);
        put(rt, frame.at(0x00u), text);
        retain(rt, ctx, holder);
        retain(rt, ctx, holder);
        call(rt, ctx, kOperatorNew, {0x18u});
        const u32 block = ctx.gpr[2];
        put(rt, block + 4u, 1u);
        put(rt, block, kControlVtable);
        put(rt, block + 8u, 1u);
        put(rt, block + 12u, text);
        put(rt, block + 16u, base);
        put(rt, block + 20u, holder);
        retain(rt, ctx, holder);
        put(rt, frame.at(0x04u), block);
        release(rt, ctx, holder);
        ctx.gpr[2] = word(rt, frame.at(0x04u));
        if (ctx.gpr[2] == 0u) call(rt, ctx, kFreeText, {base, text});
        release(rt, ctx, holder);
        call(rt, ctx, kLink, {frame.at(0x04u), text, text});
        release(rt, ctx, holder);
    }
    const u32 base = word(rt, second);
    ctx.gpr[2] = base;
    call(rt, ctx, kCreate, {frame.at(0x08u), frame.at(0x00u), name, base == 0u ? 0u : base + 8u});
    release(rt, ctx, word(rt, frame.at(0x04u)));
    const u32 created = word(rt, frame.at(0x08u));
    ctx.gpr[2] = created;
    const u32 created_holder = word(rt, frame.at(0x0Cu));
    put(rt, out + 8u, created);
    if (created_holder != word(rt, out + 12u)) {
        retain(rt, ctx, created_holder);
        release(rt, ctx, word(rt, out + 12u));
        put(rt, out + 12u, created_holder);
    }
    release(rt, ctx, word(rt, frame.at(0x0Cu)));
}

} // namespace
} // namespace big_08962AC0
} // namespace gt::game

GT_DECOMP(0x08962AC0u, gt::game::big_08962AC0::func_08962AC0, gt::ReturnKind::Word);
