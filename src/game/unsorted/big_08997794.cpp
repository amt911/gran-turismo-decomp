// 0x08997794: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
// a0 = self (a std::set<std::string>): 0x08A02C2C runs first, then each node of the list at 0x08BF0BB0(0) (node word 0 = a C
// string, word 0xC = the next node) is copied into a std::string and inserted into self through 0x08BE9D90.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08997794 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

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

// The float registers the rotation helpers save at sp + 0x10 .. sp + 0x2C and reload at the end. The gate compares no
// fpr but f0, but the original restores them and a callee may rely on the caller's values.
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
// A guest call with float arguments ($f12, $f13, ... in order); f0 is the answer.
constexpr u32 kEmptyString = 0x08D74FD0u;

// The value v0 holds after the release, exactly as the asm leaves it: the previous v0 when the cell is the shared
// empty one, the reference-count answer, or the dispose call's answer.
u32 release_cell(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 cell = data - 0xCu;
    if (cell == kEmptyString) return ctx.gpr[2];
    const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) > 0) return references;
    return call(rt, ctx, 0x08B8542Cu, {cell, scratch});
}

} // namespace
} // namespace big_08997794
} // namespace gt::game

