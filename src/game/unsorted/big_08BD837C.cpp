// Big-function batch 81: 0x08BD837C written by hand from `tools.disasm` as structured C.
//
// 0x08BD837C (a0 = out, a1 = a {manager, counted block} pair, a2 = a key (a COW string's data pointer), t0 = the pool
// allocation's third argument): looks the key up in the manager's ordered list (head at manager +0x98, 0x08BD5D54), and when
// a node answers builds a 0x10-byte handle in the manager's pool (manager +8, 0x08B2CB18) plus a 0x18-byte counted block
// {vtable 0x08CC55E0, strong 1, weak 1, handle, manager, the pair's block} (operator new 0x08B62344). The node takes the handle
// at +0xC and the block at +0x10 (the old block there loses a weak reference), and out receives {handle, block}.
// The manager's lock (+0x6C, a recursive mutex) is taken by the first call and given back by 0x08BBCFA0(a1) at the end;
// the pool allocation runs under a second, nested lock. Exits: the manager is null (out = {0, 0}, no unlock), the key has
// no node or the pool is full (out = {0, 0}, a pool-full node goes to 0x08BBFF7C first) or the handle is returned.
// v0 is out on every exit. The shared counts use `ll/sc` loops in the original; the harness never preempts inside one,
// so a plain read / write leaves the same words.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BD837C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call the way the original makes it: the arguments go to a0-a3 / t0-t3 first, and v0, v1 and a1 are left as the
// callee left them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0` with a0 = object.
void call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    (void)call(rt, ctx, target, {object});
}

// The `ll/sc` increment of the count at `address`.
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 next = word(rt, address) + 1u;
    ctx.gpr[3] = address;
    ctx.gpr[2] = next;
    put(rt, address, next);
}

// The `ll/sc` decrement: leaves a0 = the old value, v1 = the address and v0 = 1 (the successful `sc`); true when the old
// value was 1.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// A counted block's release: the strong count down; at zero slot 8 runs, then the weak count down and at zero slot 0xC.
void release(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (block == 0u) return;
    if (!count_down(rt, ctx, block + 4u)) return;
    call_virtual(rt, ctx, block, 8u);
    if (!count_down(rt, ctx, block + 8u)) return;
    call_virtual(rt, ctx, block, 0xCu);
}

void func_08BD837C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 out = ctx.gpr[4];
    const u32 pair = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    const u32 pool_argument = ctx.gpr[8];
    const u32 kHandle = frame.at(0u);  // [sp + 0] keeps the handle
    const u32 kBlock = frame.at(4u);   // [sp + 4] keeps the new counted block

    // The tail every exit past the null manager shares: 0x08BBCFA0(pair) gives the manager's lock back.
    const auto finish = [&]() {
        (void)call(rt, ctx, 0x08BBCFA0u, {pair});
        ctx.gpr[2] = out;
    };

    if (word(rt, pair) == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        ctx.gpr[2] = out;
        return;
    }
    (void)call(rt, ctx, 0x08B34888u, {word(rt, pair) + 0x6Cu});
    const u32 node = call(rt, ctx, 0x08BD5D54u, {word(rt, pair), key});
    const u32 manager = word(rt, pair);
    const u32 lock = manager + 0x6Cu;
    if (node == manager + 0x98u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        finish();
        return;
    }

    (void)call(rt, ctx, 0x08B34888u, {lock});
    const u32 handle = call(rt, ctx, 0x08B2CB18u, {manager + 8u, 0x10u, pool_argument});
    (void)call(rt, ctx, 0x08B34B24u, {lock});
    if (handle == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        (void)call(rt, ctx, 0x08BBFF7Cu, {manager, node});
        finish();
        return;
    }
    put(rt, handle, 0u);
    put(rt, handle + 4u, 0u);
    put(rt, handle + 8u, 0u);
    put(rt, handle + 0xCu, 0u);

    // The new counted block holds a copy of the pair's block: the original counts it up three times before the allocation
    // and once in the block's own slot, and drops it three times after.
    const u32 block = word(rt, pair + 4u);
    if (block != 0u) count_up(rt, ctx, block + 4u);
    put(rt, kHandle, handle);
    if (block != 0u) {
        count_up(rt, ctx, block + 4u);
        count_up(rt, ctx, block + 4u);
    }
    const u32 created = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, created + 4u, 1u);
    put(rt, created, 0x08CC55E0u);
    put(rt, created + 8u, 1u);
    put(rt, created + 0xCu, handle);
    put(rt, created + 0x10u, manager);
    put(rt, created + 0x14u, block);
    if (block != 0u) count_up(rt, ctx, block + 4u);
    put(rt, kBlock, created);

    release(rt, ctx, block);
    if (word(rt, kBlock) == 0u) {
        (void)call(rt, ctx, 0x08909D98u, {handle});
        (void)call(rt, ctx, 0x08BBD3B4u, {manager, handle});
        (void)call(rt, ctx, 0x08BBEA18u, {manager + 0x98u, block});
    }
    release(rt, ctx, block);
    ctx.gpr[5] = handle;
    (void)call(rt, ctx, 0x08B8E380u, {kBlock, handle, handle});
    release(rt, ctx, block);

    // The node takes the handle and the new block (its old block loses a weak reference first).
    put(rt, node + 0xCu, word(rt, kHandle));
    const u32 fresh = word(rt, kBlock);
    const u32 slot = node + 0x10u;
    if (fresh != 0u) count_up(rt, ctx, fresh + 8u);
    const u32 previous = word(rt, slot);
    if (previous != 0u && count_down(rt, ctx, previous + 8u)) call_virtual(rt, ctx, previous, 0xCu);
    put(rt, slot, fresh);

    // out = {handle, block}; the temporary reference to the block is released.
    const u32 result_block = word(rt, kBlock);
    put(rt, out, word(rt, kHandle));
    put(rt, out + 4u, result_block);
    if (result_block != 0u) {
        count_up(rt, ctx, result_block + 4u);
        release(rt, ctx, word(rt, kBlock));
    }
    finish();
}

} // namespace
} // namespace big_08BD837C
} // namespace gt::game

#define BIG_08BD837C(address, name, kind) GT_DECOMP(address, gt::game::big_08BD837C::name, gt::ReturnKind::kind)
BIG_08BD837C(0x08BD837Cu, func_08BD837C, Word);
