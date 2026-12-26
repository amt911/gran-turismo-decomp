// New batch main 1590: 21 functions written by hand from `tools.disasm` as structured C (draft, not gated).
// Redrafted from the old drafts' conventions (call_set / call_keep / call_virtual / singleton_once / tail_call) and the asm.
// Skipped on purpose (not drafted): 0x088A61A4 (stores f0), 0x089343A8 (goto-style exits), 0x08ADD114 (64-bit result and
// FPU), 0x08AE1794 (FPU, the old draft faulted), 0x088B1254 (ll/sc loop), 0x088E060C (lwc1/swc1 copy).
//
// Conventions: a jal's delay slot runs before the call; a bnel/beql delay runs only on the taken path; `lui` leftovers are
// `lui_of(address)`; the guard/storage/vtable constants are the absolute addresses the disassembler shows.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1590 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// A guest call with a0.. set the way the original sets them before the jal; returns the callee's v0.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
inline GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                                std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_keep(rt, ctx, ctx.gpr[2], arguments);
}

// A function-local static: a guard byte that is non-zero once built; the object at `storage` gets `vtable` when this call built
// it. The guard's acquire is func_08B6441C and its release func_08B64494.
constexpr u32 kGuardAcquire = 0x08B6441Cu;
constexpr u32 kGuardRelease = 0x08B64494u;
inline void singleton_once(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 storage, u32 vtable) {
    ctx.gpr[2] = lui_of(storage);
    if (sext8(byte_u(rt, guard)) != 0u) return;
    if (call_set(rt, ctx, kGuardAcquire, {guard}) != 0u) {
        put(rt, storage, vtable);
        (void)call_set(rt, ctx, kGuardRelease, {guard});
    }
}

// Two 0x30-byte elements destroyed by func_088978B4: at `address`, then 0x30 below it.
inline void destroy_two(Runtime &rt, AllegrexContext &ctx, u32 address) {
    (void)call_set(rt, ctx, 0x088978B4u, {address});
    (void)call_set(rt, ctx, 0x088978B4u, {address - 0x30u});
}

// The copy-on-write string release that ends several functions: `field` is the data pointer, its rep is 0xC below it and
// the count is at -4. Unless the rep is the empty rep 0x08D74FD0, func_08B60804(field - 4, -1) decides, and a non-positive
// answer calls func_08B8542C(rep, slot). Returns v0 as the original leaves it.
inline u32 string_tail(Runtime &rt, AllegrexContext &ctx, u32 field, u32 slot) {
    const u32 rep = field - 0xCu;
    if (rep == 0x08D74FD0u) return 0x08D74FD0u;
    const u32 answer = call_set(rt, ctx, 0x08B60804u, {field - 4u, 0xFFFFFFFFu});
    if (signed_of(answer) > 0) return answer;
    return call_set(rt, ctx, 0x08B8542Cu, {rep, slot});
}

// The find-or-insert of an ordered tree (func_08BFE9FC and its three siblings): the header is `self` with the root at +8 and
// the end sentinel at +0xC; each node has its key at +0x10 and children at +8 (left) and +0xC (right). `insert` is the
// insertion routine that takes (self, 0, parent, key pointer). v0 is the node found or the insertion's result.
inline void tree_find_or_insert(Runtime &rt, AllegrexContext &ctx, u32 insert) {
    const u32 self = ctx.gpr[4];
    const u32 keyp = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    u32 parent = self + 4u;
    u32 found = keyp;
    bool compare = false;
    const u32 root = word(rt, self + 8u);
    if (root != 0u) {
        const u32 key = word(rt, keyp);
        u32 cur = root;
        u32 flag = 0u;
        for (;;) {
            flag = key < word(rt, cur + 0x10u) ? 1u : 0u;
            const u32 child = flag != 0u ? word(rt, cur + 8u) : word(rt, cur + 0xCu);
            if (child == 0u) {
                parent = cur;
                break;
            }
            cur = child;
        }
        found = cur;
        compare = flag == 0u;
    }
    if (!compare) {
        if (parent == word(rt, self + 0xCu)) {
            (void)call_set(rt, ctx, insert, {self, 0u, parent, keyp});
            return;
        }
        found = call_set(rt, ctx, 0x08B5F174u, {parent});
    }
    if (word(rt, found + 0x10u) < word(rt, keyp)) {
        found = call_set(rt, ctx, insert, {self, 0u, parent, keyp});
    }
    ctx.gpr[2] = found;
}

} // namespace
} // namespace new_batch_main_1590
} // namespace gt::game

#define NEW1590(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1590::name, gt::ReturnKind::kind)
