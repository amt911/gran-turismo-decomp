// New batch 9 (drafted by the delegate LLM, reviewed against the asm): constructors and destructors the extra seeds made emittable.
// Delay slots are read as "before the branch / call"; callee-saved registers are set where the asm sets them and put back; `v0` ends
// as the asm leaves it. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_9_p9 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Which callee-saved registers a body keeps values in (bit n = s_n): SavedRegisters restores exactly those on exit.
constexpr u32 kS0 = 0x1u;
constexpr u32 kS0S1 = 0x3u;
constexpr u32 kS0S1S2 = 0x7u;
constexpr u32 kS0S2S3 = 0xDu;
constexpr u32 kS0S1S2S3 = 0xFu;

// The mask of the Allegrex `ins r, zero, 0, 10`: the low ten bits of the register, cleared.
constexpr u32 kLow10Bits = 0x3FFu;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};

// Saves the caller's callee-saved registers selected by `mask` (bit n = s_n) and restores them on scope exit.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 mask;
    u32 saved[8];
    SavedRegisters(AllegrexContext &c, u32 m) : ctx(c), mask(m) {
        for (u32 i = 0; i < 8; ++i)
            saved[i] = c.gpr[16 + i];
    }
    ~SavedRegisters() {
        for (u32 i = 0; i < 8; ++i)
            if (mask & (1u << i))
                ctx.gpr[16 + i] = saved[i];
    }
};

// Looks up an id/handle pair and dispatches to the handler; returns 1 on success, 0 otherwise.

// Destructor: installs the vtable, releases the pointer range held by the object, and finishes the base teardown.

// Initializes the object: vtable, base subobject, two embedded subobjects, and default state fields.

// Destructor: frees the global singleton when both its pointer and live flag are set, then chains to the base destructor.

// Constructor: installs the vtable, initializes two members, clears two 44-word arrays, and copies an 8-byte default block.

// --- family: release the object a slot holds (object at +offset+4, its companion value at +offset) ---

// The object held at +offset+4 is released through the first virtual of its vtable, called with the object and the
// companion word at +offset; both words are then cleared. No object, nothing to do (v1 keeps the word read, as the asm).
void release_member(Runtime &rt, AllegrexContext &ctx, u32 self, u32 offset) {
    const u32 object = word(rt, self + offset + 4u);
    ctx.gpr[3] = object;
    if (object == 0u) return;
    const u32 function = word(rt, word(rt, object));
    call_indirect(rt, ctx, function, {object, word(rt, self + offset)});
    put(rt, self + offset + 4u, 0u);
    put(rt, self + offset, 0u);
}

// Destructor: stores the vtable word, releases the member at +offset, then 0x08A780B0(this) finishes.
void release_member_then_base(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 offset) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx, kS0S1); // s0, s1
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[17] = self + offset;
        put(rt, self, vtable);
        ctx.gpr[2] = vtable;
        release_member(rt, ctx, self, offset);
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// --- constructors and destructors ---

// 0x08AB9F60 (a0 = this, a1 = a value): vtable 0x08CD5FB8; the object joins the list whose head is the global word
// 0x08D77180 (its link word at +4, its own address at +8), the member at +0xC is initialized, a1 lands at +0x18.
// v0 = the list helper's result.

// 0x08B21BF8 (a0 = this): vtable 0x08CD9538, the member at +4 initialized, the pairs at +0x2C/+0x30 cleared, +0x34 and
// +0x40 initialized, and the four words around +0x5C (+0x5C, +0x60 and the sub-vtable at +0x5C's neighbour) set up.

// 0x08B2FEB4 (a0 = this): vtable 0x08CDA720, the global word 0x08D69160 cleared, 0x08B35214(this) answers an object that
// 0x08B344E0 initializes; a second object at +0x964C, 0x08B35238(0) and 0x08B3457C(first), then 0x08B28DC4(this + 0x8FC)
// finishes (tail call).

// 0x08B118A4 (a0 = this): vtable 0x08CD7CA8, then each member initialized in turn: +4 (with this), +0x14, +0x40, +0x4C,
// +0x58, +0x64; the member at +0x10 and the four words +0x90..+0x9C cleared. v0 = the last initializer's result.

// 0x089BB87C (a0 = this, the second argument is the constant 0x08CF6FDC): the subobject is built first, then the two
// vtable words (+0 and +0x38) are stored, the words +0x3C..+0x54 cleared, +0x58 initialized, +0x5C cleared and the low
// ten bits of the word at +0x60 dropped (`ins v0, zero, 0, 10`). v0 = that word.

// 0x08AA98E4 (a0 = this): vtable 0x08CD5358, the member at +4 initialized, then six empty-link triples: each of the groups
// at +8, +0x20 and +0x38 gets {next = 0, previous-free = 0, back-pointer to its own first word}. No call, v0 = this + 8.

// 0x08ABFC8C (a0 = this, a1 and a2 passed on): vtable 0x08CD6450, the member at +4 initialized, two subobjects built by
// 0x08ABFC48 (at +0x30 with a1, at +0x44 with a2, each with this as its second argument and 0 as the fourth), then the
// words at +0x5C..+0x5D and +0x58 cleared. v0 = the second construction's result.

// 0x088F200C (a0 = this): vtable 0x08CC3B48, 0x088F1C98(this), the member at +8 released (+0xC holds the object, +8 its
// value), and the base vtable 0x08CBF518 is stored. v0 = 0x08CBF518.

// 0x0886F1F4 (a0 = this): vtable 0x08CBF7D8, the member built twice (0x0886AA0C(this, 5) then 0x0886AA0C(this, 2)), the
// object held at +0x70 released, then 0x0886A858(this) finishes (tail call).

// 0x0887EA1C (a0 = this): vtable 0x08CC10C8, the member built (0x0886AA0C(this, 2)), the object held at +0x70 released,
// then 0x0886A858(this) finishes (tail call).

// 0x08A23E9C (a0 = this): vtable 0x08CD06F8, 0x08A23A2C(this), the object held at +0x14 released (object at +0x18), then
// 0x08A780B0(this) finishes (tail call).
void func_08A23E9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx, kS0S1); // s0, s1
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[17] = self + 0x14u;
        ctx.gpr[2] = 0x08CD06F8u;
        put(rt, self, 0x08CD06F8u); // the call's delay slot
        call(rt, ctx, 0x08A23A2Cu, {self});
        release_member(rt, ctx, self, 0x14u);
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// 0x08A1C49C (a0 = this): vtable 0x08CD0B38, the object held at +0x14 released (object at +0x18), 0x08A780B0(this) finishes.

// 0x089F1120 (a0 = this): vtable 0x08CBA5F8, the pointer range at +0x20..+0x28 released (0x08B856B0, then the range with
// 0x08A5BC54 when non-empty), the member at +0x1C released and 0x089FDE00(this) finishes. v0 = its result.

// 0x0891FD68 (a0 = this): vtable 0x08CC5DC8; thirteen words at +0x250 step by 4 are each released, when present, through
// the second virtual of their object's vtable (called with the object) and cleared; 0x08925FF8(this) finishes (tail call).

// --- small helpers with a flag word ---

// 0x089CC068 (a0 passed to 0x089CC040, which answers an object in the local at sp + 4): 0x08B1ABB0(object) answers the
// result; then the block at object - 0xC is freed (or given back to the pool): nothing when it is the shared empty block
// 0x08D74FD0, otherwise only when 0x08B60804(object - 4, -1) is <= 0 (0x08B8542C(block, sp)). v0 = that first result.

// 0x08A6B518 (a0 = this): vtable 0x08CD2338, 0x08A6AFBC(this), then the block held at +0x1C is freed the same way as in
// func_089CC068 (block = word(this + 0x1C) - 0xC, skipped when it is 0x08D74FD0, freed when 0x08B60804(...) <= 0), and
// 0x08A72308(this) finishes. v0 = its result.

// 0x08A19D58 (a0 = this): vtable 0x08CD0658, the member at +0x24 released (0x08A5B9EC), the block held at +4 freed as in
// func_089CC068, and 0x0897D548(this) finishes. v0 = its result.

// 0x08B3A584 (a0, a1 passed on): 0x08B3DF80(this, a1, 2, 1) builds it; when the hook word 0x08D694F0 is set, it runs
// (this, a1, 1) as a tail call; v0 is the relocated `lui` half 0x08D70000 either way.

// 0x08C73A28 (a0 = a holder whose word is the buffer, a1 = a character (sign-extended), a2 = an offset): looks the byte up
// in the rest of the buffer (0x08B79998) and answers its index relative to the buffer, or -1 when the offset is past the
// length stored at buffer - 0xC or the byte is not there.

// 0x088E642C (a0 = this holding the object, a2 and a3 passed on): the object's member at +0xEC is released, then its
// virtual at +0x50 (called with the object and -1) answers a record that receives a2 at +0x30 and a3 at +0x34; the
// object's member at +0xEC is released again (0x08B3457C, tail call).
void func_088E642C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    u32 owner;
    {
        SavedRegisters saved(ctx, kS0S2S3); // s0, s2, s3
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[18] = first;
        ctx.gpr[19] = second;
        call(rt, ctx, 0x08B344E0u, {word(rt, self) + 0xECu});
        owner = word(rt, self);
        const u32 function = word(rt, word(rt, owner) + 0x50u);
        const u32 record = call_indirect(rt, ctx, function, {owner, 0xFFFFFFFFu});
        if (record != 0u) {
            put(rt, record + 0x30u, first);
            put(rt, record + 0x34u, second);
        }
        owner = word(rt, self);
    }
    tail_call(ctx, 0x08B3457Cu, {owner + 0xECu});
}

} // namespace
} // namespace new_batch_9_p9
} // namespace gt::game

#define NEW9(address, name, kind) GT_DECOMP(address, gt::game::new_batch_9_p9::name, gt::ReturnKind::kind)
NEW9(0x08A23E9Cu, func_08A23E9C, Word);
NEW9(0x088E642Cu, func_088E642C, Word);
