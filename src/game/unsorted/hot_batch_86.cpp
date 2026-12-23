// Hot batch 86: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet decompiled, run on the five routes with --decomp off;
// batch 85 = PR #210 excluded with --exclude-ref origin/decomp/hot-batch-85, and no address that #210 writes is taken here). Before reading any function its address was searched for in src/ and in the branch of batch 85.
// Candidates without VFPU, without imports that the harness cannot replay (calls into the import stubs from 0x08C70000 on were left out), without variadic spills, endless loops and multi-entry blobs; each was read by hand
// word by word with `tools/disasm.py` (branch targets and relocations resolved by the tool, every delay slot part of its branch's path).
//
//  - guarded-static constructors (func_08892A7C, func_08894574, func_088FEA94, func_088F5670, func_0887C7A0, func_0886E7A8), small constructors and forwarders (func_0884CC18, func_0884CD28, func_08A042F4, func_08A29588 and the
//    other class registrations, ...), destructors (func_0886A804, func_088742C8, func_08882DC0, func_0887104C, func_0886E980) and the tree walker func_08B9AC68;
//  - string temporaries with the copy-on-write release (func_0899CD50, func_0897FDE0, func_08A6BBE8, func_089AF5E8, func_08A17710, ...), a pointer-to-member call (func_08BEBECC), flag accessors (func_089E18BC, func_089E19BC),
//    the update of a menu object (func_08869444, func_0886968C) and a chain walk with a float (func_08B03F10).
//
// Written but not registered (the commented HOT86 lines and each function's comment say why): compared 0 (func_088733F4, func_0889844C, func_088A34BC, func_08B95080, func_08B95120, func_08BC1FE8, func_08C34270), waits and imports the harness does not replay (func_088A5E5C, func_0892FCE0, func_08A13844, func_08AC8FDC), compared only on an early exit or an empty range (func_08900350, func_08BE78E8, the vector erases func_08C49A28,
// func_08C49C28, func_08C49D08, func_08B89338, func_08B895E0, func_08C0DBBC, func_08C246E4), no compared case that changed memory (func_08B043D8, func_08872E18, func_08C49930), and func_0880BEF8, whose single call per menu route destroys the
// whole member tree: its cases swallow the compared calls of ~56 already decompiled descendants (the full gate's compared total fell by 55 with it registered; FINDINGS), so it stays recompiled.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f14): the ones it leaves alone keep the caller's value, which call_guest copies from ctx.
// Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's), and the callee-saved registers (s0-s7, fp) hold the original's values around the calls (`SavedRegs`
// restores the entry values on the way out, like the original's epilogue): a callee may store the caller's s0 (FINDINGS, batch 84).
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_86 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}

// The callee-saved registers s0-s7 and fp as they were at entry: the original saves them in its frame and restores them before it returns or tail-calls.
class SavedRegs {
public:
    explicit SavedRegs(psprecomp::AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t saved_[8];
    std::uint32_t saved_fp_;
};

inline float fbits(std::uint32_t bits) { return std::bit_cast<float>(bits); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::int8_t byte_at(psprecomp::Runtime &rt, std::uint32_t address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }


// The slot at `holder` + 4 of a destructor: a non-null object o there has its vtable slot 0 called with (o, word at `value_address`) (`value_address` = the word the original reads in the delay slot of the call).
inline void drop_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t holder_slot, std::uint32_t value_address) {
    const std::uint32_t object = word(rt, holder_slot);
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    if (object == 0u) return;
    const std::uint32_t vtable = word(rt, object);
    const std::uint32_t function = word(rt, vtable);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    const std::uint32_t argument = word(rt, value_address);
    ctx.gpr[5] = argument;
    (void)call_keep(rt, ctx, function, {object, argument});
}

// func_088742C8(this): this[0] = D_08CBFA98, func_088740A8(this[0xC]); the object o = this[0x10], when set, has its vtable slot 0 called with (o, this[0xC]); this[0xC] = this[0x10] = 0; this[0] = D_08CBF428.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the object this[0x10] is never null (the `beqz v1` at 0x088742F8 would skip its release).
void func_088742C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx);
    ctx.gpr[2] = 0x08CBFA98u;
    ctx.gpr[16] = self;
    ctx.gpr[17] = self + 0xCu;
    const std::uint32_t member = word(rt, self + 0xCu);
    ctx.gpr[4] = member;
    put(rt, self, 0x08CBFA98u);
    (void)call_keep(rt, ctx, 0x088740A8u, {member});
    const std::uint32_t object = word(rt, self + 0x10u);
    if (object != 0u) {
        drop_holder(rt, ctx, self + 0x10u, self + 0xCu);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0xCu, 0u);
    }
    ctx.gpr[2] = 0x08CBF428u;
    put(rt, self, 0x08CBF428u);
}

// func_08882DC0(this): this[0] = D_08CC1460, func_08882854(this[0xC], this[8]); the object o = this[0x10], when set, has its vtable slot 0 called with (o, this[0xC]); this[0xC] = this[0x10] = 0; this[0] = D_08CBF428.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the object this[0x10] is never null (the `beqz v1` at 0x08882DF4 would skip its release).
void func_08882DC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx);
    ctx.gpr[2] = 0x08CC1460u;
    ctx.gpr[16] = self;
    ctx.gpr[17] = self + 0xCu;
    const std::uint32_t member = word(rt, self + 0xCu);
    const std::uint32_t other = word(rt, self + 8u);
    ctx.gpr[4] = member;
    ctx.gpr[5] = other;
    put(rt, self, 0x08CC1460u);
    (void)call_keep(rt, ctx, 0x08882854u, {member, other});
    const std::uint32_t object = word(rt, self + 0x10u);
    if (object != 0u) {
        drop_holder(rt, ctx, self + 0x10u, self + 0xCu);
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
    }
    ctx.gpr[2] = 0x08CBF428u;
    put(rt, self, 0x08CBF428u);
}

// func_08BEBECC(this, ref, a2): a pointer-to-member call: obj = *ref, adjusted = obj + ((this[0x18] as signed) >> 1); the function is this[0x14] itself, or when bit 0 of this[0x18] is set the vtable word at (vtable of adjusted) + this[0x14];
// r = function(adjusted, obj, this[0x14], this[0x18]); then s0 = r + (this[0x28] >> 1) and the second function is this[0x24] itself or, with bit 0 of this[0x28], the vtable word at (vtable of s0) + this[0x24];
// func_08BE9098(sp, a2) fills the frame and the second function is called with (s0, sp). v0 is its.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): bit 0 of this[0x18] and of this[0x28] is always 0 (a non-virtual pointer-to-member: the function is this[0x14] / this[0x24] itself); the virtual form (the vtable word at (vtable of the object) + the offset, 0x08BEBF14-0x08BEBF1C and 0x08BEBF40-0x08BEBF50) is read from the asm only.
void func_08BEBECC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], ref = ctx.gpr[5], a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[18] = a2;
    ctx.gpr[17] = self;
    const std::uint32_t flags = word(rt, self + 0x18u);
    const std::uint32_t object = word(rt, ref);
    const std::uint32_t field = word(rt, self + 0x14u);
    const std::uint32_t adjusted = object + static_cast<std::uint32_t>(signed_of(flags) >> 1);
    std::uint32_t function = field;
    if ((flags & 1u) != 0u) function = word(rt, word(rt, adjusted) + field);
    ctx.gpr[2] = function;
    ctx.gpr[7] = flags;
    ctx.gpr[6] = field;
    ctx.gpr[5] = object;
    ctx.gpr[4] = adjusted;
    const std::uint32_t result = call_keep(rt, ctx, function, {adjusted, object, field, flags});
    ctx.gpr[4] = result;
    const std::uint32_t second_flags = word(rt, self + 0x28u);
    const std::uint32_t target = result + static_cast<std::uint32_t>(signed_of(second_flags) >> 1);
    ctx.gpr[16] = target;
    const std::uint32_t second_field = word(rt, self + 0x24u);
    std::uint32_t second = second_field;
    if ((second_flags & 1u) != 0u) second = word(rt, word(rt, target) + second_field);
    ctx.gpr[17] = second;
    ctx.gpr[5] = a2;
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08BE9098u, {frame.at(0u), a2});
    ctx.gpr[4] = target;
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[17] = second;
    (void)call_keep(rt, ctx, second, {target, frame.at(0u)});
}

// func_089E18BC / func_089E19BC (out, a1, mode, ref): a flag of bit `bit` in the word o[0x1B0] of the object o that func_089E1104 answers through its holder (null: func_08A5BB7C(D_08CA77A4) first). With mode == 0 `out` receives the flag through
// func_08A97A6C(sp + 8, (o[0x1B0] >> bit) & 1) (copied with func_08A5BAD8 unless it is sp + 8) and both holders are destroyed (func_08A5B9EC). With mode < 0 nothing happens (v0 stays); with mode > 0 the flag is set to the low bit of the answer
// of the vtable slot 0x30 of *ref (a null *ref runs func_08A5BB7C(D_08CA7770) first): o[0x1B0] = o[0x1B0] with bit `bit` replaced, and the holder is destroyed. v0 is the last call's.
template <unsigned bit>
inline void flag_accessor(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], mode = ctx.gpr[6], ref = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[17] = out;
    ctx.gpr[16] = ref;
    if (mode == 0u) {
        ctx.gpr[18] = frame.at(4u);
        ctx.gpr[4] = frame.at(4u);
        (void)call_keep(rt, ctx, 0x089E1104u, {frame.at(4u)});
        const std::uint32_t object = word(rt, frame.at(4u));
        ctx.gpr[16] = object;
        ctx.gpr[4] = 0x08CA77A4u;
        if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CA77A4u});
        const std::uint32_t flags = word(rt, object + 0x1B0u);
        ctx.gpr[5] = flags;
        ctx.gpr[16] = frame.at(8u);
        ctx.gpr[4] = frame.at(8u);
        const std::uint32_t flag = (flags >> bit) & 1u;
        ctx.gpr[5] = flag;
        (void)call_keep(rt, ctx, 0x08A97A6Cu, {frame.at(8u), flag});
        ctx.gpr[4] = out;
        if (out != frame.at(8u)) (void)call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
        ctx.gpr[4] = frame.at(8u);
        (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
        ctx.gpr[4] = frame.at(4u);
        (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        return;
    }
    if (signed_of(mode) <= 0) return;
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x089E1104u, {frame.at(0u)});
    const std::uint32_t target = word(rt, frame.at(0u));
    ctx.gpr[17] = target;
    ctx.gpr[4] = 0x08CA77A4u;
    if (target == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CA77A4u});
    const std::uint32_t source = word(rt, ref);
    ctx.gpr[16] = source;
    ctx.gpr[4] = 0x08CA7770u;
    if (source == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CA7770u});
    const std::uint32_t vtable = word(rt, source);
    const std::uint32_t function = word(rt, vtable + 0x30u);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    ctx.gpr[4] = source;
    const std::uint32_t answer = call_keep(rt, ctx, function, {source}) & 0xFFu;
    const std::uint32_t flags = word(rt, target + 0x1B0u);
    ctx.gpr[2] = answer;
    ctx.gpr[3] = (flags & ~(1u << bit)) | ((answer & 1u) << bit);
    ctx.gpr[4] = frame.at(0u);
    put(rt, target + 0x1B0u, ctx.gpr[3]);
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// func_089E18BC(out, a1, mode, ref): flag_accessor with bit 3.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): mode is always > 0, so only the setter ran. Read from the asm only: mode == 0 (the getter: the flag bit through func_08A97A6C(sp + 8, bit), the copy func_08A5BAD8 unless out is sp + 8, two func_08A5B9EC; 0x089E18DC-0x089E1938), mode < 0 (returns at once with v0 untouched, `blez a2` at 0x089E193C) and the two null checks of the setter (func_08A5BB7C assertion calls).
void func_089E18BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { flag_accessor<3u>(rt, ctx); }

// func_089E19BC(out, a1, mode, ref): flag_accessor with bit 2.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as func_089E18BC (bit 2 instead of bit 3): only the setter (mode > 0) ran; the getter (mode == 0), mode < 0 and the null-check calls are read from the asm only.
void func_089E19BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { flag_accessor<2u>(rt, ctx); }

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_0886A804(this): func_0886BFC0(this + 0x4238), this[0x4240] (word) = D_08CBF6E8, func_0886D88C(this + 0x4238), func_08B28DC4(this + 0x4210); the tail call is func_08875138(this + 8).
// Branches: none (a straight line).
void func_0886A804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        ctx.gpr[17] = self + 0x4238u;
        ctx.gpr[16] = self;
        (void)call_keep(rt, ctx, 0x0886BFC0u, {self + 0x4238u});
        ctx.gpr[2] = 0x08CBF6E8u;
        put(rt, self + 0x4240u, 0x08CBF6E8u);
        (void)call_keep(rt, ctx, 0x0886D88Cu, {self + 0x4238u});
        (void)call_keep(rt, ctx, 0x08B28DC4u, {self + 0x4210u});
        ctx.gpr[4] = self + 8u;
    }
    tail_call(ctx, 0x08875138u, {self + 8u});
}

// func_088D9BBC(this, clear, stop): this[0x5B4] (byte) = 0; with `clear` (low byte) non-zero this[0x640] (word) = 0 (the old value s0 is kept); func_08B3457C(this + 0xC8); when the old value is non-zero and `stop`
// (low byte) is zero the tail call is func_088E4160(this + 0xC8), else the function returns. v0 is func_08B3457C's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): `clear` is always 0 (the `beqz a1` at 0x088D9BE0 skips the store this[0x640] = 0; the sb of this[0x5B4] in its delay slot always runs) and the old word this[0x640] is always 0 (the `beqz s0` at 0x088D9BF4 returns after the unlock: the `bnez s1` at 0x088D9BFC and the tail call func_088E4160 at 0x088D9C0C never run).
void func_088D9BBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], clear = ctx.gpr[5] & 0xFFu, stop = ctx.gpr[6] & 0xFFu;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        ctx.gpr[2] = self;
        ctx.gpr[5] = clear;
        ctx.gpr[17] = stop;
        const std::uint32_t old = word(rt, self + 0x640u);
        ctx.gpr[16] = old;
        ctx.gpr[4] = self + 0xC8u;
        rt.memory().store8(self + 0x5B4u, 0u);
        if (clear != 0u) put(rt, self + 0x640u, 0u);
        (void)call_keep(rt, ctx, 0x08B3457Cu, {self + 0xC8u});
        tail = old != 0u && stop == 0u;
    }
    if (tail) tail_call(ctx, 0x088E4160u, {self + 0xC8u});
}

// func_08A96B50(this, out): c = (int8) this[0x14]; this[0x14] = c + 1; func_08A85B1C(holder, c) fills the frame holder; unless `out` is the holder func_08A5BAD8(out, holder[0]) copies it; func_08A5B9EC(holder) destroys it. v0 is that call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): `out` is never the holder at sp: the copy func_08A5BAD8 always runs (the `beq s0, sp` at 0x08A96B7C would skip it).
void func_08A96B50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = out;
    const std::uint32_t c = static_cast<std::uint32_t>(static_cast<std::int32_t>(byte_at(rt, self + 0x14u)));
    ctx.gpr[6] = c;
    rt.memory().store8(self + 0x14u, static_cast<std::uint8_t>(c + 1u));
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A85B1Cu, {frame.at(0u), c});
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) (void)call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// func_08A042F4(out, a1): p = func_08A5BC20(0x40, 4); func_08A03BB8(p, a1) constructs it, the frame word [sp] = p and func_08A76AB4(out, &[sp]). v0 is that call's.
// Branches: none (a straight line).
void func_08A042F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[18] = out;
    ctx.gpr[17] = a1;
    const std::uint32_t object = call_keep(rt, ctx, 0x08A5BC20u, {0x40u, 4u});
    ctx.gpr[16] = object;
    ctx.gpr[5] = 4u;
    (void)call_keep(rt, ctx, 0x08A03BB8u, {object, a1});
    put(rt, frame.at(0u), object);
    (void)call_keep(rt, ctx, 0x08A76AB4u, {out, frame.at(0u)});
}

// func_0887C7A0(this, a1): this[0] = D_08CBFE88; p = func_08B62344(0x368), p[0] = a1; for 24 entries (p + 4 + 12 i) func_08AC26A4(entry + 8, 0), then for 48 entries (p + 0x124 + 12 i) the same; p[0x364] and p[0x366] (halfwords) = 0; this[4] = p;
// the guarded static D_08D753F8 (guard byte, func_08B6441C / func_08B64494) holds D_08D75400 (its first word set to D_08CBFED8 on the first call); this[8] = D_08D75400. v0 is the last call's, or 0x08D70000 (the hi half left by the guard-set path) when the guard was set.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): func_08B6441C (the guard acquire) always answers non-zero when the guard byte D_08D753F8 is 0; the answer-0 path (0x0887C848-0x0887C850: v0 = hi half 0x08D70000, the holder is not initialised) is read from the asm only.
void func_0887C7A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[3] = 0x08CBFE88u;
    ctx.gpr[19] = self + 4u;
    ctx.gpr[17] = 0x18u;
    ctx.gpr[16] = a1;
    put(rt, self, 0x08CBFE88u);
    const std::uint32_t block = call_keep(rt, ctx, 0x08B62344u, {0x368u});
    put(rt, block, a1);
    ctx.gpr[18] = block;
    std::uint32_t entry = block + 4u;
    for (std::uint32_t n = 0x18u; n != 0u;) {
        ctx.gpr[16] = entry;
        ctx.gpr[4] = entry + 8u;
        ctx.gpr[5] = 0u;
        --n;
        ctx.gpr[17] = n;
        (void)call_keep(rt, ctx, 0x08AC26A4u, {entry + 8u, 0u});
        entry += 0xCu;
    }
    entry = block + 0x124u;
    ctx.gpr[17] = 0x30u;
    for (std::uint32_t n = 0x30u; n != 0u;) {
        ctx.gpr[16] = entry;
        ctx.gpr[4] = entry + 8u;
        ctx.gpr[5] = 0u;
        --n;
        ctx.gpr[17] = n;
        (void)call_keep(rt, ctx, 0x08AC26A4u, {entry + 8u, 0u});
        entry += 0xCu;
    }
    rt.memory().store16(block + 0x364u, 0u);
    rt.memory().store16(block + 0x366u, 0u);
    put(rt, self + 4u, block);
    const std::uint32_t guard = 0x08D753F8u, holder = 0x08D75400u;
    ctx.gpr[2] = static_cast<std::uint32_t>(byte_at(rt, guard));
    ctx.gpr[16] = guard;
    if (ctx.gpr[2] == 0u) {
        ctx.gpr[4] = guard;
        const std::uint32_t acquired = call_keep(rt, ctx, 0x08B6441Cu, {guard});
        ctx.gpr[3] = 0x08D70000u;
        if (acquired != 0u) {
            ctx.gpr[17] = holder;
            put(rt, holder, 0x08CBFED8u);
            ctx.gpr[4] = guard;
            (void)call_keep(rt, ctx, 0x08B64494u, {guard});
        } else {
            ctx.gpr[2] = 0x08D70000u;
        }
    } else {
        ctx.gpr[2] = 0x08D70000u;
    }
    ctx.gpr[17] = holder;
    put(rt, self + 8u, holder);
}

// func_08B712B0(a, b, c, d): the four words are stored at the frame (sp + 0 .. 0xC); func_08B72314(sp, sp + 0x10), func_08B72314(sp + 8, sp + 0x28); the word sp[0x2C] is flipped (^ 1) and func_08B70F70(sp + 0x10, sp + 0x28, sp + 0x40);
// the answer goes through func_08B72030. v0 is that call's.
// Branches: none (a straight line).
void func_08B712B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a0 = ctx.gpr[4], a1 = ctx.gpr[5], a2 = ctx.gpr[6], a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x70u);
    SavedRegs saved(ctx);
    ctx.gpr[17] = frame.at(0x10u);
    ctx.gpr[16] = frame.at(0x28u);
    put(rt, frame.at(0u), a0);
    put(rt, frame.at(4u), a1);
    put(rt, frame.at(0xCu), a3);
    put(rt, frame.at(8u), a2);
    (void)call_keep(rt, ctx, 0x08B72314u, {frame.at(0u), frame.at(0x10u)});
    (void)call_keep(rt, ctx, 0x08B72314u, {frame.at(8u), frame.at(0x28u)});
    const std::uint32_t flag = word(rt, frame.at(0x2Cu)) ^ 1u;
    put(rt, frame.at(0x2Cu), flag);
    const std::uint32_t v = call_keep(rt, ctx, 0x08B70F70u, {frame.at(0x10u), frame.at(0x28u), frame.at(0x40u)});
    (void)call_keep(rt, ctx, 0x08B72030u, {v});
}

// func_088F5670(out): p = func_08B62344(0x828) is set up: p[0] = p[0x408] = D_08CC3BA8, p[0x404] = p[0x80C] = 0, p[0x810] = D_08CC3DF0, p[0x81C] = 0x12345678, p[0x814] = p + 0x408, p[0x818] = p, p[0x820] = 0, p[0x824] (byte) = 1, out[0] = p;
// the guarded static D_08D76128 (guard byte, func_08B6441C / func_08B64494) holds D_08D76130 (set to D_08CC3E20 on the first call); out[1] = D_08D76130; the tail call is func_088F574C(D_08D76128).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the guard byte D_08D76128 is always 0 (the `bnez v0` at 0x088F56F4 skipping the initialisation is never taken) and func_08B6441C always answers non-zero (the `beqz v0` at 0x088F570C is never taken).
void func_088F5670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t guard = 0x08D76128u, holder = 0x08D76130u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        ctx.gpr[17] = out;
        const std::uint32_t p = call_keep(rt, ctx, 0x08B62344u, {0x828u});
        ctx.gpr[18] = holder;
        put(rt, p + 0x404u, 0u);
        put(rt, p + 0x80Cu, 0u);
        put(rt, p + 0x810u, 0x08CC3DF0u);
        put(rt, p + 0x408u, 0x08CC3BA8u);
        ctx.gpr[16] = guard;
        put(rt, p, 0x08CC3BA8u);
        put(rt, p + 0x81Cu, 0x12345678u);
        put(rt, p + 0x814u, p + 0x408u);
        put(rt, p + 0x820u, 0u);
        put(rt, p + 0x818u, p);
        rt.memory().store8(p + 0x824u, 1u);
        put(rt, out, p);
        ctx.gpr[2] = static_cast<std::uint32_t>(byte_at(rt, guard));
        ctx.gpr[4] = guard;
        if (ctx.gpr[2] == 0u) {
            const std::uint32_t acquired = call_keep(rt, ctx, 0x08B6441Cu, {guard});
            ctx.gpr[4] = guard;
            if (acquired != 0u) {
                put(rt, holder, 0x08CC3E20u);
                (void)call_keep(rt, ctx, 0x08B64494u, {guard});
            }
        }
        put(rt, out + 4u, holder);
        ctx.gpr[4] = guard;
    }
    tail_call(ctx, 0x088F574Cu, {guard});
}

// func_08AF464C(this): this[0] = D_08CD72C0, this[4] = 60.0, this[8] = 0.1, this[0xC] = 5000.0, this[0x10] = 1.7777778; func_08AF42FC(this, f12 = 0, f13 = 1, f14 = 0); func_08AF430C(this, 0, 0, 0); func_08AF431C(this, 30, 10, 0);
// then this[0x4C] = 5500.0, this[0x38] = 10.0, this[0x3C] = 8.0, this[0x40] = 0.001, this[0x44] = 0.0350, this[0x48] = 1.0 (constants are the words in the code). v0 is the last call's.
// Branches: none (a straight line).
void func_08AF464C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx);
    ctx.gpr[2] = 0x08CD72C0u;
    ctx.fpr[12] = 0.0f;
    ctx.fpr[0] = fbits(0x42700000u);
    ctx.fpr[14] = ctx.fpr[12];
    ctx.fpr[1] = fbits(0x3DCCCCCDu);
    ctx.fpr[13] = fbits(0x3F800000u);
    ctx.gpr[16] = self;
    put(rt, self + 4u, 0x42700000u);
    put(rt, self + 8u, 0x3DCCCCCDu);
    put(rt, self + 0xCu, 0x459C4000u);
    put(rt, self + 0x10u, 0x3FE38E39u);
    put(rt, self, 0x08CD72C0u);
    ctx.fpr[0] = fbits(0x459C4000u);
    ctx.fpr[1] = fbits(0x3FE38E39u);
    (void)call_keep(rt, ctx, 0x08AF42FCu, {self});
    ctx.fpr[12] = 0.0f;
    ctx.fpr[13] = ctx.fpr[12];
    ctx.fpr[14] = ctx.fpr[12];
    (void)call_keep(rt, ctx, 0x08AF430Cu, {self});
    ctx.fpr[14] = 0.0f;
    ctx.fpr[12] = fbits(0x41F00000u);
    ctx.fpr[13] = fbits(0x41200000u);
    (void)call_keep(rt, ctx, 0x08AF431Cu, {self});
    put(rt, self + 0x4Cu, 0x45ABE000u);
    put(rt, self + 0x38u, 0x41200000u);
    put(rt, self + 0x3Cu, 0x41000000u);
    put(rt, self + 0x40u, 0x3A83126Fu);
    put(rt, self + 0x44u, 0x3D0F5C29u);
    put(rt, self + 0x48u, 0x3F800000u);
    ctx.fpr[0] = fbits(0x3D0F5C29u);
    ctx.fpr[1] = fbits(0x3F800000u);
}
// func_08AF464C with other constants:
void func_08AF474C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx);
    ctx.gpr[2] = 0x08CD72C0u;
    ctx.fpr[12] = 0.0f;
    ctx.fpr[0] = fbits(0x42700000u);
    ctx.fpr[14] = ctx.fpr[12];
    ctx.fpr[1] = fbits(0x3DCCCCCDu);
    ctx.fpr[13] = fbits(0x3F800000u);
    ctx.gpr[16] = self;
    put(rt, self + 4u, 0x42700000u);
    put(rt, self + 8u, 0x3DCCCCCDu);
    put(rt, self + 0xCu, 0x459C4000u);
    put(rt, self + 0x10u, 0x3FE38E39u);
    put(rt, self, 0x08CD72C0u);
    ctx.fpr[0] = fbits(0x459C4000u);
    ctx.fpr[1] = fbits(0x3FE38E39u);
    (void)call_keep(rt, ctx, 0x08AF42FCu, {self});
    ctx.fpr[12] = 0.0f;
    ctx.fpr[13] = ctx.fpr[12];
    ctx.fpr[14] = ctx.fpr[12];
    (void)call_keep(rt, ctx, 0x08AF430Cu, {self});
    ctx.fpr[14] = 0.0f;
    ctx.fpr[12] = fbits(0x41F00000u);
    ctx.fpr[13] = fbits(0x41200000u);
    (void)call_keep(rt, ctx, 0x08AF431Cu, {self});
    put(rt, self + 0x4Cu, 0x45ABE000u);
    put(rt, self + 0x38u, 0x41200000u);
    put(rt, self + 0x3Cu, 0x41000000u);
    put(rt, self + 0x40u, 0x3A83126Fu);
    put(rt, self + 0x44u, 0x3D0F5C29u);
    put(rt, self + 0x48u, 0x3F800000u);
    ctx.fpr[0] = fbits(0x3D0F5C29u);
    ctx.fpr[1] = fbits(0x3F800000u);
}

// The release of a reference-counted string body that the temporary at `holder` points to (its data pointer p; body = p - 0xC; D_08D74FD0 is the shared empty body): unless it is the empty one,
// func_08B60804(p - 4, -1) takes a reference away and when that answers <= 0 func_08B8542C(body, sp) frees it.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t holder, std::uint32_t frame_sp) {
    const std::uint32_t data = word(rt, holder);
    const std::uint32_t body = data - 0xCu;
    ctx.gpr[3] = data;
    ctx.gpr[16] = body;
    ctx.gpr[2] = 0x08D74FD0u;  // the shared empty body is in v0 for the compare: the function leaves it there when the body is shared
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;
    if (body != 0x08D74FD0u) {
        const std::uint32_t references = call_keep(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = body;
        ctx.gpr[5] = frame_sp;
        if (signed_of(references) <= 0) (void)call_keep(rt, ctx, 0x08B8542Cu, {body, frame_sp});
    }
}

// func_08A6BBE8(this, name): o = this[0] (null: func_08A5BB7C(D_08CB05D8) runs first); the temporary string t (sp + 4) is built by func_08B85EB8(t, name, sp + 1), u (sp + 8) by func_08A6D2D4(u, t), r = func_08A8220C(o, u), u is destroyed (func_08A5B9EC)
// and t released (func_08B60804 / func_08B8542C). v0 = r.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): this[0] is never null (the func_08A5BB7C assertion call is skipped by the `bnez s1` at 0x08A6BC14).
void func_08A6BBE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t this_ref = ctx.gpr[4], name = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[19] = frame.at(4u);
    ctx.gpr[18] = frame.at(8u);
    ctx.gpr[16] = name;
    const std::uint32_t object = word(rt, this_ref);
    ctx.gpr[17] = object;
    ctx.gpr[4] = 0x08CB05D8u;
    if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB05D8u});
    ctx.gpr[6] = frame.at(1u);
    ctx.gpr[5] = name;
    ctx.gpr[4] = frame.at(4u);
    (void)call_keep(rt, ctx, 0x08B85EB8u, {frame.at(4u), name, frame.at(1u)});
    ctx.gpr[5] = frame.at(4u);
    ctx.gpr[4] = frame.at(8u);
    (void)call_keep(rt, ctx, 0x08A6D2D4u, {frame.at(8u), frame.at(4u)});
    ctx.gpr[4] = object;
    ctx.gpr[5] = frame.at(8u);
    const std::uint32_t answer = call_keep(rt, ctx, 0x08A8220Cu, {object, frame.at(8u)});
    ctx.gpr[4] = frame.at(8u);
    ctx.gpr[17] = answer;
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    release_string(rt, ctx, frame.at(4u), frame.at(0u));
    ctx.gpr[2] = answer;
}

// func_08A29588 / func_08AA6D68 / func_08AB6AD0 (this): a class registration. The holder h (sp) is built by func_08A69B3C(h, text); p = func_08A5BC20(0x38, 4), func_08A7E914(p, h), [sp + 4] = p and func_08A76AB4(this, sp + 4);
// func_08A69D68(h) releases it; then each registration at this[0] (null: func_08A5BB7C(message) runs first): func_08B86FB0(o, name, handler) with o = this[0] read again each time. v0 = this.
inline void class_registration(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t text, std::uint32_t message, const std::uint32_t *names, const std::uint32_t *handlers, unsigned count) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[17] = self;
    ctx.gpr[5] = text;
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A69B3Cu, {frame.at(0u), text});
    const std::uint32_t p = call_keep(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    ctx.gpr[16] = p;
    ctx.gpr[5] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A7E914u, {p, frame.at(0u)});
    put(rt, frame.at(4u), p);
    ctx.gpr[5] = frame.at(4u);
    ctx.gpr[4] = self;
    (void)call_keep(rt, ctx, 0x08A76AB4u, {self, frame.at(4u)});
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    for (unsigned i = 0; i < count; ++i) {
        const std::uint32_t object = word(rt, self);
        ctx.gpr[16] = object;
        ctx.gpr[4] = message;
        if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {message});
        ctx.gpr[5] = names[i];
        ctx.gpr[6] = handlers[i];
        ctx.gpr[4] = object;
        (void)call_keep(rt, ctx, 0x08B86FB0u, {object, names[i], handlers[i]});
    }
    ctx.gpr[2] = self;
}

// func_08A29588(this): the text D_08CAB93C, the message D_08CAB950 and the three registrations (D_08CAB958, D_08A29540), (D_08CAB964, D_08A29530), (D_08CAB970, D_08A29538).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): this[0] is never null (the func_08A5BB7C assertion calls are skipped by the `bnez`).
void func_08A29588(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr std::uint32_t kNames[3] = {0x08CAB958u, 0x08CAB964u, 0x08CAB970u};
    static constexpr std::uint32_t kHandlers[3] = {0x08A29540u, 0x08A29530u, 0x08A29538u};
    class_registration(rt, ctx, 0x08CAB93Cu, 0x08CAB950u, kNames, kHandlers, 3u);
}

// func_08A3D394(this): the text D_08CAD800, the message D_08CAD808 and the three registrations (D_08CAD810, D_08A3D61C), (D_08CAD81C, D_08A3D588), (D_08CAD828, D_08A3D494).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as func_08A29588: this[0] is never null.
void func_08A3D394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr std::uint32_t kNames[3] = {0x08CAD810u, 0x08CAD81Cu, 0x08CAD828u};
    static constexpr std::uint32_t kHandlers[3] = {0x08A3D61Cu, 0x08A3D588u, 0x08A3D494u};
    class_registration(rt, ctx, 0x08CAD800u, 0x08CAD808u, kNames, kHandlers, 3u);
}

// func_08AA6D68(this): the text D_08CB2F60, the message D_08CB2F68 and the two registrations (D_08CB2F70, D_08AA8088), (D_08CB2F78, D_08AA8D20).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as func_08A29588: this[0] is never null.
void func_08AA6D68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr std::uint32_t kNames[2] = {0x08CB2F70u, 0x08CB2F78u};
    static constexpr std::uint32_t kHandlers[2] = {0x08AA8088u, 0x08AA8D20u};
    class_registration(rt, ctx, 0x08CB2F60u, 0x08CB2F68u, kNames, kHandlers, 2u);
}

// func_08AB6AD0(this): the text D_08CB41BC, the message D_08CB41C4 and the two registrations (D_08CB41CC, D_08AB6E80), (D_08CB41D8, D_08AB6BA0).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as func_08A29588: this[0] is never null.
void func_08AB6AD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr std::uint32_t kNames[2] = {0x08CB41CCu, 0x08CB41D8u};
    static constexpr std::uint32_t kHandlers[2] = {0x08AB6E80u, 0x08AB6BA0u};
    class_registration(rt, ctx, 0x08CB41BCu, 0x08CB41C4u, kNames, kHandlers, 2u);
}

// The release of a reference-counted body whose data pointer is `data` (body = data - 0xC, `shared` the shared empty body): unless it is the shared one, func_08B60804(data - 4, -1) takes a reference away and an answer <= 0 frees it with
// `free_function`(body, free_argument).
inline std::uint32_t release_body(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t data, std::uint32_t shared, std::uint32_t free_function, std::uint32_t free_argument,
                                  unsigned body_register) {
    const std::uint32_t body = data - 0xCu;
    ctx.gpr[body_register] = body;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;
    if (body != shared) {
        const std::uint32_t references = call_keep(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = body;
        ctx.gpr[5] = free_argument;
        if (signed_of(references) <= 0) (void)call_keep(rt, ctx, free_function, {body, free_argument});
    }
    return body;
}

// func_08BBF734(first, last): the 20-byte elements [first, last) are destroyed in turn (nothing for an empty range): func_08BBEBE4(e[4], e[8], sp + 1), func_08B35254(e[4]) when e[4] is non-zero, and the string body of e[0]
// (shared empty body D_08D75298: func_08B60804(p - 4, -1), an answer <= 0 frees it with func_08B93554(body, sp)).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): e[4] is never null (func_08B35254 always runs; the `beqz v0` at 0x08BBF77C would skip it), the string body is never the shared empty one (the `beq s1, s4` at 0x08BBF79C would skip the release) and the refcount call always answers <= 0 (the body is always freed; the `bgtz v0` at 0x08BBF7B0 would skip the free).
void func_08BBF734(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t first = ctx.gpr[4], last = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[18] = last;
    ctx.gpr[16] = first;
    if (first == last) return;
    ctx.gpr[20] = 0x08D75298u;
    ctx.gpr[19] = frame.at(1u);
    std::uint32_t element = first;
    for (;;) {
        ctx.gpr[16] = element;
        ctx.gpr[4] = word(rt, element + 4u);
        ctx.gpr[5] = word(rt, element + 8u);
        ctx.gpr[6] = frame.at(1u);
        (void)call_keep(rt, ctx, 0x08BBEBE4u, {word(rt, element + 4u), word(rt, element + 8u), frame.at(1u)});
        ctx.gpr[2] = word(rt, element + 4u);
        ctx.gpr[4] = ctx.gpr[2];
        if (ctx.gpr[2] != 0u) (void)call_keep(rt, ctx, 0x08B35254u, {ctx.gpr[2]});
        const std::uint32_t data = word(rt, element);
        ctx.gpr[2] = data;
        element += 0x14u;
        ctx.gpr[16] = element;
        ctx.gpr[17] = release_body(rt, ctx, data, 0x08D75298u, 0x08B93554u, frame.at(0u), 17);
        if (element == last) break;
    }
}

// func_08827E7C / func_08827F50 (out): the holder h (sp + 4) is filled by func_088248E4(h); o = h[0] (null: func_08A5BB7C(D_08C99B4C) runs first), s = o[0x14]; func_08A5B9EC(h); r = `convert`(s); func_08824774(sp + 8);
// q = word at sp + 8 (null: func_08A5BB7C(D_08C9A1A8) runs first); func_08A52AB8(sp, q, r, -1, 0, 0); unless `out` is sp func_08A5BAD8(out, [sp]) copies; func_08A5B9EC(sp) and func_08A5B9EC(sp + 8) end it. v0 is the last call's.
inline void convert_and_copy(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t convert) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[17] = frame.at(4u);
    ctx.gpr[18] = out;
    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[19] = frame.at(8u);
    (void)call_keep(rt, ctx, 0x088248E4u, {frame.at(4u)});
    const std::uint32_t holder_object = word(rt, frame.at(4u));
    ctx.gpr[16] = holder_object;
    ctx.gpr[4] = 0x08C99B4Cu;
    if (holder_object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const std::uint32_t source = word(rt, holder_object + 0x14u);
    ctx.gpr[16] = source;
    ctx.gpr[4] = frame.at(4u);
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    ctx.gpr[4] = source;
    const std::uint32_t converted = call_keep(rt, ctx, convert, {source});
    ctx.gpr[4] = frame.at(8u);
    ctx.gpr[17] = converted;
    (void)call_keep(rt, ctx, 0x08824774u, {frame.at(8u)});
    const std::uint32_t target = word(rt, frame.at(8u));
    ctx.gpr[16] = target;
    ctx.gpr[4] = 0x08C9A1A8u;
    if (target == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9A1A8u});
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = target;
    ctx.gpr[6] = converted;
    ctx.gpr[7] = 0xFFFFFFFFu;
    ctx.gpr[8] = 0u;
    ctx.gpr[9] = 0u;
    (void)call_keep(rt, ctx, 0x08A52AB8u, {frame.at(0u), target, converted, 0xFFFFFFFFu, 0u, 0u});
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) (void)call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[4] = frame.at(8u);
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}

// func_08827E7C(out): convert_and_copy with func_0885C380.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the holder object and the object at sp + 8 are never null (the func_08A5BB7C assertion calls are skipped by the `bnez` at 0x08827EB0 and 0x08827EE8) and `out` is never sp (the copy func_08A5BAD8 always runs; `beq s2, sp` at 0x08827F14 would skip it).
void func_08827E7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_and_copy(rt, ctx, 0x0885C380u); }

// func_08827F50(out): convert_and_copy with func_0885C38C.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as func_08827E7C (the same words with func_0885C38C): the null checks are not hit and `out` is never sp.
void func_08827F50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_and_copy(rt, ctx, 0x0885C38Cu); }

}  // namespace
}  // namespace hot_batch_86
}  // namespace gt::game

#define HOT86(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_86::name, gt::ReturnKind::kind)
#define HOT86N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_86::name, gt::ReturnKind::kind)
HOT86(0x088742C8u, func_088742C8, Word);
HOT86(0x08882DC0u, func_08882DC0, Word);
// Not registered (compared 0 in the fast gate): HOT86(0x088733F4u, func_088733F4, Word);
// Not registered (compared 0 in the fast gate): HOT86(0x088A34BCu, func_088A34BC, Word);
// Not registered (compared 0 in the fast gate): HOT86(0x0889844Cu, func_0889844C, Word);
HOT86(0x08BEBECCu, func_08BEBECC, Word);
// Not registered (compared 0 in the fast gate): HOT86(0x08C34270u, func_08C34270, Word);
// Not registered (no compared case changed memory in 22097 calls' samples): HOT86(0x08872E18u, func_08872E18, Word);
HOT86(0x089E18BCu, func_089E18BC, Word);
HOT86(0x089E19BCu, func_089E19BC, Word);
// Not registered (its one call per menu route destroys the whole member tree: its cases swallow the compared calls of ~56 already decompiled descendants and of the destructors of this batch, so it is left recompiled to keep them compared): HOT86(0x0880BEF8u, func_0880BEF8, Word);
HOT86(0x0886A804u, func_0886A804, Word);
// Not registered (every case stops at a blocking import (not comparable: sceIoRead)): HOT86(0x088A5E5Cu, func_088A5E5C, Word);
HOT86(0x088D9BBCu, func_088D9BBC, Word);
HOT86(0x08A96B50u, func_08A96B50, Word);
HOT86(0x08A042F4u, func_08A042F4, Word);
HOT86N(0x0887C7A0u, func_0887C7A0, Word);
HOT86(0x08B712B0u, func_08B712B0, DoubleWord);
// Not registered (its only caller case, func_08B043D8, is unregistered; compared 0 and no memory change): HOT86N(0x08C49930u, func_08C49930, Word);
HOT86(0x088F5670u, func_088F5670, Word);
// Not registered (every compared case has count 0): HOT86(0x08BE78E8u, func_08BE78E8, Word);
HOT86(0x08AF464Cu, func_08AF464C, Word);
HOT86(0x08AF474Cu, func_08AF474C, Word);
// Not registered (every case would sleep (not comparable)): HOT86(0x08AC8FDCu, func_08AC8FDC, Word);
// Not registered (compared only on the empty range): HOT86(0x08C49A28u, func_08C49A28, Word);
// Not registered (compared only on the empty range): HOT86N(0x08C49D08u, func_08C49D08, Word);
// Not registered (compared only on the empty range): HOT86(0x08B89338u, func_08B89338, Word);
// Not registered (compared 0 in the fast gate): HOT86(0x08B95080u, func_08B95080, Word);
// Not registered (compared only on the first attempt: found at the starting position): HOT86(0x08C246E4u, func_08C246E4, Word);
// Not registered (compared only on the empty range): HOT86(0x08C49C28u, func_08C49C28, Word);
// Not registered (compared only on the empty range): HOT86(0x08B895E0u, func_08B895E0, Word);
// Not registered (compared only on the empty range): HOT86(0x08C0DBBCu, func_08C0DBBC, Word);
HOT86(0x08A6BBE8u, func_08A6BBE8, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT86(0x08A13844u, func_08A13844, Word);
// Not registered (every case stops at a blocking import (not comparable: sceIoRead)): HOT86(0x0892FCE0u, func_0892FCE0, Word);
HOT86(0x08A29588u, func_08A29588, Word);
HOT86(0x08A3D394u, func_08A3D394, Word);
HOT86(0x08AA6D68u, func_08AA6D68, Word);
HOT86(0x08AB6AD0u, func_08AB6AD0, Word);
// Not registered (compared 0 in the fast gate): HOT86(0x08BC1FE8u, func_08BC1FE8, Word);
HOT86(0x08BBF734u, func_08BBF734, Word);
// Not registered (compared 0 in the fast gate): HOT86(0x08B95120u, func_08B95120, Word);
// Not registered (no compared case changed memory: its stores wrote the values already there): HOT86(0x08B043D8u, func_08B043D8, Word);
// Not registered (compared only on the early return after the first two tests): HOT86(0x08900350u, func_08900350, Word);
HOT86(0x08827E7Cu, func_08827E7C, Word);
HOT86(0x08827F50u, func_08827F50, Word);
