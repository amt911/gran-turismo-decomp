// Hot batch 87: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet decompiled, run on the five routes with --decomp off;
// batches 85 and 86 are in main, so no address of theirs is taken). Before reading any function its address was searched for in src/ (main and the open PR branches: none). Candidates without VFPU, without imports that the
// harness cannot replay (calls into the import stubs from 0x08C70000 on were left out, so were the sibling initialiser that tail-calls one, func_08AC45F4, and the variadic wrapper func_08C46D74), without endless loops
// and multi-entry blobs (the jump-table switches func_08AEFB40 and func_088A0DD4 among them); each was read by hand word by word with `tools/disasm.py` (branch targets and relocations resolved by the tool, every delay slot
// part of its branch's path; the words of the one jump table, D_08C8B3E8, were read from the ELF).
//
//  - destructors and teardowns (func_0887ED48, func_0886DE00, func_088AF1D0, func_088A11F8, func_08BD67B8, func_08BE46A8, func_089EF8A8, func_08ABF590) with the shared-pointer release (func_0889A4F0, func_08BAEF98, func_08BE45C4, func_08BC0808,
//    func_08BAC9EC, func_08BE0724) and the array destruction (`destroy_elements`);
//  - holder / string-temporary accessors of the script classes (func_08A83474, func_08A83AC0, func_08A52F9C, func_08A20EC0, func_089ADE38, func_089C0360, func_0880C1DC, func_088797F8, func_0887894C, func_08A57D74, func_08A1503C, func_08A2A724, ...);
//  - constructors with guarded statics (func_0889DA58, func_0892BE4C, func_08809650) and plain constructors (func_08ACFA08, func_08922CF8, func_089E6520, func_0894CD28), vector growth (func_08C4A4AC), a strtok-style split (func_08ABD5EC) and small
//    table or state readers (func_0894D934, func_088D2E78, func_08915DEC, func_08898D30).
//
// Written but not registered (the commented HOT87 lines and each function's comment say why): the two parents func_0880D564 and func_0880D478, whose single call per menu route destroys a member object with its whole
// decompiled descendant tree (their cases swallowed the compared calls of nine of this batch's destructors; FINDINGS, batch 86), eight that every case stops at a lock, a sleep, a thread start or an import the harness does not replay
// (func_0883B600, func_0897BFEC, func_089C1368, func_089C151C, func_08ABAFCC, func_08AC2BD8, func_08BCFEF8, func_08BD787C), three without a compared case that changed memory (func_0888CFCC, func_08ABECA0, func_08B8ECAC) and func_08B9355C, compared only with a null node.
// Five functions that only run inside the cases of their decompiled parents (the destructors of the members those parents destroy) are registered NESTED (return contract audited: `tools.contract_audit` 0), so the gate
// verifies them through the parents' equal cases: func_0889A4F0, func_088A11F8, func_088A23EC, func_088AF1D0, func_08BD67B8.
//
// Compared on their main path but with a side path read from the asm only (each comment lists what the cases did not take; the helpers `release_body` / `release_string` never met the shared empty body, `destroy_elements` never an empty
// array, `drop_holder` never a null holder): func_08A57D74 (mode 0), func_08A20EC0 and func_089C0360 (their second half), func_089ADE38 (the setter half), func_08A52F9C (n > 0), the counter releases of func_08BC0808, func_08BAC9EC,
// func_08BD67B8, func_08BE45C4, func_08BAEF98 (the old pointer's release) and func_0889A4F0 (its early returns), func_088A23EC (the tail call), func_08ABD5EC (all tokens found), func_0881D450 (a pair other than -1:-1),
// func_08C4A4AC (a vector that already holds enough, a non-null old block), func_08BE0724 (the virtual pointer-to-member) and func_0894D934 (which jump-table entries the cases used is not told by any branch).
// Measured: the gate ran with every route time doubled (the host was loaded: FINDINGS).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f14): the ones it leaves alone keep the caller's value, which call_guest copies from ctx.
// Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's), and the callee-saved registers (s0-s7, fp) hold the original's values around the calls (`SavedRegs`
// restores the entry values on the way out, like the original's epilogue): a callee may store the caller's s0 (FINDINGS, batch 84). The delay slot of a `jal` runs BEFORE the call: a move from v0 there captures the
// PREVIOUS call's result (func_0880D478 took the allocation for it and faulted in the first gate; FINDINGS).
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_87 {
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

inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::int16_t half_at(psprecomp::Runtime &rt, std::uint32_t address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// ---------------------------------------------------------------------------------------------------------------------------------------------------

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

// The array destruction of an `operator delete[]`-style teardown: `array` is the first element, the element count sits at array[-1] (4 bytes before), each element of `stride` bytes has its vtable slot 0 called with (element) from the last to the first
// (the loop ends when the word at `slot` equals the element just destroyed, which is the first one), then func_08B61FC0(first - 4) frees the block. s0 = the element, s1 = the cursor, as in the original.
inline void destroy_elements(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t array, std::uint32_t stride) {
    const std::uint32_t count = word(rt, array - 4u);
    ctx.gpr[2] = count;
    const std::uint32_t end = array + count * stride;
    std::uint32_t cursor = end - stride;
    ctx.gpr[16] = end;
    ctx.gpr[3] = cursor;
    ctx.gpr[17] = cursor;
    std::uint32_t element = end;
    if (array != end) {
        for (;;) {
            element = cursor;
            const std::uint32_t vtable = word(rt, element);
            const std::uint32_t function = word(rt, vtable);
            ctx.gpr[16] = element;
            ctx.gpr[4] = element;
            ctx.gpr[2] = vtable;
            ctx.gpr[3] = function;
            cursor -= stride;
            ctx.gpr[17] = cursor;
            (void)call_keep(rt, ctx, function, {element});
            ctx.gpr[2] = word(rt, slot);
            ctx.gpr[3] = element - stride;
            if (word(rt, slot) == element) break;
        }
    }
    ctx.gpr[4] = element - 4u;
    (void)call_keep(rt, ctx, 0x08B61FC0u, {element - 4u});
}

// func_0894D934(): o = func_0894CF58(); a state byte s = o[0x270]; v0 = the class of the state: 0 -> 0, 1 -> 1, 2 -> 3, 3 -> 2, 4..7 -> 4, 8 -> 2, 9 -> 3, 10 -> 2, 11 -> 3, anything above 11 -> 2 (a jump table at 0x08C8B3E8 for s < 12; read from the ELF's words).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a state of 12 or more (the `beqz v0` at 0x0894D94C: v0 = 2) never ran; which of the twelve jump-table entries the cases used is not told by any branch, so the table (read from the ELF's words at D_08C8B3E8) is checked against the asm only.
void func_0894D934(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t object = call_keep(rt, ctx, 0x0894CF58u, {});
    const std::uint32_t state = byte_u(rt, object + 0x270u);
    ctx.gpr[3] = state;
    static constexpr std::uint32_t kClass[12] = {0u, 1u, 3u, 2u, 4u, 4u, 4u, 4u, 2u, 3u, 2u, 3u};
    if (state < 12u) {  // the jump through the table leaves v1 = the table and a0 = the entry
        ctx.gpr[3] = 0x08C8B3E8u;
        ctx.gpr[4] = word(rt, 0x08C8B3E8u + state * 4u);
    }
    ctx.gpr[2] = state < 12u ? kClass[state] : 2u;
}

// func_08BE0724(this): this[0] = D_08CC68C0; the pointer-to-member call: adjusted = this[8] + (this[0x10] >> 1) (signed), the function is this[0xC] itself or, with bit 0 of this[0x10] set, the vtable word at (vtable of adjusted) + this[0xC]; function(adjusted);
// then this[0] = D_08CC52E0 and a tail call to func_08B64654(this).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): bit 0 of this[0x10] is never set (the virtual form of the pointer-to-member, 0x08BE0750-0x08BE0768: the function is the vtable word at (vtable of adjusted) + this[0xC]) -> read from the asm only.
void func_08BE0724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CC68C0u);
        const std::uint32_t flags = word(rt, self + 0x10u);
        const std::uint32_t offset = static_cast<std::uint32_t>(signed_of(flags) >> 1);
        ctx.gpr[5] = offset;
        ctx.gpr[3] = flags & 1u;
        const std::uint32_t adjusted = word(rt, self + 8u) + offset;
        ctx.gpr[4] = adjusted;
        std::uint32_t function;
        if ((flags & 1u) != 0u) {
            function = word(rt, word(rt, adjusted) + word(rt, self + 0xCu));
            ctx.gpr[3] = word(rt, self + 0xCu);
        } else {
            function = word(rt, self + 0xCu);
        }
        ctx.gpr[2] = function;
        (void)call_keep(rt, ctx, function, {adjusted});
        ctx.gpr[2] = 0x08CC52E0u;
        put(rt, self, 0x08CC52E0u);
        ctx.gpr[4] = self;
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// func_08AB3774(this): i = this[0x2C]; o = this[0x28][i] (a table of pointers); v0:v1 = 0 unless o is set and i < this[0x24] (signed): then v0:v1 = the vtable slot 0x58 of o called with (o); this[0x2C] = i + 1 (read again after the call); the result is v0:v1.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the entry o is never null and the index is always below this[0x24] (the `beqz v1` at 0x08AB379C and the `beqz v0` at 0x08AB37AC would skip the call and leave v0:v1 = 0, the final increment of this[0x2C] still runs).
void func_08AB3774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = self;
    std::uint32_t index = word(rt, self + 0x2Cu);
    const std::uint32_t object = word(rt, word(rt, self + 0x28u) + index * 4u);
    std::uint32_t lo = 0u, hi = 0u;
    ctx.gpr[5] = index;
    ctx.gpr[3] = object;
    if (object != 0u) {
        ctx.gpr[2] = signed_of(index) < signed_of(word(rt, self + 0x24u)) ? 1u : 0u;
        ctx.gpr[4] = object;
        if (signed_of(index) < signed_of(word(rt, self + 0x24u))) {
            const std::uint32_t vtable = word(rt, object);
            const std::uint32_t function = word(rt, vtable + 0x58u);
            ctx.gpr[2] = vtable;
            ctx.gpr[5] = function;
            const GuestResult result = call_keep(rt, ctx, function, {object}, {});
            lo = result.v0;
            hi = result.v1;
            index = word(rt, self + 0x2Cu);
            ctx.gpr[5] = index;
        }
    }
    ctx.gpr[6] = lo;
    ctx.gpr[7] = hi;
    ctx.gpr[4] = index + 1u;
    put(rt, self + 0x2Cu, index + 1u);
    ctx.gpr[2] = lo;
    ctx.gpr[3] = hi;
}

// func_0889A4F0(this): s = this[4]; a null s leaves v0 alone (v1 = 4). The strong counter at s + 4 is decremented (ll / sc, one thread: a plain load and store), v0 = 1; when it was 1 the virtual slot +8 of s runs on s, then the weak counter at s + 8 is decremented the same
// way (v0 = 1) and, when it was 1, the virtual slot +0xC runs on s as a tail call (v0 = the vtable, v1 = s + 8).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null s (the `beqz s0` at 0x0889A500: return with v1 = 4), a strong counter above 1 (`bne a0, v0` at 0x0889A51C) and a weak counter above 1 (0x0889A54C) never ran: every compared case released both counters and took the final tail call (0x0889A554-0x0889A568); the three early returns are read from the asm only.
void func_0889A4F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t target = 0u, shared = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        shared = word(rt, self + 4u);
        ctx.gpr[16] = shared;
        ctx.gpr[3] = shared + 4u;
        if (shared == 0u) return;
        const std::uint32_t strong = word(rt, shared + 4u);
        put(rt, shared + 4u, strong - 1u);
        ctx.gpr[2] = 1u;
        ctx.gpr[4] = strong;
        if (strong != 1u) return;
        const std::uint32_t vtable = word(rt, shared);
        const std::uint32_t function = word(rt, vtable + 8u);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = function;
        (void)call_keep(rt, ctx, function, {shared});
        ctx.gpr[3] = shared + 8u;
        const std::uint32_t weak = word(rt, shared + 8u);
        put(rt, shared + 8u, weak - 1u);
        ctx.gpr[2] = 1u;
        ctx.gpr[4] = weak;
        if (weak != 1u) return;
        const std::uint32_t final_vtable = word(rt, shared);
        ctx.gpr[2] = final_vtable;
        ctx.gpr[4] = shared;
        target = word(rt, final_vtable + 0xCu);
    }
    tail_call(ctx, target, {shared});
}

// func_08BD67B8(this): this[0] = D_08CC55E0; s = this[0x14]; when set: the strong counter at s + 4 is decremented (ll / sc), and when it was 1 the virtual slot +8 of s runs on s, then the weak counter at s + 8 is decremented and, when it was 1, the slot +0xC runs on s;
// then func_08BAEF88(this) and a tail call to func_08B64654(this).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the shared pointer s is never null (the `beqz s0` at 0x08BD67D8 skips the counters) and its strong counter is never 1 (the virtual slot +8, the weak counter and the slot +0xC, 0x08BD6804-0x08BD683C, never ran) -> read from the asm only.
void func_08BD67B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        ctx.gpr[17] = self;
        const std::uint32_t shared = word(rt, self + 0x14u);
        ctx.gpr[16] = shared;
        ctx.gpr[2] = 0x08CC55E0u;
        put(rt, self, 0x08CC55E0u);
        if (shared != 0u) {
            ctx.gpr[3] = shared + 4u;
            const std::uint32_t strong = word(rt, shared + 4u);
            put(rt, shared + 4u, strong - 1u);
            ctx.gpr[2] = 1u;
            ctx.gpr[4] = strong;
            if (strong == 1u) {
                const std::uint32_t vtable = word(rt, shared);
                const std::uint32_t function = word(rt, vtable + 8u);
                ctx.gpr[3] = vtable;
                ctx.gpr[2] = function;
                (void)call_keep(rt, ctx, function, {shared});
                ctx.gpr[3] = shared + 8u;
                const std::uint32_t weak = word(rt, shared + 8u);
                put(rt, shared + 8u, weak - 1u);
                ctx.gpr[2] = 1u;
                ctx.gpr[4] = weak;
                if (weak == 1u) {
                    const std::uint32_t final_vtable = word(rt, shared);
                    const std::uint32_t final_function = word(rt, final_vtable + 0xCu);
                    ctx.gpr[3] = final_vtable;
                    ctx.gpr[2] = final_function;
                    (void)call_keep(rt, ctx, final_function, {shared});
                }
            }
        }
        ctx.gpr[4] = self;
        (void)call_keep(rt, ctx, 0x08BAEF88u, {self});
        ctx.gpr[4] = self;
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// func_08A83AC0(this, out, a2, ptr): o = *ptr (null: func_08A5BB7C(D_08CB168C) runs first); lo:hi = o's vtable slot 0x40 called with (o); flag = (this[0x1C]:this[0x18]) < lo:hi as a signed 64-bit compare; func_08A97A6C(sp, flag), unless `out` is sp func_08A5BAD8(out, [sp]);
// func_08A5B9EC(sp). v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the object *ptr is never null (the `bnez s0` at 0x08A83AEC), the flag is always 0: the high words are equal (`slt` at 0x08A83B10 never 1, the `bne s3, v1` at 0x08A83B20 never taken) and the low word of this is never below the answer's (`beqz v0` at 0x08A83B28 always taken: a1 = 1 at 0x08A83B30 never ran), and `out` is never the holder at sp (`beq s1, sp` at 0x08A83B3C).
void func_08A83AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[5], ptr = ctx.gpr[7], self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const std::uint32_t object = word(rt, ptr);
    ctx.gpr[16] = object;
    ctx.gpr[17] = out;
    const std::uint32_t low = word(rt, self + 0x18u), high = word(rt, self + 0x1Cu);
    ctx.gpr[18] = low;
    ctx.gpr[19] = high;
    ctx.gpr[4] = 0x08CB168Cu;
    if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB168Cu});
    const std::uint32_t vtable = word(rt, object);
    const std::uint32_t function = word(rt, vtable + 0x40u);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    ctx.gpr[4] = object;
    const GuestResult wide = call_keep(rt, ctx, function, {object}, {});
    ctx.gpr[6] = wide.v0;
    std::uint32_t flag = 0u;
    if (signed_of(high) < signed_of(wide.v1)) flag = 1u;
    else if (high == wide.v1 && low < wide.v0) flag = 1u;
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = flag;
    (void)call_keep(rt, ctx, 0x08A97A6Cu, {frame.at(0u), flag});
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) (void)call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// func_08898D30(this, buf, x): the four words of buf are set to 0xDEADBEEF; n = func_088F93EC(this); the object o = this[0x40] has its vtable slot 0x40 called with (o, n); v0 = func_08898874(x) + buf.
// Branches: none that the compared cases skip (every branch took both ways).
void func_08898D30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], buffer = ctx.gpr[5], x = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx);
    ctx.gpr[18] = x;
    ctx.gpr[17] = self;
    ctx.gpr[16] = buffer;
    ctx.gpr[2] = 0xDEADBEEFu;
    for (std::uint32_t i = 0u; i < 4u; ++i) put(rt, buffer + i * 4u, 0xDEADBEEFu);
    ctx.gpr[3] = buffer + 0x10u;
    ctx.gpr[5] = buffer + 0x10u;
    const std::uint32_t count = call_keep(rt, ctx, 0x088F93ECu, {self});
    const std::uint32_t object = word(rt, self + 0x40u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = count;
    const std::uint32_t vtable = word(rt, object);
    const std::uint32_t function = word(rt, vtable + 0x40u);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    (void)call_keep(rt, ctx, function, {object, count});
    ctx.gpr[4] = x;
    const std::uint32_t result = call_keep(rt, ctx, 0x08898874u, {x});
    ctx.gpr[2] = result + buffer;
}

// func_088AF1D0(this): the buffers this[0xC] and this[8], when set, are freed with func_08B61FC0 (this[4] = 0 first, this[0xC] = 0 / this[8] = 0 after each); the array this[0x10], when set, is destroyed from its last element to the first (0x440-byte elements: the vtable
// slot 0 called with the element, the count at array[-1]) and its block freed with func_08B61FC0(first - 4); this[0x10] = 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the blocks this[0xC] and this[8] and the array this[0x10] are never null (the `beqz a0` at 0x088AF1EC, the `beql a0` at 0x088AF204 and the `beqz a1` at 0x088AF21C skip them) and the array is never empty (the count 0: `beq a1, s0` at 0x088AF23C goes straight to the free).
void func_088AF1D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx);
    ctx.gpr[18] = self;
    const std::uint32_t first_block = word(rt, self + 0xCu);
    ctx.gpr[4] = first_block;
    put(rt, self + 4u, 0u);
    if (first_block != 0u) {
        (void)call_keep(rt, ctx, 0x08B61FC0u, {first_block});
        put(rt, self + 0xCu, 0u);
    }
    const std::uint32_t second_block = word(rt, self + 8u);
    ctx.gpr[4] = second_block;
    if (second_block != 0u) {
        (void)call_keep(rt, ctx, 0x08B61FC0u, {second_block});
        put(rt, self + 8u, 0u);
    }
    const std::uint32_t array = word(rt, self + 0x10u);
    ctx.gpr[5] = array;
    if (array == 0u) return;
    destroy_elements(rt, ctx, self + 0x10u, array, 0x440u);
    put(rt, self + 0x10u, 0u);
}

// func_088A11F8(this): this[0] = D_08CC27E8; the block this[0xC], when set, is freed with func_08B61FC0; the object o = this[8], when set, has its vtable slot 4 called with (o); the array this[4], when set, is destroyed from its last element to the first (0x7C-byte elements: the
// vtable slot 0 called with the element, the count at array[-1]) and its block freed with func_08B61FC0(first - 4); this[0] = D_08CC2990; the tail call is func_08B64654(this).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the block this[0xC], the object this[8] and the array this[4] are never null (the `beqz a0` at 0x088A121C, the `beql a0` at 0x088A1230 and the `beqz a1` at 0x088A124C skip them) and the array is never empty (`beq a1, s0` at 0x088A126C).
void func_088A11F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        ctx.gpr[18] = self;
        ctx.gpr[2] = 0x08CC27E8u;
        const std::uint32_t block = word(rt, self + 0xCu);
        ctx.gpr[4] = block;
        put(rt, self, 0x08CC27E8u);
        if (block != 0u) (void)call_keep(rt, ctx, 0x08B61FC0u, {block});
        const std::uint32_t object = word(rt, self + 8u);
        ctx.gpr[4] = object;
        if (object != 0u) {
            const std::uint32_t vtable = word(rt, object);
            const std::uint32_t function = word(rt, vtable + 4u);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = function;
            (void)call_keep(rt, ctx, function, {object});
        }
        const std::uint32_t array = word(rt, self + 4u);
        ctx.gpr[5] = array;
        ctx.gpr[2] = 0x08CC0000u;
        if (array != 0u) destroy_elements(rt, ctx, self + 4u, array, 0x7Cu);
        ctx.gpr[2] = 0x08CC2990u;
        put(rt, self, 0x08CC2990u);
        ctx.gpr[4] = self;
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// func_08BE46A8(this): s = this[0xC]; a null s leaves v0 alone; else func_08BE427C(s + 0x98), func_08B28BE0(s + 0x6C), func_08B2C3BC(s + 8); the shared object p = s[1], when set: its strong counter at p + 4 is decremented (ll / sc, one thread: a plain load and store) and, when it was 1,
// the virtual slot +8 of p runs on p, then the weak counter at p + 8 is decremented the same way and, when it was 1, the slot +0xC runs on p; the tail call is func_08B64654(s).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null this[0xC] (the `beqz s0` at 0x08BE46BC returns with v0 untouched), a null shared pointer (`beqz s1` at 0x08BE46E0) and a strong or weak counter above 1 (`bne` at 0x08BE46FC and 0x08BE472C) never ran: every compared case released both counters and ran the slots +8 and +0xC.
void func_08BE46A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t record;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        record = word(rt, self + 0xCu);
        ctx.gpr[16] = record;
        if (record == 0u) return;
        ctx.gpr[4] = record + 0x98u;
        (void)call_keep(rt, ctx, 0x08BE427Cu, {record + 0x98u});
        ctx.gpr[4] = record + 0x6Cu;
        (void)call_keep(rt, ctx, 0x08B28BE0u, {record + 0x6Cu});
        ctx.gpr[4] = record + 8u;
        (void)call_keep(rt, ctx, 0x08B2C3BCu, {record + 8u});
        const std::uint32_t shared = word(rt, record + 4u);
        ctx.gpr[17] = shared;
        if (shared != 0u) {
            ctx.gpr[3] = shared + 4u;
            const std::uint32_t strong = word(rt, shared + 4u);
            put(rt, shared + 4u, strong - 1u);
            ctx.gpr[2] = 1u;
            ctx.gpr[4] = record;
            if (strong == 1u) {
                const std::uint32_t vtable = word(rt, shared);
                const std::uint32_t function = word(rt, vtable + 8u);
                ctx.gpr[3] = vtable;
                ctx.gpr[2] = function;
                ctx.gpr[4] = shared;
                (void)call_keep(rt, ctx, function, {shared});
                ctx.gpr[3] = shared + 8u;
                const std::uint32_t weak = word(rt, shared + 8u);
                put(rt, shared + 8u, weak - 1u);
                ctx.gpr[2] = 1u;
                ctx.gpr[4] = record;
                if (weak == 1u) {
                    const std::uint32_t final_vtable = word(rt, shared);
                    const std::uint32_t final_function = word(rt, final_vtable + 0xCu);
                    ctx.gpr[3] = final_vtable;
                    ctx.gpr[2] = final_function;
                    ctx.gpr[4] = shared;
                    (void)call_keep(rt, ctx, final_function, {shared});
                }
            }
        }
        ctx.gpr[4] = record;
    }
    tail_call(ctx, 0x08B64654u, {record});
}

// func_089EF8A8(this): this[0] = D_08CBF080, this[0x38] = D_08CBF2BC; func_08A5B9EC(this + 0x244), func_08A5B9EC(this + 0x240); the string bodies of this[0x23C] and this[0x238] are released (shared empty body D_08D74FD0: func_08B60804(p - 4, -1), an answer <= 0 frees it with
// func_08B8542C(body, sp + 1) for the first and (body, sp) for the second); func_089E2430(this); the tail-position call func_08A5BC54(this, 0xE70, 4). v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the shared empty body of either string (the `beq s1, s2` skips at 0x089EF8FC and 0x089EF92C) is never met -> only the release of non-shared bodies ran.
void func_089EF8A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = self;
    put(rt, self, 0x08CBF080u);
    put(rt, self + 0x38u, 0x08CBF2BCu);
    ctx.gpr[4] = self + 0x244u;
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {self + 0x244u});
    ctx.gpr[4] = self + 0x240u;
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {self + 0x240u});
    ctx.gpr[18] = 0x08D74FD0u;
    ctx.gpr[3] = word(rt, self + 0x23Cu);
    release_body(rt, ctx, word(rt, self + 0x23Cu), 0x08D74FD0u, 0x08B8542Cu, frame.at(1u), 17u);
    ctx.gpr[2] = word(rt, self + 0x238u);
    release_body(rt, ctx, word(rt, self + 0x238u), 0x08D74FD0u, 0x08B8542Cu, frame.at(0u), 17u);
    ctx.gpr[4] = self;
    (void)call_keep(rt, ctx, 0x089E2430u, {self});
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0xE70u;
    ctx.gpr[6] = 4u;
    (void)call_keep(rt, ctx, 0x08A5BC54u, {self, 0xE70u, 4u});
}

// func_08BC0808(a0, a1, a2, a3, t0, t1): a copy c of the shared pointer pair at t1 ([0], [4]) is made at sp (the counter at c[4] + 4 incremented when c[4] is non-null, ll / sc); func_08961928(a1, a2, D_088FC2FC, a0, a3, t0, sp, a0) runs;
// then the pair's release: s = c[4], when set: the strong counter at s + 4 is decremented (ll / sc) and, when it was 1, the virtual slot +8 of s runs on s, then the weak counter at s + 8 is decremented and, when it was 1, the slot +0xC runs on s. v0 is the last operation's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a non-null pair (the `beqz v1` at 0x08BC0834 skips the counter increment; the release of the copy, 0x08BC086C-0x08BC08D0: the strong decrement, the slot +8, the weak decrement, the slot +0xC) never ran: every compared case copied an empty pair -> the increment and the release are read from the asm only.
void func_08BC0808(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a0 = ctx.gpr[4], a1 = ctx.gpr[5], a2 = ctx.gpr[6], a3 = ctx.gpr[7], t0 = ctx.gpr[8], t1 = ctx.gpr[9];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    const std::uint32_t pair_low = word(rt, t1), pair_high = word(rt, t1 + 4u);
    put(rt, frame.at(4u), pair_high);
    put(rt, frame.at(0u), pair_low);
    if (pair_high != 0u) {
        put(rt, pair_high + 4u, word(rt, pair_high + 4u) + 1u);
        ctx.gpr[2] = 1u;
    }
    ctx.gpr[4] = a1;
    ctx.gpr[5] = a2;
    ctx.gpr[6] = 0x088FC2FCu;
    ctx.gpr[7] = a0;
    ctx.gpr[8] = a3;
    ctx.gpr[9] = t0;
    ctx.gpr[10] = frame.at(0u);
    ctx.gpr[11] = a0;
    (void)call_keep(rt, ctx, 0x08961928u, {a1, a2, 0x088FC2FCu, a0, a3, t0, frame.at(0u), a0});
    const std::uint32_t shared = word(rt, frame.at(4u));
    ctx.gpr[16] = shared;
    if (shared == 0u) return;
    ctx.gpr[3] = shared + 4u;
    const std::uint32_t strong = word(rt, shared + 4u);
    put(rt, shared + 4u, strong - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = strong;
    if (strong != 1u) return;
    const std::uint32_t vtable = word(rt, shared);
    const std::uint32_t function = word(rt, vtable + 8u);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    (void)call_keep(rt, ctx, function, {shared});
    ctx.gpr[3] = shared + 8u;
    const std::uint32_t weak = word(rt, shared + 8u);
    put(rt, shared + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = weak;
    if (weak != 1u) return;
    const std::uint32_t final_vtable = word(rt, shared);
    const std::uint32_t final_function = word(rt, final_vtable + 0xCu);
    ctx.gpr[3] = final_vtable;
    ctx.gpr[2] = final_function;
    ctx.gpr[4] = shared;
    (void)call_keep(rt, ctx, final_function, {shared});
}

// func_088A23EC(this, index): s = the signed half-word at this[0x10] + 2 index; with s < 0 nothing else happens (v0 = s * 0x430). Else func_088A3978(this[8] + s * 0x430), that half-word is set to -1, the byte this[0xC] + s = 0, this[0x1C] -= 1 and func_0892C034(this[0x60] + s * 20)
// (the decrement is stored before the call); with the byte this[0x18] set, a tail call func_088A2364(this[0x3C], index); else v0 = 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): s < 0 (the `bltz s0` at 0x088A2430 returns with v0 = s * 0x430) and the byte this[0x18] set (the tail call func_088A2364, 0x088A248C-0x088A24AC) never ran: every compared case ended with that byte clear (v0 = 0) -> the tail call is read from the asm only.
void func_088A23EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], index = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegs saved(ctx);
        ctx.gpr[20] = index;
        const std::uint32_t scaled = index << 1;
        ctx.gpr[19] = scaled;
        ctx.gpr[17] = self;
        const std::uint32_t entry = word(rt, self + 0x10u) + scaled;
        const std::uint32_t slot = static_cast<std::uint32_t>(static_cast<std::int32_t>(half_at(rt, entry)));
        ctx.gpr[16] = slot;
        const std::uint32_t times4 = slot << 2;
        ctx.gpr[18] = times4;
        const std::uint32_t offset = ((times4 + (slot << 6)) - slot) << 4;
        ctx.gpr[2] = offset;
        if (signed_of(slot) < 0) return;
        const std::uint32_t record = word(rt, self + 8u) + offset;
        ctx.gpr[4] = record;
        (void)call_keep(rt, ctx, 0x088A3978u, {record});
        rt.memory().store16(word(rt, self + 0x10u) + scaled, 0xFFFFu);
        const std::uint32_t flags = word(rt, self + 0xCu) + slot;
        rt.memory().store8(flags, 0u);
        const std::uint32_t used = word(rt, self + 0x1Cu) - 1u;
        const std::uint32_t area = word(rt, self + 0x60u) + times4 + (slot << 4);
        ctx.gpr[4] = area;
        put(rt, self + 0x1Cu, used);
        (void)call_keep(rt, ctx, 0x0892C034u, {area});
        const std::uint32_t flag = byte_u(rt, self + 0x18u);
        ctx.gpr[2] = flag;
        ctx.gpr[5] = index;
        if (flag == 0u) return;
        ctx.gpr[4] = word(rt, self + 0x3Cu);
        tail = true;
    }
    if (tail) tail_call(ctx, 0x088A2364u, {ctx.gpr[4], index});
}

// func_0881D450(out): a holder h at sp + 4 = func_0881BD98(sp + 4) (its object o = *h, null: func_08A5BB7C(D_08C98F48) first); r = func_0881B068(o); func_08A5B9EC(sp + 4); a record at sp + 8 = func_088A79AC(sp + 8, 0); with r[0x10] and r[0x14] not both -1 (the pair r[0x10]:r[0x14]):
// func_088A58A4(sp + 8, -1, r[0x10], r[0x14]) and func_088A599C(sp + 8, r[0xC]); func_08857EE4(sp, sp + 8, 0); unless `out` is sp func_08A5BAD8(out, [sp]); func_08A5B9EC(sp) and func_088A7548(sp + 8). v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null object (the assertion call skipped by `bnez s0` at 0x0881D484), a pair other than -1:-1 (the `bne v0, a1` at 0x0881D4C8 / `beql v1` at 0x0881D4D0 would run func_088A58A4 and func_088A599C, 0x0881D4D8-0x0881D4E8: read from the asm only) and `out` being sp (the copy skipped by `beq s3, sp`).
void func_0881D450(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const std::uint32_t holder = frame.at(4u), record = frame.at(8u);
    ctx.gpr[19] = out;
    ctx.gpr[18] = holder;
    ctx.gpr[4] = holder;
    ctx.gpr[17] = record;
    (void)call_keep(rt, ctx, 0x0881BD98u, {holder});
    const std::uint32_t object = word(rt, holder);
    ctx.gpr[16] = object;
    ctx.gpr[4] = 0x08C98F48u;
    if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    ctx.gpr[4] = object;
    const std::uint32_t found = call_keep(rt, ctx, 0x0881B068u, {object});
    ctx.gpr[4] = holder;
    ctx.gpr[16] = found;
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {holder});
    ctx.gpr[5] = 0u;
    ctx.gpr[4] = record;
    (void)call_keep(rt, ctx, 0x088A79ACu, {record, 0u});
    const std::uint32_t low = word(rt, found + 0x10u), high = word(rt, found + 0x14u);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = record;
    ctx.gpr[6] = low;
    ctx.gpr[7] = high;
    if (low != 0xFFFFFFFFu || high != 0xFFFFFFFFu) {
        (void)call_keep(rt, ctx, 0x088A58A4u, {record, 0xFFFFFFFFu, low, high});
        const std::uint32_t color = word(rt, found + 0xCu);
        ctx.gpr[5] = color;
        ctx.gpr[4] = record;
        (void)call_keep(rt, ctx, 0x088A599Cu, {record, color});
    }
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = record;
    ctx.gpr[6] = 0u;
    (void)call_keep(rt, ctx, 0x08857EE4u, {frame.at(0u), record, 0u});
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) (void)call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[4] = record;
    (void)call_keep(rt, ctx, 0x088A7548u, {record});
}

// func_08BAC9EC(a0, a1, a2, a3, t0, t1, t2, t3): a copy c of the shared pointer pair at t3 ([0], [1]) is made at sp + 0x10 (the counter at c[4] + 4 incremented when c[4] is non-null, ll / sc) and sp[0] = sp + 0x10; func_08961EF0(a1, a2, a3, t0, D_0889B6B0, a0, t1, t2) runs;
// then the pair's release: s = c[4], when set: the strong counter at s + 4 is decremented (ll / sc) and, when it was 1, the virtual slot +8 of s runs on s, then the weak counter at s + 8 is decremented and, when it was 1, the slot +0xC runs on s. v0 is the last operation's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a non-null pair (the `beqz v1` at 0x08BACA20 skips the counter increment; the release of the copy, 0x08BACA5C-0x08BACAC4) never ran: every compared case copied an empty pair -> the increment and the release are read from the asm only.
void func_08BAC9EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a0 = ctx.gpr[4], a1 = ctx.gpr[5], a2 = ctx.gpr[6], a3 = ctx.gpr[7], t0 = ctx.gpr[8], t1 = ctx.gpr[9], t2 = ctx.gpr[10], t3 = ctx.gpr[11];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const std::uint32_t pair_low = word(rt, t3), pair_high = word(rt, t3 + 4u);
    put(rt, frame.at(0x10u), pair_low);
    put(rt, frame.at(0x14u), pair_high);
    if (pair_high != 0u) {
        put(rt, pair_high + 4u, word(rt, pair_high + 4u) + 1u);
        ctx.gpr[2] = 1u;
    }
    ctx.gpr[2] = frame.at(0x10u);
    ctx.gpr[4] = a1;
    ctx.gpr[5] = a2;
    ctx.gpr[6] = a3;
    ctx.gpr[7] = t0;
    ctx.gpr[8] = 0x0889B6B0u;
    ctx.gpr[9] = a0;
    ctx.gpr[10] = t1;
    ctx.gpr[11] = t2;
    put(rt, frame.at(0u), frame.at(0x10u));
    (void)call_keep(rt, ctx, 0x08961EF0u, {a1, a2, a3, t0, 0x0889B6B0u, a0, t1, t2});
    const std::uint32_t shared = word(rt, frame.at(0x14u));
    ctx.gpr[16] = shared;
    if (shared == 0u) return;
    ctx.gpr[3] = shared + 4u;
    const std::uint32_t strong = word(rt, shared + 4u);
    put(rt, shared + 4u, strong - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = strong;
    if (strong != 1u) return;
    const std::uint32_t vtable = word(rt, shared);
    const std::uint32_t function = word(rt, vtable + 8u);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    (void)call_keep(rt, ctx, function, {shared});
    ctx.gpr[3] = shared + 8u;
    const std::uint32_t weak = word(rt, shared + 8u);
    put(rt, shared + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = weak;
    if (weak != 1u) return;
    const std::uint32_t final_vtable = word(rt, shared);
    const std::uint32_t final_function = word(rt, final_vtable + 0xCu);
    ctx.gpr[3] = final_vtable;
    ctx.gpr[2] = final_function;
    ctx.gpr[4] = shared;
    (void)call_keep(rt, ctx, final_function, {shared});
}

// func_08C4A4AC(this, n): a vector of 16-bit elements (this[0] = begin, this[4] = end, this[8] = end of the capacity) grown to hold n: a negative n only calls func_08B5ADDC(D_08CB4AEC) (the length error; the original goes on with a0 clobbered, read from the asm only).
// With the capacity (this[2] - this[0]) >> 1 below n (unsigned) a new block is allocated (func_08B35DA0(2 n), nothing for n = 0), the elements are moved into it (func_08C499C0(begin, end, block, sp)), the old range is destroyed (func_08C499B0(this[0], this[1], sp + 1))
// and the old block freed (func_08B35254(this[0]), when set); this[0] = block, this[4] = block + 2 size, this[8] = block + 2 n. v0 = block + 2 size (0 without growth).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): n < 0 (the `bgez a1` at 0x08C4A4CC calls func_08B5ADDC with the original going on with a0 clobbered), n = 0 (`beqz a1` at 0x08C4A508), a vector that already holds enough (the `beqz v0` at 0x08C4A4F4 returns 0) and a non-null old block (the free func_08B35254, `beqz a0` at 0x08C4A548) never ran: every compared case grew an empty vector.
void func_08C4A4AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], count = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = self;
    if (signed_of(count) < 0) {
        ctx.gpr[4] = 0x08CB4AECu;
        (void)call_keep(rt, ctx, 0x08B5ADDCu, {0x08CB4AECu});
        return;
    }
    const std::uint32_t begin = word(rt, self), end_of_storage = word(rt, self + 8u);
    ctx.gpr[17] = begin;
    const std::uint32_t capacity = static_cast<std::uint32_t>(signed_of(end_of_storage - begin) >> 1);
    const std::uint32_t grow = capacity < count ? 1u : 0u;
    ctx.gpr[2] = grow;
    ctx.gpr[19] = 0u;
    if (grow == 0u) return;
    const std::uint32_t end = word(rt, self + 4u);
    ctx.gpr[18] = end;
    ctx.gpr[20] = 0u;
    ctx.gpr[2] = end - begin;
    const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> 1);
    std::uint32_t block = 0u, bytes = 0u;
    ctx.gpr[21] = size;
    if (count != 0u) {
        bytes = count << 1;
        ctx.gpr[20] = bytes;
        ctx.gpr[4] = bytes;
        block = call_keep(rt, ctx, 0x08B35DA0u, {bytes});
        ctx.gpr[19] = block;
    }
    ctx.gpr[4] = begin;
    ctx.gpr[5] = end;
    ctx.gpr[6] = block;
    ctx.gpr[7] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08C499C0u, {begin, end, block, frame.at(0u)});
    const std::uint32_t old_begin = word(rt, self), old_end = word(rt, self + 4u);
    ctx.gpr[4] = old_begin;
    ctx.gpr[5] = old_end;
    ctx.gpr[6] = frame.at(1u);
    (void)call_keep(rt, ctx, 0x08C499B0u, {old_begin, old_end, frame.at(1u)});
    const std::uint32_t old_block = word(rt, self);
    ctx.gpr[4] = old_block;
    ctx.gpr[2] = size << 1;
    if (old_block != 0u) {
        (void)call_keep(rt, ctx, 0x08B35254u, {old_block});
        ctx.gpr[2] = size << 1;
    }
    ctx.gpr[3] = block + bytes;
    put(rt, self + 8u, block + bytes);
    ctx.gpr[2] = block + (size << 1);
    put(rt, self + 4u, block + (size << 1));
    put(rt, self, block);
}

// func_089E6520(this): func_08A02218(this); the words at byte offsets 0x1D4, 0x19C, 0x1A0, 0x1AC, 0x1B0, 0x1BC, 0x1C4 and 0x1CC = -1 and at 0x1B8, 0x1C8, 0x1C0 = 0 (0x1D0 = 0 in the delay slot of the next call); m = func_089BD4DC(this), with m set func_08B855E0(this + 0x1E0, m + 0x128);
// then three string lookups: t = func_08A69B3C(sp + 8, D_08CA7A1C), func_08A7BFD0(this, this + 0x184, t), func_08A69D68(t); the same with sp + 4 / D_08CA7A2C / this + 0x188 and sp / D_08CA7A3C / this + 0x18C. v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null m = func_089BD4DC(this) (the `beqz v0` at 0x089E6584 skips func_08B855E0) never ran.
void func_089E6520(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[18] = frame.at(4u);
    ctx.gpr[17] = frame.at(8u);
    ctx.gpr[16] = self;
    (void)call_keep(rt, ctx, 0x08A02218u, {self});
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[4] = self;
    put(rt, self + 0x1D4u, 0xFFFFFFFFu);
    put(rt, self + 0x19Cu, 0xFFFFFFFFu);
    put(rt, self + 0x1A0u, 0xFFFFFFFFu);
    put(rt, self + 0x1ACu, 0xFFFFFFFFu);
    put(rt, self + 0x1B0u, 0xFFFFFFFFu);
    put(rt, self + 0x1B8u, 0u);
    put(rt, self + 0x1BCu, 0xFFFFFFFFu);
    put(rt, self + 0x1C8u, 0u);
    put(rt, self + 0x1CCu, 0xFFFFFFFFu);
    put(rt, self + 0x1C0u, 0u);
    put(rt, self + 0x1C4u, 0xFFFFFFFFu);
    put(rt, self + 0x1D0u, 0u);
    const std::uint32_t source = call_keep(rt, ctx, 0x089BD4DCu, {self});
    ctx.gpr[5] = source + 0x128u;
    ctx.gpr[4] = self + 0x1E0u;
    if (source != 0u) (void)call_keep(rt, ctx, 0x08B855E0u, {self + 0x1E0u, source + 0x128u});
    static constexpr std::uint32_t kNames[3] = {0x08CA7A1Cu, 0x08CA7A2Cu, 0x08CA7A3Cu};
    static constexpr std::uint32_t kFields[3] = {0x184u, 0x188u, 0x18Cu};
    const std::uint32_t temps[3] = {frame.at(8u), frame.at(4u), frame.at(0u)};
    for (unsigned i = 0u; i < 3u; ++i) {
        ctx.gpr[4] = temps[i];
        ctx.gpr[5] = kNames[i];
        (void)call_keep(rt, ctx, 0x08A69B3Cu, {temps[i], kNames[i]});
        ctx.gpr[6] = temps[i];
        ctx.gpr[5] = self + kFields[i];
        ctx.gpr[4] = self;
        (void)call_keep(rt, ctx, 0x08A7BFD0u, {self, self + kFields[i], temps[i]});
        ctx.gpr[4] = temps[i];
        (void)call_keep(rt, ctx, 0x08A69D68u, {temps[i]});
    }
}

}  // namespace
}  // namespace hot_batch_87
}  // namespace gt::game

#define HOT87(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_87::name, gt::ReturnKind::kind)
#define HOT87N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_87::name, gt::ReturnKind::kind)
HOT87(0x0894D934u, func_0894D934, Word);
// Not registered (every case stops at a sleep that would block (not comparable)): HOT87(0x08AC2BD8u, func_08AC2BD8, Word);
HOT87(0x08BE0724u, func_08BE0724, Word);
HOT87(0x08AB3774u, func_08AB3774, DoubleWord);
HOT87N(0x0889A4F0u, func_0889A4F0, Word);
HOT87N(0x08BD67B8u, func_08BD67B8, Word);
// Not registered (no compared case changed memory): HOT87(0x08B8ECACu, func_08B8ECAC, Word);
HOT87(0x08A83AC0u, func_08A83AC0, Word);
HOT87(0x08898D30u, func_08898D30, Word);
HOT87N(0x088AF1D0u, func_088AF1D0, Word);
HOT87N(0x088A11F8u, func_088A11F8, Word);
HOT87(0x08BE46A8u, func_08BE46A8, Word);
// Not registered (its case swallows the compared calls of its decompiled descendants: the destructor chain of this[0xEC]; compared 4, equal 4): HOT87(0x0880D564u, func_0880D564, Word);
// Not registered (every case stops at a sleep that would block (not comparable)): HOT87(0x0883B600u, func_0883B600, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT87(0x089C1368u, func_089C1368, Word);
// Not registered (every case would start a thread (not comparable)): HOT87(0x089C151Cu, func_089C151C, Word);
HOT87(0x089EF8A8u, func_089EF8A8, Word);
// Not registered (no compared case changed memory): HOT87(0x0888CFCCu, func_0888CFCC, Word);
// Not registered (compared only with a null node (the early return: the tree walk, the shared-pointer release and the string release never ran) and no compared case changed memory): HOT87(0x08B9355Cu, func_08B9355C, Word);
HOT87(0x08BC0808u, func_08BC0808, Word);
HOT87N(0x088A23ECu, func_088A23EC, Word);
// Not registered (no compared case changed memory): HOT87(0x08ABECA0u, func_08ABECA0, Word);
// Not registered (its case swallows the compared calls of its decompiled descendants: the destructor chain of this[0xEC]): HOT87(0x0880D478u, func_0880D478, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT87(0x08ABAFCCu, func_08ABAFCC, Word);
// Not registered (every case reaches an import stub (not comparable: sceDisplay)): HOT87(0x0897BFECu, func_0897BFEC, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT87(0x08BD787Cu, func_08BD787C, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT87(0x08BCFEF8u, func_08BCFEF8, Word);
HOT87(0x0881D450u, func_0881D450, Word);
HOT87(0x08BAC9ECu, func_08BAC9EC, Word);
HOT87(0x08C4A4ACu, func_08C4A4AC, Word);
HOT87(0x089E6520u, func_089E6520, Word);
