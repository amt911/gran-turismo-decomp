// New batch 5: two families the extra seeds made emittable, written as structured C from `tools.disasm` and verified by synthetic cases.
// (1) 48 functions of 43 instructions that differ only in the function they call first and in their branch targets: a conversion that
// asks that function for a type, tries to convert the input with it (0x08A76F20), and on failure converts again into a local (0x08A76AA0);
// the result string is assigned to the output (0x08A5BAD8) and the local released (0x08A5B9EC). v0 = 1 unless the second conversion gave nothing.
// (2) 22 destructors of 24 instructions: the vtable word is stored, a member at +OFFSET that holds an object is released through its
// vtable's first virtual (with the word at +OFFSET as argument) and cleared, then 0x08A780B0 or another base finishes (tail call).
// Of the 48 conversions 31 compare in the synthetic gate once the corpus recipes (config/synth_corpus/<ADDRESS>.txt, found by the coverage
// search) make the type function succeed; 17 still have no comparable case, and 18 of the 22 destructors compare; the rest are not registered here.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers s0-s3: the original saves and restores them, the body sets them because callees may read them.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[4];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 4u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 4u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

// Family 1 (a0 = the output string, a1 = pointer to the input; `type_of` = the function asked for the type first).
void convert_string(Runtime &rt, AllegrexContext &ctx, u32 type_of) {
    const u32 output = ctx.gpr[4];
    const u32 input = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 local = frame.at(0u);
    u32 done = 1u;  // s3
    ctx.gpr[17] = input;
    ctx.gpr[18] = output;
    ctx.gpr[19] = done;
    const u32 text = word(rt, input);
    ctx.gpr[16] = text;
    u32 value = 0u;  // what the output is assigned from, a1 of the assignment
    if (text != 0u) {
        const u32 type = call(rt, ctx, type_of, {output, 0u});
        const GuestResult converted = call_guest(rt, ctx, 0x08A76F20u, {text, type}, {});
        ctx.gpr[2] = converted.v0;
        if (converted.v0 == 0u) {
            done = 0u;
            ctx.gpr[19] = 0u;
            call(rt, ctx, 0x08A76AA0u, {local, converted.a1});
            const u32 result = word(rt, local);
            if (result != 0u) {
                done = 1u;
                ctx.gpr[19] = 1u;
                call(rt, ctx, 0x08A5BAD8u, {output, result});
            }
            call(rt, ctx, 0x08A5B9ECu, {local});
            ctx.gpr[2] = done;
            return;
        }
        value = word(rt, input);
    }
    call(rt, ctx, 0x08A5BAD8u, {output, value});
    ctx.gpr[2] = done;
}

// Family 2 (a0 = this): see the file header.
void release_member_then_tail(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 offset, u32 tail_target) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = vtable;
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[17] = self + offset;
        ctx.gpr[16] = self;
        put(rt, self, vtable);
        const u32 member = word(rt, self + offset + 4u);
        ctx.gpr[3] = member;
        if (member != 0u) {
            const u32 function = word(rt, word(rt, member));
            ctx.gpr[2] = call_indirect(rt, ctx, function, {member, word(rt, self + offset)});
            put(rt, self + offset + 4u, 0u);
            put(rt, self + offset, 0u);
        }
    }
    tail_call(ctx, tail_target, {self});
}

} // namespace
} // namespace new_batch_5
} // namespace gt::game

#define NEW5(address, name, kind) GT_DECOMP(address, gt::game::new_batch_5::name, gt::ReturnKind::kind)
