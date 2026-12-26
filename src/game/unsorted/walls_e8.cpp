// Functions behind blocking imports, batch walls-e8. Hand-written from `tools.disasm`, line by line.
//
// 0x088FF228 (a0 = controller, a1 = name string): the controller's "load by name" step, run under the lock at +0x10 while the
// flag +0xB is set and +0xA is clear. The name's first four characters build four resource paths. When the last of them equals
// the name already loaded (word +0 -> +0x44) only the flag +0x8 is set. Otherwise the old state is dropped (func_088FE6BC when
// +0xC), two shared resources are fetched and handed to the controller's data block (+0x28 / +0x2C and +0x34 / +0x38), a new
// 0x3C-byte request object is built and submitted, and finally it is waited for, or its count is taken down.
//
// 0x08BEFE30 (a0 = object): func_0896418C(object, 0) runs, then the word at address 0x10 goes to object + 0x10; v0 = object.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kMutexLock = 0x08B344E0u;
constexpr u32 kMutexUnlock = 0x08B3457Cu;
constexpr u32 kLockObject = 0x08B34888u;
constexpr u32 kUnlockObject = 0x08B34B24u;
constexpr u32 kStringLength = 0x08B35F60u;
constexpr u32 kStringCopyN = 0x08B79A88u;
constexpr u32 kSprintf = 0x08B37640u;
constexpr u32 kSnprintf = 0x08B3767Cu;
constexpr u32 kStringCompare = 0x08B35FD8u;
constexpr u32 kReset = 0x088FE6BCu;
constexpr u32 kResultInit = 0x08B0EC60u;
constexpr u32 kResultLookup = 0x08B10170u;
constexpr u32 kManagerOf = 0x089624ECu;
constexpr u32 kAllocateBlock = 0x08B2CB18u;
constexpr u32 kNew = 0x08B62344u;
constexpr u32 kDelete = 0x08B64654u;
constexpr u32 kFreeBlock = 0x08BBD3B4u;
constexpr u32 kEnableShared = 0x08B8E380u;
constexpr u32 kAssignCount = 0x08BAEF98u;
constexpr u32 kDestroyCount = 0x08BAEC80u;
constexpr u32 kStartFirst = 0x0890778Cu;
constexpr u32 kStartSecond = 0x088FDDF8u;
constexpr u32 kRequestInit = 0x08B28D34u;
constexpr u32 kRequestDestroy = 0x08B28BE0u;
constexpr u32 kRequestPrepare = 0x08BD25E4u;
constexpr u32 kRequestStart = 0x08BD0C84u;
constexpr u32 kRequestSubmit = 0x08BCF9E4u;
constexpr u32 kRequestWake = 0x08B34B2Cu;
constexpr u32 kRequestCancel = 0x08B34C1Cu;
constexpr u32 kStopPrevious = 0x08900058u;
constexpr u32 kRememberName = 0x08B7C830u;
constexpr u32 kFindPart = 0x08907694u;
constexpr u32 kResolvePart = 0x08BCF6F4u;

constexpr u32 kPathFormat1 = 0x08CA1228u;
constexpr u32 kPathFormat2 = 0x08CA1234u;
constexpr u32 kPathFormat3 = 0x08CA1240u;
constexpr u32 kPathFormat4 = 0x08CA124Cu;
constexpr u32 kPathFormat5 = 0x08CA1254u;
constexpr u32 kNodeVtable = 0x08CC2F90u;

// The `lw`/`sw` loop that moves one of the 0x3C-byte result records between two stack buffers.
void copy_result(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

u32 add_word(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

// Drops one reference of a shared count block (use count at +4, weak count at +8; vtable slots +8 dispose, +0xC destroy).
void release(Runtime &rt, AllegrexContext &ctx, u32 count) {
    if (count == 0u) return;
    if (add_word(rt, count + 4u, ~0u) != 1u) return;
    (void)call_full(rt, ctx, word(rt, word(rt, count) + 8u), {count});
    if (add_word(rt, count + 8u, ~0u) != 1u) return;
    (void)call_full(rt, ctx, word(rt, word(rt, count) + 0xCu), {count});
}

// Fetches a block from the manager of the controller's data (+0x10) and wraps it in a shared pointer at sp+0x34 / sp+0x38.
void fetch_shared(Runtime &rt, AllegrexContext &ctx, u32 self, u32 size, u32 pointer_slot) {
    const u32 data = word(rt, self);
    const u32 manager = call_full(rt, ctx, kManagerOf, {data + 0x10u}).v0;
    const u32 pool = word(rt, manager);
    if (pool == 0u) {
        put(rt, pointer_slot, 0u);
        put(rt, pointer_slot + 4u, 0u);
        return;
    }
    const u32 lock = pool + 0x6Cu;
    (void)call_full(rt, ctx, kLockObject, {lock});
    const u32 block = call_full(rt, ctx, kAllocateBlock, {pool + 8u, size, 0x80u}).v0;
    (void)call_full(rt, ctx, kUnlockObject, {lock});

    const u32 owner = word(rt, manager + 4u);
    const u32 allocator = word(rt, manager);
    if (owner != 0u) (void)add_word(rt, owner + 4u, 1u);
    put(rt, pointer_slot, block);
    if (owner != 0u) {
        (void)add_word(rt, owner + 4u, 1u);
        (void)add_word(rt, owner + 4u, 1u);
    }
    const u32 node = call_full(rt, ctx, kNew, {0x18u}).v0;
    put(rt, node + 4u, 1u);
    put(rt, node, kNodeVtable);
    put(rt, node + 8u, 1u);
    put(rt, node + 0xCu, block);
    put(rt, node + 0x10u, allocator);
    put(rt, node + 0x14u, owner);
    if (owner != 0u) (void)add_word(rt, owner + 4u, 1u);
    put(rt, pointer_slot + 4u, node);
    release(rt, ctx, owner);
    if (word(rt, pointer_slot + 4u) == 0u) (void)call_full(rt, ctx, kFreeBlock, {allocator, block});
    release(rt, ctx, owner);
    (void)call_full(rt, ctx, kEnableShared, {pointer_slot + 4u, block, block});
    release(rt, ctx, owner);
}

// Puts the shared pointer at sp+0x34 / sp+0x38 into the data block's pair at `member`, through a temporary copy at `temp`.
void publish(Runtime &rt, AllegrexContext &ctx, u32 self, u32 member, u32 shared, u32 temp) {
    const u32 target = word(rt, self) + member;
    const u32 count = word(rt, shared + 4u);
    const u32 pointer = word(rt, shared);
    put(rt, temp + 4u, count);
    put(rt, temp, pointer);
    if (count != 0u) (void)add_word(rt, count + 4u, 1u);
    put(rt, target, word(rt, temp));
    (void)call_full(rt, ctx, kAssignCount, {target + 4u, temp + 4u});
    release(rt, ctx, word(rt, temp + 4u));
}

// Empties the data block's pair at `member` and drops the reference it held.
void clear_member(Runtime &rt, AllegrexContext &ctx, u32 data, u32 member) {
    const u32 count = word(rt, data + member + 4u);
    put(rt, data + member, 0u);
    put(rt, data + member + 4u, 0u);
    release(rt, ctx, count);
}

}  // namespace
}  // namespace walls_e8
}  // namespace gt::game

