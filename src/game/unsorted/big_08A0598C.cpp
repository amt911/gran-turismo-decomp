// Big function 0x08A0598C: draft repaired against the asm by earlier agents, now with synthetic shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace big_08A0598C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyString = 0x08D74FD0u;
// Records the callee-saved registers the body writes and puts the caller's values back at the end (the original's
// prologue/epilogue pair). A function that never writes them keeps them as they came in.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(registers.size()) {
        unsigned index = 0u;
        for (const unsigned reg : registers) {
            registers_[index] = reg;
            saved_[index] = ctx.gpr[reg];
            ++index;
        }
    }
    ~SavedRegisters() {
        for (unsigned index = 0u; index < count_; ++index) ctx_.gpr[registers_[index]] = saved_[index];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned count_;
    std::array<unsigned, 10> registers_{};
    std::array<u32, 10> saved_{};
};

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping v1 and f0 as the callee left them (a caller here reads the second register of a 64-bit answer).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The value v0 holds after the release, exactly as the asm leaves it: the previous v0 when the cell is the shared
// empty one, the reference-count answer, or the dispose call's answer.
u32 release_cell(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 cell = data - 0xCu;
    if (cell == kEmptyString) return ctx.gpr[2];
    const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) > 0) return references;
    return call(rt, ctx, 0x08B8542Cu, {cell, scratch});
}

void walk_names(Runtime &rt, AllegrexContext &ctx, u32 base, u32 first) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u});
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, base, {self});
    u32 node = call(rt, ctx, first, {0u});
    if (node == 0u) return;  // v0 = the list call's answer, 0
    for (;;) {
        call(rt, ctx, 0x08B85EB8u, {frame.at(4u), word(rt, node), frame.at(2u)});
        call(rt, ctx, 0x08B88F44u, {frame.at(0x10u), frame.at(4u)});
        put(rt, frame.at(0x14u), node);  // sw s1, 0x14(sp) in the jal's delay slot (s1 = the node)
        const GuestResult inserted = call_result(rt, ctx, 0x08BE9D90u, {self, frame.at(0x10u)});
        // the answer's two words are kept in the frame, and the low byte of v1 once more at sp + 0xC
        put(rt, frame.at(0x24u), inserted.v1);
        put(rt, frame.at(8u), inserted.v0);
        rt.memory().store8(frame.at(0xCu), static_cast<std::uint8_t>(inserted.v1));
        put(rt, frame.at(0x20u), inserted.v0);
        (void)release_cell(rt, ctx, word(rt, frame.at(0x10u)), frame.at(1u));
        // The second temporary is re-read after the first release (that call may have replaced it), and the
        // `lw v0, 4(sp)` the asm does at the head of the second cleanup is what v0 ends with when it is empty.
        const u32 text = word(rt, frame.at(4u));
        ctx.gpr[2] = text;
        (void)release_cell(rt, ctx, text, frame.at(0u));
        node = word(rt, node + 0xCu);
        if (node == 0u) return;
    }
}

void func_08A0598C(Runtime &rt, AllegrexContext &ctx) { walk_names(rt, ctx, 0x089D8F3Cu, 0x08C10974u); }

} // namespace
} // namespace big_08A0598C
} // namespace gt::game

GT_DECOMP(0x08A0598Cu, gt::game::big_08A0598C::func_08A0598C, gt::ReturnKind::Word);
