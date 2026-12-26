// 0x08B90024 (self = a0, source = a1): the std::vector<std::shared_ptr<T>> copy assignment (16-byte elements: two
// {pointer, control block} pairs at +0/+4 and +8/+0xC), written from tools.disasm. The reference counts are the original's
// `ll/sc` loops (use count at control +4, weak count at +8; the last use runs virtual slot +8, the last weak one +0xC).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B90024 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A virtual call through the object's vtable word: v1 = the vtable and v0 = the slot, as before the original's `jalr`.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call(rt, ctx, ctx.gpr[2], arguments);
}

// The `ll/sc` increment of a reference count (single-threaded here, so one read-modify-write): v1 = the address and
// v0 = 1 (the successful `sc`), as the original leaves them.
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

// The `ll/sc` decrement: true when the old value was 1 (this was the last reference).
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// One use of a shared object released: use count (+4) down; the last use runs virtual slot 2, then weak count (+8)
// down and the last weak reference runs virtual slot 3 (a0 = the object for both).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_virtual(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) (void)call_virtual(rt, ctx, object, 0xCu, {object});
}

// The shared-pointer pair assignment {pointer at `slot`, control block at `slot + 4`} = {value, block}: the block's use
// count goes up, the old one is released, the block stored (nothing when it is the same block).
void assign_block(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 block) {
    const u32 previous = word(rt, slot + 4u);
    if (block == previous) return;
    if (block != 0u) count_up(rt, ctx, block + 4u);
    release_shared(rt, ctx, previous);
    put(rt, slot + 4u, block);
}

// One 16-byte element of a shared-pointer array copied: the pointer first, then the block through the assignment above.
void assign_element(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    put(rt, destination, word(rt, source));
    assign_block(rt, ctx, destination, word(rt, source + 4u));
    put(rt, destination + 8u, word(rt, source + 8u));
    assign_block(rt, ctx, destination + 8u, word(rt, source + 0xCu));
}

} // namespace
} // namespace big_08B90024
} // namespace gt::game

