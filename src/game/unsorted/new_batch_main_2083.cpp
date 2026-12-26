// Main-session batch 2083 (draft, unverified). Structured C from tools.disasm; re-drafted functions the gate had rejected
// or skipped are NOT included here (float, 64-bit return or alloca frames: left for a later pass).
// Every function: v0 as the asm on every exit, delay slots before the call, GuestFrame = the prologue's addiu sp.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2083 {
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
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// 0886AC1C: constructor. a0 = this, a1 = a name string (may be null), a2 = a value stored at +0x1C. v0 = the last call's answer.

// Shared body of 0888A6AC and 0888A78C: allocates the 0x120-byte block, fills its tables, stores it at *a0 and returns the
// static object at 0x08D75E80 (initialised the first time through the guard at 0x08D75E70).
void build_block_0888(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 obj = call(rt, ctx, 0x08B62344u, {0x120u});
    put(rt, obj, 0x08CC1A10u);
    put(rt, obj + 4u, 0u);
    call(rt, ctx, 0x0888A600u, {obj + 8u});
    for (u32 i = 0; i < 3u; ++i) {
        const u32 base = obj + 0x10u + 0x50u * i;
        put(rt, base + 0x40u, 0u);
        put(rt, base + 0x44u, 0u);
        put(rt, base + 0x48u, 0u);
    }
    call(rt, ctx, 0x08B1C2BCu, {obj + 0x100u});
    put(rt, obj + 0x110u, 0u);
    put(rt, obj + 0x114u, 0u);
    put(rt, obj + 0x118u, 0u);
    put(rt, obj + 0x11Cu, 0u);
    put(rt, out, obj);
    const u32 guard = 0x08D75E70u;
    bool initialise = false;
    if (rt.memory().load8(guard) == 0u) {
        initialise = call(rt, ctx, 0x08B6441Cu, {guard}) != 0u;
    }
    if (initialise) {
        put(rt, 0x08D75E80u, 0x08CC1B18u);
        call(rt, ctx, 0x08B64494u, {guard});
    } else {
        ctx.gpr[2] = 0x000A0000u;
    }
    put(rt, out + 4u, 0x08D75E80u);
}


// 08895C9C: constructor of a record with two sub-objects and a shared table at 0x08D75EE0 (guard byte 0x08D75ED8).
// Returns the value stored at +0x28 of the record.

// 08ACF920: constructor of a large record: vtable, two zeroed tables, sub-objects initialised by three helpers.

// 0886E888: record set-up. a0 = this; allocates a 0x3C-byte object, stores it at +0x70 and returns a tail call
// 0886AAA4(this, object). The static pair at 0x08D752E0 is initialised once (guard byte at 0x08D752E0).

// 08917D38: a0 = the owner (its +0xC is a state block with flags at +0x1FC7, +0x1FCD, +0x1FCC), a1 = the out record.
// Returns the state block pointer, or the early answer of the flag check.

// 08A6397C: destructor of a record with a vector at +0x24 (begin) / +0x28 (end): each element's virtual slots 0xC and 4 are
// called in turn, then the vector is shrunk and its buffers freed. Returns the answer of the last helper.

} // namespace
} // namespace new_batch_main_2083
} // namespace gt::game

#define NEW2083(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2083::name, gt::ReturnKind::kind)
