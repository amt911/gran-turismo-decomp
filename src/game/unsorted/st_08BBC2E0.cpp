// Structured rewrites of functions from 08BBC2E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BBC2E0 {

using namespace gt::game::structured;

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC2E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x4u) - 1u;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Releases one reference held at object+0x4AC; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC384(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x4ACu) - 1u;
    put(rt, object + 0x4ACu, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Releases one reference held at object+0x10; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC584(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x10u) - 1u;
    put(rt, object + 0x10u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Releases one reference held at object+0x10; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC610(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x10u) - 1u;
    put(rt, object + 0x10u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Releases one reference held at object+0x14; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC684(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x14u) - 1u;
    put(rt, object + 0x14u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Releases one reference held at object+0x28; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC6E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x28u) - 1u;
    put(rt, object + 0x28u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Forwards to 0x08C75EFC with a0 = a1 and a1 = a2 (a2 stays as it is).
void func_08BBC794(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08C75EFCu, {argument(ctx, 1), argument(ctx, 2)});
}

// Under the lock at this+0x6C: 0x08B34888 locks, 0x08B2CE7C(this+8, value) updates the state, and when 0x08B2D1A8(this+8)
// equals the word at this+0x68 the wake-up 0x08B34CA0(lock) runs; the tail call 0x08B34B24(lock) unlocks (v0 is its).
void func_08BBD3B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 lock = self + 0x6Cu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B34888u, {lock});
        call(rt, ctx, 0x08B2CE7Cu, {self + 8u, value});
        const u32 answer = call(rt, ctx, 0x08B2D1A8u, {self + 8u});
        if (answer == word(rt, self + 0x68u)) call(rt, ctx, 0x08B34CA0u, {lock});
    }
    tail_call(ctx, 0x08B34B24u, {lock});
}

// Forwards to 0x08B957D8 with a0 = a1 and a1 = a2 (a2 stays as it is).
void func_08BBD948(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B957D8u, {argument(ctx, 1), argument(ctx, 2)});
}

// Reassigns the shared reference at self+0x28 (object) / self+0x2C (block) from the 8-byte source {object, block}, releasing
// the previous block. A null source clears the reference and releases the current block (0x08BC0F34 is the last release,
// which tail-jumps through the block's vtable +0xC). v0 keeps the source object word unless a release/count changed it.
void func_08BC0DFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (source == 0u) {
            const u32 current = word(rt, self + 0x2Cu);
            put(rt, self + 0x28u, 0u);
            put(rt, self + 0x2Cu, 0u);
            if (current != 0u) {
                if (count_down(rt, ctx, current + 4u)) {
                    call_virtual(rt, ctx, current, 8u, {current});
                    if (count_down(rt, ctx, current + 8u)) {
                        give(ctx, word(rt, current));
                        tail_call(ctx, word(rt, word(rt, current) + 0xCu), {current});
                    }
                }
            }
            return;
        }
        const u32 object = word(rt, source);
        const u32 previous = word(rt, self + 0x2Cu);
        put(rt, self + 0x28u, object);
        const u32 incoming = word(rt, source + 4u);
        if (incoming == previous) {
            give(ctx, object);
            return;
        }
        retain_block(rt, ctx, incoming);
        if (previous != 0u) release_block(rt, ctx, previous);
        put(rt, self + 0x2Cu, incoming);
        give(ctx, incoming == 0u ? object : 1u);
    }
}

} // namespace st_08BBC2E0
} // namespace gt::game

GT_DECOMP(0x08BBC2E0u, gt::game::st_08BBC2E0::func_08BBC2E0, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC384u, gt::game::st_08BBC2E0::func_08BBC384, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC584u, gt::game::st_08BBC2E0::func_08BBC584, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC610u, gt::game::st_08BBC2E0::func_08BBC610, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC684u, gt::game::st_08BBC2E0::func_08BBC684, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC6E8u, gt::game::st_08BBC2E0::func_08BBC6E8, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC794u, gt::game::st_08BBC2E0::func_08BBC794, gt::ReturnKind::Word);
GT_DECOMP(0x08BBD3B4u, gt::game::st_08BBC2E0::func_08BBD3B4, gt::ReturnKind::Word);
GT_DECOMP(0x08BBD948u, gt::game::st_08BBC2E0::func_08BBD948, gt::ReturnKind::Word);
GT_DECOMP(0x08BC0DFCu, gt::game::st_08BBC2E0::func_08BC0DFC, gt::ReturnKind::Void);
