// New batch main-session 112: rewrites of functions whose earlier drafts mismatched the original in the synthetic gate (or
// faulted). Structured C from `tools.disasm`; a `jal` / `jalr` delay slot runs BEFORE the call; callee-saved registers are set
// where the asm sets them (a callee may read them) and put back at the end; v0 (and v1 / f0 where the asm leaves them) end as
// the asm leaves them on every path. Draft, unverified: the writer does not run the gate. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_112 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using GuestResult = gt::GuestResult;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them and the caller's values come back.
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
class SavedFpr {
public:
    explicit SavedFpr(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFpr() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFpr(const SavedFpr &) = delete;
    SavedFpr &operator=(const SavedFpr &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// `lw v1, 0(holder); lw v0, offset(v1); jalr v0` with a0 = the holder; v0 / v1 / f0 afterwards are the callee's.
inline u32 call_vtable(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 offset) {
    const u32 table = word(rt, holder);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    ctx.gpr[4] = holder;
    const GuestResult result = call_guest(rt, ctx, function, {holder}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// 0x08B03CE4 (a0 = object {+0 rows, +0x60 list base}, a1 = row, a2 = argument, a3 = holder whose halfword at +4 is the first
// index, t0 = visitor object): a negative first index answers it (v0). Else walks the 0x54-byte entries from the list base +
// 84 * index: each entry (s0) with a type byte at +0x50 below 3 first calls the visitor's slot +8 with (visitor, row slot, a2,
// entry + 0x18, entry + 0xC, entry) and f12..f14 = floats at +0x34 / +0x24 / +0x2C; the next entry is the halfword at +0x52
// (negative ends: v0 = 12 * it) of the list at +0x60 (list base + 84 * next). v0 on the other exits is the last value loaded.

// 0x08B65728 (a0 = vector-like object {+0x10 / +0x14 flag words, +0x1C / +0x20 slots, +0x24 inline table of 8 entries, +0x64 capacity,
// +0x68 table pointer}, a1 = wanted index, a2 = flag): an index below 8 uses the inline table (capacity 8). 0x7FFFFFFF marks the
// special slot: bit 0 is set in the word at +0x14 and a bit shared with +0x10 reports through 0x08B5AA30(0x08CB5BA8); else the slot
// at +0x20 (flag set) or +0x1C is cleared and v0 = object + 0x1C. Any other large index allocates (index + 1) 8-byte entries with
// 0x08B6461C, zeroes them, copies the old table over, frees a non-inline old table with 0x08B61FC0 and stores capacity / table.
// v0 = the table + index * 8.

// 0x08B56D4C (a0 = object): when bit 10 of the word at +0xD1C is set, it is cleared and the matrix 0x08B56A88(object) (M200) and the
// one at *(object + 0xD00) (M100) are multiplied (vmmul.q M000, M200, M100); the four columns of M000 are stored at +0x840 .. +0x870.
// v0 = object + 0x800 either way.

// 0x08B907F8 (a0 = object): a constructor of a 0x46A8-byte object: the base 0x08AD023C(object), the vtable 0x08CBF5E8 and the fields, then the
// members built in place by their own constructors (+0xA0, +0xD8, +0x340, +0x5BC, ... +0x4670), two 0x1C38-byte units at +0x608, four
// 8-byte records at +0x3FEC, a list at +0x4584 that gets the members and four table answers, and the small tables at +0x3E7C / +0x3E84 /
// +0x3E8C / +0x4260. Stores are words unless the asm uses sb / sh (0x9C is a byte); the delay slot of each jal runs before it.

// Defined below: the end of the stream operations.
void guard_tail(Runtime &rt, AllegrexContext &ctx, u32 guard_slot, u32 self);

// The end of the stream operations: the guard object (word at `guard_slot`) with bit 0x2000 of its derived +0xC word set and
// 0x08B62318() zero asks its +0x78 object's virtual +0x18; -1 raises the flags of the guard's object again (0x08C54CFC). v0 = self.
void guard_tail(Runtime &rt, AllegrexContext &ctx, u32 guard_slot, u32 self) {
    const u32 guard = word(rt, guard_slot);
    const u32 derived = guard + word(rt, word(rt, guard) - 0xCu);
    const u32 flags = word(rt, derived + 0xCu) & 0x2000u;
    ctx.gpr[2] = flags;
    ctx.gpr[3] = derived;
    if (flags != 0u && call_keep(rt, ctx, 0x08B62318u, {}) == 0u) {
        const u32 object = word(rt, guard_slot);
        const u32 table = word(rt, object);
        ctx.gpr[3] = table;
        const u32 adjusted = object + word(rt, table - 0xCu);
        ctx.gpr[2] = adjusted;
        const u32 held = word(rt, adjusted + 0x78u);
        if (held != 0u) {
            const u32 answer = call_vtable(rt, ctx, held, 0x18u);
            ctx.gpr[3] = 0xFFFFFFFFu;
            if (answer == 0xFFFFFFFFu) {
                const u32 again = word(rt, guard_slot);
                const u32 again_table = word(rt, again);
                const u32 target = again + word(rt, again_table - 0xCu);
                ctx.gpr[2] = again_table;
                call_keep(rt, ctx, 0x08C54CFCu, {target, word(rt, target + 0x14u) | 1u});
            }
        }
    }
    ctx.gpr[2] = self;
}

// 0x08C7125C (a0 = this, a2 / a3 = two extra arguments): like the four-argument stream operations, with the guard at sp + 0x20 / +0x24.
// The derived object's flags & 0x4A choose the virtual: 0x40 or 0x08 slot 0x18 (record at sp + 0x18), else slot 0x14 (record at
// sp + 8); both get (host, record, derived, the byte at +0x74, a2, a3). A null host at +0x80 calls 0x08B5A9FC (no return).

// 0x08C78E68 (a0 = this, a1 = a registry whose table has a count at +8 and entries at +4): finds an entry by the index 0x08B5C2B0(0x08D721C8)
// (s3 = the entry, 0 when the first lookup misses; a miss of the second lookup raises 0x08B5A9FC). When 0x08B61534(this + 0x24) says so,
// the stream object at +0x90 is asked through its virtuals (+0x14, +0x18) and the entry through its +0x18; the paths end by storing
// s3 (or 0) into +0x90, resetting the read area (0x08C76B7C), filling it (the object's +0x1C virtual, a compaction through
// 0x08B79BAC and the 0x30 .. 0x44 words copied to +0x60 / +0x48) or setting it up (this' virtual +0x10 writing an eight-word descriptor
// at sp + 0x20, copied to sp). v0 is as the original leaves it on each path.

} // namespace
} // namespace new_batch_main_112
} // namespace gt::game

#define NEW112(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_112::name, gt::ReturnKind::kind)
