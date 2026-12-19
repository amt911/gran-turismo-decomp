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

// 0x08B90024 (self = a0, source = a1): the vector<{pointer, control block}> assignment, in the three shapes libstdc++
// gives it. A smaller destination buffer is replaced by a fresh one of source's size (func_08B35DA0 allocates it, the
// elements are copied with func_08B8FFA8, the old ones destroyed with func_08B8FE44 and the block freed with
// func_08B35254); otherwise the elements are assigned in place and either the destination's tail is destroyed
// (func_08B8F680) or the source's remainder is copied into the buffer (func_08B8FFA8). Every path leaves the end at
// begin + count * 0x10 and v0 = self. The flags at sp+0..3 are the callees' outputs.
void func_08B90024(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    if (source == self) {
        ctx.gpr[2] = self;
        return;
    }
    const u32 source_begin = word(rt, source);
    const u32 source_end = word(rt, source + 4u);
    const s32 count = static_cast<s32>(source_end - source_begin) >> 4;
    const s32 capacity = static_cast<s32>(word(rt, self + 8u) - word(rt, self)) >> 4;
    if (static_cast<u32>(capacity) < static_cast<u32>(count)) {
        u32 bytes = 0u;
        u32 fresh = 0u;
        if (count != 0) {
            bytes = static_cast<u32>(count) << 4;
            fresh = call(rt, ctx, 0x08B35DA0u, {bytes});
        }
        (void)call(rt, ctx, 0x08B8FFA8u, {source_begin, source_end, fresh, frame.at(0u)});
        (void)call(rt, ctx, 0x08B8FE44u, {word(rt, self), word(rt, self + 4u), frame.at(3u)});
        if (word(rt, self) != 0u) (void)call(rt, ctx, 0x08B35254u, {word(rt, self)});
        put(rt, self + 8u, fresh + bytes);
        put(rt, self, fresh);
        put(rt, self + 4u, fresh + bytes);
        ctx.gpr[2] = self;
        return;
    }
    const s32 size = static_cast<s32>(word(rt, self + 4u) - word(rt, self)) >> 4;
    u32 position = word(rt, self);
    u32 from = source_begin;
    if (static_cast<u32>(size) >= static_cast<u32>(count)) {
        // Everything is assigned in place; the destination's tail past the new size is destroyed.
        for (s32 i = 0; i < count; ++i) {
            assign_element(rt, ctx, position, from);
            position += 0x10u;
            from += 0x10u;
        }
        (void)call(rt, ctx, 0x08B8F680u, {position, word(rt, self + 4u), frame.at(2u)});
        put(rt, self + 4u, word(rt, self) + (static_cast<u32>(count) << 4));
        ctx.gpr[2] = self;
        return;
    }
    // The destination is shorter than the source: the delay slot of the branch keeps `size` at sp+0x10, and the loop
    // reads it back each time round.
    put(rt, frame.at(0x10u), static_cast<u32>(size));
    u32 remainder_begin = source_begin;
    u32 remainder_end = source_end;
    if (size > 0) {
        s32 done = 0;
        do {
            assign_element(rt, ctx, position, from);
            ++done;
            from += 0x10u;
            position += 0x10u;
        } while (static_cast<u32>(done) != word(rt, frame.at(0x10u)));
        remainder_begin = word(rt, source);
        remainder_end = word(rt, source + 4u);
    }
    // The source's remainder starts at the byte offset the destination's end sits at (the low four bits of that
    // difference are cleared by the original's `ins`).
    const u32 end_now = word(rt, self + 4u);
    const u32 offset = (end_now - word(rt, self)) & ~0xFu;
    (void)call(rt, ctx, 0x08B8FFA8u, {remainder_begin + offset, remainder_end, end_now, frame.at(1u)});
    put(rt, self + 4u, word(rt, self) + (static_cast<u32>(count) << 4));
    ctx.gpr[2] = self;
}

} // namespace
} // namespace big_08B90024
} // namespace gt::game

GT_DECOMP(0x08B90024u, gt::game::big_08B90024::func_08B90024, gt::ReturnKind::Word);
