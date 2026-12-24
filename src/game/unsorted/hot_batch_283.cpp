// Hot batch 283: seventy-two and seventy-three-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (shared-count releases, a retry state machine, a quad setup, list erasure).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_283 {
namespace {

using namespace gt::game::hot;

void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

// The emitter's drop of the shared count at `address`: v1 = the address, a0 = the old count, v0 = 1; returns the old count.
u32 drop_count(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 address) {
    ctx.gpr[3] = address;
    ctx.gpr[4] = word(rt, address);
    put(rt, address, ctx.gpr[4] - 1u);
    ctx.gpr[2] = 1u;
    return ctx.gpr[4];
}
// A reference at `ref`: when its count at +4 drops to 1 (last), the vtable's +8 entry runs with `ref`; when the count at +8 then drops
// to 1, the vtable's +0xC entry runs with `ref`.
void release_ref(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 ref) {
    // `lw v1, 0(ref); lw v0, offset(v1); jalr v0` with a0 = ref
    auto run = [&](u32 offset) {
        const u32 table = word(rt, ref);
        ctx.gpr[3] = table;
        call_indirect(rt, ctx, word(rt, table + offset), {ref});
    };
    if (drop_count(rt, ctx, ref + 4u) != 1u) return;
    run(8u);
    if (drop_count(rt, ctx, ref + 8u) != 1u) return;
    run(0xCu);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Releases the object at a0: the references in its slots +0x50 and +0x58 are each dropped (see release_ref), those
// slots and the byte at +0x2DC are cleared, and it tail-calls 0x08B3457C with a0 = a0 + 0x20, after 0x08B344E0(a0 + 0x20).
void func_088AAF00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const u32 inner = object + 0x20u;
    ctx.gpr[4] = inner;
    call_here(rt, ctx, 0x08B344E0u);

    const u32 first = word(rt, object + 0x50u);
    put(rt, object + 0x4Cu, 0u);
    put(rt, object + 0x50u, 0u);
    if (first != 0u) release_ref(rt, ctx, first);

    const u32 second = word(rt, object + 0x58u);
    put(rt, object + 0x54u, 0u);
    put(rt, object + 0x58u, 0u);
    if (second != 0u) release_ref(rt, ctx, second);

    store8(object + 0x2DCu, 0u);
    ctx.gpr[4] = inner;
    jump(ctx, 0x08B3457Cu);
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_283
} // namespace gt::game

#define HOT283(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_283::name, gt::ReturnKind::kind)
HOT283(0x088AAF00u, func_088AAF00, Word);
