// 0x088877DC: decompiled by hand from `tools/disasm` as structured C (see the comments at each block). Verified by the
// synthetic gate with the hand-built corpus config/synth_corpus/088877DC.txt and/or the shapes in config/synth_shapes.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <algorithm>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088877DC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


// A guest call with the argument registers set as the original's `jal` leaves them (a0-a3, t0-t3 in order) and the
// floats in $f12..; afterwards v0 / v1 / f0 are the callee's (a callee that never writes v0 hands the previous one back).
GuestResult call_args(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_args(rt, ctx, target, arguments).v0;
}

class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// --- 0x088877DC -------------------------------------------------------------------------------------------------------
// a0 = the container, a1 = the object whose +4 table holds the records (16-byte entries between +0x20 and +0x24), a2 =
// the source whose vtable answers per index (0x18, 0x1C, 0x20, 0x24) and its count (slot +8). The element array holds
// {pointer, control block} pairs of 8 bytes; the control block has the use count at +4 and the weak count at +8, and its
// vtable's slots +8 / +0xC dispose and destroy it.

// One reference count of a control block, as the `ll` / `sc` pair leaves it: the old value in the answer, v0 = 1 (the
// value the delay slot of the retry branch stores).
u32 drop_count(Runtime &rt, AllegrexContext &ctx, u32 at) {
    const u32 old = word(rt, at);
    put(rt, at, old - 1u);
    ctx.gpr[2] = 1u;
    return old;
}
void add_count(Runtime &rt, AllegrexContext &ctx, u32 at) {
    put(rt, at, word(rt, at) + 1u);
    ctx.gpr[2] = 1u;
}
// The inlined release of one reference: the count at +4 falling from one runs the block's vtable slot +8 and the weak
// count at +8 falling from one then slot +0xC (the table is re-read each time). Every path leaves v0 = 1 unless a
// virtual call answered.
void release_block(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (block == 0u) return;
    if (drop_count(rt, ctx, block + 4u) != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, block) + 8u), {block});
    if (drop_count(rt, ctx, block + 8u) != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, block) + 0xCu), {block});
}
// The pair swap: the pointer word is stored by the caller, then the block at `slot` changes — a reference is added to
// the new block unless it is the stored one, the old block released, the new one stored, and the temporary's own
// reference dropped. v0 is left as the counts and the calls leave it.
void move_block(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 new_block) {
    const u32 old = word(rt, slot);
    ctx.gpr[2] = old;  // v0 on the way out when both blocks are the same (null) one
    if (new_block != old) {
        if (new_block != 0u) add_count(rt, ctx, new_block + 4u);
        if (old != 0u) release_block(rt, ctx, old);
        put(rt, slot, new_block);
    }
    release_block(rt, ctx, new_block);
}
// The source's per-element answers: 0x1C, 0x20 and 0x24 of its vtable.
u32 source_at(Runtime &rt, AllegrexContext &ctx, u32 source, u32 offset, u32 index) {
    return call_indirect(rt, ctx, word(rt, word(rt, source) + offset), {source, index});
}

} // namespace
} // namespace big_088877DC
} // namespace gt::game

#define BIG11(address, name, kind) GT_DECOMP(address, gt::game::big_088877DC::name, gt::ReturnKind::kind)
