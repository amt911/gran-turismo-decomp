// New batch main 2084 (main session): redrafts of functions the gate mismatched, and some new ones, written as structured C
// from `tools.disasm`. Unverified: the scripts verify them.
//  - 0x08B9xxxx / 0x08BAxxxx (seven): one-time initialisers of a small table, guarded by a byte flag each (0x08B6441C
//    decides, 0x08B64494 ends); they share `init_family`.
//  - 0x08A7E4F0 / 0x08A7E5E8: the same node copy (a vtable, a serial, two child lists).
//  - 0x08A8C828 / 0x08A8C72C: the same walk over a vector of pointers, then a fixed tail (they differ only in the pointer slot).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2084 {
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

// The callee-saved registers a function keeps values in: stored into its frame where its prologue stores them (a callee can
// read the stack below its caller's frame), given back when it returns.
class Saved {
public:
    Saved(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots)
        : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
        for (const auto &[reg, offset] : slots) put(rt, frame.at(offset), ctx.gpr[reg]);
    }
    ~Saved() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// The one-time init of the object at `object`: nothing when its byte flag is set, else 0x08B6441C(object) decides.
bool once_begin(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (rt.memory().load8(object) != 0) return false;
    return call(rt, ctx, 0x08B6441Cu, {object}) != 0u;
}
// The end of a one-time init: 0x08B64494(object).
void once_end(Runtime &rt, AllegrexContext &ctx, u32 object) { call(rt, ctx, 0x08B64494u, {object}); }

// A node filled by an init: the vtable at +8, the payload at +4, and +0 cleared (in the original, a delay slot before the call).
void init_node(Runtime &rt, u32 node, u32 vtable, u32 payload) {
    put(rt, node + 8u, vtable);
    put(rt, node + 4u, payload);
    put(rt, node, 0u);
}

// The family of seven: the init of `g` first initialises node 0x08D752A8 (guarded by the flag at 0x08D750F0), stores that
// node at `tail`, then the init of `x` fills node `y`. v0 ends as `y`.
void init_family(Runtime &rt, AllegrexContext &ctx, u32 g, u32 tail, u32 x, u32 y, u32 y_vtable, u32 y_payload) {
    constexpr u32 kP = 0x08D750F0u;
    constexpr u32 kA = 0x08D752A8u;
    if (once_begin(rt, ctx, g)) {
        if (once_begin(rt, ctx, kP)) {
            init_node(rt, kA, 0x08CBF670u, 0x08D752B4u);
            once_end(rt, ctx, kP);
        }
        put(rt, tail, kA);
        once_end(rt, ctx, g);
    }
    if (once_begin(rt, ctx, x)) {
        init_node(rt, y, y_vtable, y_payload);
        once_end(rt, ctx, x);
    }
    ctx.gpr[2] = y;
}

// 0x08A7E4F0 / 0x08A7E5E8 (a0 = the new node, a1 = the node copied from): a vtable at +0, a serial from the counter at
// 0x08CFF05C, the copies of the children (0x08A6972C, 0x08A5BA08), then one list built from the source's list at +0x28 (walked
// through +8 and +0xC) and the source's word at +0x34.
void copy_node(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    call(rt, ctx, 0x08A782D8u, {dst, src});
    put(rt, dst, 0x08CB6DA8u);
    const u32 serial = word(rt, 0x08CFF05Cu);
    put(rt, 0x08CFF05Cu, serial + 1u);
    put(rt, dst + 0x14u, serial);
    call(rt, ctx, 0x08A6972Cu, {dst + 0x18u, src + 0x18u});
    const u32 extra = word(rt, src + 0x1Cu);
    put(rt, dst + 0x1Cu, extra);
    if (extra != 0u) call(rt, ctx, 0x08A5BA08u, {extra});
    const u32 s0 = dst + 0x20u;
    const u32 s2 = src + 0x20u;
    put(rt, s0 + 0x8u, 0u);
    const u32 a1 = word(rt, s2 + 0x8u);
    put(rt, s0 + 0x14u, 0u);
    put(rt, s0 + 0x4u, 0u);
    put(rt, s0 + 0xCu, dst + 0x24u);
    put(rt, s0 + 0x10u, dst + 0x24u);
    if (a1 != 0u) {
        const u32 head = call(rt, ctx, 0x08C27F70u, {s0});
        put(rt, dst + 0x28u, head);
        u32 last = head;
        while (word(rt, last + 0x8u) != 0u) last = word(rt, last + 0x8u);
        put(rt, dst + 0x2Cu, last);
        u32 chain = head;
        while (word(rt, chain + 0xCu) != 0u) chain = word(rt, chain + 0xCu);
        put(rt, s0 + 0x10u, chain);
        ctx.gpr[2] = word(rt, s2 + 0x14u);
        put(rt, s0 + 0x14u, ctx.gpr[2]);
    }
}


// 0x08A8C828 / 0x08A8C72C (a0 = this, a1 = the argument): for each element of the vector at (*(this + slot) + 0xC) call
// 0x08A65A54(arg, element) and 0x08A8C5D0(this, *element, result); then build the pointed-to record's list and return the
// result of 0x08A5BC54.
void walk_list(Runtime &rt, AllegrexContext &ctx, u32 s5_off) {
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame,
                {{21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x28u}});
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 vec = word(rt, self + s5_off + 0x4u) + 0xCu;
    u32 i = 0;
    for (;;) {
        const u32 begin = word(rt, vec);
        const u32 end = word(rt, vec + 0x4u);
        const u32 elem = begin + i * 4u;
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        const bool more = i < count;
        ++i;
        if (!more) break;
        const u32 value = word(rt, elem);
        const u32 result = call(rt, ctx, 0x08A65A54u, {arg, elem});
        call(rt, ctx, 0x08A8C5D0u, {self, value, result});
    }
    const u32 p = word(rt, self + s5_off + 0x4u);
    call(rt, ctx, 0x08B5C094u, {p});
    const u32 q = p + 0xCu;
    call(rt, ctx, 0x08C2AA40u, {word(rt, p + 0xCu), word(rt, q + 0x4u), ctx.gpr[29]});
    const u32 begin2 = word(rt, p + 0xCu);
    const s32 diff = static_cast<s32>(word(rt, q + 0x8u) - begin2) >> 2;
    if (begin2 != 0u) call(rt, ctx, 0x08A5BC54u, {begin2, static_cast<u32>(diff) << 2, 4u});
    call(rt, ctx, 0x08A69D68u, {p + 0x8u});
    call(rt, ctx, 0x08A5BC54u, {p, 0x18u, 4u});
}

// 0x08BE78E8 (a0 = the destination elements, a1 = how many, a2 = the element copied from): each element is 0x60 bytes —
// words 4 and 8, words 0xC..0x1C, the vtable 0x08CCFF88 at 0 — and each half (destination + 0x20 and + 0x40) is copied with
// 0x0896418C, the halves' word 0x10 taken from the source's 0x30 and 0x50. v0 ends as the source's 0x50 word of the last
// element copied; with no element copied it is the `lui` value 0x08CD4000 (or unchanged when the count is 0).

// 0x0881CAEC (a0 = this): the object at this+0 gets its vtable; a 0x448-byte block is allocated and cleared (30 calls to
// 0x088A79AC on its table at +0x354), stored at this+0x14, and the one-time table entry at 0x08D75130 goes to this+0x18.

// 0x08998560 (a0 = this): sets the vtables at +0 and +0x38, the float fields 0.3 and 10.0 at +0x124 / +0x128, the flags word at
// +0x12C (bits 0..4 become 0x10), clears 0x120..0x154 and the 2 records of 3 words at +0x158, copies two words from 0x08C8C260,
// then calls 0x08A76AA0(this + 0x180) and 0x089D8A54(this + 0x184) (v0 = the last one's result).

// 0x089E67FC (a0 = this): the vtables at +0 and +0x38; a check of the 0x1E0 pointer (a 0x08B60804 / 0x08B8542C pair unless it is
// the sentinel 0x08D74FD0); four calls 0x08A5B9EC on this's members; then a walk over the 12-byte entries of 0x168..0x180 with
// 0x08C02614 and 0x08A5BC54; v0 = the result of 0x0899AFCC(this).

// 0x08AA2E28 (a0 = this, a1 = count): a local word at sp+4 is set by 0x08AAB5DC; for each of the count entries 0x08AABA8C(local, .)
// (the second and later also repeat the first with 0x08CB2B58) and 0x08AAB8A0(result, index); then 0x08AAB540(local) feeds 0x08B88F44
// (this, result); a 0x08B60804 check on the local, and v0 = this.

} // namespace
} // namespace new_batch_main_2084
} // namespace gt::game

#define NEW2084(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2084::name, gt::ReturnKind::kind)
