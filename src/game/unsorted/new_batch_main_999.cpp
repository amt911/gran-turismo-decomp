// Main-session batch 999: functions drafted by hand as structured C from `tools.disasm`.
// Draft only (no gate run here): each body keeps the original's v0 on every exit path, every argument register a
// callee reads, the delay slot of a `jal` before the call, and the frame size of the original's prologue.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_999 {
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

// The callee-saved registers the body keeps state in: the original saves them in its prologue and restores them from
// the frame before it returns, so the caller sees them unchanged.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[8];
    explicit SavedRegs(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

// 0x08C481C8 (a0 = first record, a1 = end, a2 = destination): copies the 0xF0-byte records from a0 up to (not
// including) a1 into a2, stepping both by 0xF0. A null destination still walks the records (nothing is written), and
// v0 = the destination past the last record in both cases.

// The graphics library's pool: `kPool` holds the two block lists and the lock words, `kFreeList` (+0x14) the head of
// the free list and (+0x20) its byte count, and `kGuard` the byte that says the free list was initialised.
inline constexpr u32 kPool = 0x08D75F9Cu;
inline constexpr u32 kFreeList = 0x08D75F5Cu;
inline constexpr u32 kGuard = 0x08D75F50u;
inline constexpr u32 kPoolBlock = 0x08D75FC0u;

// The free list's first use: 08B6441C answers whether the list has to be built, and the thirteen stores below make
// 0x08D75F5C a list whose head is the sentinel at 0x08D75F68. Then the guard 08B64494 and the atexit-like 08B77B1C.
void ensure_free_list(Runtime &rt, AllegrexContext &ctx) {
    if (rt.memory().load8(kGuard) != 0u) return;
    if (call(rt, ctx, 0x08B6441Cu, {kGuard}) == 0u) return;
    put(rt, kFreeList + 0x18u, 0x1001u);
    put(rt, kFreeList + 0x0Cu, 0x08D75F68u);
    put(rt, kFreeList + 0x10u, 0u);
    put(rt, kFreeList + 0x04u, 0u);
    put(rt, kFreeList + 0x08u, 0u);
    put(rt, kFreeList + 0x14u, 0x08D75F68u);
    put(rt, kFreeList + 0x1Cu, 0u);
    put(rt, kFreeList + 0x20u, 0u);
    put(rt, kFreeList + 0x24u, 0u);
    put(rt, kFreeList + 0x00u, 0u);
    call(rt, ctx, 0x08B64494u, {kGuard});
    call(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
}

// Puts the block whose payload starts at `payload` back on the free list: its 8-byte header is `payload - 8`, with the
// next block's header at +0 and this block's size in eight-byte units at +4. The list is walked forward while the next
// header is not above the new one (the unsigned comparisons of the asm, wrap-around included), the byte count at
// kFreeList+0x20 drops by the block's size, and the block is merged with the neighbour on each side when the headers
// are exactly one block apart.
void insert_free_block(Runtime &rt, AllegrexContext &ctx, u32 payload) {
    const u32 block = payload - 8u;
    u32 anchor = word(rt, kFreeList + 0x14u);
    for (;;) {
        const u32 next = word(rt, anchor);
        if (anchor < block) {
            if (block < next) break;
            if (anchor < next) {
                anchor = next;
                continue;
            }
            break;
        }
        if (anchor < next) {
            anchor = next;
            continue;
        }
        if (block < next) break;
        anchor = next;
    }
    put(rt, kFreeList + 0x20u, word(rt, kFreeList + 0x20u) - word(rt, block + 4u));
    const u32 size = word(rt, block + 4u);
    const u32 successor = word(rt, anchor);
    put(rt, block, successor);
    if (block + (size << 3) == successor) {
        const u32 successor_size = word(rt, successor + 4u);
        const u32 successor_next = word(rt, successor);
        put(rt, block + 4u, size + successor_size);
        put(rt, block, successor_next);
    }
    const u32 anchor_size = word(rt, anchor + 4u);
    put(rt, anchor, block);
    if (anchor + (anchor_size << 3) == block) {
        const u32 merged_size = word(rt, block + 4u);
        const u32 merged_next = word(rt, block);
        put(rt, anchor + 4u, anchor_size + merged_size);
        put(rt, anchor, merged_next);
    }
    put(rt, kFreeList + 0x14u, anchor);
}

// 0x088B82DC (no arguments): gives the two pool blocks at 0x08D75FC0 and at 0x08D75F9C+0 back to the free list at
// 0x08D75F5C between the two lock calls 08BB1B20 / 08BB1B30 (the second one clears 0x08D75F9C+0x14 first). v0 = the
// free list's address once a block was inserted, else the second lock call's answer.

// The handle pair 0x08B398CC builds at `out`: `kBasicTable` for the intermediate value, `kDerivedTable` for the result.
// A payload is a reference-counted object: the count at +4 and the vtable at +0, whose slot +4 releases it.
inline constexpr u32 kBasicTable = 0x08CDA8F8u;
inline constexpr u32 kDerivedTable = 0x08CDA908u;

// The copy-and-swap the original repeats three times: the temporary pair at `slot` holds the new payload at +4; the
// value held at `held_at` loses a count (its vtable's +4 slot runs when it reaches zero), the new payload gains one and
// becomes the held value, and 08C50CCC destroys the temporary at `slot`.
void swap_held(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 held_at) {
    const u32 old = word(rt, held_at);
    if (old != 0u) {
        const u32 left = word(rt, old + 4u) - 1u;
        put(rt, old + 4u, left);
        if (left == 0u) {
            const u32 table = word(rt, old);
            const u32 release = word(rt, table + 4u);
            ctx.gpr[3] = table;
            call_indirect(rt, ctx, release, {old});
        }
    }
    const u32 fresh = word(rt, slot + 4u);
    if (fresh != 0u) {
        put(rt, held_at, fresh);
        put(rt, fresh + 4u, word(rt, fresh + 4u) + 1u);
    }
    call(rt, ctx, 0x08C50CCCu, {slot});
}

} // namespace
} // namespace new_batch_main_999
} // namespace gt::game

#define NEW999(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_999::name, gt::ReturnKind::kind)
