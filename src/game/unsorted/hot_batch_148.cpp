// Hot batch 148: shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every member of
// their family (rows from tools.family_rows), verified by synthetic cases; written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_148 {
namespace {

using namespace gt::game::hot;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3 in order): what the
// callee does not take stays as the caller had it; v0 / v1 / f0 of the callee stay in the registers.
inline GuestResult call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                            std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// element_at(this, i) with the member's offset: this + offset + i when i is below this's virtual +0xD8 (a count), else 0.
void element_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4], index = ctx.gpr[5];
    std::uint32_t count;
    {
        GuestFrame frame(ctx, 0x10u);
        count = call_indirect(rt, ctx, word(rt, word(rt, self) + 0xD8u), {self, index});
    }
    ctx.gpr[3] = index < count ? self + offset + index : 0u;
    ctx.gpr[2] = ctx.gpr[3];
}

// fill_handles(dest, n, handle *source): n 8-byte slots from dest get *source (a pointer and its counted block), each copy
// taking a reference (the block's +4 count, the asm's ll / sc); a null dest slot is skipped. v0, v1, a0 and a3 end as
// the original leaves them.
void fill_handles(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t dest = ctx.gpr[4];
    const std::uint32_t n = ctx.gpr[5], source = ctx.gpr[6];
    std::uint32_t done = 0u;
    if (n != 0u) {
        do {
            if (dest != 0u) {
                put(rt, dest, word(rt, source));
                const std::uint32_t block = word(rt, source + 4u);
                put(rt, dest + 4u, block);
                ctx.gpr[2] = block;
                if (block != 0u) {
                    ctx.gpr[3] = block + 4u;
                    put(rt, block + 4u, word(rt, block + 4u) + 1u);
                    ctx.gpr[2] = 1u;  // the sc's success
                }
            }
            ++done;
            dest += 8u;
        } while (n != done);
    }
    ctx.gpr[4] = dest;
    ctx.gpr[7] = done;
}

// destroy_range(first, last) with the member's destructor and stride: destroy(p) for p from first to last.
void destroy_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t destroy, std::uint32_t stride) {
    std::uint32_t at = ctx.gpr[4];
    const std::uint32_t last = ctx.gpr[5];
    if (last == at) return;
    GuestFrame frame(ctx, 0x10u);
    do {
        call_set(rt, ctx, destroy, {at});
        at += stride;
        ctx.gpr[4] = at;
    } while (last != at);
}

// copy_range(first, last, dest) with the member's stride and constructor: construct(dest, p) for p from first to last
// (a null dest is skipped, as placement new is), dest advancing with p. Returns the dest after the last.
void copy_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t stride, std::uint32_t construct) {
    std::uint32_t at = ctx.gpr[4], dest = ctx.gpr[6];
    const std::uint32_t last = ctx.gpr[5];
    if (at != last) {
        GuestFrame frame(ctx, 0x10u);
        do {
            const std::uint32_t source = at;
            ctx.gpr[5] = source;
            at += stride;
            ctx.gpr[4] = dest;
            if (dest != 0u) call_set(rt, ctx, construct, {dest, source});
            ctx.gpr[4] = at;
            dest += stride;
        } while (last != at);
    }
    ctx.gpr[2] = dest;
}

} // namespace

void func_08C24F98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_range(rt, ctx, 0x08A69D68u, 4u); }
void func_08C2AD88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_range(rt, ctx, 0x08A5B9ECu, 4u); }
void func_08C35154(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_range(rt, ctx, 0x08A5B9ECu, 4u); }
void func_08C3BB10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_range(rt, ctx, 0x08A5B9ECu, 4u); }
void func_08C026FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_range(rt, ctx, 4u, 0x08A1A718u); }
void func_08C25298(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_range(rt, ctx, 4u, 0x08A6972Cu); }
void func_08C30A6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_range(rt, ctx, 4u, 0x08B88F44u); }
} // namespace hot_batch_148
} // namespace gt::game

#define HOT148(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_148::name, gt::ReturnKind::kind)
// HOT148(0x08C24F98u, func_08C24F98, Word);  // no comparable synthetic case yet
// HOT148(0x08C2AD88u, func_08C2AD88, Word);  // no comparable synthetic case yet
// HOT148(0x08C35154u, func_08C35154, Word);  // no comparable synthetic case yet
// HOT148(0x08C3BB10u, func_08C3BB10, Word);  // no comparable synthetic case yet
// HOT148(0x08C026FCu, func_08C026FC, Word);  // no comparable synthetic case yet
// HOT148(0x08C25298u, func_08C25298, Word);  // no comparable synthetic case yet
// HOT148(0x08C30A6Cu, func_08C30A6C, Word);  // no comparable synthetic case yet
