// New batch main 3588 (draft only, for proof with tools.equiv): structured C from tools.disasm.
// 0x08C677D4 was left out: it sizes its stack area at run time (alloca inside a loop-like formatter).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3588_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// a0.. are set as the original sets them before the jal; v0 / v1 / f0 afterwards are the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) ctx.gpr[reg++] = argument;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Drops a reference of a copy-on-write string whose characters start at `data` (header 0xC bytes below); the shared
// empty representation is never counted. `allocator` is the dummy allocator object's address on the frame.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0x0Cu;
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// The object a0+0x3C holds, or null when it or its +4 word is null.
u32 live_object(Runtime &rt, u32 self) {
    const u32 object = word(rt, self + 0x3Cu);
    if (object != 0u && word(rt, object + 4u) != 0u) return object;
    return 0u;
}

// 0x089BC7E4 (a0 = self, a1, a2 = map, a3 = list head). An empty list (the head points at itself) stores a value for
// the name into the map; otherwise the first entry's string is compared with a constant one and, when equal, the
// entry is removed, the object's virtual at +0x100 runs and a new node is appended.

// Drops a reference of a shared-pointer control block: at zero uses its vtable +8 disposes the object, then at zero
// weak references vtable +0xC destroys the block. Leaves v0 / v1 as the inlined original does.
void release_count(Runtime &rt, AllegrexContext &ctx, u32 block) {
    ctx.gpr[3] = block + 4u;
    if (block == 0u) return;
    const u32 uses = word(rt, block + 4u);
    put(rt, block + 4u, uses - 1u);
    ctx.gpr[2] = 1u;
    if (uses != 1u) return;
    u32 table = word(rt, block);
    u32 method = word(rt, table + 8u);
    ctx.gpr[3] = table;
    call_indirect(rt, ctx, method, {block});
    ctx.gpr[3] = block + 8u;
    const u32 weak = word(rt, block + 8u);
    put(rt, block + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return;
    table = word(rt, block);
    method = word(rt, table + 0x0Cu);
    ctx.gpr[3] = table;
    call_indirect(rt, ctx, method, {block});
}

// shared_ptr's control-block assignment into `slot`: nothing when it already holds `block`.
// Returns the block the temporary still holds (reloaded from `temporary` after an assignment).
u32 assign_count(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 block, u32 temporary) {
    if (block == ctx.gpr[3]) return block;
    if (block != 0u) {
        put(rt, block + 4u, word(rt, block + 4u) + 1u);
        ctx.gpr[2] = 1u;
    }
    release_count(rt, ctx, word(rt, slot));
    put(rt, slot, block);
    return word(rt, temporary);
}

} // namespace
} // namespace new_batch_main_3588_f1
} // namespace gt::game

#define NEW3588(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3588_f1::name, gt::ReturnKind::kind)
